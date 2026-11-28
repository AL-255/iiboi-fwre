/**
 * @file cross_bank_trampolines.c
 * @brief Tektronix 11801 Executive Processor — Cross-Bank ROM Trampolines &
 *        Display Subsystem (DSY) Task 08 / Banked Service Shims.
 *
 * Covers Common segments EEB5..EFD0 (cross-bank call trampolines between Bank 0
 * and Bank 1) and FAD2..FC69 (banked math/UI shims and Task 08 DSY manager).
 */

#include "../include/hw_regs.h"
#include "common_internal.h"

/* ============================================================================
 * Complete Instruction-Lifted Common ROM Functions (81 functions)
 * Reconstructed directly from firmware/exp_bank0_80286.bin (0xE0000..0xFFFFF).
 * ============================================================================ */

/**
 * @brief trampoline_b1_aae8_0009 @ EEB5:0000 (phys 0xEEB50, 61 B, 25 insns)
 * @calls switch_rom_bank(EFEB:0638), param_db_get:(AAE8:0009)
 */
uint16_t trampoline_b1_aae8_0009(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xAAE8U, 0x0009U); /* param_db_get: */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB5_003D @ EEB5:003D (phys 0xEEB8D, 78 B, 30 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_8b51_0cbc(8B51:0CBC)
 */
uint16_t sub_EEB5_003D(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x18U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x16U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x8B51U, 0x0CBCU); /* b1_8b51_0cbc */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB5_008B @ EEB5:008B (phys 0xEEBDB, 51 B, 21 insns)
 * @calls switch_rom_bank(EFEB:0638), tbc_stop_and_sync:(D035:0000)
 */
uint16_t sub_EEB5_008B(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xD035U, 0x0000U); /* tbc_stop_and_sync: */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB5_00BE @ EEB5:00BE (phys 0xEEC0E, 49 B, 21 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_d035_004e(D035:004E)
 */
uint16_t sub_EEB5_00BE(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xD035U, 0x004EU); /* b1_d035_004e */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB5_00EF @ EEB5:00EF (phys 0xEEC3F, 72 B, 28 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_aae8_0077(AAE8:0077)
 */
uint16_t sub_EEB5_00EF(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xAAE8U, 0x0077U); /* b1_aae8_0077 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB5_0137 @ EEB5:0137 (phys 0xEEC87, 61 B, 25 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_8112_00a2(8112:00A2)
 */
uint16_t sub_EEB5_0137(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x8112U, 0x00A2U); /* b1_8112_00a2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB5_0174 @ EEB5:0174 (phys 0xEECC4, 61 B, 25 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_81f6_00ac(81F6:00AC)
 */
uint16_t sub_EEB5_0174(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x81F6U, 0x00ACU); /* b1_81f6_00ac */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB5_01B1 @ EEB5:01B1 (phys 0xEED01, 125 B, 45 insns)
 * @calls switch_rom_bank(EFEB:0638), sub_E673_0123(E673:0123), sub_EF35_0000(EF35:0000)
 */
uint16_t sub_EEB5_01B1(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x7F2U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x7EEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (!CMN_ZF(cpu)) goto L_01de;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_01e0;
L_01de:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_01e0:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_020f;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE673U, 0x0123U); /* sub_E673_0123 */
    goto L_021a;
L_020f:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xEF35U, 0x0000U); /* sub_EF35_0000 */
L_021a:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB5_022E @ EEB5:022E (phys 0xEED7E, 57 B, 24 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_b401_0000(B401:0000)
 */
uint16_t sub_EEB5_022E(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xB401U, 0x0000U); /* b1_b401_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB5_0267 @ EEB5:0267 (phys 0xEEDB7, 57 B, 24 insns)
 * @calls switch_rom_bank(EFEB:0638), meas_ui_b401_019b(B401:019B)
 */
uint16_t sub_EEB5_0267(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xB401U, 0x019BU); /* meas_ui_b401_019b */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB5_02A0 @ EEB5:02A0 (phys 0xEEDF0, 51 B, 22 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_b401_0776(B401:0776)
 */
uint16_t sub_EEB5_02A0(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xB401U, 0x0776U); /* b1_b401_0776 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB5_02D3 @ EEB5:02D3 (phys 0xEEE23, 65 B, 26 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_b401_06a2(B401:06A2)
 */
uint16_t sub_EEB5_02D3(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xB401U, 0x06A2U); /* b1_b401_06a2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB8_02E4 @ EEB8:02E4 (phys 0xEEE64, 51 B, 22 insns)
 * @calls switch_rom_bank(EFEB:0638), hc_b0fe_08e8(B0FE:08E8)
 */
uint16_t sub_EEB8_02E4(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xB0FEU, 0x08E8U); /* hc_b0fe_08e8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB8_0317 @ EEB8:0317 (phys 0xEEE97, 51 B, 22 insns)
 * @calls switch_rom_bank(EFEB:0638), hc_b0fe_0cdd(B0FE:0CDD)
 */
uint16_t sub_EEB8_0317(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xB0FEU, 0x0CDDU); /* hc_b0fe_0cdd */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB8_034A @ EEB8:034A (phys 0xEEECA, 51 B, 22 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_b0fe_0cf8(B0FE:0CF8)
 */
uint16_t sub_EEB8_034A(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xB0FEU, 0x0CF8U); /* b1_b0fe_0cf8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB8_037D @ EEB8:037D (phys 0xEEEFD, 51 B, 22 insns)
 * @calls switch_rom_bank(EFEB:0638), hc_b0fe_0d13(B0FE:0D13)
 */
uint16_t sub_EEB8_037D(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xB0FEU, 0x0D13U); /* hc_b0fe_0d13 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEF3_0000 @ EEF3:0000 (phys 0xEEF30, 51 B, 22 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_b0fe_0d2e(B0FE:0D2E)
 */
uint16_t sub_EEF3_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xB0FEU, 0x0D2EU); /* b1_b0fe_0d2e */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB8_03E3 @ EEB8:03E3 (phys 0xEEF63, 51 B, 22 insns)
 * @calls switch_rom_bank(EFEB:0638), hc_b0fe_0d48(B0FE:0D48)
 */
uint16_t sub_EEB8_03E3(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xB0FEU, 0x0D48U); /* hc_b0fe_0d48 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB8_0416 @ EEB8:0416 (phys 0xEEF96, 51 B, 22 insns)
 * @calls switch_rom_bank(EFEB:0638), hc_b0fe_0d63(B0FE:0D63)
 */
uint16_t sub_EEB8_0416(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xB0FEU, 0x0D63U); /* hc_b0fe_0d63 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB8_0449 @ EEB8:0449 (phys 0xEEFC9, 51 B, 22 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_b0fe_0d7e(B0FE:0D7E)
 */
uint16_t sub_EEB8_0449(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xB0FEU, 0x0D7EU); /* b1_b0fe_0d7e */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB8_047C @ EEB8:047C (phys 0xEEFFC, 51 B, 22 insns)
 * @calls switch_rom_bank(EFEB:0638), hc_b0fe_0ab6(B0FE:0AB6)
 */
uint16_t sub_EEB8_047C(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xB0FEU, 0x0AB6U); /* hc_b0fe_0ab6 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB5_04DF @ EEB5:04DF (phys 0xEF02F, 51 B, 22 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_b0fe_0b59(B0FE:0B59)
 */
uint16_t sub_EEB5_04DF(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xB0FEU, 0x0B59U); /* b1_b0fe_0b59 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB5_0512 @ EEB5:0512 (phys 0xEF062, 65 B, 27 insns)
 * @calls switch_rom_bank(EFEB:0638), fpu_push_double(F9CA:0011), b1_cf28_0444(CF28:0444)
 */
uint16_t sub_EEB5_0512(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp + 0xa]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_far_call(cpu, 0xCF28U, 0x0444U); /* b1_cf28_0444 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp qword ptr [bp - 0xa]");
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp - 0xa]");
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB8_0523 @ EEB8:0523 (phys 0xEF0A3, 65 B, 27 insns)
 * @calls switch_rom_bank(EFEB:0638), fpu_push_double(F9CA:0011), b1_cf28_0402(CF28:0402)
 */
uint16_t sub_EEB8_0523(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp + 0xa]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_far_call(cpu, 0xCF28U, 0x0402U); /* b1_cf28_0402 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp qword ptr [bp - 0xa]");
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp - 0xa]");
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB8_0564 @ EEB8:0564 (phys 0xEF0E4, 68 B, 28 insns)
 * @calls switch_rom_bank(EFEB:0638), fpu_push_double(F9CA:0011), b1_cf28_033c(CF28:033C)
 */
uint16_t sub_EEB8_0564(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp + 0xa]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_far_call(cpu, 0xCF28U, 0x033CU); /* b1_cf28_033c */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp dword ptr [bp - 6]");
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld dword ptr [bp - 6]");
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB5_05D8 @ EEB5:05D8 (phys 0xEF128, 68 B, 28 insns)
 * @calls switch_rom_bank(EFEB:0638), fpu_push_double(F9CA:0011), b1_cf28_037e(CF28:037E)
 */
uint16_t sub_EEB5_05D8(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp + 0xa]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_far_call(cpu, 0xCF28U, 0x037EU); /* b1_cf28_037e */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp dword ptr [bp - 6]");
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld dword ptr [bp - 6]");
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB5_061C @ EEB5:061C (phys 0xEF16C, 68 B, 28 insns)
 * @calls switch_rom_bank(EFEB:0638), fpu_push_double(F9CA:0011), b1_cf28_03c0(CF28:03C0)
 */
uint16_t sub_EEB5_061C(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp + 0xa]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_far_call(cpu, 0xCF28U, 0x03C0U); /* b1_cf28_03c0 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp dword ptr [bp - 6]");
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld dword ptr [bp - 6]");
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EF1B_0000 @ EF1B:0000 (phys 0xEF1B0, 68 B, 28 insns)
 * @calls switch_rom_bank(EFEB:0638), fpu_push_double(F9CA:0011), b1_cf28_0486(CF28:0486)
 */
uint16_t sub_EF1B_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp + 0xa]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_far_call(cpu, 0xCF28U, 0x0486U); /* b1_cf28_0486 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp dword ptr [bp - 6]");
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld dword ptr [bp - 6]");
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB5_06A4 @ EEB5:06A4 (phys 0xEF1F4, 68 B, 28 insns)
 * @calls switch_rom_bank(EFEB:0638), fpu_push_double(F9CA:0011), b1_cf28_04c8(CF28:04C8)
 */
uint16_t sub_EEB5_06A4(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp + 0xa]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_far_call(cpu, 0xCF28U, 0x04C8U); /* b1_cf28_04c8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp dword ptr [bp - 6]");
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld dword ptr [bp - 6]");
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB5_06E8 @ EEB5:06E8 (phys 0xEF238, 68 B, 28 insns)
 * @calls switch_rom_bank(EFEB:0638), fpu_push_double(F9CA:0011), b1_cf28_050a(CF28:050A)
 */
uint16_t sub_EEB5_06E8(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp + 0xa]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_far_call(cpu, 0xCF28U, 0x050AU); /* b1_cf28_050a */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp dword ptr [bp - 6]");
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld dword ptr [bp - 6]");
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB5_072C @ EEB5:072C (phys 0xEF27C, 68 B, 28 insns)
 * @calls switch_rom_bank(EFEB:0638), fpu_push_double(F9CA:0011), b1_b251_062c(B251:062C)
 */
uint16_t sub_EEB5_072C(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp + 0xc]");
    cmn_far_call(cpu, 0xF9CAU, 0x0011U); /* fpu_push_double */
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xB251U, 0x062CU); /* b1_b251_062c */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fstp qword ptr [bp - 0xa]");
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_misc_op(cpu, "wait");
    cmn_fpu_op(cpu, "fld qword ptr [bp - 0xa]");
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB5_0770 @ EEB5:0770 (phys 0xEF2C0, 66 B, 26 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_bada_0145(BADA:0145)
 */
uint16_t sub_EEB5_0770(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xBADAU, 0x0145U); /* b1_bada_0145 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_EEB5_07B2 @ EEB5:07B2 (phys 0xEF302, 78 B, 28 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_c99a_0796(C99A:0796)
 */
uint16_t sub_EEB5_07B2(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xC99AU, 0x0796U); /* b1_c99a_0796 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cpu->bx = (uint16_t)(cmn_dec16(cpu, cpu->bx));
    cmn_push(cpu, (uint16_t)(cpu->es));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x26U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x26U)), CMN_CL(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_EF35_0000 @ EF35:0000 (phys 0xEF350, 1664 B, 407 insns)
 * @calls sub_EFC9_0000(EFC9:0000), str_ncopy(F98B:00C1), sub_F487_01B7(F487:01B7), vrtx_delay_ms(EFEB:069E), memcpy_bytes(F7DE:0037)
 */
uint16_t sub_EF35_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x003CU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0005U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0005U);
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_0018;
    goto L_03ac;
L_0018:;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x21U)))); return cpu->ax;
    cmn_push(cpu, cpu->flags);
    cpu->cx = (uint16_t)(cmn_add16(cpu, cpu->cx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x1U)))));
    cpu->bp = (uint16_t)(cmn_add16(cpu, cpu->bp, cmn_rd16(cpu->ds, (uint16_t)(0x2E03A400U))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(0x702U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x704U)));
    { uint16_t _ea = (uint16_t)(0x6FEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x702U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x704U)));
    { uint16_t _ea = (uint16_t)(0x706U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x706U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0400U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x70EU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x710U)));
    { uint16_t _ea = (uint16_t)(0x70AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x70EU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x710U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0400U));
    { uint16_t _ea = (uint16_t)(0x712U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x70EU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x710U)));
    { uint16_t _ea = (uint16_t)(0x716U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x70EU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x710U)));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    { uint16_t _ea = (uint16_t)(0x71AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x702U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x704U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
L_00c5:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x702U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x704U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0640U));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_00ea;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0xEU), (uint16_t)((uint16_t)0x0001U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0010U)));
    goto L_00c5;
L_00ea:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0010U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x300FU));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x702U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x704U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x71EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x726U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x728U)));
    { uint16_t _ea = (uint16_t)(0x722U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x72EU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x730U)));
    { uint16_t _ea = (uint16_t)(0x72AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x736U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x738U)));
    { uint16_t _ea = (uint16_t)(0x732U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x73AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x742U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x744U)));
    { uint16_t _ea = (uint16_t)(0x73EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x746U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x74AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x3BU));
    cmn_tail_jump(cpu, 0xEF35U, 0x06F8U); return cpu->ax;
    { uint16_t _ea = (uint16_t)(0x746U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x74AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x3BU));
    { uint16_t _ea = (uint16_t)(0x74EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x758U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x756U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x752U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x784U)));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFC9U, 0x0000U); /* sub_EFC9_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_01c6;
    cmn_tail_jump(cpu, 0xEF35U, 0x06F8U); return cpu->ax;
L_01c6:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    { uint16_t _ea = (uint16_t)(0x742U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->bx))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    { uint16_t _ea = (uint16_t)(0x752U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x784U))));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x776U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x774U))));
L_01f4:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF98BU, 0x00C1U); /* str_ncopy */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_far_call(cpu, 0xF487U, 0x01B7U); /* sub_F487_01B7 */
    cmn_tail_jump(cpu, 0xEF35U, 0x06F8U); return cpu->ax;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0255;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x758U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x756U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFC9U, 0x0000U); /* sub_EFC9_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0241;
L_0235:;
    { uint16_t _ea = (uint16_t)(0x746U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
L_023a:;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_tail_jump(cpu, 0xEF35U, 0x06F8U); return cpu->ax;
L_0241:;
    { uint16_t _ea = (uint16_t)(0x742U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->bx))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
L_024e:;
    cmn_far_call(cpu, 0xF487U, 0x01B7U); /* sub_F487_01B7 */
    goto L_02af;
L_0255:;
    { uint16_t _ea = (uint16_t)(0x746U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_029b;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x758U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x756U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFC9U, 0x0000U); /* sub_EFC9_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_0235;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    { uint16_t _ea = (uint16_t)(0x742U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->bx))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x3BU));
    goto L_024e;
L_029b:;
    { uint16_t _ea = (uint16_t)(0x75AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_02af;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x069EU); /* vrtx_delay_ms */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_02af:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x12U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3CU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3AU), (uint16_t)(cpu->dx));
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cpu->ax));
    cpu->es = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x3AU)));
    { uint16_t _ea = (uint16_t)(0x742U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->bx))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cpu->si = (uint16_t)(cmn_or16(cpu, cpu->si, cpu->si));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0318;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x758U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x756U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xEFC9U, 0x0000U); /* sub_EFC9_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_02fb;
    goto L_0235;
L_02fb:;
    cmn_push(cpu, (uint16_t)(cpu->si));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF98BU, 0x00C1U); /* str_ncopy */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_far_call(cpu, 0xF487U, 0x01B7U); /* sub_F487_01B7 */
L_0318:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_035f;
    { uint16_t _ea = (uint16_t)(0x746U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x758U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x756U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x752U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x784U)));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFC9U, 0x0000U); /* sub_EFC9_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if (!CMN_ZF(cpu)) goto L_035c;
    cmn_tail_jump(cpu, 0xEF35U, 0x06F8U); return cpu->ax;
L_035c:;
    goto L_01c6;
L_035f:;
    { uint16_t _ea = (uint16_t)(0x746U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_tail_jump(cpu, 0xEF35U, 0x06F4U); return cpu->ax;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->si = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x758U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x756U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_far_call(cpu, 0xEFC9U, 0x0000U); /* sub_EFC9_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_038f;
    goto L_0235;
L_038f:;
    cmn_push(cpu, (uint16_t)(cpu->si));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U))));
    goto L_01f4;
    { uint16_t _ea = (uint16_t)(0x75EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_023a;
    { uint16_t _ea = (uint16_t)(0x75EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_tail_jump(cpu, 0xEF35U, 0x06F4U); return cpu->ax;
L_03ac:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_03c8;
    { uint16_t _ea = (uint16_t)(0x74AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2CU));
    { uint16_t _ea = (uint16_t)(0x74EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    goto L_03f7;
L_03c8:;
    { uint16_t _ea = (uint16_t)(0x74AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x3BU));
    { uint16_t _ea = (uint16_t)(0x74EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x746U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_03f7;
    { uint16_t _ea = (uint16_t)(0x75AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_03f7;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x069EU); /* vrtx_delay_ms */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_03f7:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x766U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(0x762U))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x764U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x36U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x34U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x746U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_0464;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x758U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x756U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFC9U, 0x0000U); /* sub_EFC9_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_0442;
    goto L_0235;
L_0442:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    { uint16_t _ea = (uint16_t)(0x742U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->bx))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    { uint16_t _ea = (uint16_t)(0x74AU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->bx))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cmn_far_call(cpu, 0xF487U, 0x01B7U); /* sub_F487_01B7 */
L_0464:;
    { uint16_t _ea = (uint16_t)(0x746U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_047b;
    { uint16_t _ea = (uint16_t)(0x74AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x3BU);
    if (CMN_ZF(cpu)) goto L_047b;
    cmn_tail_jump(cpu, 0xEF35U, 0x05D4U); return cpu->ax;
L_047b:;
    { uint16_t _ea = (uint16_t)(0x74EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2EU));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x75EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_04b8;
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x766U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x768U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x76AU)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    goto L_04cf;
L_04b8:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x766U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x768U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x76AU)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
L_04cf:;
    cpu->si = (uint16_t)(cpu->ax);
    cmn_push(cpu, (uint16_t)(cpu->si));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x766U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x768U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x76AU)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU))));
    cmn_far_call(cpu, 0xF7DEU, 0x0037U); /* memcpy_bytes */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cpu->si);
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), cpu->ax)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x36U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x00U);
    if (!CMN_ZF(cpu)) { cmn_tail_jump(cpu, 0xEF35U, 0x0558U); return cpu->ax; }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    cpu->bx = (uint16_t)((uint16_t)0x051FU);
    cpu->cx = (uint16_t)((uint16_t)0x0004U);
L_0514:;
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) goto L_0514;
    if (!CMN_ZF(cpu)) { cmn_tail_jump(cpu, 0xEF35U, 0x0549U); return cpu->ax; }
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x8U)))); return cpu->ax;
}

/**
 * @brief sub_EEB8_0E50 @ EEB8:0E50 (phys 0xEF9D0, 288 B, 110 insns)
 * @calls sub_EFC9_0000(EFC9:0000), memcpy_bytes(F7DE:0037), sub_F487_01B7(F487:01B7)
 */
uint16_t sub_EEB8_0E50(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x752U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x784U)));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFC9U, 0x0000U); /* sub_EFC9_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if (CMN_ZF(cpu)) goto L_0ec8;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    { uint16_t _ea = (uint16_t)(0x742U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->bx))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    { uint16_t _ea = (uint16_t)(0x752U); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x784U))));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x776U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x774U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF7DEU, 0x0037U); /* memcpy_bytes */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_far_call(cpu, 0xF487U, 0x01B7U); /* sub_F487_01B7 */
    goto L_0ebf;
    { uint16_t _ea = (uint16_t)(0x746U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_0ebf:;
    { uint16_t _ea = (uint16_t)(0x770U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_0ec8:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_adc8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cmn_str_op(cpu, "movsb byte ptr es:[di], byte ptr [si]");
    cmn_wr8(cpu->cs, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->cs, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_str_op(cpu, "movsb byte ptr es:[di], byte ptr [si]");
    cmn_wr8(cpu->cs, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_adc8(cpu, cmn_rd8(cpu->cs, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_str_op(cpu, "movsb byte ptr es:[di], byte ptr [si]");
    cmn_wr8(cpu->cs, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->cs, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_str_op(cpu, "movsb byte ptr es:[di], byte ptr [si]");
    cpu->ax = (uint16_t)(cmn_pop(cpu));
    cmn_push(cpu, (uint16_t)(cpu->es));
    cmn_str_op(cpu, "movsb byte ptr es:[di], byte ptr [si]");
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cmn_str_op(cpu, "movsb byte ptr es:[di], byte ptr [si]");
    cmn_wr8(cpu->cs, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->cs, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_str_op(cpu, "movsb byte ptr es:[di], byte ptr [si]");
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cmn_str_op(cpu, "movsb byte ptr es:[di], byte ptr [si]");
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(0xA2EU)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x282EU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x282EU)), CMN_AH(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0xDAU)));
    cpu->cx = (uint16_t)(cmn_sub16(cpu, cpu->cx, cmn_rd16(cpu->ds, (uint16_t)0xA100U)));
    CMN_SET_HI(cpu->cx, (uint8_t)(cmn_or8(cpu, CMN_CH(cpu), cmn_rd8(cpu->cs, (uint16_t)(cpu->si)))));
    cmn_fpu_op(cpu, "fisubr dword ptr [bp + di]");
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_adc8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(0x2A2EU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0xDAU)));
    cpu->dx = (uint16_t)(cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x182EU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x182EU)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x1E2EU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x1E2EU)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x1C2EU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x1C2EU)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x202EU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x202EU)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x62EU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x62EU)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x282EU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x282EU)), CMN_AH(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x02U);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0xC2EU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0xC2EU)), CMN_AH(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0xDAU)));
    cpu->cx = (uint16_t)(cmn_sub16(cpu, cpu->cx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x2EU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x2EU)), CMN_AH(cpu))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AH(cpu), CMN_AL(cpu))));
    cmn_str_op(cpu, "stosw word ptr es:[di], ax");
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cpu->bp = (uint16_t)(cmn_or16(cpu, cpu->bp, cpu->bp));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cpu->bp = (uint16_t)(cmn_or16(cpu, cpu->bp, cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(0x8C2EU)));
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cpu->ax = (uint16_t)(cmn_xor16(cpu, cpu->ax, (uint16_t)0x8FEFU));
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cpu->ax = (uint16_t)(cmn_xor16(cpu, cpu->ax, (uint16_t)0x92EFU));
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cpu->ax = (uint16_t)(cmn_xor16(cpu, cpu->ax, (uint16_t)0x95EFU));
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cpu->ax = (uint16_t)(cmn_xor16(cpu, cpu->ax, (uint16_t)0x01EFU));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), CMN_CL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), CMN_CL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_or8(cpu, CMN_CL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->di)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), CMN_AH(cpu))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_EFAF_0000 @ EFAF:0000 (phys 0xEFAF0, 224 B, 70 insns)
 * @calls sub_EFD0_0000(EFD0:0000)
 */
uint16_t sub_EFAF_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0xC6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0010U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x300FU);
    if (!CMN_ZF(cpu)) goto L_0036;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xCAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xCCU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_0036:;
    { uint16_t _ea = (uint16_t)(0xCEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    if (!CMN_ZF(cpu)) goto L_004f;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (!CMN_ZF(cpu)) goto L_004f;
L_004a:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_00bf;
L_004f:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_006b;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xEFD0U, 0x0000U); /* sub_EFD0_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (CMN_ZF(cpu)) goto L_004a;
L_006b:;
    { uint16_t _ea = (uint16_t)(0xC6U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x800DU));
    { uint16_t _ea = (uint16_t)(0xC6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->di); cpu->si = (uint16_t)(cmn_rd16(cpu->ds, _ea)); cpu->es = cmn_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->es, (uint16_t)(cpu->si + 0x2U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->es, (uint16_t)(cpu->si + 0x4U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0xC6U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0xAU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0xEU), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0400U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0xEU), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    { uint16_t _ea = (uint16_t)(0xC6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_00bf:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_indirect_call(cpu, (uint32_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x182EU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x182EU)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x102EU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x102EU)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si - 0xD2U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si - 0xD2U)), CMN_AH(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_EFBD_0000 @ EFBD:0000 (phys 0xEFBD0, 192 B, 67 insns)
 */
uint16_t sub_EFBD_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0xA8U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0xACU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_0060;
    { uint16_t _ea = (uint16_t)(0xB0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (CMN_CF(cpu)) goto L_0060;
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    { uint16_t _ea = (uint16_t)(0xB4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0xACU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_0060;
    { uint16_t _ea = (uint16_t)(0xB0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    { uint16_t _ea = (uint16_t)(0xB4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
L_0060:;
    { uint16_t _ea = (uint16_t)(0xA8U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0xEU), (uint16_t)((uint16_t)0x0001U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0xA8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0010U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x300FU);
    if (!CMN_ZF(cpu)) goto L_00a2;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xB8U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xBAU)));
    { uint16_t _ea = (uint16_t)(0xA8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
L_00a2:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_adc8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_str_op(cpu, "movsb byte ptr es:[di], byte ptr [si]");
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cmn_str_op(cpu, "movsb byte ptr es:[di], byte ptr [si]");
    cmn_wr8(cpu->cs, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->cs, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_str_op(cpu, "movsb byte ptr es:[di], byte ptr [si]");
    cmn_wr8(cpu->cs, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->cs, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_str_op(cpu, "movsb byte ptr es:[di], byte ptr [si]");
    cmn_wr8(cpu->cs, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->cs, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_str_op(cpu, "movsb byte ptr es:[di], byte ptr [si]");
    return cpu->ax;
}

/**
 * @brief sub_EFC9_0000 @ EFC9:0000 (phys 0xEFC90, 112 B, 36 insns)
 * @calls sub_F487_01ED(F487:01ED), sub_EFAF_0000(EFAF:0000), sub_F487_01B7(F487:01B7), vrtx_sleep_80ms(EFEB:060D)
 */
uint16_t sub_EFC9_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
L_0005:;
    cmn_far_call(cpu, 0xF487U, 0x01EDU); /* sub_F487_01ED */
    { uint16_t _ea = (uint16_t)(0x5EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0019;
L_0014:;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_0059;
L_0019:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xEFAFU, 0x0000U); /* sub_EFAF_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_004f;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x5EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0014;
    cmn_far_call(cpu, 0xF487U, 0x01B7U); /* sub_F487_01B7 */
    cmn_far_call(cpu, 0xEFEBU, 0x060DU); /* vrtx_sleep_80ms */
    goto L_0005;
L_004f:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
L_0059:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0xDAU)));
    cpu->di = (uint16_t)(cmn_sub16(cpu, cpu->di, cpu->di));
    return cpu->ax;
}

/**
 * @brief sub_EFD0_0000 @ EFD0:0000 (phys 0xEFD00, 432 B, 57 insns)
 */
uint16_t sub_EFD0_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x98U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x94U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_0075;
    { uint16_t _ea = (uint16_t)(0x9CU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_004d;
L_0026:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x94U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
L_0035:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si + 0x2U)));
    { uint16_t _ea = (uint16_t)(0x94U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    goto L_008f;
L_004d:;
    { uint16_t _ea = (uint16_t)(0x98U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0xA0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_008c;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0xA0U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_0035;
L_0075:;
    { uint16_t _ea = (uint16_t)(0x98U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x94U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_0026;
L_008c:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
L_008f:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->si), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x82EU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x82EU)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x42EU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x42EU)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x2EU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x2EU)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si - 0xD2U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si - 0xD2U)), CMN_AH(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_0000 @ FAD2:0000 (phys 0xFAD20, 81 B, 30 insns)
 * @calls switch_rom_bank(EFEB:0638)
 */
uint16_t sub_FAD2_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xD70U)));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cmn_rd16(cpu->cs, (uint16_t)(0xD6CU))));
    cpu->es = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xD6EU)));
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x12U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x14U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_0051 @ FAD2:0051 (phys 0xFAD71, 52 B, 22 insns)
 * @calls switch_rom_bank(EFEB:0638), meas_fpu_scale_and_compare:(B4CD:07EF)
 */
uint16_t sub_FAD2_0051(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xB4CDU, 0x07EFU); /* meas_fpu_scale_and_compare: */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_0085 @ FAD2:0085 (phys 0xFADA5, 78 B, 30 insns)
 * @calls vrtx_lock(EFEB:07BD), ipc_send_msg(F2EB:029D), vrtx_unlock(EFEB:07C3)
 */
uint16_t sub_FAD2_0085(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x007AU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x7AU), (uint16_t)((uint16_t)0xF000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x78U), (uint16_t)((uint16_t)0x0003U));
    cmn_far_call(cpu, 0xEFEBU, 0x07BDU); /* vrtx_lock */
    { uint16_t _ea = (uint16_t)(0xD72U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_00c8;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x007AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x7AU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xD76U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF2EBU, 0x029DU); /* ipc_send_msg */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0xD72U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
L_00c8:;
    cmn_far_call(cpu, 0xEFEBU, 0x07C3U); /* vrtx_unlock */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_00D3 @ FAD2:00D3 (phys 0xFADF3, 57 B, 23 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_9cba_1b1b(9CBA:1B1B)
 */
uint16_t sub_FAD2_00D3(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x9CBAU, 0x1B1BU); /* b1_9cba_1b1b */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_010C @ FAD2:010C (phys 0xFAE2C, 61 B, 25 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_c190_0d98(C190:0D98)
 */
uint16_t sub_FAD2_010C(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xC190U, 0x0D98U); /* b1_c190_0d98 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_0149 @ FAD2:0149 (phys 0xFAE69, 57 B, 23 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_c52b_1442(C52B:1442)
 */
uint16_t sub_FAD2_0149(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xC52BU, 0x1442U); /* b1_c52b_1442 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_0182 @ FAD2:0182 (phys 0xFAEA2, 57 B, 23 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_a317_175b(A317:175B)
 */
uint16_t sub_FAD2_0182(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xA317U, 0x175BU); /* b1_a317_175b */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_01BB @ FAD2:01BB (phys 0xFAEDB, 66 B, 26 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_c190_0d39(C190:0D39)
 */
uint16_t sub_FAD2_01BB(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xC190U, 0x0D39U); /* b1_c190_0d39 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_01FD @ FAD2:01FD (phys 0xFAF1D, 66 B, 26 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_c190_0b2b(C190:0B2B)
 */
uint16_t sub_FAD2_01FD(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xC190U, 0x0B2BU); /* b1_c190_0b2b */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_023F @ FAD2:023F (phys 0xFAF5F, 78 B, 30 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_c190_0b6c(C190:0B6C)
 */
uint16_t sub_FAD2_023F(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xC190U, 0x0B6CU); /* b1_c190_0b6c */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_028D @ FAD2:028D (phys 0xFAFAD, 66 B, 26 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_c190_0c44(C190:0C44)
 */
uint16_t sub_FAD2_028D(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xC190U, 0x0C44U); /* b1_c190_0c44 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_02CF @ FAD2:02CF (phys 0xFAFEF, 60 B, 24 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_c190_07ed(C190:07ED)
 */
uint16_t sub_FAD2_02CF(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xC190U, 0x07EDU); /* b1_c190_07ed */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_030B @ FAD2:030B (phys 0xFB02B, 52 B, 22 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_c190_0dfa(C190:0DFA)
 */
uint16_t sub_FAD2_030B(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xC190U, 0x0DFAU); /* b1_c190_0dfa */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_033F @ FAD2:033F (phys 0xFB05F, 52 B, 22 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_ab45_0bae(AB45:0BAE)
 */
uint16_t sub_FAD2_033F(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xAB45U, 0x0BAEU); /* b1_ab45_0bae */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_0373 @ FAD2:0373 (phys 0xFB093, 61 B, 25 insns)
 * @calls switch_rom_bank(EFEB:0638), param_db_set:(AAE8:0040)
 */
uint16_t sub_FAD2_0373(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xAAE8U, 0x0040U); /* param_db_set: */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_03B0 @ FAD2:03B0 (phys 0xFB0D0, 57 B, 23 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_cd11_06d9(CD11:06D9)
 */
uint16_t sub_FAD2_03B0(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xCD11U, 0x06D9U); /* b1_cd11_06d9 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_03E9 @ FAD2:03E9 (phys 0xFB109, 57 B, 23 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_cd11_0709(CD11:0709)
 */
uint16_t sub_FAD2_03E9(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xCD11U, 0x0709U); /* b1_cd11_0709 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_0422 @ FAD2:0422 (phys 0xFB142, 57 B, 23 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_cd11_06f5(CD11:06F5)
 */
uint16_t sub_FAD2_0422(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xCD11U, 0x06F5U); /* b1_cd11_06f5 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_045B @ FAD2:045B (phys 0xFB17B, 57 B, 23 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_cd11_06bd(CD11:06BD)
 */
uint16_t sub_FAD2_045B(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xCD11U, 0x06BDU); /* b1_cd11_06bd */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_0494 @ FAD2:0494 (phys 0xFB1B4, 51 B, 21 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_a261_071f(A261:071F)
 */
uint16_t sub_FAD2_0494(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xA261U, 0x071FU); /* b1_a261_071f */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_04C7 @ FAD2:04C7 (phys 0xFB1E7, 60 B, 24 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_86ec_0000(86EC:0000)
 */
uint16_t sub_FAD2_04C7(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x86ECU, 0x0000U); /* b1_86ec_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_0503 @ FAD2:0503 (phys 0xFB223, 57 B, 23 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_c7bf_107d(C7BF:107D)
 */
uint16_t sub_FAD2_0503(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xC7BFU, 0x107DU); /* b1_c7bf_107d */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_053C @ FAD2:053C (phys 0xFB25C, 63 B, 25 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_aa85_0000(AA85:0000)
 */
uint16_t sub_FAD2_053C(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xAA85U, 0x0000U); /* b1_aa85_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_057B @ FAD2:057B (phys 0xFB29B, 80 B, 34 insns)
 * @calls switch_rom_bank(EFEB:0638), memcpy_ds(F9A4:0000), b1_85ed_0317(85ED:0317)
 */
uint16_t sub_FAD2_057B(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0xAU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF9A4U, 0x0000U); /* memcpy_ds */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_far_call(cpu, 0x85EDU, 0x0317U); /* b1_85ed_0317 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0022U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_05CB @ FAD2:05CB (phys 0xFB2EB, 63 B, 25 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_8b51_1e94(8B51:1E94)
 */
uint16_t sub_FAD2_05CB(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x8B51U, 0x1E94U); /* b1_8b51_1e94 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_060A @ FAD2:060A (phys 0xFB32A, 223 B, 82 insns)
 * @calls sub_FAD2_0503(FAD2:0503), trampoline_b1_aae8_0009(EEB5:0000), switch_rom_bank(EFEB:0638), b1_cef6_06c2(CEF6:06C2), touch_ui_cef6_0490(CEF6:0490), touch_ui_cef6_04b3(CEF6:04B3), sub_FAD2_0728(FAD2:0728), sub_FAD2_04C7(FAD2:04C7)
 */
uint16_t sub_FAD2_060A(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x002EU));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0008U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_061b;
    goto L_06e3;
L_061b:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0624;
    goto L_06e3;
L_0624:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xFAD2U, 0x0503U); /* sub_FAD2_0503 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEEB5U, 0x0000U); /* trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEEB5U, 0x0000U); /* trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_06e3;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0088U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_06e3;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xCEF6U, 0x06C2U); /* b1_cef6_06c2 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_far_call(cpu, 0xCEF6U, 0x0490U); /* touch_ui_cef6_0490 */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xCEF6U, 0x04B3U); /* touch_ui_cef6_04b3 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_06d8;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xFAD2U, 0x0728U); /* sub_FAD2_0728 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_06c1;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)(cpu->ax));
    goto L_06c6;
L_06c1:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)((uint16_t)0x0002U));
L_06c6:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)((uint16_t)0x0034U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xFAD2U, 0x04C7U); /* sub_FAD2_04C7 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_06d8:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_06e3:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_06E9 @ FAD2:06E9 (phys 0xFB409, 63 B, 25 insns)
 * @calls switch_rom_bank(EFEB:0638), b1_c190_040c(C190:040C)
 */
uint16_t sub_FAD2_06E9(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xC190U, 0x040CU); /* b1_c190_040c */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_0728 @ FAD2:0728 (phys 0xFB448, 1080 B, 50 insns)
 */
uint16_t sub_FAD2_0728(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->bx = (uint16_t)((uint16_t)0x0744U);
    cpu->cx = (uint16_t)((uint16_t)0x001BU);
L_0736:;
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) goto L_0736;
    if (CMN_ZF(cpu)) goto L_0742;
    cmn_tail_jump(cpu, 0xFAD2U, 0x0B57U); return cpu->ax;
L_0742:;
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x36U)))); return cpu->ax;
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_CL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_CL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_AH(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_CH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_CH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), CMN_CH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(0x2F00U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(0x2F00U)), CMN_CH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_DH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_DH(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_DH(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_DH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_DH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), CMN_DH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)), CMN_DH(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_CL(cpu))));
    cpu->sp = (uint16_t)(cmn_dec16(cpu, cpu->sp));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), CMN_CL(cpu))));
    cmn_push(cpu, (uint16_t)((uint16_t)0x6900U));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_CH(cpu))));
    cpu->ax = (uint16_t)(cmn_imul16_imm(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), (int16_t)108));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), CMN_CH(cpu))));
    cmn_misc_op(cpu, "outsb dx, byte ptr [si]");
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)), CMN_CH(cpu))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint16_t)(cmn_sbb16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->cx)));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_xor8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_CL(cpu))));
    CMN_SET_LO(cpu->dx, (uint8_t)((uint8_t)0x07U));
    cmn_misc_op(cpu, "invd");
    cmn_misc_op(cpu, "lahf");
    cmn_wr16(cpu->ds, (uint16_t)(0x490AU), (uint16_t)(cmn_or16(cpu, cmn_rd16(cpu->ds, (uint16_t)(0x490AU)), cpu->bp)));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_or8(cpu, CMN_CL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0xAU)))));
    cpu->cx = (uint16_t)((uint16_t)(cpu->bp + cpu->si));
    cmn_misc_op(cpu, "aad 0xa");
    cmn_misc_op(cpu, "aad 0xa");
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x8U), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x8U)), CMN_BL(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_0B60 @ FAD2:0B60 (phys 0xFB880, 200 B, 65 insns)
 * @calls trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t sub_FAD2_0B60(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xD80U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(0xD84U))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xD86U)));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEEB5U, 0x0000U); /* trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0bba;
    { uint16_t _ea = (uint16_t)(0xD80U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xD8CU)));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->si + 0xD9EU)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0xD88U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xD8AU)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    goto L_0c22;
L_0bba:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xD8CU)));
    cpu->si = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(0xD80U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xD8CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD9EU)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(cpu->si + 0xD9EU)));
    if (!CMN_ZF(cpu)) goto L_0bff;
    cpu->di = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xD80U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xD8CU)));
    cpu->di = (uint16_t)(cpu->ax);
    (void)cmn_sub16(cpu, cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0xDA2U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0bff;
    cpu->di = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xD80U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    goto L_0c24;
L_0bff:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xD8CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->si = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0xD9EU)));
    cpu->si = (uint16_t)(cmn_shl16(cpu, cpu->si, (uint8_t)((uint16_t)0x0001U)));
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cmn_rd16(cpu->cs, (uint16_t)(0xD88U))));
    cpu->es = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xD8AU)));
    { uint16_t _ea = (uint16_t)(0xD80U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
L_0c22:;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
L_0c24:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_0C28 @ FAD2:0C28 (phys 0xFB948, 16 B, 10 insns)
 */
uint16_t sub_FAD2_0C28(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xD80U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_0C38 @ FAD2:0C38 (phys 0xFB958, 246 B, 82 insns)
 * @calls param_db_get:(AAE8:0009), switch_rom_bank(EFEB:0638), b1_cdcc_0222(CDCC:0222), meas_ui_bb1f_0000(BB1F:0000)
 */
uint16_t sub_FAD2_0C38(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0xD80U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0xD8EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xAAE8U, 0x0009U); /* param_db_get: */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_0c6c:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0009U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0cbd;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xD8CU)));
    cpu->di = (uint16_t)(cpu->ax);
    (void)cmn_sub16(cpu, cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0xDA0U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0ca4;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0xD8CU)));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->si + 0xD9EU)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0xD88U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xD8AU)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
L_0ca4:;
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0xD84U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0xD86U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_0c6c;
L_0cbd:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xCDCCU, 0x0222U); /* b1_cdcc_0222 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xCDCCU, 0x0222U); /* b1_cdcc_0222 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->si));
    { uint16_t _ea = (uint16_t)(0xD92U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0xD96U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0xD9AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xBB1FU, 0x0000U); /* meas_ui_bb1f_0000 */
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FAD2_0D2E @ FAD2:0D2E (phys 0xFBA4E, 178 B, 76 insns)
 * @calls switch_rom_bank(EFEB:0638)
 */
uint16_t sub_FAD2_0D2E(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_indirect_call(cpu, (uint32_t)(cmn_rd32(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_indirect_call(cpu, (uint32_t)(cmn_rd32(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x4A01U))));
    cmn_misc_op(cpu, "das");
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cpu->bx = (uint16_t)(cmn_dec16(cpu, cpu->bx));
    /* nop */
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x97U)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x4128U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x4128U)), CMN_AH(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), CMN_AH(cpu))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_and16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->ax)));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0xF4U);
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_and16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->ax)));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0xE2U);
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_and16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->ax)));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x06U);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x31U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x31U)), CMN_BL(cpu))));
    cmn_fpu_op(cpu, "fiadd word ptr [bx + si]");
    cmn_misc_op(cpu, "insw word ptr es:[di], dx");
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_xor8(cpu, CMN_AH(cpu), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x32U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x32U)), CMN_CH(cpu))));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U)) goto L_0d9c;
L_0d9c:;
    cmn_misc_op(cpu, "insw word ptr es:[di], dx");
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_xor8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(0x100U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(0x100U)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_FBB0_0000 @ FBB0:0000 (phys 0xFBB00, 36 B, 18 insns)
 * @calls sub_F2EB_0549(F2EB:0549)
 */
uint16_t sub_FBB0_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x007AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x002CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0549U); /* sub_F2EB_0549 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x24EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FBB0_0024 @ FBB0:0024 (phys 0xFBB24, 36 B, 18 insns)
 * @calls sub_F2EB_0549(F2EB:0549)
 */
uint16_t sub_FBB0_0024(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x002DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0549U); /* sub_F2EB_0549 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x252U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FBB0_0048 @ FBB0:0048 (phys 0xFBB48, 36 B, 18 insns)
 * @calls sub_F2EB_0549(F2EB:0549)
 */
uint16_t sub_FBB0_0048(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x002EU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0549U); /* sub_F2EB_0549 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x256U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FBB0_006C @ FBB0:006C (phys 0xFBB6C, 32 B, 16 insns)
 * @calls sub_F2EB_0575(F2EB:0575)
 */
uint16_t sub_FBB0_006C(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x002FU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0575U); /* sub_F2EB_0575 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x25AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief task08_dsy_manager @ FBB0:008C (phys 0xFBB8C, 500 B, 167 insns)
 * @calls sub_F0BB_0034(F0BB:0034), vrtx_qwait(EFEB:07A1), sub_FAD2_0C38(FAD2:0C38), switch_rom_bank(EFEB:0638), touch_ui_d336_0395(D336:0395), sub_FBD8_0891(FBD8:0891), memcpy_ds(F9A4:0000), touch_ui_d09e_0000(D09E:0000), ... (+1 more)
 */
uint16_t task08_dsy_manager(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0012U));
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0xCE00U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF0BBU, 0x0034U); /* sub_F0BB_0034 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x25EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x262U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(0x266U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_far_call(cpu, 0xFAD2U, 0x0C38U); /* sub_FAD2_0C38 */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_00cb:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0064U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_00f0;
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x26AU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x26CU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_00cb;
L_00f0:;
    { uint16_t _ea = (uint16_t)(0x26EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_00fe:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0006U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0107;
    goto L_0243;
L_0107:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xD336U, 0x0395U); /* touch_ui_d336_0395 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x272U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x274U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
L_014c:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    if (CMN_ZF(cpu)) goto L_015f;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0006U)));
    goto L_014c;
L_015f:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x27CU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(0x276U))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x278U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x27AU)));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x25EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xFBD8U, 0x0891U); /* sub_FBD8_0891 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x12U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x27CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x276U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x278U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0x0000U));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x272U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x274U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
L_01d7:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    if (CMN_ZF(cpu)) goto L_0231;
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cmn_far_call(cpu, 0xF9A4U, 0x0000U); /* memcpy_ds */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xD09EU, 0x0000U); /* touch_ui_d09e_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0006U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0006U)));
    goto L_01d7;
L_0231:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_00fe;
L_0243:;
    cmn_far_call(cpu, 0xFBD8U, 0x0000U); /* sub_FBD8_0000 */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    /* nop */
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x97U)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x2FU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x2FU)), CMN_CL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cpu->dx = (uint16_t)(cmn_dec16(cpu, cpu->dx));
    cmn_misc_op(cpu, "das");
    cmn_push(cpu, (uint16_t)(cpu->es));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x2FU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x2FU)), CMN_CL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cpu->dx = (uint16_t)(cmn_dec16(cpu, cpu->dx));
    cmn_misc_op(cpu, "das");
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->si))));
    { uint16_t _tmp = cpu->di; cpu->di = (uint16_t)(cpu->ax); cpu->ax = (uint16_t)(_tmp); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si - 0x68FCU), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si - 0x68FCU)), CMN_CL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_CL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x2FU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x2FU)), CMN_CL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cpu->sp = (uint16_t)(cmn_pop(cpu));
    cpu->sp = (uint16_t)(cmn_xor16(cpu, cpu->sp, cpu->dx));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di - 0x6706U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di - 0x6706U)), CMN_DH(cpu))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x2FU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x2FU)), cpu->cx)));
    cmn_push(cpu, (uint16_t)(cpu->es));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_CL(cpu))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_FBD8_0000 @ FBD8:0000 (phys 0xFBD80, 816 B, 258 insns)
 * @calls sub_FBD8_085E(FBD8:085E), sub_F2EB_0000(F2EB:0000), vrtx_unlock(EFEB:07C3), switch_rom_bank(EFEB:0638), touch_ui_d2d7_0000(D2D7:0000), str_ncopy(F98B:00C1), touch_ui_d09e_0000(D09E:0000), sub_FBD8_0330(FBD8:0330), ... (+8 more)
 */
uint16_t sub_FBD8_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x00A4U));
    { uint16_t _ea = (uint16_t)(0x8C2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x8C6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x8CAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_far_call(cpu, 0xFBD8U, 0x085EU); /* sub_FBD8_085E */
L_0029:;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x007AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x7AU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x8CEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF2EBU, 0x0000U); /* sub_F2EB_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x78U)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0006U);
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_0051;
    goto L_02d5;
L_0051:;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x5AU)))); return cpu->ax;
    cmn_str_op(cpu, "cmpsw word ptr [si], word ptr es:[di]");
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x1U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x1U)), CMN_AL(cpu))));
    cmn_push(cpu, (uint16_t)((uint16_t)0x2D00U));
    CMN_SET_HI(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CH(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x2U)))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x7BDU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x7BDU)), CMN_BL(cpu))));
    cmn_tail_jump(cpu, 0xFBD8U, 0x005CU); return cpu->ax;
    { uint16_t _ea = (uint16_t)(0x8C6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_far_call(cpu, 0xEFEBU, 0x07C3U); /* vrtx_unlock */
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xA4U), (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xD2D7U, 0x0000U); /* touch_ui_d2d7_0000 */
L_008f:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xA4U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x8D2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    goto L_02d5;
    { uint16_t _ea = (uint16_t)(0x8CAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)((uint16_t)0x006EU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x8D8U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x8D6U))));
    cmn_far_call(cpu, 0xF98BU, 0x00C1U); /* str_ncopy */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xA4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x8DCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x8DAU))));
    cmn_far_call(cpu, 0xD09EU, 0x0000U); /* touch_ui_d09e_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_00f0:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xA4U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_02d5;
    cpu->ax = (uint16_t)((uint16_t)0x00DCU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x74U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x76U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x8D8U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x8D6U))));
    cmn_far_call(cpu, 0xF98BU, 0x00C1U); /* str_ncopy */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xA4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x8DCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x8DAU))));
    cmn_far_call(cpu, 0xD09EU, 0x0000U); /* touch_ui_d09e_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_008f;
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x7AU));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x7EU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x7CU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x7EU); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x8DEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si + 0x6U)));
    if (!CMN_ZF(cpu)) goto L_0176;
    { uint16_t _ea = (uint16_t)(0x8E2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si + 0x8U)));
    if (!CMN_ZF(cpu)) goto L_0176;
    { uint16_t _ea = (uint16_t)(0x8E6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    goto L_0198;
L_0176:;
    { uint16_t _ea = (uint16_t)(0x8E6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x7EU); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x8DEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si + 0x6U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x8E2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si + 0x8U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
L_0198:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x7EU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U))));
    cmn_far_call(cpu, 0xFBD8U, 0x0330U); /* sub_FBD8_0330 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_far_call(cpu, 0xEFEBU, 0x07BDU); /* vrtx_lock */
    { uint16_t _ea = (uint16_t)(0x8EAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0015U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_01c3;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_01c3:;
    { uint16_t _ea = (uint16_t)(0x8EEU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x8EAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (!CMN_ZF(cpu)) goto L_01e6;
    { uint16_t _ea = (uint16_t)(0x8EEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0015U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_01e6;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_01e6:;
    { uint16_t _ea = (uint16_t)(0x8EAU); cpu->bx = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x8F2U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x8F4U)));
    { uint16_t _ea = (uint16_t)(0x8DEU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x8ECU)));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x8F2U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x8F4U)));
    { uint16_t _ea = (uint16_t)(0x8E2U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x07C3U); /* vrtx_unlock */
    goto L_02d5;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xA4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xD222U, 0x0000U); /* Free */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_far_call(cpu, 0xD2D7U, 0x0000U); /* touch_ui_d2d7_0000 */
    goto L_00f0;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xA4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xD222U, 0x0000U); /* Free */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_00f0;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xA4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x9EU), (uint16_t)((uint16_t)0x0034U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_02a0;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xCDCCU, 0x00D3U); /* touch_ui_cdcc_00d3 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x9CU), (uint16_t)((uint16_t)0x0005U));
    goto L_02b6;
L_02a0:;
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xCDCCU, 0x0EF8U); /* touch_ui_cdcc_0ef8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (CMN_ZF(cpu)) goto L_02c4;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x9CU), (uint16_t)((uint16_t)0x0002U));
L_02b6:;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA2U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_02c4:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xA4U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_far_call(cpu, 0xFAD2U, 0x0085U); /* sub_FAD2_0085 */
L_02d5:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x7AU)), (uint16_t)0xF000U);
    if (CMN_ZF(cpu)) goto L_02e7;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x7AU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0704U); /* vrtx_qsignal */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_02e7:;
    cmn_far_call(cpu, 0xEFEBU, 0x07BDU); /* vrtx_lock */
    { uint16_t _ea = (uint16_t)(0x8C6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0322;
    { uint16_t _ea = (uint16_t)(0x8C2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0322;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cmn_far_call(cpu, 0xEFEBU, 0x07C3U); /* vrtx_unlock */
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x0912U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0xF00CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x029DU); /* ipc_send_msg */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_02e7;
L_0322:;
    cmn_far_call(cpu, 0xEFEBU, 0x07C3U); /* vrtx_unlock */
    goto L_0029;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FBD8_0330 @ FBD8:0330 (phys 0xFC0B0, 763 B, 283 insns)
 * @calls switch_rom_bank(EFEB:0638), touch_ui_d336_0182(D336:0182), Free(D222:0000), ipc_send_msg(F2EB:029D), sub_F2EB_0000(F2EB:0000), sub_FAD2_0085(FAD2:0085), trampoline_b1_aae8_0009(EEB5:0000), touch_ui_cdcc_0137(CDCC:0137), ... (+1 more)
 */
uint16_t sub_FBD8_0330(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0064U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x5EU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x5CU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x5AU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x54U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x52U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x50U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4EU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4CU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xD336U, 0x0182U); /* touch_ui_d336_0182 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x002AU));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_03a1;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_03c6;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0009U);
    if (CMN_ZF(cpu)) goto L_03c6;
L_03a1:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xD222U, 0x0000U); /* Free */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_03c6:;
    { uint16_t _ea = (uint16_t)(0x8F6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_03fa;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)), (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_03fa;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU))));
    if (!CMN_ZF(cpu)) goto L_03e3;
    goto L_0625;
L_03e3:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->cs, (uint16_t)(0x8FCU)));
    if (!CMN_ZF(cpu)) goto L_03fa;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(0x8FAU)));
    if (!CMN_ZF(cpu)) goto L_03fa;
    goto L_0625;
L_03fa:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->cs, (uint16_t)(0x8FCU)));
    if (!CMN_ZF(cpu)) goto L_0411;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(0x8FAU)));
    if (!CMN_ZF(cpu)) goto L_0411;
    goto L_0625;
L_0411:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU))));
    if (CMN_ZF(cpu)) goto L_041c;
    goto L_0560;
L_041c:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0012U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0425;
    goto L_0560;
L_0425:;
    { uint16_t _ea = (uint16_t)(0x8CEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)((uint16_t)0xF00AU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)((uint16_t)0x0015U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x8FEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0xF00AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x029DU); /* ipc_send_msg */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x8FEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF2EBU, 0x0000U); /* sub_F2EB_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xD222U, 0x0000U); /* Free */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_far_call(cpu, 0xFAD2U, 0x0085U); /* sub_FAD2_0085 */
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), (uint16_t)0x0000U);
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_04b7;
    goto L_0625;
L_04b7:;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x56U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000BU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEEB5U, 0x0000U); /* trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_0512;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)));
    if (!CMN_ZF(cpu)) goto L_04e0;
    goto L_0625;
L_04e0:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x44U), (uint16_t)((uint16_t)0x0038U));
L_04e5:;
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3CU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x48U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xCDCCU, 0x0137U); /* touch_ui_cdcc_0137 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_0625;
L_0512:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x58U), (uint16_t)((uint16_t)0x0000U));
L_0517:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U)));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0538;
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U)));
    cpu->si = (uint16_t)(cmn_shl16(cpu, cpu->si, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cpu->bp);
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ds = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cpu->si));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di - 0x10U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)));
    if (CMN_ZF(cpu)) goto L_0538;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x58U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U)))));
    goto L_0517;
L_0538:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U)));
    if (!CMN_ZF(cpu)) goto L_0548;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x58U), (uint16_t)((uint16_t)0x0000U));
    goto L_054b;
L_0548:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x58U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U)))));
L_054b:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x44U), (uint16_t)((uint16_t)0x0038U));
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U)));
    cpu->si = (uint16_t)(cmn_shl16(cpu, cpu->si, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cpu->bp);
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ds = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cpu->si));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di - 0x10U)));
    goto L_04e5;
L_0560:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU))));
    if (!CMN_ZF(cpu)) goto L_056b;
    goto L_0625;
L_056b:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0574;
    goto L_0600;
L_0574:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5EU)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU))));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x902U)));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x904U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU)));
    cmn_misc_op(cpu, "cdq");
    cmn_idiv16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x902U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->di));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x62U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4CU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU))));
    if (!CMN_ZF(cpu)) goto L_05b4;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x62U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    goto L_05f6;
L_05b4:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4CU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4CU); cpu->bx = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_indirect_call(cpu, (uint32_t)(cmn_rd32(cpu->es, (uint16_t)(cpu->bx + 0xAU))));
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x62U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU))));
L_05f6:;
    cmn_far_call(cpu, 0xFBD8U, 0x062BU); /* sub_FBD8_062B */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    goto L_0620;
L_0600:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)), (uint16_t)0xFFFFU);
    if (!CMN_ZF(cpu)) goto L_0611;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4CU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x12U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x10U), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), cpu->ax)));
    goto L_0620;
L_0611:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)), (uint16_t)0xFFFEU);
    if (!CMN_ZF(cpu)) goto L_0620;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4CU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x12U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x10U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), cpu->ax)));
L_0620:;
    cmn_far_call(cpu, 0xFAD2U, 0x0085U); /* sub_FAD2_0085 */
L_0625:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FBD8_062B @ FBD8:062B (phys 0xFC3AB, 563 B, 187 insns)
 * @calls switch_rom_bank(EFEB:0638), Free(D222:0000), sub_FBD8_0891(FBD8:0891), touch_ui_d09e_0000(D09E:0000)
 */
uint16_t sub_FBD8_062B(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    if (!CMN_ZF(cpu)) goto L_0640;
    goto L_06e4;
L_0640:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xD222U, 0x0000U); /* Free */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x906U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xFBD8U, 0x0891U); /* sub_FBD8_0891 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x90AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x38U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3AU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xD09EU, 0x0000U); /* touch_ui_d09e_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_06e4:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U))));
    if (!CMN_ZF(cpu)) goto L_0744;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0707;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)), (uint16_t)0x0009U);
    if (CMN_ZF(cpu)) goto L_0707;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)), (uint16_t)0x0006U);
    if (CMN_ZF(cpu)) goto L_0707;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)), (uint16_t)0x0007U);
    if (!CMN_ZF(cpu)) goto L_071c;
L_0707:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)), (uint16_t)0x0001U);
    if (CMN_ZF(cpu)) goto L_071c;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)), (uint16_t)0x0002U);
    if (CMN_ZF(cpu)) goto L_071c;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)), (uint16_t)0x0003U);
    if (CMN_ZF(cpu)) goto L_071c;
    goto L_0828;
L_071c:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xD222U, 0x0000U); /* Free */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_0828;
L_0744:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x90AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2AU)));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->es, (uint16_t)(cpu->si + 0x6U)));
    if (!CMN_ZF(cpu)) goto L_0772;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si + 0x4U)));
    if (!CMN_ZF(cpu)) goto L_0772;
    { uint16_t _ea = (uint16_t)(0x90EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    (void)cmn_sub16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    if (!CMN_ZF(cpu)) goto L_0772;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (CMN_ZF(cpu)) goto L_071c;
L_0772:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xD222U, 0x0000U); /* Free */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x906U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xFBD8U, 0x0891U); /* sub_FBD8_0891 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x90AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2EU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x30U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xD09EU, 0x0000U); /* touch_ui_d09e_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    { uint16_t _ea = (uint16_t)(0x90EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
L_0828:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_0858;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xD222U, 0x0000U); /* Free */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_0858:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FBD8_085E @ FBD8:085E (phys 0xFC5DE, 51 B, 20 insns)
 */
uint16_t sub_FBD8_085E(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x8E6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    { uint16_t _ea = (uint16_t)(0x8E2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x8DEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    { uint16_t _ea = (uint16_t)(0x8EEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x8EAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_FBD8_0891 @ FBD8:0891 (phys 0xFC611, 4096 B, 65 insns)
 * @calls sub_F0BB_01A7(F0BB:01A7), fatal_panic_vector(FFFF:0005)
 */
uint16_t sub_FBD8_0891(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xF0BBU, 0x01A7U); /* sub_F0BB_01A7 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->dx));
    if (!CMN_ZF(cpu)) goto L_08b6;
    cmn_far_call(cpu, 0xFFFFU, 0x0005U); /* fatal_panic_vector */
L_08b6:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_misc_op(cpu, "bound ax, dword ptr [bx + si]");
    cpu->sp = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->si), (uint16_t)(cmn_xor16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->si)), cpu->bx)));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x26U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x26U)), CMN_CL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cpu->sp = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x68FCU), (uint16_t)(cmn_xor16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si - 0x68FCU)), cpu->dx)));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x31U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x31U)), CMN_BL(cpu))));
    cmn_misc_op(cpu, "aam 1");
    cpu->dx = (uint16_t)(cmn_dec16(cpu, cpu->dx));
    cmn_misc_op(cpu, "das");
    cpu->sp = (uint16_t)(cmn_pop(cpu));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x92U)));
    CMN_SET_HI(cpu->ax, (uint8_t)((uint8_t)0x5EU));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x31U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x31U)), CMN_BL(cpu))));
    cmn_misc_op(cpu, "pushaw");
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x31U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x31U)), CMN_BL(cpu))));
    cpu->sp = (uint16_t)(cmn_pop(cpu));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x31U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x31U)), CMN_BL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cpu->sp = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ds, (uint16_t)(0x5C00U), (uint16_t)(cmn_xor16(cpu, cmn_rd16(cpu->ds, (uint16_t)(0x5C00U)), cpu->ax)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_xor16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->cx)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x31U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x31U)), CMN_BL(cpu))));
    cmn_misc_op(cpu, "insb byte ptr es:[di], dx");
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->ax)));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x00U);
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x4FAU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x4FAU)), CMN_DH(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x2FU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x2FU)), CMN_CL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_xor8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cpu->dx = (uint16_t)(cmn_dec16(cpu, cpu->dx));
    cmn_misc_op(cpu, "das");
    cmn_misc_op(cpu, "cwde");
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x2FU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x2FU)), cpu->cx)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x31U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x31U)), CMN_BL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), CMN_DH(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_or8(cpu, CMN_AL(cpu), (uint8_t)0xF0U)));
    cmn_push(cpu, (uint16_t)(cpu->es));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    return cpu->ax;
}

