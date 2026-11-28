/**
 * @file gpib_rs232_parser.c
 * @brief Tektronix 11801 Executive Processor (EXP Bank 0) — GPIB (IEEE-488) & RS-232 Command Parser, Event Queue & Queries (Complete).
 *
 * Complete C99 reconstruction of all remaining GPIB/RS-232 parser, YACC/LR(1)
 * grammar engine, keyword lookup, ID/FPS/STO serialization, and query routines
 * in ROM 0x9B200..0xAF02F (U240/U230 & U210/U220). Complements gpib_rs232_ui.c.
 *
 * Functions reconstructed in this module: 165
 */

#include "bank0_internal.h"

/**
 * @brief gpib_9b20_0000 @ 9B20:0000 (phys 0x9B200, 36B, 18 insns)
 * @address 9B20:0000 (phys 0x9B200, 36 bytes, 18 insns)
 * @ghidra void FUN_9000_b200(void);
 * @calls far_f2eb_0549(F2EB:0549)
 */
uint16_t gpib_9b20_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0037U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF2EBU, 0x0549U); /* far_f2eb_0549 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x576U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_9b20_0024 @ 9B20:0024 (phys 0x9B224, 32B, 16 insns)
 * @address 9B20:0024 (phys 0x9B224, 32 bytes, 16 insns)
 * @ghidra void FUN_9000_b224(void);
 * @calls far_f2eb_0575(F2EB:0575)
 */
uint16_t gpib_9b20_0024(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0038U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF2EBU, 0x0575U); /* far_f2eb_0575 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x57AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief VRTX Task 14 (prio 80, Bank 0, FPU): RS-232 remote command parser
 * @address 9B20:0044 (phys 0x9B244, 1330 bytes, 371 insns)
 * @ghidra void FUN_9000_b244(void);
 * @calls common_memcpy_ds(F9A4:0000), common_str_copy(F98B:00A0), common_str_len(F98B:00E6), common_vrtx_get_tid(EFEB:05D7), common_vrtx_lock(EFEB:07BD), common_vrtx_qwait(EFEB:07A1), common_vrtx_sleep_80ms(EFEB:060D), common_vrtx_unlock(EFEB:07C3), far_e2ac_0000(E2AC:0000), far_ec72_03d1(EC72:03D1), ... (+14 more)
 */
uint16_t task14_rs232_parser(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0498U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x494U), (uint16_t)((uint16_t)0x0001U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x494U)));
    b0_far_call(cpu, 0xECF2U, 0x0000U); /* far_ecf2_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_far_call(cpu, 0xEFEBU, 0x07BDU); /* common_vrtx_lock */
    { uint16_t _ea = (uint16_t)(0x57EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x582U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x134U), (uint16_t)((uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x134U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEF35U, 0x0000U); /* far_ef35_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x586U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x58AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x58EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x592U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x596U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFEU));
    { uint16_t _ea = (uint16_t)(0x59AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x59EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (B0_ZF(cpu)) goto L_9B2D2;
    goto L_9B541;
L_9B2D2:
    b0_far_call(cpu, 0xEFEBU, 0x05D7U); /* common_vrtx_get_tid */
    { uint16_t _ea = (uint16_t)(0x5A2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x5A6U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x5A8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x498U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x496U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x498U); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x5AAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0x4U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x498U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    { uint16_t _ea = (uint16_t)(0x5AAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x5AEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x5B2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x5B6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0x0000U));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_9B331:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x001AU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9B35D;
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x5BAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x5BCU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x5BAU))));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0xFFFFU));
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_9B331;
L_9B35D:
    { uint16_t _ea = (uint16_t)(0x5BEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)((uint16_t)0x0800U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF0BBU, 0x0034U); /* far_f0bb_0034 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x5C2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x136U), (uint16_t)((uint16_t)0x0001U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1B6U), (uint8_t)((uint8_t)0x45U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1B5U), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x678U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x676U)));
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x240U), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x678U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x676U)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x23EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x494U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9BC4U, 0x0000U); /* gpib_9bc4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1B6U), (uint8_t)((uint8_t)0x56U));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x680U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x67EU)));
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x240U), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x680U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x67EU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x23EU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x494U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9BC4U, 0x0000U); /* gpib_9bc4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x5C6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (B0_ZF(cpu)) goto L_9B413;
    goto L_9B50D;
L_9B413:
    { uint16_t _ea = (uint16_t)(0x5CAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x5CEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x5D2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x5D6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x5DAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x5DEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x5E2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x5E6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x5EAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x5EEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x5F2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x5F6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0200U));
    b0_fpu_op(cpu, "fld qword ptr cs:[0x5fe]");
    { uint16_t _ea = (uint16_t)(0x5FAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fstp qword ptr [di]");
    b0_fpu_op(cpu, "fldz ");
    { uint16_t _ea = (uint16_t)(0x606U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fstp qword ptr [di]");
    b0_fpu_op(cpu, "fldz ");
    { uint16_t _ea = (uint16_t)(0x60AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fstp dword ptr [di]");
    b0_fpu_op(cpu, "fld qword ptr cs:[0x612]");
    b0_fpu_op(cpu, "fdiv qword ptr cs:[0x61a]");
    { uint16_t _ea = (uint16_t)(0x60EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fstp dword ptr [di]");
    { uint16_t _ea = (uint16_t)(0x622U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x626U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0007U));
    b0_fpu_op(cpu, "fld qword ptr cs:[0x612]");
    { uint16_t _ea = (uint16_t)(0x62AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fstp dword ptr [di]");
    b0_fpu_op(cpu, "fldz ");
    { uint16_t _ea = (uint16_t)(0x62EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fstp dword ptr [di]");
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_9B4E4:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0008U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9B4FE;
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x632U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x634U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_9B4E4;
L_9B4FE:
    { uint16_t _ea = (uint16_t)(0x632U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x10U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)((uint16_t)0x0001U));
L_9B50D:
    b0_far_call(cpu, 0xF487U, 0x0000U); /* far_f487_0000 */
    b0_far_call(cpu, 0xF487U, 0x005FU); /* far_f487_005f */
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x494U)));
    b0_far_call(cpu, 0xA7AFU, 0x0000U); /* gpib_a7af_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_far_call(cpu, 0xEFEBU, 0x07C3U); /* common_vrtx_unlock */
    { uint16_t _ea = (uint16_t)(0x636U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(0x63AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xEFEBU, 0x07A1U); /* common_vrtx_qwait */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_9B5FB;
L_9B541:
    { uint16_t _ea = (uint16_t)(0x63EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9B585;
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x672U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x674U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x124U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x122U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x126U), (uint16_t)((uint16_t)0x0003U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12EU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x134U), (uint16_t)((uint16_t)0xFFFCU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x132U), (uint16_t)((uint16_t)0x0001U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x134U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEF35U, 0x0000U); /* far_ef35_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_9B5BD;
L_9B585:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x67AU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x67CU)));
    { uint16_t _ea = (uint16_t)(0x642U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x59AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x598U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x596U)));
    b0_far_call(cpu, 0xEF35U, 0x0000U); /* far_ef35_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x59AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_9B5BD:
    { uint16_t _ea = (uint16_t)(0x646U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0191U);
    if (B0_ZF(cpu)) goto L_9B5E5;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x64CU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x64AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x648U)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_9B5E5:
    b0_far_call(cpu, 0xEFEBU, 0x07C3U); /* common_vrtx_unlock */
    { uint16_t _ea = (uint16_t)(0x5DAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_9B5FB;
    b0_far_call(cpu, 0xFAD2U, 0x0085U); /* far_fad2_0085 */
L_9B5FB:
    { uint16_t _ea = (uint16_t)(0x5D6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9B60D;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x134U), (uint16_t)((uint16_t)0xFFFBU));
    goto L_9B613;
L_9B60D:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x134U), (uint16_t)((uint16_t)0x0000U));
L_9B613:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x134U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEF35U, 0x0000U); /* far_ef35_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x494U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC72U, 0x03D1U); /* far_ec72_03d1 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x576U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x120U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x57AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x11EU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x64EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xF6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x652U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x654U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xF2U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xF0U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x656U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x658U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x65AU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x65CU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xF2U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9B6A4;
    { uint16_t _ea = (uint16_t)(0x59EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub8(cpu, B0_AL(cpu), (uint8_t)0x01U);
    if (!B0_ZF(cpu)) goto L_9B6A4;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x494U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xECF2U, 0x006FU); /* far_ecf2_006f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_9B6A4:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x494U)));
    b0_far_call(cpu, 0xECF2U, 0x0029U); /* far_ecf2_0029 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF7D0U, 0x0031U); /* far_f7d0_0031 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x65EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x59EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (B0_ZF(cpu)) goto L_9B6D6;
    goto L_9B762;
L_9B6D6:
    { uint16_t _ea = (uint16_t)(0x662U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9B6E7;
    b0_far_call(cpu, 0xEFEBU, 0x060DU); /* common_vrtx_sleep_80ms */
    goto L_9B6D6;
L_9B6E7:
    { uint16_t _ea = (uint16_t)(0x63EU); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x666U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x66AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9B753;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x490U), (uint16_t)((uint16_t)0x000BU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x48AU), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x66EU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x670U)));
    { uint16_t _ea = (uint16_t)(0x58AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x648U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x646U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x670U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x66EU)));
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_far_call(cpu, 0xE2ACU, 0x0000U); /* far_e2ac_0000 */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x494U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xA78EU, 0x0000U); /* gpib_a78e_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_9B753:
    { uint16_t _ea = (uint16_t)(0x63EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9B762;
    b0_far_call(cpu, 0xA7C1U, 0x0794U); /* gpib_a7c1_0794 */
L_9B762:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x494U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9C7CU, 0x0000U); /* gpib_9c7c_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_9b8b_0000 @ 9B8B:0000 (phys 0x9B8B0, 36B, 18 insns)
 * @address 9B8B:0000 (phys 0x9B8B0, 36 bytes, 18 insns)
 * @ghidra void FUN_9000_b8b0(void);
 * @calls far_f2eb_0549(F2EB:0549)
 */
uint16_t gpib_9b8b_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x002AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF2EBU, 0x0549U); /* far_f2eb_0549 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x30AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_9b8b_0024 @ 9B8B:0024 (phys 0x9B8D4, 32B, 16 insns)
 * @address 9B8B:0024 (phys 0x9B8D4, 32 bytes, 16 insns)
 * @ghidra void FUN_9000_b8d4(void);
 * @calls far_f2eb_0575(F2EB:0575)
 */
uint16_t gpib_9b8b_0024(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x002BU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF2EBU, 0x0575U); /* far_f2eb_0575 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x30EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief VRTX Task 12 (prio 80, Bank 0, FPU): GPIB remote command parser
 * @address 9B8B:0044 (phys 0x9B8F4, 709 bytes, 211 insns)
 * @ghidra void FUN_9000_b8f4(void);
 * @calls common_memcpy_ds(F9A4:0000), common_outb(F7DE:0015), common_vrtx_get_tid(EFEB:05D7), common_vrtx_lock(EFEB:07BD), common_vrtx_qwait(EFEB:07A1), common_vrtx_sleep_80ms(EFEB:060D), common_vrtx_unlock(EFEB:07C3), far_e673_0123(E673:0123), far_ec72_03d1(EC72:03D1), far_ecf2_0000(ECF2:0000), ... (+9 more)
 */
uint16_t task12_gpib_parser(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0494U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x494U), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x494U)));
    b0_far_call(cpu, 0xECF2U, 0x0000U); /* far_ecf2_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_far_call(cpu, 0xEFEBU, 0x07BDU); /* common_vrtx_lock */
    { uint16_t _ea = (uint16_t)(0x312U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x316U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x31AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x31EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x322U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x134U), (uint16_t)((uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x134U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE673U, 0x0123U); /* far_e673_0123 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x47CU));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    { uint16_t _ea = (uint16_t)(0x326U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x47EU));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    { uint16_t _ea = (uint16_t)(0x32AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x32EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (B0_ZF(cpu)) goto L_9B981;
    goto L_9BA33;
L_9B981:
    b0_far_call(cpu, 0xEFEBU, 0x05D7U); /* common_vrtx_get_tid */
    { uint16_t _ea = (uint16_t)(0x332U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x336U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_9B9D4;
    { uint16_t _ea = (uint16_t)(0x33AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x33EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_9B9AB:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0008U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9B9C5;
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x342U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x344U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_9B9AB;
L_9B9C5:
    { uint16_t _ea = (uint16_t)(0x342U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x10U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)((uint16_t)0x0001U));
L_9B9D4:
    b0_far_call(cpu, 0xF576U, 0x0000U); /* far_f576_0000 */
    b0_far_call(cpu, 0xF576U, 0x0046U); /* far_f576_0046 */
    { uint16_t _ea = (uint16_t)(0x346U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9BA20;
    { uint16_t _ea = (uint16_t)(0x34EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF78EU, 0x030FU); /* far_f78e_030f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x34AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x356U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF78EU, 0x030FU); /* far_f78e_030f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x352U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
L_9BA20:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x494U)));
    b0_far_call(cpu, 0xA7AFU, 0x0000U); /* gpib_a7af_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_far_call(cpu, 0xEFEBU, 0x07C3U); /* common_vrtx_unlock */
    goto L_9BA7A;
L_9BA33:
    { uint16_t _ea = (uint16_t)(0x35AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0191U);
    if (B0_ZF(cpu)) goto L_9BA5B;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x360U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x35EU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x35CU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_9BA5B:
    b0_far_call(cpu, 0xEFEBU, 0x07C3U); /* common_vrtx_unlock */
    { uint16_t _ea = (uint16_t)(0x362U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x366U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_9BA7A;
    b0_far_call(cpu, 0xFAD2U, 0x0085U); /* far_fad2_0085 */
L_9BA7A:
    { uint16_t _ea = (uint16_t)(0x33AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9BA8C;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x134U), (uint16_t)((uint16_t)0xFFFBU));
    goto L_9BA92;
L_9BA8C:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x134U), (uint16_t)((uint16_t)0x0000U));
L_9BA92:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x134U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE673U, 0x0123U); /* far_e673_0123 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x32EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (!B0_ZF(cpu)) goto L_9BAD1;
    { uint16_t _ea = (uint16_t)(0x36AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(0x36EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xEFEBU, 0x07A1U); /* common_vrtx_qwait */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_9BAC0:
    { uint16_t _ea = (uint16_t)(0x372U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9BAD1;
    b0_far_call(cpu, 0xEFEBU, 0x060DU); /* common_vrtx_sleep_80ms */
    goto L_9BAC0;
L_9BAD1:
    { uint16_t _ea = (uint16_t)(0x376U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x410AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF7DEU, 0x0015U); /* common_outb */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x33EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9BB01;
    { uint16_t _ea = (uint16_t)(0x35AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0190U);
    if (B0_ZF(cpu)) goto L_9BB01;
    cpu->ax = (uint16_t)((uint16_t)0x0098U);
    goto L_9BB04;
L_9BB01:
    cpu->ax = (uint16_t)((uint16_t)0x0018U);
L_9BB04:
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF7DEU, 0x0015U); /* common_outb */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0xF576U, 0x01DCU); /* far_f576_01dc */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x494U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC72U, 0x03D1U); /* far_ec72_03d1 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x30AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x120U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x30EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x11EU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x37AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xF6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x37EU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x380U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xF2U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xF0U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x382U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x384U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x386U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x388U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xF2U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9BB99;
    { uint16_t _ea = (uint16_t)(0x32EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub8(cpu, B0_AL(cpu), (uint8_t)0x01U);
    if (!B0_ZF(cpu)) goto L_9BB99;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x494U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xECF2U, 0x006FU); /* far_ecf2_006f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_9BB99:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x494U)));
    b0_far_call(cpu, 0xECF2U, 0x0029U); /* far_ecf2_0029 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x494U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9C7CU, 0x0000U); /* gpib_9c7c_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_9bc4_0000 @ 9BC4:0000 (phys 0x9BC40, 1056B, 366 insns)
 * @address 9BC4:0000 (phys 0x9BC40, 1056 bytes, 366 insns)
 * @ghidra undefined2 FUN_9000_bc40(undefined2 param_1,undefined4 param_2);
 * @calls common_memcpy_ds(F9A4:0000), common_vrtx_lock(EFEB:07BD), common_vrtx_unlock(EFEB:07C3), far_f0bb_01a7(F0BB:01A7), far_f0bb_032a(F0BB:032A), far_f98b_0050(F98B:0050), gpib_9e1c_02b2(9E1C:02B2), gpib_build_alpha_index(9BC4:07AB), gpib_free_cmd_pair(9BC4:0420)
 */
uint16_t gpib_9bc4_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002CU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x256U)));
    b0_misc_op(cpu, "cwde ");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0020U);
    if (B0_ZF(cpu)) goto L_9BCA0;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x002CU);
    if (B0_ZF(cpu)) goto L_9BCA0;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x000DU);
    if (B0_ZF(cpu)) goto L_9BCA0;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x003AU);
    if (B0_ZF(cpu)) goto L_9BCA0;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x000AU);
    if (B0_ZF(cpu)) goto L_9BCA0;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x003BU);
    if (B0_ZF(cpu)) goto L_9BCA0;
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x254U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9BCA0;
    (void)b0_and8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x2DEU)), (uint8_t)0x80U);
    if (!B0_ZF(cpu)) goto L_9BCA0;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->bx + 0x2DEU)));
    b0_misc_op(cpu, "cwde ");
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_inc16(cpu, cpu->di));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xB58U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xB5AU)));
    (void)b0_and8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x03U);
    if (!B0_ZF(cpu)) goto L_9BCB8;
L_9BCA0:
    cpu->ax = (uint16_t)((uint16_t)0x010BU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x010BU);
    goto L_9C05A;
L_9BCB8:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x35EU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x254U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x35EU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xB5CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF0BBU, 0x01A7U); /* far_f0bb_01a7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x254U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xB5CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF0BBU, 0x01A7U); /* far_f0bb_01a7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U))));
    if (B0_ZF(cpu)) goto L_9BD11;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->dx));
    if (!B0_ZF(cpu)) goto L_9BD36;
L_9BD11:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9BC4U, 0x0420U); /* gpib_free_cmd_pair */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00FFU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x00FFU);
    goto L_9C05A;
L_9BD36:
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_9BD38:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, cpu->si, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x35EU)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9BD6E;
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x2DEU)));
    b0_misc_op(cpu, "cwde ");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0061U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9BD5E;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x007AU);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_9BD5E;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0020U)));
L_9BD5E:
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_9BD38;
L_9BD6E:
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_9BD7B:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, cpu->si, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x254U)));
    if (!B0_CF(cpu)) goto L_9BD9E;
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)));
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->es = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->bx + 0x256U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_9BD7B;
L_9BD9E:
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    { uint16_t _ea = (uint16_t)(0xB64U); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0xB60U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->bx))));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9BDC0;
    goto L_9BE5E;
L_9BDC0:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x000AU));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xB68U)));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xB5CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF0BBU, 0x01A7U); /* far_f0bb_01a7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->dx));
    if (!B0_ZF(cpu)) goto L_9BDE7;
    goto L_9BD11;
L_9BDE7:
    b0_far_call(cpu, 0xEFEBU, 0x07BDU); /* common_vrtx_lock */
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_9BDEE:
    { uint16_t _ea = (uint16_t)(0xB64U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, cpu->si, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9BE28;
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xB6AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cpu->si);
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xB68U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(cpu->si);
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xB68U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_9BDEE;
L_9BE28:
    { uint16_t _ea = (uint16_t)(0xB6AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    if (B0_ZF(cpu)) goto L_9BE41;
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_9BE41:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)));
    { uint16_t _ea = (uint16_t)(0xB6AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0xB60U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x000AU)));
    b0_far_call(cpu, 0xEFEBU, 0x07C3U); /* common_vrtx_unlock */
L_9BE5E:
    b0_far_call(cpu, 0xEFEBU, 0x07BDU); /* common_vrtx_lock */
    { uint16_t _ea = (uint16_t)(0xB64U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9BE99;
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xB6AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0xB64U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0xFFFFU));
    goto L_9C048;
L_9BE99:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x28U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_misc_op(cpu, "cwde ");
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_sub16(cpu, cpu->di, (uint16_t)0x0041U));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xB6EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xB70U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_9BED5;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x28U); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->bx)));
    b0_misc_op(cpu, "cwde ");
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_sub16(cpu, cpu->di, (uint16_t)0x0041U));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xB6EU))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    goto L_9BEDA;
L_9BED5:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0000U));
L_9BEDA:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
L_9BEE2:
    { uint16_t _ea = (uint16_t)(0xB64U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, cpu->si, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9BEEE;
    goto L_9C010;
L_9BEEE:
    { uint16_t _ea = (uint16_t)(0xB6AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cpu->si);
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xB68U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x1CU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)));
    b0_far_call(cpu, 0xF98BU, 0x0050U); /* far_f98b_0050 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9BF68;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x1CU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x1CU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)));
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
    goto L_9C010;
L_9BF64:
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_9BEE2;
L_9BF68:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9BF64;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->si));
L_9BF71:
    { uint16_t _ea = (uint16_t)(0xB64U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9BFD9;
    { uint16_t _ea = (uint16_t)(0xB6AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xB68U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->dx);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)));
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)))));
    goto L_9BF71;
L_9BFD9:
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xB6AU); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0xB64U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xB68U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->bx))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0x2U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0xB64U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
L_9C010:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9C048;
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xB6AU); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0xB64U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xB68U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->bx))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0x2U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0xB64U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
L_9C048:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9C053;
    b0_far_call(cpu, 0x9BC4U, 0x07ABU); /* gpib_build_alpha_index */
L_9C053:
    b0_far_call(cpu, 0xEFEBU, 0x07C3U); /* common_vrtx_unlock */
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_9C05A:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_9bc4_0459 @ 9BC4:0459 (phys 0x9C099, 850B, 277 insns)
 * @address 9BC4:0459 (phys 0x9C099, 850 bytes, 277 insns)
 * @ghidra undefined2 FUN_9000_c099(undefined2 param_1,undefined4 param_2,uint param_3);
 * @calls gpib_a7c1_0000(A7C1:0000)
 */
uint16_t gpib_9bc4_0459(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x011CU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)), (uint16_t)0x0061U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9C0B2;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)), (uint16_t)0x007AU);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_9C0B2;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xEU), (uint16_t)(b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)), (uint16_t)0x0020U)));
L_9C0B2:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->di = (uint16_t)(b0_sub16(cpu, cpu->di, (uint16_t)0x0041U));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xB6EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xB70U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->si = (uint16_t)(cpu->ax);
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!B0_ZF(cpu)) goto L_9C0D2;
    goto L_9C3E3;
L_9C0D2:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->di = (uint16_t)(b0_sub16(cpu, cpu->di, (uint16_t)0x0041U));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xB6EU))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x108U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x104U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10AU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10CU), (uint16_t)((uint16_t)0x0001U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA7C1U, 0x0000U); /* gpib_a7c1_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0061U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9C11C;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x007AU);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_9C11C;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0020U)));
L_9C11C:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x102U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x110U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10EU), (uint16_t)((uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0xB6AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cpu->si);
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xB68U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x114U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x112U), (uint16_t)(cpu->dx));
L_9C148:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x114U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10CU)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9C1A8;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x114U); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10CU)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->es, (uint16_t)(cpu->bx))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0x2U)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_misc_op(cpu, "cwde ");
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if (!B0_ZF(cpu)) goto L_9C1A8;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA7C1U, 0x0000U); /* gpib_a7c1_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0061U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9C18D;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x007AU);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_9C18D;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0020U)));
L_9C18D:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10EU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10EU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10EU)))));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di - 0x104U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10CU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10CU)))));
    goto L_9C148;
L_9C1A8:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x114U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10CU)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    if (B0_ZF(cpu)) goto L_9C1B8;
    goto L_9C26C;
L_9C1B8:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x11CU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x11AU), (uint16_t)(cpu->dx));
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x114U)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x8U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->ax));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x11AU)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di - 0x1U)));
    b0_misc_op(cpu, "cwde ");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    (void)b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0xFF80U);
    if (!B0_ZF(cpu)) goto L_9C24D;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_inc16(cpu, cpu->di));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xB58U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xB5AU)));
    (void)b0_and8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x08U);
    if (!B0_ZF(cpu)) goto L_9C213;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_inc16(cpu, cpu->di));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xB58U))));
    (void)b0_and8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x03U);
    if (!B0_ZF(cpu)) goto L_9C213;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x005FU);
    if (B0_ZF(cpu)) goto L_9C213;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x002FU);
    if (B0_ZF(cpu)) goto L_9C213;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x002EU);
    if (!B0_ZF(cpu)) goto L_9C24D;
L_9C213:
    (void)b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0xFF80U);
    if (!B0_ZF(cpu)) goto L_9C24D;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_inc16(cpu, cpu->di));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xB58U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xB5AU)));
    (void)b0_and8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x08U);
    if (!B0_ZF(cpu)) goto L_9C26C;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->di = (uint16_t)(b0_inc16(cpu, cpu->di));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xB58U))));
    (void)b0_and8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x03U);
    if (!B0_ZF(cpu)) goto L_9C26C;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x005FU);
    if (B0_ZF(cpu)) goto L_9C26C;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x002FU);
    if (B0_ZF(cpu)) goto L_9C26C;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x002EU);
    if (B0_ZF(cpu)) goto L_9C26C;
L_9C24D:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10EU)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x110U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10AU), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x114U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x112U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x118U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x116U), (uint16_t)(cpu->dx));
L_9C26C:
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    cpu->ax = (uint16_t)(cpu->si);
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x108U)));
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_9C29D;
    { uint16_t _ea = (uint16_t)(0xB6AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cpu->si);
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xB68U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x114U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x112U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x114U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10CU)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9C2A8;
    goto L_9C2F9;
L_9C29D:
    (void)b0_sub16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x108U)));
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_9C2A6;
    goto L_9C148;
L_9C2A6:
    goto L_9C2F9;
L_9C2A8:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10CU)), (uint16_t)0x0001U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_9C29D;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x106U), (uint16_t)((uint16_t)0x0001U));
L_9C2B5:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x106U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10CU)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9C2EF;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x106U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di - 0x104U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x11AU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x114U); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x106U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->es, (uint16_t)(cpu->bx))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0x2U)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_misc_op(cpu, "cwde ");
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x11AU)));
    if (!B0_ZF(cpu)) goto L_9C2EF;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x106U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x106U)))));
    goto L_9C2B5;
L_9C2EF:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x106U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10CU)));
    if (B0_ZF(cpu)) goto L_9C29D;
L_9C2F9:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10AU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9C303;
    goto L_9C396;
L_9C303:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x16U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)))));
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x16U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x18U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x118U); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x001EU));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0xAU))));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9C332;
L_9C32C:
    cpu->ax = (uint16_t)((uint16_t)0x010AU);
    goto L_9C3E5;
L_9C332:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x14U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x14U)))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x14U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0032U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_9C346;
    cpu->ax = (uint16_t)((uint16_t)0x010CU);
    goto L_9C3E5;
L_9C346:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x118U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x106U), (uint16_t)(cpu->ax));
L_9C352:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x106U)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9C391;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x16U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, cpu->di));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x11CU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x11AU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x118U); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x106U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0x4U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0x6U)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_misc_op(cpu, "cwde ");
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x11CU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x106U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x106U)))));
    goto L_9C352;
L_9C391:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_9C3E5;
L_9C396:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x001EU));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10EU))));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9C32C;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10EU)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x106U), (uint16_t)(cpu->ax));
L_9C3AE:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x106U)), (uint16_t)0x0000U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_9C3E3;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x16U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x11AU), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x11AU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x106U)));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->es = (uint16_t)(b0_pop(cpu));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx - 0x104U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x106U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x106U)))));
    goto L_9C3AE;
L_9C3E3:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_9C3E5:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_9bc4_0a89 @ 9BC4:0A89 (phys 0x9C6C9, 207B, 71 insns)
 * @address 9BC4:0A89 (phys 0x9C6C9, 207 bytes, 71 insns)
 * @ghidra void FUN_9000_c6c9(void);
 * @calls common_vrtx_lock(EFEB:07BD), common_vrtx_unlock(EFEB:07C3), far_f0bb_032a(F0BB:032A)
 */
uint16_t gpib_9bc4_0a89(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_far_call(cpu, 0xEFEBU, 0x07BDU); /* common_vrtx_lock */
    { uint16_t _ea = (uint16_t)(0xB6AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0xB60U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0xB64U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_9C708:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x001AU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9C734;
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xB6EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xB70U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xB6EU))));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0xFFFFU));
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_9C708;
L_9C734:
    b0_far_call(cpu, 0xEFEBU, 0x07C3U); /* common_vrtx_unlock */
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_9C73B:
    (void)b0_sub16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9C77C;
    cpu->ax = (uint16_t)(cpu->si);
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xB68U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(cpu->si);
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xB68U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_9C73B;
L_9C77C:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    if (B0_ZF(cpu)) goto L_9C792;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_9C792:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_9c7c_0000 @ 9C7C:0000 (phys 0x9C7C0, 1161B, 283 insns)
 * @address 9C7C:0000 (phys 0x9C7C0, 1161 bytes, 283 insns)
 * @ghidra int * FUN_9000_c7c0(undefined2 param_1,int *param_2,char *param_3,undefined2 param_4,undefined2 param_5);
 * @calls gpib_9c7c_048f(9C7C:048F), gpib_9cd2_0000(9CD2:0000), gpib_a619_0000(A619:0000), gpib_a655_0000(A655:0000), gpib_a7c1_0794(A7C1:0794)
 */
uint16_t gpib_9c7c_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x006CU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1EU));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x68U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x66U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x16U), (uint16_t)((uint16_t)0x011EU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xEU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x10U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x398U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x396U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x39AU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x39CU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3A0U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x12U), (uint16_t)((uint16_t)0x0001U));
L_9C808:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x532U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x534U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x14U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xAU), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0x9CD2U, 0x0000U); /* gpib_9cd2_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_9C855;
    { uint16_t _ea = (uint16_t)(0x536U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_9C855:
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x5EU));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x53AU); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x1EU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)), (uint16_t)0x0002U)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
L_9C889:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x1EU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)(b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)), (uint16_t)0x0002U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_9C89D;
    goto L_9CA23;
L_9C89D:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U))));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    cpu->si = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x12U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x14U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6CU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6AU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0xEU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0x10U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6CU))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x62U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x60U), (uint16_t)(cpu->dx));
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0xEU))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0008U);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_9C8F0;
    goto L_9C97A;
L_9C8F0:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)((uint16_t)0x0000U));
L_9C8F5:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
L_9C8F8:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_9C903;
    goto L_9C9AC;
L_9C903:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U))));
    cpu->ax = (uint16_t)(b0_sar16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x62U))));
    cpu->es = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x60U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->bx)));
    if (!B0_ZF(cpu)) goto L_9C952;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
L_9C92C:
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x62U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x60U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0xAU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0xCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0001U));
    goto L_9C9AC;
L_9C952:
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x62U))));
    cpu->es = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x60U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->bx)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9C970;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    goto L_9C8F5;
L_9C970:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    goto L_9C8F8;
L_9C97A:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
L_9C97F:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9C9AC;
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x62U))));
    cpu->es = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x60U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->bx)));
    if (!B0_ZF(cpu)) goto L_9C9A7;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    goto L_9C92C;
L_9C9A7:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    goto L_9C97F;
L_9C9AC:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9CA0A;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x1AU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->si = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
L_9C9BA:
    cpu->si = (uint16_t)(b0_or16(cpu, cpu->si, cpu->si));
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_9C9F1;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x68U)));
    if (!B0_CF(cpu)) goto L_9C9FF;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x1AU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6CU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6AU), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)), (uint16_t)0x0002U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x1EU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, cpu->ax));
    cpu->es = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6AU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->si = (uint16_t)(b0_dec16(cpu, cpu->si));
    goto L_9C9BA;
L_9C9F1:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    if (B0_ZF(cpu)) goto L_9C9FC;
    goto L_9C889;
L_9C9FC:
    goto L_9CC0D;
L_9C9FF:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0x00A0U));
    goto L_9CC01;
L_9CA0A:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000CU);
    if (B0_ZF(cpu)) goto L_9CA1A;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0x009DU));
L_9CA1A:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    goto L_9CC05;
L_9CA23:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    if (B0_ZF(cpu)) goto L_9CA31;
    goto L_9CAE6;
L_9CA31:
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    if (!B0_ZF(cpu)) goto L_9CA39;
    goto L_9CACE;
L_9CA39:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0007U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_9CAB7;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x28AU))); return cpu->ax;
L_9CAB7:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9CD2U, 0x0000U); /* gpib_9cd2_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_9C9F1;
L_9CACE:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA655U, 0x0000U); /* gpib_a655_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_9CAE3;
    goto L_9C9F1;
L_9CAE3:
    goto L_9CC0D;
L_9CAE6:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9CAEF;
    goto L_9CBF1;
L_9CAEF:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x271CU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000CU);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_9CAFD;
    goto L_9CBDD;
L_9CAFD:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x346U))); return cpu->ax;
L_9CBDD:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)));
    b0_far_call(cpu, 0xA619U, 0x0000U); /* gpib_a619_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    goto L_9C9F1;
L_9CBF1:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000CU);
    if (B0_ZF(cpu)) goto L_9CC01;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0x009DU));
L_9CC01:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
L_9CC05:
    b0_far_call(cpu, 0x9C7CU, 0x048FU); /* gpib_9c7c_048f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_9CC0D:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000BU);
    if (B0_ZF(cpu)) goto L_9CC1B;
    goto L_9C808;
L_9CC1B:
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xEU), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_9CC2A;
    goto L_9C808;
L_9CC2A:
    { uint16_t _ea = (uint16_t)(0x546U); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x53EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9CC41;
    goto L_9C808;
L_9CC41:
    b0_far_call(cpu, 0xA7C1U, 0x0794U); /* gpib_a7c1_0794 */
    goto L_9C808;
    return cpu->ax;
}

/**
 * @brief gpib_9c7c_048f @ 9C7C:048F (phys 0x9CC4F, 163B, 60 insns)
 * @address 9C7C:048F (phys 0x9CC4F, 163 bytes, 60 insns)
 * @ghidra void FUN_9000_cc4f(undefined2 param_1,int *param_2);
 * @calls gpib_9e1c_01b0(9E1C:01B0), gpib_a619_02e2(A619:02E2), gpib_a78e_0000(A78E:0000), gpib_report_event(9E1C:0000)
 */
uint16_t gpib_9c7c_048f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0x9E1CU, 0x0000U); /* gpib_report_event */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9E1CU, 0x01B0U); /* gpib_9e1c_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x54AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9CCCF;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_9CCCF;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000BU);
    if (!B0_ZF(cpu)) goto L_9CCC2;
    { uint16_t _ea = (uint16_t)(0x536U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9CCC2;
    { uint16_t _ea = (uint16_t)(0x54EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    if (!B0_ZF(cpu)) goto L_9CCC2;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    goto L_9CCE4;
L_9CCC2:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA78EU, 0x0000U); /* gpib_a78e_0000 */
    goto L_9CCE9;
L_9CCCF:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000BU);
    if (!B0_ZF(cpu)) goto L_9CCEC;
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU)), (uint16_t)0x0000U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_9CCEC;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
L_9CCE4:
    b0_far_call(cpu, 0xA619U, 0x02E2U); /* gpib_a619_02e2 */
L_9CCE9:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_9CCEC:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_9cd2_0000 @ 9CD2:0000 (phys 0x9CD20, 1399B, 187 insns)
 * @address 9CD2:0000 (phys 0x9CD20, 1399 bytes, 187 insns)
 * @ghidra void FUN_9000_cd20(undefined2 param_1,int *param_2,undefined4 param_3);
 * @calls far_f576_0302(F576:0302), gpib_9bc4_0459(9BC4:0459), gpib_9cd2_0577(9CD2:0577), gpib_9d40_0221(9D40:0221), gpib_9d84_0000(9D84:0000), gpib_9dbe_0000(9DBE:0000), gpib_a7c1_0000(A7C1:0000)
 */
uint16_t gpib_9cd2_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
L_9CD28:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA7C1U, 0x0000U); /* gpib_a7c1_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_9CD52;
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9CD52;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x000DU);
    if (B0_ZF(cpu)) goto L_9CD70;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x000AU);
    if (B0_ZF(cpu)) goto L_9CD70;
L_9CD52:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_9CD70;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9CDB0;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x000AU);
    if (!B0_ZF(cpu)) goto L_9CDB0;
    { uint16_t _ea = (uint16_t)(0x6C2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_9CDB0;
L_9CD70:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x000AU);
    if (!B0_ZF(cpu)) goto L_9CD96;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9CD96;
    { uint16_t _ea = (uint16_t)(0x6C2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_9CD96;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF576U, 0x0302U); /* far_f576_0302 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_9CD96:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)((uint16_t)0x000BU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0x4U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x12U), (uint16_t)((uint16_t)0x0001U));
    goto L_9D291;
L_9CDB0:
    (void)b0_and16(cpu, cpu->si, (uint16_t)0xFF80U);
    if (B0_ZF(cpu)) goto L_9CDB9;
    goto L_9D26B;
L_9CDB9:
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_inc16(cpu, cpu->di));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x6C6U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x6C8U)));
    (void)b0_and8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x03U);
    if (B0_ZF(cpu)) goto L_9CE0A;
    b0_push(cpu, cpu->si);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9BC4U, 0x0459U); /* gpib_9bc4_0459 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_9CDE6;
    goto L_9CD28;
L_9CDE6:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9CDEF;
    goto L_9D278;
L_9CDEF:
    b0_push(cpu, cpu->si);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9D84U, 0x0000U); /* gpib_9d84_0000 */
L_9CE01:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_9CE04:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    goto L_9D278;
L_9CE0A:
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_inc16(cpu, cpu->di));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x6C6U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x6C8U)));
    (void)b0_and8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x08U);
    if (B0_ZF(cpu)) goto L_9CE36;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->si);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9DBEU, 0x0000U); /* gpib_9dbe_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    goto L_9CE04;
L_9CE36:
    cpu->ax = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)((uint16_t)0x012CU);
    cpu->cx = (uint16_t)((uint16_t)0x000BU);
L_9CE3E:
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    if ((--cpu->cx, cpu->cx != 0U && !B0_ZF(cpu))) goto L_9CE3E;
    if (B0_ZF(cpu)) goto L_9CE4A;
    goto L_9D196;
L_9CE4A:
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x16U))); return cpu->ax;
L_9CF8B:
    b0_push(cpu, cpu->si);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9D40U, 0x0221U); /* gpib_9d40_0221 */
    goto L_9CE01;
L_9D196:
    b0_push(cpu, cpu->si);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9D40U, 0x0221U); /* gpib_9d40_0221 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_9D1B5;
    goto L_9D278;
L_9D1B5:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x003AU);
    if (B0_ZF(cpu)) goto L_9D1BF;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x002CU);
    if (!B0_ZF(cpu)) goto L_9D21E;
L_9D1BF:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9D1F4;
L_9D1C7:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA7C1U, 0x0000U); /* gpib_a7c1_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0020U);
    if (B0_ZF(cpu)) goto L_9D1C7;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x000DU);
    if (B0_ZF(cpu)) goto L_9D1C7;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x000AU);
    if (!B0_ZF(cpu)) goto L_9D209;
    { uint16_t _ea = (uint16_t)(0x6C2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_9D209;
    goto L_9D1C7;
L_9D1F4:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA7C1U, 0x0000U); /* gpib_a7c1_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0020U);
    if (B0_ZF(cpu)) goto L_9D1F4;
L_9D209:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x16U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)))));
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x16U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bx));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x18U), (uint16_t)(cpu->si));
    goto L_9D291;
L_9D21E:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x003FU);
    if (!B0_ZF(cpu)) goto L_9D291;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9CD2U, 0x0577U); /* gpib_9cd2_0577 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_9CE04;
L_9D26B:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0xFFFEU);
    if (B0_ZF(cpu)) goto L_9D273;
    goto L_9CF8B;
L_9D273:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x009DU));
L_9D278:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9D291;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)((uint16_t)0x000CU));
L_9D291:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_9cd2_0577 @ 9CD2:0577 (phys 0x9D297, 331B, 125 insns)
 * @address 9CD2:0577 (phys 0x9D297, 331 bytes, 125 insns)
 * @ghidra undefined2 FUN_9000_d297(undefined2 param_1,int *param_2);
 * @calls gpib_a7c1_0000(A7C1:0000)
 */
uint16_t gpib_9cd2_0577(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA7C1U, 0x0000U); /* gpib_a7c1_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
L_9D2B1:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x003BU);
    if (B0_ZF(cpu)) goto L_9D2E8;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_9D2CA;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x000DU);
    if (B0_ZF(cpu)) goto L_9D2E8;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x000AU);
    if (B0_ZF(cpu)) goto L_9D2E8;
L_9D2CA:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_9D2E8;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9D308;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x000AU);
    if (!B0_ZF(cpu)) goto L_9D308;
    { uint16_t _ea = (uint16_t)(0x6C2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_9D308;
L_9D2E8:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x16U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)))));
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x16U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bx));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x18U), (uint16_t)(cpu->si));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xAU), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_9D3DC;
L_9D308:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0020U);
    if (B0_ZF(cpu)) goto L_9D317;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x000DU);
    if (B0_ZF(cpu)) goto L_9D317;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x000AU);
    if (!B0_ZF(cpu)) goto L_9D329;
L_9D317:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA7C1U, 0x0000U); /* gpib_a7c1_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    goto L_9D2B1;
L_9D329:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x002CU);
    if (B0_ZF(cpu)) goto L_9D331;
    goto L_9D3D0;
L_9D331:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9D366;
L_9D339:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA7C1U, 0x0000U); /* gpib_a7c1_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0020U);
    if (B0_ZF(cpu)) goto L_9D339;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x000DU);
    if (B0_ZF(cpu)) goto L_9D339;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x000AU);
    if (!B0_ZF(cpu)) goto L_9D37B;
    { uint16_t _ea = (uint16_t)(0x6C2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_9D37B;
    goto L_9D339;
L_9D366:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA7C1U, 0x0000U); /* gpib_a7c1_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0020U);
    if (B0_ZF(cpu)) goto L_9D366;
L_9D37B:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x003BU);
    if (B0_ZF(cpu)) goto L_9D3BB;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_9D394;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x000DU);
    if (B0_ZF(cpu)) goto L_9D3BB;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x000AU);
    if (B0_ZF(cpu)) goto L_9D3BB;
L_9D394:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_9D3BB;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9D3A4;
    goto L_9D2E8;
L_9D3A4:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x000AU);
    if (B0_ZF(cpu)) goto L_9D3AC;
    goto L_9D2E8;
L_9D3AC:
    { uint16_t _ea = (uint16_t)(0x6C2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_9D3BB;
    goto L_9D2E8;
L_9D3BB:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x16U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)))));
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x16U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bx));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x18U), (uint16_t)(cpu->si));
    goto L_9D3D9;
L_9D3D0:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0020U);
    if (!B0_ZF(cpu)) goto L_9D3D9;
    goto L_9D2E8;
L_9D3D9:
    cpu->ax = (uint16_t)((uint16_t)0x009DU);
L_9D3DC:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_9d40_0000 @ 9D40:0000 (phys 0x9D400, 545B, 41 insns)
 * @address 9D40:0000 (phys 0x9D400, 545 bytes, 41 insns)
 * @ghidra void FUN_9000_d400(undefined2 param_1,undefined4 param_2,undefined2 param_3,undefined2 param_4);
 * @calls gpib_9d40_0221(9D40:0221), gpib_a7c1_0000(A7C1:0000)
 */
uint16_t gpib_9d40_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA7C1U, 0x0000U); /* gpib_a7c1_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)((uint16_t)0x002EU);
    cpu->cx = (uint16_t)((uint16_t)0x0004U);
L_9D420:
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    if ((--cpu->cx, cpu->cx != 0U && !B0_ZF(cpu))) goto L_9D420;
    if (B0_ZF(cpu)) goto L_9D42C;
    goto L_9D5DA;
L_9D42C:
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x8U))); return cpu->ax;
L_9D5DA:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x16U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)))));
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x16U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bx));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x18U), (uint16_t)(cpu->si));
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->bx);
    b0_far_call(cpu, 0x9D40U, 0x0221U); /* gpib_9d40_0221 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_9D61B;
L_9D61B:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_9d40_0221 @ 9D40:0221 (phys 0x9D621, 107B, 43 insns)
 * @address 9D40:0221 (phys 0x9D621, 107 bytes, 43 insns)
 * @ghidra undefined2 FUN_9000_d621(undefined2 param_1,undefined4 param_2,undefined4 param_3,int param_4);
 */
uint16_t gpib_9d40_0221(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_9D62B:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, cpu->si, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9D683;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cpu->si);
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x428U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0x1AU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0x1CU)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_misc_op(cpu, "cwde ");
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    if (!B0_ZF(cpu)) goto L_9D680;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1AU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1CU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cpu->si);
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x428U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cpu->es = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)((uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_9D686;
L_9D680:
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_9D62B;
L_9D683:
    cpu->ax = (uint16_t)((uint16_t)0x009CU);
L_9D686:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_9d40_028c @ 9D40:028C (phys 0x9D68C, 407B, 142 insns)
 * @address 9D40:028C (phys 0x9D68C, 407 bytes, 142 insns)
 * @ghidra undefined2 FUN_9000_d68c(undefined2 param_1,int *param_2,undefined4 param_3,int param_4);
 * @calls far_f576_0302(F576:0302), gpib_a7c1_0000(A7C1:0000)
 */
uint16_t gpib_9d40_028c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
L_9D6A3:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA7C1U, 0x0000U); /* gpib_a7c1_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!B0_ZF(cpu)) goto L_9D6D1;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x16U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)))));
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x16U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bx));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x18U), (uint16_t)(cpu->si));
L_9D6CB:
    cpu->ax = (uint16_t)((uint16_t)0x009BU);
    goto L_9D81D;
L_9D6D1:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0080U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9D6DB;
    goto L_9D76F;
L_9D6DB:
    (void)b0_sub16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    if (!B0_ZF(cpu)) goto L_9D6E3;
    goto L_9D76F;
L_9D6E3:
    cpu->si = (uint16_t)(b0_or16(cpu, cpu->si, cpu->si));
    if (!B0_ZF(cpu)) goto L_9D6EA;
    goto L_9D76F;
L_9D6EA:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_9D730;
    { uint16_t _ea = (uint16_t)(0x42AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9D730;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x000AU);
    if (B0_ZF(cpu)) goto L_9D708;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x000DU);
    if (!B0_ZF(cpu)) goto L_9D730;
L_9D708:
    { uint16_t _ea = (uint16_t)(0x432U); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x42EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->bx)));
    if (!B0_ZF(cpu)) goto L_9D730;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x16U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)))));
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x16U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bx));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x18U), (uint16_t)((uint16_t)0x000DU));
    goto L_9D6CB;
L_9D730:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cpu->si);
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x256U), (uint8_t)(B0_AL(cpu)));
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x000AU);
    if (B0_ZF(cpu)) goto L_9D74A;
    goto L_9D7CC;
L_9D74A:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9D7CC;
    { uint16_t _ea = (uint16_t)(0x436U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_9D7CC;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF576U, 0x0302U); /* far_f576_0302 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_9D7CC;
L_9D76F:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0080U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9D77A;
    cpu->si = (uint16_t)(b0_or16(cpu, cpu->si, cpu->si));
    if (!B0_ZF(cpu)) goto L_9D79D;
L_9D77A:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0001U));
    cpu->si = (uint16_t)(b0_or16(cpu, cpu->si, cpu->si));
    if (B0_ZF(cpu)) goto L_9D7CC;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x16U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)))));
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x16U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bx));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x18U), (uint16_t)(cpu->si));
    goto L_9D7CC;
L_9D79D:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA7C1U, 0x0000U); /* gpib_a7c1_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    if (B0_ZF(cpu)) goto L_9D7B9;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    goto L_9D7CC;
L_9D7B9:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x256U), (uint8_t)(B0_AL(cpu)));
L_9D7CC:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9D7D5;
    goto L_9D6A3;
L_9D7D5:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x16U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)))));
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x16U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bx));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x18U), (uint16_t)(cpu->si));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9D7F1;
    goto L_9D6CB;
L_9D7F1:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)((uint16_t)0x0005U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->di + 0x6U); cpu->bx = (uint16_t)(b0_rd16(cpu->ds, _ea)); cpu->es = b0_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0xAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x256U), (uint8_t)((uint8_t)0x00U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x254U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_9D81D:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_9d84_0000 @ 9D84:0000 (phys 0x9D840, 925B, 297 insns)
 * @address 9D84:0000 (phys 0x9D840, 925 bytes, 297 insns)
 * @ghidra int FUN_9000_d840(void);
 * @calls gpib_9d40_0221(9D40:0221), gpib_a7c1_0000(A7C1:0000)
 */
uint16_t gpib_9d84_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0054U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x50U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)), (uint16_t)0x0061U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9D85E;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)), (uint16_t)0x007AU);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_9D85E;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x50U), (uint16_t)(b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)), (uint16_t)0x0020U)));
L_9D85E:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di - 0xE6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!B0_ZF(cpu)) goto L_9D87A;
    goto L_9DB40;
L_9D87A:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di - 0xE4U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA7C1U, 0x0000U); /* gpib_a7c1_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0061U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9D8AD;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x007AU);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_9D8AD;
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, (uint16_t)0x0020U));
L_9D8AD:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU), (uint16_t)(cpu->si));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_9D8BE;
    goto L_9D984;
L_9D8BE:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x39EU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0x16U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0x18U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_9D8DE;
    goto L_9D984;
L_9D8DE:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cpu->ax = (uint16_t)(b0_sar16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x39EU)));
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U))));
    cpu->es = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    { uint16_t _ea = (uint16_t)(cpu->bx + 0x6U); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1U)));
    b0_misc_op(cpu, "cwde ");
    (void)b0_sub16(cpu, cpu->ax, cpu->si);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9D916;
L_9D905:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
L_9D90C:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_9D8DE;
    goto L_9D984;
L_9D916:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x39EU)));
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U))));
    cpu->es = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    { uint16_t _ea = (uint16_t)(cpu->bx + 0x6U); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1U)));
    b0_misc_op(cpu, "cwde ");
    (void)b0_sub16(cpu, cpu->ax, cpu->si);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_9D93E;
L_9D935:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    goto L_9D90C;
L_9D93E:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cpu->ax = (uint16_t)(b0_sar16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x39EU)));
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U))));
    cpu->es = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    { uint16_t _ea = (uint16_t)(cpu->bx + 0x6U); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1U)));
    b0_misc_op(cpu, "cwde ");
    (void)b0_sub16(cpu, cpu->ax, cpu->si);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_9D935;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x39EU)));
    cpu->bx = (uint16_t)(cpu->ax);
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U))));
    cpu->es = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    { uint16_t _ea = (uint16_t)(cpu->bx + 0x6U); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1U)));
    b0_misc_op(cpu, "cwde ");
    (void)b0_sub16(cpu, cpu->ax, cpu->si);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9D905;
L_9D984:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x39EU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
L_9D9AA:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x14U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x54U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)(cpu->dx));
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, cpu->ax));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->bx)));
    b0_misc_op(cpu, "cwde ");
    cpu->di = (uint16_t)(cpu->ax);
    (void)b0_sub16(cpu, cpu->si, cpu->di);
    if (!B0_ZF(cpu)) goto L_9D9FF;
    cpu->si = (uint16_t)(b0_or16(cpu, cpu->si, cpu->si));
    if (B0_ZF(cpu)) goto L_9D9FF;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA7C1U, 0x0000U); /* gpib_a7c1_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0061U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9D9EB;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x007AU);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_9D9EB;
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, (uint16_t)0x0020U));
L_9D9EB:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)))));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di - 0x50U), (uint16_t)(cpu->si));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)))));
    goto L_9D9AA;
L_9D9FF:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x14U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9DA34;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)((uint16_t)0x0009U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x14U); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9DA28;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x364U), (uint16_t)(cpu->ax));
L_9DA28:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
L_9DA34:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_9DA60;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x39EU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x14U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9DA6D;
    goto L_9DAB2;
L_9DA60:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_9DA6B;
    goto L_9D9AA;
L_9DA6B:
    goto L_9DAB2;
L_9DA6D:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0001U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_9DA60;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
L_9DA78:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9DAAA;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di - 0x50U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x14U); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0x6U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0x8U)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_misc_op(cpu, "cwde ");
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)));
    if (!B0_ZF(cpu)) goto L_9DAAA;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_9DA78;
L_9DAAA:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    if (B0_ZF(cpu)) goto L_9DA60;
L_9DAB2:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9DB08;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
L_9DABF:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_9DAF0;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x16U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->es = (uint16_t)(b0_pop(cpu));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx - 0x50U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_9DABF;
L_9DAF0:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x16U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)))));
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x16U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bx));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x18U), (uint16_t)(cpu->si));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_9DBD7;
L_9DB08:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
L_9DB0F:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9DB40;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x16U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->es = (uint16_t)(b0_pop(cpu));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx - 0x50U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_9DB0F;
L_9DB40:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0041U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000CU);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_9DBC0;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x314U))); return cpu->ax;
L_9DBC0:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9D40U, 0x0221U); /* gpib_9d40_0221 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_9DBD7:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_9dbe_0000 @ 9DBE:0000 (phys 0x9DBE0, 1136B, 402 insns)
 * @address 9DBE:0000 (phys 0x9DBE0, 1136 bytes, 402 insns)
 * @ghidra undefined2 FUN_9000_dbe0(undefined2 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5);
 * @calls common_fpu_load_i16(F9CA:0020), common_fpu_load_u16(F9CA:0028), common_fpu_push_double(F9CA:0011), common_fpu_status_to_flags(F9CA:0004), far_f9e6_0078(F9E6:0078), gpib_a7c1_0000(A7C1:0000)
 */
uint16_t gpib_9dbe_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x003CU));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)((uint16_t)0x0006U));
L_9DBFE:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0030U);
    if (!B0_ZF(cpu)) goto L_9DC15;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA7C1U, 0x0000U); /* gpib_a7c1_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    goto L_9DBFE;
L_9DC15:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x002EU);
    if (!B0_ZF(cpu)) goto L_9DC3C;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)((uint16_t)0x0001U));
L_9DC1F:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA7C1U, 0x0000U); /* gpib_a7c1_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0030U);
    if (!B0_ZF(cpu)) goto L_9DC41;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)))));
    goto L_9DC1F;
L_9DC3C:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)((uint16_t)0x0000U));
L_9DC41:
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_inc16(cpu, cpu->di));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x470U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x472U)));
    (void)b0_and8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x08U);
    if (!B0_ZF(cpu)) goto L_9DC5B;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x002EU);
    if (B0_ZF(cpu)) goto L_9DC5B;
    goto L_9DD80;
L_9DC5B:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x002EU);
    if (!B0_ZF(cpu)) goto L_9DC63;
    goto L_9DD72;
L_9DC63:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)), (uint16_t)0x0006U);
    if (B0_ZF(cpu)) goto L_9DC6C;
    goto L_9DCED;
L_9DC6C:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), (uint16_t)0x1999U);
    if (B0_CF(cpu)) goto L_9DC7F;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), (uint16_t)0x1999U);
    if (!B0_ZF(cpu)) goto L_9DC91;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0036U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9DC91;
L_9DC7F:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_mul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x474U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, cpu->si));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFD0U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    goto L_9DCC9;
L_9DC91:
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0030U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9CAU, 0x0020U); /* common_fpu_load_i16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x3c]");
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_far_call(cpu, 0xF9CAU, 0x0028U); /* common_fpu_load_u16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x34]");
    b0_fpu_op(cpu, "fild word ptr cs:[0x474]");
    b0_fpu_op(cpu, "fmul qword ptr [bp - 0x34]");
    b0_fpu_op(cpu, "fadd qword ptr [bp - 0x3c]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x10]");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)((uint16_t)0x0004U));
L_9DCC9:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)))));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9DCE8;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)))));
L_9DCD5:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA7C1U, 0x0000U); /* gpib_a7c1_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    goto L_9DC41;
L_9DCE8:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)))));
    goto L_9DCD5;
L_9DCED:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)), (uint16_t)0x000FU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9DD19;
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0030U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9CAU, 0x0020U); /* common_fpu_load_i16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x34]");
    b0_fpu_op(cpu, "fild word ptr cs:[0x474]");
    b0_fpu_op(cpu, "fmul qword ptr [bp - 0x10]");
    b0_fpu_op(cpu, "fadd qword ptr [bp - 0x34]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x10]");
    goto L_9DCC9;
L_9DD19:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)), (uint16_t)0x000FU);
    if (!B0_ZF(cpu)) goto L_9DD4E;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0034U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_9DD32;
    b0_fpu_op(cpu, "fld qword ptr cs:[0x476]");
    b0_fpu_op(cpu, "fadd qword ptr [bp - 0x10]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x10]");
L_9DD32:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9DD49;
    b0_fpu_op(cpu, "fild word ptr cs:[0x474]");
    b0_fpu_op(cpu, "fmul qword ptr [bp - 0x10]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x10]");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)))));
L_9DD49:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)))));
    goto L_9DCD5;
L_9DD4E:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9DCD5;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)), (uint16_t)0x012CU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9DD6C;
    b0_fpu_op(cpu, "fild word ptr cs:[0x474]");
    b0_fpu_op(cpu, "fmul qword ptr [bp - 0x10]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x10]");
    goto L_9DCE8;
L_9DD6C:
    cpu->ax = (uint16_t)((uint16_t)0x009AU);
    goto L_9E04A;
L_9DD72:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9DD80;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)((uint16_t)0x0001U));
    goto L_9DCD5;
L_9DD80:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)((uint16_t)0x0000U));
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0045U);
    if (B0_ZF(cpu)) goto L_9DD97;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0065U);
    if (B0_ZF(cpu)) goto L_9DD97;
    goto L_9DE5F;
L_9DD97:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->si));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0001U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA7C1U, 0x0000U); /* gpib_a7c1_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x002BU);
    if (!B0_ZF(cpu)) goto L_9DDCF;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->si));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)))));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA7C1U, 0x0000U); /* gpib_a7c1_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    goto L_9DDEF;
L_9DDCF:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x002DU);
    if (!B0_ZF(cpu)) goto L_9DDEF;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->si));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)))));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA7C1U, 0x0000U); /* gpib_a7c1_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0xFFFFU));
L_9DDEF:
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_inc16(cpu, cpu->di));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x470U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x472U)));
    (void)b0_and8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x08U);
    if (B0_ZF(cpu)) goto L_9DE36;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0CCBU);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9DE0B;
    goto L_9DD6C;
L_9DE0B:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x474U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, cpu->di));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0030U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA7C1U, 0x0000U); /* gpib_a7c1_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)((uint16_t)0x0000U));
    goto L_9DDEF;
L_9DE36:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    b0_imul16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)), (uint16_t)0x0006U);
    if (!B0_ZF(cpu)) goto L_9DE5F;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9DE5F;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)((uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_far_call(cpu, 0xF9CAU, 0x0028U); /* common_fpu_load_u16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x10]");
L_9DE5F:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x16U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)))));
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x16U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bx));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x18U), (uint16_t)(cpu->si));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)(cpu->ax));
L_9DE79:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9DEA8;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x16U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->es = (uint16_t)(b0_pop(cpu));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx - 0x16U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)))));
    goto L_9DE79;
L_9DEA8:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)), (uint16_t)0x0006U);
    if (!B0_ZF(cpu)) goto L_9DF2C;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9DF2C;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9DEE2;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9DEE2;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)((uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->di + 0x6U); cpu->bx = (uint16_t)(b0_rd16(cpu->ds, _ea)); cpu->es = b0_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0xCU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x254U), (uint16_t)(cpu->ax));
    goto L_9E048;
L_9DEE2:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)((uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->di + 0x6U); cpu->bx = (uint16_t)(b0_rd16(cpu->ds, _ea)); cpu->es = b0_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0x8U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)), (uint16_t)0xFFFFU);
    if (!B0_ZF(cpu)) goto L_9DF1B;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_far_call(cpu, 0xF9CAU, 0x0028U); /* common_fpu_load_u16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x34]");
    b0_fpu_op(cpu, "fild word ptr cs:[0x47e]");
    b0_fpu_op(cpu, "fmul qword ptr [bp - 0x34]");
    goto L_9DF26;
L_9DF1B:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_far_call(cpu, 0xF9CAU, 0x0028U); /* common_fpu_load_u16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_9DF26:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    goto L_9E043;
L_9DF2C:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU))));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0xFED4U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_9DF44;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x012CU);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9DF8D;
L_9DF44:
    b0_fpu_op(cpu, "fild word ptr cs:[0x480]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x34]");
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x10]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xF9E6U, 0x0078U); /* far_f9e6_0078 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_fpu_op(cpu, "fiadd word ptr [bp - 0x1a]");
    b0_fpu_op(cpu, "fiadd word ptr [bp - 0x20]");
    b0_fpu_op(cpu, "fst qword ptr [bp - 8]");
    b0_fpu_op(cpu, "fcomp qword ptr [bp - 0x34]");
    b0_far_call(cpu, 0xF9CAU, 0x0004U); /* common_fpu_status_to_flags */
    if (!B0_CF(cpu)) goto L_9DF79;
    goto L_9DD6C;
L_9DF79:
    b0_fpu_op(cpu, "fild word ptr cs:[0x482]");
    b0_fpu_op(cpu, "fcomp qword ptr [bp - 8]");
    b0_far_call(cpu, 0xF9CAU, 0x0004U); /* common_fpu_status_to_flags */
    if (!B0_CF(cpu)) goto L_9DF8D;
    goto L_9DD6C;
L_9DF8D:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)), (uint16_t)0x0006U);
    if (!B0_ZF(cpu)) goto L_9DFA2;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_far_call(cpu, 0xF9CAU, 0x0028U); /* common_fpu_load_u16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x10]");
L_9DFA2:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU))));
L_9DFA8:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint16_t)(cpu->ax));
L_9DFAB:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)), (uint16_t)0xFFECU);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9DFB7;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)), (uint16_t)0x0014U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_9DFE7;
L_9DFB7:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)), (uint16_t)0x0000U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_9DFD3;
    b0_fpu_op(cpu, "fld qword ptr cs:[0x5cc]");
    b0_fpu_op(cpu, "fmul qword ptr [bp - 0x10]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x10]");
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0014U));
    goto L_9DFA8;
L_9DFD3:
    b0_fpu_op(cpu, "fld qword ptr cs:[0x524]");
    b0_fpu_op(cpu, "fmul qword ptr [bp - 0x10]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x10]");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)), (uint16_t)0x0014U)));
    goto L_9DFAB;
L_9DFE7:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)), (uint16_t)0x0000U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_9DFFC;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x03U);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)(B0_CL(cpu))));
    b0_fpu_op(cpu, "fld qword ptr cs:[di + 0x52c]");
    goto L_9E00B;
L_9DFFC:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)));
    cpu->di = (uint16_t)(b0_neg16(cpu, cpu->di));
    B0_SET_LO(cpu->cx, (uint8_t)0x03U);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)(B0_CL(cpu))));
    b0_fpu_op(cpu, "fld qword ptr cs:[di + 0x484]");
L_9E00B:
    b0_fpu_op(cpu, "fmul qword ptr [bp - 0x10]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x10]");
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)), (uint16_t)0xFFFFU);
    if (!B0_ZF(cpu)) goto L_9E027;
    b0_fpu_op(cpu, "fild word ptr cs:[0x47e]");
    b0_fpu_op(cpu, "fmul qword ptr [bp - 0x10]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x10]");
L_9E027:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)((uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->di + 0x6U); cpu->bx = (uint16_t)(b0_rd16(cpu->ds, _ea)); cpu->es = b0_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0x8U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->ax));
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x10]");
L_9E043:
    b0_fpu_op(cpu, "fstp qword ptr [di + 0x2d6]");
L_9E048:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_9E04A:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_9e1c_01b0 @ 9E1C:01B0 (phys 0x9E370, 258B, 86 insns)
 * @address 9E1C:01B0 (phys 0x9E370, 258 bytes, 86 insns)
 * @ghidra void FUN_9000_e370(undefined2 param_1,int *param_2);
 * @calls far_ec72_0000(EC72:0000), gpib_9cd2_0000(9CD2:0000), gpib_a7c1_0000(A7C1:0000)
 */
uint16_t gpib_9e1c_01b0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x3A0U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3A0U), (uint16_t)((uint16_t)0x0001U));
L_9E388:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000BU);
    if (B0_ZF(cpu)) goto L_9E3ED;
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000AU);
    if (B0_ZF(cpu)) goto L_9E3ED;
L_9E398:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA7C1U, 0x0000U); /* gpib_a7c1_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->si = (uint16_t)(cpu->di);
    (void)b0_and16(cpu, cpu->di, (uint16_t)0xFF80U);
    if (!B0_ZF(cpu)) goto L_9E3C2;
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_inc16(cpu, cpu->di));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x2F6U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2F8U)));
    (void)b0_and8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x03U);
    if (!B0_ZF(cpu)) goto L_9E398;
L_9E3C2:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x16U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)))));
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x16U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bx));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x18U), (uint16_t)(cpu->si));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2FCU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2FAU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->bx);
    b0_far_call(cpu, 0x9CD2U, 0x0000U); /* gpib_9cd2_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_9E388;
L_9E3ED:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3A0U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx + 0x3A2U); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9E451;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000AU);
    if (!B0_ZF(cpu)) goto L_9E451;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_9E420;
    { uint16_t _ea = (uint16_t)(0x2FEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9E451;
L_9E420:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
L_9E429:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x011EU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9E451;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xEC72U, 0x0000U); /* far_ec72_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_9E429;
L_9E451:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x398U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x39AU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x396U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x39CU), (uint16_t)((uint16_t)0x0000U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_9e1c_02b2 @ 9E1C:02B2 (phys 0x9E472, 48B, 21 insns)
 * @address 9E1C:02B2 (phys 0x9E472, 48 bytes, 21 insns)
 * @ghidra void FUN_9000_e472(void);
 * @calls gpib_report_event(9E1C:0000)
 */
uint16_t gpib_9e1c_02b2(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9E1CU, 0x0000U); /* gpib_report_event */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a619_0000 @ A619:0000 (phys 0xA6190, 85B, 32 insns)
 * @address A619:0000 (phys 0xA6190, 85 bytes, 32 insns)
 * @ghidra void FUN_a000_6190(undefined2 param_1,int param_2,undefined4 param_3);
 */
uint16_t gpib_a619_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_neg16(cpu, cpu->ax));
    cpu->si = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x39AU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A61B0;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x378U), (uint16_t)(cpu->si));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)(cpu->si));
    goto L_A61E1;
L_A61B0:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x39AU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xD8EDU);
    if (!B0_ZF(cpu)) goto L_A61C2;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x37CU), (uint16_t)(cpu->si));
    goto L_A61DB;
L_A61C2:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_A61D1;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36CU), (uint16_t)(cpu->si));
    goto L_A61D8;
L_A61D1:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x37AU), (uint16_t)(cpu->si));
L_A61D8:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
L_A61DB:
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x39AU), (uint16_t)((uint16_t)0x0000U));
L_A61E1:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a619_0055 @ A619:0055 (phys 0xA61E5, 653B, 19 insns)
 * @address A619:0055 (phys 0xA61E5, 653 bytes, 19 insns)
 * @ghidra void FUN_a000_61e5(undefined2 param_1,int *param_2,undefined4 param_3);
 */
uint16_t gpib_a619_0055(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0005U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_A61FE;
    goto L_A646C;
L_A61FE:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x77U))); return cpu->ax;
L_A646C:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a619_02e2 @ A619:02E2 (phys 0xA6472, 108B, 38 insns)
 * @address A619:02E2 (phys 0xA6472, 108 bytes, 38 insns)
 * @ghidra void FUN_a000_6472(undefined2 param_1,int *param_2);
 * @calls far_e673_0123(E673:0123), far_ef35_0000(EF35:0000), gpib_a619_034e(A619:034E)
 */
uint16_t gpib_a619_02e2(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0xFFFDU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_A649B;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0360U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEF35U, 0x0000U); /* far_ef35_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_A64DA;
L_A649B:
    { uint16_t _ea = (uint16_t)(0x3B2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0360U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE673U, 0x0123U); /* far_e673_0123 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x3B2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_A64DA;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3B8U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3B6U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xA619U, 0x034EU); /* gpib_a619_034e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_A64DA:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a619_034e @ A619:034E (phys 0xA64DE, 90B, 35 insns)
 * @address A619:034E (phys 0xA64DE, 90 bytes, 35 insns)
 * @ghidra int FUN_a000_64de(undefined2 param_1,int param_2,int *param_3,undefined2 param_4,undefined2 param_5);
 * @calls gpib_report_event(9E1C:0000)
 */
uint16_t gpib_a619_034e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_A64ED:
    (void)b0_sub16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_A652F;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A6514;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x01F4U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_A650E;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0257U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_A6514;
L_A650E:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
L_A6514:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_far_call(cpu, 0x9E1CU, 0x0000U); /* gpib_report_event */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xCU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x000AU)));
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_A64ED;
L_A652F:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a655_0000 @ A655:0000 (phys 0xA6550, 4801B, 226 insns)
 * @address A655:0000 (phys 0xA6550, 4801 bytes, 226 insns)
 * @ghidra int FUN_a000_6550(undefined2 param_1,int *param_2);
 * @calls far_e673_0123(E673:0123), far_e93e_00d7(E93E:00D7), far_ec72_027b(EC72:027B), far_ec72_03e8(EC72:03E8), far_ec72_0417(EC72:0417), far_ecf2_0000(ECF2:0000), far_ecf2_0029(ECF2:0029), far_ef35_0000(EF35:0000), far_fad2_0085(FAD2:0085), gpib_9e1c_01b0(9E1C:01B0), ... (+4 more)
 */
uint16_t gpib_a655_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)((uint16_t)0xF000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)((uint16_t)0x0004U));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx + 0x3A2U); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A657D;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->bx);
    b0_far_call(cpu, 0xEC72U, 0x0417U); /* far_ec72_0417 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_A657D:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A6589;
    goto L_A6B7F;
L_A6589:
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A6597;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    goto L_A65A0;
L_A6597:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0000U));
L_A65A0:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000BU);
    if (!B0_ZF(cpu)) goto L_A65B3;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x366U), (uint16_t)((uint16_t)0x0000U));
    goto L_A65BC;
L_A65B3:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x366U), (uint16_t)((uint16_t)0x0001U));
L_A65BC:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x360U)));
    cpu->bx = (uint16_t)((uint16_t)0x0088U);
    cpu->cx = (uint16_t)((uint16_t)0x00B3U);
L_A65C9:
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    if ((--cpu->cx, cpu->cx != 0U && !B0_ZF(cpu))) goto L_A65C9;
    if (B0_ZF(cpu)) goto L_A65D5;
    goto L_A6AD6;
L_A65D5:
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x166U))); return cpu->ax;
L_A692B:
    b0_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    goto L_A6B6F;
L_A6AD6:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_A6B17;
    { uint16_t _ea = (uint16_t)(0x12C6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0360U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEF35U, 0x0000U); /* far_ef35_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x12C6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_A6B6F;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x12CCU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x12CAU)));
    goto L_A6B63;
L_A6B17:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x360U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0023U);
    if (!B0_ZF(cpu)) goto L_A6B2E;
    cpu->si = (uint16_t)((uint16_t)0x009DU);
    b0_push(cpu, cpu->si);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    goto L_A692B;
L_A6B2E:
    { uint16_t _ea = (uint16_t)(0x12CEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0360U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE673U, 0x0123U); /* far_e673_0123 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x12CEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_A6B6F;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x12D4U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x12D2U)));
L_A6B63:
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xA619U, 0x034EU); /* gpib_a619_034e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->si = (uint16_t)(cpu->ax);
L_A6B6F:
    cpu->si = (uint16_t)(b0_or16(cpu, cpu->si, cpu->si));
    if (B0_ZF(cpu)) goto L_A6B76;
    goto L_A76EA;
L_A6B76:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xEU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU)))));
    goto L_A76EA;
L_A6B7F:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x10U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x378U)));
    cpu->bx = (uint16_t)((uint16_t)0x0652U);
    cpu->cx = (uint16_t)((uint16_t)0x002EU);
L_A6B94:
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    if ((--cpu->cx, cpu->cx != 0U && !B0_ZF(cpu))) goto L_A6B94;
    if (B0_ZF(cpu)) goto L_A6BA0;
    goto L_A76D0;
L_A6BA0:
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x5CU))); return cpu->ax;
L_A76D0:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_A76EA;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE93EU, 0x00D7U); /* far_e93e_00d7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->si = (uint16_t)(cpu->ax);
L_A76EA:
    cpu->si = (uint16_t)(b0_or16(cpu, cpu->si, cpu->si));
    if (B0_ZF(cpu)) goto L_A7704;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x00CBU);
    if (B0_ZF(cpu)) goto L_A7704;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9E1CU, 0x01B0U); /* gpib_9e1c_01b0 */
L_A76FF:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_A774A;
L_A7704:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx + 0x3A2U); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A774A;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000BU);
    if (!B0_ZF(cpu)) goto L_A7738;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->bx);
    b0_far_call(cpu, 0xEC72U, 0x03E8U); /* far_ec72_03e8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xEC72U, 0x027BU); /* far_ec72_027b */
    goto L_A76FF;
L_A7738:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xEC72U, 0x03E8U); /* far_ec72_03e8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_A774A:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000BU);
    if (B0_ZF(cpu)) goto L_A775A;
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000AU);
    if (!B0_ZF(cpu)) goto L_A77A8;
L_A775A:
    { uint16_t _ea = (uint16_t)(0x131EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A7779;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_A7779;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xA78EU, 0x0000U); /* gpib_a78e_0000 */
    goto L_A77A5;
L_A7779:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000BU);
    if (!B0_ZF(cpu)) goto L_A77A8;
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU)), (uint16_t)0x0000U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_A77A8;
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_A779A;
    cpu->si = (uint16_t)(b0_or16(cpu, cpu->si, cpu->si));
    if (B0_ZF(cpu)) goto L_A77A8;
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x00CBU);
    if (B0_ZF(cpu)) goto L_A77A8;
L_A779A:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA619U, 0x02E2U); /* gpib_a619_02e2 */
L_A77A5:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_A77A8:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A77BB;
    { uint16_t _ea = (uint16_t)(0x1302U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_A77E5;
L_A77BB:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_A7809;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000BU);
    if (!B0_ZF(cpu)) goto L_A7809;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx + 0x490U); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bx + 0x48CU); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)));
    if (!B0_ZF(cpu)) goto L_A7809;
L_A77E5:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x10U), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xECF2U, 0x0000U); /* far_ecf2_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_far_call(cpu, 0xFAD2U, 0x0085U); /* far_fad2_0085 */
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xECF2U, 0x0029U); /* far_ecf2_0029 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_A7809:
    cpu->ax = (uint16_t)(cpu->si);
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a78e_0000 @ A78E:0000 (phys 0xA78E0, 497B, 157 insns)
 * @address A78E:0000 (phys 0xA78E0, 497 bytes, 157 insns)
 * @ghidra void FUN_a000_78e0(undefined2 param_1,undefined4 param_2);
 * @calls common_sprintf_a(F8BE:0000), common_str_len(F98B:00E6), far_e55f_07a1(E55F:07A1), far_ef35_0000(EF35:0000)
 */
uint16_t gpib_a78e_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0098U));
    { uint16_t _ea = (uint16_t)(0x1F2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    if (!B0_ZF(cpu)) goto L_A7902;
    { uint16_t _ea = (uint16_t)(0x1F6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_A7902;
    goto L_A7ACB;
L_A7902:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x360U), (uint16_t)((uint16_t)0xFFFCU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x1F2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    if (!B0_ZF(cpu)) goto L_A795E;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x370U), (uint16_t)((uint16_t)0x01FEU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x372U), (uint16_t)(cpu->cs));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36EU), (uint16_t)((uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000BU);
    if (!B0_ZF(cpu)) goto L_A7940;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x366U), (uint16_t)((uint16_t)0x0000U));
    goto L_A7949;
L_A7940:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x366U), (uint16_t)((uint16_t)0x0001U));
L_A7949:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0360U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEF35U, 0x0000U); /* far_ef35_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_A7ACB;
L_A795E:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x366U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x370U), (uint16_t)((uint16_t)0x0201U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x372U), (uint16_t)(cpu->cs));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36EU), (uint16_t)((uint16_t)0x0006U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0360U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEF35U, 0x0000U); /* far_ef35_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x362U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1F2U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0208U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x370U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x372U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36EU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1FAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_A79F5;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000BU);
    if (B0_ZF(cpu)) goto L_A79EC;
    goto L_A7AA2;
L_A79EC:
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x366U), (uint16_t)((uint16_t)0x0000U));
    goto L_A7AAB;
L_A79F5:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0360U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEF35U, 0x0000U); /* far_ef35_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x370U), (uint16_t)((uint16_t)0x020BU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x372U), (uint16_t)(cpu->cs));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36EU), (uint16_t)((uint16_t)0x0002U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0360U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEF35U, 0x0000U); /* far_ef35_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x1F2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0078U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x98U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE55FU, 0x07A1U); /* far_e55f_07a1 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x98U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x370U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x372U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x98U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36EU), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0360U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEF35U, 0x0000U); /* far_ef35_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x370U), (uint16_t)((uint16_t)0x020EU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x372U), (uint16_t)(cpu->cs));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x36EU), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000BU);
    if (!B0_ZF(cpu)) goto L_A7AA2;
    goto L_A79EC;
L_A7AA2:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x366U), (uint16_t)((uint16_t)0x0001U));
L_A7AAB:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0360U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEF35U, 0x0000U); /* far_ef35_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x1F2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0x0000U));
L_A7ACB:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a7af_0000 @ A7AF:0000 (phys 0xA7AF0, 247B, 59 insns)
 * @address A7AF:0000 (phys 0xA7AF0, 247 bytes, 59 insns)
 * @ghidra uint FUN_a000_7af0(undefined2 param_1,int param_2,undefined2 param_3,undefined4 param_4);
 * @calls far_f98b_0077(F98B:0077)
 */
uint16_t gpib_a7af_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_A7B1A;
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xF8U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xFAU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xFCU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xFEU)));
    goto L_A7B34;
L_A7B1A:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x100U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x102U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x104U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x106U)));
L_A7B34:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0012U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x10EU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x10CU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x10AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x108U)));
    b0_far_call(cpu, 0xF98BU, 0x0077U); /* far_f98b_0077 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_A7B96;
    { uint16_t _ea = (uint16_t)(0x108U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xCU)), (uint8_t)0x46U);
    if (!B0_ZF(cpu)) goto L_A7B7E;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A7B96;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    goto L_A7B96;
L_A7B7E:
    { uint16_t _ea = (uint16_t)(0x110U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (B0_ZF(cpu)) goto L_A7B96;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A7B96;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
L_A7B96:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_A7BE1;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xB7U))); return cpu->ax;
L_A7BE1:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a7c1_0000 @ A7C1:0000 (phys 0xA7C10, 963B, 305 insns)
 * @address A7C1:0000 (phys 0xA7C10, 963 bytes, 305 insns)
 * @ghidra uint FUN_a000_7c10(undefined2 param_1,int *param_2);
 * @calls far_ec72_0000(EC72:0000), far_ec72_0100(EC72:0100), far_f487_0084(F487:0084), far_f576_00cc(F576:00CC), far_f576_0302(F576:0302), gpib_a7c1_03c3(A7C1:03C3), gpib_a7c1_0794(A7C1:0794), gpib_a7c1_07cd(A7C1:07CD), rs232_process_rx_word(A7C1:0892)
 */
uint16_t gpib_a7c1_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
L_A7C18:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x011EU);
    if (B0_ZF(cpu)) goto L_A7C36;
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x16U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->bx + 0x16U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x16U)))));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    goto L_A7FCD;
L_A7C36:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_A7C41;
    goto L_A7CD2;
L_A7C41:
    b0_far_call(cpu, 0xF576U, 0x00CCU); /* far_f576_00cc */
    cpu->si = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x12U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_A7C5D;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x12U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x96EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
L_A7C5D:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx + 0x3A2U); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A7C81;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x3A0U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A7C81;
    b0_push(cpu, cpu->si);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->bx);
    b0_far_call(cpu, 0xEC72U, 0x0000U); /* far_ec72_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_A7C81:
    cpu->si = (uint16_t)(b0_or16(cpu, cpu->si, cpu->si));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_A7CCD;
    (void)b0_and16(cpu, cpu->si, (uint16_t)0x0100U);
    if (B0_ZF(cpu)) goto L_A7CC9;
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x00FFU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000AU);
    if (!B0_ZF(cpu)) goto L_A7CB4;
    { uint16_t _ea = (uint16_t)(0x972U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_A7CB4;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF576U, 0x0302U); /* far_f576_0302 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    goto L_A7FCD;
L_A7CB4:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x16U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)))));
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x16U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bx));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x18U), (uint16_t)((uint16_t)0xFFFFU));
L_A7CC9:
    cpu->si = (uint16_t)(b0_and16(cpu, cpu->si, (uint16_t)0x00FFU));
L_A7CCD:
    cpu->ax = (uint16_t)(cpu->si);
    goto L_A7FCD;
L_A7CD2:
    { uint16_t _ea = (uint16_t)(0x97AU); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x976U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->bx)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_A7D21;
    cpu->bx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x976U)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->bx)))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x97EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x980U)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_misc_op(cpu, "cwde ");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x005CU);
    if (B0_ZF(cpu)) goto L_A7D05;
    goto L_A7FCA;
L_A7D05:
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x978U)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->bx)))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x97EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x980U)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_misc_op(cpu, "cwde ");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    goto L_A7FCA;
L_A7D21:
    b0_far_call(cpu, 0xF487U, 0x0084U); /* far_f487_0084 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx + 0x3A2U); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A7D68;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x3A0U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A7D68;
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x007FU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->bx);
    b0_far_call(cpu, 0xEC72U, 0x0000U); /* far_ec72_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x982U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A7D68;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xEC72U, 0x0100U); /* far_ec72_0100 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_A7D68:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_A7D84;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0xA7C1U, 0x0892U); /* rs232_process_rx_word */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    goto L_A7D9A;
L_A7D84:
    { uint16_t _ea = (uint16_t)(0x986U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_A7D95;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x007FU)));
    goto L_A7D9A;
L_A7D95:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x00FFU)));
L_A7D9A:
    { uint16_t _ea = (uint16_t)(0x982U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_A7DA9;
    goto L_A7FCA;
L_A7DA9:
    { uint16_t _ea = (uint16_t)(0x97AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x976U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_A7DC0:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x000DU);
    if (B0_ZF(cpu)) goto L_A7DCF;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x000AU);
    if (B0_ZF(cpu)) goto L_A7DCF;
    goto L_A7E7A;
L_A7DCF:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0xA7C1U, 0x03C3U); /* gpib_a7c1_03c3 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x98AU); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x982U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_A7DF7;
    goto L_A7C18;
L_A7DF7:
    b0_far_call(cpu, 0xA7C1U, 0x0794U); /* gpib_a7c1_0794 */
    b0_far_call(cpu, 0xF487U, 0x0084U); /* far_f487_0084 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx + 0x3A2U); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A7E43;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x3A0U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A7E43;
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x007FU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->bx);
    b0_far_call(cpu, 0xEC72U, 0x0000U); /* far_ec72_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x982U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A7E43;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xEC72U, 0x0100U); /* far_ec72_0100 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_A7E43:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_A7E60;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0xA7C1U, 0x0892U); /* rs232_process_rx_word */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    goto L_A7DC0;
L_A7E60:
    { uint16_t _ea = (uint16_t)(0x986U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_A7E72;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x007FU)));
    goto L_A7DC0;
L_A7E72:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x00FFU)));
    goto L_A7DC0;
L_A7E7A:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0xA7C1U, 0x03C3U); /* gpib_a7c1_03c3 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_A7E8B:
    { uint16_t _ea = (uint16_t)(0x97AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0100U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_A7E9A;
    goto L_A7FB3;
L_A7E9A:
    b0_far_call(cpu, 0xF487U, 0x0084U); /* far_f487_0084 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx + 0x3A2U); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A7EE1;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x3A0U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A7EE1;
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x007FU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->bx);
    b0_far_call(cpu, 0xEC72U, 0x0000U); /* far_ec72_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x982U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A7EE1;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xEC72U, 0x0100U); /* far_ec72_0100 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_A7EE1:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_A7EFD;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0xA7C1U, 0x0892U); /* rs232_process_rx_word */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    goto L_A7F13;
L_A7EFD:
    { uint16_t _ea = (uint16_t)(0x986U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_A7F0E;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x007FU)));
    goto L_A7F13;
L_A7F0E:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x00FFU)));
L_A7F13:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0xA7C1U, 0x03C3U); /* gpib_a7c1_03c3 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x000DU);
    if (B0_ZF(cpu)) goto L_A7F33;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x000AU);
    if (B0_ZF(cpu)) goto L_A7F33;
    goto L_A7FC1;
L_A7F33:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
L_A7F38:
    { uint16_t _ea = (uint16_t)(0x97AU); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x976U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->bx)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_A7F67;
    cpu->bx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x976U)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->bx)))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x97EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x980U)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_misc_op(cpu, "cwde ");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0020U);
    if (B0_ZF(cpu)) goto L_A7F38;
L_A7F67:
    { uint16_t _ea = (uint16_t)(0x97AU); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x976U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->bx)));
    if (!B0_ZF(cpu)) goto L_A7F92;
    { uint16_t _ea = (uint16_t)(0x97AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x976U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_far_call(cpu, 0xA7C1U, 0x0794U); /* gpib_a7c1_0794 */
    goto L_A7C18;
L_A7F92:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x005CU);
    if (!B0_ZF(cpu)) goto L_A7FC1;
    { uint16_t _ea = (uint16_t)(0x976U); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->bx), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->bx)))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x97EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x980U)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_misc_op(cpu, "cwde ");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    goto L_A7FC1;
L_A7FB3:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA7C1U, 0x07CDU); /* gpib_a7c1_07cd */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_A7FC1:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A7FCA;
    goto L_A7E8B;
L_A7FCA:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
L_A7FCD:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a7c1_03c3 @ A7C1:03C3 (phys 0xA7FD3, 977B, 47 insns)
 * @address A7C1:03C3 (phys 0xA7FD3, 977 bytes, 47 insns)
 * @ghidra void FUN_a000_7fd3(undefined2 param_1,int param_2);
 * @calls far_ef35_0000(EF35:0000), gpib_a7c1_0830(A7C1:0830)
 */
uint16_t gpib_a7c1_03c3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->bx = (uint16_t)((uint16_t)0x03E2U);
    cpu->cx = (uint16_t)((uint16_t)0x0007U);
L_A7FE4:
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    if ((--cpu->cx, cpu->cx != 0U && !B0_ZF(cpu))) goto L_A7FE4;
    if (B0_ZF(cpu)) goto L_A7FF0;
    goto L_A8344;
L_A7FF0:
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xEU))); return cpu->ax;
L_A8344:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0020U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_A8350;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x007FU);
    if (!B0_ZF(cpu)) goto L_A835D;
L_A8350:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xA7C1U, 0x0830U); /* gpib_a7c1_0830 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_A8384;
L_A835D:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x7U), (uint8_t)(B0_AL(cpu)));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x7U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    { uint16_t _ea = (uint16_t)(0x992U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x998U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x996U)));
    b0_far_call(cpu, 0xEF35U, 0x0000U); /* far_ef35_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_A8384:
    { uint16_t _ea = (uint16_t)(0x97AU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->es, (uint16_t)(cpu->si), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->es, (uint16_t)(cpu->si)))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x97EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x980U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a7c1_0794 @ A7C1:0794 (phys 0xA83A4, 57B, 19 insns)
 * @address A7C1:0794 (phys 0xA83A4, 57 bytes, 19 insns)
 * @ghidra void FUN_a000_83a4(void);
 * @calls far_ef35_0000(EF35:0000)
 */
uint16_t gpib_a7c1_0794(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x98EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x992U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x09B2U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->cs));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x998U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x996U)));
    b0_far_call(cpu, 0xEF35U, 0x0000U); /* far_ef35_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x98EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a7c1_07cd @ A7C1:07CD (phys 0xA83DD, 99B, 34 insns)
 * @address A7C1:07CD (phys 0xA83DD, 99 bytes, 34 insns)
 * @ghidra void FUN_a000_83dd(undefined2 param_1,undefined4 param_2);
 * @calls gpib_9e1c_02b2(9E1C:02B2), gpib_a78e_0000(A78E:0000), gpib_a7c1_03c3(A7C1:03C3), gpib_a7c1_0794(A7C1:0794)
 */
uint16_t gpib_a7c1_07cd(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x97AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xA7C1U, 0x03C3U); /* gpib_a7c1_03c3 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x00A3U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9E1CU, 0x02B2U); /* gpib_9e1c_02b2 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x99AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A8425;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)((uint16_t)0x000BU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xA78EU, 0x0000U); /* gpib_a78e_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_A8425:
    { uint16_t _ea = (uint16_t)(0x97AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x976U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_far_call(cpu, 0xA7C1U, 0x0794U); /* gpib_a7c1_0794 */
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a7c1_0830 @ A7C1:0830 (phys 0xA8440, 98B, 32 insns)
 * @address A7C1:0830 (phys 0xA8440, 98 bytes, 32 insns)
 * @ghidra void FUN_a000_8440(undefined2 param_1,int param_2);
 * @calls far_ef35_0000(EF35:0000)
 */
uint16_t gpib_a7c1_0830(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x98EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0002U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0020U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_A8471;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x9BAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x9BCU)));
    { uint16_t _ea = (uint16_t)(0x992U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    goto L_A8483;
L_A8471:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x007FU);
    if (!B0_ZF(cpu)) goto L_A8495;
    { uint16_t _ea = (uint16_t)(0x992U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x09AEU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->cs));
L_A8483:
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x998U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x996U)));
    b0_far_call(cpu, 0xEF35U, 0x0000U); /* far_ef35_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_A8495:
    { uint16_t _ea = (uint16_t)(0x98EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_006f @ A86B:006F (phys 0xA871F, 68B, 28 insns)
 * @address A86B:006F (phys 0xA871F, 68 bytes, 28 insns)
 * @ghidra undefined2 FUN_a000_871f(undefined2 param_1,undefined2 *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_a86b_006f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x00C8U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_A8746;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_A875F;
L_A8746:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x00CAU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_A875F:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_00b3 @ A86B:00B3 (phys 0xA8763, 58B, 27 insns)
 * @address A86B:00B3 (phys 0xA8763, 58 bytes, 27 insns)
 * @ghidra void FUN_a000_8763(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000)
 */
uint16_t gpib_a86b_00b3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0028U));
    { uint16_t _ea = (uint16_t)(0x2F6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0312U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_00ed @ A86B:00ED (phys 0xA879D, 313B, 119 insns)
 * @address A86B:00ED (phys 0xA879D, 313 bytes, 119 insns)
 * @ghidra void FUN_a000_879d(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_sprintf_len(F8BE:004A), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_a86b_00ed(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002EU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2FAU); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->bx)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A87BF;
    cpu->si = (uint16_t)((uint16_t)0x0138U);
    goto L_A87C2;
L_A87BF:
    cpu->si = (uint16_t)((uint16_t)0x0152U);
L_A87C2:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0138U);
    if (!B0_ZF(cpu)) goto L_A87EC;
    { uint16_t _ea = (uint16_t)(0x2FEU); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->bx)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_A87EC;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
L_A87DB:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_A88B7;
L_A87EC:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0152U);
    if (!B0_ZF(cpu)) goto L_A8807;
    { uint16_t _ea = (uint16_t)(0x2FEU); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->bx)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_A8807;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    goto L_A87DB;
L_A8807:
    { uint16_t _ea = (uint16_t)(0x306U); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x302U); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU)));
    if (B0_ZF(cpu)) goto L_A8886;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x6U)));
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0x302U); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0318U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x004AU); /* common_sprintf_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), cpu->ax)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x014EU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x6U)));
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0x306U); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x031BU);
    goto L_A88A5;
L_A8886:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x6U)));
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0x302U); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->bx)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x031EU);
L_A88A5:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x004AU); /* common_sprintf_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), cpu->ax)));
L_A88B7:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_0226 @ A86B:0226 (phys 0xA88D6, 67B, 31 insns)
 * @address A86B:0226 (phys 0xA88D6, 67 bytes, 31 insns)
 * @ghidra void FUN_a000_88d6(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_str_copy(F98B:00A0)
 */
uint16_t gpib_a86b_0226(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0014U));
    { uint16_t _ea = (uint16_t)(0x30AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A88EE;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0321U);
    goto L_A88F2;
L_A88EE:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0325U);
L_A88F2:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_0269 @ A86B:0269 (phys 0xA8919, 64B, 29 insns)
 * @address A86B:0269 (phys 0xA8919, 64 bytes, 29 insns)
 * @ghidra void FUN_a000_8919(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), gpib_acc7_00a2(ACC7:00A2)
 */
uint16_t gpib_a86b_0269(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x30EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xACC7U, 0x00A2U); /* gpib_acc7_00a2 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_02a9 @ A86B:02A9 (phys 0xA8959, 68B, 28 insns)
 * @address A86B:02A9 (phys 0xA8959, 68 bytes, 28 insns)
 * @ghidra undefined2 FUN_a000_8959(undefined2 param_1,undefined2 *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_a86b_02a9(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x002BU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_A8980;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_A8999;
L_A8980:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x002AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_A8999:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_0330 @ A86B:0330 (phys 0xA89E0, 819B, 271 insns)
 * @address A86B:0330 (phys 0xA89E0, 819 bytes, 271 insns)
 * @ghidra void FUN_a000_89e0(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_str_copy(F98B:00A0), common_str_len(F98B:00E6), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t gpib_a86b_0330(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0212U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x206U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x208U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0978U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->dx);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)));
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x208U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)));
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)), cpu->ax)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0982U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x208U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)));
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x208U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)));
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)), cpu->ax)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x002CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x208U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)));
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)), cpu->ax)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x098EU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x208U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)));
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x208U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)));
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)), cpu->ax)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x002CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x208U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)));
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)), cpu->ax)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0994U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x208U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)));
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x208U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)));
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)), cpu->ax)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0024U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x002CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x208U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)));
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)), cpu->ax)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x94AU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x94CU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20EU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20CU), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x210U), (uint16_t)((uint16_t)0x0000U));
L_A8B6A:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x210U)), (uint16_t)0x0002U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_A8B74;
    goto L_A8C0E;
L_A8B74:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x20EU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20EU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20EU)))));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x59U);
    if (B0_ZF(cpu)) goto L_A8B84;
    goto L_A8C07;
L_A8B84:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x099AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x208U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)));
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x208U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)));
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)), cpu->ax)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x20AU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x210U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0031U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2FU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x210U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x002CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x208U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)));
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)), cpu->ax)));
L_A8C07:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x210U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x210U)))));
    goto L_A8B6A;
L_A8C0E:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x212U), (uint16_t)((uint16_t)0x0001U));
L_A8C14:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x212U)), (uint16_t)0x0004U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_A8C1E;
    goto L_A8CF2;
L_A8C1E:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x210U), (uint16_t)((uint16_t)0x0000U));
L_A8C24:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x210U)), (uint16_t)0x0008U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_A8C2E;
    goto L_A8CEB;
L_A8C2E:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x20EU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20EU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20EU)))));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x59U);
    if (B0_ZF(cpu)) goto L_A8C3E;
    goto L_A8CE4;
L_A8C3E:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09A0U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x208U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)));
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x208U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)));
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)), cpu->ax)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x20AU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)))));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x212U)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->cs, (uint16_t)(cpu->si + 0x96AU)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x210U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0031U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2FU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x212U)));
    cpu->di = (uint16_t)(b0_dec16(cpu, cpu->di));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x970U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x210U))));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x002CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x208U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)));
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x208U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)));
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20AU)), cpu->ax)));
L_A8CE4:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x210U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x210U)))));
    goto L_A8C24;
L_A8CEB:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x212U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x212U)))));
    goto L_A8C14;
L_A8CF2:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x20AU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x206U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_0663 @ A86B:0663 (phys 0xA8D13, 166B, 54 insns)
 * @address A86B:0663 (phys 0xA8D13, 166 bytes, 54 insns)
 * @ghidra void FUN_a000_8d13(undefined2 param_1,undefined4 param_2);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t gpib_a86b_0663(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001EU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xBU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x002BU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    cpu->bx = (uint16_t)((uint16_t)0x036CU);
    cpu->cx = (uint16_t)((uint16_t)0x0005U);
L_A8D41:
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    if ((--cpu->cx, cpu->cx != 0U && !B0_ZF(cpu))) goto L_A8D41;
    if (!B0_ZF(cpu)) goto L_A8D7E;
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xAU))); return cpu->ax;
L_A8D7E:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xBU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1DU)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09A5U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_0709 @ A86B:0709 (phys 0xA8DB9, 166B, 54 insns)
 * @address A86B:0709 (phys 0xA8DB9, 166 bytes, 54 insns)
 * @ghidra void FUN_a000_8db9(undefined2 param_1,undefined4 param_2);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t gpib_a86b_0709(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x9U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x002DU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    cpu->bx = (uint16_t)((uint16_t)0x0412U);
    cpu->cx = (uint16_t)((uint16_t)0x0005U);
L_A8DE7:
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    if ((--cpu->cx, cpu->cx != 0U && !B0_ZF(cpu))) goto L_A8DE7;
    if (!B0_ZF(cpu)) goto L_A8E24;
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xAU))); return cpu->ax;
L_A8E24:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x9U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x19U)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09B0U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_07af @ A86B:07AF (phys 0xA8E5F, 160B, 63 insns)
 * @address A86B:07AF (phys 0xA8E5F, 160 bytes, 63 insns)
 * @ghidra void FUN_a000_8e5f(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_a86b_07af(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0044U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x40U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x94EU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x950U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x44U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x42U), (uint16_t)(cpu->dx));
    cpu->si = (uint16_t)((uint16_t)0x0001U);
L_A8E85:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0004U);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_A8EE0;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cpu->bx = (uint16_t)(cpu->si);
    B0_SET_LO(cpu->ax, b0_rd8(cpu->cs, (uint16_t)(cpu->bx + 0x96AU)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x3AU));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x44U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x44U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x44U)))));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x59U);
    if (!B0_ZF(cpu)) goto L_A8EB8;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    goto L_A8EC1;
L_A8EB8:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x009AU);
L_A8EC1:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0004U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_A8EDD;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2CU));
L_A8EDD:
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_A8E85;
L_A8EE0:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x40U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_084f @ A86B:084F (phys 0xA8EFF, 111B, 49 insns)
 * @address A86B:084F (phys 0xA8EFF, 111 bytes, 49 insns)
 * @ghidra void FUN_a000_8eff(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_trampoline_b1_aae8_0009(EEB5:0000), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_a86b_084f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001AU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x0152U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000BU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0031U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_08be @ A86B:08BE (phys 0xA8F6E, 89B, 42 insns)
 * @address A86B:08BE (phys 0xA8F6E, 89 bytes, 42 insns)
 * @ghidra void FUN_a000_8f6e(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_str_copy(F98B:00A0), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t gpib_a86b_08be(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0016U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_A8F9C;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09C0U);
    goto L_A8FA0;
L_A8F9C:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09BBU);
L_A8FA0:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_0917 @ A86B:0917 (phys 0xA8FC7, 138B, 61 insns)
 * @address A86B:0917 (phys 0xA8FC7, 138 bytes, 61 insns)
 * @ghidra void FUN_a000_8fc7(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t gpib_a86b_0917(b0_cpu_t *cpu)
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
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0008U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_A8FF7;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    goto L_A9017;
L_A8FF7:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U));
    b0_misc_op(cpu, "cdq ");
    b0_idiv16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x952U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->di = (uint16_t)(b0_dec16(cpu, cpu->di));
    B0_SET_LO(cpu->cx, (uint8_t)0x05U);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->di));
L_A9017:
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->cs, (uint16_t)(cpu->di + 0x96AU)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09C4U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_09a1 @ A86B:09A1 (phys 0xA9051, 121B, 48 insns)
 * @address A86B:09A1 (phys 0xA9051, 121 bytes, 48 insns)
 * @ghidra void FUN_a000_9051(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000)
 */
uint16_t gpib_a86b_09a1(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x94AU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x94CU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x59U);
    if (!B0_ZF(cpu)) goto L_A9079;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_A907B;
L_A9079:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_A907B:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0001U));
L_A9083:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0022U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_A909C;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x59U);
    if (!B0_ZF(cpu)) goto L_A9097;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
L_A9097:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)))));
    goto L_A9083;
L_A909C:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09CAU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_0a1a @ A86B:0A1A (phys 0xA90CA, 126B, 48 insns)
 * @address A86B:0A1A (phys 0xA90CA, 126 bytes, 48 insns)
 * @ghidra undefined2 FUN_a000_90ca(undefined2 param_1,undefined2 *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_a86b_0a1a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x00A5U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_A90F1;
L_A90EC:
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_A9144;
L_A90F1:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x00A4U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_A90EC;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x00A6U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_A90EC;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x00A7U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_A9144:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_0a98 @ A86B:0A98 (phys 0xA9148, 165B, 52 insns)
 * @address A86B:0A98 (phys 0xA9148, 165 bytes, 52 insns)
 * @ghidra void FUN_a000_9148(undefined2 param_1,undefined4 param_2);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t gpib_a86b_0a98(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001DU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    cpu->bx = (uint16_t)((uint16_t)0x07A2U);
    cpu->cx = (uint16_t)((uint16_t)0x0005U);
L_A9177:
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    if ((--cpu->cx, cpu->cx != 0U && !B0_ZF(cpu))) goto L_A9177;
    if (!B0_ZF(cpu)) goto L_A91B4;
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xAU))); return cpu->ax;
L_A91B4:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x17U)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09CEU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000EU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_0b3d @ A86B:0B3D (phys 0xA91ED, 158B, 58 insns)
 * @address A86B:0B3D (phys 0xA91ED, 158 bytes, 58 insns)
 * @ghidra void FUN_a000_91ed(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_vrtx_lock(EFEB:07BD), common_vrtx_unlock(EFEB:07C3)
 */
uint16_t gpib_a86b_0b3d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    b0_far_call(cpu, 0xEFEBU, 0x07BDU); /* common_vrtx_lock */
    { uint16_t _ea = (uint16_t)(0x958U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x954U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (!B0_ZF(cpu)) goto L_A9216;
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    goto L_A9255;
L_A9216:
    { uint16_t _ea = (uint16_t)(0x958U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0015U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_A9228;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_A9228:
    { uint16_t _ea = (uint16_t)(0x958U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x95CU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x95EU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x95CU))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
L_A9255:
    b0_far_call(cpu, 0xEFEBU, 0x07C3U); /* common_vrtx_unlock */
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09D8U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_0bdb @ A86B:0BDB (phys 0xA928B, 58B, 27 insns)
 * @address A86B:0BDB (phys 0xA928B, 58 bytes, 27 insns)
 * @ghidra void FUN_a000_928b(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000)
 */
uint16_t gpib_a86b_0bdb(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0014U));
    { uint16_t _ea = (uint16_t)(0x960U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09DEU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_0c15 @ A86B:0C15 (phys 0xA92C5, 100B, 38 insns)
 * @address A86B:0C15 (phys 0xA92C5, 100 bytes, 38 insns)
 * @ghidra void FUN_a000_92c5(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000)
 */
uint16_t gpib_a86b_0c15(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0104U));
    { uint16_t _ea = (uint16_t)(0x964U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x968U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x104U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x102U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x104U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09E2U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x100U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x100U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_0d20 @ A86B:0D20 (phys 0xA93D0, 68B, 28 insns)
 * @address A86B:0D20 (phys 0xA93D0, 68 bytes, 28 insns)
 * @ghidra undefined2 FUN_a000_93d0(undefined2 param_1,undefined2 *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_a86b_0d20(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x00FFU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_A93F7;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_A9410;
L_A93F7:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0101U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_A9410:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_0d64 @ A86B:0D64 (phys 0xA9414, 196B, 52 insns)
 * @address A86B:0D64 (phys 0xA9414, 196 bytes, 52 insns)
 * @ghidra undefined2 FUN_a000_9414(undefined2 param_1,undefined2 *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_a86b_0d64(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
L_A942A:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x4B0U)));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_A94B9;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0104U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_A948B;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x83U))); return cpu->ax;
L_A948B:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0001U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_A942A;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->si));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_A94B4;
    goto L_A942A;
L_A94B4:
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_A94D2;
L_A94B9:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0109U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_A94D2:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_0e28 @ A86B:0E28 (phys 0xA94D8, 111B, 44 insns)
 * @address A86B:0E28 (phys 0xA94D8, 111 bytes, 44 insns)
 * @ghidra void FUN_a000_94d8(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_a86b_0e28(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0024U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x4AEU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x4AAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x4ACU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shr16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_and16(cpu, cpu->di, (uint16_t)0x0007U));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x4CCU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x24U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_0e97 @ A86B:0E97 (phys 0xA9547, 109B, 43 insns)
 * @address A86B:0E97 (phys 0xA9547, 109 bytes, 43 insns)
 * @ghidra void FUN_a000_9547(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_a86b_0e97(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0024U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0xCU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x4AEU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x4AAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x4ACU)));
    (void)b0_and16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_A957E;
    cpu->si = (uint16_t)((uint16_t)0x00D9U);
    goto L_A9581;
L_A957E:
    cpu->si = (uint16_t)((uint16_t)0x00D6U);
L_A9581:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x24U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_0f04 @ A86B:0F04 (phys 0xA95B4, 109B, 43 insns)
 * @address A86B:0F04 (phys 0xA95B4, 109 bytes, 43 insns)
 * @ghidra void FUN_a000_95b4(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_a86b_0f04(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0024U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0xCU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x4AEU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x4AAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x4ACU)));
    (void)b0_and16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)), (uint16_t)0x0002U);
    if (B0_ZF(cpu)) goto L_A95EB;
    cpu->si = (uint16_t)((uint16_t)0x001CU);
    goto L_A95EE;
L_A95EB:
    cpu->si = (uint16_t)((uint16_t)0x001BU);
L_A95EE:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x24U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_0f71 @ A86B:0F71 (phys 0xA9621, 108B, 43 insns)
 * @address A86B:0F71 (phys 0xA9621, 108 bytes, 43 insns)
 * @ghidra void FUN_a000_9621(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_a86b_0f71(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0024U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0xCU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x4AEU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x4AAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x4ACU)));
    (void)b0_and16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0080U);
    if (B0_ZF(cpu)) goto L_A9657;
    cpu->si = (uint16_t)((uint16_t)0x016AU);
    goto L_A965A;
L_A9657:
    cpu->si = (uint16_t)((uint16_t)0x0091U);
L_A965A:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x24U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_0fdd @ A86B:0FDD (phys 0xA968D, 165B, 65 insns)
 * @address A86B:0FDD (phys 0xA968D, 165 bytes, 65 insns)
 * @ghidra void FUN_a000_968d(undefined2 param_1,undefined4 param_2);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_a86b_0fdd(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0028U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x4AEU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx + 0xCU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0006U);
    if (!B0_ZF(cpu)) goto L_A96C5;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_A96C7;
L_A96C5:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_A96C7:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->cx = (uint16_t)(cpu->ax);
    cpu->bx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, cpu->cx));
    cpu->di = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x4BCU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x4AAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x4ACU)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U))));
    cpu->si = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x002FU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->si);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x04DCU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)));
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_1082 @ A86B:1082 (phys 0xA9732, 216B, 78 insns)
 * @address A86B:1082 (phys 0xA9732, 216 bytes, 78 insns)
 * @ghidra void FUN_a000_9732(undefined2 param_1,undefined4 param_2);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_sprintf_len(F8BE:004A), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_a86b_1082(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x00AAU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA0U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xA4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xA2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xA8U), (uint16_t)(cpu->ax));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_A9755:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0004U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_A975D;
    goto L_A97E9;
L_A975D:
    cpu->si = (uint16_t)(b0_or16(cpu, cpu->si, cpu->si));
    if (B0_ZF(cpu)) goto L_A976C;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xA4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xA4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xA4U)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2CU));
L_A976C:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xA8U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x4AEU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAAU), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xA8U)), (uint16_t)0x0006U);
    if (!B0_ZF(cpu)) goto L_A9785;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_A9787;
L_A9785:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_A9787:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->cx = (uint16_t)(cpu->ax);
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, cpu->cx));
    cpu->di = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x4BCU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x4AAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x4ACU)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAAU))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xA6U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x002FU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA4U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xA6U)));
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x04E2U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xA2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xA4U)));
    b0_far_call(cpu, 0xF8BEU, 0x004AU); /* common_sprintf_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xA4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xA4U)), cpu->ax)));
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_A9755;
L_A97E9:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xA4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA0U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_115a @ A86B:115A (phys 0xA980A, 112B, 44 insns)
 * @address A86B:115A (phys 0xA980A, 112 bytes, 44 insns)
 * @ghidra void FUN_a000_980a(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_a86b_115a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0024U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x4AEU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x4AAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x4ACU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x05U);
    cpu->ax = (uint16_t)(b0_shr16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_and16(cpu, cpu->di, (uint16_t)0x0003U));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x4D6U)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x24U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_1210 @ A86B:1210 (phys 0xA98C0, 400B, 51 insns)
 * @address A86B:1210 (phys 0xA98C0, 400 bytes, 51 insns)
 * @ghidra int * FUN_a000_98c0(undefined2 param_1,int *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_a86b_1210(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x8U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x02FAU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->cs));
L_A98E0:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0002U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_A98F5;
    goto L_A9A31;
L_A98F5:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x005BU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_A9900;
    goto L_A9A11;
L_A9900:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x49U))); return cpu->ax;
L_A9A11:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_A9A2C;
    goto L_A98E0;
L_A9A2C:
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_A9A4A;
L_A9A31:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x005EU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_A9A4A:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_13a0 @ A86B:13A0 (phys 0xA9A50, 178B, 74 insns)
 * @address A86B:13A0 (phys 0xA9A50, 178 bytes, 74 insns)
 * @ghidra void FUN_a000_9a50(undefined2 param_1,undefined4 param_2,undefined4 param_3);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_a86b_13a0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0024U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x8U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x00DBU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001DU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A9AB5;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    goto L_A9AC0;
L_A9AB5:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
L_A9AC0:
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x002EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_fpu_op(cpu, "fld dword ptr [bp - 0x24]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0304U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)));
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_1452 @ A86B:1452 (phys 0xA9B02, 178B, 74 insns)
 * @address A86B:1452 (phys 0xA9B02, 178 bytes, 74 insns)
 * @ghidra void FUN_a000_9b02(undefined2 param_1,undefined4 param_2,undefined4 param_3);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_a86b_1452(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0030U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x8U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x0144U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001DU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_A9B67;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x30U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)));
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    goto L_A9B72;
L_A9B67:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x30U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)));
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
L_A9B72:
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x002EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_fpu_op(cpu, "fld dword ptr [bp - 0x30]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0309U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)));
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_1520 @ A86B:1520 (phys 0xA9BD0, 905B, 53 insns)
 * @address A86B:1520 (phys 0xA9BD0, 905 bytes, 53 insns)
 * @ghidra undefined2 FUN_a000_9bd0(undefined2 param_1,int *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_a86b_1520(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x8U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0412U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->cs));
L_A9BF0:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0002U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_A9C05;
    goto L_A9F3A;
L_A9C05:
    cpu->bx = (uint16_t)((uint16_t)0x0049U);
    cpu->cx = (uint16_t)((uint16_t)0x000FU);
L_A9C0B:
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    if ((--cpu->cx, cpu->cx != 0U && !B0_ZF(cpu))) goto L_A9C0B;
    if (B0_ZF(cpu)) goto L_A9C17;
    goto L_A9F1A;
L_A9C17:
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x1EU))); return cpu->ax;
L_A9F1A:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_A9F35;
    goto L_A9BF0;
L_A9F35:
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_A9F53;
L_A9F3A:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x004EU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_A9F53:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_18a9 @ A86B:18A9 (phys 0xA9F59, 131B, 55 insns)
 * @address A86B:18A9 (phys 0xA9F59, 131 bytes, 55 insns)
 * @ghidra void FUN_a000_9f59(undefined2 param_1,undefined4 param_2);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_a86b_18a9(b0_cpu_t *cpu)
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
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x8U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x002EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0434U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_1960 @ A86B:1960 (phys 0xAA010, 68B, 28 insns)
 * @address A86B:1960 (phys 0xAA010, 68 bytes, 28 insns)
 * @ghidra undefined2 FUN_a000_a010(undefined2 param_1,undefined2 *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_a86b_1960(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0070U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AA037;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_AA050;
L_AA037:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0071U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_AA050:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_19a4 @ A86B:19A4 (phys 0xAA054, 245B, 105 insns)
 * @address A86B:19A4 (phys 0xAA054, 245 bytes, 105 insns)
 * @ghidra void FUN_a000_a054(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_trampoline_b1_aae8_0009(EEB5:0000), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_a86b_19a4(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_AA0A2;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_AA09D;
    cpu->si = (uint16_t)((uint16_t)0x0021U);
    goto L_AA0EB;
L_AA09D:
    cpu->si = (uint16_t)((uint16_t)0x0017U);
    goto L_AA0EB;
L_AA0A2:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_AA0C5;
    cpu->si = (uint16_t)((uint16_t)0x0069U);
    goto L_AA0EB;
L_AA0C5:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_AA0E8;
    cpu->si = (uint16_t)((uint16_t)0x00FDU);
    goto L_AA0EB;
L_AA0E8:
    cpu->si = (uint16_t)((uint16_t)0x0033U);
L_AA0EB:
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x015AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x3AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_1a99 @ A86B:1A99 (phys 0xAA149, 267B, 118 insns)
 * @address A86B:1A99 (phys 0xAA149, 267 bytes, 118 insns)
 * @ghidra void FUN_a000_a149(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_a86b_1a99(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0020U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_AA177;
    goto L_AA203;
L_AA177:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1EU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_AA1CD;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1EU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_AA1C0;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1CU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0012U);
    goto L_AA1F6;
L_AA1C0:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1CU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    goto L_AA1F6;
L_AA1CD:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1EU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_AA203;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1CU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
L_AA1F6:
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_AA203:
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x010EU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0244U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_1bb0 @ A86B:1BB0 (phys 0xAA260, 137B, 44 insns)
 * @address A86B:1BB0 (phys 0xAA260, 137 bytes, 44 insns)
 * @ghidra int FUN_a000_a260(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_a86b_1bb0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002CU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x9D4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x9DCU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x9D8U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x9DAU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x24U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_AA2B6;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x3CU))); return cpu->ax;
L_AA2B6:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_1c39 @ A86B:1C39 (phys 0xAA2E9, 118B, 46 insns)
 * @address A86B:1C39 (phys 0xAA2E9, 118 bytes, 46 insns)
 * @ghidra void FUN_a000_a2e9(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_a86b_1c39(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002EU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x9D4U); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x9DCU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x9D8U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x9DAU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU), (uint16_t)(cpu->ax));
    cpu->si = (uint16_t)((uint16_t)0x0152U);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0031U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_1caf @ A86B:1CAF (phys 0xAA35F, 124B, 50 insns)
 * @address A86B:1CAF (phys 0xAA35F, 124 bytes, 50 insns)
 * @ghidra void FUN_a000_a35f(void);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), far_eeb5_0512(EEB5:0512)
 */
uint16_t gpib_a86b_1caf(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0034U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x9D4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x9DCU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x9D8U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x9DAU)));
    b0_fpu_op(cpu, "fld dword ptr [di + 0x5e]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x34]");
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x34]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xEEB5U, 0x0512U); /* far_eeb5_0512 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x34]");
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x34]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0A68U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_1d2b @ A86B:1D2B (phys 0xAA3DB, 77B, 35 insns)
 * @address A86B:1D2B (phys 0xAA3DB, 77 bytes, 35 insns)
 * @ghidra void FUN_a000_a3db(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), gpib_acc7_00a2(ACC7:00A2)
 */
uint16_t gpib_a86b_1d2b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002CU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x9DEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_AA3FE;
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
    goto L_AA401;
L_AA3FE:
    cpu->si = (uint16_t)((uint16_t)0x0001U);
L_AA401:
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xACC7U, 0x00A2U); /* gpib_acc7_00a2 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_1d78 @ A86B:1D78 (phys 0xAA428, 106B, 43 insns)
 * @address A86B:1D78 (phys 0xAA428, 106 bytes, 43 insns)
 * @ghidra undefined2 FUN_a000_a428(undefined2 param_1,int *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_a86b_1d78(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_AA42F:
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xA48U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_AA470;
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xA4AU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AA46D;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_AA48E;
L_AA46D:
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_AA42F;
L_AA470:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x010DU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)((uint16_t)0x0002U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_AA48E:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_1de2 @ A86B:1DE2 (phys 0xAA492, 106B, 43 insns)
 * @address A86B:1DE2 (phys 0xAA492, 106 bytes, 43 insns)
 * @ghidra undefined2 FUN_a000_a492(undefined2 param_1,int *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_a86b_1de2(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_AA499:
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xA58U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_AA4DA;
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xA5AU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AA4D7;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_AA4F8;
L_AA4D7:
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_AA499;
L_AA4DA:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x010FU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)((uint16_t)0x0002U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_AA4F8:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_1e4c @ A86B:1E4C (phys 0xAA4FC, 78B, 30 insns)
 * @address A86B:1E4C (phys 0xAA4FC, 78 bytes, 30 insns)
 * @ghidra undefined2 FUN_a000_a4fc(undefined2 param_1,undefined2 *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_a86b_1e4c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x009EU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)((uint16_t)0x0001U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AA528;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_AA546;
L_AA528:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x009FU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_AA546:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_1e9a @ A86B:1E9A (phys 0xAA54A, 78B, 30 insns)
 * @address A86B:1E9A (phys 0xAA54A, 78 bytes, 30 insns)
 * @ghidra undefined2 FUN_a000_a54a(undefined2 param_1,undefined2 *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_a86b_1e9a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x00A0U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)((uint16_t)0x0001U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AA576;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_AA594;
L_AA576:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x00A1U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_AA594:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_1ee8 @ A86B:1EE8 (phys 0xAA598, 109B, 43 insns)
 * @address A86B:1EE8 (phys 0xAA598, 109 bytes, 43 insns)
 * @ghidra undefined2 FUN_a000_a598(undefined2 param_1,int *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_a86b_1ee8(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_AA59F:
    cpu->di = (uint16_t)(cpu->si);
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x9F2U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_AA5E8;
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0110U);
    if (B0_ZF(cpu)) goto L_AA5BD;
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0111U);
    if (!B0_ZF(cpu)) goto L_AA5CB;
L_AA5BD:
    { uint16_t _ea = (uint16_t)(0x9D4U); cpu->bx = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->bx)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)(cpu->ax));
L_AA5CB:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AA59F;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_AA601;
L_AA5E8:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0085U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_AA601:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_1f55 @ A86B:1F55 (phys 0xAA605, 106B, 43 insns)
 * @address A86B:1F55 (phys 0xAA605, 106 bytes, 43 insns)
 * @ghidra undefined2 FUN_a000_a605(undefined2 param_1,int *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_a86b_1f55(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_AA60C:
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xA00U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_AA64D;
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xA02U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AA64A;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_AA66B;
L_AA64A:
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_AA60C;
L_AA64D:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x010DU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_AA66B:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_1fbf @ A86B:1FBF (phys 0xAA66F, 106B, 43 insns)
 * @address A86B:1FBF (phys 0xAA66F, 106 bytes, 43 insns)
 * @ghidra undefined2 FUN_a000_a66f(undefined2 param_1,int *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_a86b_1fbf(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_AA676:
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xA24U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_AA6B7;
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xA26U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AA6B4;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_AA6D5;
L_AA6B4:
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_AA676;
L_AA6B7:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x010FU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_AA6D5:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_2029 @ A86B:2029 (phys 0xAA6D9, 89B, 42 insns)
 * @address A86B:2029 (phys 0xAA6D9, 89 bytes, 42 insns)
 * @ghidra void FUN_a000_a6d9(void);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), far_eeb5_003d(EEB5:003D)
 */
uint16_t gpib_a86b_2029(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002EU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x003DU); /* far_eeb5_003d */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_fpu_op(cpu, "fld dword ptr [bp - 0x2c]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0A6CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_2082 @ A86B:2082 (phys 0xAA732, 94B, 44 insns)
 * @address A86B:2082 (phys 0xAA732, 94 bytes, 44 insns)
 * @ghidra void FUN_a000_a732(void);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), far_eeb5_003d(EEB5:003D)
 */
uint16_t gpib_a86b_2082(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002EU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x003DU); /* far_eeb5_003d */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_fpu_op(cpu, "fld dword ptr [bp - 0x2c]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0A70U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_20e0 @ A86B:20E0 (phys 0xAA790, 92B, 43 insns)
 * @address A86B:20E0 (phys 0xAA790, 92 bytes, 43 insns)
 * @ghidra void FUN_a000_a790(void);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), far_eeb5_003d(EEB5:003D)
 */
uint16_t gpib_a86b_20e0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002EU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x003DU); /* far_eeb5_003d */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_fpu_op(cpu, "fld dword ptr [bp - 4]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0A74U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_213c @ A86B:213C (phys 0xAA7EC, 92B, 43 insns)
 * @address A86B:213C (phys 0xAA7EC, 92 bytes, 43 insns)
 * @ghidra void FUN_a000_a7ec(void);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), far_eeb5_003d(EEB5:003D)
 */
uint16_t gpib_a86b_213c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002EU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x003DU); /* far_eeb5_003d */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_fpu_op(cpu, "fld dword ptr [bp - 4]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0A78U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_2198 @ A86B:2198 (phys 0xAA848, 209B, 74 insns)
 * @address A86B:2198 (phys 0xAA848, 209 bytes, 74 insns)
 * @ghidra void FUN_a000_a848(undefined2 param_1,int *param_2);
 * @calls common_gpib_keyword_lookup(EC40:0000), far_ec40_00ab(EC40:00AB), far_eeb5_003d(EEB5:003D)
 */
uint16_t gpib_a86b_2198(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0038U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0092U);
    if (B0_ZF(cpu)) goto L_AA85F;
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0094U);
    if (!B0_ZF(cpu)) goto L_AA866;
L_AA85F:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
    goto L_AA86B;
L_AA866:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
L_AA86B:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0094U);
    if (B0_ZF(cpu)) goto L_AA87A;
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0095U);
    if (!B0_ZF(cpu)) goto L_AA881;
L_AA87A:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    goto L_AA886;
L_AA881:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_AA886:
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x36U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x38U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_far_call(cpu, 0xEEB5U, 0x003DU); /* far_eeb5_003d */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cpu->bx = (uint16_t)((uint16_t)0x0666U);
    cpu->cx = (uint16_t)((uint16_t)0x0003U);
L_AA8BB:
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    if ((--cpu->cx, cpu->cx != 0U && !B0_ZF(cpu))) goto L_AA8BB;
    if (!B0_ZF(cpu)) goto L_AA8E3;
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x6U))); return cpu->ax;
L_AA8E3:
    cpu->si = (uint16_t)((uint16_t)0x006BU);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x36U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_2269 @ A86B:2269 (phys 0xAA919, 95B, 44 insns)
 * @address A86B:2269 (phys 0xAA919, 95 bytes, 44 insns)
 * @ghidra void FUN_a000_a919(void);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), far_eeb5_003d(EEB5:003D)
 */
uint16_t gpib_a86b_2269(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002EU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x003DU); /* far_eeb5_003d */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_fpu_op(cpu, "fld dword ptr [bp - 4]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0A7CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_22c8 @ A86B:22C8 (phys 0xAA978, 92B, 43 insns)
 * @address A86B:22C8 (phys 0xAA978, 92 bytes, 43 insns)
 * @ghidra void FUN_a000_a978(void);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), far_eeb5_003d(EEB5:003D)
 */
uint16_t gpib_a86b_22c8(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002EU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x003DU); /* far_eeb5_003d */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_fpu_op(cpu, "fld dword ptr [bp - 4]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0A80U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_2324 @ A86B:2324 (phys 0xAA9D4, 93B, 43 insns)
 * @address A86B:2324 (phys 0xAA9D4, 93 bytes, 43 insns)
 * @ghidra void FUN_a000_a9d4(void);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), far_eeb5_003d(EEB5:003D)
 */
uint16_t gpib_a86b_2324(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002EU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x003DU); /* far_eeb5_003d */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_fpu_op(cpu, "fld dword ptr [bp - 4]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0A84U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_2381 @ A86B:2381 (phys 0xAAA31, 95B, 44 insns)
 * @address A86B:2381 (phys 0xAAA31, 95 bytes, 44 insns)
 * @ghidra void FUN_a000_aa31(void);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), far_eeb5_003d(EEB5:003D)
 */
uint16_t gpib_a86b_2381(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002EU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x003DU); /* far_eeb5_003d */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_fpu_op(cpu, "fld dword ptr [bp - 4]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0A88U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_23e0 @ A86B:23E0 (phys 0xAAA90, 184B, 76 insns)
 * @address A86B:23E0 (phys 0xAAA90, 184 bytes, 76 insns)
 * @ghidra void FUN_a000_aa90(undefined2 param_1,int *param_2);
 * @calls common_fpu_push_double(F9CA:0011), common_fpu_status_to_flags(F9CA:0004), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000), far_eeb5_003d(EEB5:003D), gpib_ae0e_0a09(AE0E:0A09)
 */
uint16_t gpib_a86b_23e0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0030U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2AU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0029U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)));
    b0_far_call(cpu, 0xAE0EU, 0x0A09U); /* gpib_ae0e_0a09 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0112U);
    if (!B0_ZF(cpu)) goto L_AAB0A;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x010CU);
    if (!B0_ZF(cpu)) goto L_AAAD1;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint16_t)((uint16_t)0x0000U));
    goto L_AAAD6;
L_AAAD1:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint16_t)((uint16_t)0x0001U));
L_AAAD6:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2AU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x30U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)));
    b0_far_call(cpu, 0xEEB5U, 0x003DU); /* far_eeb5_003d */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_fpu_op(cpu, "fld dword ptr [bp - 0x30]");
    b0_fpu_op(cpu, "fcomp qword ptr cs:[0x9ea]");
    b0_far_call(cpu, 0xF9CAU, 0x0004U); /* common_fpu_status_to_flags */
    if (!B0_ZF(cpu)) goto L_AAB14;
L_AAB0A:
    b0_fpu_op(cpu, "fld qword ptr cs:[0x9e2]");
    b0_fpu_op(cpu, "fstp dword ptr [bp - 0x30]");
L_AAB14:
    b0_fpu_op(cpu, "fld dword ptr [bp - 0x30]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0A8CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_2498 @ A86B:2498 (phys 0xAAB48, 236B, 82 insns)
 * @address A86B:2498 (phys 0xAAB48, 236 bytes, 82 insns)
 * @ghidra void FUN_a000_ab48(undefined2 param_1,int *param_2);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_trampoline_b1_aae8_0009(EEB5:0000), far_ec40_00ab(EC40:00AB), far_eeb5_003d(EEB5:003D), gpib_ae0e_0a09(AE0E:0A09)
 */
uint16_t gpib_a86b_2498(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0038U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2EU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0029U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU)));
    b0_far_call(cpu, 0xAE0EU, 0x0A09U); /* gpib_ae0e_0a09 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0112U);
    if (B0_ZF(cpu)) goto L_AAB8A;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x32U), (uint16_t)((uint16_t)0x006CU));
    goto L_AABFF;
L_AAB8A:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x010DU);
    if (!B0_ZF(cpu)) goto L_AAB9B;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x30U), (uint16_t)((uint16_t)0x0000U));
    goto L_AABA0;
L_AAB9B:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x30U), (uint16_t)((uint16_t)0x0001U));
L_AABA0:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x38U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x30U)));
    b0_far_call(cpu, 0xEEB5U, 0x003DU); /* far_eeb5_003d */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x34U), (uint16_t)(cpu->ax));
    cpu->bx = (uint16_t)((uint16_t)0x0977U);
    cpu->cx = (uint16_t)((uint16_t)0x0003U);
L_AABCC:
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    if ((--cpu->cx, cpu->cx != 0U && !B0_ZF(cpu))) goto L_AABCC;
    if (!B0_ZF(cpu)) goto L_AABFA;
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x6U))); return cpu->ax;
L_AABFA:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x32U), (uint16_t)((uint16_t)0x006BU));
L_AABFF:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_2640 @ A86B:2640 (phys 0xAACF0, 717B, 238 insns)
 * @address A86B:2640 (phys 0xAACF0, 717 bytes, 238 insns)
 * @ghidra undefined2 FUN_a000_acf0(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_memcpy_bytes(F7DE:0037), common_str_copy(F98B:00A0), common_str_len(F98B:00E6), far_ec39_0000(EC39:0000), far_ec3e_0000(EC3E:0000), far_ec40_00ab(EC40:00AB), far_f98b_0077(F98B:0077)
 */
uint16_t gpib_a86b_2640(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x00B4U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA8U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x0012U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x02DAU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2D0U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2CEU)));
    b0_far_call(cpu, 0xF98BU, 0x0077U); /* far_f98b_0077 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_AAD58;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
L_AAD3E:
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA8U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_AAFB7;
L_AAD58:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2CEU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2D0U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x000CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xB4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xB2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xB4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xB4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xB4U)))));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x46U);
    if (!B0_ZF(cpu)) goto L_AAD85;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAAU), (uint16_t)((uint16_t)0x0000U));
    cpu->si = (uint16_t)((uint16_t)0x0074U);
    goto L_AAD8E;
L_AAD85:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAAU), (uint16_t)((uint16_t)0x0001U));
    cpu->si = (uint16_t)((uint16_t)0x00E5U);
L_AAD8E:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x3AU));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x22U));
L_AADB4:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xB4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xB4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xB4U)))));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x3AU);
    if (!B0_ZF(cpu)) goto L_AADB4;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAAU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_AAE22;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xB4U)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (!B0_ZF(cpu)) goto L_AADE0;
    { uint16_t _ea = (uint16_t)(0x2D2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x808U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x80AU)));
    goto L_AADE8;
L_AADE0:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xB4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xB2U)));
L_AADE8:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xB0U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAEU), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xB0U)));
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), cpu->ax)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x22U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    goto L_AAD3E;
L_AAE22:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xB2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xB4U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA8U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xACU), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xACU)));
    b0_far_call(cpu, 0xEC39U, 0x0000U); /* far_ec39_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AAE6E;
L_AAE68:
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_AAFB7;
L_AAE6E:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xACU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA8U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF7DEU, 0x0037U); /* common_memcpy_bytes */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_far_call(cpu, 0xEC3EU, 0x0000U); /* far_ec3e_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA8U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2D6U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2D8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xB4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xB2U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xACU), (uint16_t)((uint16_t)0x0000U));
L_AAEB8:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xB4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (!B0_ZF(cpu)) goto L_AAEC4;
    goto L_AAF5D;
L_AAEC4:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xACU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xACU)))));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xB2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xB4U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_far_call(cpu, 0xF7DEU, 0x0037U); /* common_memcpy_bytes */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0005U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xB4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xB4U)), (uint16_t)0x0005U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xACU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xACU)), (uint16_t)0x0005U)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xACU)), (uint16_t)0x008CU);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_AAEB8;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xACU)));
    b0_far_call(cpu, 0xEC39U, 0x0000U); /* far_ec39_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AAF22;
    goto L_AAE68;
L_AAF22:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xACU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA8U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF7DEU, 0x0037U); /* common_memcpy_bytes */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_far_call(cpu, 0xEC3EU, 0x0000U); /* far_ec3e_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xACU), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA8U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    goto L_AAEB8;
L_AAF5D:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xACU)), (uint16_t)0x0000U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_AAFAB;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xACU)));
    b0_far_call(cpu, 0xEC39U, 0x0000U); /* far_ec39_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AAF85;
    goto L_AAE68;
L_AAF85:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xACU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA8U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF7DEU, 0x0037U); /* common_memcpy_bytes */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_far_call(cpu, 0xEC3EU, 0x0000U); /* far_ec3e_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_AAFAB:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx + 0x16U); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x22U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_AAFB7:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_2930 @ A86B:2930 (phys 0xAAFE0, 97B, 38 insns)
 * @address A86B:2930 (phys 0xAAFE0, 97 bytes, 38 insns)
 * @ghidra undefined2 FUN_a000_afe0(undefined2 param_1,undefined2 *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_a86b_2930(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x001FU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AB007;
L_AB002:
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_AB03D;
L_AB007:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x001DU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_AB002;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x001EU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_AB03D:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_a86b_2991 @ A86B:2991 (phys 0xAB041, 108B, 48 insns)
 * @address A86B:2991 (phys 0xAB041, 108 bytes, 48 insns)
 * @ghidra void FUN_a000_b041(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_trampoline_b1_aae8_0009(EEB5:0000), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_a86b_2991(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0026U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_AB077;
    cpu->si = (uint16_t)((uint16_t)0x0127U);
    goto L_AB07A;
L_AB077:
    cpu->si = (uint16_t)((uint16_t)0x0063U);
L_AB07A:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ab0b_0000 @ AB0B:0000 (phys 0xAB0B0, 60B, 29 insns)
 * @address AB0B:0000 (phys 0xAB0B0, 60 bytes, 29 insns)
 * @ghidra void FUN_a000_b0b0(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000)
 */
uint16_t gpib_ab0b_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0014U));
    { uint16_t _ea = (uint16_t)(0x262U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x028CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ab0b_003c @ AB0B:003C (phys 0xAB0EC, 308B, 108 insns)
 * @address AB0B:003C (phys 0xAB0EC, 308 bytes, 108 insns)
 * @ghidra undefined2 FUN_a000_b0ec(void);
 * @calls common_memcpy_ds(F9A4:0000), common_outb(F7DE:0015), common_vrtx_lock(EFEB:07BD), common_vrtx_unlock(EFEB:07C3), far_e2ac_0000(E2AC:0000), far_e2ac_00a2(E2AC:00A2), far_f576_01dc(F576:01DC), far_f576_023b(F576:023B), gpib_format_fps_storage(AB0B:0170)
 */
uint16_t gpib_ab0b_003c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_far_call(cpu, 0xEFEBU, 0x07BDU); /* common_vrtx_lock */
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_AB105;
    goto L_AB1CE;
L_AB105:
    b0_far_call(cpu, 0xF576U, 0x023BU); /* far_f576_023b */
    { uint16_t _ea = (uint16_t)(0x266U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_AB150;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x26CU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x26AU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0282U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x26CU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x26AU)));
L_AB146:
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_AB1C7;
L_AB150:
    { uint16_t _ea = (uint16_t)(0x26EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0190U);
    if (!B0_ZF(cpu)) goto L_AB16D;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x270U)));
    b0_push(cpu, cpu->di);
L_AB166:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    goto L_AB146;
L_AB16D:
    { uint16_t _ea = (uint16_t)(0x272U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_AB182;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0282U);
    b0_push(cpu, cpu->ax);
    goto L_AB166;
L_AB182:
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x270U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x26EU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_far_call(cpu, 0xE2ACU, 0x00A2U); /* far_e2ac_00a2 */
    { uint16_t _ea = (uint16_t)(0x276U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x410AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF7DEU, 0x0015U); /* common_outb */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0193U);
    if (!B0_ZF(cpu)) goto L_AB1C7;
    { uint16_t _ea = (uint16_t)(0x27AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_AB1C7:
    b0_far_call(cpu, 0xF576U, 0x01DCU); /* far_f576_01dc */
    goto L_AB1FE;
L_AB1CE:
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x280U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x27EU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0193U);
    if (!B0_ZF(cpu)) goto L_AB1F9;
    { uint16_t _ea = (uint16_t)(0x27AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_AB1F9:
    b0_far_call(cpu, 0xE2ACU, 0x0000U); /* far_e2ac_0000 */
L_AB1FE:
    b0_far_call(cpu, 0xEFEBU, 0x07C3U); /* common_vrtx_unlock */
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xAB0BU, 0x0170U); /* gpib_format_fps_storage */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)(cpu->si);
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ab0b_0370 @ AB0B:0370 (phys 0xAB420, 61B, 28 insns)
 * @address AB0B:0370 (phys 0xAB420, 61 bytes, 28 insns)
 * @ghidra void FUN_a000_b420(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000)
 */
uint16_t gpib_ab0b_0370(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0014U));
    { uint16_t _ea = (uint16_t)(0x31AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0324U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ab0b_03ad @ AB0B:03AD (phys 0xAB45D, 249B, 92 insns)
 * @address AB0B:03AD (phys 0xAB45D, 249 bytes, 92 insns)
 * @ghidra void FUN_a000_b45d(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_sprintf_len(F8BE:004A), common_trampoline_b1_aae8_0009(EEB5:0000), common_vrtx_lock(EFEB:07BD), common_vrtx_unlock(EFEB:07C3), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_ab0b_03ad(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x00D0U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCCU));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_far_call(cpu, 0xEFEBU, 0x07BDU); /* common_vrtx_lock */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xD0U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xD0U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_AB4B7;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x0066U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    goto L_AB537;
L_AB4B7:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCEU), (uint16_t)((uint16_t)0x0000U));
    cpu->si = (uint16_t)((uint16_t)0x0001U);
L_AB4C0:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x000AU);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_AB537;
    cpu->ax = (uint16_t)(cpu->si);
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x322U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x31EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x320U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U))));
    if (B0_ZF(cpu)) goto L_AB534;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCEU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCEU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCEU)))));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_AB4F5;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2CU));
L_AB4F5:
    cpu->ax = (uint16_t)(cpu->si);
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x322U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x31EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x320U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)(cpu->si);
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x322U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x31EU))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0328U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x004AU); /* common_sprintf_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000EU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), cpu->ax)));
L_AB534:
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_AB4C0;
L_AB537:
    b0_far_call(cpu, 0xEFEBU, 0x07C3U); /* common_vrtx_unlock */
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCCU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ab0b_04a6 @ AB0B:04A6 (phys 0xAB556, 483B, 178 insns)
 * @address AB0B:04A6 (phys 0xAB556, 483 bytes, 178 insns)
 * @ghidra undefined2 FUN_a000_b556(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_memcpy_bytes(F7DE:0037), common_sprintf_len(F8BE:004A), common_trampoline_b1_aae8_0009(EEB5:0000), far_ec39_0000(EC39:0000), far_ec3e_0000(EC3E:0000), far_ec40_00ab(EC40:00AB), far_eeb5_00ef(EEB5:00EF)
 */
uint16_t gpib_ab0b_04a6(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x00B4U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAEU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAEU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_AB5BF;
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA8U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x0066U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA8U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_AB733;
L_AB5BF:
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xACU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAAU), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xB0U), (uint16_t)((uint16_t)0x0001U));
L_AB5D3:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAAU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB0U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x00EFU); /* far_eeb5_00ef */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAAU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_AB5FA;
    goto L_AB6BB;
L_AB5FA:
    b0_push(cpu, cpu->ax);
    cpu->si = (uint16_t)(b0_or16(cpu, cpu->si, cpu->si));
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_AB605;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0334U);
    goto L_AB609;
L_AB605:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x033BU);
L_AB609:
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xACU))));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x00A8U));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x004AU); /* common_sprintf_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xACU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xACU)), cpu->ax)));
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAAU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAAU)))));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xACU)), (uint16_t)0x008CU);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_AB5D3;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xACU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xACU)))));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xACU)));
    b0_far_call(cpu, 0xEC39U, 0x0000U); /* far_ec39_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AB658;
L_AB652:
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_AB733;
L_AB658:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xACU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA8U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF7DEU, 0x0037U); /* common_memcpy_bytes */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_far_call(cpu, 0xEC3EU, 0x0000U); /* far_ec3e_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xB4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xB2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xB4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->bx = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->es = (uint16_t)(b0_pop(cpu));
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xACU))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->bx - 0xA8U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xACU))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di - 0xA8U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xA8U), (uint8_t)(B0_AL(cpu)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xACU), (uint16_t)((uint16_t)0x0001U));
    goto L_AB5D3;
L_AB6BB:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xACU)), (uint16_t)0x0001U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_AB731;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xACU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xACU)))));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xACU)));
    b0_far_call(cpu, 0xEC39U, 0x0000U); /* far_ec39_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AB6E7;
    goto L_AB652;
L_AB6E7:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xACU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xA8U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF7DEU, 0x0037U); /* common_memcpy_bytes */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_far_call(cpu, 0xEC3EU, 0x0000U); /* far_ec3e_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x16U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x18U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xB4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xB2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xB4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->bx = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->es = (uint16_t)(b0_pop(cpu));
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xACU))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->bx - 0xA8U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
L_AB731:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_AB733:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ab77_0000 @ AB77:0000 (phys 0xAB770, 1152B, 242 insns)
 * @address AB77:0000 (phys 0xAB770, 1152 bytes, 242 insns)
 * @ghidra undefined2 FUN_a000_b770(undefined2 param_1,int *param_2,undefined4 param_3);
 * @calls common_comm_read_with_abort(E70F:0000), common_gpib_keyword_lookup(EC40:0000), common_memcpy_bytes(F7DE:0037), common_str_copy(F98B:00A0), common_trampoline_b1_aae8_0009(EEB5:0000), far_e29d_0000(E29D:0000), far_efc9_0000(EFC9:0000), far_f487_01b7(F487:01B7), far_f576_01dc(F576:01DC)
 */
uint16_t gpib_ab77_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0152U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB0U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xB4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xB2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x484U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x480U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x482U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_AB824;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_AB7CF;
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x484U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x486U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x488U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    goto L_AB7E6;
L_AB7CF:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x484U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x486U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x488U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
L_AB7E6:
    cpu->si = (uint16_t)(cpu->ax);
    b0_push(cpu, cpu->si);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x484U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x486U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x488U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xB2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xB4U)));
    b0_far_call(cpu, 0xF7DEU, 0x0037U); /* common_memcpy_bytes */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cpu->si);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xB4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xB4U)), cpu->ax)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xB4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xB4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xB4U)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x3AU));
L_AB824:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_AB832;
    goto L_AB8C4;
L_AB832:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_AB897;
    cpu->bx = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->cx = (uint16_t)(b0_pop(cpu));
    cpu->bx = (uint16_t)(b0_sub16(cpu, cpu->bx, (uint16_t)0x00B0U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xB4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xB2U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->bx));
    cpu->si = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_AB858;
    goto L_ABBC9;
L_AB858:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, cpu->di);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->si);
    b0_far_call(cpu, 0xE70FU, 0x0000U); /* common_comm_read_with_abort */
    goto L_ABBDD;
L_AB86D:
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB0U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF7DEU, 0x0037U); /* common_memcpy_bytes */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_AB892;
    b0_far_call(cpu, 0xF576U, 0x01DCU); /* far_f576_01dc */
    goto L_AB897;
L_AB892:
    b0_far_call(cpu, 0xF487U, 0x01B7U); /* far_f487_01b7 */
L_AB897:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->bx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(b0_add16(cpu, cpu->bx, b0_rd16(cpu->cs, (uint16_t)(0x48AU))));
    cpu->es = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x48CU)));
    b0_indirect_call(cpu, 0xAB8B7U); /* lcall es:[bx] */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x152U), (uint16_t)(cpu->ax));
    goto L_ABBEA;
L_AB8C4:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0007U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0006U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_AB8D5;
    goto L_ABA9F;
L_AB8D5:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x16EU))); return cpu->ax;
L_ABA99:
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    goto L_ABBB3;
L_ABA9F:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x1U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
L_ABAC9:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0042U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_ABAF1;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x492U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x48EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x490U)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    if (B0_ZF(cpu)) goto L_ABAF1;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    goto L_ABAC9;
L_ABAF1:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0042U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_ABAFA;
    goto L_ABB84;
L_ABAFA:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x492U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x48EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x490U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_ABB33;
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x484U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x486U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x488U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    goto L_ABB4A;
L_ABB33:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x484U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x486U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x488U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
L_ABB4A:
    cpu->si = (uint16_t)(cpu->ax);
    b0_push(cpu, cpu->si);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x484U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x486U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x488U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xB2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xB4U)));
    b0_far_call(cpu, 0xF7DEU, 0x0037U); /* common_memcpy_bytes */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xB4U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xB2U)));
    goto L_ABA99;
L_ABB84:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x04A8U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xB2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xB4U)));
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)0xF000U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0290U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE29DU, 0x0000U); /* far_e29d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000EU));
L_ABBB3:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xB0U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_ABBEA;
L_ABBC9:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->si);
    b0_far_call(cpu, 0xEFC9U, 0x0000U); /* far_efc9_0000 */
L_ABBDD:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_ABBE7;
    goto L_AB86D;
L_ABBE7:
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
L_ABBEA:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ac72_0000 @ AC72:0000 (phys 0xAC720, 83B, 35 insns)
 * @address AC72:0000 (phys 0xAC720, 83 bytes, 35 insns)
 * @ghidra undefined2 FUN_a000_c720(undefined2 param_1,int *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_ac72_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_AC727:
    cpu->di = (uint16_t)(cpu->si);
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x316U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_AC756;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AC727;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_AC76F;
L_AC756:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x00C4U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_AC76F:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ac72_0053 @ AC72:0053 (phys 0xAC773, 154B, 66 insns)
 * @address AC72:0053 (phys 0xAC773, 154 bytes, 66 insns)
 * @ghidra void FUN_a000_c773(undefined2 param_1,undefined4 param_2);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_ac72_0053(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001AU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x010BU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x18U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x3AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x0152U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0348U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)));
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ac72_00ed @ AC72:00ED (phys 0xAC80D, 102B, 44 insns)
 * @address AC72:00ED (phys 0xAC80D, 102 bytes, 44 insns)
 * @ghidra void FUN_a000_c80d(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_trampoline_b1_aae8_0009(EEB5:0000), gpib_acc7_00a2(ACC7:00A2)
 */
uint16_t gpib_ac72_00ed(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002EU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2EU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000BU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_AC845;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU), (uint16_t)((uint16_t)0x0000U));
    goto L_AC84A;
L_AC845:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU), (uint16_t)((uint16_t)0x0001U));
L_AC84A:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xACC7U, 0x00A2U); /* gpib_acc7_00a2 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ac72_0153 @ AC72:0153 (phys 0xAC873, 180B, 73 insns)
 * @address AC72:0153 (phys 0xAC873, 180 bytes, 73 insns)
 * @ghidra void FUN_a000_c873(undefined2 param_1,undefined4 param_2);
 * @calls common_gpib_keyword_lookup(EC40:0000), far_ec40_00ab(EC40:00AB), far_eeb5_0137(EEB5:0137), gpib_ac72_0274(AC72:0274)
 */
uint16_t gpib_ac72_0153(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x005AU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x50U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x54U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x58U), (uint16_t)((uint16_t)0x0000U));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_AC88D:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0006U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_AC8EB;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x5AU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->si);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0137U); /* far_eeb5_0137 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU)), (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_AC8E8;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x58U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U)))));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_AC8C6;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x54U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x54U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2CU));
L_AC8C6:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU)));
    b0_far_call(cpu, 0xAC72U, 0x0274U); /* gpib_ac72_0274 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x56U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x54U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_AC8E8:
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_AC88D;
L_AC8EB:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_AC908;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x0066U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x54U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_AC908:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x54U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x50U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ac72_0207 @ AC72:0207 (phys 0xAC927, 63B, 29 insns)
 * @address AC72:0207 (phys 0xAC927, 63 bytes, 29 insns)
 * @ghidra void FUN_a000_c927(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), gpib_ac72_0246(AC72:0246), gpib_acc7_00a2(ACC7:00A2)
 */
uint16_t gpib_ac72_0207(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002CU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)(cpu->dx));
    b0_far_call(cpu, 0xAC72U, 0x0246U); /* gpib_ac72_0246 */
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xACC7U, 0x00A2U); /* gpib_acc7_00a2 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ac72_0246 @ AC72:0246 (phys 0xAC966, 46B, 25 insns)
 * @address AC72:0246 (phys 0xAC966, 46 bytes, 25 insns)
 * @ghidra bool FUN_a000_c966(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t gpib_ac72_0246(b0_cpu_t *cpu)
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
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_AC98B;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_AC98E;
L_AC98B:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
L_AC98E:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ac72_0274 @ AC72:0274 (phys 0xAC994, 162B, 17 insns)
 * @address AC72:0274 (phys 0xAC994, 162 bytes, 17 insns)
 * @ghidra void FUN_a000_c994(undefined2 param_1,int param_2,int param_3);
 */
uint16_t gpib_ac72_0274(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x013DU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0013U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_AC9A7;
    goto L_ACA30;
L_AC9A7:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x290U))); return cpu->ax;
L_ACA30:
    cpu->ax = (uint16_t)(cpu->si);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ac72_0350 @ AC72:0350 (phys 0xACA70, 167B, 65 insns)
 * @address AC72:0350 (phys 0xACA70, 167 bytes, 65 insns)
 * @ghidra undefined2 FUN_a000_ca70(undefined2 param_1,undefined2 *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_ac72_0350(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x006EU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_ACAC1;
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_ACA86:
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1CCU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_ACAC1;
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x1CCU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_ACABE;
L_ACAB9:
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_ACB13;
L_ACABE:
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_ACA86;
L_ACAC1:
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_ACAC3:
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x1E0U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_ACAF9;
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x1E0U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_ACAB9;
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_ACAC3;
L_ACAF9:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)((uint16_t)0x0147U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_ACB13:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ac72_03f7 @ AC72:03F7 (phys 0xACB17, 292B, 61 insns)
 * @address AC72:03F7 (phys 0xACB17, 292 bytes, 61 insns)
 * @ghidra void FUN_a000_cb17(undefined2 param_1,int *param_2);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), far_ec40_00ab(EC40:00AB), far_eeb5_0174(EEB5:0174)
 */
uint16_t gpib_ac72_03f7(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0032U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x013DU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000FU);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_ACB3B;
    goto L_ACBD2;
L_ACB3B:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xD4U))); return cpu->ax;
L_ACBD2:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x32U)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x30U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0174U); /* far_eeb5_0174 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x30]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x01EEU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)));
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x24U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_acc7_0000 @ ACC7:0000 (phys 0xACC70, 81B, 35 insns)
 * @address ACC7:0000 (phys 0xACC70, 81 bytes, 35 insns)
 * @ghidra void FUN_a000_cc70(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), gpib_acc7_00a2(ACC7:00A2)
 */
uint16_t gpib_acc7_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002CU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_ACC93;
    { uint16_t _ea = (uint16_t)(0x23EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_ACC98;
L_ACC93:
    { uint16_t _ea = (uint16_t)(0x242U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
L_ACC98:
    cpu->si = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xACC7U, 0x00A2U); /* gpib_acc7_00a2 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_acc7_0051 @ ACC7:0051 (phys 0xACCC1, 81B, 35 insns)
 * @address ACC7:0051 (phys 0xACCC1, 81 bytes, 35 insns)
 * @ghidra void FUN_a000_ccc1(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), gpib_acc7_00a2(ACC7:00A2)
 */
uint16_t gpib_acc7_0051(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002CU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_ACCE4;
    { uint16_t _ea = (uint16_t)(0x246U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_ACCE9;
L_ACCE4:
    { uint16_t _ea = (uint16_t)(0x24AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
L_ACCE9:
    cpu->si = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xACC7U, 0x00A2U); /* gpib_acc7_00a2 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_acc7_00a2 @ ACC7:00A2 (phys 0xACD12, 80B, 32 insns)
 * @address ACC7:00A2 (phys 0xACD12, 80 bytes, 32 insns)
 * @ghidra void FUN_a000_cd12(undefined2 param_1,int *param_2,int param_3);
 * @calls common_memcpy_bytes(F7DE:0037)
 */
uint16_t gpib_acc7_00a2(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_ACD2A;
    cpu->si = (uint16_t)((uint16_t)0x0002U);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0268U));
    goto L_ACD32;
L_ACD2A:
    cpu->si = (uint16_t)((uint16_t)0x0003U);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x026CU));
L_ACD32:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->cs));
    b0_push(cpu, cpu->si);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF7DEU, 0x0037U); /* common_memcpy_bytes */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cpu->si);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->ax)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(b0_rd16(cpu->es, _ea)); cpu->ds = b0_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_acc7_00f2 @ ACC7:00F2 (phys 0xACD62, 184B, 50 insns)
 * @address ACC7:00F2 (phys 0xACD62, 184 bytes, 50 insns)
 * @ghidra void FUN_a000_cd62(undefined2 param_1,uint *param_2,undefined4 param_3);
 * @calls common_gpib_keyword_lookup(EC40:0000), gpib_acc7_00a2(ACC7:00A2)
 */
uint16_t gpib_acc7_00f2(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002EU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x003DU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_ACDC7;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x11BU))); return cpu->ax;
L_ACDC7:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_ACDE0;
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x24EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x250U)));
    goto L_ACDEE;
L_ACDE0:
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x252U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x254U)));
L_ACDEE:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xACC7U, 0x00A2U); /* gpib_acc7_00a2 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_acc7_01aa @ ACC7:01AA (phys 0xACE1A, 83B, 35 insns)
 * @address ACC7:01AA (phys 0xACE1A, 83 bytes, 35 insns)
 * @ghidra undefined2 FUN_a000_ce1a(undefined2 param_1,int *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_acc7_01aa(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_ACE21:
    cpu->di = (uint16_t)(cpu->si);
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x25AU)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_ACE50;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_ACE21;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_ACE69;
L_ACE50:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0044U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_ACE69:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_acc7_01fd @ ACC7:01FD (phys 0xACE6D, 64B, 29 insns)
 * @address ACC7:01FD (phys 0xACE6D, 64 bytes, 29 insns)
 * @ghidra void FUN_a000_ce6d(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), gpib_acc7_00a2(ACC7:00A2)
 */
uint16_t gpib_acc7_01fd(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x256U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xACC7U, 0x00A2U); /* gpib_acc7_00a2 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_acc7_0270 @ ACC7:0270 (phys 0xACEE0, 126B, 48 insns)
 * @address ACC7:0270 (phys 0xACEE0, 126 bytes, 48 insns)
 * @ghidra undefined2 FUN_a000_cee0(undefined2 param_1,undefined2 *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_acc7_0270(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x00F1U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_ACF07;
L_ACF02:
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_ACF5A;
L_ACF07:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x00F2U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_ACF02;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x00F3U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_ACF02;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x00F4U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_ACF5A:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_acc7_02ee @ ACC7:02EE (phys 0xACF5E, 108B, 47 insns)
 * @address ACC7:02EE (phys 0xACF5E, 108 bytes, 47 insns)
 * @ghidra void FUN_a000_cf5e(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_trampoline_b1_aae8_0009(EEB5:0000), far_ec40_00ab(EC40:00AB), gpib_ae0e_0a09(AE0E:0A09)
 */
uint16_t gpib_acc7_02ee(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001CU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    b0_far_call(cpu, 0xAE0EU, 0x0A09U); /* gpib_ae0e_0a09 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_acc7_035a @ ACC7:035A (phys 0xACFCA, 108B, 47 insns)
 * @address ACC7:035A (phys 0xACFCA, 108 bytes, 47 insns)
 * @ghidra void FUN_a000_cfca(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_trampoline_b1_aae8_0009(EEB5:0000), far_ec40_00ab(EC40:00AB), gpib_ae0e_0a09(AE0E:0A09)
 */
uint16_t gpib_acc7_035a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001CU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0029U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    b0_far_call(cpu, 0xAE0EU, 0x0A09U); /* gpib_ae0e_0a09 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x18U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_acc7_03d0 @ ACC7:03D0 (phys 0xAD040, 82B, 35 insns)
 * @address ACC7:03D0 (phys 0xAD040, 82 bytes, 35 insns)
 * @ghidra undefined2 FUN_a000_d040(undefined2 param_1,int *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_acc7_03d0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_AD047:
    cpu->di = (uint16_t)(cpu->si);
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x52U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_AD075;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AD047;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_AD08E;
L_AD075:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0008U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_AD08E:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ad2e_0000 @ AD2E:0000 (phys 0xAD2E0, 102B, 39 insns)
 * @address AD2E:0000 (phys 0xAD2E0, 102 bytes, 39 insns)
 * @ghidra undefined2 FUN_a000_d2e0(undefined2 param_1,undefined2 *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_ad2e_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x02FEU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->cs));
L_AD2F0:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0002U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_AD322;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x00D5U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AD2F0;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_AD340;
L_AD322:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x00D5U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)((uint16_t)0x0150U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_AD340:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ad2e_0066 @ AD2E:0066 (phys 0xAD346, 109B, 45 insns)
 * @address AD2E:0066 (phys 0xAD346, 109 bytes, 45 insns)
 * @ghidra void FUN_a000_d346(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), far_ec40_00ab(EC40:00AB), gpib_ac72_0274(AC72:0274), gpib_ad2e_00d3(AD2E:00D3)
 */
uint16_t gpib_ad2e_0066(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002EU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    b0_far_call(cpu, 0xAC72U, 0x0274U); /* gpib_ac72_0274 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x3AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xAD2EU, 0x00D3U); /* gpib_ad2e_00d3 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ad2e_00d3 @ AD2E:00D3 (phys 0xAD3B3, 308B, 121 insns)
 * @address AD2E:00D3 (phys 0xAD3B3, 308 bytes, 121 insns)
 * @ghidra void FUN_a000_d3b3(undefined2 param_1,undefined2 *param_2,int param_3);
 * @calls common_fpu_push_double(F9CA:0011), common_fpu_trunc_to_int(F9CA:0083), common_trampoline_b1_aae8_0009(EEB5:0000), far_eb96_026c(EB96:026C), far_f8be_006c(F8BE:006C)
 */
uint16_t gpib_ad2e_00d3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001AU));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0150U);
    if (!B0_ZF(cpu)) goto L_AD415;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)((uint16_t)0x0304U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->cs));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x12U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0150U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x12]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xF9CAU, 0x0083U); /* common_fpu_trunc_to_int */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0307U);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000EU));
    goto L_AD4D9;
L_AD415:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->si);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_AD438;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)((uint16_t)0x030DU));
    goto L_AD460;
L_AD438:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->si);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_AD45B;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)((uint16_t)0x0310U));
    goto L_AD460;
L_AD45B:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)((uint16_t)0x0313U));
L_AD460:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->cs));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->si);
    cpu->ax = (uint16_t)((uint16_t)0x0009U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x2FAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    b0_fpu_op(cpu, "fld qword ptr [bp - 0xa]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_fpu_op(cpu, "fld qword ptr [bp - 0xa]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    { uint16_t _ea = (uint16_t)(0x2FAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xEB96U, 0x026CU); /* far_eb96_026c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0316U);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0016U));
L_AD4D9:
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
 * @brief gpib_ad2e_0207 @ AD2E:0207 (phys 0xAD4E7, 68B, 28 insns)
 * @address AD2E:0207 (phys 0xAD4E7, 68 bytes, 28 insns)
 * @ghidra undefined2 FUN_a000_d4e7(undefined2 param_1,undefined2 *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_ad2e_0207(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x00D3U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AD50E;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_AD527;
L_AD50E:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x00D2U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_AD527:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ad2e_024b @ AD2E:024B (phys 0xAD52B, 175B, 70 insns)
 * @address AD2E:024B (phys 0xAD52B, 175 bytes, 70 insns)
 * @ghidra void FUN_a000_d52b(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_trampoline_b1_aae8_0009(EEB5:0000), far_ec40_00ab(EC40:00AB), gpib_ac72_0274(AC72:0274)
 */
uint16_t gpib_ad2e_024b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0020U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x00B6U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x1CU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x3AU));
    { uint16_t _ea = (uint16_t)(0x2FAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_AD583;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_AD588;
L_AD583:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0xFFFFU));
L_AD588:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)), (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_AD5A4;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)));
    b0_far_call(cpu, 0xAC72U, 0x0274U); /* gpib_ac72_0274 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    goto L_AD5AD;
L_AD5A4:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x00CDU);
L_AD5AD:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x1CU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ad2e_0320 @ AD2E:0320 (phys 0xAD600, 97B, 38 insns)
 * @address AD2E:0320 (phys 0xAD600, 97 bytes, 38 insns)
 * @ghidra undefined2 FUN_a000_d600(undefined2 param_1,undefined2 *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_ad2e_0320(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0019U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AD627;
L_AD622:
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_AD65D;
L_AD627:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0018U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_AD622;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x001AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_AD65D:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ad67_0000 @ AD67:0000 (phys 0xAD670, 110B, 48 insns)
 * @address AD67:0000 (phys 0xAD670, 110 bytes, 48 insns)
 * @ghidra void FUN_a000_d670(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_trampoline_b1_aae8_0009(EEB5:0000), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_ad67_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001AU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_AD6A8;
    cpu->si = (uint16_t)((uint16_t)0x015FU);
    goto L_AD6AB;
L_AD6A8:
    cpu->si = (uint16_t)((uint16_t)0x00ADU);
L_AD6AB:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ad67_006e @ AD67:006E (phys 0xAD6DE, 82B, 33 insns)
 * @address AD67:006E (phys 0xAD6DE, 82 bytes, 33 insns)
 * @ghidra void FUN_a000_d6de(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t gpib_ad67_006e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0003U);
    if (!B0_ZF(cpu)) goto L_AD70E;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0760U));
    goto L_AD713;
L_AD70E:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0763U));
L_AD713:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->cs));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ad67_00c0 @ AD67:00C0 (phys 0xAD730, 119B, 51 insns)
 * @address AD67:00C0 (phys 0xAD730, 119 bytes, 51 insns)
 * @ghidra void FUN_a000_d730(undefined2 param_1,undefined4 param_2,undefined2 param_3,undefined2 param_4);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000), gpib_ad67_0620(AD67:0620)
 */
uint16_t gpib_ad67_00c0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    b0_far_call(cpu, 0xAD67U, 0x0620U); /* gpib_ad67_0620 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AD769;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_AD773;
L_AD769:
    b0_fpu_op(cpu, "fld qword ptr cs:[0x742]");
    b0_fpu_op(cpu, "fstp dword ptr [bp - 0x18]");
L_AD773:
    b0_fpu_op(cpu, "fld dword ptr [bp - 0x18]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0767U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ad67_0137 @ AD67:0137 (phys 0xAD7A7, 116B, 50 insns)
 * @address AD67:0137 (phys 0xAD7A7, 116 bytes, 50 insns)
 * @ghidra void FUN_a000_d7a7(undefined2 param_1,undefined4 param_2,undefined2 param_3,undefined2 param_4);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000), gpib_ad67_0620(AD67:0620)
 */
uint16_t gpib_ad67_0137(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    b0_far_call(cpu, 0xAD67U, 0x0620U); /* gpib_ad67_0620 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AD7DD;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_AD7E7;
L_AD7DD:
    b0_fpu_op(cpu, "fild word ptr cs:[0x74a]");
    b0_fpu_op(cpu, "fstp dword ptr [bp - 0x18]");
L_AD7E7:
    b0_fpu_op(cpu, "fld dword ptr [bp - 0x18]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x076BU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ad67_01ab @ AD67:01AB (phys 0xAD81B, 123B, 53 insns)
 * @address AD67:01AB (phys 0xAD81B, 123 bytes, 53 insns)
 * @ghidra void FUN_a000_d81b(undefined2 param_1,undefined4 param_2);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000), gpib_ad67_0620(AD67:0620)
 */
uint16_t gpib_ad67_01ab(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001EU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    b0_far_call(cpu, 0xAD67U, 0x0620U); /* gpib_ad67_0620 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AD858;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1EU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)((uint16_t)0x0024U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_fpu_op(cpu, "fild word ptr [bp - 0x1e]");
    goto L_AD85E;
L_AD858:
    b0_fpu_op(cpu, "fld qword ptr cs:[0x742]");
L_AD85E:
    b0_fpu_op(cpu, "fstp qword ptr [bp - 8]");
    b0_fpu_op(cpu, "fld qword ptr [bp - 8]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x076FU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1CU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ad67_0226 @ AD67:0226 (phys 0xAD896, 119B, 51 insns)
 * @address AD67:0226 (phys 0xAD896, 119 bytes, 51 insns)
 * @ghidra void FUN_a000_d896(undefined2 param_1,undefined4 param_2,undefined2 param_3,undefined2 param_4);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000), gpib_ad67_0620(AD67:0620)
 */
uint16_t gpib_ad67_0226(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    b0_far_call(cpu, 0xAD67U, 0x0620U); /* gpib_ad67_0620 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AD8CF;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_AD8D9;
L_AD8CF:
    b0_fpu_op(cpu, "fild word ptr cs:[0x74a]");
    b0_fpu_op(cpu, "fstp dword ptr [bp - 0x18]");
L_AD8D9:
    b0_fpu_op(cpu, "fld dword ptr [bp - 0x18]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0773U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ad67_029d @ AD67:029D (phys 0xAD90D, 266B, 107 insns)
 * @address AD67:029D (phys 0xAD90D, 266 bytes, 107 insns)
 * @ghidra void FUN_a000_d90d(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_trampoline_b1_aae8_0009(EEB5:0000), far_ec40_00ab(EC40:00AB), far_f8be_006c(F8BE:006C)
 */
uint16_t gpib_ad67_029d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0016U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_AD91C:
    { uint16_t _ea = (uint16_t)(0x74CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, cpu->si, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_AD928;
    goto L_AD9C4;
L_AD928:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->si);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_AD9C0;
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->dx));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_AD966;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x15U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2CU));
L_AD966:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x0152U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x12U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0777U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di - 0x1U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x15U), (uint8_t)(B0_AL(cpu)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_ADA11;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
L_AD9C0:
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_AD91C;
L_AD9C4:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_AD9F4;
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x0066U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x12U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    goto L_AD9FE;
L_AD9F4:
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x15U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint8_t)(B0_AL(cpu)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xDU), (uint8_t)((uint8_t)0x00U));
L_AD9FE:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_ADA11:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ad67_03a7 @ AD67:03A7 (phys 0xADA17, 101B, 45 insns)
 * @address AD67:03A7 (phys 0xADA17, 101 bytes, 45 insns)
 * @ghidra void FUN_a000_da17(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t gpib_ad67_03a7(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0042U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_ADA26:
    { uint16_t _ea = (uint16_t)(0x74CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, cpu->si, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_ADA4E;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->si);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_ADA4B;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
L_ADA4B:
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_ADA26;
L_ADA4E:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x077BU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ad67_040c @ AD67:040C (phys 0xADA7C, 68B, 28 insns)
 * @address AD67:040C (phys 0xADA7C, 68 bytes, 28 insns)
 * @ghidra undefined2 FUN_a000_da7c(undefined2 param_1,undefined2 *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_ad67_040c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x000CU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_ADAA3;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_ADABC;
L_ADAA3:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x000BU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_ADABC:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ad67_0450 @ AD67:0450 (phys 0xADAC0, 157B, 63 insns)
 * @address AD67:0450 (phys 0xADAC0, 157 bytes, 63 insns)
 * @ghidra void FUN_a000_dac0(undefined2 param_1,undefined4 param_2);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_trampoline_b1_aae8_0009(EEB5:0000), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_ad67_0450(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x0170U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x14U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x3AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_ADB23;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_ADB23;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)((uint16_t)0x008EU));
    goto L_ADB28;
L_ADB23:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)((uint16_t)0x0076U));
L_ADB28:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x14U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ad67_04ed @ AD67:04ED (phys 0xADB5D, 83B, 35 insns)
 * @address AD67:04ED (phys 0xADB5D, 83 bytes, 35 insns)
 * @ghidra undefined2 FUN_a000_db5d(undefined2 param_1,int *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_ad67_04ed(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_ADB64:
    cpu->di = (uint16_t)(cpu->si);
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x750U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_ADB93;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_ADB64;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_ADBAC;
L_ADB93:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0013U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_ADBAC:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ad67_0540 @ AD67:0540 (phys 0xADBB0, 105B, 44 insns)
 * @address AD67:0540 (phys 0xADBB0, 105 bytes, 44 insns)
 * @ghidra void FUN_a000_dbb0(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_trampoline_b1_aae8_0009(EEB5:0000), gpib_acc7_00a2(ACC7:00A2)
 */
uint16_t gpib_ad67_0540(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001AU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)((uint16_t)0x0015U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_ADBEB;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
    goto L_ADBF0;
L_ADBEB:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0001U));
L_ADBF0:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xACC7U, 0x00A2U); /* gpib_acc7_00a2 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ad67_05a9 @ AD67:05A9 (phys 0xADC19, 119B, 51 insns)
 * @address AD67:05A9 (phys 0xADC19, 119 bytes, 51 insns)
 * @ghidra void FUN_a000_dc19(undefined2 param_1,undefined4 param_2,undefined2 param_3,undefined2 param_4);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000), gpib_ad67_0620(AD67:0620)
 */
uint16_t gpib_ad67_05a9(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    b0_far_call(cpu, 0xAD67U, 0x0620U); /* gpib_ad67_0620 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_ADC52;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU)));
    cpu->ax = (uint16_t)((uint16_t)0x001EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_ADC5C;
L_ADC52:
    b0_fpu_op(cpu, "fld qword ptr cs:[0x742]");
    b0_fpu_op(cpu, "fstp dword ptr [bp - 0x18]");
L_ADC5C:
    b0_fpu_op(cpu, "fld dword ptr [bp - 0x18]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x077FU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ad67_0620 @ AD67:0620 (phys 0xADC90, 193B, 19 insns)
 * @address AD67:0620 (phys 0xADC90, 193 bytes, 19 insns)
 * @ghidra int FUN_a000_dc90(undefined2 param_1,undefined4 param_2);
 */
uint16_t gpib_ad67_0620(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x000EU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_ADCA6;
    goto L_ADD48;
L_ADCA6:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x63FU))); return cpu->ax;
L_ADD48:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ad67_06e1 @ AD67:06E1 (phys 0xADD51, 97B, 44 insns)
 * @address AD67:06E1 (phys 0xADD51, 97 bytes, 44 insns)
 * @ghidra void FUN_a000_dd51(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t gpib_ad67_06e1(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_ADD60:
    (void)b0_sub16(cpu, cpu->si, (uint16_t)0x0008U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_ADD84;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->si);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_ADD81;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
L_ADD81:
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_ADD60;
L_ADD84:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0783U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ad67_0790 @ AD67:0790 (phys 0xADE00, 82B, 35 insns)
 * @address AD67:0790 (phys 0xADE00, 82 bytes, 35 insns)
 * @ghidra undefined2 FUN_a000_de00(undefined2 param_1,int *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_ad67_0790(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_ADE07:
    cpu->di = (uint16_t)(cpu->si);
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x228U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_ADE35;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_ADE07;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_ADE4E;
L_ADE35:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x003BU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_ADE4E:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ad67_07e2 @ AD67:07E2 (phys 0xADE52, 342B, 51 insns)
 * @address AD67:07E2 (phys 0xADE52, 342 bytes, 51 insns)
 * @ghidra void FUN_a000_de52(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_trampoline_b1_aae8_0009(EEB5:0000), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_ad67_07e2(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0020U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x012CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x18U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x3AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0022U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_ADEA5;
    goto L_ADF8F;
L_ADEA5:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xAEU))); return cpu->ax;
L_ADF8F:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ad67_0938 @ AD67:0938 (phys 0xADFA8, 123B, 51 insns)
 * @address AD67:0938 (phys 0xADFA8, 123 bytes, 51 insns)
 * @ghidra void FUN_a000_dfa8(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_ad67_0938(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001AU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x0134U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x18U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x3AU));
    { uint16_t _ea = (uint16_t)(0x224U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_ADFEA;
    cpu->ax = (uint16_t)((uint16_t)0x0157U);
    goto L_ADFED;
L_ADFEA:
    cpu->ax = (uint16_t)((uint16_t)0x00CFU);
L_ADFED:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x18U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ad67_09e0 @ AD67:09E0 (phys 0xAE050, 64B, 29 insns)
 * @address AD67:09E0 (phys 0xAE050, 64 bytes, 29 insns)
 * @ghidra void FUN_a000_e050(void);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000)
 */
uint16_t gpib_ad67_09e0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0014U));
    { uint16_t _ea = (uint16_t)(0x7AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fld dword ptr [di]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0082U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ad67_0a20 @ AD67:0A20 (phys 0xAE090, 58B, 27 insns)
 * @address AD67:0A20 (phys 0xAE090, 58 bytes, 27 insns)
 * @ghidra void FUN_a000_e090(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000)
 */
uint16_t gpib_ad67_0a20(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0014U));
    { uint16_t _ea = (uint16_t)(0x7EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0086U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ae0e_0000 @ AE0E:0000 (phys 0xAE0E0, 149B, 46 insns)
 * @address AE0E:0000 (phys 0xAE0E0, 149 bytes, 46 insns)
 * @ghidra char * FUN_a000_e0e0(undefined2 param_1,uint *param_2);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_ae0e_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_AE0E7:
    cpu->di = (uint16_t)(cpu->si);
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xBEAU)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_AE158;
    { uint16_t _ea = (uint16_t)(0xBBCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_AE13B;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x00DEU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000FU);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_AE13B;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x3BU))); return cpu->ax;
L_AE13B:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AE0E7;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_AE171;
L_AE158:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x00E9U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_AE171:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ae0e_0095 @ AE0E:0095 (phys 0xAE175, 115B, 46 insns)
 * @address AE0E:0095 (phys 0xAE175, 115 bytes, 46 insns)
 * @ghidra void FUN_a000_e175(undefined2 param_1,undefined4 param_2);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_ae0e_0095(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001AU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0xBC0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_AE19B;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0152U));
    goto L_AE1A0;
L_AE19B:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0138U));
L_AE1A0:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0C1AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)));
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ae0e_0108 @ AE0E:0108 (phys 0xAE1E8, 103B, 43 insns)
 * @address AE0E:0108 (phys 0xAE1E8, 103 bytes, 43 insns)
 * @ghidra void FUN_a000_e1e8(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), far_ec40_00ab(EC40:00AB)
 */
uint16_t gpib_ae0e_0108(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0xBC4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_AE20A;
    cpu->si = (uint16_t)((uint16_t)0x00CDU);
    goto L_AE21C;
L_AE20A:
    { uint16_t _ea = (uint16_t)(0xBC0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_AE219;
    cpu->si = (uint16_t)((uint16_t)0x002CU);
    goto L_AE21C;
L_AE219:
    cpu->si = (uint16_t)((uint16_t)0x00D3U);
L_AE21C:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x18U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ae0e_016f @ AE0E:016F (phys 0xAE24F, 34B, 16 insns)
 * @address AE0E:016F (phys 0xAE24F, 34 bytes, 16 insns)
 * @ghidra void FUN_a000_e24f(undefined2 param_1,undefined2 *param_2);
 * @calls gpib_send_id_query(A86B:0000)
 */
uint16_t gpib_ae0e_016f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x00CAU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xA86BU, 0x0000U); /* gpib_send_id_query */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ae0e_0191 @ AE0E:0191 (phys 0xAE271, 172B, 73 insns)
 * @address AE0E:0191 (phys 0xAE271, 172 bytes, 73 insns)
 * @ghidra void FUN_a000_e271(undefined2 param_1,undefined4 param_2);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000), far_e93e_018d(E93E:018D)
 */
uint16_t gpib_ae0e_0191(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    { uint16_t _ea = (uint16_t)(0xBC0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_AE297;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    goto L_AE2E6;
L_AE297:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_AE2B9;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_AE2B9;
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE93EU, 0x018DU); /* far_e93e_018d */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    goto L_AE2EF;
L_AE2B9:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001FU);
L_AE2E6:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_AE2EF:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0C1EU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ae0e_023d @ AE0E:023D (phys 0xAE31D, 60B, 24 insns)
 * @address AE0E:023D (phys 0xAE31D, 60 bytes, 24 insns)
 * @ghidra void FUN_a000_e31d(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), gpib_query_channel_slot(AE0E:09B8)
 */
uint16_t gpib_ae0e_023d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    b0_far_call(cpu, 0xAE0EU, 0x09B8U); /* gpib_query_channel_slot */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xC10U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0xC0EU)));
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ae0e_0279 @ AE0E:0279 (phys 0xAE359, 253B, 98 insns)
 * @address AE0E:0279 (phys 0xAE359, 253 bytes, 98 insns)
 * @ghidra void FUN_a000_e359(undefined2 param_1,undefined4 param_2);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000), far_eeb5_0512(EEB5:0512), gpib_query_channel_slot(AE0E:09B8)
 */
uint16_t gpib_ae0e_0279(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0020U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0xBC0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_AE38D;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1EU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x000FU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
L_AE382:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_AE407;
L_AE38D:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_AE3C5;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001FU);
    goto L_AE382;
L_AE3C5:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    b0_far_call(cpu, 0xAE0EU, 0x09B8U); /* gpib_query_channel_slot */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_AE3E5;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x0000U));
    b0_fpu_op(cpu, "fld qword ptr cs:[0xbc8]");
    goto L_AE403;
L_AE3E5:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_mul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xBD4U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xBD0U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xBD2U)));
    b0_fpu_op(cpu, "fld qword ptr [di + 0x3a]");
L_AE403:
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x1e]");
L_AE407:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_AE422;
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x1e]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xEEB5U, 0x0512U); /* far_eeb5_0512 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x1e]");
L_AE422:
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x1e]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0C2AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ae0e_0376 @ AE0E:0376 (phys 0xAE456, 127B, 54 insns)
 * @address AE0E:0376 (phys 0xAE456, 127 bytes, 54 insns)
 * @ghidra void FUN_a000_e456(undefined2 param_1,undefined4 param_2,undefined2 param_3,undefined2 param_4);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000), gpib_query_channel_slot(AE0E:09B8)
 */
uint16_t gpib_ae0e_0376(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    b0_far_call(cpu, 0xAE0EU, 0x09B8U); /* gpib_query_channel_slot */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_AE482;
    b0_fpu_op(cpu, "fld qword ptr cs:[0xbd6]");
    b0_fpu_op(cpu, "fdiv qword ptr cs:[0xbde]");
    b0_fpu_op(cpu, "fstp dword ptr [bp - 0x18]");
    goto L_AE4A1;
L_AE482:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0018U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_AE4A1:
    b0_fpu_op(cpu, "fld dword ptr [bp - 0x18]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0C2EU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ae0e_03f5 @ AE0E:03F5 (phys 0xAE4D5, 223B, 91 insns)
 * @address AE0E:03F5 (phys 0xAE4D5, 223 bytes, 91 insns)
 * @ghidra void FUN_a000_e4d5(undefined2 param_1,int *param_2);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_trampoline_b1_aae8_0009(EEB5:0000), far_ec40_00ab(EC40:00AB), gpib_ae0e_0a09(AE0E:0A09)
 */
uint16_t gpib_ae0e_03f5(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001CU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0084U);
    if (!B0_ZF(cpu)) goto L_AE4F5;
    { uint16_t _ea = (uint16_t)(0xBE6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xAU), (uint16_t)(cpu->ax));
L_AE4F5:
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0xBC0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_AE546;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    b0_far_call(cpu, 0xAE0EU, 0x0A09U); /* gpib_ae0e_0a09 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0057U);
    if (B0_ZF(cpu)) goto L_AE573;
L_AE535:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    goto L_AE56A;
L_AE546:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_AE535;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_AE535;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x002DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
L_AE56A:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_AE573:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    b0_far_call(cpu, 0xAE0EU, 0x0A09U); /* gpib_ae0e_0a09 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ae0e_04d4 @ AE0E:04D4 (phys 0xAE5B4, 348B, 135 insns)
 * @address AE0E:04D4 (phys 0xAE5B4, 348 bytes, 135 insns)
 * @ghidra void FUN_a000_e5b4(undefined2 param_1,undefined4 param_2);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000), far_eeb5_0512(EEB5:0512), far_eeb5_072c(EEB5:072C), gpib_query_channel_slot(AE0E:09B8)
 */
uint16_t gpib_ae0e_04d4(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002AU));
    { uint16_t _ea = (uint16_t)(0xBC0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_AE5E4;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_AE6B4;
L_AE5E4:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_AE648;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_AE648;
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_mul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xBD4U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0xBD0U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xBD2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x18U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fld qword ptr [di + 0x42]");
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x20]");
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    b0_far_call(cpu, 0xAE0EU, 0x09B8U); /* gpib_query_channel_slot */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AE62D;
    goto L_AE6B4;
L_AE62D:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x18U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2AU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_AE6B4;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x18U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fild word ptr [di + 0x2c]");
    b0_fpu_op(cpu, "fmul qword ptr es:[si + 0x3a]");
    b0_fpu_op(cpu, "fadd qword ptr [bp - 0x20]");
    goto L_AE6B0;
L_AE648:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_AE67E;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2AU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001FU);
    goto L_AE693;
L_AE67E:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2AU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0021U);
L_AE693:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x2a]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)));
    b0_far_call(cpu, 0xEEB5U, 0x072CU); /* far_eeb5_072c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_AE6B0:
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x20]");
L_AE6B4:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    b0_far_call(cpu, 0xAE0EU, 0x09B8U); /* gpib_query_channel_slot */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (B0_ZF(cpu)) goto L_AE6DC;
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x20]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xEEB5U, 0x0512U); /* far_eeb5_0512 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_fpu_op(cpu, "fstp qword ptr [bp - 0x20]");
L_AE6DC:
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x20]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0C32U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ae0e_0630 @ AE0E:0630 (phys 0xAE710, 220B, 90 insns)
 * @address AE0E:0630 (phys 0xAE710, 220 bytes, 90 insns)
 * @ghidra void FUN_a000_e710(undefined2 param_1,int *param_2,undefined4 param_3);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_trampoline_b1_aae8_0009(EEB5:0000), far_ec40_00ab(EC40:00AB), gpib_ae0e_0a09(AE0E:0A09)
 */
uint16_t gpib_ae0e_0630(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0085U);
    if (!B0_ZF(cpu)) goto L_AE730;
    { uint16_t _ea = (uint16_t)(0xBE6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xAU), (uint16_t)(cpu->ax));
L_AE730:
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0xBC0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_AE781;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x000BU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    b0_far_call(cpu, 0xAE0EU, 0x0A09U); /* gpib_ae0e_0a09 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0057U);
    if (B0_ZF(cpu)) goto L_AE7AE;
L_AE770:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0029U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    goto L_AE7A5;
L_AE781:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_AE770;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_AE770;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001CU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
L_AE7A5:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_AE7AE:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    b0_far_call(cpu, 0xAE0EU, 0x0A09U); /* gpib_ae0e_0a09 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x18U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ae0e_070c @ AE0E:070C (phys 0xAE7EC, 355B, 137 insns)
 * @address AE0E:070C (phys 0xAE7EC, 355 bytes, 137 insns)
 * @ghidra void FUN_a000_e7ec(undefined2 param_1,undefined4 param_2,undefined2 param_3,undefined2 param_4);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000), far_eeb5_05d8(EEB5:05D8), far_eeb5_061c(EEB5:061C), far_eeb5_0770(EEB5:0770), far_eeb5_07b2(EEB5:07B2), far_fad2_00d3(FAD2:00D3), gpib_ae0e_0a09(AE0E:0A09)
 */
uint16_t gpib_ae0e_070c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x00D6U));
    { uint16_t _ea = (uint16_t)(0xBC0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_AE861;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xD2U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x000BU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xD2U)));
    b0_far_call(cpu, 0xAE0EU, 0x0A09U); /* gpib_ae0e_0a09 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0057U);
    if (!B0_ZF(cpu)) goto L_AE84A;
    goto L_AE91B;
L_AE84A:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    b0_fpu_op(cpu, "fld dword ptr [bp - 0x18]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xEEB5U, 0x061CU); /* far_eeb5_061c */
    goto L_AE914;
L_AE861:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_AE890;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_AE890;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_AE8E6;
L_AE890:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCEU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0770U); /* far_eeb5_0770 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCEU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x07B2U); /* far_eeb5_07b2 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xD0U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xD6U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xD0U)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001DU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_fpu_op(cpu, "fld dword ptr [bp - 0xd6]");
    b0_fpu_op(cpu, "fdiv qword ptr cs:[0xbde]");
    b0_fpu_op(cpu, "fstp dword ptr [bp - 0x18]");
L_AE8E6:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xFAD2U, 0x00D3U); /* far_fad2_00d3 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AE91B;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ax);
    b0_fpu_op(cpu, "fld dword ptr [bp - 0x18]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xEEB5U, 0x05D8U); /* far_eeb5_05d8 */
L_AE914:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_fpu_op(cpu, "fstp dword ptr [bp - 0x18]");
L_AE91B:
    b0_fpu_op(cpu, "fld dword ptr [bp - 0x18]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0C36U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ae0e_086f @ AE0E:086F (phys 0xAE94F, 329B, 128 insns)
 * @address AE0E:086F (phys 0xAE94F, 329 bytes, 128 insns)
 * @ghidra void FUN_a000_e94f(undefined2 param_1,undefined4 param_2,undefined2 param_3,undefined2 param_4);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000), far_eeb5_06a4(EEB5:06A4), far_eeb5_06e8(EEB5:06E8), far_eeb5_0770(EEB5:0770), far_eeb5_07b2(EEB5:07B2), far_fad2_00d3(FAD2:00D3), gpib_ae0e_0a09(AE0E:0A09)
 */
uint16_t gpib_ae0e_086f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x00D2U));
    { uint16_t _ea = (uint16_t)(0xBC0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_AE9C4;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xD2U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x000BU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xD2U)));
    b0_far_call(cpu, 0xAE0EU, 0x0A09U); /* gpib_ae0e_0a09 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0057U);
    if (!B0_ZF(cpu)) goto L_AE9AD;
    goto L_AEA64;
L_AE9AD:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    b0_fpu_op(cpu, "fld dword ptr [bp - 0x18]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xEEB5U, 0x06E8U); /* far_eeb5_06e8 */
    goto L_AEA5D;
L_AE9C4:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_AE9EA;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_AE9EA;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    goto L_AEA26;
L_AE9EA:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCEU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0770U); /* far_eeb5_0770 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCEU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x07B2U); /* far_eeb5_07b2 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xD0U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xD0U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001DU);
L_AEA26:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xFAD2U, 0x00D3U); /* far_fad2_00d3 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AEA64;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ax);
    b0_fpu_op(cpu, "fld dword ptr [bp - 0x18]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_far_call(cpu, 0xEEB5U, 0x06A4U); /* far_eeb5_06a4 */
L_AEA5D:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_fpu_op(cpu, "fstp dword ptr [bp - 0x18]");
L_AEA64:
    b0_fpu_op(cpu, "fld dword ptr [bp - 0x18]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0C3AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ae0e_0a09 @ AE0E:0A09 (phys 0xAEAE9, 107B, 29 insns)
 * @address AE0E:0A09 (phys 0xAEAE9, 107 bytes, 29 insns)
 * @ghidra int * FUN_a000_eae9(void);
 * @calls common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t gpib_ae0e_0a09(b0_cpu_t *cpu)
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
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0015U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0007U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_AEB49;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xA3BU))); return cpu->ax;
L_AEB49:
    cpu->si = (uint16_t)((uint16_t)0x0057U);
    cpu->ax = (uint16_t)(cpu->si);
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ae0e_0a74 @ AE0E:0A74 (phys 0xAEB54, 84B, 24 insns)
 * @address AE0E:0A74 (phys 0xAEB54, 84 bytes, 24 insns)
 * @ghidra void FUN_a000_eb54(undefined2 param_1,int *param_2);
 * @calls common_gpib_keyword_lookup(EC40:0000)
 */
uint16_t gpib_ae0e_0a74(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x00DEU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_AEB8E;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xA92U))); return cpu->ax;
L_AEB8E:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ae0e_0ac8 @ AE0E:0AC8 (phys 0xAEBA8, 122B, 53 insns)
 * @address AE0E:0AC8 (phys 0xAEBA8, 122 bytes, 53 insns)
 * @ghidra void FUN_a000_eba8(undefined2 param_1,undefined4 param_2);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t gpib_ae0e_0ac8(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x00CEU));
    { uint16_t _ea = (uint16_t)(0xBC0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_AEBCF;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    goto L_AEBE5;
L_AEBCF:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x002CU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
L_AEBE5:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_fpu_op(cpu, "fld dword ptr [bp - 0x18]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0C46U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ae0e_0b42 @ AE0E:0B42 (phys 0xAEC22, 122B, 53 insns)
 * @address AE0E:0B42 (phys 0xAEC22, 122 bytes, 53 insns)
 * @ghidra void FUN_a000_ec22(undefined2 param_1,undefined4 param_2);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t gpib_ae0e_0b42(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x00CEU));
    { uint16_t _ea = (uint16_t)(0xBC0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_AEC49;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x0013U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    goto L_AEC5F;
L_AEC49:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x002AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
L_AEC5F:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_fpu_op(cpu, "fld dword ptr [bp - 0x18]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0C4AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ae0e_0c50 @ AE0E:0C50 (phys 0xAED30, 94B, 39 insns)
 * @address AE0E:0C50 (phys 0xAED30, 94 bytes, 39 insns)
 * @ghidra undefined2 FUN_a000_ed30(undefined2 param_1,undefined2 *param_2,undefined2 param_3,undefined2 param_4);
 * @calls far_ec40_011e(EC40:011E), gpib_ab77_0000(AB77:0000)
 */
uint16_t gpib_ae0e_0c50(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_AED37:
    cpu->di = (uint16_t)(cpu->si);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x2C8U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_AED71;
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x2C8U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xEC40U, 0x011EU); /* far_ec40_011e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_AED6E;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_AED8A;
L_AED6E:
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_AED37;
L_AED71:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x007FU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0xAB77U, 0x0000U); /* gpib_ab77_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_AED8A:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ae0e_0cae @ AE0E:0CAE (phys 0xAED8E, 188B, 69 insns)
 * @address AE0E:0CAE (phys 0xAED8E, 188 bytes, 69 insns)
 * @ghidra int FUN_a000_ed8e(undefined2 param_1,uint *param_2,undefined4 param_3);
 * @calls common_fpu_push_double(F9CA:0011), common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t gpib_ae0e_0cae(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002AU));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0018U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0021U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0021U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0003U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_AEE07;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xC3U))); return cpu->ax;
L_AEE07:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)((uint16_t)0x02E4U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)(cpu->cs));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)));
    b0_fpu_op(cpu, "fld qword ptr [bp - 0x20]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x02E7U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0014U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ae0e_0d6a @ AE0E:0D6A (phys 0xAEE4A, 129B, 57 insns)
 * @address AE0E:0D6A (phys 0xAEE4A, 129 bytes, 57 insns)
 * @ghidra void FUN_a000_ee4a(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_sprintf_a(F8BE:0000), common_trampoline_b1_aae8_0009(EEB5:0000)
 */
uint16_t gpib_ae0e_0d6a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_AEE59:
    { uint16_t _ea = (uint16_t)(0x2C4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, cpu->si, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_AEE9D;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->si);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->si);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_AEE9A;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_AEE9A;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
L_AEE9A:
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_AEE59;
L_AEE9D:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x02EEU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief gpib_ae0e_0deb @ AE0E:0DEB (phys 0xAEECB, 297B, 120 insns)
 * @address AE0E:0DEB (phys 0xAEECB, 297 bytes, 120 insns)
 * @ghidra void FUN_a000_eecb(void);
 * @calls common_gpib_keyword_lookup(EC40:0000), common_trampoline_b1_aae8_0009(EEB5:0000), far_ec40_00ab(EC40:00AB), far_f8be_006c(F8BE:006C)
 */
uint16_t gpib_ae0e_0deb(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, cpu->si));
L_AEEDA:
    { uint16_t _ea = (uint16_t)(0x2C4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, cpu->si, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_AEEE6;
    goto L_AEFA1;
L_AEEE6:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->si);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->si);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEEB5U, 0x0000U); /* common_trampoline_b1_aae8_0009 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_AEF18;
    goto L_AEF9D;
L_AEF18:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_AEF9D;
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_AEF43;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x14U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x17U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2CU));
L_AEF43:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x0175U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x02F2U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    b0_far_call(cpu, 0xF8BEU, 0x006CU); /* far_f8be_006c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x14U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di - 0x1U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x17U), (uint8_t)(B0_AL(cpu)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_AEFEE;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
L_AEF9D:
    cpu->si = (uint16_t)(b0_inc16(cpu, cpu->si));
    goto L_AEEDA;
L_AEFA1:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_AEFD1;
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)((uint16_t)0x0066U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x00ABU); /* far_ec40_00ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x14U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    goto L_AEFDB;
L_AEFD1:
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x17U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint8_t)(B0_AL(cpu)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xFU), (uint8_t)((uint8_t)0x00U));
L_AEFDB:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEC40U, 0x0000U); /* common_gpib_keyword_lookup */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_AEFEE:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}
