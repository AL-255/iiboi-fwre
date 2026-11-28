/**
 * @file hw_debugger_ext.c
 * @brief Tektronix 11801 Executive Processor (EXP Bank 0) — Low-Level Hardware Debugger & Memory/I/O Monitor (Complete).
 *
 * Complete C99 reconstruction of all remaining Hardware Debugger routines
 * in ROM 0x8D860..0x90F5F (U240/U230): action-list editor, save/recall,
 * single-shot/loop execution, and console monitor. Complements hw_debugger.c.
 *
 * Functions reconstructed in this module: 65
 */

#include "bank0_internal.h"

/**
 * @brief dbg_8d86_00b0 @ 8D86:00B0 (phys 0x8D910, 9B, 8 insns)
 * @address 8D86:00B0 (phys 0x8D910, 9 bytes, 8 insns)
 * @ghidra void FUN_8000_d910(void);
 */
uint16_t dbg_8d86_00b0(b0_cpu_t *cpu)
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
 * @brief dbg_8def_0000 @ 8DEF:0000 (phys 0x8DEF0, 70B, 30 insns)
 * @address 8DEF:0000 (phys 0x8DEF0, 70 bytes, 30 insns)
 * @ghidra ulong FUN_8000_def0(undefined2 param_1,int param_2,uint param_3);
 */
uint16_t dbg_8def_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->cx = (uint16_t)((uint16_t)0x000CU);
L_8DF07:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->dx = (uint16_t)(b0_rcl16(cpu, cpu->dx, (uint8_t)((uint8_t)0x01U)));
    if ((--cpu->cx, cpu->cx != 0U)) goto L_8DF07;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    cpu->dx = (uint16_t)(b0_and16(cpu, cpu->dx, (uint16_t)0xF000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    cpu->dx = (uint16_t)(b0_sub16(cpu, cpu->dx, cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_or16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), cpu->ax)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_or16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), cpu->dx)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_0046 @ 8DEF:0046 (phys 0x8DF36, 48B, 21 insns)
 * @address 8DEF:0046 (phys 0x8DF36, 48 bytes, 21 insns)
 * @ghidra void FUN_8000_df36(void);
 */
uint16_t dbg_8def_0046(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_8DF41:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0017U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_8DF60;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)(B0_CL(cpu))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x2DA6U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DA8U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_8DF41;
L_8DF60:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_01dc @ 8DEF:01DC (phys 0x8E0CC, 203B, 79 insns)
 * @address 8DEF:01DC (phys 0x8E0CC, 203 bytes, 79 insns)
 * @ghidra void FUN_8000_e0cc(undefined2 param_1,undefined4 param_2);
 * @calls common_sprintf_a(F8BE:0000), dbg_format_action_header(8DEF:0130), dbg_pad_line_spaces(8DEF:0076), dtex_91b6_05df(91B6:05DF)
 */
uint16_t dbg_8def_01dc(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0046U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x0130U); /* dbg_format_action_header */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2AU));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3EU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3CU), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xBU));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x42U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x40U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8E112;
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DB2U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DB4U)));
    goto L_8E11C;
L_8E112:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DB6U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DB8U)));
L_8E11C:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x46U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x44U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x14U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
L_8E12B:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_8E177;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x46U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x2FAEU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x3CU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x3EU)));
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x46U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x42U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x20U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_8E165;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x7EU);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_8E16B;
L_8E165:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x42U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2EU));
L_8E16B:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x42U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x42U)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x46U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x46U)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3EU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x3EU)), (uint16_t)0x0003U)));
    goto L_8E12B;
L_8E177:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x0076U); /* dbg_pad_line_spaces */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x91B6U, 0x05DFU); /* dtex_91b6_05df */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_02a7 @ 8DEF:02A7 (phys 0x8E197, 160B, 61 insns)
 * @address 8DEF:02A7 (phys 0x8E197, 160 bytes, 61 insns)
 * @ghidra void FUN_8000_e197(undefined2 param_1,undefined4 param_2);
 * @calls common_sprintf_a(F8BE:0000), dbg_format_action_header(8DEF:0130), dbg_pad_line_spaces(8DEF:0076), dtex_91b6_05df(91B6:05DF)
 */
uint16_t dbg_8def_02a7(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0042U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x0130U); /* dbg_format_action_header */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2EU));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x42U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x40U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8E1D2;
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DB2U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DB4U)));
    goto L_8E1DC;
L_8E1D2:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DB6U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DB8U)));
L_8E1DC:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x14U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
L_8E1EB:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_8E217;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0002U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x2FB3U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x40U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x42U)));
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x42U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x42U)), (uint16_t)0x0005U)));
    goto L_8E1EB;
L_8E217:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x0076U); /* dbg_pad_line_spaces */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x91B6U, 0x05DFU); /* dtex_91b6_05df */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_0347 @ 8DEF:0347 (phys 0x8E237, 192B, 69 insns)
 * @address 8DEF:0347 (phys 0x8E237, 192 bytes, 69 insns)
 * @ghidra void FUN_8000_e237(undefined2 param_1,undefined4 param_2);
 * @calls dbg_copy_bytes(8DEF:00A1), far_e082_0000(E082:0000), far_e091_0127(E091:0127), far_e125_0000(E125:0000), far_f0bb_032a(F0BB:032A)
 */
uint16_t dbg_8def_0347(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_8E287;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x14U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x12U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)));
    b0_far_call(cpu, 0xE125U, 0x0000U); /* far_e125_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000EU));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DB4U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DB2U)));
    b0_far_call(cpu, 0x8DEFU, 0x00A1U); /* dbg_copy_bytes */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_8E2F1;
L_8E287:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xE082U, 0x0000U); /* far_e082_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2E84U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2E82U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xE091U, 0x0127U); /* far_e091_0127 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->dx);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DB4U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DB2U)));
    b0_far_call(cpu, 0x8DEFU, 0x00A1U); /* dbg_copy_bytes */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_8E2F1:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_0407 @ 8DEF:0407 (phys 0x8E2F7, 192B, 69 insns)
 * @address 8DEF:0407 (phys 0x8E2F7, 192 bytes, 69 insns)
 * @ghidra void FUN_8000_e2f7(undefined2 param_1,undefined4 param_2);
 * @calls dbg_copy_words(8DEF:00C7), far_e082_0000(E082:0000), far_e091_0127(E091:0127), far_e125_009a(E125:009A), far_f0bb_032a(F0BB:032A)
 */
uint16_t dbg_8def_0407(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0014U));
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_8E347;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x14U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x12U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)));
    b0_far_call(cpu, 0xE125U, 0x009AU); /* far_e125_009a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000EU));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DB4U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DB2U)));
    b0_far_call(cpu, 0x8DEFU, 0x00C7U); /* dbg_copy_words */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_8E3B1;
L_8E347:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xE082U, 0x0000U); /* far_e082_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2E84U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2E82U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xE091U, 0x0127U); /* far_e091_0127 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->dx);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DB4U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DB2U)));
    b0_far_call(cpu, 0x8DEFU, 0x00C7U); /* dbg_copy_words */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_8E3B1:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_04c7 @ 8DEF:04C7 (phys 0x8E3B7, 163B, 60 insns)
 * @address 8DEF:04C7 (phys 0x8E3B7, 163 bytes, 60 insns)
 * @ghidra void FUN_8000_e3b7(undefined2 param_1,undefined4 param_2);
 * @calls dbg_fill_bytes(8DEF:00EF), far_e082_0000(E082:0000), far_e091_0127(E091:0127), far_e125_0136(E125:0136), far_f0bb_032a(F0BB:032A)
 */
uint16_t dbg_8def_04c7(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_8E3ED;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x14U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x12U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)));
    b0_far_call(cpu, 0xE125U, 0x0136U); /* far_e125_0136 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    goto L_8E435;
L_8E3ED:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xE082U, 0x0000U); /* far_e082_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2E84U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2E82U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xE091U, 0x0127U); /* far_e091_0127 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_8E435:
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DB8U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DB6U)));
    b0_far_call(cpu, 0x8DEFU, 0x00EFU); /* dbg_fill_bytes */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_056a @ 8DEF:056A (phys 0x8E45A, 157B, 56 insns)
 * @address 8DEF:056A (phys 0x8E45A, 157 bytes, 56 insns)
 * @ghidra void FUN_8000_e45a(undefined2 param_1,undefined4 param_2);
 * @calls dbg_fill_words(8DEF:010F), far_e082_0000(E082:0000), far_e091_0127(E091:0127), far_e125_01c3(E125:01C3), far_f0bb_032a(F0BB:032A)
 */
uint16_t dbg_8def_056a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_8E48D;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x14U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x12U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)));
    b0_far_call(cpu, 0xE125U, 0x01C3U); /* far_e125_01c3 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    goto L_8E4D5;
L_8E48D:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xE082U, 0x0000U); /* far_e082_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2E84U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2E82U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xE091U, 0x0127U); /* far_e091_0127 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_8E4D5:
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DB8U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DB6U)));
    b0_far_call(cpu, 0x8DEFU, 0x010FU); /* dbg_fill_words */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_0607 @ 8DEF:0607 (phys 0x8E4F7, 204B, 73 insns)
 * @address 8DEF:0607 (phys 0x8E4F7, 204 bytes, 73 insns)
 * @ghidra void FUN_8000_e4f7(undefined2 param_1,undefined4 param_2);
 * @calls common_io_in8_ptr(E07E:0000), dbg_copy_bytes(8DEF:00A1), far_e082_0000(E082:0000), far_e091_0127(E091:0127), far_f0bb_032a(F0BB:032A)
 */
uint16_t dbg_8def_0607(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_8E553;
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DB2U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DB4U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x14U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
L_8E52A:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_8E537;
    goto L_8E5BD;
L_8E537:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)))));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    goto L_8E52A;
L_8E553:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xE082U, 0x0000U); /* far_e082_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2E84U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2E82U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xE091U, 0x0127U); /* far_e091_0127 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->dx);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DB4U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DB2U)));
    b0_far_call(cpu, 0x8DEFU, 0x00A1U); /* dbg_copy_bytes */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_8E5BD:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_06d3 @ 8DEF:06D3 (phys 0x8E5C3, 205B, 72 insns)
 * @address 8DEF:06D3 (phys 0x8E5C3, 205 bytes, 72 insns)
 * @ghidra void FUN_8000_e5c3(undefined2 param_1,undefined4 param_2);
 * @calls common_io_in16_ptr(E07C:0000), dbg_copy_words(8DEF:00C7), far_e082_0000(E082:0000), far_e091_0127(E091:0127), far_f0bb_032a(F0BB:032A)
 */
uint16_t dbg_8def_06d3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_8E620;
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DB2U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DB4U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x14U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
L_8E5F6:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_8E603;
    goto L_8E68A;
L_8E603:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0002U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_far_call(cpu, 0xE07CU, 0x0000U); /* common_io_in16_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0002U)));
    goto L_8E5F6;
L_8E620:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xE082U, 0x0000U); /* far_e082_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2E84U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2E82U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xE091U, 0x0127U); /* far_e091_0127 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->dx);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DB4U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DB2U)));
    b0_far_call(cpu, 0x8DEFU, 0x00C7U); /* dbg_copy_words */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_8E68A:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_07a0 @ 8DEF:07A0 (phys 0x8E690, 180B, 67 insns)
 * @address 8DEF:07A0 (phys 0x8E690, 180 bytes, 67 insns)
 * @ghidra void FUN_8000_e690(undefined2 param_1,undefined4 param_2);
 * @calls common_io_out8(E07F:0000), dbg_fill_bytes(8DEF:00EF), far_e082_0000(E082:0000), far_e091_0127(E091:0127), far_f0bb_032a(F0BB:032A)
 */
uint16_t dbg_8def_07a0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_8E6D7;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x14U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
L_8E6B3:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_8E71F;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_8E6B3;
L_8E6D7:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xE082U, 0x0000U); /* far_e082_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2E84U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2E82U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xE091U, 0x0127U); /* far_e091_0127 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_8E71F:
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DB8U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DB6U)));
    b0_far_call(cpu, 0x8DEFU, 0x00EFU); /* dbg_fill_bytes */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_0854 @ 8DEF:0854 (phys 0x8E744, 174B, 62 insns)
 * @address 8DEF:0854 (phys 0x8E744, 174 bytes, 62 insns)
 * @ghidra void FUN_8000_e744(undefined2 param_1,undefined4 param_2);
 * @calls common_io_out16(E07D:0000), dbg_fill_words(8DEF:010F), far_e082_0000(E082:0000), far_e091_0127(E091:0127), far_f0bb_032a(F0BB:032A)
 */
uint16_t dbg_8def_0854(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_8E788;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x14U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
L_8E767:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_8E7D0;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0002U)));
    goto L_8E767;
L_8E788:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xE082U, 0x0000U); /* far_e082_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2E84U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2E82U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xE091U, 0x0127U); /* far_e091_0127 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_8E7D0:
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DB8U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DB6U)));
    b0_far_call(cpu, 0x8DEFU, 0x010FU); /* dbg_fill_words */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_0902 @ 8DEF:0902 (phys 0x8E7F2, 272B, 97 insns)
 * @address 8DEF:0902 (phys 0x8E7F2, 272 bytes, 97 insns)
 * @ghidra int FUN_8000_e7f2(void);
 * @calls common_memcpy_ds(F9A4:0000), dbg_8def_01dc(8DEF:01DC), dbg_8def_02a7(8DEF:02A7), dbg_8def_0347(8DEF:0347), dbg_8def_0407(8DEF:0407), dbg_8def_0607(8DEF:0607), dbg_8def_06d3(8DEF:06D3), dtex_919a_0101(919A:0101)
 */
uint16_t dbg_8def_0902(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0020U));
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)((uint16_t)0x0001U));
L_8E830:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_8E83E;
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_8E84A;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)), (uint16_t)0x0008U);
    if (!B0_CF(cpu)) goto L_8E84A;
L_8E83E:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
L_8E84A:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8E890;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8E862;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x0347U); /* dbg_8def_0347 */
    goto L_8E86C;
L_8E862:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x0607U); /* dbg_8def_0607 */
L_8E86C:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1EU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8E88A;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x01DCU); /* dbg_8def_01dc */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_8E88A:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0008U)));
    goto L_8E8CE;
L_8E890:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8E8A2;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x0407U); /* dbg_8def_0407 */
    goto L_8E8AC;
L_8E8A2:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x06D3U); /* dbg_8def_06d3 */
L_8E8AC:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1EU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8E8CA;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x02A7U); /* dbg_8def_02a7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_8E8CA:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0010U)));
L_8E8CE:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_adc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)(b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)), (uint16_t)0x0008U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(b0_sbb16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x0000U)));
    b0_far_call(cpu, 0x919AU, 0x0101U); /* dtex_919a_0101 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x0000U);
    if (B0_SF(cpu)) goto L_8E8F9;
    if (!B0_ZF(cpu)) goto L_8E8F0;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8E8F9;
L_8E8F0:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8E8F9;
    goto L_8E830;
L_8E8F9:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_0a12 @ 8DEF:0A12 (phys 0x8E902, 338B, 123 insns)
 * @address 8DEF:0A12 (phys 0x8E902, 338 bytes, 123 insns)
 * @ghidra int FUN_8000_e902(void);
 * @calls common_memcpy_ds(F9A4:0000), dbg_8def_01dc(8DEF:01DC), dbg_8def_02a7(8DEF:02A7), dbg_8def_04c7(8DEF:04C7), dbg_8def_056a(8DEF:056A), dbg_8def_07a0(8DEF:07A0), dbg_8def_0854(8DEF:0854), dtex_919a_0101(919A:0101)
 */
uint16_t dbg_8def_0a12(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0020U));
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x20U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_8E93B;
    goto L_8EA00;
L_8E93B:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_8E951:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_8E95F;
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_8E96B;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)), (uint16_t)0x0008U);
    if (!B0_CF(cpu)) goto L_8E96B;
L_8E95F:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
L_8E96B:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8E9A3;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8E983;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x04C7U); /* dbg_8def_04c7 */
    goto L_8E98D;
L_8E983:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x07A0U); /* dbg_8def_07a0 */
L_8E98D:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x01DCU); /* dbg_8def_01dc */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0008U)));
    goto L_8E9D3;
L_8E9A3:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8E9B5;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x056AU); /* dbg_8def_056a */
    goto L_8E9BF;
L_8E9B5:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x0854U); /* dbg_8def_0854 */
L_8E9BF:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x02A7U); /* dbg_8def_02a7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0010U)));
L_8E9D3:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_adc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)(b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)), (uint16_t)0x0008U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(b0_sbb16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x0000U)));
    b0_far_call(cpu, 0x919AU, 0x0101U); /* dtex_919a_0101 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x0000U);
    if (B0_SF(cpu)) goto L_8EA4B;
    if (!B0_ZF(cpu)) goto L_8E9F5;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8EA4B;
L_8E9F5:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8E9FE;
    goto L_8E951;
L_8E9FE:
    goto L_8EA4B;
L_8EA00:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8EA24;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8EA18;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x04C7U); /* dbg_8def_04c7 */
    goto L_8EA40;
L_8EA18:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x07A0U); /* dbg_8def_07a0 */
    goto L_8EA40;
L_8EA24:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8EA36;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x056AU); /* dbg_8def_056a */
    goto L_8EA40;
L_8EA36:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x0854U); /* dbg_8def_0854 */
L_8EA40:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0x919AU, 0x0101U); /* dtex_919a_0101 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cpu->ax));
L_8EA4B:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_0b64 @ 8DEF:0B64 (phys 0x8EA54, 378B, 120 insns)
 * @address 8DEF:0B64 (phys 0x8EA54, 378 bytes, 120 insns)
 * @ghidra undefined2 FUN_8000_ea54(void);
 * @calls common_beeper_alert(E065:0000), common_vrtx_delay_ms(EFEB:069E), dbg_8def_01dc(8DEF:01DC), dbg_8def_02a7(8DEF:02A7), dtex_91b6_0e25(91B6:0E25)
 */
uint16_t dbg_8def_0b64(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0014U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DB2U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DB4U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DB6U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DB8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DB2U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DB4U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DB6U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DB8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x14U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_8EAAF:
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8EAD0;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    (void)b0_sub8(cpu, B0_AL(cpu), b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    goto L_8EAE3;
L_8EAD0:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x14U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)), (uint16_t)0x0002U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x10U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0002U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si)));
L_8EAE3:
    if (B0_ZF(cpu)) goto L_8EAEA;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
L_8EAEA:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_8EAF3;
    goto L_8EBB9;
L_8EAF3:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE065U, 0x0000U); /* common_beeper_alert */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x01F4U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x069EU); /* common_vrtx_delay_ms */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE065U, 0x0000U); /* common_beeper_alert */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x20U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_8EB53;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)((uint16_t)0x0000U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8EB41;
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x8DEFU, 0x01DCU); /* dbg_8def_01dc */
    goto L_8EB50;
L_8EB41:
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x8DEFU, 0x02A7U); /* dbg_8def_02a7 */
L_8EB50:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_8EB53:
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1EU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_8EB8F;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)((uint16_t)0x0001U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8EB7D;
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x8DEFU, 0x01DCU); /* dbg_8def_01dc */
    goto L_8EB8C;
L_8EB7D:
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x8DEFU, 0x02A7U); /* dbg_8def_02a7 */
L_8EB8C:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_8EB8F:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x2EC2U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x2FB8U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x91B6U, 0x0E25U); /* dtex_91b6_0e25 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0x2DC2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8EBB5;
    { uint16_t _ea = (uint16_t)(0x2DC6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x6EU);
    if (!B0_ZF(cpu)) goto L_8EBC5;
L_8EBB5:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_8EBC8;
L_8EBB9:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_8EBC5;
    goto L_8EAAF;
L_8EBC5:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
L_8EBC8:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_0cde @ 8DEF:0CDE (phys 0x8EBCE, 640B, 118 insns)
 * @address 8DEF:0CDE (phys 0x8EBCE, 640 bytes, 118 insns)
 * @ghidra void FUN_8000_ebce(undefined2 param_1,int param_2);
 * @calls common_io_out8(E07F:0000), dbg_8def_0046(8DEF:0046), dtex_919a_00c1(919A:00C1), dtex_91b6_014b(91B6:014B), dtex_91b6_01dd(91B6:01DD), dtex_91b6_027b(91B6:027B), dtex_91b6_09a8(91B6:09A8), dtex_9452_04c8(9452:04C8)
 */
uint16_t dbg_8def_0cde(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0010U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x04C8U); /* dtex_9452_04c8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_far_call(cpu, 0x91B6U, 0x014BU); /* dtex_91b6_014b */
    { uint16_t _ea = (uint16_t)(0x2DCAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xF2U), (uint16_t)((uint16_t)0xFFFFU));
    { uint16_t _ea = (uint16_t)(0x2DCEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2DAAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_8EC0F:
    cpu->ax = (uint16_t)((uint16_t)0x00E0U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_8EC1F:
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1CU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
L_8EC2D:
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1AU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_8EC40;
    goto L_8ED55;
L_8EC40:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xD59U))); return cpu->ax;
L_8ED55:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8ED67;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8ED67;
    goto L_8EC2D;
L_8ED67:
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x26U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2DAAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8ED9B;
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    if (B0_ZF(cpu)) goto L_8ED9B;
    goto L_8EC1F;
L_8ED9B:
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    if (!B0_ZF(cpu)) goto L_8EDC4;
    { uint16_t _ea = (uint16_t)(0x2DCEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2DAAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_8EDC4:
    { uint16_t _ea = (uint16_t)(0x2DC2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8EDF0;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8EDF0;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_8EDF0;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x2ED8U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x91B6U, 0x09A8U); /* dtex_91b6_09a8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_far_call(cpu, 0x919AU, 0x00C1U); /* dtex_919a_00c1 */
L_8EDF0:
    cpu->ax = (uint16_t)((uint16_t)0x00C0U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8EE0F;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8EE0F;
    goto L_8EC0F;
L_8EE0F:
    { uint16_t _ea = (uint16_t)(0x2DC2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8EE48;
    b0_far_call(cpu, 0x91B6U, 0x014BU); /* dtex_91b6_014b */
    b0_far_call(cpu, 0x8DEFU, 0x0046U); /* dbg_8def_0046 */
    b0_far_call(cpu, 0x91B6U, 0x027BU); /* dtex_91b6_027b */
    { uint16_t _ea = (uint16_t)(0x2DCAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0xEEU), (uint8_t)((uint8_t)0x32U));
    cpu->ax = (uint16_t)((uint16_t)0x0018U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DD4U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DD2U)));
    b0_far_call(cpu, 0x91B6U, 0x01DDU); /* dtex_91b6_01dd */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_8EE48:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_0f5e @ 8DEF:0F5E (phys 0x8EE4E, 124B, 45 insns)
 * @address 8DEF:0F5E (phys 0x8EE4E, 124 bytes, 45 insns)
 * @ghidra void FUN_8000_ee4e(void);
 * @calls dmm_988d_0000(988D:0000)
 */
uint16_t dbg_8def_0f5e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x2DD6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0007U);
    if (!B0_CF(cpu)) goto L_8EE80;
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0004U));
    b0_mul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DE0U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x2DDAU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DDCU)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x001DU));
    goto L_8EEA4;
L_8EE80:
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x2DD6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_mul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DE0U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x2DE2U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DE4U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0024U));
L_8EEA4:
    b0_mul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DDEU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x2DCAU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DCCU)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x988DU, 0x0000U); /* dmm_988d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x2DD6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_0fda @ 8DEF:0FDA (phys 0x8EECA, 119B, 44 insns)
 * @address 8DEF:0FDA (phys 0x8EECA, 119 bytes, 44 insns)
 * @ghidra void FUN_8000_eeca(undefined2 param_1,int param_2);
 * @calls dmm_988d_0000(988D:0000)
 */
uint16_t dbg_8def_0fda(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x2DD6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0007U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_8EF00;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0004U));
    b0_mul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DE0U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x2DDAU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DDCU)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x001DU));
    goto L_8EF24;
L_8EF00:
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x2DD6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_mul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DE0U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x2DE2U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DE4U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0024U));
L_8EF24:
    b0_mul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DDEU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x2DCAU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DCCU)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x988DU, 0x0000U); /* dmm_988d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_1051 @ 8DEF:1051 (phys 0x8EF41, 1218B, 56 insns)
 * @address 8DEF:1051 (phys 0x8EF41, 1218 bytes, 56 insns)
 * @ghidra void FUN_8000_ef41(undefined2 param_1,undefined4 param_2,undefined2 param_3,undefined2 param_4);
 * @calls common_str_copy(F98B:00A0), dmm_987e_0000(987E:0000), far_f98b_0050(F98B:0050)
 */
uint16_t dbg_8def_1051(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001AU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x9U)));
    b0_misc_op(cpu, "cwde ");
    cpu->bx = (uint16_t)((uint16_t)0x107FU);
    cpu->cx = (uint16_t)((uint16_t)0x0017U);
L_8EF61:
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    if ((--cpu->cx, cpu->cx != 0U && !B0_ZF(cpu))) goto L_8EF61;
    if (B0_ZF(cpu)) goto L_8EF6D;
    goto L_8F3A4;
L_8EF6D:
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x2EU))); return cpu->ax;
L_8F3A4:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x2DA6U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DA8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x0050U); /* far_f98b_0050 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_8F3FD;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x987EU, 0x0000U); /* dmm_987e_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_8F3FD:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_1513 @ 8DEF:1513 (phys 0x8F403, 89B, 31 insns)
 * @address 8DEF:1513 (phys 0x8F403, 89 bytes, 31 insns)
 * @ghidra void FUN_8000_f403(void);
 */
uint16_t dbg_8def_1513(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8F426;
    { uint16_t _ea = (uint16_t)(0x2DAEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    goto L_8F434;
L_8F426:
    { uint16_t _ea = (uint16_t)(0x2DAEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x12U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x14U)));
L_8F434:
    { uint16_t _ea = (uint16_t)(0x2DF2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_8F458;
    { uint16_t _ea = (uint16_t)(0x2DF2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0001U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(b0_sbb16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)), (uint16_t)0x0000U)));
L_8F458:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_156c @ 8DEF:156C (phys 0x8F45C, 79B, 29 insns)
 * @address 8DEF:156C (phys 0x8F45C, 79 bytes, 29 insns)
 * @ghidra undefined4 FUN_8000_f45c(void);
 */
uint16_t dbg_8def_156c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->di); cpu->si = (uint16_t)(b0_rd16(cpu->ds, _ea)); cpu->es = b0_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x2DF2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x10U))));
    cpu->dx = (uint16_t)(b0_sbb16(cpu, cpu->dx, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x12U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_8F497;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_shr16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint8_t)((uint8_t)0x01U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_rcr16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint8_t)((uint8_t)0x01U))));
L_8F497:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_adc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_15bb @ 8DEF:15BB (phys 0x8F4AB, 71B, 28 insns)
 * @address 8DEF:15BB (phys 0x8F4AB, 71 bytes, 28 insns)
 * @ghidra void FUN_8000_f4ab(void);
 * @calls dbg_8def_156c(8DEF:156C)
 */
uint16_t dbg_8def_15bb(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0x8DEFU, 0x156CU); /* dbg_8def_156c */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x14U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_8F4D8;
    if (B0_CF(cpu)) goto L_8F4EC;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_8F4EC;
L_8F4D8:
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x16U), (uint16_t)(cpu->dx));
L_8F4EC:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_1602 @ 8DEF:1602 (phys 0x8F4F2, 91B, 33 insns)
 * @address 8DEF:1602 (phys 0x8F4F2, 91 bytes, 33 insns)
 * @ghidra void FUN_8000_f4f2(void);
 * @calls dbg_8def_1513(8DEF:1513), dbg_8def_15bb(8DEF:15BB)
 */
uint16_t dbg_8def_1602(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0x8DEFU, 0x1513U); /* dbg_8def_1513 */
    { uint16_t _ea = (uint16_t)(0x2DF2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x12U)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_8F529;
    if (B0_CF(cpu)) goto L_8F542;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_8F542;
L_8F529:
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->di); cpu->si = (uint16_t)(b0_rd16(cpu->ds, _ea)); cpu->es = b0_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x2DF2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->es, (uint16_t)(cpu->si + 0x10U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->es, (uint16_t)(cpu->si + 0x12U), (uint16_t)(cpu->dx));
L_8F542:
    b0_far_call(cpu, 0x8DEFU, 0x15BBU); /* dbg_8def_15bb */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_165d @ 8DEF:165D (phys 0x8F54D, 342B, 114 insns)
 * @address 8DEF:165D (phys 0x8F54D, 342 bytes, 114 insns)
 * @ghidra void FUN_8000_f54d(void);
 * @calls dbg_8def_1051(8DEF:1051), dmm_988d_0000(988D:0000)
 */
uint16_t dbg_8def_165d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0016U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DCAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DCCU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x00FAU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DDAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DDCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DF6U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DF8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->dx));
L_8F588:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_8F593;
    goto L_8F69D;
L_8F593:
    { uint16_t _ea = (uint16_t)(0x2DE6U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->si)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x2DFAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DFCU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    B0_SET_LO(cpu->cx, (uint8_t)0x03U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x2DFEU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2E00U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0001U));
L_8F5CF:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x16U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (!B0_ZF(cpu)) goto L_8F5DA;
    goto L_8F665;
L_8F5DA:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_8F5E3;
    goto L_8F665;
L_8F5E3:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8F665;
L_8F5EB:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x16U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (B0_ZF(cpu)) goto L_8F650;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8F650;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si + 0x9U)));
    (void)b0_sub8(cpu, B0_AL(cpu), b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    if (!B0_ZF(cpu)) goto L_8F64B;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x31U);
    if (B0_ZF(cpu)) goto L_8F618;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_8F635;
L_8F618:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x32U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0x988DU, 0x0000U); /* dmm_988d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_8F635:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0x8DEFU, 0x1051U); /* dbg_8def_1051 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_8F5EB;
L_8F64B:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)))));
    goto L_8F5EB;
L_8F650:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0008U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->dx));
    goto L_8F5CF;
L_8F665:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8F68E;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x32U);
    if (!B0_ZF(cpu)) goto L_8F68E;
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x31U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0x988DU, 0x0000U); /* dmm_988d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_8F68E:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x000AU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0006U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), (uint16_t)0x0002U)));
    goto L_8F588;
L_8F69D:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_17b3 @ 8DEF:17B3 (phys 0x8F6A3, 342B, 114 insns)
 * @address 8DEF:17B3 (phys 0x8F6A3, 342 bytes, 114 insns)
 * @ghidra void FUN_8000_f6a3(void);
 * @calls dbg_8def_1051(8DEF:1051), dmm_988d_0000(988D:0000)
 */
uint16_t dbg_8def_17b3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0016U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DCAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DCCU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0172U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DE2U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DE4U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2E02U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2E04U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->dx));
L_8F6DE:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_8F6E9;
    goto L_8F7F3;
L_8F6E9:
    { uint16_t _ea = (uint16_t)(0x2E06U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->si)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x2E0AU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2E0CU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    B0_SET_LO(cpu->cx, (uint8_t)0x03U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x2E0EU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2E10U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0001U));
L_8F725:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x16U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (!B0_ZF(cpu)) goto L_8F730;
    goto L_8F7BB;
L_8F730:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_8F739;
    goto L_8F7BB;
L_8F739:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8F7BB;
L_8F741:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x16U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (B0_ZF(cpu)) goto L_8F7A6;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8F7A6;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si + 0x9U)));
    (void)b0_sub8(cpu, B0_AL(cpu), b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    if (!B0_ZF(cpu)) goto L_8F7A1;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x31U);
    if (B0_ZF(cpu)) goto L_8F76E;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_8F78B;
L_8F76E:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x32U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0x988DU, 0x0000U); /* dmm_988d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_8F78B:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0x8DEFU, 0x1051U); /* dbg_8def_1051 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_8F741;
L_8F7A1:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)))));
    goto L_8F741;
L_8F7A6:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0008U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->dx));
    goto L_8F725;
L_8F7BB:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8F7E4;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x32U);
    if (!B0_ZF(cpu)) goto L_8F7E4;
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x31U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0x988DU, 0x0000U); /* dmm_988d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_8F7E4:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x000AU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0006U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), (uint16_t)0x0002U)));
    goto L_8F6DE;
L_8F7F3:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_1909 @ 8DEF:1909 (phys 0x8F7F9, 91B, 32 insns)
 * @address 8DEF:1909 (phys 0x8F7F9, 91 bytes, 32 insns)
 * @ghidra void FUN_8000_f7f9(void);
 */
uint16_t dbg_8def_1909(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x22U)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x24U))));
    if (!B0_ZF(cpu)) goto L_8F82C;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x26U)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U))));
    if (!B0_ZF(cpu)) goto L_8F821;
    { uint16_t _ea = (uint16_t)(0x2E06U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    goto L_8F850;
L_8F821:
    { uint16_t _ea = (uint16_t)(0x2E06U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0002U));
    goto L_8F850;
L_8F82C:
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x26U)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U))));
    if (!B0_ZF(cpu)) goto L_8F847;
    { uint16_t _ea = (uint16_t)(0x2E06U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    goto L_8F850;
L_8F847:
    { uint16_t _ea = (uint16_t)(0x2E06U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0003U));
L_8F850:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_1964 @ 8DEF:1964 (phys 0x8F854, 84B, 16 insns)
 * @address 8DEF:1964 (phys 0x8F854, 84 bytes, 16 insns)
 * @ghidra void FUN_8000_f854(void);
 */
uint16_t dbg_8def_1964(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1AU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_8F8A4;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x1982U))); return cpu->ax;
L_8F8A4:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_19b8 @ 8DEF:19B8 (phys 0x8F8A8, 145B, 42 insns)
 * @address 8DEF:19B8 (phys 0x8F8A8, 145 bytes, 42 insns)
 * @ghidra void FUN_8000_f8a8(void);
 */
uint16_t dbg_8def_19b8(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x2DEAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0063U);
    if (!B0_CF(cpu)) goto L_8F8C9;
    { uint16_t _ea = (uint16_t)(0x2E02U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0x0001U));
    goto L_8F8D7;
L_8F8C9:
    { uint16_t _ea = (uint16_t)(0x2E02U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0x0000U));
L_8F8D7:
    { uint16_t _ea = (uint16_t)(0x2DEAU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x2E12U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)((uint16_t)0x00FBU);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di))));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (B0_CF(cpu)) goto L_8F8F7;
    { uint16_t _ea = (uint16_t)(0x2E02U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xEU), (uint16_t)((uint16_t)0x0001U));
    goto L_8F901;
L_8F8F7:
    { uint16_t _ea = (uint16_t)(0x2E02U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xEU), (uint16_t)((uint16_t)0x0000U));
L_8F901:
    { uint16_t _ea = (uint16_t)(0x2DEEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8F921;
    { uint16_t _ea = (uint16_t)(0x2E02U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x10U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x12U), (uint16_t)((uint16_t)0x0001U));
    goto L_8F935;
L_8F921:
    { uint16_t _ea = (uint16_t)(0x2E02U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x10U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x12U), (uint16_t)((uint16_t)0x0000U));
L_8F935:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_1a49 @ 8DEF:1A49 (phys 0x8F939, 91B, 28 insns)
 * @address 8DEF:1A49 (phys 0x8F939, 91 bytes, 28 insns)
 * @ghidra void FUN_8000_f939(void);
 * @calls dbg_8def_1513(8DEF:1513), dbg_8def_165d(8DEF:165D), dbg_8def_17b3(8DEF:17B3), dbg_8def_1909(8DEF:1909), dbg_8def_1964(8DEF:1964), dbg_8def_19b8(8DEF:19B8)
 */
uint16_t dbg_8def_1a49(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_far_call(cpu, 0x8DEFU, 0x19B8U); /* dbg_8def_19b8 */
    b0_far_call(cpu, 0x8DEFU, 0x1513U); /* dbg_8def_1513 */
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8F972;
    { uint16_t _ea = (uint16_t)(0x2DAEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_8F972;
    { uint16_t _ea = (uint16_t)(0x2DF6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xEU), (uint16_t)((uint16_t)0x0001U));
    goto L_8F97C;
L_8F972:
    { uint16_t _ea = (uint16_t)(0x2DF6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xEU), (uint16_t)((uint16_t)0x0000U));
L_8F97C:
    b0_far_call(cpu, 0x8DEFU, 0x1964U); /* dbg_8def_1964 */
    b0_far_call(cpu, 0x8DEFU, 0x165DU); /* dbg_8def_165d */
    b0_far_call(cpu, 0x8DEFU, 0x1909U); /* dbg_8def_1909 */
    b0_far_call(cpu, 0x8DEFU, 0x17B3U); /* dbg_8def_17b3 */
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_1aa4 @ 8DEF:1AA4 (phys 0x8F994, 189B, 66 insns)
 * @address 8DEF:1AA4 (phys 0x8F994, 189 bytes, 66 insns)
 * @ghidra void FUN_8000_f994(void);
 * @calls common_memcpy_ds(F9A4:0000), far_f0bb_01a7(F0BB:01A7)
 */
uint16_t dbg_8def_1aa4(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x002AU);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x2E16U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF0BBU, 0x01A7U); /* far_f0bb_01a7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x002AU);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x26U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x28U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x2DCEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    (void)b0_sub16(cpu, cpu->dx, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x2U)));
    if (!B0_ZF(cpu)) goto L_8FA09;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (!B0_ZF(cpu)) goto L_8FA09;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    goto L_8FA20;
L_8FA09:
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->di); cpu->si = (uint16_t)(b0_rd16(cpu->ds, _ea)); cpu->es = b0_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si + 0x22U); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x26U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x28U), (uint16_t)(cpu->dx));
L_8FA20:
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x22U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x24U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2DEAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_1b61 @ 8DEF:1B61 (phys 0x8FA51, 173B, 60 insns)
 * @address 8DEF:1B61 (phys 0x8FA51, 173 bytes, 60 insns)
 * @ghidra void FUN_8000_fa51(void);
 * @calls common_memcpy_ds(F9A4:0000), far_f0bb_01a7(F0BB:01A7)
 */
uint16_t dbg_8def_1b61(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x002AU);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x2E16U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF0BBU, 0x01A7U); /* far_f0bb_01a7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x002AU);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x22U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x24U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x26U)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U))));
    if (B0_ZF(cpu)) goto L_8FAC6;
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->di); cpu->si = (uint16_t)(b0_rd16(cpu->ds, _ea)); cpu->es = b0_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si + 0x26U); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x22U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x24U), (uint16_t)(cpu->dx));
L_8FAC6:
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x26U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x28U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2DEAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(0x2DAAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_1d04 @ 8DEF:1D04 (phys 0x8FBF4, 145B, 49 insns)
 * @address 8DEF:1D04 (phys 0x8FBF4, 145 bytes, 49 insns)
 * @ghidra void FUN_8000_fbf4(void);
 * @calls far_f0bb_032a(F0BB:032A)
 */
uint16_t dbg_8def_1d04(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0x2DEAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_8FC7F;
    { uint16_t _ea = (uint16_t)(0x2DCEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x26U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_8FC1C:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x26U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->dx));
    if (!B0_ZF(cpu)) goto L_8FC1C;
    { uint16_t _ea = (uint16_t)(0x2DCEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x26U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x28U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x2DAAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x2DEAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_8FC7F:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_1d95 @ 8DEF:1D95 (phys 0x8FC85, 40B, 17 insns)
 * @address 8DEF:1D95 (phys 0x8FC85, 40 bytes, 17 insns)
 * @ghidra void FUN_8000_fc85(void);
 */
uint16_t dbg_8def_1d95(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x26U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2DAAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_1dbd @ 8DEF:1DBD (phys 0x8FCAD, 40B, 17 insns)
 * @address 8DEF:1DBD (phys 0x8FCAD, 40 bytes, 17 insns)
 * @ghidra void FUN_8000_fcad(void);
 */
uint16_t dbg_8def_1dbd(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x22U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x24U)));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2DAAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_1de5 @ 8DEF:1DE5 (phys 0x8FCD5, 247B, 77 insns)
 * @address 8DEF:1DE5 (phys 0x8FCD5, 247 bytes, 77 insns)
 * @ghidra undefined4 FUN_8000_fcd5(void);
 * @calls far_f0bb_01a7(F0BB:01A7)
 */
uint16_t dbg_8def_1de5(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x2E1AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    if (!B0_ZF(cpu)) goto L_8FD43;
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x2E16U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF0BBU, 0x01A7U); /* far_f0bb_01a7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x2E1AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->di); cpu->si = (uint16_t)(b0_rd16(cpu->ds, _ea)); cpu->es = b0_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x2DAEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->es, (uint16_t)(cpu->si + 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->es, (uint16_t)(cpu->si + 0x6U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2E1AU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xAU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x2E1AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    { uint16_t _ea = (uint16_t)(0x2E1EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_8FDB9;
L_8FD43:
    { uint16_t _ea = (uint16_t)(0x2E1EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    if (!B0_ZF(cpu)) goto L_8FDBE;
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x2E16U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF0BBU, 0x01A7U); /* far_f0bb_01a7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x2E1EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->di); cpu->si = (uint16_t)(b0_rd16(cpu->ds, _ea)); cpu->es = b0_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x2DAEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->es, (uint16_t)(cpu->si + 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->es, (uint16_t)(cpu->si + 0x6U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2E1EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->di); cpu->si = (uint16_t)(b0_rd16(cpu->ds, _ea)); cpu->es = b0_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x2E1AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->es, (uint16_t)(cpu->si + 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->es, (uint16_t)(cpu->si + 0xAU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2E1EU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x2E1EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    { uint16_t _ea = (uint16_t)(0x2E1AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
L_8FDB9:
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
L_8FDBE:
    { uint16_t _ea = (uint16_t)(0x2E1EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_1edc @ 8DEF:1EDC (phys 0x8FDCC, 323B, 112 insns)
 * @address 8DEF:1EDC (phys 0x8FDCC, 323 bytes, 112 insns)
 * @ghidra void FUN_8000_fdcc(void);
 * @calls common_memcpy_ds(F9A4:0000), dbg_8def_1de5(8DEF:1DE5), far_f0bb_01a7(F0BB:01A7)
 */
uint16_t dbg_8def_1edc(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x2E16U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF0BBU, 0x01A7U); /* far_f0bb_01a7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)((uint16_t)0x0000U));
    b0_far_call(cpu, 0x8DEFU, 0x1DE5U); /* dbg_8def_1de5 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    if (!B0_ZF(cpu)) goto L_8FE1C;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    goto L_8FE4C;
L_8FE1C:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
L_8FE24:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U))));
    if (B0_ZF(cpu)) goto L_8FE3D;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    goto L_8FE24;
L_8FE3D:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->dx));
L_8FE4C:
    { uint16_t _ea = (uint16_t)(0x2DCEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)((uint16_t)0x0000U));
L_8FE66:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U))));
    if (!B0_ZF(cpu)) goto L_8FE71;
    goto L_8FEF4;
L_8FE71:
    cpu->ax = (uint16_t)((uint16_t)0x002AU);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x2E16U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF0BBU, 0x01A7U); /* far_f0bb_01a7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x002AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U))));
    if (!B0_ZF(cpu)) goto L_8FEB8;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    goto L_8FED6;
L_8FEB8:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x14U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x26U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x28U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x10U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x22U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x24U), (uint16_t)(cpu->dx));
L_8FED6:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x18U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x26U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->dx));
    goto L_8FE66;
L_8FEF4:
    { uint16_t _ea = (uint16_t)(0x2DEAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x2E12U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->ax)));
    { uint16_t _ea = (uint16_t)(0x2DEEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_2108 @ 8DEF:2108 (phys 0x8FFF8, 240B, 84 insns)
 * @address 8DEF:2108 (phys 0x8FFF8, 240 bytes, 84 insns)
 * @ghidra void FUN_8000_fff8(undefined2 param_1,uint param_2);
 * @calls far_f0bb_032a(F0BB:032A)
 */
uint16_t dbg_8def_2108(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0012U));
    { uint16_t _ea = (uint16_t)(0x2E1EU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)((uint16_t)0x0001U));
L_90018:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!B0_CF(cpu)) goto L_9004B;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    if (!B0_ZF(cpu)) goto L_90037;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
L_90037:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)))));
    goto L_90018;
L_9004B:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)((uint16_t)0x0000U));
L_9005E:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    if (B0_ZF(cpu)) goto L_90092;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x26U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x28U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->dx));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)))));
    goto L_9005E;
L_90092:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_900B1;
    { uint16_t _ea = (uint16_t)(0x2E1EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->di); cpu->si = (uint16_t)(b0_rd16(cpu->ds, _ea)); cpu->es = b0_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_wr16(cpu->es, (uint16_t)(cpu->si), (uint16_t)(cpu->ax));
    b0_wr16(cpu->es, (uint16_t)(cpu->si + 0x2U), (uint16_t)(cpu->dx));
    goto L_900C3;
L_900B1:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->dx));
L_900C3:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    { uint16_t _ea = (uint16_t)(0x2E12U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->ax)));
    { uint16_t _ea = (uint16_t)(0x2DEEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_21f8 @ 8DEF:21F8 (phys 0x900E8, 54B, 23 insns)
 * @address 8DEF:21F8 (phys 0x900E8, 54 bytes, 23 insns)
 * @ghidra void FUN_9000_00e8(void);
 * @calls dbg_8def_2108(8DEF:2108)
 */
uint16_t dbg_8def_21f8(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x2DEEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
L_900FF:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_90118;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x2108U); /* dbg_8def_2108 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_900FF;
L_90118:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_222e @ 8DEF:222E (phys 0x9011E, 313B, 21 insns)
 * @address 8DEF:222E (phys 0x9011E, 313 bytes, 21 insns)
 * @ghidra void FUN_9000_011e(void);
 * @calls dbg_8def_0f5e(8DEF:0F5E), dbg_8def_1a49(8DEF:1A49)
 */
uint16_t dbg_8def_222e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x2DD6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_90136;
    goto L_90247;
L_90136:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x224FU))); return cpu->ax;
L_90247:
    b0_far_call(cpu, 0x8DEFU, 0x0F5EU); /* dbg_8def_0f5e */
    b0_far_call(cpu, 0x8DEFU, 0x1A49U); /* dbg_8def_1a49 */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_2367 @ 8DEF:2367 (phys 0x90257, 31B, 13 insns)
 * @address 8DEF:2367 (phys 0x90257, 31 bytes, 13 insns)
 * @ghidra void FUN_9000_0257(void);
 */
uint16_t dbg_8def_2367(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x2DE6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1AU), (uint16_t)((uint16_t)0x0000U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_2386 @ 8DEF:2386 (phys 0x90276, 31B, 13 insns)
 * @address 8DEF:2386 (phys 0x90276, 31 bytes, 13 insns)
 * @ghidra void FUN_9000_0276(void);
 */
uint16_t dbg_8def_2386(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x2DE6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1AU), (uint16_t)((uint16_t)0x0001U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_23a5 @ 8DEF:23A5 (phys 0x90295, 31B, 13 insns)
 * @address 8DEF:23A5 (phys 0x90295, 31 bytes, 13 insns)
 * @ghidra void FUN_9000_0295(void);
 */
uint16_t dbg_8def_23a5(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x2DE6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1AU), (uint16_t)((uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_23c4 @ 8DEF:23C4 (phys 0x902B4, 31B, 13 insns)
 * @address 8DEF:23C4 (phys 0x902B4, 31 bytes, 13 insns)
 * @ghidra void FUN_9000_02b4(void);
 */
uint16_t dbg_8def_23c4(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x2DE6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0003U));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1AU), (uint16_t)((uint16_t)0x0003U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_23e3 @ 8DEF:23E3 (phys 0x902D3, 43B, 17 insns)
 * @address 8DEF:23E3 (phys 0x902D3, 43 bytes, 17 insns)
 * @ghidra void FUN_9000_02d3(void);
 */
uint16_t dbg_8def_23e3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1EU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_902ED;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1EU), (uint16_t)((uint16_t)0x0000U));
    goto L_902FA;
L_902ED:
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1EU), (uint16_t)((uint16_t)0x0001U));
L_902FA:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_240e @ 8DEF:240E (phys 0x902FE, 43B, 17 insns)
 * @address 8DEF:240E (phys 0x902FE, 43 bytes, 17 insns)
 * @ghidra void FUN_9000_02fe(void);
 */
uint16_t dbg_8def_240e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x20U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_90318;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x20U), (uint16_t)((uint16_t)0x0000U));
    goto L_90325;
L_90318:
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x20U), (uint16_t)((uint16_t)0x0001U));
L_90325:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_2439 @ 8DEF:2439 (phys 0x90329, 110B, 34 insns)
 * @address 8DEF:2439 (phys 0x90329, 110 bytes, 34 insns)
 * @ghidra void FUN_9000_0329(void);
 * @calls dbg_8def_1602(8DEF:1602)
 */
uint16_t dbg_8def_2439(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_90367;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xAU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x14U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x16U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x2DAEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_9038E;
    { uint16_t _ea = (uint16_t)(0x2DF6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xEU), (uint16_t)((uint16_t)0x0000U));
    goto L_9038E;
L_90367:
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xAU), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x2DAEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_9038E;
    { uint16_t _ea = (uint16_t)(0x2DF6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xEU), (uint16_t)((uint16_t)0x0001U));
L_9038E:
    b0_far_call(cpu, 0x8DEFU, 0x1602U); /* dbg_8def_1602 */
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_24a7 @ 8DEF:24A7 (phys 0x90397, 48B, 18 insns)
 * @address 8DEF:24A7 (phys 0x90397, 48 bytes, 18 insns)
 * @ghidra void FUN_9000_0397(void);
 * @calls dbg_8def_1602(8DEF:1602)
 */
uint16_t dbg_8def_24a7(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_903B1;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)((uint16_t)0x0000U));
    goto L_903BE;
L_903B1:
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)((uint16_t)0x0001U));
L_903BE:
    b0_far_call(cpu, 0x8DEFU, 0x1602U); /* dbg_8def_1602 */
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_24d7 @ 8DEF:24D7 (phys 0x903C7, 38B, 16 insns)
 * @address 8DEF:24D7 (phys 0x903C7, 38 bytes, 16 insns)
 * @ghidra void FUN_9000_03c7(void);
 * @calls dtex_91b6_09a8(91B6:09A8)
 */
uint16_t dbg_8def_24d7(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x91B6U, 0x09A8U); /* dtex_91b6_09a8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x2DCAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xF2U), (uint16_t)((uint16_t)0x0000U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_24fd @ 8DEF:24FD (phys 0x903ED, 60B, 24 insns)
 * @address 8DEF:24FD (phys 0x903ED, 60 bytes, 24 insns)
 * @ghidra void FUN_9000_03ed(void);
 * @calls dbg_8def_24d7(8DEF:24D7)
 */
uint16_t dbg_8def_24fd(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000EU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint8_t)((uint8_t)0xFBU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x9U), (uint8_t)((uint8_t)0x06U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x2DEEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_sub16(cpu, cpu->dx, cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x24D7U); /* dbg_8def_24d7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_2539 @ 8DEF:2539 (phys 0x90429, 101B, 37 insns)
 * @address 8DEF:2539 (phys 0x90429, 101 bytes, 37 insns)
 * @ghidra void FUN_9000_0429(void);
 * @calls dbg_8def_24d7(8DEF:24D7)
 */
uint16_t dbg_8def_2539(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000EU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint8_t)((uint8_t)0xFBU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x9U), (uint8_t)((uint8_t)0x04U));
    { uint16_t _ea = (uint16_t)(0x2DF2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_90467;
    { uint16_t _ea = (uint16_t)(0x2DAEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    goto L_90475;
L_90467:
    { uint16_t _ea = (uint16_t)(0x2DAEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)));
L_90475:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x24D7U); /* dbg_8def_24d7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_259e @ 8DEF:259E (phys 0x9048E, 56B, 22 insns)
 * @address 8DEF:259E (phys 0x9048E, 56 bytes, 22 insns)
 * @ghidra void FUN_9000_048e(void);
 * @calls dbg_8def_156c(8DEF:156C), dbg_8def_24d7(8DEF:24D7)
 */
uint16_t dbg_8def_259e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000EU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint8_t)((uint8_t)0xFBU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x9U), (uint8_t)((uint8_t)0x04U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    b0_far_call(cpu, 0x8DEFU, 0x156CU); /* dbg_8def_156c */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x24D7U); /* dbg_8def_24d7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_25d6 @ 8DEF:25D6 (phys 0x904C6, 66B, 27 insns)
 * @address 8DEF:25D6 (phys 0x904C6, 66 bytes, 27 insns)
 * @ghidra void FUN_9000_04c6(void);
 * @calls dbg_8def_24d7(8DEF:24D7)
 */
uint16_t dbg_8def_25d6(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000EU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint8_t)((uint8_t)0xFBU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x9U), (uint8_t)((uint8_t)0x06U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x2DAEU); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->si = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->si + 0x4U)));
    cpu->di = (uint16_t)(b0_dec16(cpu, cpu->di));
    cpu->ax = (uint16_t)(cpu->di);
    b0_misc_op(cpu, "cdq ");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x24D7U); /* dbg_8def_24d7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_2618 @ 8DEF:2618 (phys 0x90508, 42B, 20 insns)
 * @address 8DEF:2618 (phys 0x90508, 42 bytes, 20 insns)
 * @ghidra void FUN_9000_0508(void);
 * @calls dbg_8def_24d7(8DEF:24D7)
 */
uint16_t dbg_8def_2618(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_90521;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x2EC6U);
    goto L_90525;
L_90521:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x2ECEU);
L_90525:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x24D7U); /* dbg_8def_24d7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_2642 @ 8DEF:2642 (phys 0x90532, 55B, 21 insns)
 * @address 8DEF:2642 (phys 0x90532, 55 bytes, 21 insns)
 * @ghidra void FUN_9000_0532(void);
 * @calls dbg_8def_24d7(8DEF:24D7)
 */
uint16_t dbg_8def_2642(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000EU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint8_t)((uint8_t)0xFBU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x9U), (uint8_t)((uint8_t)0x06U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0xFFFFU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x24D7U); /* dbg_8def_24d7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_2679 @ 8DEF:2679 (phys 0x90569, 60B, 24 insns)
 * @address 8DEF:2679 (phys 0x90569, 60 bytes, 24 insns)
 * @ghidra void FUN_9000_0569(void);
 * @calls dbg_8def_24d7(8DEF:24D7)
 */
uint16_t dbg_8def_2679(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000EU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint8_t)((uint8_t)0xFBU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x9U), (uint8_t)((uint8_t)0x06U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x2DEAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_sub16(cpu, cpu->dx, cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x24D7U); /* dbg_8def_24d7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_26b5 @ 8DEF:26B5 (phys 0x905A5, 20B, 12 insns)
 * @address 8DEF:26B5 (phys 0x905A5, 20 bytes, 12 insns)
 * @ghidra void FUN_9000_05a5(void);
 * @calls dbg_8def_0cde(8DEF:0CDE)
 */
uint16_t dbg_8def_26b5(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x0CDEU); /* dbg_8def_0cde */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_26c9 @ 8DEF:26C9 (phys 0x905B9, 21B, 12 insns)
 * @address 8DEF:26C9 (phys 0x905B9, 21 bytes, 12 insns)
 * @ghidra void FUN_9000_05b9(void);
 * @calls dbg_8def_0cde(8DEF:0CDE)
 */
uint16_t dbg_8def_26c9(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x0CDEU); /* dbg_8def_0cde */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_26de @ 8DEF:26DE (phys 0x905CE, 92B, 37 insns)
 * @address 8DEF:26DE (phys 0x905CE, 92 bytes, 37 insns)
 * @ghidra void FUN_9000_05ce(undefined2 param_1,undefined2 *param_2,int param_3);
 */
uint16_t dbg_8def_26de(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
L_905DB:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (B0_ZF(cpu)) goto L_90624;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_90624;
L_905F7:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (B0_ZF(cpu)) goto L_9061E;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9061E;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_misc_op(cpu, "cwde ");
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    if (!B0_ZF(cpu)) goto L_905F7;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_indirect_call(cpu, 0x90613U); /* lcall es:[bx + 4] */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    goto L_905F7;
L_9061E:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0008U)));
    goto L_905DB;
L_90624:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_273a @ 8DEF:273A (phys 0x9062A, 581B, 73 insns)
 * @address 8DEF:273A (phys 0x9062A, 581 bytes, 73 insns)
 * @ghidra void FUN_9000_062a(undefined2 param_1,int param_2);
 * @calls dbg_8def_0f5e(8DEF:0F5E), dbg_8def_0fda(8DEF:0FDA), dbg_8def_26de(8DEF:26DE), dtex_91b6_0189(91B6:0189), dtex_91b6_1282(91B6:1282)
 */
uint16_t dbg_8def_273a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->bx = (uint16_t)((uint16_t)0x2759U);
    cpu->cx = (uint16_t)((uint16_t)0x000FU);
L_9063B:
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    if ((--cpu->cx, cpu->cx != 0U && !B0_ZF(cpu))) goto L_9063B;
    if (B0_ZF(cpu)) goto L_90647;
    goto L_90769;
L_90647:
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x1EU))); return cpu->ax;
L_90769:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->bx = (uint16_t)((uint16_t)0x288DU);
    cpu->cx = (uint16_t)((uint16_t)0x0008U);
L_90772:
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    if ((--cpu->cx, cpu->cx != 0U && !B0_ZF(cpu))) goto L_90772;
    if (!B0_ZF(cpu)) goto L_907D5;
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x10U))); return cpu->ax;
L_907D5:
    { uint16_t _ea = (uint16_t)(0x2DD6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (!B0_ZF(cpu)) goto L_907ED;
    b0_far_call(cpu, 0x8DEFU, 0x0F5EU); /* dbg_8def_0f5e */
    b0_far_call(cpu, 0x91B6U, 0x1282U); /* dtex_91b6_1282 */
    goto L_90869;
L_907ED:
    b0_far_call(cpu, 0x8DEFU, 0x0F5EU); /* dbg_8def_0f5e */
    b0_far_call(cpu, 0x91B6U, 0x0189U); /* dtex_91b6_0189 */
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_far_call(cpu, 0x8DEFU, 0x0FDAU); /* dbg_8def_0fda */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0007U);
    if (B0_ZF(cpu)) goto L_9080E;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0009U);
    if (!B0_ZF(cpu)) goto L_90833;
L_9080E:
    { uint16_t _ea = (uint16_t)(0x2E06U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->si)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x2E0AU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2E0CU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    B0_SET_LO(cpu->cx, (uint8_t)0x03U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x2E0EU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2E10U)));
    goto L_90856;
L_90833:
    { uint16_t _ea = (uint16_t)(0x2DE6U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->si)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x2DFAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DFCU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    B0_SET_LO(cpu->cx, (uint8_t)0x03U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x2DFEU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2E00U)));
L_90856:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8DEFU, 0x26DEU); /* dbg_8def_26de */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_90869:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_297f @ 8DEF:297F (phys 0x9086F, 60B, 27 insns)
 * @address 8DEF:297F (phys 0x9086F, 60 bytes, 27 insns)
 * @ghidra bool FUN_9000_086f(undefined2 param_1,char *param_2,char *param_3);
 */
uint16_t dbg_8def_297f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0016U));
L_9087A:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_90898;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xEU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    (void)b0_sub8(cpu, B0_AL(cpu), b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    if (!B0_ZF(cpu)) goto L_90898;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_9087A;
L_90898:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_908A3;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_908A5;
L_908A3:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_908A5:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_29bb @ 8DEF:29BB (phys 0x908AB, 696B, 217 insns)
 * @address 8DEF:29BB (phys 0x908AB, 696 bytes, 217 insns)
 * @ghidra void FUN_9000_08ab(void);
 * @calls common_memcpy_ds(F9A4:0000), dbg_8def_0046(8DEF:0046), dbg_8def_1a49(8DEF:1A49), dbg_8def_1d04(8DEF:1D04), dbg_8def_297f(8DEF:297F), diag_draw_polygons(82B5:0000), dss_81b4_0000(81B4:0000), dtex_91b6_01dd(91B6:01DD), dtex_9452_045e(9452:045E), dtex_9452_05b7(9452:05B7), ... (+2 more)
 */
uint16_t dbg_8def_29bb(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0020U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x2E2AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x81B4U, 0x0000U); /* dss_81b4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    { uint16_t _ea = (uint16_t)(0x2DAEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2DEAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9090B;
    { uint16_t _ea = (uint16_t)(0x2E2EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x2DAEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x8DEFU, 0x297FU); /* dbg_8def_297f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_9090B;
    goto L_90A68;
L_9090B:
    { uint16_t _ea = (uint16_t)(0x2DEAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9092C;
    b0_far_call(cpu, 0x8DEFU, 0x1D04U); /* dbg_8def_1d04 */
    { uint16_t _ea = (uint16_t)(0x2DCEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_9092C:
    cpu->ax = (uint16_t)((uint16_t)0x002AU);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x2E16U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF0BBU, 0x01A7U); /* far_f0bb_01a7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x2DCEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x002AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x2EDEU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->dx);
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2DAEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x20U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x10U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x12U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2DBEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x20U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x2E2AU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x2DAEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    { uint16_t _ea = (uint16_t)(0x2DF2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0000U));
L_909C9:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x000BU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_909E7;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x2DF6U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2DF8U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)))));
    goto L_909C9;
L_909E7:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0000U));
L_909EC:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x000CU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_90A0A;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x2E02U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2E04U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)))));
    goto L_909EC;
L_90A0A:
    { uint16_t _ea = (uint16_t)(0x2DAEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x12U)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x14U))));
    if (!B0_ZF(cpu)) goto L_90A24;
    { uint16_t _ea = (uint16_t)(0x2DF6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)((uint16_t)0x0000U));
L_90A24:
    { uint16_t _ea = (uint16_t)(0x2DAEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_90A3C;
    { uint16_t _ea = (uint16_t)(0x2DF6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)((uint16_t)0x0000U));
L_90A3C:
    { uint16_t _ea = (uint16_t)(0x2DAEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_90A56;
    { uint16_t _ea = (uint16_t)(0x2DF6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xEU), (uint16_t)((uint16_t)0x0000U));
L_90A56:
    { uint16_t _ea = (uint16_t)(0x2DAAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x2DEAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_90A68:
    { uint16_t _ea = (uint16_t)(0x2DD6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x2DEEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x2E1AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
L_90A84:
    { uint16_t _ea = (uint16_t)(0x2E1EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->dx));
    if (B0_ZF(cpu)) goto L_90AC6;
    { uint16_t _ea = (uint16_t)(0x2E1EU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    { uint16_t _ea = (uint16_t)(0x2DAEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x8DEFU, 0x297FU); /* dbg_8def_297f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_90AC6;
    { uint16_t _ea = (uint16_t)(0x2E1EU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    goto L_90A84;
L_90AC6:
    { uint16_t _ea = (uint16_t)(0x2E1EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    if (B0_ZF(cpu)) goto L_90B05;
    { uint16_t _ea = (uint16_t)(0x2E1EU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_90AE5:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    if (B0_ZF(cpu)) goto L_90B05;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2DEEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    goto L_90AE5;
L_90B05:
    b0_far_call(cpu, 0x8DEFU, 0x0046U); /* dbg_8def_0046 */
    cpu->ax = (uint16_t)((uint16_t)0x0018U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DD4U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2DD2U)));
    b0_far_call(cpu, 0x91B6U, 0x01DDU); /* dtex_91b6_01dd */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_far_call(cpu, 0x8DEFU, 0x1A49U); /* dbg_8def_1a49 */
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2E34U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2E32U)));
    b0_far_call(cpu, 0x82B5U, 0x0000U); /* diag_draw_polygons */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x045EU); /* dtex_9452_045e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x2E36U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x82B5U, 0x0000U); /* diag_draw_polygons */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x9452U, 0x05B7U); /* dtex_9452_05b7 */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_2c73 @ 8DEF:2C73 (phys 0x90B63, 237B, 82 insns)
 * @address 8DEF:2C73 (phys 0x90B63, 237 bytes, 82 insns)
 * @ghidra void FUN_9000_0b63(void);
 * @calls dbg_8def_222e(8DEF:222E), dbg_8def_29bb(8DEF:29BB), diag_prepare_screen(82B5:00D6), dss_81db_0000(81DB:0000), dtex_919a_0000(919A:0000), dtex_91b6_0094(91B6:0094), dtex_91b6_02a0(91B6:02A0), dtex_91b6_036e(91B6:036E), dtex_9378_0000(9378:0000), far_e206_0000(E206:0000), ... (+2 more)
 */
uint16_t dbg_8def_2c73(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x004AU));
    b0_far_call(cpu, 0x82B5U, 0x00D6U); /* diag_prepare_screen */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x2DBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x81DBU, 0x0000U); /* dss_81db_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x49U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x82B5U, 0x0104U); /* post_hw_82b5_0104 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2EC0U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2EBEU)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x82B5U, 0x0104U); /* post_hw_82b5_0104 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x14U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x49U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x82B5U, 0x01B2U); /* post_hw_82b5_01b2 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0x91B6U, 0x02A0U); /* dtex_91b6_02a0 */
    b0_far_call(cpu, 0x91B6U, 0x0094U); /* dtex_91b6_0094 */
    b0_far_call(cpu, 0x8DEFU, 0x29BBU); /* dbg_8def_29bb */
    { uint16_t _ea = (uint16_t)(0x2DC2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_90BE4:
    b0_far_call(cpu, 0x919AU, 0x0000U); /* dtex_919a_0000 */
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x4AU), (uint8_t)(B0_AL(cpu)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)), (uint8_t)0xFFU);
    if (B0_ZF(cpu)) goto L_90C17;
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9378U, 0x0000U); /* dtex_9378_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)), (uint8_t)0x0DU);
    if (B0_ZF(cpu)) goto L_90C12;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)), (uint8_t)0x3CU);
    if (B0_ZF(cpu)) goto L_90C12;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)), (uint8_t)0x3EU);
    if (!B0_ZF(cpu)) goto L_90C17;
L_90C12:
    b0_far_call(cpu, 0x8DEFU, 0x222EU); /* dbg_8def_222e */
L_90C17:
    { uint16_t _ea = (uint16_t)(0x2DC2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_90BE4;
    { uint16_t _ea = (uint16_t)(0x2DAEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    { uint16_t _ea = (uint16_t)(0x2E2EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    b0_far_call(cpu, 0x91B6U, 0x036EU); /* dtex_91b6_036e */
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_8def_2d60 @ 8DEF:2D60 (phys 0x90C50, 69B, 21 insns)
 * @address 8DEF:2D60 (phys 0x90C50, 69 bytes, 21 insns)
 * @ghidra void FUN_9000_0c50(void);
 */
uint16_t dbg_8def_2d60(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x2E1AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x2E1EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x2E2EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x2DEAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x2E12U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dbg_90f1_0000 @ 90F1:0000 (phys 0x90F10, 69B, 30 insns)
 * @address 90F1:0000 (phys 0x90F10, 69 bytes, 30 insns)
 * @ghidra void FUN_9000_0f10(void);
 * @calls far_e082_0000(E082:0000)
 */
uint16_t dbg_90f1_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint8_t)((uint8_t)0x16U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x5U), (uint8_t)((uint8_t)0x05U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint8_t)(B0_AL(cpu)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x3U), (uint8_t)(B0_AL(cpu)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint8_t)(B0_AL(cpu)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(B0_AL(cpu)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE082U, 0x0000U); /* far_e082_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}
