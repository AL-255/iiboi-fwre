/**
 * @file ext_diagnostics_dss_dtex.c
 * @brief Tektronix 11801 Executive Processor (EXP Bank 0) — Extended Diagnostics Subsystem (DSS, DFW, DSTM, DTEX, DMM & 80287 Helper).
 *
 * Complete C99 reconstruction of all remaining Extended Diagnostics functions
 * in ROM 0x80060..0x82B4F, 0x8D200..0x8D85F, and 0x90F60..0x9B1FF (U240/U230).
 * Complements ext_diagnostics.c.
 *
 * Functions reconstructed in this module: 177
 */

#include "bank0_internal.h"

/**
 * @brief dss_800d_0000 @ 800D:0000 (phys 0x800D0, 92B, 34 insns)
 * @address 800D:0000 (phys 0x800D0, 92 bytes, 34 insns)
 * @ghidra void FUN_8000_00d0(void);
 * @calls dss_81a8_0000(81A8:0000)
 */
uint16_t dss_800d_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x5CU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x5EU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_800E8:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x5CU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x5EU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x07B0U));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_80126;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x81A8U, 0x0000U); /* dss_81a8_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_80118;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x0001U));
    goto L_80120;
L_80118:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x0000U));
L_80120:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0010U)));
    goto L_800E8;
L_80126:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dss_802a_0000 @ 802A:0000 (phys 0x802A0, 836B, 23 insns)
 * @address 802A:0000 (phys 0x802A0, 836 bytes, 23 insns)
 * @ghidra void FUN_8000_02a0(undefined2 param_1,byte *param_2);
 */
uint16_t dss_802a_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    cpu->bx = (uint16_t)((uint16_t)0x0026U);
    cpu->cx = (uint16_t)((uint16_t)0x0007U);
L_802B8:
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    if ((--cpu->cx, cpu->cx != 0U && !B0_ZF(cpu))) goto L_802B8;
    if (B0_ZF(cpu)) goto L_802C4;
    goto L_805DE;
L_802C4:
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xEU))); return cpu->ax;
L_805DE:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief VRTX Task 3 (prio 80, Bank 0, FPU): Extended Diagnostics executive
 * @address 8061:0000 (phys 0x80610, 758 bytes, 239 insns)
 * @ghidra void FUN_8000_0610(void);
 * @calls DSS_nonexpdb(8013:0000), DSS_sendall(8150:0000), common_beeper_alert(E065:0000), common_io_in8_u16ptr(E080:0000), common_kernel_start_vrtx(EFEB:0280), common_post_display_led(E071:0000), common_str_copy(F98B:00A0), common_str_len(F98B:00E6), common_vrtx_delay_ms(EFEB:069E), common_vrtx_qwait(EFEB:07A1), ... (+11 more)
 */
uint16_t task03_ext_diagnostics(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0014U));
    { uint16_t _ea = (uint16_t)(0x2F6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(0x2FAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xEFEBU, 0x07A1U); /* common_vrtx_qwait */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x2FEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_8063D;
    b0_far_call(cpu, 0xEFEBU, 0x078CU); /* common_vrtx_tdelete_self */
L_8063D:
    b0_far_call(cpu, 0x8326U, 0x0000U); /* post_hw_8326_0000 */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3900U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x302U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_far_call(cpu, 0x9737U, 0x0563U); /* dmm_9737_0563 */
    { uint16_t _ea = (uint16_t)(0x306U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_806D2;
    b0_far_call(cpu, 0x8188U, 0x0000U); /* dss_8188_0000 */
    { uint16_t _ea = (uint16_t)(0x30AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x4EU);
    if (B0_ZF(cpu)) goto L_806C8;
    { uint16_t _ea = (uint16_t)(0x30EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x4EU);
    if (B0_ZF(cpu)) goto L_806C8;
    { uint16_t _ea = (uint16_t)(0x312U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x4EU);
    if (!B0_ZF(cpu)) goto L_806D2;
    { uint16_t _ea = (uint16_t)(0x316U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x4EU);
    if (!B0_ZF(cpu)) goto L_806D2;
    { uint16_t _ea = (uint16_t)(0x31AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x4EU);
    if (!B0_ZF(cpu)) goto L_806D2;
    { uint16_t _ea = (uint16_t)(0x31EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x4EU);
    if (!B0_ZF(cpu)) goto L_806D2;
    { uint16_t _ea = (uint16_t)(0x322U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x4EU);
    if (!B0_ZF(cpu)) goto L_806D2;
L_806C8:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)((uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)((uint16_t)0x0008U));
L_806D2:
    b0_far_call(cpu, 0x8173U, 0x0000U); /* dss_8173_0000 */
    b0_far_call(cpu, 0x809BU, 0x0000U); /* dss_809b_0000 */
    { uint16_t _ea = (uint16_t)(0x326U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (B0_ZF(cpu)) goto L_806E9;
    goto L_80883;
L_806E9:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), (uint16_t)0x0004U);
    if (B0_ZF(cpu)) goto L_806FC;
    { uint16_t _ea = (uint16_t)(0x306U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_806FC;
    goto L_80800;
L_806FC:
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0013U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8150U, 0x0000U); /* DSS_sendall */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x009FU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE071U, 0x0000U); /* common_post_display_led */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0x8D24U, 0x0000U); /* dstm_8d24_0000 */
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0013U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8150U, 0x0000U); /* DSS_sendall */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x32AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x46U);
    if (B0_ZF(cpu)) goto L_8073E;
    goto L_808CE;
L_8073E:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE065U, 0x0000U); /* common_beeper_alert */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x02BCU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x069EU); /* common_vrtx_delay_ms */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE065U, 0x0000U); /* common_beeper_alert */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x306U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (B0_ZF(cpu)) goto L_80774;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x31U);
    if (B0_ZF(cpu)) goto L_80774;
    goto L_808CE;
L_80774:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)), (uint16_t)0x0008U);
    if (!B0_ZF(cpu)) goto L_807A2;
    b0_far_call(cpu, 0x800DU, 0x0000U); /* dss_800d_0000 */
    b0_far_call(cpu, 0x8013U, 0x0000U); /* DSS_nonexpdb */
    cpu->ax = (uint16_t)((uint16_t)0x0080U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE071U, 0x0000U); /* common_post_display_led */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x326U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_8079C:
    cpu->ax = (uint16_t)((uint16_t)0x004DU);
    goto L_808C5;
L_807A2:
    { uint16_t _ea = (uint16_t)(0x30AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x59U);
    if (B0_ZF(cpu)) goto L_807AF;
    goto L_808CE;
L_807AF:
    b0_far_call(cpu, 0x82B5U, 0x009DU); /* diag_clear_screen */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0003U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0015U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0366U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0366U);
L_807E6:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9420U, 0x0000U); /* dtex_9420_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)0x07D0U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x069EU); /* common_vrtx_delay_ms */
    goto L_808CB;
L_80800:
    { uint16_t _ea = (uint16_t)(0x306U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (B0_ZF(cpu)) goto L_8081A;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8150U, 0x0000U); /* DSS_sendall */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_8081A:
    { uint16_t _ea = (uint16_t)(0x32AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x50U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x033EU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x330U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x32EU)));
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0x332U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    { uint16_t _ea = (uint16_t)(0x30AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x59U);
    if (B0_ZF(cpu)) goto L_8084E;
    goto L_808CE;
L_8084E:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0015U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x033EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x033EU);
    goto L_807E6;
L_80883:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8150U, 0x0000U); /* DSS_sendall */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0x8013U, 0x0000U); /* DSS_nonexpdb */
    cpu->ax = (uint16_t)((uint16_t)0x0080U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE071U, 0x0000U); /* common_post_display_led */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x306U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x31U);
    if (!B0_ZF(cpu)) goto L_808B5;
    goto L_8079C;
L_808B5:
    { uint16_t _ea = (uint16_t)(0x326U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x32U);
    if (!B0_ZF(cpu)) goto L_808C2;
    goto L_8079C;
L_808C2:
    cpu->ax = (uint16_t)((uint16_t)0x0041U);
L_808C5:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x96CAU, 0x0000U); /* dtex_96ca_0000 */
L_808CB:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_808CE:
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8150U, 0x0000U); /* DSS_sendall */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x2FEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x33AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    { uint16_t _ea = (uint16_t)(0x336U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    b0_far_call(cpu, 0xEFEBU, 0x0280U); /* common_kernel_start_vrtx */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dss_809b_0000 @ 809B:0000 (phys 0x809B0, 334B, 97 insns)
 * @address 809B:0000 (phys 0x809B0, 334 bytes, 97 insns)
 * @ghidra void FUN_8000_09b0(void);
 * @calls common_memcpy_ds(F9A4:0000)
 */
uint16_t dss_809b_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001CU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x14EU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x150U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x01CCU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->cs));
L_809D0:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x14EU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x150U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x006EU));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_80A04;
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0016U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0016U)));
    goto L_809D0;
L_80A04:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x152U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x154U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x023AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->cs));
L_80A1C:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x152U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x154U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0252U));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_80A50;
    cpu->ax = (uint16_t)((uint16_t)0x0012U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0012U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0012U)));
    goto L_80A1C;
L_80A50:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x156U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x158U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)((uint16_t)0x048CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x15AU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x15CU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->dx));
L_80A78:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x156U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x158U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x06BAU));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_80AF8;
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x1CU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x0000U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0xFU), (uint8_t)((uint8_t)0x01U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x14U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xDU)));
    b0_misc_op(cpu, "cwde ");
    cpu->bx = (uint16_t)((uint16_t)0x0116U);
    cpu->cx = (uint16_t)((uint16_t)0x0003U);
L_80ABB:
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    if ((--cpu->cx, cpu->cx != 0U && !B0_ZF(cpu))) goto L_80ABB;
    if (!B0_ZF(cpu)) goto L_80AE4;
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x6U))); return cpu->ax;
L_80AE4:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x1CU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)), (uint16_t)0x000EU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)), (uint16_t)0x000EU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x0010U)));
    goto L_80A78;
L_80AF8:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dss_8173_0000 @ 8173:0000 (phys 0x81730, 172B, 54 insns)
 * @address 8173:0000 (phys 0x81730, 172 bytes, 54 insns)
 * @ghidra void FUN_8000_1730(void);
 * @calls common_memcpy_ds(F9A4:0000)
 */
uint16_t dss_8173_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xACU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xAEU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x00CCU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->cs));
L_81750:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xACU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xAEU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0080U));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_81784;
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0010U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0010U)));
    goto L_81750;
L_81784:
    { uint16_t _ea = (uint16_t)(0xB0U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0xACU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x1BU), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(0xB4U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x2BU), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(0xB8U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x3BU), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(0xBCU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x4BU), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(0xC0U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x5BU), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(0xC4U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x6BU), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(0xC8U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x7BU), (uint8_t)(B0_AL(cpu)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dss_8188_0000 @ 8188:0000 (phys 0x81880, 422B, 136 insns)
 * @address 8188:0000 (phys 0x81880, 422 bytes, 136 insns)
 * @ghidra void FUN_8000_1880(void);
 * @calls common_vrtx_delay_ms(EFEB:069E), dss_8214_0000(8214:0000), far_e082_0000(E082:0000), far_e091_0127(E091:0127), far_e0b7_005e(E0B7:005E), far_f0bb_032a(F0BB:032A)
 */
uint16_t dss_8188_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    cpu->ax = (uint16_t)((uint16_t)0x03E8U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x069EU); /* common_vrtx_delay_ms */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x1A6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x4EU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1ACU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1AAU)));
    b0_far_call(cpu, 0x8214U, 0x0000U); /* dss_8214_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_818C1;
    { uint16_t _ea = (uint16_t)(0x1A6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x59U));
L_818C1:
    { uint16_t _ea = (uint16_t)(0x1AEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x4EU));
    { uint16_t _ea = (uint16_t)(0x1B2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x4EU));
    { uint16_t _ea = (uint16_t)(0x1B6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x4EU));
    { uint16_t _ea = (uint16_t)(0x1BAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x4EU));
    { uint16_t _ea = (uint16_t)(0x1BEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x4EU));
    { uint16_t _ea = (uint16_t)(0x1C2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x4EU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1C8U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1C6U)));
    b0_far_call(cpu, 0x8214U, 0x0000U); /* dss_8214_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint8_t)0x30U);
    if (B0_ZF(cpu)) goto L_81911;
    goto L_81A20;
L_81911:
    { uint16_t _ea = (uint16_t)(0x1A6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x59U);
    if (B0_ZF(cpu)) goto L_8191E;
    goto L_81A20;
L_8191E:
    { uint16_t _ea = (uint16_t)(0x1C2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x59U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint8_t)((uint8_t)0xFDU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x19U), (uint8_t)((uint8_t)0x02U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1EU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE082U, 0x0000U); /* far_e082_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1D0U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1CEU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE091U, 0x0127U); /* far_e091_0127 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x22U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x4U)), (uint8_t)0xFDU);
    if (!B0_ZF(cpu)) goto L_81974;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x5U)), (uint8_t)0x02U);
    if (B0_ZF(cpu)) goto L_8198E;
L_81974:
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1D0U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1CEU)));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE0B7U, 0x005EU); /* far_e0b7_005e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_8198E:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1CAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1CCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0000U));
L_819B2:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0022U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_81A12;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x14U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x18U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x14U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x59U);
    if (!B0_ZF(cpu)) goto L_81A07;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0002U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_819D8;
    { uint16_t _ea = (uint16_t)(0x1AEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_81A04;
L_819D8:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x000AU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_819E5;
    { uint16_t _ea = (uint16_t)(0x1B2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_81A04;
L_819E5:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0012U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_819F2;
    { uint16_t _ea = (uint16_t)(0x1B6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_81A04;
L_819F2:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x001AU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_819FF;
    { uint16_t _ea = (uint16_t)(0x1BAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_81A04;
L_819FF:
    { uint16_t _ea = (uint16_t)(0x1BEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
L_81A04:
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x59U));
L_81A07:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)))));
    goto L_819B2;
L_81A12:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_81A20:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dss_81a8_0000 @ 81A8:0000 (phys 0x81A80, 40B, 19 insns)
 * @address 81A8:0000 (phys 0x81A80, 40 bytes, 19 insns)
 * @ghidra undefined2 FUN_8000_1a80(undefined2 param_1,int param_2);
 */
uint16_t dss_81a8_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0031U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_81A91;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0039U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_81A9D;
L_81A91:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0041U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_81AA2;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0046U);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_81AA2;
L_81A9D:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_81AA4;
L_81AA2:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_81AA4:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dss_81ab_0000 @ 81AB:0000 (phys 0x81AB0, 113B, 40 insns)
 * @address 81AB:0000 (phys 0x81AB0, 113 bytes, 40 insns)
 * @ghidra void FUN_8000_1ab0(undefined2 param_1,int param_2,int param_3,int param_4,undefined2 param_5,undefined2 param_6);
 * @calls common_memcpy_ds(F9A4:0000)
 */
uint16_t dss_81ab_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xCU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xEU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)))));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)(B0_CL(cpu))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x72U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x74U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7AU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x76U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x78U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xDU))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0012U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x80U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x7CU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x7EU)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dss_81b4_0000 @ 81B4:0000 (phys 0x81B40, 82B, 32 insns)
 * @address 81B4:0000 (phys 0x81B40, 82 bytes, 32 insns)
 * @ghidra void FUN_8000_1b40(undefined2 param_1,int param_2,int param_3,undefined2 param_4,undefined2 param_5);
 * @calls common_memcpy_ds(F9A4:0000)
 */
uint16_t dss_81b4_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xCU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)))));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)(B0_CL(cpu))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x52U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x54U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0016U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x5AU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x56U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x58U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dss_81ba_0000 @ 81BA:0000 (phys 0x81BA0, 142B, 48 insns)
 * @address 81BA:0000 (phys 0x81BA0, 142 bytes, 48 insns)
 * @ghidra void FUN_8000_1ba0(undefined2 param_1,int param_2,int param_3,int param_4,int param_5,undefined2 param_6,undefined2 param_7);
 * @calls common_memcpy_ds(F9A4:0000)
 */
uint16_t dss_81ba_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xCU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xEU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x10U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)))));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)(B0_CL(cpu))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x8EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x90U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x96U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x92U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x94U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xDU))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x9CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x98U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x9AU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA2U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x9EU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xA0U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dss_81c5_0000 @ 81C5:0000 (phys 0x81C50, 141B, 49 insns)
 * @address 81C5:0000 (phys 0x81C50, 141 bytes, 49 insns)
 * @ghidra void FUN_8000_1c50(undefined2 param_1,int param_2,int param_3,int param_4,int param_5,undefined2 param_6,undefined2 param_7);
 * @calls common_memcpy_ds(F9A4:0000)
 */
uint16_t dss_81c5_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xCU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xEU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x10U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)))));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)(B0_CL(cpu))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x8EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x90U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x96U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x92U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x94U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xDU))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x9CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x98U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x9AU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x9EU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xA0U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dss_81d0_0000 @ 81D0:0000 (phys 0x81D00, 142B, 48 insns)
 * @address 81D0:0000 (phys 0x81D00, 142 bytes, 48 insns)
 * @ghidra void FUN_8000_1d00(undefined2 param_1,int param_2,int param_3,int param_4,int param_5,undefined2 param_6,undefined2 param_7);
 * @calls common_memcpy_ds(F9A4:0000)
 */
uint16_t dss_81d0_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xCU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xEU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x10U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)))));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)(B0_CL(cpu))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x8EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x90U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x96U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x92U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x94U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xDU))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x9CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x98U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x9AU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xA2U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x9EU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xA0U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dss_81db_0000 @ 81DB:0000 (phys 0x81DB0, 49B, 22 insns)
 * @address 81DB:0000 (phys 0x81DB0, 49 bytes, 22 insns)
 * @ghidra void FUN_8000_1db0(undefined2 param_1,int param_2,undefined2 param_3,undefined2 param_4);
 * @calls common_memcpy_ds(F9A4:0000)
 */
uint16_t dss_81db_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x32U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x34U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dss_81df_0000 @ 81DF:0000 (phys 0x81DF0, 35B, 17 insns)
 * @address 81DF:0000 (phys 0x81DF0, 35 bytes, 17 insns)
 * @ghidra int FUN_8000_1df0(undefined2 param_1,int param_2);
 */
uint16_t dss_81df_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x000AU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_81E01;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0030U)));
    goto L_81E0B;
L_81E01:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x000FU);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_81E0B;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0037U)));
L_81E0B:
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_misc_op(cpu, "cwde ");
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dss_81e2_0000 @ 81E2:0000 (phys 0x81E20, 141B, 49 insns)
 * @address 81E2:0000 (phys 0x81E20, 141 bytes, 49 insns)
 * @ghidra void FUN_8000_1e20(undefined2 param_1,int param_2,int param_3,int param_4,int param_5,undefined2 param_6,undefined2 param_7);
 * @calls common_memcpy_ds(F9A4:0000)
 */
uint16_t dss_81e2_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xCU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xEU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x10U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)))));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)(B0_CL(cpu))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x8EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x90U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xCU))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x96U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x92U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x94U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xDU))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x9CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x98U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x9AU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xEU))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x9EU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xA0U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dss_81ed_0000 @ 81ED:0000 (phys 0x81ED0, 82B, 31 insns)
 * @address 81ED:0000 (phys 0x81ED0, 82 bytes, 31 insns)
 * @ghidra void FUN_8000_1ed0(undefined2 param_1,undefined2 param_2,undefined4 param_3);
 * @calls dss_81f9_0000(81F9:0000), far_e0b7_005e(E0B7:005E)
 */
uint16_t dss_81ed_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x00FDU);
    if (B0_ZF(cpu)) goto L_81EFD;
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x54U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x52U)));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
L_81EEF:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE0B7U, 0x005EU); /* far_e0b7_005e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_81F1E;
L_81EFD:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x5U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if (B0_ZF(cpu)) goto L_81F19;
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x54U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x52U)));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    goto L_81EEF;
L_81F19:
    b0_far_call(cpu, 0x81F9U, 0x0000U); /* dss_81f9_0000 */
L_81F1E:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dss_81f4_0000 @ 81F4:0000 (phys 0x81F40, 72B, 30 insns)
 * @address 81F4:0000 (phys 0x81F40, 72 bytes, 30 insns)
 * @ghidra void FUN_8000_1f40(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4);
 * @calls common_ipc_send_msg(F2EB:029D), dss_820d_0000(820D:0000), far_e091_0000(E091:0000)
 */
uint16_t dss_81f4_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x820DU, 0x0000U); /* dss_820d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0xF2EBU, 0x029DU); /* common_ipc_send_msg */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE091U, 0x0000U); /* far_e091_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dss_81f9_0000 @ 81F9:0000 (phys 0x81F90, 245B, 91 insns)
 * @address 81F9:0000 (phys 0x81F90, 245 bytes, 91 insns)
 * @ghidra void FUN_8000_1f90(void);
 * @calls common_io_out16(E07D:0000), common_vrtx_delay_ms(EFEB:069E), far_e082_0000(E082:0000), far_e091_0127(E091:0127), far_e0b7_005e(E0B7:005E), far_f0bb_032a(F0BB:032A)
 */
uint16_t dss_81f9_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0001U));
L_81F9D:
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint8_t)((uint8_t)0xFDU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)((uint8_t)0x05U));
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
    cpu->ax = (uint16_t)((uint16_t)0x0014U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x069EU); /* common_vrtx_delay_ms */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1980U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1900U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0060U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x069EU); /* common_vrtx_delay_ms */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x1900U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07DU, 0x0000U); /* common_io_out16 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xF8U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xF6U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE091U, 0x0127U); /* far_e091_0127 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x4U)), (uint8_t)0xFDU);
    if (!B0_ZF(cpu)) goto L_8204E;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x5U)), (uint8_t)0x01U);
    if (!B0_ZF(cpu)) goto L_8203A;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0000U));
    goto L_82068;
L_8203A:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x5U)), (uint8_t)0x04U);
    if (B0_ZF(cpu)) goto L_82068;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x010BU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    goto L_8205F;
L_8204E:
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xF8U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xF6U)));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
L_8205F:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE0B7U, 0x005EU); /* far_e0b7_005e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_82068:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8207F;
    goto L_81F9D;
L_8207F:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dss_820d_0000 @ 820D:0000 (phys 0x820D0, 31B, 15 insns)
 * @address 820D:0000 (phys 0x820D0, 31 bytes, 15 insns)
 * @ghidra undefined2 FUN_8000_20d0(undefined2 param_1,int param_2);
 */
uint16_t dss_820d_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (B0_ZF(cpu)) goto L_820E4;
    { uint16_t _ea = (uint16_t)(0x24U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_820E9;
L_820E4:
    { uint16_t _ea = (uint16_t)(0x20U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
L_820E9:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dss_8210_0000 @ 8210:0000 (phys 0x82100, 54B, 27 insns)
 * @address 8210:0000 (phys 0x82100, 54 bytes, 27 insns)
 * @ghidra void FUN_8000_2100(undefined2 param_1,undefined4 param_2);
 */
uint16_t dss_8210_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fild dword ptr [di + 1]");
    b0_fpu_op(cpu, "fdiv qword ptr cs:[0x36]");
    b0_fpu_op(cpu, "fstp dword ptr [di + 1]");
    b0_fpu_op(cpu, "fild dword ptr [di + 5]");
    b0_fpu_op(cpu, "fdiv qword ptr cs:[0x36]");
    b0_fpu_op(cpu, "fstp dword ptr [di + 5]");
    b0_fpu_op(cpu, "fild dword ptr [di + 9]");
    b0_fpu_op(cpu, "fdiv qword ptr cs:[0x36]");
    b0_fpu_op(cpu, "fstp dword ptr [di + 9]");
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dss_8214_0000 @ 8214:0000 (phys 0x82140, 221B, 88 insns)
 * @address 8214:0000 (phys 0x82140, 221 bytes, 88 insns)
 * @ghidra void FUN_8000_2140(undefined2 param_1,code *param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5);
 * @calls common_io_in8_ptr(E07E:0000), common_io_out8(E07F:0000), post_hw_8331_000a(8331:000A), post_hw_8332_0006(8332:0006)
 */
uint16_t dss_8214_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0x8332U, 0x0006U); /* post_hw_8332_0006 */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0902U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0402U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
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
    cpu->ax = (uint16_t)((uint16_t)0x00FFU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0402U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0x8331U, 0x000AU); /* post_hw_8331_000a */
    cpu->ax = (uint16_t)((uint16_t)0x00E0U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_indirect_call(cpu, 0x821CBU); /* lcall [bp + 0xa] */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00C0U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x8002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x3U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0402U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0902U);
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
 * @brief dstm_8d24_0000 @ 8D24:0000 (phys 0x8D240, 617B, 211 insns)
 * @address 8D24:0000 (phys 0x8D240, 617 bytes, 211 insns)
 * @ghidra void FUN_8000_d240(void);
 * @calls dss_81db_0000(81DB:0000), dstm_8d4e_0000(8D4E:0000), dstm_8d67_0000(8D67:0000), dstm_8d79_0000(8D79:0000)
 */
uint16_t dstm_8d24_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0276U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->cs));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x028AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)(cpu->cs));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)((uint16_t)0x0013U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x26AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)((uint16_t)0x0000U));
L_8D274:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)), (uint16_t)0x0013U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_8D292;
    { uint16_t _ea = (uint16_t)(0x26EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x1CU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)))));
    goto L_8D274;
L_8D292:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)), (uint16_t)0x0043U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_8D2A8;
    { uint16_t _ea = (uint16_t)(0x26EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)))));
    goto L_8D292;
L_8D2A8:
    { uint16_t _ea = (uint16_t)(0x272U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x50U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8D4EU, 0x0000U); /* dstm_8d4e_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), (uint8_t)0x30U);
    if (B0_ZF(cpu)) goto L_8D325;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), (uint8_t)0x3FU);
    if (B0_ZF(cpu)) goto L_8D325;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)((uint16_t)0x0000U));
L_8D2D7:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)), (uint16_t)0x0013U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_8D2F5;
    { uint16_t _ea = (uint16_t)(0x26EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x20U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)))));
    goto L_8D2D7;
L_8D2F5:
    { uint16_t _ea = (uint16_t)(0x272U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x46U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x81DBU, 0x0000U); /* dss_81db_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8D79U, 0x0000U); /* dstm_8d79_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_8D325:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)((uint16_t)0x0002U));
L_8D32A:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)), (uint16_t)0x0008U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_8D333;
    goto L_8D3EC;
L_8D333:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)));
    b0_far_call(cpu, 0x81DBU, 0x0000U); /* dss_81db_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x5U)), (uint8_t)0x59U);
    if (!B0_ZF(cpu)) goto L_8D35B;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)));
    b0_far_call(cpu, 0x8D67U, 0x0000U); /* dstm_8d67_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    goto L_8D36E;
L_8D35B:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)((uint16_t)0x003FU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)((uint16_t)0x003FU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)((uint16_t)0x003FU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint8_t)((uint8_t)0x3FU));
L_8D36E:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), (uint8_t)0x30U);
    if (B0_ZF(cpu)) goto L_8D3E6;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), (uint8_t)0x3FU);
    if (B0_ZF(cpu)) goto L_8D3B6;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_8D3B6;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_8D3B6;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)((uint16_t)0x0000U));
L_8D390:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)), (uint16_t)0x0013U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_8D3AE;
    { uint16_t _ea = (uint16_t)(0x26EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x20U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)))));
    goto L_8D390;
L_8D3AE:
    { uint16_t _ea = (uint16_t)(0x272U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x46U));
L_8D3B6:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)), (uint16_t)0x0017U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_8D3CF;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x26EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x270U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2CU));
L_8D3CF:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8D79U, 0x0000U); /* dstm_8d79_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_8D3E6:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)))));
    goto L_8D32A;
L_8D3EC:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0034U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8D4EU, 0x0000U); /* dstm_8d4e_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), (uint8_t)0x30U);
    if (!B0_ZF(cpu)) goto L_8D406;
    goto L_8D4A3;
L_8D406:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_8D40F;
    goto L_8D4A3;
L_8D40F:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), (uint8_t)0x3FU);
    if (!B0_ZF(cpu)) goto L_8D418;
    goto L_8D4A3;
L_8D418:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_8D44B;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)((uint16_t)0x0000U));
L_8D423:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)), (uint16_t)0x0013U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_8D441;
    { uint16_t _ea = (uint16_t)(0x26EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x20U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)))));
    goto L_8D423;
L_8D441:
    { uint16_t _ea = (uint16_t)(0x272U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x46U));
    goto L_8D47B;
L_8D44B:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)((uint16_t)0x003BU));
L_8D450:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)), (uint16_t)0x0013U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_8D478;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, (uint16_t)0x0006U));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x26EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x270U)));
    { uint16_t _ea = (uint16_t)(0x26EU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)))));
    goto L_8D450;
L_8D478:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)))));
L_8D47B:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x81DBU, 0x0000U); /* dss_81db_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8D79U, 0x0000U); /* dstm_8d79_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_8D4A3:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dstm_8d4e_0000 @ 8D4E:0000 (phys 0x8D4E0, 388B, 142 insns)
 * @address 8D4E:0000 (phys 0x8D4E0, 388 bytes, 142 insns)
 * @ghidra void FUN_8000_d4e0(undefined2 param_1,int param_2,uint *param_3);
 * @calls dss_81ab_0000(81AB:0000), dss_81b4_0000(81B4:0000), dss_81ba_0000(81BA:0000), dss_81c5_0000(81C5:0000), dss_81d0_0000(81D0:0000), dss_81db_0000(81DB:0000), dss_81e2_0000(81E2:0000), dss_8214_0000(8214:0000)
 */
uint16_t dstm_8d4e_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0072U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6CU), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint8_t)((uint8_t)0x30U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x81DBU, 0x0000U); /* dss_81db_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint16_t)((uint16_t)0x0001U));
L_8D50A:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_8D515;
    goto L_8D65E;
L_8D515:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x81B4U, 0x0000U); /* dss_81b4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x70U), (uint16_t)((uint16_t)0x0001U));
L_8D52E:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x17U)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_8D539;
    goto L_8D658;
L_8D539:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x38U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x81ABU, 0x0000U); /* dss_81ab_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x72U), (uint16_t)((uint16_t)0x0001U));
L_8D555:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x72U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_8D560;
    goto L_8D652;
L_8D560:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x46U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x72U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x81D0U, 0x0000U); /* dss_81d0_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x39U)));
    b0_misc_op(cpu, "cwde ");
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (B0_ZF(cpu)) goto L_8D586;
    goto L_8D64C;
L_8D586:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x5CU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x72U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x81BAU, 0x0000U); /* dss_81ba_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6AU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU)));
    b0_far_call(cpu, 0x8214U, 0x0000U); /* dss_8214_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x56U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x72U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x81C5U, 0x0000U); /* dss_81c5_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x55U), (uint16_t)((uint16_t)0x0000U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x6AU)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x56U), (uint8_t)(B0_AL(cpu)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x69U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x67U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x53U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x51U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x65U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x63U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4FU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4DU), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x61U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5FU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4BU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x49U), (uint16_t)(cpu->dx));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x6AU)), (uint8_t)0x30U);
    if (B0_ZF(cpu)) goto L_8D632;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x6AU)), (uint8_t)0x3FU);
    if (B0_ZF(cpu)) goto L_8D632;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x55U), (uint16_t)((uint16_t)0x0001U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6CU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_8D632;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6CU), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x72U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)(cpu->ax));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x6AU)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint8_t)(B0_AL(cpu)));
L_8D632:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x56U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x72U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x81E2U, 0x0000U); /* dss_81e2_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_8D64C:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x72U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x72U)))));
    goto L_8D555;
L_8D652:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x70U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x70U)))));
    goto L_8D52E;
L_8D658:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6EU)))));
    goto L_8D50A;
L_8D65E:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dstm_8d67_0000 @ 8D67:0000 (phys 0x8D670, 268B, 100 insns)
 * @address 8D67:0000 (phys 0x8D670, 268 bytes, 100 insns)
 * @ghidra void FUN_8000_d670(undefined2 param_1,undefined2 param_2,uint *param_3);
 * @calls dss_81ed_0000(81ED:0000), dss_81f4_0000(81F4:0000), dss_820d_0000(820D:0000), far_e082_0000(E082:0000), far_e091_0127(E091:0127), far_f0bb_032a(F0BB:032A), far_f2eb_0000(F2EB:0000)
 */
uint16_t dstm_8d67_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0034U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint8_t)((uint8_t)0x13U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)((uint8_t)0x04U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE082U, 0x0000U); /* far_e082_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x010CU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE091U, 0x0127U); /* far_e091_0127 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x820DU, 0x0000U); /* dss_820d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x34U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x4U)), (uint8_t)0x13U);
    if (!B0_ZF(cpu)) goto L_8D701;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x5U)), (uint8_t)0x03U);
    if (!B0_ZF(cpu)) goto L_8D701;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x6U)), (uint8_t)0x27U);
    if (!B0_ZF(cpu)) goto L_8D701;
L_8D6D3:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x34U)));
    b0_far_call(cpu, 0xF2EBU, 0x0000U); /* far_f2eb_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81F4U, 0x0000U); /* dss_81f4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
L_8D701:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x4U)), (uint8_t)0x13U);
    if (!B0_ZF(cpu)) goto L_8D716;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x5U)), (uint8_t)0x03U);
    if (!B0_ZF(cpu)) goto L_8D716;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x6U)), (uint8_t)0x01U);
    if (B0_ZF(cpu)) goto L_8D737;
L_8D716:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81EDU, 0x0000U); /* dss_81ed_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_8D6D3;
L_8D737:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x7U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x9U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si + 0xAU)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint8_t)(B0_AL(cpu)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, cpu->si);
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dstm_8d79_0000 @ 8D79:0000 (phys 0x8D790, 195B, 66 insns)
 * @address 8D79:0000 (phys 0x8D790, 195 bytes, 66 insns)
 * @ghidra void FUN_8000_d790(undefined2 param_1,int *param_2,undefined1 param_3,undefined2 *param_4);
 * @calls dss_81df_0000(81DF:0000)
 */
uint16_t dstm_8d79_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->es, (uint16_t)(cpu->si), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->es, (uint16_t)(cpu->si)))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xC4U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC6U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0xC4U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x81DFU, 0x0000U); /* dss_81df_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0xC4U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_far_call(cpu, 0x81DFU, 0x0000U); /* dss_81df_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0xC4U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    b0_far_call(cpu, 0x81DFU, 0x0000U); /* dss_81df_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xC4U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC6U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x10U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si + 0x6U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_90f6_0000 @ 90F6:0000 (phys 0x90F60, 195B, 76 insns)
 * @address 90F6:0000 (phys 0x90F60, 195 bytes, 76 insns)
 * @ghidra void FUN_9000_0f60(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5);
 * @calls dtex_93bc_0000(93BC:0000), far_e082_0000(E082:0000), far_e091_0127(E091:0127), far_e0b7_005e(E0B7:005E), far_f0bb_032a(F0BB:032A)
 */
uint16_t dtex_90f6_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint8_t)((uint8_t)0x16U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)((uint8_t)0x06U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE082U, 0x0000U); /* far_e082_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x00C8U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE091U, 0x0127U); /* far_e091_0127 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x4U)), (uint8_t)0x16U);
    if (B0_ZF(cpu)) goto L_90FE9;
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x00E9U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE091U, 0x0127U); /* far_e091_0127 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x4U)), (uint8_t)0x16U);
    if (B0_ZF(cpu)) goto L_90FE9;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x010AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE0B7U, 0x005EU); /* far_e0b7_005e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_90FE9:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0xC4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x7U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, cpu->si);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x93BCU, 0x0000U); /* dtex_93bc_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9109_0000 @ 9109:0000 (phys 0x91090, 140B, 53 insns)
 * @address 9109:0000 (phys 0x91090, 140 bytes, 53 insns)
 * @ghidra bool FUN_9000_1090(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4);
 * @calls dbg_poll_continue(8D86:0000), dss_81ab_0000(81AB:0000), dss_81d0_0000(81D0:0000), dtex_911a_0000(911A:0000)
 */
uint16_t dtex_9109_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x12U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81ABU, 0x0000U); /* dss_81ab_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)((uint16_t)0x0001U));
L_910B3:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81D0U, 0x0000U); /* dss_81d0_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x13U)), (uint8_t)0x02U);
    if (B0_ZF(cpu)) goto L_910F2;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x13U)), (uint8_t)0x04U);
    if (B0_ZF(cpu)) goto L_910F2;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x13U)), (uint8_t)0x35U);
    if (B0_ZF(cpu)) goto L_910F2;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x911AU, 0x0000U); /* dtex_911a_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_910F2:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)))));
    b0_far_call(cpu, 0x8D86U, 0x0000U); /* dbg_poll_continue */
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_91107;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_910B3;
L_91107:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_91114;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_91116;
L_91114:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_91116:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9112_0000 @ 9112:0000 (phys 0x91120, 124B, 48 insns)
 * @address 9112:0000 (phys 0x91120, 124 bytes, 48 insns)
 * @ghidra bool FUN_9000_1120(undefined2 param_1,undefined2 param_2,undefined2 param_3);
 * @calls dbg_poll_continue(8D86:0000), dss_81ab_0000(81AB:0000), dss_81b4_0000(81B4:0000), dtex_9109_0000(9109:0000)
 */
uint16_t dtex_9112_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81B4U, 0x0000U); /* dss_81b4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)((uint16_t)0x0001U));
L_91140:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81ABU, 0x0000U); /* dss_81ab_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_91172;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9109U, 0x0000U); /* dtex_9109_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_91175;
L_91172:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)))));
L_91175:
    b0_far_call(cpu, 0x8D86U, 0x0000U); /* dbg_poll_continue */
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_91187;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x7U)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_91140;
L_91187:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x7U)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_91194;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_91196;
L_91194:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_91196:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_911a_0000 @ 911A:0000 (phys 0x911A0, 399B, 143 insns)
 * @address 911A:0000 (phys 0x911A0, 399 bytes, 143 insns)
 * @ghidra void FUN_9000_11a0(undefined2 param_1,int param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5);
 * @calls dbg_90f1_0000(90F1:0000), dbg_poll_continue(8D86:0000), dss_81ba_0000(81BA:0000), dss_81c5_0000(81C5:0000), dss_81d0_0000(81D0:0000), dss_81ed_0000(81ED:0000), dss_81f4_0000(81F4:0000), dss_820d_0000(820D:0000), dss_8214_0000(8214:0000), dtex_916d_0000(916D:0000), ... (+5 more)
 */
uint16_t dtex_911a_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0060U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81C5U, 0x0000U); /* dss_81c5_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x00U);
    if (!B0_ZF(cpu)) goto L_911CA;
    goto L_91324;
L_911CA:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_91225;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81BAU, 0x0000U); /* dss_81ba_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x36U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x91B3U, 0x0000U); /* dtex_91b3_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x36U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    b0_far_call(cpu, 0x8214U, 0x0000U); /* dss_8214_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x36U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x93BCU, 0x0000U); /* dtex_93bc_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    goto L_91324;
L_91225:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81D0U, 0x0000U); /* dss_81d0_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x90F1U, 0x0000U); /* dbg_90f1_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x15U)), (uint8_t)0x35U);
    if (!B0_ZF(cpu)) goto L_91273;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x916DU, 0x0000U); /* dtex_916d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_91324;
L_91273:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x820DU, 0x0000U); /* dss_820d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x38U), (uint16_t)(cpu->ax));
L_91281:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x38U)));
    b0_far_call(cpu, 0xF2EBU, 0x0000U); /* far_f2eb_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81F4U, 0x0000U); /* dss_81f4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x14U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x4U)), (uint8_t)0x16U);
    if (B0_ZF(cpu)) goto L_912D3;
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81EDU, 0x0000U); /* dss_81ed_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_912D3:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x14U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x4U)), (uint8_t)0x16U);
    if (!B0_ZF(cpu)) goto L_91281;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x5U)), (uint8_t)0x03U);
    if (!B0_ZF(cpu)) goto L_912E8;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x6U)), (uint8_t)0x02U);
    if (B0_ZF(cpu)) goto L_912FC;
L_912E8:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0190U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE0B7U, 0x005EU); /* far_e0b7_005e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_912FC:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x93BCU, 0x0000U); /* dtex_93bc_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_91324:
    b0_far_call(cpu, 0x8D86U, 0x0000U); /* dbg_poll_continue */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9137_0000 @ 9137:0000 (phys 0x91370, 115B, 45 insns)
 * @address 9137:0000 (phys 0x91370, 115 bytes, 45 insns)
 * @ghidra bool FUN_9000_1370(undefined2 param_1,undefined2 param_2);
 * @calls dbg_poll_continue(8D86:0000), dss_81b4_0000(81B4:0000), dss_81db_0000(81DB:0000), dtex_9112_0000(9112:0000)
 */
uint16_t dtex_9137_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0028U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81DBU, 0x0000U); /* dss_81db_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)((uint16_t)0x0001U));
L_9138D:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81B4U, 0x0000U); /* dss_81b4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x17U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_913B9;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9112U, 0x0000U); /* dtex_9112_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_913BC;
L_913B9:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)))));
L_913BC:
    b0_far_call(cpu, 0x8D86U, 0x0000U); /* dbg_poll_continue */
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_913CE;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_9138D;
L_913CE:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_913DB;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_913DD;
L_913DB:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_913DD:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_913f_0000 @ 913F:0000 (phys 0x913F0, 380B, 139 insns)
 * @address 913F:0000 (phys 0x913F0, 380 bytes, 139 insns)
 * @ghidra void FUN_9000_13f0(undefined2 param_1,int param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5);
 * @calls common_io_in8_ptr(E07E:0000), common_io_out8(E07F:0000), dbg_90f1_0000(90F1:0000), dbg_poll_continue(8D86:0000), dss_81ba_0000(81BA:0000), dss_81f4_0000(81F4:0000), dss_820d_0000(820D:0000), dss_8214_0000(8214:0000), dtex_90f6_0000(90F6:0000), dtex_91b3_0000(91B3:0000), ... (+4 more)
 */
uint16_t dtex_913f_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0048U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_91401;
    goto L_914AC;
L_91401:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81BAU, 0x0000U); /* dss_81ba_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x47U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0902U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x47U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0902U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_91440:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x91B3U, 0x0000U); /* dtex_91b3_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0x8214U, 0x0000U); /* dss_8214_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x93BCU, 0x0000U); /* dtex_93bc_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    { uint16_t _ea = (uint16_t)(0x17CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!B0_CF(cpu)) goto L_91487;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
L_91487:
    b0_far_call(cpu, 0x8D86U, 0x0000U); /* dbg_poll_continue */
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_91497;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x14U)), (uint8_t)0x30U);
    if (B0_ZF(cpu)) goto L_91440;
L_91497:
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x47U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0902U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_91566;
L_914AC:
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x90F1U, 0x0000U); /* dbg_90f1_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x820DU, 0x0000U); /* dss_820d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
L_914D2:
    b0_far_call(cpu, 0x8D86U, 0x0000U); /* dbg_poll_continue */
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_914DF;
    goto L_91566;
L_914DF:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x42U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    b0_far_call(cpu, 0xF2EBU, 0x0000U); /* far_f2eb_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    b0_far_call(cpu, 0x8D86U, 0x0000U); /* dbg_poll_continue */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9150D;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_914DF;
L_9150D:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_9154F;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x42U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81F4U, 0x0000U); /* dss_81f4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x46U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x44U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9371U, 0x0000U); /* dtex_9371_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x44U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x46U)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_914D2;
L_9154F:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x90F6U, 0x0000U); /* dtex_90f6_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_914D2;
L_91566:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9157_0000 @ 9157:0000 (phys 0x91570, 346B, 129 insns)
 * @address 9157:0000 (phys 0x91570, 346 bytes, 129 insns)
 * @ghidra void FUN_9000_1570(undefined2 param_1,int param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5);
 * @calls common_io_in8_ptr(E07E:0000), common_io_out8(E07F:0000), dbg_90f1_0000(90F1:0000), dbg_poll_continue(8D86:0000), dss_81ba_0000(81BA:0000), dss_81f4_0000(81F4:0000), dss_820d_0000(820D:0000), dss_8214_0000(8214:0000), dtex_90f6_0000(90F6:0000), dtex_91b3_0000(91B3:0000), ... (+4 more)
 */
uint16_t dtex_9157_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0044U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_91581;
    goto L_91628;
L_91581:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81BAU, 0x0000U); /* dss_81ba_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x43U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0902U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x43U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0902U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_915C0:
    b0_far_call(cpu, 0x8D86U, 0x0000U); /* dbg_poll_continue */
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_91613;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x91B3U, 0x0000U); /* dtex_91b3_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0x8214U, 0x0000U); /* dss_8214_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x93BCU, 0x0000U); /* dtex_93bc_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    { uint16_t _ea = (uint16_t)(0x15AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!B0_CF(cpu)) goto L_915C0;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    goto L_915C0;
L_91613:
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x43U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0902U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_916C4;
L_91628:
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x90F1U, 0x0000U); /* dbg_90f1_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x820DU, 0x0000U); /* dss_820d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
L_9164E:
    b0_far_call(cpu, 0x8D86U, 0x0000U); /* dbg_poll_continue */
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_916B0;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0028U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    b0_far_call(cpu, 0xF2EBU, 0x0000U); /* far_f2eb_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_9164E;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81F4U, 0x0000U); /* dss_81f4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x42U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x40U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9371U, 0x0000U); /* dtex_9371_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x40U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x42U)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_9164E;
L_916B0:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x90F6U, 0x0000U); /* dtex_90f6_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_916C4:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_916d_0000 @ 916D:0000 (phys 0x916D0, 631B, 228 insns)
 * @address 916D:0000 (phys 0x916D0, 631 bytes, 228 insns)
 * @ghidra void FUN_9000_16d0(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5);
 * @calls common_io_in8_ptr(E07E:0000), common_ipc_send_msg(F2EB:029D), common_vrtx_qsignal(EFEB:0704), diag_prepare_screen(82B5:00D6), dss_820d_0000(820D:0000), dtex_90f6_0000(90F6:0000), dtex_91b6_02a0(91B6:02A0), dtex_91b6_036e(91B6:036E), dtex_935f_0000(935F:0000), dtex_9369_0000(9369:0000), ... (+10 more)
 */
uint16_t dtex_916d_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x006CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0000U));
    b0_far_call(cpu, 0x82B5U, 0x00D6U); /* diag_prepare_screen */
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x82B5U, 0x02ADU); /* post_hw_82b5_02ad */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0280U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE091U, 0x0127U); /* far_e091_0127 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x4U)), (uint8_t)0x16U);
    if (B0_ZF(cpu)) goto L_9172C;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x02AFU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE0B7U, 0x005EU); /* far_e0b7_005e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_9172C:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint8_t)((uint8_t)0xFCU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x5U), (uint8_t)((uint8_t)0x01U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE082U, 0x0000U); /* far_e082_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x820DU, 0x0000U); /* dss_820d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    b0_far_call(cpu, 0x91B6U, 0x02A0U); /* dtex_91b6_02a0 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)((uint16_t)0x0000U));
L_91771:
    { uint16_t _ea = (uint16_t)(0x278U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_91786;
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x0704U); /* common_vrtx_qsignal */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_91786:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x14U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x27CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF2EBU, 0x0000U); /* far_f2eb_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1DU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1DU), (uint8_t)(b0_and8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1DU)), (uint8_t)0x01U)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_917D9;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x004CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6AU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    b0_far_call(cpu, 0xF2EBU, 0x0000U); /* far_f2eb_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
L_917D9:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_917EB;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_917EB;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1DU)), (uint8_t)0x01U);
    if (!B0_ZF(cpu)) goto L_91786;
L_917EB:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_917FA;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1DU)), (uint8_t)0x01U);
    if (B0_ZF(cpu)) goto L_917FA;
    goto L_9187C;
L_917FA:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_9181A;
    { uint16_t _ea = (uint16_t)(0x278U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    b0_far_call(cpu, 0x935FU, 0x0000U); /* dtex_935f_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_91839;
L_9181A:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1EU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9369U, 0x0000U); /* dtex_9369_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_91839:
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x6BU), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x6BU)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9386U, 0x0000U); /* dtex_9386_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x6BU)), (uint8_t)0x51U);
    if (!B0_ZF(cpu)) goto L_91863;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9185C;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0000U));
    goto L_9187C;
L_9185C:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0001U));
    goto L_9187C;
L_91863:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x6BU)), (uint8_t)0x58U);
    if (!B0_ZF(cpu)) goto L_9187C;
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_9187C:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_91885;
    goto L_9190F;
L_91885:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x6BU)), (uint8_t)0x58U);
    if (!B0_ZF(cpu)) goto L_9188E;
    goto L_9190F;
L_9188E:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9190F;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x004CU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6AU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    b0_far_call(cpu, 0xF2EBU, 0x029DU); /* common_ipc_send_msg */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE091U, 0x0000U); /* far_e091_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x4U)), (uint8_t)0xFCU);
    if (B0_ZF(cpu)) goto L_918FC;
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x938DU, 0x0000U); /* dtex_938d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_918FC:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_9190F:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x6BU)), (uint8_t)0x58U);
    if (B0_ZF(cpu)) goto L_91918;
    goto L_91771;
L_91918:
    b0_far_call(cpu, 0x91B6U, 0x036EU); /* dtex_91b6_036e */
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x90F6U, 0x0000U); /* dtex_90f6_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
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
 * @brief dtex_919a_0000 @ 919A:0000 (phys 0x919A0, 193B, 72 insns)
 * @address 919A:0000 (phys 0x919A0, 193 bytes, 72 insns)
 * @ghidra char FUN_9000_19a0(void);
 * @calls common_io_in8_ptr(E07E:0000), common_vrtx_qsignal(EFEB:0704), dtex_935f_0000(935F:0000), dtex_9369_0000(9369:0000), far_f2eb_0000(F2EB:0000)
 */
uint16_t dtex_919a_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0010U));
    { uint16_t _ea = (uint16_t)(0x14EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_919C6;
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x0704U); /* common_vrtx_qsignal */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x14EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
L_919C6:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x152U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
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
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_91A1C;
    { uint16_t _ea = (uint16_t)(0x14EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0x935FU, 0x0000U); /* dtex_935f_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_91A17:
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xFU), (uint8_t)(B0_AL(cpu)));
    goto L_91A47;
L_91A1C:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0xDU)), (uint8_t)0x01U);
    if (!B0_ZF(cpu)) goto L_91A43;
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
    goto L_91A17;
L_91A43:
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xFU), (uint8_t)((uint8_t)0xFFU));
L_91A47:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0xFU)), (uint8_t)0x58U);
    if (!B0_ZF(cpu)) goto L_91A56;
    { uint16_t _ea = (uint16_t)(0x156U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_91A56:
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0xFU)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_919a_00c1 @ 919A:00C1 (phys 0x91A61, 64B, 27 insns)
 * @address 919A:00C1 (phys 0x91A61, 64 bytes, 27 insns)
 * @ghidra void FUN_9000_1a61(void);
 * @calls dtex_919a_0000(919A:0000), dtex_9378_0000(9378:0000)
 */
uint16_t dtex_919a_00c1(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
L_91A67:
    b0_far_call(cpu, 0x919AU, 0x0000U); /* dtex_919a_0000 */
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(B0_AL(cpu)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0xFFU);
    if (B0_ZF(cpu)) goto L_91A83;
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9378U, 0x0000U); /* dtex_9378_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_91A83:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x58U);
    if (B0_ZF(cpu)) goto L_91A9B;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x0DU);
    if (B0_ZF(cpu)) goto L_91A9B;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x3CU);
    if (B0_ZF(cpu)) goto L_91A9B;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x3EU);
    if (!B0_ZF(cpu)) goto L_91A67;
L_91A9B:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_919a_0101 @ 919A:0101 (phys 0x91AA1, 77B, 33 insns)
 * @address 919A:0101 (phys 0x91AA1, 77 bytes, 33 insns)
 * @ghidra undefined2 FUN_9000_1aa1(void);
 * @calls dtex_919a_0000(919A:0000), dtex_91b6_0e25(91B6:0E25)
 */
uint16_t dtex_919a_0101(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x919AU, 0x0000U); /* dtex_919a_0000 */
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(B0_AL(cpu)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x51U);
    if (!B0_ZF(cpu)) goto L_91ADF;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x015EU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0162U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x91B6U, 0x0E25U); /* dtex_91b6_0e25 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0x156U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_91ADB;
    { uint16_t _ea = (uint16_t)(0x15AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x79U);
    if (B0_ZF(cpu)) goto L_91AE5;
L_91ADB:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_91AE8;
L_91ADF:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x58U);
    if (B0_ZF(cpu)) goto L_91ADB;
L_91AE5:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
L_91AE8:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b3_0000 @ 91B3:0000 (phys 0x91B30, 45B, 16 insns)
 * @address 91B3:0000 (phys 0x91B30, 45 bytes, 16 insns)
 * @ghidra void FUN_9000_1b30(undefined2 param_1,undefined1 *param_2);
 */
uint16_t dtex_91b3_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x7U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xBU), (uint16_t)((uint16_t)0x0000U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b6_0000 @ 91B6:0000 (phys 0x91B60, 148B, 61 insns)
 * @address 91B6:0000 (phys 0x91B60, 148 bytes, 61 insns)
 * @ghidra undefined4 FUN_9000_1b60(undefined2 param_1,char *param_2);
 */
uint16_t dtex_91b6_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_91B72:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x5U), (uint8_t)(B0_AL(cpu)));
    b0_misc_op(cpu, "cwde ");
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0020U);
    if (B0_ZF(cpu)) goto L_91B86;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x5U)), (uint8_t)0x09U);
    if (!B0_ZF(cpu)) goto L_91B8B;
L_91B86:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    goto L_91B72;
L_91B8B:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x5U), (uint8_t)(B0_AL(cpu)));
    b0_misc_op(cpu, "cwde ");
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0030U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_91BA2;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x5U)), (uint8_t)0x39U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_91BAE;
L_91BA2:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x5U)), (uint8_t)0x61U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_91BE8;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x5U)), (uint8_t)0x66U);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_91BE8;
L_91BAE:
    cpu->cx = (uint16_t)((uint16_t)0x0004U);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
L_91BB7:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->dx = (uint16_t)(b0_rcl16(cpu, cpu->dx, (uint8_t)((uint8_t)0x01U)));
    if ((--cpu->cx, cpu->cx != 0U)) goto L_91BB7;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x5U)), (uint8_t)0x61U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_91BDD;
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x5U)));
    b0_misc_op(cpu, "cwde ");
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_sub16(cpu, cpu->di, (uint16_t)0x0030U));
L_91BD2:
    cpu->ax = (uint16_t)(cpu->di);
    b0_misc_op(cpu, "cdq ");
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), cpu->ax)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_adc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), cpu->dx)));
    goto L_91B8B;
L_91BDD:
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x5U)));
    b0_misc_op(cpu, "cwde ");
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_sub16(cpu, cpu->di, (uint16_t)0x0057U));
    goto L_91BD2;
L_91BE8:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b6_0094 @ 91B6:0094 (phys 0x91BF4, 18B, 10 insns)
 * @address 91B6:0094 (phys 0x91BF4, 18 bytes, 10 insns)
 * @ghidra void FUN_9000_1bf4(void);
 */
uint16_t dtex_91b6_0094(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x1422U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b6_00a6 @ 91B6:00A6 (phys 0x91C06, 18B, 10 insns)
 * @address 91B6:00A6 (phys 0x91C06, 18 bytes, 10 insns)
 * @ghidra void FUN_9000_1c06(void);
 */
uint16_t dtex_91b6_00a6(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x1422U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b6_00b8 @ 91B6:00B8 (phys 0x91C18, 84B, 31 insns)
 * @address 91B6:00B8 (phys 0x91C18, 84 bytes, 31 insns)
 * @ghidra void FUN_9000_1c18(void);
 */
uint16_t dtex_91b6_00b8(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x142AU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x1426U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U));
    b0_misc_op(cpu, "cdq ");
    b0_idiv16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x142EU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1430U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_91C4C:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0037U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_91C60;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_91C4C;
L_91C60:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b6_010c @ 91B6:010C (phys 0x91C6C, 63B, 22 insns)
 * @address 91B6:010C (phys 0x91C6C, 63 bytes, 22 insns)
 * @ghidra void FUN_9000_1c6c(void);
 * @calls dtex_91b6_00b8(91B6:00B8)
 */
uint16_t dtex_91b6_010c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x1426U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0004U));
L_91C7A:
    { uint16_t _ea = (uint16_t)(0x1426U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x001AU);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_91C95;
    b0_far_call(cpu, 0x91B6U, 0x00B8U); /* dtex_91b6_00b8 */
    { uint16_t _ea = (uint16_t)(0x1426U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0002U)));
    goto L_91C7A;
L_91C95:
    { uint16_t _ea = (uint16_t)(0x1426U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x1432U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b6_014b @ 91B6:014B (phys 0x91CAB, 62B, 23 insns)
 * @address 91B6:014B (phys 0x91CAB, 62 bytes, 23 insns)
 * @ghidra void FUN_9000_1cab(void);
 * @calls dtex_91b6_010c(91B6:010C), dtex_93de_0000(93DE:0000)
 */
uint16_t dtex_91b6_014b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_far_call(cpu, 0x91B6U, 0x010CU); /* dtex_91b6_010c */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0102U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0225U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x028EU));
    { uint16_t _ea = (uint16_t)(0x1436U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x93DEU, 0x0000U); /* dtex_93de_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b6_0189 @ 91B6:0189 (phys 0x91CE9, 84B, 28 insns)
 * @address 91B6:0189 (phys 0x91CE9, 84 bytes, 28 insns)
 * @ghidra void FUN_9000_1ce9(void);
 * @calls dtex_93de_0000(93DE:0000)
 */
uint16_t dtex_91b6_0189(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x143AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x143EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x1442U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0290U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0225U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x029FU));
    { uint16_t _ea = (uint16_t)(0x1436U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x93DEU, 0x0000U); /* dtex_93de_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b6_01dd @ 91B6:01DD (phys 0x91D3D, 158B, 54 insns)
 * @address 91B6:01DD (phys 0x91D3D, 158 bytes, 54 insns)
 * @ghidra void FUN_9000_1d3d(undefined2 param_1,undefined4 param_2,int param_3);
 * @calls common_memcpy_ds(F9A4:0000)
 */
uint16_t dtex_91b6_01dd(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x1446U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x9U), (uint8_t)(B0_AL(cpu)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x144AU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, cpu->di));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1448U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_91D65:
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x000AU)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x000AU)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_91D65;
    { uint16_t _ea = (uint16_t)(0x1446U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x9U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)(B0_AL(cpu)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
L_91DA0:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x000BU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_91DD5;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
L_91DAB:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0005U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_91DD0;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1450U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x144CU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x144EU)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    goto L_91DAB;
L_91DD0:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    goto L_91DA0;
L_91DD5:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b6_027b @ 91B6:027B (phys 0x91DDB, 37B, 18 insns)
 * @address 91B6:027B (phys 0x91DDB, 37 bytes, 18 insns)
 * @ghidra void FUN_9000_1ddb(void);
 * @calls dtex_91b6_01dd(91B6:01DD)
 */
uint16_t dtex_91b6_027b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x14F0U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x91B6U, 0x01DDU); /* dtex_91b6_01dd */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x1452U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x168AU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->cs));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b6_02a0 @ 91B6:02A0 (phys 0x91E00, 206B, 63 insns)
 * @address 91B6:02A0 (phys 0x91E00, 206 bytes, 63 insns)
 * @ghidra void FUN_9000_1e00(void);
 * @calls common_str_copy(F98B:00A0), dtex_91b6_00a6(91B6:00A6), dtex_91b6_010c(91B6:010C), dtex_91b6_027b(91B6:027B), dtex_91b6_0842(91B6:0842), dtex_9452_060d(9452:060D), far_e206_0000(E206:0000), far_f0bb_01a7(F0BB:01A7)
 */
uint16_t dtex_91b6_02a0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x14D2U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x14D0U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1458U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1456U)));
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0x145AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x145EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1462U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x03U));
    { uint16_t _ea = (uint16_t)(0x143AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x143EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x1442U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x02A0U);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x1466U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF0BBU, 0x01A7U); /* far_f0bb_01a7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x142AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    b0_far_call(cpu, 0x91B6U, 0x010CU); /* dtex_91b6_010c */
    b0_far_call(cpu, 0x91B6U, 0x027BU); /* dtex_91b6_027b */
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1446U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1448U)));
    { uint16_t _ea = (uint16_t)(0x146AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x000BU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x91B6U, 0x0842U); /* dtex_91b6_0842 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_far_call(cpu, 0x91B6U, 0x00A6U); /* dtex_91b6_00a6 */
    b0_far_call(cpu, 0x9452U, 0x060DU); /* dtex_9452_060d */
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b6_036e @ 91B6:036E (phys 0x91ECE, 80B, 29 insns)
 * @address 91B6:036E (phys 0x91ECE, 80 bytes, 29 insns)
 * @ghidra void FUN_9000_1ece(void);
 * @calls dtex_9452_051b(9452:051B), far_e206_0000(E206:0000), far_f0bb_032a(F0BB:032A)
 */
uint16_t dtex_91b6_036e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x142AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x146EU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1470U)));
    { uint16_t _ea = (uint16_t)(0x146AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    b0_far_call(cpu, 0x9452U, 0x051BU); /* dtex_9452_051b */
    { uint16_t _ea = (uint16_t)(0x145EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b6_03be @ 91B6:03BE (phys 0x91F1E, 85B, 30 insns)
 * @address 91B6:03BE (phys 0x91F1E, 85 bytes, 30 insns)
 * @ghidra void FUN_9000_1f1e(void);
 * @calls dtex_93de_0000(93DE:0000)
 */
uint16_t dtex_91b6_03be(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x01C1U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x003FU));
    { uint16_t _ea = (uint16_t)(0x1436U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x93DEU, 0x0000U); /* dtex_93de_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0041U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0225U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0100U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x93DEU, 0x0000U); /* dtex_93de_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b6_0413 @ 91B6:0413 (phys 0x91F73, 208B, 18 insns)
 * @address 91B6:0413 (phys 0x91F73, 208 bytes, 18 insns)
 * @ghidra uint FUN_9000_1f73(undefined2 param_1,int param_2);
 */
uint16_t dtex_91b6_0413(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_91F87;
    goto L_9203D;
L_91F87:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x430U))); return cpu->ax;
L_9203D:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b6_04e3 @ 91B6:04E3 (phys 0x92043, 178B, 58 insns)
 * @address 91B6:04E3 (phys 0x92043, 178 bytes, 58 insns)
 * @ghidra void FUN_9000_2043(undefined2 param_1,undefined2 param_2,undefined2 param_3);
 * @calls common_str_copy(F98B:00A0), common_str_len(F98B:00E6), dtex_91b6_00b8(91B6:00B8), dtex_9420_0000(9420:0000)
 */
uint16_t dtex_91b6_04e3(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0012U));
    { uint16_t _ea = (uint16_t)(0x142AU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x1426U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U));
    b0_misc_op(cpu, "cdq ");
    b0_idiv16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x142EU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1430U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->dx));
    b0_far_call(cpu, 0x91B6U, 0x00B8U); /* dtex_91b6_00b8 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1426U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0037U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1436U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0002U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9420U, 0x0000U); /* dtex_9420_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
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
 * @brief dtex_91b6_0595 @ 91B6:0595 (phys 0x920F5, 74B, 29 insns)
 * @address 91B6:0595 (phys 0x920F5, 74 bytes, 29 insns)
 * @ghidra void FUN_9000_20f5(undefined2 param_1,undefined2 param_2,undefined2 param_3);
 * @calls dtex_9420_0000(9420:0000)
 */
uint16_t dtex_91b6_0595(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000EU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1436U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0xEU));
    b0_push(cpu, cpu->ax);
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
 * @brief dtex_91b6_05df @ 91B6:05DF (phys 0x9213F, 184B, 26 insns)
 * @address 91B6:05DF (phys 0x9213F, 184 bytes, 26 insns)
 * @ghidra void FUN_9000_213f(undefined2 param_1,undefined2 param_2,undefined2 param_3);
 * @calls dtex_91b6_04e3(91B6:04E3)
 */
uint16_t dtex_91b6_05df(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x1462U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_92159;
    goto L_921DB;
L_92159:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x602U))); return cpu->ax;
L_921DB:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x91B6U, 0x04E3U); /* dtex_91b6_04e3 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x1426U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0002U)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b6_0697 @ 91B6:0697 (phys 0x921F7, 48B, 20 insns)
 * @address 91B6:0697 (phys 0x921F7, 48 bytes, 20 insns)
 * @ghidra void FUN_9000_21f7(undefined2 param_1,int param_2);
 */
uint16_t dtex_91b6_0697(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_92209;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)((uint16_t)0x0000U));
    goto L_92214;
L_92209:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x000BU);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_92214;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)((uint16_t)0x000BU));
L_92214:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x1426U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b6_06c7 @ 91B6:06C7 (phys 0x92227, 190B, 64 insns)
 * @address 91B6:06C7 (phys 0x92227, 190 bytes, 64 insns)
 * @ghidra void FUN_9000_2227(void);
 * @calls common_str_copy(F98B:00A0), common_str_len(F98B:00E6), dtex_9420_0000(9420:0000)
 */
uint16_t dtex_91b6_06c7(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0014U));
    { uint16_t _ea = (uint16_t)(0x142AU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x1426U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0006U));
    b0_misc_op(cpu, "cdq ");
    b0_idiv16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x142EU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1430U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)), cpu->ax)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x14U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint8_t)((uint8_t)0x3AU));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint8_t)((uint8_t)0x20U));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1488U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1486U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0003U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1426U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1436U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0002U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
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
 * @brief dtex_91b6_0785 @ 91B6:0785 (phys 0x922E5, 138B, 46 insns)
 * @address 91B6:0785 (phys 0x922E5, 138 bytes, 46 insns)
 * @ghidra void FUN_9000_22e5(undefined2 param_1,char *param_2);
 */
uint16_t dtex_91b6_0785(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_922F7:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x000BU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9235E;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x20U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9235E;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x7EU);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_9235E;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x144AU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x1446U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1448U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint8_t)(B0_AL(cpu)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1450U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x144CU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x144EU)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint8_t)(B0_AL(cpu)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x148AU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x148CU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    goto L_922F7;
L_9235E:
    { uint16_t _ea = (uint16_t)(0x148AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b6_080f @ 91B6:080F (phys 0x9236F, 51B, 24 insns)
 * @address 91B6:080F (phys 0x9236F, 51 bytes, 24 insns)
 * @ghidra void FUN_9000_236f(undefined2 param_1,char *param_2);
 */
uint16_t dtex_91b6_080f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
L_92374:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (B0_ZF(cpu)) goto L_9239E;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x41U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_92393;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x46U);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_92393;
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(b0_add8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x20U)));
L_92389:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    goto L_92374;
L_92393:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x20U);
    if (!B0_ZF(cpu)) goto L_92389;
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
L_9239E:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b6_0842 @ 91B6:0842 (phys 0x923A2, 358B, 121 insns)
 * @address 91B6:0842 (phys 0x923A2, 358 bytes, 121 insns)
 * @ghidra void FUN_9000_23a2(undefined2 param_1,int param_2);
 * @calls dmm_987e_0000(987E:0000), dmm_988d_0000(988D:0000)
 */
uint16_t dtex_91b6_0842(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0012U));
    { uint16_t _ea = (uint16_t)(0x1442U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->si)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x148EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1490U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1446U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1448U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x1452U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
L_923E2:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_923ED;
    goto L_92502;
L_923ED:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x17A2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1492U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x17BCU));
    cpu->dx = (uint16_t)(cpu->cs);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0001U));
L_9241A:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (!B0_ZF(cpu)) goto L_92425;
    goto L_924C8;
L_92425:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9242E;
    goto L_924C8;
L_9242E:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (B0_ZF(cpu)) goto L_924B3;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_924B3;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si + 0x9U)));
    (void)b0_sub8(cpu, B0_AL(cpu), b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    if (!B0_ZF(cpu)) goto L_924AD;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x32U);
    if (B0_ZF(cpu)) goto L_9242E;
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x32U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, cpu->si);
    b0_far_call(cpu, 0x988DU, 0x0000U); /* dmm_988d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_misc_op(cpu, "cwde ");
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x003CU);
    if (B0_ZF(cpu)) goto L_92481;
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x003EU);
    if (B0_ZF(cpu)) goto L_924A1;
    goto L_9242E;
L_92481:
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1496U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1494U)));
L_9248B:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0x987EU, 0x0000U); /* dmm_987e_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    goto L_9242E;
L_924A1:
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x149AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1498U)));
    goto L_9248B;
L_924AD:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)))));
    goto L_9242E;
L_924B3:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0006U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->dx));
    goto L_9241A;
L_924C8:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_924F7;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x32U);
    if (!B0_ZF(cpu)) goto L_924F7;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x9U)), (uint8_t)0x20U);
    if (B0_ZF(cpu)) goto L_924F7;
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x31U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, cpu->di);
    b0_far_call(cpu, 0x988DU, 0x0000U); /* dmm_988d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_924F7:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x000AU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0006U)));
    goto L_923E2;
L_92502:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b6_09a8 @ 91B6:09A8 (phys 0x92508, 1149B, 95 insns)
 * @address 91B6:09A8 (phys 0x92508, 1149 bytes, 95 insns)
 * @ghidra undefined1 * FUN_9000_2508(undefined2 param_1,int param_2,undefined1 *param_3,undefined2 param_4);
 * @calls diag_draw_polygons(82B5:0000), dtex_91b6_01dd(91B6:01DD), dtex_91b6_027b(91B6:027B), dtex_91b6_03be(91B6:03BE), dtex_91b6_0785(91B6:0785), dtex_91b6_0842(91B6:0842), dtex_9452_0554(9452:0554), dtex_9452_05b7(9452:05B7)
 */
uint16_t dtex_91b6_09a8(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x149CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_9251F:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x000AU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_92540;
    { uint16_t _ea = (uint16_t)(0x1494U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    { uint16_t _ea = (uint16_t)(0x1498U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_9251F;
L_92540:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x5U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0007U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_92551;
    goto L_928BB;
L_92551:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x9FAU))); return cpu->ax;
L_928BB:
    { uint16_t _ea = (uint16_t)(0x14BCU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    (void)b0_sub8(cpu, B0_AL(cpu), b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x5U)));
    if (B0_ZF(cpu)) goto L_928D1;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x000AU);
    if (!B0_ZF(cpu)) goto L_928D7;
L_928D1:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0008U);
    if (!B0_ZF(cpu)) goto L_92947;
L_928D7:
    b0_far_call(cpu, 0x91B6U, 0x03BEU); /* dtex_91b6_03be */
    { uint16_t _ea = (uint16_t)(0x145AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9290A;
    b0_far_call(cpu, 0x9452U, 0x0554U); /* dtex_9452_0554 */
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x14D4U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x82B5U, 0x0000U); /* diag_draw_polygons */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x9452U, 0x05B7U); /* dtex_9452_05b7 */
    { uint16_t _ea = (uint16_t)(0x145AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_9290A:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0008U);
    if (!B0_ZF(cpu)) goto L_92940;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x15EAU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x91B6U, 0x01DDU); /* dtex_91b6_01dd */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x91B6U, 0x0785U); /* dtex_91b6_0785 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x1452U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x171AU));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->cs));
    goto L_92966;
L_92940:
    b0_far_call(cpu, 0x91B6U, 0x027BU); /* dtex_91b6_027b */
    goto L_92966;
L_92947:
    { uint16_t _ea = (uint16_t)(0x14BCU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    (void)b0_sub8(cpu, B0_AL(cpu), b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x5U)));
    if (!B0_ZF(cpu)) goto L_92966;
    { uint16_t _ea = (uint16_t)(0x1446U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0xD0U), (uint8_t)((uint8_t)0x31U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0xDAU), (uint8_t)((uint8_t)0x31U));
L_92966:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x14BCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si + 0x5U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0x91B6U, 0x0842U); /* dtex_91b6_0842 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b6_0e25 @ 91B6:0E25 (phys 0x92985, 103B, 39 insns)
 * @address 91B6:0E25 (phys 0x92985, 103 bytes, 39 insns)
 * @ghidra void FUN_9000_2985(undefined2 param_1,undefined2 param_2,undefined2 param_3);
 * @calls common_str_copy(F98B:00A0), dtex_919a_00c1(919A:00C1), dtex_91b6_05df(91B6:05DF), dtex_91b6_09a8(91B6:09A8)
 */
uint16_t dtex_91b6_0e25(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0012U));
    { uint16_t _ea = (uint16_t)(0x1442U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->si)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x148EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1490U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000BU);
    if (!B0_ZF(cpu)) goto L_929E6;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x91B6U, 0x05DFU); /* dtex_91b6_05df */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint8_t)((uint8_t)0xFBU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xDU), (uint8_t)((uint8_t)0x07U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x12U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x91B6U, 0x09A8U); /* dtex_91b6_09a8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_far_call(cpu, 0x919AU, 0x00C1U); /* dtex_919a_00c1 */
L_929E6:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b6_0e8c @ 91B6:0E8C (phys 0x929EC, 100B, 41 insns)
 * @address 91B6:0E8C (phys 0x929EC, 100 bytes, 41 insns)
 * @ghidra undefined2 FUN_9000_29ec(undefined2 param_1,int param_2,int param_3);
 */
uint16_t dtex_91b6_0e8c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x17A2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1492U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x17BCU));
    cpu->dx = (uint16_t)(cpu->cs);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_92A0E:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (B0_ZF(cpu)) goto L_92A47;
L_92A24:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x00U);
    if (B0_ZF(cpu)) goto L_92A41;
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_misc_op(cpu, "cwde ");
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!B0_ZF(cpu)) goto L_92A3C;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    goto L_92A4A;
L_92A3C:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    goto L_92A24;
L_92A41:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0006U)));
    goto L_92A0E;
L_92A47:
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
L_92A4A:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b6_0ef0 @ 91B6:0EF0 (phys 0x92A50, 469B, 47 insns)
 * @address 91B6:0EF0 (phys 0x92A50, 469 bytes, 47 insns)
 * @ghidra void FUN_9000_2a50(void);
 * @calls common_str_copy(F98B:00A0), common_str_len(F98B:00E6), dmm_9829_0000(9829:0000)
 */
uint16_t dtex_91b6_0ef0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x14BCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0005U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_92A74;
    goto L_92BC0;
L_92A74:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xF1DU))); return cpu->ax;
L_92BC0:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_92BCC;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_92C1F;
L_92BCC:
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9829U, 0x0000U); /* dmm_9829_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_92BEA;
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1496U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1494U)));
    goto L_92BF4;
L_92BEA:
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x149AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1498U)));
L_92BF4:
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1488U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1486U)));
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1488U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1486U)));
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x1442U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
L_92C1F:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b6_10c5 @ 91B6:10C5 (phys 0x92C25, 445B, 48 insns)
 * @address 91B6:10C5 (phys 0x92C25, 445 bytes, 48 insns)
 * @ghidra void FUN_9000_2c25(void);
 * @calls far_e082_0000(E082:0000)
 */
uint16_t dtex_91b6_10c5(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000EU));
    { uint16_t _ea = (uint16_t)(0x1442U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x1486U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->es, (uint16_t)(cpu->si))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ss);
    cpu->dx = (uint16_t)(b0_pop(cpu));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x14BCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0006U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_92C5A;
    goto L_92DA7;
L_92C5A:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x1103U))); return cpu->ax;
L_92DA7:
    { uint16_t _ea = (uint16_t)(0x149CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_92DDC;
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint8_t)((uint8_t)0xFBU));
    { uint16_t _ea = (uint16_t)(0x14BCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x5U), (uint8_t)(B0_AL(cpu)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x149CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xE082U, 0x0000U); /* far_e082_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_92DDC:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b6_1282 @ 91B6:1282 (phys 0x92DE2, 26B, 13 insns)
 * @address 91B6:1282 (phys 0x92DE2, 26 bytes, 13 insns)
 * @ghidra void FUN_9000_2de2(void);
 * @calls dtex_91b6_0189(91B6:0189), dtex_91b6_0842(91B6:0842)
 */
uint16_t dtex_91b6_1282(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_far_call(cpu, 0x91B6U, 0x0189U); /* dtex_91b6_0189 */
    cpu->ax = (uint16_t)((uint16_t)0x000BU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x91B6U, 0x0842U); /* dtex_91b6_0842 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_91b6_129c @ 91B6:129C (phys 0x92DFC, 389B, 63 insns)
 * @address 91B6:129C (phys 0x92DFC, 389 bytes, 63 insns)
 * @ghidra void FUN_9000_2dfc(undefined2 param_1,int param_2);
 * @calls dtex_91b6_0595(91B6:0595), dtex_91b6_0842(91B6:0842), dtex_91b6_0e8c(91B6:0E8C)
 */
uint16_t dtex_91b6_129c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->bx = (uint16_t)((uint16_t)0x12B9U);
    cpu->cx = (uint16_t)((uint16_t)0x0004U);
L_92E0B:
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    if ((--cpu->cx, cpu->cx != 0U && !B0_ZF(cpu))) goto L_92E0B;
    if (B0_ZF(cpu)) goto L_92E17;
    goto L_92EEE;
L_92E17:
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x8U))); return cpu->ax;
L_92EEE:
    { uint16_t _ea = (uint16_t)(0x1442U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x1486U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->es, (uint16_t)(cpu->si))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x143EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x143AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x91B6U, 0x0595U); /* dtex_91b6_0595 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x1442U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->si)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x148EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1490U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x91B6U, 0x0E8CU); /* dtex_91b6_0e8c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x14A8U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x1442U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_92F70;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x91B6U, 0x0E8CU); /* dtex_91b6_0e8c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_92F6B;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0009U));
    goto L_92F70;
L_92F6B:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x000CU));
L_92F70:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0x91B6U, 0x0842U); /* dtex_91b6_0842 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_935f_0000 @ 935F:0000 (phys 0x935F0, 142B, 47 insns)
 * @address 935F:0000 (phys 0x935F0, 142 bytes, 47 insns)
 * @ghidra int FUN_9000_35f0(undefined2 param_1,int param_2,int param_3);
 */
uint16_t dtex_935f_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x000BU);
    if (!B0_ZF(cpu)) goto L_93629;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0006U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_93676;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x22U))); return cpu->ax;
L_93629:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x8EU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x90U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_93639:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_93676;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_93670;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_93670;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_93670;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_93670;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x32U);
    if (B0_ZF(cpu)) goto L_93667;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_93676;
L_93667:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x9U)));
    b0_misc_op(cpu, "cwde ");
    goto L_93678;
L_93670:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x000AU)));
    goto L_93639;
L_93676:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_93678:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9369_0000 @ 9369:0000 (phys 0x93690, 113B, 37 insns)
 * @address 9369:0000 (phys 0x93690, 113 bytes, 37 insns)
 * @ghidra uint FUN_9000_3690(undefined2 param_1,uint param_2);
 */
uint16_t dtex_9369_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0048U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0009U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_936C0;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x1CU))); return cpu->ax;
L_936C0:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x72U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x74U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_936D0:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_936F9;
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x9U)));
    b0_misc_op(cpu, "cwde ");
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!B0_ZF(cpu)) goto L_936F3;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x32U);
    if (B0_ZF(cpu)) goto L_936EE;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_936F9;
L_936EE:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    goto L_936FB;
L_936F3:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x000AU)));
    goto L_936D0;
L_936F9:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_936FB:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9371_0000 @ 9371:0000 (phys 0x93710, 98B, 37 insns)
 * @address 9371:0000 (phys 0x93710, 98 bytes, 37 insns)
 * @ghidra void FUN_9000_3710(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5,undefined4 param_6);
 * @calls dss_81ed_0000(81ED:0000), dtex_93bc_0000(93BC:0000)
 */
uint16_t dtex_9371_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(B0_AL(cpu)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x16U);
    if (!B0_ZF(cpu)) goto L_9375B;
    { uint16_t _ea = (uint16_t)(0x62U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9375B;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0003U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x66U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x7U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)));
    b0_push(cpu, cpu->si);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x93BCU, 0x0000U); /* dtex_93bc_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    goto L_9376C;
L_9375B:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81EDU, 0x0000U); /* dss_81ed_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_9376C:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9378_0000 @ 9378:0000 (phys 0x93780, 209B, 28 insns)
 * @address 9378:0000 (phys 0x93780, 209 bytes, 28 insns)
 * @ghidra void FUN_9000_3780(undefined2 param_1,int param_2);
 * @calls dtex_91b6_129c(91B6:129C), dtex_94f2_0000(94F2:0000)
 */
uint16_t dtex_9378_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xD2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x116U)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_9379D;
    cpu->ax = (uint16_t)((uint16_t)0x001BU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x94F2U, 0x0000U); /* dtex_94f2_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_9379D:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->bx = (uint16_t)((uint16_t)0x0034U);
    cpu->cx = (uint16_t)((uint16_t)0x001DU);
L_937A6:
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    if ((--cpu->cx, cpu->cx != 0U && !B0_ZF(cpu))) goto L_937A6;
    if (B0_ZF(cpu)) goto L_937B2;
    goto L_93842;
L_937B2:
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x3AU))); return cpu->ax;
L_93842:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x91B6U, 0x129CU); /* dtex_91b6_129c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9386_0000 @ 9386:0000 (phys 0x93860, 104B, 27 insns)
 * @address 9386:0000 (phys 0x93860, 104 bytes, 27 insns)
 * @ghidra void FUN_9000_3860(undefined2 param_1,int param_2);
 * @calls dtex_91b6_129c(91B6:129C), dtex_94f2_0000(94F2:0000)
 */
uint16_t dtex_9386_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x68U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x116U)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_9387D;
    cpu->ax = (uint16_t)((uint16_t)0x001BU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x94F2U, 0x0000U); /* dtex_94f2_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_9387D:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->bx = (uint16_t)((uint16_t)0x0031U);
    cpu->cx = (uint16_t)((uint16_t)0x0006U);
L_93886:
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    if ((--cpu->cx, cpu->cx != 0U && !B0_ZF(cpu))) goto L_93886;
    if (!B0_ZF(cpu)) goto L_938B9;
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xCU))); return cpu->ax;
L_938B9:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x91B6U, 0x129CU); /* dtex_91b6_129c */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_938d_0000 @ 938D:0000 (phys 0x938D0, 572B, 78 insns)
 * @address 938D:0000 (phys 0x938D0, 572 bytes, 78 insns)
 * @ghidra int FUN_9000_38d0(undefined2 param_1,int param_2,uint *param_3);
 * @calls far_e082_0000(E082:0000), far_e0b7_005e(E0B7:005E)
 */
uint16_t dtex_938d_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0032U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x00FBU);
    if (!B0_ZF(cpu)) goto L_938E8;
    goto L_93A26;
L_938E8:
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x00FEU);
    if (B0_ZF(cpu)) goto L_938F8;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x02B5U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    goto L_93AFA;
L_938F8:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x5U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_93909;
    goto L_939E7;
L_93909:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x42U))); return cpu->ax;
L_939E7:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0244U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE0B7U, 0x005EU); /* far_e0b7_005e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint8_t)((uint8_t)0xFEU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x5U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x27U), (uint8_t)(B0_AL(cpu)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint8_t)((uint8_t)0x03U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2CU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE082U, 0x0000U); /* far_e082_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_93B06;
L_93A26:
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2EU), (uint8_t)((uint8_t)0xFBU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x5U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2DU), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x5U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x000BU);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_93A41;
    goto L_93AF2;
L_93A41:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x17AU))); return cpu->ax;
L_93AF2:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x028DU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
L_93AFA:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xE0B7U, 0x005EU); /* far_e0b7_005e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_93B06:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_93bc_0000 @ 93BC:0000 (phys 0x93BC0, 421B, 140 insns)
 * @address 93BC:0000 (phys 0x93BC0, 421 bytes, 140 insns)
 * @ghidra void FUN_9000_3bc0(undefined2 param_1,int param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5,char *param_6,undefined2 param_7);
 * @calls dss_81a8_0000(81A8:0000), dss_81ab_0000(81AB:0000), dss_81c5_0000(81C5:0000), dss_81e2_0000(81E2:0000), dss_8210_0000(8210:0000)
 */
uint16_t dtex_93bc_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002CU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81C5U, 0x0000U); /* dss_81c5_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x12U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81ABU, 0x0000U); /* dss_81ab_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_93C12;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x000BU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x12U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x14U), (uint16_t)(cpu->dx));
L_93C12:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0003U);
    if (!B0_ZF(cpu)) goto L_93C2C;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x5U)), (uint8_t)0x03U);
    if (!B0_ZF(cpu)) goto L_93C2C;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_far_call(cpu, 0x8210U, 0x0000U); /* dss_8210_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_93C2C:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x2AU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint8_t)(B0_AL(cpu)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x1U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x3U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1FU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1DU), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x5U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x7U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1BU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x19U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x9U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xBU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x17U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x15U), (uint16_t)(cpu->dx));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x22U)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x81A8U, 0x0000U); /* dss_81a8_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(0x1A6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xB2U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2BU), (uint8_t)(B0_AL(cpu)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2BU)), (uint8_t)0x33U);
    if (B0_ZF(cpu)) goto L_93C89;
    goto L_93D20;
L_93C89:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_93CDC;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xBCU)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_93CDC;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xC6U)), (uint8_t)0x32U);
    if (!B0_ZF(cpu)) goto L_93CDC;
    { uint16_t _ea = (uint16_t)(0x1AAU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1B2U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x1AEU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1B0U)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x17U)), (uint8_t)0x34U);
    if (B0_ZF(cpu)) goto L_93CDC;
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1B2U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x1AEU))));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x20U);
    if (!B0_ZF(cpu)) goto L_93CDC;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x26U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x9U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x21U), (uint16_t)(cpu->ax));
    goto L_93D2B;
L_93CDC:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)), (uint8_t)0x01U);
    if (!B0_ZF(cpu)) goto L_93CF3;
    { uint16_t _ea = (uint16_t)(0x1B4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_93CF3;
L_93CEC:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x21U), (uint16_t)((uint16_t)0x0001U));
    goto L_93D2B;
L_93CF3:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)), (uint8_t)0x01U);
    if (!B0_ZF(cpu)) goto L_93D0E;
    { uint16_t _ea = (uint16_t)(0x1B4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_93D0E;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x21U)), (uint16_t)0xFFFFU);
    if (!B0_CF(cpu)) goto L_93D0E;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x21U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x21U)))));
    goto L_93D2B;
L_93D0E:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)), (uint8_t)0x01U);
    if (B0_ZF(cpu)) goto L_93D2B;
    { uint16_t _ea = (uint16_t)(0x1B4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_93D2B;
    goto L_93D26;
L_93D20:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)), (uint8_t)0x01U);
    if (B0_ZF(cpu)) goto L_93CEC;
L_93D26:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x21U), (uint16_t)((uint16_t)0x0000U));
L_93D2B:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81E2U, 0x0000U); /* dss_81e2_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    { uint16_t _ea = (uint16_t)(0x1A6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xD0U)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_93D5F;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2CU)), (uint8_t)0x01U);
    if (!B0_ZF(cpu)) goto L_93D5F;
    { uint16_t _ea = (uint16_t)(0x1B8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0003U));
L_93D5F:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_93d8_0000 @ 93D8:0000 (phys 0x93D80, 88B, 17 insns)
 * @address 93D8:0000 (phys 0x93D80, 88 bytes, 17 insns)
 * @ghidra void FUN_9000_3d80(void);
 */
uint16_t dtex_93d8_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    { uint16_t _ea = (uint16_t)(0x58U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_93DD2;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x1DU))); return cpu->ax;
L_93DD2:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_93de_0000 @ 93DE:0000 (phys 0x93DE0, 204B, 22 insns)
 * @address 93DE:0000 (phys 0x93DE0, 204 bytes, 22 insns)
 * @ghidra void FUN_9000_3de0(undefined2 param_1,undefined2 ***param_2);
 * @calls dmm_9737_06ac(9737:06AC)
 */
uint16_t dtex_93de_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0012U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9737U, 0x06ACU); /* dmm_9737_06ac */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_93E04;
    goto L_93EA6;
L_93E04:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x2DU))); return cpu->ax;
L_93EA6:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_93de_00cc @ 93DE:00CC (phys 0x93EAC, 48B, 23 insns)
 * @address 93DE:00CC (phys 0x93EAC, 48 bytes, 23 insns)
 * @ghidra void FUN_9000_3eac(void);
 * @calls dtex_9452_00e8(9452:00E8), dtex_9452_0427(9452:0427)
 */
uint16_t dtex_93de_00cc(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x01C4U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x00E8U); /* dtex_9452_00e8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x01C8U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x00E8U); /* dtex_9452_00e8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_far_call(cpu, 0x9452U, 0x0427U); /* dtex_9452_0427 */
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_93de_00fc @ 93DE:00FC (phys 0x93EDC, 189B, 77 insns)
 * @address 93DE:00FC (phys 0x93EDC, 189 bytes, 77 insns)
 * @ghidra void FUN_9000_3edc(undefined2 param_1,int param_2,int param_3,int param_4,int param_5);
 * @calls common_memcpy_ds(F9A4:0000), dtex_9452_0000(9452:0000), dtex_9452_0118(9452:0118)
 */
uint16_t dtex_93de_00fc(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_misc_op(cpu, "cdq ");
    b0_idiv16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1BCU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_misc_op(cpu, "cdq ");
    b0_idiv16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1C2U)));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)((uint16_t)0x002BU);
    cpu->di = (uint16_t)(b0_sub16(cpu, cpu->di, cpu->si));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x1BEU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1C0U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    b0_misc_op(cpu, "cdq ");
    b0_idiv16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1C2U)));
    cpu->si = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)((uint16_t)0x002BU);
    cpu->di = (uint16_t)(b0_sub16(cpu, cpu->di, cpu->si));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x1BEU))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    b0_misc_op(cpu, "cdq ");
    b0_idiv16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1BCU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
L_93F44:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_93F93;
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_far_call(cpu, 0x9452U, 0x0000U); /* dtex_9452_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
L_93F76:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)))));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_93F8E;
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x0118U); /* dtex_9452_0118 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_93F76;
L_93F8E:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_93F44;
L_93F93:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_93fb_0000 @ 93FB:0000 (phys 0x93FB0, 511B, 18 insns)
 * @address 93FB:0000 (phys 0x93FB0, 511 bytes, 18 insns)
 * @ghidra void FUN_9000_3fb0(void);
 */
uint16_t dtex_93fb_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x003AU));
    { uint16_t _ea = (uint16_t)(0x200U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_93FC7;
    goto L_941A9;
L_93FC7:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x20U))); return cpu->ax;
L_941A9:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9420_0000 @ 9420:0000 (phys 0x94200, 447B, 24 insns)
 * @address 9420:0000 (phys 0x94200, 447 bytes, 24 insns)
 * @ghidra void FUN_9000_4200(undefined2 param_1,undefined1 *param_2);
 * @calls dmm_9737_05ab(9737:05AB)
 */
uint16_t dtex_9420_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x005CU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9737U, 0x05ABU); /* dmm_9737_05ab */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_9422A;
    goto L_943B9;
L_9422A:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x33U))); return cpu->ax;
L_943B9:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9420_01bf @ 9420:01BF (phys 0x943BF, 85B, 38 insns)
 * @address 9420:01BF (phys 0x943BF, 85 bytes, 38 insns)
 * @ghidra void FUN_9000_43bf(void);
 * @calls common_memcpy_ds(F9A4:0000), dtex_9452_0000(9452:0000), dtex_9452_0118(9452:0118)
 */
uint16_t dtex_9420_01bf(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_943CA:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9440E;
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0xAU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_far_call(cpu, 0x9452U, 0x0000U); /* dtex_9452_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x0118U); /* dtex_9452_0118 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xEU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_943CA;
L_9440E:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9420_0214 @ 9420:0214 (phys 0x94414, 60B, 27 insns)
 * @address 9420:0214 (phys 0x94414, 60 bytes, 27 insns)
 * @ghidra void FUN_9000_4414(void);
 * @calls common_memcpy_ds(F9A4:0000), dtex_9452_0000(9452:0000), dtex_9452_00e8(9452:00E8)
 */
uint16_t dtex_9420_0214(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0xAU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_far_call(cpu, 0x9452U, 0x0000U); /* dtex_9452_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_far_call(cpu, 0x9452U, 0x00E8U); /* dtex_9452_00e8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9420_0250 @ 9420:0250 (phys 0x94450, 85B, 14 insns)
 * @address 9420:0250 (phys 0x94450, 85 bytes, 14 insns)
 * @ghidra uint FUN_9000_4450(undefined2 param_1,uint param_2);
 */
uint16_t dtex_9420_0250(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0005U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_944A1;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x266U))); return cpu->ax;
L_944A1:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_0000 @ 9452:0000 (phys 0x94520, 128B, 52 insns)
 * @address 9452:0000 (phys 0x94520, 128 bytes, 52 insns)
 * @ghidra void FUN_9000_4520(undefined2 param_1,undefined2 param_2,undefined2 param_3);
 * @calls dtex_9452_0080(9452:0080), dtex_9452_00e8(9452:00E8), dtex_9452_0118(9452:0118)
 */
uint16_t dtex_9452_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9452U, 0x0080U); /* dtex_9452_0080 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_far_call(cpu, 0x9452U, 0x0080U); /* dtex_9452_0080 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x001BU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x0118U); /* dtex_9452_0118 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x005BU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x0118U); /* dtex_9452_0118 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x00E8U); /* dtex_9452_00e8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x003BU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x0118U); /* dtex_9452_0118 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x00E8U); /* dtex_9452_00e8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0066U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x0118U); /* dtex_9452_0118 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_0080 @ 9452:0080 (phys 0x945A0, 104B, 41 insns)
 * @address 9452:0080 (phys 0x945A0, 104 bytes, 41 insns)
 * @ghidra void FUN_9000_45a0(undefined2 param_1,uint param_2,char *param_3);
 */
uint16_t dtex_9452_0080(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_945B3:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0002U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_945C7;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xCU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_945B3;
L_945C7:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
L_945CD:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_94602;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->dx = (uint16_t)(b0_sub16(cpu, cpu->dx, cpu->dx));
    b0_div16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x972U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xCU), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)))));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0030U));
    b0_misc_op(cpu, "cwde ");
    cpu->cx = (uint16_t)(cpu->ax);
    B0_SET_LO(cpu->ax, B0_CL(cpu));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->dx = (uint16_t)(b0_sub16(cpu, cpu->dx, cpu->dx));
    b0_div16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x972U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    goto L_945CD;
L_94602:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_00e8 @ 9452:00E8 (phys 0x94608, 48B, 23 insns)
 * @address 9452:00E8 (phys 0x94608, 48 bytes, 23 insns)
 * @ghidra void FUN_9000_4608(undefined2 param_1,char *param_2,int param_3);
 * @calls dtex_9452_0118(9452:0118)
 */
uint16_t dtex_9452_00e8(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_94613:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_94632;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x0118U); /* dtex_9452_0118 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_94613;
L_94632:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_0118 @ 9452:0118 (phys 0x94638, 51B, 24 insns)
 * @address 9452:0118 (phys 0x94638, 51 bytes, 24 insns)
 * @ghidra void FUN_9000_4638(undefined2 param_1,undefined2 param_2);
 * @calls common_io_in8_ptr(E07E:0000), common_io_out8(E07F:0000)
 */
uint16_t dtex_9452_0118(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
L_9463E:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    (void)b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x000CU);
    if (B0_ZF(cpu)) goto L_9463E;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)((uint16_t)0x4206U);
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
 * @brief dtex_9452_014b @ 9452:014B (phys 0x9466B, 26B, 15 insns)
 * @address 9452:014B (phys 0x9466B, 26 bytes, 15 insns)
 * @ghidra void FUN_9000_466b(void);
 * @calls dtex_9452_00e8(9452:00E8)
 */
uint16_t dtex_9452_014b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0984U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x00E8U); /* dtex_9452_00e8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_0165 @ 9452:0165 (phys 0x94685, 75B, 31 insns)
 * @address 9452:0165 (phys 0x94685, 75 bytes, 31 insns)
 * @ghidra void FUN_9000_4685(void);
 * @calls common_memcpy_ds(F9A4:0000), dtex_9420_0250(9420:0250), dtex_9452_0000(9452:0000), dtex_9452_014b(9452:014B)
 */
uint16_t dtex_9452_0165(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9420U, 0x0250U); /* dtex_9420_0250 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_far_call(cpu, 0x9452U, 0x0000U); /* dtex_9452_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_far_call(cpu, 0x9452U, 0x014BU); /* dtex_9452_014b */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_01b0 @ 9452:01B0 (phys 0x946D0, 33B, 16 insns)
 * @address 9452:01B0 (phys 0x946D0, 33 bytes, 16 insns)
 * @ghidra void FUN_9000_46d0(undefined2 param_1,undefined2 param_2);
 * @calls dtex_9452_0708(9452:0708), dtex_9452_078f(9452:078F)
 */
uint16_t dtex_9452_01b0(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0989U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x078FU); /* dtex_9452_078f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9452U, 0x0708U); /* dtex_9452_0708 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_01d1 @ 9452:01D1 (phys 0x946F1, 69B, 28 insns)
 * @address 9452:01D1 (phys 0x946F1, 69 bytes, 28 insns)
 * @ghidra void FUN_9000_46f1(undefined2 param_1,undefined2 param_2,undefined2 param_3);
 * @calls dtex_9452_01b0(9452:01B0), dtex_9452_0634(9452:0634), dtex_9452_078f(9452:078F)
 */
uint16_t dtex_9452_01d1(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x974U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_94732;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x098DU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x078FU); /* dtex_9452_078f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9452U, 0x0634U); /* dtex_9452_0634 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_94732:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_0216 @ 9452:0216 (phys 0x94736, 69B, 28 insns)
 * @address 9452:0216 (phys 0x94736, 69 bytes, 28 insns)
 * @ghidra void FUN_9000_4736(undefined2 param_1,undefined2 param_2,undefined2 param_3);
 * @calls dtex_9452_01b0(9452:01B0), dtex_9452_0634(9452:0634), dtex_9452_078f(9452:078F)
 */
uint16_t dtex_9452_0216(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x974U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_94777;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0991U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x078FU); /* dtex_9452_078f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9452U, 0x0634U); /* dtex_9452_0634 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_94777:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_025b @ 9452:025B (phys 0x9477B, 56B, 24 insns)
 * @address 9452:025B (phys 0x9477B, 56 bytes, 24 insns)
 * @ghidra void FUN_9000_477b(undefined2 param_1,undefined2 param_2);
 * @calls dtex_9452_01b0(9452:01B0), dtex_9452_0708(9452:0708), dtex_9452_078f(9452:078F)
 */
uint16_t dtex_9452_025b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0995U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x078FU); /* dtex_9452_078f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9452U, 0x0708U); /* dtex_9452_0708 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_0293 @ 9452:0293 (phys 0x947B3, 56B, 24 insns)
 * @address 9452:0293 (phys 0x947B3, 56 bytes, 24 insns)
 * @ghidra void FUN_9000_47b3(undefined2 param_1,undefined2 param_2);
 * @calls dtex_9452_01b0(9452:01B0), dtex_9452_0708(9452:0708), dtex_9452_078f(9452:078F)
 */
uint16_t dtex_9452_0293(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0999U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x078FU); /* dtex_9452_078f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9452U, 0x0708U); /* dtex_9452_0708 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_02cb @ 9452:02CB (phys 0x947EB, 56B, 24 insns)
 * @address 9452:02CB (phys 0x947EB, 56 bytes, 24 insns)
 * @ghidra void FUN_9000_47eb(undefined2 param_1,undefined2 param_2);
 * @calls dtex_9452_01b0(9452:01B0), dtex_9452_0708(9452:0708), dtex_9452_078f(9452:078F)
 */
uint16_t dtex_9452_02cb(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x099DU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x078FU); /* dtex_9452_078f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9452U, 0x0708U); /* dtex_9452_0708 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_0303 @ 9452:0303 (phys 0x94823, 78B, 30 insns)
 * @address 9452:0303 (phys 0x94823, 78 bytes, 30 insns)
 * @ghidra void FUN_9000_4823(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4);
 * @calls dtex_9452_01b0(9452:01B0), dtex_9452_0708(9452:0708), dtex_9452_078f(9452:078F)
 */
uint16_t dtex_9452_0303(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09A1U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x078FU); /* dtex_9452_078f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9452U, 0x0708U); /* dtex_9452_0708 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_far_call(cpu, 0x9452U, 0x0708U); /* dtex_9452_0708 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_far_call(cpu, 0x9452U, 0x0708U); /* dtex_9452_0708 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_0351 @ 9452:0351 (phys 0x94871, 101B, 37 insns)
 * @address 9452:0351 (phys 0x94871, 101 bytes, 37 insns)
 * @ghidra void FUN_9000_4871(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5);
 * @calls dtex_9452_01b0(9452:01B0), dtex_9452_0708(9452:0708), dtex_9452_078f(9452:078F)
 */
uint16_t dtex_9452_0351(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09A5U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x078FU); /* dtex_9452_078f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x0708U); /* dtex_9452_0708 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9452U, 0x0708U); /* dtex_9452_0708 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_far_call(cpu, 0x9452U, 0x0708U); /* dtex_9452_0708 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_far_call(cpu, 0x9452U, 0x0708U); /* dtex_9452_0708 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_far_call(cpu, 0x9452U, 0x0708U); /* dtex_9452_0708 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_03b6 @ 9452:03B6 (phys 0x948D6, 113B, 41 insns)
 * @address 9452:03B6 (phys 0x948D6, 113 bytes, 41 insns)
 * @ghidra void FUN_9000_48d6(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5);
 * @calls dtex_9452_01b0(9452:01B0), dtex_9452_0708(9452:0708), dtex_9452_078f(9452:078F)
 */
uint16_t dtex_9452_03b6(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09A9U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x078FU); /* dtex_9452_078f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x0708U); /* dtex_9452_0708 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x0708U); /* dtex_9452_0708 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9452U, 0x0708U); /* dtex_9452_0708 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_far_call(cpu, 0x9452U, 0x0708U); /* dtex_9452_0708 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_far_call(cpu, 0x9452U, 0x0708U); /* dtex_9452_0708 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_far_call(cpu, 0x9452U, 0x0708U); /* dtex_9452_0708 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_0427 @ 9452:0427 (phys 0x94947, 55B, 24 insns)
 * @address 9452:0427 (phys 0x94947, 55 bytes, 24 insns)
 * @ghidra void FUN_9000_4947(void);
 * @calls dtex_9452_01b0(9452:01B0), dtex_9452_078f(9452:078F)
 */
uint16_t dtex_9452_0427(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x974U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9497A;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09ADU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x078FU); /* dtex_9452_078f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_9497A:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_045e @ 9452:045E (phys 0x9497E, 106B, 40 insns)
 * @address 9452:045E (phys 0x9497E, 106 bytes, 40 insns)
 * @ghidra void FUN_9000_497e(undefined2 param_1,int param_2);
 * @calls dtex_9452_01b0(9452:01B0), dtex_9452_0708(9452:0708), dtex_9452_078f(9452:078F)
 */
uint16_t dtex_9452_045e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x978U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_949E4;
    { uint16_t _ea = (uint16_t)(0x974U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_949E4;
    { uint16_t _ea = (uint16_t)(0x97CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_949E4;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09B0U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x078FU); /* dtex_9452_078f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9452U, 0x0708U); /* dtex_9452_0708 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x980U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_949E4;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
L_949E4:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_04c8 @ 9452:04C8 (phys 0x949E8, 83B, 32 insns)
 * @address 9452:04C8 (phys 0x949E8, 83 bytes, 32 insns)
 * @ghidra void FUN_9000_49e8(undefined2 param_1,undefined2 param_2);
 * @calls dtex_9452_01b0(9452:01B0), dtex_9452_05b7(9452:05B7), dtex_9452_0708(9452:0708), dtex_9452_078f(9452:078F)
 */
uint16_t dtex_9452_04c8(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x978U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_94A37;
    { uint16_t _ea = (uint16_t)(0x974U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_94A37;
    b0_far_call(cpu, 0x9452U, 0x05B7U); /* dtex_9452_05b7 */
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09B4U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x078FU); /* dtex_9452_078f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9452U, 0x0708U); /* dtex_9452_0708 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_94A37:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_051b @ 9452:051B (phys 0x94A3B, 57B, 22 insns)
 * @address 9452:051B (phys 0x94A3B, 57 bytes, 22 insns)
 * @ghidra void FUN_9000_4a3b(void);
 * @calls dtex_9452_04c8(9452:04C8), dtex_9452_05b7(9452:05B7)
 */
uint16_t dtex_9452_051b(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x978U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_94A70;
    { uint16_t _ea = (uint16_t)(0x974U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_94A70;
    b0_far_call(cpu, 0x9452U, 0x05B7U); /* dtex_9452_05b7 */
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x04C8U); /* dtex_9452_04c8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x980U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_94A70:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_0554 @ 9452:0554 (phys 0x94A74, 99B, 38 insns)
 * @address 9452:0554 (phys 0x94A74, 99 bytes, 38 insns)
 * @ghidra void FUN_9000_4a74(void);
 * @calls dtex_9452_01b0(9452:01B0), dtex_9452_0708(9452:0708), dtex_9452_078f(9452:078F)
 */
uint16_t dtex_9452_0554(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x978U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_94AD3;
    { uint16_t _ea = (uint16_t)(0x974U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_94AD3;
    { uint16_t _ea = (uint16_t)(0x97CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_94AD3;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09B8U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x078FU); /* dtex_9452_078f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x980U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x0708U); /* dtex_9452_0708 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_94AD3:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_05b7 @ 9452:05B7 (phys 0x94AD7, 86B, 33 insns)
 * @address 9452:05B7 (phys 0x94AD7, 86 bytes, 33 insns)
 * @ghidra void FUN_9000_4ad7(void);
 * @calls dtex_9452_01b0(9452:01B0), dtex_9452_078f(9452:078F)
 */
uint16_t dtex_9452_05b7(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x978U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_94B29;
    { uint16_t _ea = (uint16_t)(0x974U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_94B29;
    { uint16_t _ea = (uint16_t)(0x97CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_94B29;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x09BCU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x078FU); /* dtex_9452_078f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x01B0U); /* dtex_9452_01b0 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x97CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_94B29:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_060d @ 9452:060D (phys 0x94B2D, 39B, 16 insns)
 * @address 9452:060D (phys 0x94B2D, 39 bytes, 16 insns)
 * @ghidra void FUN_9000_4b2d(void);
 * @calls dtex_9452_04c8(9452:04C8)
 */
uint16_t dtex_9452_060d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x980U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x97CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x04C8U); /* dtex_9452_04c8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_0634 @ 9452:0634 (phys 0x94B54, 212B, 80 insns)
 * @address 9452:0634 (phys 0x94B54, 212 bytes, 80 insns)
 * @ghidra void FUN_9000_4b54(undefined2 param_1,int param_2,uint param_3);
 * @calls dtex_9452_07b5(9452:07B5)
 */
uint16_t dtex_9452_0634(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0FFFU);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_94B66;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)((uint16_t)0x0FFFU));
L_94B66:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_94B71;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)((uint16_t)0x0000U));
L_94B71:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0C3CU);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_94B7D;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xCU), (uint16_t)((uint16_t)0x0C3CU));
L_94B7D:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_94B88;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xCU), (uint16_t)((uint16_t)0x0000U));
L_94B88:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x07U);
    cpu->ax = (uint16_t)(b0_sar16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x001FU));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, (uint16_t)0x0020U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x07B5U); /* dtex_9452_07b5 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_and16(cpu, cpu->di, (uint16_t)0x0003U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0003U));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->di));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, (uint16_t)0x0060U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x07B5U); /* dtex_9452_07b5 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_sar16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_sar16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x001FU));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, (uint16_t)0x0060U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x07B5U); /* dtex_9452_07b5 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x07U);
    cpu->ax = (uint16_t)(b0_sar16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x001FU));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, (uint16_t)0x0020U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x07B5U); /* dtex_9452_07b5 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_sar16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_sar16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x001FU));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, (uint16_t)0x0040U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x07B5U); /* dtex_9452_07b5 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_0708 @ 9452:0708 (phys 0x94C28, 135B, 54 insns)
 * @address 9452:0708 (phys 0x94C28, 135 bytes, 54 insns)
 * @ghidra void FUN_9000_4c28(undefined2 param_1,int param_2);
 * @calls dtex_9452_07b5(9452:07B5)
 */
uint16_t dtex_9452_0708(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0010U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_94C48;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_neg16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_94C48:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x000FU);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_94C8D;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x0AU);
    cpu->ax = (uint16_t)(b0_sar16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x003FU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x3U), (uint8_t)(B0_AL(cpu)));
    b0_misc_op(cpu, "cwde ");
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_94C70;
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x3U)));
    b0_misc_op(cpu, "cwde ");
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, (uint16_t)0x0040U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x07B5U); /* dtex_9452_07b5 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_94C70:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_sar16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x003FU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x3U), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x3U)));
    b0_misc_op(cpu, "cwde ");
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, (uint16_t)0x0040U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x07B5U); /* dtex_9452_07b5 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_94C8D:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x3U), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x3U)));
    b0_misc_op(cpu, "cwde ");
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, (uint16_t)0x0020U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x07B5U); /* dtex_9452_07b5 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_078f @ 9452:078F (phys 0x94CAF, 38B, 17 insns)
 * @address 9452:078F (phys 0x94CAF, 38 bytes, 17 insns)
 * @ghidra void FUN_9000_4caf(undefined2 param_1,undefined2 param_2,undefined2 param_3);
 * @calls common_str_len(F98B:00E6), dtex_9452_00e8(9452:00E8)
 */
uint16_t dtex_9452_078f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9452U, 0x00E8U); /* dtex_9452_00e8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_07b5 @ 9452:07B5 (phys 0x94CD5, 20B, 11 insns)
 * @address 9452:07B5 (phys 0x94CD5, 20 bytes, 11 insns)
 * @ghidra void FUN_9000_4cd5(void);
 * @calls dtex_9452_0118(9452:0118)
 */
uint16_t dtex_9452_07b5(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9452U, 0x0118U); /* dtex_9452_0118 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_07c9 @ 9452:07C9 (phys 0x94CE9, 324B, 137 insns)
 * @address 9452:07C9 (phys 0x94CE9, 324 bytes, 137 insns)
 * @ghidra void FUN_9000_4ce9(void);
 * @calls dtex_9452_025b(9452:025B), dtex_9452_0293(9452:0293), dtex_9452_02cb(9452:02CB), dtex_9452_0303(9452:0303), dtex_9452_0351(9452:0351), dtex_9452_03b6(9452:03B6), dtex_9452_04c8(9452:04C8)
 */
uint16_t dtex_9452_07c9(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x978U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_94CFD;
    goto L_94E29;
L_94CFD:
    { uint16_t _ea = (uint16_t)(0x974U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_94D0A;
    goto L_94E29;
L_94D0A:
    cpu->ax = (uint16_t)((uint16_t)0x0800U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x02CBU); /* dtex_9452_02cb */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0018U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x025BU); /* dtex_9452_025b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0018U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x0293U); /* dtex_9452_0293 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x03B6U); /* dtex_9452_03b6 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x03B6U); /* dtex_9452_03b6 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x03B6U); /* dtex_9452_03b6 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0032U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0096U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x0351U); /* dtex_9452_0351 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0032U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0096U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x0351U); /* dtex_9452_0351 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0032U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x012CU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x0351U); /* dtex_9452_0351 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0046U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x00B4U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x0351U); /* dtex_9452_0351 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0032U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0096U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x0351U); /* dtex_9452_0351 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0032U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0096U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x0351U); /* dtex_9452_0351 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x001EU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x0351U); /* dtex_9452_0351 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x0303U); /* dtex_9452_0303 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x04C8U); /* dtex_9452_04c8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_94E29:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9452_090d @ 9452:090D (phys 0x94E2D, 101B, 40 insns)
 * @address 9452:090D (phys 0x94E2D, 101 bytes, 40 insns)
 * @ghidra void FUN_9000_4e2d(void);
 * @calls dtex_9452_025b(9452:025B), dtex_9452_0293(9452:0293), dtex_9452_0303(9452:0303), dtex_9452_04c8(9452:04C8)
 */
uint16_t dtex_9452_090d(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x978U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_94E8E;
    { uint16_t _ea = (uint16_t)(0x974U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_94E8E;
    cpu->ax = (uint16_t)((uint16_t)0x0400U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x025BU); /* dtex_9452_025b */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x974U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (B0_ZF(cpu)) goto L_94E65;
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    goto L_94E68;
L_94E65:
    cpu->ax = (uint16_t)((uint16_t)0x001EU);
L_94E68:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x0293U); /* dtex_9452_0293 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x0303U); /* dtex_9452_0303 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9452U, 0x04C8U); /* dtex_9452_04c8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_94E8E:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_94ee_0000 @ 94EE:0000 (phys 0x94EE0, 57B, 26 insns)
 * @address 94EE:0000 (phys 0x94EE0, 57 bytes, 26 insns)
 * @ghidra void FUN_9000_4ee0(void);
 * @calls common_io_out8(E07F:0000)
 */
uint16_t dtex_94ee_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x00E1U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0902U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00E8U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00DFU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0402U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_94f2_0000 @ 94F2:0000 (phys 0x94F20, 584B, 176 insns)
 * @address 94F2:0000 (phys 0x94F20, 584 bytes, 176 insns)
 * @ghidra void FUN_9000_4f20(undefined2 param_1,int param_2);
 * @calls dmm_97e3_0000(97E3:0000), dtex_959e_0000(959E:0000), dtex_95bd_0000(95BD:0000), dtex_9642_0000(9642:0000), dtex_9646_0000(9646:0000)
 */
uint16_t dtex_94f2_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_94F42;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x000DU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_94F42;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x959EU, 0x0000U); /* dtex_959e_0000 */
L_94F3C:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_95162;
L_94F42:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x000DU);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_94F5C;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0011U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_94F5C;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x000DU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x95BDU, 0x0000U); /* dtex_95bd_0000 */
    goto L_94F3C;
L_94F5C:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0011U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_94F65;
    goto L_95157;
L_94F65:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0016U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_94F6E;
    goto L_95157;
L_94F6E:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0011U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x24CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x248U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x24AU)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_94F96;
    cpu->ax = (uint16_t)((uint16_t)0x0032U);
    goto L_94F99;
L_94F96:
    cpu->ax = (uint16_t)((uint16_t)0x0033U);
L_94F99:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0x9646U, 0x0000U); /* dtex_9646_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x24EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if (B0_ZF(cpu)) goto L_94FB4;
    goto L_95162;
L_94FB4:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0013U);
    if (B0_ZF(cpu)) goto L_94FBD;
    goto L_950A9;
L_94FBD:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_94FC2:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x000DU);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_94FCB;
    goto L_95162;
L_94FCB:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x256U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x252U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x254U)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x17U)), (uint8_t)0x02U);
    if (B0_ZF(cpu)) goto L_95012;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x256U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x252U))));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x17U)), (uint8_t)0x04U);
    if (B0_ZF(cpu)) goto L_95012;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x256U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x252U))));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x17U)), (uint8_t)0x35U);
    if (B0_ZF(cpu)) goto L_95012;
    goto L_950A3;
L_95012:
    { uint16_t _ea = (uint16_t)(0x248U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xC6U)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_95033;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x24CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x248U))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x31U));
    goto L_95098;
L_95033:
    { uint16_t _ea = (uint16_t)(0x248U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xB2U)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_95059;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x256U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x252U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x254U)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x17U)), (uint8_t)0x35U);
    if (B0_ZF(cpu)) goto L_95098;
L_95059:
    { uint16_t _ea = (uint16_t)(0x258U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (!B0_ZF(cpu)) goto L_95080;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x24CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x248U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x24AU)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x33U));
    goto L_95098;
L_95080:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x24CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x248U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x24AU)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x32U));
L_95098:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0x97E3U, 0x0000U); /* dmm_97e3_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_950A3:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_94FC2;
L_950A9:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0011U);
    if (B0_ZF(cpu)) goto L_950B2;
    goto L_95162;
L_950B2:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_950B7:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x000DU);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_950C0;
    goto L_95162;
L_950C0:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x256U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x252U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x254U)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x17U)), (uint8_t)0x35U);
    if (!B0_ZF(cpu)) goto L_95151;
    { uint16_t _ea = (uint16_t)(0x248U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xB2U)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_950FB;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x24CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x248U))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x31U));
    goto L_95146;
L_950FB:
    { uint16_t _ea = (uint16_t)(0x248U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xC6U)), (uint8_t)0x32U);
    if (!B0_ZF(cpu)) goto L_95146;
    { uint16_t _ea = (uint16_t)(0x258U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (!B0_ZF(cpu)) goto L_9512E;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x24CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x248U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x24AU)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x33U));
    goto L_95146;
L_9512E:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x24CU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x248U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x24AU)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x32U));
L_95146:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0x97E3U, 0x0000U); /* dmm_97e3_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_95151:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_950B7;
L_95157:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x001BU);
    if (!B0_ZF(cpu)) goto L_95162;
    b0_far_call(cpu, 0x9642U, 0x0000U); /* dtex_9642_0000 */
L_95162:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9518_0000 @ 9518:0000 (phys 0x95180, 52B, 24 insns)
 * @address 9518:0000 (phys 0x95180, 52 bytes, 24 insns)
 * @ghidra bool FUN_9000_5180(void);
 * @calls dss_81c5_0000(81C5:0000)
 */
uint16_t dtex_9518_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81C5U, 0x0000U); /* dss_81c5_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x00U);
    if (!B0_ZF(cpu)) goto L_951AC;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_951AE;
L_951AC:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_951AE:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9518_0034 @ 9518:0034 (phys 0x951B4, 40B, 19 insns)
 * @address 9518:0034 (phys 0x951B4, 40 bytes, 19 insns)
 * @ghidra undefined2 FUN_9000_51b4(undefined2 param_1,int param_2,int param_3);
 */
uint16_t dtex_9518_0034(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_951C5;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_951D1;
L_951C5:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_951D6;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_951D6;
L_951D1:
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_951D8;
L_951D6:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_951D8:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9518_005c @ 9518:005C (phys 0x951DC, 581B, 26 insns)
 * @address 9518:005C (phys 0x951DC, 581 bytes, 26 insns)
 * @ghidra undefined2 FUN_9000_51dc(void);
 */
uint16_t dtex_9518_005c(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0034U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2EU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x2A2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_951FA;
    goto L_9540D;
L_951FA:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x83U))); return cpu->ax;
L_9540D:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_95418;
    cpu->ax = (uint16_t)((uint16_t)0x002AU);
    goto L_9541B;
L_95418:
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
L_9541B:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9544_0000 @ 9544:0000 (phys 0x95440, 270B, 105 insns)
 * @address 9544:0000 (phys 0x95440, 270 bytes, 105 insns)
 * @ghidra void FUN_9000_5440(void);
 * @calls common_io_in8_ptr(E07E:0000), common_io_out8(E07F:0000), far_f818_0000(F818:0000)
 */
uint16_t dtex_9544_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint8_t)((uint8_t)0x00U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_95451:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0005U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_95467;
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di - 0xAU), (uint8_t)((uint8_t)0x30U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_95451;
L_95467:
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x5U), (uint8_t)((uint8_t)0x00U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_95470:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xBU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0xBU)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0001U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_954B1;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di - 0xAU), (uint8_t)(B0_AL(cpu)));
    goto L_95470;
L_954B1:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint8_t)0x0DU);
    if (B0_ZF(cpu)) goto L_954BD;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0006U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_95470;
L_954BD:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_dec16(cpu, cpu->di));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di - 0xAU), (uint8_t)((uint8_t)0x00U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF818U, 0x0000U); /* far_f818_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_954DE:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x000AU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_95548;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x288U)));
    if (!B0_ZF(cpu)) goto L_95543;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->cs, (uint16_t)(cpu->di + 0x274U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->cs, (uint16_t)(cpu->di + 0x27EU)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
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
    goto L_95548;
L_95543:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_954DE;
L_95548:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9544_010e @ 9544:010E (phys 0x9554E, 358B, 128 insns)
 * @address 9544:010E (phys 0x9554E, 358 bytes, 128 insns)
 * @ghidra void FUN_9000_554e(void);
 * @calls common_io_in8_ptr(E07E:0000), common_io_out8(E07F:0000)
 */
uint16_t dtex_9544_010e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x3900U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    cpu->ax = (uint16_t)(b0_and16(cpu, cpu->ax, (uint16_t)0x0030U));
    cpu->bx = (uint16_t)((uint16_t)0x0140U);
    cpu->cx = (uint16_t)((uint16_t)0x0004U);
L_95575:
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    if ((--cpu->cx, cpu->cx != 0U && !B0_ZF(cpu))) goto L_95575;
    if (!B0_ZF(cpu)) goto L_955A8;
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x8U))); return cpu->ax;
L_955A8:
    cpu->ax = (uint16_t)((uint16_t)0x001AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0013U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4200U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    cpu->di = (uint16_t)(cpu->ax);
    B0_SET_LO(cpu->ax, b0_rd8(cpu->cs, (uint16_t)(cpu->di + 0x274U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    cpu->di = (uint16_t)(cpu->ax);
    B0_SET_LO(cpu->ax, b0_rd8(cpu->cs, (uint16_t)(cpu->di + 0x27EU)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4208U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x3U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4208U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x420AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x420AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x421CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x421AU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x420CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x420EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0030U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07FU, 0x0000U); /* common_io_out8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4204U);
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
 * @brief dtex_956e_0000 @ 956E:0000 (phys 0x956E0, 26B, 12 insns)
 * @address 956E:0000 (phys 0x956E0, 26 bytes, 12 insns)
 * @ghidra void FUN_9000_56e0(undefined2 param_1,undefined1 param_2);
 * @calls dmm_97c4_0000(97C4:0000)
 */
uint16_t dtex_956e_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(0x1AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x102U), (uint8_t)(B0_AL(cpu)));
    b0_far_call(cpu, 0x97C4U, 0x0000U); /* dmm_97c4_0000 */
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9570_0000 @ 9570:0000 (phys 0x95700, 26B, 12 insns)
 * @address 9570:0000 (phys 0x95700, 26 bytes, 12 insns)
 * @ghidra void FUN_9000_5700(undefined2 param_1,undefined1 param_2);
 * @calls dmm_97cc_0000(97CC:0000)
 */
uint16_t dtex_9570_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    { uint16_t _ea = (uint16_t)(0x1AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0xE4U), (uint8_t)(B0_AL(cpu)));
    b0_far_call(cpu, 0x97CCU, 0x0000U); /* dmm_97cc_0000 */
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9572_0000 @ 9572:0000 (phys 0x95720, 670B, 45 insns)
 * @address 9572:0000 (phys 0x95720, 670 bytes, 45 insns)
 * @ghidra void FUN_9000_5720(undefined2 param_1,int param_2);
 * @calls dmm_97e3_0000(97E3:0000)
 */
uint16_t dtex_9572_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0040U));
    { uint16_t _ea = (uint16_t)(0x29EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2A6U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x2A2U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2A4U)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    b0_misc_op(cpu, "cwde ");
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!B0_ZF(cpu)) goto L_9574C;
    goto L_959B8;
L_9574C:
    { uint16_t _ea = (uint16_t)(0x29EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x2A6U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x2A2U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2A4U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(0x29EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x97E3U, 0x0000U); /* dmm_97e3_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x29EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x3AU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x2A8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_95793;
    goto L_959B8;
L_95793:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x7CU))); return cpu->ax;
L_959B8:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_959e_0000 @ 959E:0000 (phys 0x959E0, 445B, 95 insns)
 * @address 959E:0000 (phys 0x959E0, 445 bytes, 95 insns)
 * @ghidra void FUN_9000_59e0(undefined2 param_1,int param_2,undefined4 param_3);
 * @calls dmm_97e3_0000(97E3:0000), dmm_9829_0000(9829:0000), dtex_9646_0000(9646:0000), dtex_967e_0000(967E:0000), dtex_96a8_0000(96A8:0000)
 */
uint16_t dtex_959e_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x1BEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xC6U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xB2U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(0x1C2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1C6U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x1BEU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1C0U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x32U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1C6U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x1BEU))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x33U));
    { uint16_t _ea = (uint16_t)(0x1C8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1CCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_95A7B;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x67U))); return cpu->ax;
L_95A7B:
    b0_far_call(cpu, 0x96A8U, 0x0000U); /* dtex_96a8_0000 */
    { uint16_t _ea = (uint16_t)(0x1C2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x97E3U, 0x0000U); /* dmm_97e3_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x1C8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x97E3U, 0x0000U); /* dmm_97e3_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_far_call(cpu, 0x967EU, 0x0000U); /* dtex_967e_0000 */
    { uint16_t _ea = (uint16_t)(0x1CCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if (B0_ZF(cpu)) goto L_95ABF;
    { uint16_t _ea = (uint16_t)(0x1E0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_95ABC;
    goto L_95B97;
L_95ABC:
    goto L_95B82;
L_95ABF:
    { uint16_t _ea = (uint16_t)(0x1C8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1ECU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x1E8U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1EAU)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x17U)));
    b0_misc_op(cpu, "cwde ");
    cpu->bx = (uint16_t)((uint16_t)0x010CU);
    cpu->cx = (uint16_t)((uint16_t)0x0003U);
L_95AE1:
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    if ((--cpu->cx, cpu->cx != 0U && !B0_ZF(cpu))) goto L_95AE1;
    if (!B0_ZF(cpu)) goto L_95B57;
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x6U))); return cpu->ax;
L_95B57:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1U)), (uint8_t)0x31U);
    if (!B0_ZF(cpu)) goto L_95B82;
    cpu->ax = (uint16_t)((uint16_t)0x0032U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9646U, 0x0000U); /* dtex_9646_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint8_t)0x31U);
    if (!B0_ZF(cpu)) goto L_95B82;
    cpu->ax = (uint16_t)((uint16_t)0x0032U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9646U, 0x0000U); /* dtex_9646_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_95B82:
    { uint16_t _ea = (uint16_t)(0x1E4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_95B97;
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9829U, 0x0000U); /* dmm_9829_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_95B97:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_95bd_0000 @ 95BD:0000 (phys 0x95BD0, 1694B, 125 insns)
 * @address 95BD:0000 (phys 0x95BD0, 1694 bytes, 125 insns)
 * @ghidra int FUN_9000_5bd0(undefined2 param_1,undefined4 param_2);
 * @calls common_memcpy_ds(F9A4:0000), dmm_97bc_0000(97BC:0000), dmm_97dd_0000(97DD:0000), dmm_9829_0000(9829:0000), dmm_9878_0000(9878:0000), dss_81d0_0000(81D0:0000)
 */
uint16_t dtex_95bd_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0052U));
    { uint16_t _ea = (uint16_t)(0x69EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xC6U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x4DU), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xB2U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x4EU), (uint8_t)(B0_AL(cpu)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU), (uint16_t)((uint16_t)0x0000U));
L_95BF0:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)), (uint16_t)0x000DU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_95C47;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6A2U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x69EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x6A0U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x30U));
    cpu->ax = (uint16_t)((uint16_t)0x0018U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6ACU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x6A8U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x6AAU)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6ACU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x6A4U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x6A6U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)))));
    goto L_95BF0;
L_95C47:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x48U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x6AEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_95C61;
    goto L_9616F;
L_95C61:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x9AU))); return cpu->ax;
L_9616F:
    { uint16_t _ea = (uint16_t)(0x6AEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if (B0_ZF(cpu)) goto L_9618F;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x4DU)), (uint8_t)0x31U);
    if (!B0_ZF(cpu)) goto L_96185;
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x4DU), (uint8_t)((uint8_t)0x32U));
L_96185:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x4EU)), (uint8_t)0x31U);
    if (!B0_ZF(cpu)) goto L_9618F;
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x4EU), (uint8_t)((uint8_t)0x32U));
L_9618F:
    { uint16_t _ea = (uint16_t)(0x69EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x4DU)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0xC6U), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x4EU)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0xB2U), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(0x6B2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6A2U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x69EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x6A0U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x33U));
    { uint16_t _ea = (uint16_t)(0x6CEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x000DU));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6A2U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x69EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x6A0U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x32U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x000DU));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x6A2U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x69EU))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x33U));
    { uint16_t _ea = (uint16_t)(0x6AEU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x6CEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_far_call(cpu, 0x97DDU, 0x0000U); /* dmm_97dd_0000 */
    b0_far_call(cpu, 0x9878U, 0x0000U); /* dmm_9878_0000 */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x46U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x6C2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x6BEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x6BAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x6B6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x81D0U, 0x0000U); /* dss_81d0_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x39U)), (uint8_t)0x04U);
    if (B0_ZF(cpu)) goto L_96247;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x39U)), (uint8_t)0x02U);
    if (B0_ZF(cpu)) goto L_96247;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x39U)), (uint8_t)0x35U);
    if (!B0_ZF(cpu)) goto L_96258;
L_96247:
    { uint16_t _ea = (uint16_t)(0x6AEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if (!B0_ZF(cpu)) goto L_96258;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_9625A;
L_96258:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_9625A:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9829U, 0x0000U); /* dmm_9829_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_far_call(cpu, 0x97BCU, 0x0000U); /* dmm_97bc_0000 */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_962b_0000 @ 962B:0000 (phys 0x962B0, 47B, 17 insns)
 * @address 962B:0000 (phys 0x962B0, 47 bytes, 17 insns)
 * @ghidra undefined2 FUN_9000_62b0(byte *param_1,int param_2,undefined2 param_3,undefined2 param_4,undefined1 *param_5,undefined1 *param_6,undefined1 *param_7,undefined2 param_8,byte *param_9,int param_10,undefined2 param_11,undefined2 param_12,undefined1 *param_13,undefined2 *param_14,undefined1 *param_15,undefined2 param_16,uint param_17,int param_18,undefined2 param_19,undefined2 param_20,undefined2 param_21);
 */
uint16_t dtex_962b_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x001FU));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_962CF;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x19U))); return cpu->ax;
L_962CF:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    goto L_962DB;
L_962DB:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_962b_002f @ 962B:002F (phys 0x962DF, 303B, 51 insns)
 * @address 962B:002F (phys 0x962DF, 303 bytes, 51 insns)
 * @ghidra int FUN_9000_62df(undefined2 param_1,undefined4 param_2);
 * @calls diag_clear_screen(82B5:009D), dmm_97bc_0000(97BC:0000), dmm_97dd_0000(97DD:0000), dmm_9829_0000(9829:0000), dmm_9878_0000(9878:0000), dtex_9452_07c9(9452:07C9)
 */
uint16_t dtex_962b_002f(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    { uint16_t _ea = (uint16_t)(0x15EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x162U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x15EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_9630A;
    goto L_963A4;
L_9630A:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x63U))); return cpu->ax;
L_963A4:
    b0_far_call(cpu, 0x9452U, 0x07C9U); /* dtex_9452_07c9 */
    { uint16_t _ea = (uint16_t)(0x15EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x162U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x15EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x162U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_far_call(cpu, 0x82B5U, 0x009DU); /* diag_clear_screen */
    { uint16_t _ea = (uint16_t)(0x15EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x162U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_far_call(cpu, 0x97DDU, 0x0000U); /* dmm_97dd_0000 */
    b0_far_call(cpu, 0x9878U, 0x0000U); /* dmm_9878_0000 */
    { uint16_t _ea = (uint16_t)(0x166U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x9829U, 0x0000U); /* dmm_9829_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_far_call(cpu, 0x97BCU, 0x0000U); /* dmm_97bc_0000 */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9642_0000 @ 9642:0000 (phys 0x96420, 50B, 18 insns)
 * @address 9642:0000 (phys 0x96420, 50 bytes, 18 insns)
 * @ghidra void FUN_9000_6420(void);
 * @calls dmm_9829_0000(9829:0000)
 */
uint16_t dtex_9642_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x32U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x116U)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_9644E;
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x116U), (uint8_t)((uint8_t)0x31U));
    { uint16_t _ea = (uint16_t)(0x36U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x31U));
    { uint16_t _ea = (uint16_t)(0x3AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x9829U, 0x0000U); /* dmm_9829_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_9644E:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9646_0000 @ 9646:0000 (phys 0x96460, 249B, 78 insns)
 * @address 9646:0000 (phys 0x96460, 249 bytes, 78 insns)
 * @ghidra void FUN_9000_6460(undefined2 param_1,int param_2,int param_3);
 * @calls common_memcpy_ds(F9A4:0000), dmm_9896_0000(9896:0000)
 */
uint16_t dtex_9646_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0011U));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xFEU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0xFAU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xFCU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)(B0_AL(cpu)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0004U);
    if (!B0_ZF(cpu)) goto L_964FA;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0033U);
    if (!B0_ZF(cpu)) goto L_964C1;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x102U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x100U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xFCU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xFAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x00D2U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x104U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x106U)));
    goto L_96516;
L_964C1:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0032U);
    if (!B0_ZF(cpu)) goto L_9651C;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x10AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x108U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0xFCU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xFAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x00D2U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x10CU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x10EU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0040U));
    goto L_96516;
L_964FA:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0033U);
    if (!B0_ZF(cpu)) goto L_9650C;
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x110U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x112U)));
    goto L_96516;
L_9650C:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x114U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x116U)));
L_96516:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_9651C:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x118U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x11AU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
L_96533:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_or8(cpu, B0_AL(cpu), B0_AL(cpu)));
    if (!B0_ZF(cpu)) goto L_96533;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9896U, 0x0000U); /* dmm_9896_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9658_0000 @ 9658:0000 (phys 0x96580, 473B, 167 insns)
 * @address 9658:0000 (phys 0x96580, 473 bytes, 167 insns)
 * @ghidra void FUN_9000_6580(void);
 * @calls common_fpu_push_double(F9CA:0011), common_fpu_status_to_flags(F9CA:0004), common_sprintf_a(F8BE:0000), dmm_9b1a_0020(9B1A:0020)
 */
uint16_t dtex_9658_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9B1AU, 0x0020U); /* dmm_9b1a_0020 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_965A2;
    goto L_96753;
L_965A2:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_965DC;
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x212U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x214U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_965BD:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_965C6;
    goto L_96753;
L_965C6:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xEU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_965BD;
L_965DC:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0002U);
    if (!B0_ZF(cpu)) goto L_96616;
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x216U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x218U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_965F7:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_96600;
    goto L_96753;
L_96600:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xEU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_965F7;
L_96616:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fld dword ptr [di]");
    b0_fpu_op(cpu, "fcomp qword ptr cs:[0x1da]");
    b0_far_call(cpu, 0xF9CAU, 0x0004U); /* common_fpu_status_to_flags */
    if (!B0_CF(cpu)) goto L_9665D;
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x20AU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x20CU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_9663E:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_96647;
    goto L_96753;
L_96647:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xEU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_9663E;
L_9665D:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fld dword ptr [di]");
    b0_fpu_op(cpu, "fcomp qword ptr cs:[0x1e2]");
    b0_far_call(cpu, 0xF9CAU, 0x0004U); /* common_fpu_status_to_flags */
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_96691;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fld dword ptr [di]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x023EU);
L_9667F:
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    goto L_96753;
L_96691:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fld dword ptr [di]");
    b0_fpu_op(cpu, "fcomp qword ptr cs:[0x1ea]");
    b0_far_call(cpu, 0xF9CAU, 0x0004U); /* common_fpu_status_to_flags */
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_966B5;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fld dword ptr [di]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0244U);
    goto L_9667F;
L_966B5:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fld dword ptr [di]");
    b0_fpu_op(cpu, "fcomp qword ptr cs:[0x1f2]");
    b0_far_call(cpu, 0xF9CAU, 0x0004U); /* common_fpu_status_to_flags */
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_966D9;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fld dword ptr [di]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x024AU);
    goto L_9667F;
L_966D9:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fld dword ptr [di]");
    b0_fpu_op(cpu, "fcomp qword ptr cs:[0x1fa]");
    b0_far_call(cpu, 0xF9CAU, 0x0004U); /* common_fpu_status_to_flags */
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_966FD;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fld dword ptr [di]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0250U);
    goto L_9667F;
L_966FD:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fld dword ptr [di]");
    b0_fpu_op(cpu, "fcomp qword ptr cs:[0x202]");
    b0_far_call(cpu, 0xF9CAU, 0x0004U); /* common_fpu_status_to_flags */
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_96722;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fld dword ptr [di]");
    b0_far_call(cpu, 0xF9CAU, 0x0011U); /* common_fpu_push_double */
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0256U);
    goto L_9667F;
L_96722:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x20EU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x210U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_96737:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0008U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_96753;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xEU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_96737;
L_96753:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_967e_0000 @ 967E:0000 (phys 0x967E0, 142B, 52 insns)
 * @address 967E:0000 (phys 0x967E0, 142 bytes, 52 insns)
 * @ghidra void FUN_9000_67e0(void);
 * @calls dss_81b4_0000(81B4:0000), dtex_956e_0000(956E:0000), dtex_9570_0000(9570:0000)
 */
uint16_t dtex_967e_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0018U));
    { uint16_t _ea = (uint16_t)(0x8EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x102U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xE4U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x17U), (uint8_t)(B0_AL(cpu)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x96U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x92U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x81B4U, 0x0000U); /* dss_81b4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0x9AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_96845;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_96833;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x18U)), (uint8_t)0x31U);
    if (!B0_ZF(cpu)) goto L_96845;
    cpu->ax = (uint16_t)((uint16_t)0x0032U);
    goto L_9683C;
L_96833:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x18U)), (uint8_t)0x31U);
    if (B0_ZF(cpu)) goto L_96845;
    cpu->ax = (uint16_t)((uint16_t)0x0031U);
L_9683C:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x956EU, 0x0000U); /* dtex_956e_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_96845:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x5U)), (uint8_t)0x00U);
    if (!B0_ZF(cpu)) goto L_96856;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x17U)), (uint8_t)0x32U);
    if (!B0_ZF(cpu)) goto L_96868;
    cpu->ax = (uint16_t)((uint16_t)0x0031U);
    goto L_9685F;
L_96856:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x17U)), (uint8_t)0x31U);
    if (!B0_ZF(cpu)) goto L_96868;
    cpu->ax = (uint16_t)((uint16_t)0x0032U);
L_9685F:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9570U, 0x0000U); /* dtex_9570_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_96868:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_9688_0000 @ 9688:0000 (phys 0x96880, 489B, 32 insns)
 * @address 9688:0000 (phys 0x96880, 489 bytes, 32 insns)
 * @ghidra void FUN_9000_6880(undefined2 param_1,int param_2,undefined2 *param_3);
 */
uint16_t dtex_9688_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x002EU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xAU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xCU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xEU), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x10U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x12U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x14U), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x16U), (uint16_t)((uint16_t)0x0000U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x18U), (uint8_t)((uint8_t)0x00U));
    { uint16_t _ea = (uint16_t)(0x1EAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_968D9;
    goto L_96A63;
L_968D9:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x62U))); return cpu->ax;
L_96A63:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_96a8_0000 @ 96A8:0000 (phys 0x96A80, 169B, 45 insns)
 * @address 96A8:0000 (phys 0x96A80, 169 bytes, 45 insns)
 * @ghidra void FUN_9000_6a80(void);
 * @calls dmm_981f_0000(981F:0000), dtex_9688_0000(9688:0000), dtex_96b4_0000(96B4:0000)
 */
uint16_t dtex_96a8_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001AU));
    { uint16_t _ea = (uint16_t)(0xAAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if (B0_ZF(cpu)) goto L_96AC6;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xAEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x9688U, 0x0000U); /* dtex_9688_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0xB2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xB6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xBAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
L_96AC6:
    { uint16_t _ea = (uint16_t)(0xAAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x96B4U, 0x0000U); /* dtex_96b4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0xAAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x981FU, 0x0000U); /* dmm_981f_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0xAAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_96B23;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x79U))); return cpu->ax;
L_96B23:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_96b4_0000 @ 96B4:0000 (phys 0x96B40, 331B, 17 insns)
 * @address 96B4:0000 (phys 0x96B40, 331 bytes, 17 insns)
 * @ghidra void FUN_9000_6b40(undefined2 param_1,uint param_2);
 */
uint16_t dtex_96b4_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0048U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_96B53;
    goto L_96C85;
L_96B53:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x1CU))); return cpu->ax;
L_96C85:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dtex_96ca_0000 @ 96CA:0000 (phys 0x96CA0, 194B, 66 insns)
 * @address 96CA:0000 (phys 0x96CA0, 194 bytes, 66 insns)
 * @ghidra void FUN_9000_6ca0(undefined2 param_1,int param_2);
 * @calls diag_clear_screen(82B5:009D), dmm_9829_0000(9829:0000), dmm_9983_0000(9983:0000), dmm_99ab_0000(99AB:0000), dmm_9a2a_0000(9A2A:0000), dmm_9aca_0000(9ACA:0000), dtex_9452_090d(9452:090D), dtex_94ee_0000(94EE:0000), far_e153_012f(E153:012F), far_e206_0000(E206:0000), ... (+3 more)
 */
uint16_t dtex_96ca_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0017U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF2EBU, 0x0549U); /* far_f2eb_0549 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0xC2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_far_call(cpu, 0xE153U, 0x012FU); /* far_e153_012f */
    { uint16_t _ea = (uint16_t)(0xC6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_far_call(cpu, 0x99ABU, 0x0000U); /* dmm_99ab_0000 */
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF5F3U, 0x0A17U); /* far_f5f3_0a17 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF5F3U, 0x0A17U); /* far_f5f3_0a17 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x004DU);
    if (!B0_ZF(cpu)) goto L_96CFD;
    b0_far_call(cpu, 0x94EEU, 0x0000U); /* dtex_94ee_0000 */
    b0_far_call(cpu, 0x9983U, 0x0000U); /* dmm_9983_0000 */
    goto L_96D54;
L_96CFD:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0041U);
    if (!B0_ZF(cpu)) goto L_96D54;
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF5F3U, 0x0AB2U); /* far_f5f3_0ab2 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9829U, 0x0000U); /* dmm_9829_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0xC6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)((uint16_t)0x0013U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9ACAU, 0x0000U); /* dmm_9aca_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->ax = (uint16_t)((uint16_t)0x0015U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9ACAU, 0x0000U); /* dmm_9aca_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_far_call(cpu, 0x9A2AU, 0x0000U); /* dmm_9a2a_0000 */
L_96D54:
    b0_far_call(cpu, 0x9452U, 0x090DU); /* dtex_9452_090d */
    b0_far_call(cpu, 0x82B5U, 0x009DU); /* diag_clear_screen */
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9737_0000 @ 9737:0000 (phys 0x97370, 204B, 76 insns)
 * @address 9737:0000 (phys 0x97370, 204 bytes, 76 insns)
 * @ghidra void FUN_9000_7370(undefined2 param_1,undefined4 param_2);
 * @calls common_sprintf_a(F8BE:0000), far_f74c_0086(F74C:0086)
 */
uint16_t dmm_9737_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF74CU, 0x0086U); /* far_f74c_0086 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF74CU, 0x0086U); /* far_f74c_0086 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF74CU, 0x0086U); /* far_f74c_0086 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x000AU);
    if (!B0_CF(cpu)) goto L_973B1;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    goto L_973B6;
L_973B1:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_973B6:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x07FBU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x000AU);
    if (!B0_CF(cpu)) goto L_973DE;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0004U));
    goto L_973E3;
L_973DE:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0003U));
L_973E3:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x07FEU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x000AU);
    if (!B0_CF(cpu)) goto L_9740B;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0007U));
    goto L_97410;
L_9740B:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0006U));
L_97410:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0801U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint8_t)((uint8_t)0x3AU));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint8_t)((uint8_t)0x3AU));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9737_00cc @ 9737:00CC (phys 0x9743C, 206B, 78 insns)
 * @address 9737:00CC (phys 0x9743C, 206 bytes, 78 insns)
 * @ghidra void FUN_9000_743c(undefined2 param_1,undefined4 param_2);
 * @calls common_sprintf_a(F8BE:0000), common_str_copy(F98B:00A0), far_f74c_0086(F74C:0086)
 */
uint16_t dmm_9737_00cc(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF74CU, 0x0086U); /* far_f74c_0086 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF74CU, 0x0086U); /* far_f74c_0086 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF74CU, 0x0086U); /* far_f74c_0086 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_9746E:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0064U);
    if (B0_CF(cpu)) goto L_9747C;
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFF9CU));
    goto L_9746E;
L_9747C:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x000AU);
    if (!B0_CF(cpu)) goto L_97489;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    goto L_9748E;
L_97489:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_9748E:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0804U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0xFFFFU));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0798U));
    cpu->dx = (uint16_t)(cpu->cs);
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0003U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x000AU);
    if (!B0_CF(cpu)) goto L_974D9;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0008U));
    goto L_974DE;
L_974D9:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0007U));
L_974DE:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0807U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint8_t)((uint8_t)0x2DU));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint8_t)((uint8_t)0x2DU));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9737_019a @ 9737:019A (phys 0x9750A, 110B, 43 insns)
 * @address 9737:019A (phys 0x9750A, 110 bytes, 43 insns)
 * @ghidra int * FUN_9000_750a(undefined2 param_1,int param_2,int param_3);
 */
uint16_t dmm_9737_019a(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x768U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0039U));
L_97527:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0063U);
    if (B0_ZF(cpu)) goto L_9755E;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!B0_ZF(cpu)) goto L_97558;
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_97558;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_97558;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_97558;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
L_97558:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0008U)));
    goto L_97527;
L_9755E:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0039U);
    if (!B0_ZF(cpu)) goto L_9756C;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    goto L_97572;
L_9756C:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
L_97572:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9737_0208 @ 9737:0208 (phys 0x97578, 727B, 265 insns)
 * @address 9737:0208 (phys 0x97578, 727 bytes, 265 insns)
 * @ghidra void FUN_9000_7578(void);
 * @calls common_sprintf_a(F8BE:0000), common_str_copy(F98B:00A0), common_str_len(F98B:00E6), dmm_9737_0000(9737:0000), dmm_9737_00cc(9737:00CC), dmm_9737_019a(9737:019A), dmm_9829_0000(9829:0000), far_f5d8_0000(F5D8:0000), far_f5d8_004f(F5D8:004F), far_f5d8_00ca(F5D8:00CA)
 */
uint16_t dmm_9737_0208(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0068U));
    b0_far_call(cpu, 0xF5D8U, 0x0000U); /* far_f5d8_0000 */
    b0_far_call(cpu, 0xF5D8U, 0x00CAU); /* far_f5d8_00ca */
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (!B0_ZF(cpu)) goto L_9759D;
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9829U, 0x0000U); /* dmm_9829_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_97849;
L_9759D:
    { uint16_t _ea = (uint16_t)(0x76CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9759D;
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7CAU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x7C8U)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x68U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x68U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x68U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF5D8U, 0x004FU); /* far_f5d8_004f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_975D9:
    { uint16_t _ea = (uint16_t)(0x76CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_975D9;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0782U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x078EU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9737U, 0x00CCU); /* dmm_9737_00cc */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9737U, 0x0000U); /* dmm_9737_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x080AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x68U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x68U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x68U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF5D8U, 0x004FU); /* far_f5d8_004f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_97658:
    { uint16_t _ea = (uint16_t)(0x76CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_97658;
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x772U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x770U)));
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0824U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x68U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x68U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x68U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF5D8U, 0x004FU); /* far_f5d8_004f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_97699:
    { uint16_t _ea = (uint16_t)(0x76CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_97699;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
L_976A8:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x002CU);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_976B1;
    goto L_97826;
L_976B1:
    { uint16_t _ea = (uint16_t)(0x774U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x778U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_far_call(cpu, 0x9737U, 0x019AU); /* dmm_9737_019a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0063U);
    if (!B0_ZF(cpu)) goto L_9770D;
    cpu->ax = (uint16_t)((uint16_t)0x0039U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    b0_far_call(cpu, 0xF5D8U, 0x004FU); /* far_f5d8_004f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_976FE:
    { uint16_t _ea = (uint16_t)(0x76CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9770B;
    goto L_97820;
L_9770B:
    goto L_976FE;
L_9770D:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_97738;
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    b0_far_call(cpu, 0xF5D8U, 0x004FU); /* far_f5d8_004f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_9772E:
    { uint16_t _ea = (uint16_t)(0x76CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9772E;
L_97738:
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x083DU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x68U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x68U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x68U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF5D8U, 0x004FU); /* far_f5d8_004f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_97765:
    { uint16_t _ea = (uint16_t)(0x76CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_97765;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), cpu->ax)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    b0_far_call(cpu, 0xF5D8U, 0x004FU); /* far_f5d8_004f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_97789:
    { uint16_t _ea = (uint16_t)(0x76CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_97789;
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x0840U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x68U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x68U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x68U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF5D8U, 0x004FU); /* far_f5d8_004f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_977C0:
    { uint16_t _ea = (uint16_t)(0x76CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_977C0;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x4U))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), cpu->ax)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_far_call(cpu, 0x9737U, 0x019AU); /* dmm_9737_019a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0063U);
    if (B0_ZF(cpu)) goto L_97801;
    goto L_9770D;
L_97801:
    cpu->ax = (uint16_t)((uint16_t)0x0039U);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    b0_far_call(cpu, 0xF5D8U, 0x004FU); /* far_f5d8_004f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_97816:
    { uint16_t _ea = (uint16_t)(0x76CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_97816;
L_97820:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    goto L_976A8;
L_97826:
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x68U), (uint8_t)((uint8_t)0x0CU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x67U), (uint8_t)((uint8_t)0x0DU));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x68U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF5D8U, 0x004FU); /* far_f5d8_004f */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_9783F:
    { uint16_t _ea = (uint16_t)(0x76CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9783F;
L_97849:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9737_04df @ 9737:04DF (phys 0x9784F, 132B, 47 insns)
 * @address 9737:04DF (phys 0x9784F, 132 bytes, 47 insns)
 * @ghidra void FUN_9000_784f(void);
 */
uint16_t dmm_9737_04df(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    { uint16_t _ea = (uint16_t)(0x774U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
L_9786C:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x002CU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_978A2;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
L_97877:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0037U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9788B;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    goto L_97877;
L_9788B:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x0AU));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x0DU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    goto L_9786C;
L_978A2:
    { uint16_t _ea = (uint16_t)(0x768U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
L_978B7:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x001EU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_978CD;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0063U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0008U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    goto L_978B7;
L_978CD:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9737_0563 @ 9737:0563 (phys 0x978D3, 72B, 27 insns)
 * @address 9737:0563 (phys 0x978D3, 72 bytes, 27 insns)
 * @ghidra void FUN_9000_78d3(void);
 * @calls dmm_9737_04df(9737:04DF), far_f0bb_01a7(F0BB:01A7)
 */
uint16_t dmm_9737_0563(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x09CCU);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x77AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF0BBU, 0x01A7U); /* far_f0bb_01a7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x774U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)((uint16_t)0x00F0U);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x77AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF0BBU, 0x01A7U); /* far_f0bb_01a7 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x768U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    b0_far_call(cpu, 0x9737U, 0x04DFU); /* dmm_9737_04df */
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9737_05ab @ 9737:05AB (phys 0x9791B, 257B, 92 insns)
 * @address 9737:05AB (phys 0x9791B, 257 bytes, 92 insns)
 * @ghidra void FUN_9000_791b(undefined2 param_1,int *param_2,undefined1 *param_3);
 */
uint16_t dmm_9737_05ab(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x778U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x774U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
L_9794C:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9796D;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)))));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xEU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)))));
    goto L_9794C;
L_9796D:
    { uint16_t _ea = (uint16_t)(0x768U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_9797D:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0063U);
    if (B0_ZF(cpu)) goto L_979A3;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x2U)));
    if (!B0_ZF(cpu)) goto L_9799D;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (B0_ZF(cpu)) goto L_979A3;
L_9799D:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0008U)));
    goto L_9797D;
L_979A3:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0063U);
    if (!B0_ZF(cpu)) goto L_979FE;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if (!B0_ZF(cpu)) goto L_97A16;
    { uint16_t _ea = (uint16_t)(0x768U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
L_979C8:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0063U);
    if (B0_ZF(cpu)) goto L_979DE;
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_979DE;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0008U)));
    goto L_979C8;
L_979DE:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x4U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)(cpu->ax));
L_979F7:
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)((uint16_t)0x0001U));
    goto L_97A16;
L_979FE:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if (!B0_ZF(cpu)) goto L_97A0E;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    goto L_979F7;
L_97A0E:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)((uint16_t)0x0000U));
L_97A16:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9737_06ac @ 9737:06AC (phys 0x97A1C, 187B, 71 insns)
 * @address 9737:06AC (phys 0x97A1C, 187 bytes, 71 insns)
 * @ghidra void FUN_9000_7a1c(undefined2 param_1,int *param_2);
 * @calls dmm_9737_04df(9737:04DF)
 */
uint16_t dmm_9737_06ac(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0010U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_97A4A;
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_97A4A;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0227U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_97A4A;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x02BFU);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_97A4A;
    b0_far_call(cpu, 0x9737U, 0x04DFU); /* dmm_9737_04df */
    goto L_97AD1;
L_97A4A:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si))));
    b0_misc_op(cpu, "cdq ");
    b0_idiv16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x77EU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si + 0x2U))));
    b0_misc_op(cpu, "cdq ");
    b0_idiv16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x780U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->si + 0x2U)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    b0_misc_op(cpu, "cdq ");
    b0_idiv16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x780U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x002BU);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->di));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x774U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x778U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
L_97A9A:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_97AD1;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->dx));
L_97AB6:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_dec16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_97ACB;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x10U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
    goto L_97AB6;
L_97ACB:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0039U)));
    goto L_97A9A;
L_97AD1:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_97bc_0000 @ 97BC:0000 (phys 0x97BC0, 56B, 23 insns)
 * @address 97BC:0000 (phys 0x97BC0, 56 bytes, 23 insns)
 * @ghidra void FUN_9000_7bc0(void);
 * @calls dtex_93fb_0000(93FB:0000)
 */
uint16_t dmm_97bc_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_97BCB:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x000DU);
    if (!B0_CF(cpu)) goto L_97BF2;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3CU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x38U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x3AU)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x93FBU, 0x0000U); /* dtex_93fb_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_97BCB;
L_97BF2:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_97c0_0000 @ 97C0:0000 (phys 0x97C00, 51B, 18 insns)
 * @address 97C0:0000 (phys 0x97C00, 51 bytes, 18 insns)
 * @ghidra void FUN_9000_7c00(void);
 * @calls dmm_9872_0000(9872:0000)
 */
uint16_t dmm_97c0_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3EU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3CU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x38U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x36U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x34U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x00F0U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9872U, 0x0000U); /* dmm_9872_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_97c4_0000 @ 97C4:0000 (phys 0x97C40, 51B, 18 insns)
 * @address 97C4:0000 (phys 0x97C40, 51 bytes, 18 insns)
 * @ghidra void FUN_9000_7c40(void);
 * @calls dmm_9872_0000(9872:0000)
 */
uint16_t dmm_97c4_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3EU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3CU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x38U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x36U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x34U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x00FAU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9872U, 0x0000U); /* dmm_9872_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_97c8_0000 @ 97C8:0000 (phys 0x97C80, 51B, 18 insns)
 * @address 97C8:0000 (phys 0x97C80, 51 bytes, 18 insns)
 * @ghidra void FUN_9000_7c80(void);
 * @calls dmm_9872_0000(9872:0000)
 */
uint16_t dmm_97c8_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3EU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3CU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x38U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x36U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x34U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x00E6U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9872U, 0x0000U); /* dmm_9872_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_97cc_0000 @ 97CC:0000 (phys 0x97CC0, 51B, 18 insns)
 * @address 97CC:0000 (phys 0x97CC0, 51 bytes, 18 insns)
 * @ghidra void FUN_9000_7cc0(void);
 * @calls dmm_9872_0000(9872:0000)
 */
uint16_t dmm_97cc_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3EU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3CU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x38U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x36U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x34U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x00DCU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9872U, 0x0000U); /* dmm_9872_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_97d0_0000 @ 97D0:0000 (phys 0x97D00, 178B, 62 insns)
 * @address 97D0:0000 (phys 0x97D00, 178 bytes, 62 insns)
 * @ghidra void FUN_9000_7d00(void);
 * @calls common_sprintf_a(F8BE:0000), dtex_9420_0000(9420:0000)
 */
uint16_t dmm_97d0_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001AU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint8_t)((uint8_t)0x4FU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xBU), (uint8_t)((uint8_t)0x6EU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint8_t)((uint8_t)0x3AU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x9U), (uint8_t)((uint8_t)0x36U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint8_t)((uint8_t)0x35U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x7U), (uint8_t)((uint8_t)0x35U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint8_t)((uint8_t)0x33U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x5U), (uint8_t)((uint8_t)0x35U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint8_t)((uint8_t)0x2BU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x3U), (uint8_t)((uint8_t)0x20U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint8_t)((uint8_t)0x00U));
    { uint16_t _ea = (uint16_t)(0xB2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xB6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xACU)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xB8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0xBCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0xC0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!B0_CF(cpu)) goto L_97D9A;
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x00C4U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x9U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x3U), (uint8_t)(B0_AL(cpu)));
    b0_misc_op(cpu, "cwde ");
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint8_t)(B0_AL(cpu)));
L_97D9A:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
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
 * @brief dmm_97dd_0000 @ 97DD:0000 (phys 0x97DD0, 81B, 29 insns)
 * @address 97DD:0000 (phys 0x97DD0, 81 bytes, 29 insns)
 * @ghidra void FUN_9000_7dd0(void);
 * @calls DMM_draw_table_header(97F8:0000), dmm_97e3_0000(97E3:0000), dmm_9847_0000(9847:0000)
 */
uint16_t dmm_97dd_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x97F8U, 0x0000U); /* DMM_draw_table_header */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_97DE0:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x000DU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_97E1B;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x56U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x52U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x54U)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x30U);
    if (B0_ZF(cpu)) goto L_97E16;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0x97E3U, 0x0000U); /* dmm_97e3_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0x9847U, 0x0000U); /* dmm_9847_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_97E16:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_97DE0;
L_97E1B:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_97e3_0000 @ 97E3:0000 (phys 0x97E30, 299B, 101 insns)
 * @address 97E3:0000 (phys 0x97E30, 299 bytes, 101 insns)
 * @ghidra void FUN_9000_7e30(undefined2 param_1,int param_2);
 * @calls dtex_9420_0000(9420:0000)
 */
uint16_t dmm_97e3_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0020U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0000U));
L_97E3D:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x000FU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_97E53;
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di - 0x20U), (uint8_t)((uint8_t)0x20U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)))));
    goto L_97E3D;
L_97E53:
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di - 0x20U), (uint8_t)((uint8_t)0x00U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x130U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x12CU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x12EU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x132U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x130U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x12CU))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x000FU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x134U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0000U));
L_97EB1:
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x13CU)));
    cpu->cx = (uint16_t)(cpu->ax);
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->cs, (uint16_t)(0x138U))));
    cpu->es = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x13AU)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, cpu->cx));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si + 0x6U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di - 0x20U), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_or8(cpu, B0_AL(cpu), B0_AL(cpu)));
    if (B0_ZF(cpu)) goto L_97EE1;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)))));
    goto L_97EB1;
L_97EE1:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x000FU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_97EF2;
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di - 0x20U), (uint8_t)((uint8_t)0x20U));
L_97EF2:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x130U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x12CU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x12EU)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x32U);
    if (!B0_ZF(cpu)) goto L_97F13;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0002U));
    goto L_97F43;
L_97F13:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x130U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x12CU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x12EU)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_97F3E;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0003U));
    { uint16_t _ea = (uint16_t)(0x13EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    goto L_97F43;
L_97F3E:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
L_97F43:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    b0_push(cpu, cpu->ax);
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
 * @brief dmm_981f_0000 @ 981F:0000 (phys 0x981F0, 79B, 30 insns)
 * @address 981F:0000 (phys 0x981F0, 79 bytes, 30 insns)
 * @ghidra void FUN_9000_81f0(undefined2 param_1,int param_2);
 * @calls dmm_9872_0000(9872:0000)
 */
uint16_t dmm_981f_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x58U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x5AU)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x5EU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x54U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x56U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x000DU));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x5CU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x50U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x52U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9872U, 0x0000U); /* dmm_9872_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9825_0000 @ 9825:0000 (phys 0x98250, 51B, 18 insns)
 * @address 9825:0000 (phys 0x98250, 51 bytes, 18 insns)
 * @ghidra void FUN_9000_8250(void);
 * @calls dmm_9872_0000(9872:0000)
 */
uint16_t dmm_9825_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3EU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3CU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x3AU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x38U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x36U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x34U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0104U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9872U, 0x0000U); /* dmm_9872_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9829_0000 @ 9829:0000 (phys 0x98290, 452B, 158 insns)
 * @address 9829:0000 (phys 0x98290, 452 bytes, 158 insns)
 * @ghidra void FUN_9000_8290(undefined2 param_1,int param_2);
 * @calls common_str_len(F98B:00E6), dtex_93fb_0000(93FB:0000), dtex_9420_0000(9420:0000)
 */
uint16_t dmm_9829_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0050U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)((uint16_t)0x0000U));
L_9829D:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)), (uint16_t)0x0037U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_982B3;
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di - 0x46U), (uint8_t)((uint8_t)0x20U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)))));
    goto L_9829D;
L_982B3:
    { uint16_t _ea = (uint16_t)(0x1C4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10EU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1C8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x114U)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0037U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1CAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)((uint16_t)0x0000U));
L_982F0:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x1CEU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1D0U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x50U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU), (uint16_t)(cpu->dx));
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU))));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, cpu->ax));
    cpu->es = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di - 0x46U), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_or8(cpu, B0_AL(cpu), B0_AL(cpu)));
    if (B0_ZF(cpu)) goto L_98330;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)), (uint16_t)0x0037U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_98330;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)))));
    goto L_982F0;
L_98330:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)), (uint16_t)0x0037U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_98341;
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di - 0x46U), (uint8_t)((uint8_t)0x20U));
L_98341:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0004U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_98361;
    { uint16_t _ea = (uint16_t)(0x1C4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x116U), (uint8_t)((uint8_t)0x33U));
    { uint16_t _ea = (uint16_t)(0x1D2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x33U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0005U));
    goto L_9836B;
L_98361:
    { uint16_t _ea = (uint16_t)(0x1D6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
L_9836B:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x46U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9420U, 0x0000U); /* dtex_9420_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0x1CAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9838A;
    goto L_9844E;
L_9838A:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)))));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x1CEU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1D0U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0037U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_9840F;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x1CEU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1D0U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0037U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x48U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)((uint16_t)0x0000U));
L_983D4:
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU))));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU))));
    cpu->es = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x48U)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di - 0x46U), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_or8(cpu, B0_AL(cpu), B0_AL(cpu)));
    if (B0_ZF(cpu)) goto L_983F9;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)), (uint16_t)0x0037U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_983F9;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)))));
    goto L_983D4;
L_983F9:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)), (uint16_t)0x0037U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9842A;
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di - 0x46U), (uint8_t)((uint8_t)0x20U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)))));
    goto L_983F9;
L_9840F:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)((uint16_t)0x0000U));
L_98414:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)), (uint16_t)0x0037U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9842A;
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di - 0x46U), (uint8_t)((uint8_t)0x20U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)))));
    goto L_98414;
L_9842A:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x46U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9420U, 0x0000U); /* dtex_9420_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1DCU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1DAU)));
    b0_far_call(cpu, 0x93FBU, 0x0000U); /* dtex_93fb_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_9844E:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9847_0000 @ 9847:0000 (phys 0x98470, 597B, 126 insns)
 * @address 9847:0000 (phys 0x98470, 597 bytes, 126 insns)
 * @ghidra int FUN_9000_8470(undefined2 param_1,int param_2,int param_3,undefined2 param_4);
 * @calls dmm_994d_0000(994D:0000), dtex_9420_0000(9420:0000), dtex_9688_0000(9688:0000)
 */
uint16_t dmm_9847_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0068U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)((uint16_t)0x0000U));
L_9847D:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)), (uint16_t)0x0027U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_98493;
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di - 0x54U), (uint8_t)((uint8_t)0x20U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)))));
    goto L_9847D;
L_98493:
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2DU), (uint8_t)((uint8_t)0x00U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)((uint16_t)0x0000U));
L_9849C:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)), (uint16_t)0x000EU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_984B2;
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di - 0x64U), (uint8_t)((uint8_t)0x20U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)))));
    goto L_9849C;
L_984B2:
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x56U), (uint8_t)((uint8_t)0x00U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x000FU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x25AU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x256U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x258U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0007U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x25CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x9688U, 0x0000U); /* dtex_9688_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0005U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_98511;
    goto L_985E5;
L_98511:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xAAU))); return cpu->ax;
L_985E5:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x26EU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x270U)));
    goto L_98613;
L_98613:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x68U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x66U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)((uint16_t)0x0002U));
L_9861E:
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x68U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x68U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x68U)))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di - 0x54U), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_or8(cpu, B0_AL(cpu), B0_AL(cpu)));
    if (B0_ZF(cpu)) goto L_9863A;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)))));
    goto L_9861E;
L_9863A:
    { uint16_t _ea = (uint16_t)(0x260U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if (!B0_ZF(cpu)) goto L_986AD;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)), (uint16_t)0x0003U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_986AD;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x268U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x264U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x266U)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x17U)), (uint8_t)0x04U);
    if (B0_ZF(cpu)) goto L_986AD;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x268U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x264U))));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x17U)), (uint8_t)0x35U);
    if (B0_ZF(cpu)) goto L_986AD;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0027U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0002U));
L_98685:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)), (uint16_t)0x0011U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9869B;
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di - 0x54U), (uint8_t)((uint8_t)0x20U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2AU)))));
    goto L_98685;
L_9869B:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x45U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x28U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x994DU, 0x0000U); /* dmm_994d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_986AD:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x54U));
    b0_push(cpu, cpu->ax);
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
 * @brief dmm_9872_0000 @ 9872:0000 (phys 0x98720, 96B, 35 insns)
 * @address 9872:0000 (phys 0x98720, 96 bytes, 35 insns)
 * @ghidra void FUN_9000_8720(undefined2 param_1,undefined4 param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5,undefined2 param_6);
 * @calls dmm_987e_0000(987E:0000), dmm_988d_0000(988D:0000)
 */
uint16_t dmm_9872_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x32U);
    if (!B0_ZF(cpu)) goto L_9873B;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0002U));
    goto L_98749;
L_9873B:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_98749;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0003U));
L_98749:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x988DU, 0x0000U); /* dmm_988d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x987EU, 0x0000U); /* dmm_987e_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9878_0000 @ 9878:0000 (phys 0x98780, 91B, 31 insns)
 * @address 9878:0000 (phys 0x98780, 91 bytes, 31 insns)
 * @ghidra void FUN_9000_8780(void);
 * @calls dmm_97c0_0000(97C0:0000), dmm_97c4_0000(97C4:0000), dmm_97c8_0000(97C8:0000), dmm_97cc_0000(97CC:0000), dmm_981f_0000(981F:0000), dmm_9825_0000(9825:0000), dmm_9896_0000(9896:0000)
 */
uint16_t dmm_9878_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_9878B:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0005U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_987A1;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0x9896U, 0x0000U); /* dmm_9896_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_9878B;
L_987A1:
    b0_far_call(cpu, 0x97CCU, 0x0000U); /* dmm_97cc_0000 */
    b0_far_call(cpu, 0x97C8U, 0x0000U); /* dmm_97c8_0000 */
    b0_far_call(cpu, 0x97C0U, 0x0000U); /* dmm_97c0_0000 */
    b0_far_call(cpu, 0x97C4U, 0x0000U); /* dmm_97c4_0000 */
    b0_far_call(cpu, 0x9825U, 0x0000U); /* dmm_9825_0000 */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_987BF:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0004U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_987D5;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0x981FU, 0x0000U); /* dmm_981f_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_987BF;
L_987D5:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_987e_0000 @ 987E:0000 (phys 0x987E0, 214B, 83 insns)
 * @address 987E:0000 (phys 0x987E0, 214 bytes, 83 insns)
 * @ghidra void FUN_9000_87e0(undefined2 param_1,int *param_2,int *param_3,int param_4,undefined2 param_5);
 * @calls common_str_len(F98B:00E6), dtex_9420_0000(9420:0000)
 */
uint16_t dmm_987e_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xD6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0002U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0xD8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)((uint16_t)0x0000U));
L_98827:
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U))));
    { uint16_t _ea = (uint16_t)(0xDCU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di - 0x22U), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_or8(cpu, B0_AL(cpu), B0_AL(cpu)));
    if (B0_ZF(cpu)) goto L_98845;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)))));
    goto L_98827;
L_98845:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->si));
    b0_misc_op(cpu, "cdq ");
    b0_idiv16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xE0U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
L_98868:
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U))));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U))));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cpu->es = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di - 0x22U), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_or8(cpu, B0_AL(cpu), B0_AL(cpu)));
    if (B0_ZF(cpu)) goto L_9888A;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)))));
    goto L_98868;
L_9888A:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9889E;
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->ax));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di - 0x22U), (uint8_t)((uint8_t)0x20U));
L_9889E:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x22U));
    b0_push(cpu, cpu->ax);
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
 * @brief dmm_988d_0000 @ 988D:0000 (phys 0x988D0, 127B, 46 insns)
 * @address 988D:0000 (phys 0x988D0, 127 bytes, 46 insns)
 * @ghidra void FUN_9000_88d0(undefined2 param_1,int *param_2,undefined2 *param_3,undefined2 param_4);
 * @calls dtex_9420_0000(9420:0000)
 */
uint16_t dmm_988d_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000EU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x80U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x82U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9420U, 0x0000U); /* dtex_9420_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0x82U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_98949;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)))));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x88U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x86U)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9420U, 0x0000U); /* dtex_9420_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_98949:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9896_0000 @ 9896:0000 (phys 0x98960, 218B, 68 insns)
 * @address 9896:0000 (phys 0x98960, 218 bytes, 68 insns)
 * @ghidra void FUN_9000_8960(undefined2 param_1,int param_2);
 * @calls dmm_97d0_0000(97D0:0000), dmm_987e_0000(987E:0000), dmm_988d_0000(988D:0000)
 */
uint16_t dmm_9896_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000EU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0011U));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xDEU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0xDAU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xDCU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xE4U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0xE0U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xE2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0xE6U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xE8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0004U);
    if (!B0_ZF(cpu)) goto L_989D4;
    { uint16_t _ea = (uint16_t)(0xDAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xDAU)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_989D4;
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xEAU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xECU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
L_989D4:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x33U);
    if (B0_ZF(cpu)) goto L_989E8;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x32U);
    if (!B0_ZF(cpu)) goto L_989ED;
L_989E8:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0002U));
L_989ED:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0x988DU, 0x0000U); /* dmm_988d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_98A1A;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_98A1A;
    b0_far_call(cpu, 0x97D0U, 0x0000U); /* dmm_97d0_0000 */
    goto L_98A34;
L_98A1A:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0x987EU, 0x0000U); /* dmm_987e_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_98A34:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_98a5_0000 @ 98A5:0000 (phys 0x98A50, 89B, 34 insns)
 * @address 98A5:0000 (phys 0x98A50, 89 bytes, 34 insns)
 * @ghidra void FUN_9000_8a50(void);
 * @calls dss_81b4_0000(81B4:0000), dtex_956e_0000(956E:0000)
 */
uint16_t dmm_98a5_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0016U));
    { uint16_t _ea = (uint16_t)(0x5AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_98A8E;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x62U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x5EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x81B4U, 0x0000U); /* dss_81b4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_98AA3;
    cpu->ax = (uint16_t)((uint16_t)0x0032U);
    goto L_98A9A;
L_98A8E:
    { uint16_t _ea = (uint16_t)(0x5AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)((uint16_t)0x0031U);
L_98A9A:
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x956EU, 0x0000U); /* dtex_956e_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_98AA3:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_98ac_0000 @ 98AC:0000 (phys 0x98AC0, 493B, 148 insns)
 * @address 98AC:0000 (phys 0x98AC0, 493 bytes, 148 insns)
 * @ghidra void FUN_9000_8ac0(void);
 * @calls dmm_97d0_0000(97D0:0000), dmm_9847_0000(9847:0000), dss_81b4_0000(81B4:0000), dtex_9109_0000(9109:0000), dtex_959e_0000(959E:0000)
 */
uint16_t dmm_98ac_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0022U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1EEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xBCU)), (uint8_t)0x32U);
    if (!B0_ZF(cpu)) goto L_98AE3;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0001U));
L_98AE3:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1EEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xB2U)), (uint8_t)0x33U);
    if (B0_ZF(cpu)) goto L_98AF9;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)((uint16_t)0x0001U));
L_98AF9:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1EEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xC6U)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_98B0F;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)((uint16_t)0x0001U));
L_98B0F:
    { uint16_t _ea = (uint16_t)(0x1F2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_98B1C;
    goto L_98CA7;
L_98B1C:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_98B25;
    goto L_98C33;
L_98B25:
    { uint16_t _ea = (uint16_t)(0x1F6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1FAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1F6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1FAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x202U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x1FEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x81B4U, 0x0000U); /* dss_81b4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_98B66:
    { uint16_t _ea = (uint16_t)(0x1F6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x7U)));
    if (!B0_CF(cpu)) goto L_98BF0;
    { uint16_t _ea = (uint16_t)(0x1F2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_98BF0;
    { uint16_t _ea = (uint16_t)(0x1F6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(0x1FAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x20AU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x206U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x208U)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)), (uint16_t)0x0000U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_98B66;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_98BB8;
    { uint16_t _ea = (uint16_t)(0x1FAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x959EU, 0x0000U); /* dtex_959e_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_98BB8:
    { uint16_t _ea = (uint16_t)(0x1F6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x202U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x1FEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x9109U, 0x0000U); /* dtex_9109_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_98B66;
    { uint16_t _ea = (uint16_t)(0x1FAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x9847U, 0x0000U); /* dmm_9847_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_98B66;
L_98BF0:
    { uint16_t _ea = (uint16_t)(0x1F6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x7U)));
    if (B0_ZF(cpu)) goto L_98C01;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0000U));
L_98C01:
    { uint16_t _ea = (uint16_t)(0x1F2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_98C68;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_98C68;
    { uint16_t _ea = (uint16_t)(0x1F6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1FAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_98C68;
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x959EU, 0x0000U); /* dtex_959e_0000 */
    goto L_98C65;
L_98C33:
    { uint16_t _ea = (uint16_t)(0x1F6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x202U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x1FEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x9109U, 0x0000U); /* dtex_9109_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_98C68;
    { uint16_t _ea = (uint16_t)(0x1FAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x9847U, 0x0000U); /* dmm_9847_0000 */
L_98C65:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_98C68:
    { uint16_t _ea = (uint16_t)(0x20CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!B0_CF(cpu)) goto L_98C7C;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_98C7C;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
L_98C7C:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_98C96;
    { uint16_t _ea = (uint16_t)(0x1F2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_98C8F;
    goto L_98B0F;
L_98C8F:
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    goto L_98B0F;
L_98C96:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_98C9F;
    goto L_98B0F;
L_98C9F:
    b0_far_call(cpu, 0x97D0U, 0x0000U); /* dmm_97d0_0000 */
    goto L_98B0F;
L_98CA7:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_98cd_0000 @ 98CD:0000 (phys 0x98CD0, 472B, 142 insns)
 * @address 98CD:0000 (phys 0x98CD0, 472 bytes, 142 insns)
 * @ghidra void FUN_9000_8cd0(void);
 * @calls dmm_97d0_0000(97D0:0000), dmm_9847_0000(9847:0000), dss_81db_0000(81DB:0000), dtex_9112_0000(9112:0000), dtex_959e_0000(959E:0000)
 */
uint16_t dmm_98cd_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1D8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xBCU)), (uint8_t)0x32U);
    if (!B0_ZF(cpu)) goto L_98CF3;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)((uint16_t)0x0001U));
L_98CF3:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1D8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xB2U)), (uint8_t)0x33U);
    if (B0_ZF(cpu)) goto L_98D09;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0001U));
L_98D09:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1D8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xC6U)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_98D1F;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0001U));
L_98D1F:
    { uint16_t _ea = (uint16_t)(0x1DCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_98D2C;
    goto L_98EA2;
L_98D2C:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_98D35;
    goto L_98E35;
L_98D35:
    { uint16_t _ea = (uint16_t)(0x1E0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1E4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1E0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1E4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x1E8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x81DBU, 0x0000U); /* dss_81db_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
L_98D6F:
    { uint16_t _ea = (uint16_t)(0x1E0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if (!B0_CF(cpu)) goto L_98DF2;
    { uint16_t _ea = (uint16_t)(0x1DCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_98DF2;
    { uint16_t _ea = (uint16_t)(0x1E0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(0x1E4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1F0U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x1ECU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1EEU)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)), (uint16_t)0x0000U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_98D6F;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_98DC1;
    { uint16_t _ea = (uint16_t)(0x1E4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x959EU, 0x0000U); /* dtex_959e_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_98DC1:
    { uint16_t _ea = (uint16_t)(0x1E0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x1E8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x9112U, 0x0000U); /* dtex_9112_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_98D6F;
    { uint16_t _ea = (uint16_t)(0x1E4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x9847U, 0x0000U); /* dmm_9847_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_98D6F;
L_98DF2:
    { uint16_t _ea = (uint16_t)(0x1E0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if (B0_ZF(cpu)) goto L_98E03;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)((uint16_t)0x0000U));
L_98E03:
    { uint16_t _ea = (uint16_t)(0x1DCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_98E63;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_98E63;
    { uint16_t _ea = (uint16_t)(0x1E0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1E4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_98E63;
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x959EU, 0x0000U); /* dtex_959e_0000 */
    goto L_98E60;
L_98E35:
    { uint16_t _ea = (uint16_t)(0x1E0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x1E8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x9112U, 0x0000U); /* dtex_9112_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_98E63;
    { uint16_t _ea = (uint16_t)(0x1E4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x9847U, 0x0000U); /* dmm_9847_0000 */
L_98E60:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_98E63:
    { uint16_t _ea = (uint16_t)(0x1F2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!B0_CF(cpu)) goto L_98E77;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_98E77;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
L_98E77:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_98E91;
    { uint16_t _ea = (uint16_t)(0x1DCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_98E8A;
    goto L_98D1F;
L_98E8A:
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    goto L_98D1F;
L_98E91:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_98E9A;
    goto L_98D1F;
L_98E9A:
    b0_far_call(cpu, 0x97D0U, 0x0000U); /* dmm_97d0_0000 */
    goto L_98D1F;
L_98EA2:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_98ed_0000 @ 98ED:0000 (phys 0x98ED0, 778B, 229 insns)
 * @address 98ED:0000 (phys 0x98ED0, 778 bytes, 229 insns)
 * @ghidra void FUN_9000_8ed0(void);
 * @calls dmm_97d0_0000(97D0:0000), dmm_9847_0000(9847:0000), dss_81ab_0000(81AB:0000), dtex_911a_0000(911A:0000), dtex_913f_0000(913F:0000), dtex_9157_0000(9157:0000), dtex_959e_0000(959E:0000), dtex_95bd_0000(95BD:0000)
 */
uint16_t dmm_98ed_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x001EU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x30AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xBCU)), (uint8_t)0x32U);
    if (!B0_ZF(cpu)) goto L_98EEE;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0001U));
L_98EEE:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x30AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xB2U)), (uint8_t)0x33U);
    if (B0_ZF(cpu)) goto L_98F04;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0001U));
L_98F04:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x30AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xC6U)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_98F1A;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0001U));
L_98F1A:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_98F23;
    goto L_98FBF;
L_98F23:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_98F2C;
    goto L_98FBF;
L_98F2C:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_98F35;
    goto L_98FBF;
L_98F35:
    { uint16_t _ea = (uint16_t)(0x30EU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x316U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x312U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x314U)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x17U)), (uint8_t)0x34U);
    if (B0_ZF(cpu)) goto L_98FBF;
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x316U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x312U))));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x20U);
    if (!B0_ZF(cpu)) goto L_98FBF;
    { uint16_t _ea = (uint16_t)(0x30AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xD0U)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_98F9C;
    { uint16_t _ea = (uint16_t)(0x324U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x320U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x31CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x318U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x913FU, 0x0000U); /* dtex_913f_0000 */
L_98F96:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_991D4;
L_98F9C:
    { uint16_t _ea = (uint16_t)(0x324U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x320U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x31CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x318U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x9157U, 0x0000U); /* dtex_9157_0000 */
    goto L_98F96;
L_98FBF:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)((uint16_t)0x0001U));
L_98FC4:
    { uint16_t _ea = (uint16_t)(0x328U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_98FD1;
    goto L_991D4;
L_98FD1:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_98FDA;
    goto L_99132;
L_98FDA:
    { uint16_t _ea = (uint16_t)(0x324U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x30EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x324U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x30EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x12U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x320U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x31CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x318U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x81ABU, 0x0000U); /* dss_81ab_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_99022:
    { uint16_t _ea = (uint16_t)(0x324U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if (B0_CF(cpu)) goto L_99031;
    goto L_990E9;
L_99031:
    { uint16_t _ea = (uint16_t)(0x328U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9903E;
    goto L_990E9;
L_9903E:
    { uint16_t _ea = (uint16_t)(0x324U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(0x30EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(0x30EU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x316U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x312U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x314U)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x17U)), (uint8_t)0x04U);
    if (B0_ZF(cpu)) goto L_99022;
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x316U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x312U))));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x17U)), (uint8_t)0x02U);
    if (B0_ZF(cpu)) goto L_99022;
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x316U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x312U))));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x17U)), (uint8_t)0x35U);
    if (B0_ZF(cpu)) goto L_99022;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_990AA;
    { uint16_t _ea = (uint16_t)(0x30EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x959EU, 0x0000U); /* dtex_959e_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_990AA:
    { uint16_t _ea = (uint16_t)(0x324U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x320U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x31CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x318U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x911AU, 0x0000U); /* dtex_911a_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_990D7;
    goto L_99022;
L_990D7:
    { uint16_t _ea = (uint16_t)(0x30EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x9847U, 0x0000U); /* dmm_9847_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_99022;
L_990E9:
    { uint16_t _ea = (uint16_t)(0x324U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if (B0_ZF(cpu)) goto L_990FA;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)((uint16_t)0x0000U));
L_990FA:
    { uint16_t _ea = (uint16_t)(0x328U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_99107;
    goto L_99195;
L_99107:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_99110;
    goto L_99195;
L_99110:
    { uint16_t _ea = (uint16_t)(0x324U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x30EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_99195;
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x959EU, 0x0000U); /* dtex_959e_0000 */
    goto L_99192;
L_99132:
    { uint16_t _ea = (uint16_t)(0x324U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x320U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x31CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x318U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x911AU, 0x0000U); /* dtex_911a_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    { uint16_t _ea = (uint16_t)(0x30EU); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x316U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x312U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x314U)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x17U)), (uint8_t)0x35U);
    if (!B0_ZF(cpu)) goto L_99180;
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x95BDU, 0x0000U); /* dtex_95bd_0000 */
    goto L_99192;
L_99180:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_99195;
    { uint16_t _ea = (uint16_t)(0x30EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x9847U, 0x0000U); /* dmm_9847_0000 */
L_99192:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_99195:
    { uint16_t _ea = (uint16_t)(0x32CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!B0_CF(cpu)) goto L_991A9;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_991A9;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
L_991A9:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_991C3;
    { uint16_t _ea = (uint16_t)(0x328U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_991BC;
    goto L_98FC4;
L_991BC:
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    goto L_98FC4;
L_991C3:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_991CC;
    goto L_98FC4;
L_991CC:
    b0_far_call(cpu, 0x97D0U, 0x0000U); /* dmm_97d0_0000 */
    goto L_98FC4;
L_991D4:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9920_0000 @ 9920:0000 (phys 0x99200, 436B, 131 insns)
 * @address 9920:0000 (phys 0x99200, 436 bytes, 131 insns)
 * @ghidra void FUN_9000_9200(void);
 * @calls dmm_97d0_0000(97D0:0000), dmm_9847_0000(9847:0000), dtex_9137_0000(9137:0000), dtex_959e_0000(959E:0000)
 */
uint16_t dmm_9920_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1B4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xBCU)), (uint8_t)0x32U);
    if (!B0_ZF(cpu)) goto L_99223;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0001U));
L_99223:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1B4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xB2U)), (uint8_t)0x33U);
    if (B0_ZF(cpu)) goto L_99239;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0001U));
L_99239:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1B4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xC6U)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_9924F;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0001U));
L_9924F:
    { uint16_t _ea = (uint16_t)(0x1B8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9925C;
    goto L_993AE;
L_9925C:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_99265;
    goto L_99348;
L_99265:
    { uint16_t _ea = (uint16_t)(0x1BCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1C0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1BCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1C0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
L_9928B:
    { uint16_t _ea = (uint16_t)(0x1BCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_99305;
    { uint16_t _ea = (uint16_t)(0x1B8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_99305;
    { uint16_t _ea = (uint16_t)(0x1BCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(0x1C0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1C8U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x1C4U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1C6U)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_9928B;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_992DC;
    { uint16_t _ea = (uint16_t)(0x1C0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x959EU, 0x0000U); /* dtex_959e_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_992DC:
    { uint16_t _ea = (uint16_t)(0x1BCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x9137U, 0x0000U); /* dtex_9137_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9928B;
    { uint16_t _ea = (uint16_t)(0x1C0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x9847U, 0x0000U); /* dmm_9847_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_9928B;
L_99305:
    { uint16_t _ea = (uint16_t)(0x1BCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0008U);
    if (B0_ZF(cpu)) goto L_99316;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
L_99316:
    { uint16_t _ea = (uint16_t)(0x1B8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9936F;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9936F;
    { uint16_t _ea = (uint16_t)(0x1BCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1C0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9936F;
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x959EU, 0x0000U); /* dtex_959e_0000 */
    goto L_9936C;
L_99348:
    { uint16_t _ea = (uint16_t)(0x1BCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x9137U, 0x0000U); /* dtex_9137_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9936F;
    { uint16_t _ea = (uint16_t)(0x1C0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x9847U, 0x0000U); /* dmm_9847_0000 */
L_9936C:
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_9936F:
    { uint16_t _ea = (uint16_t)(0x1CAU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!B0_CF(cpu)) goto L_99383;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_99383;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
L_99383:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9939D;
    { uint16_t _ea = (uint16_t)(0x1B8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_99396;
    goto L_9924F;
L_99396:
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    goto L_9924F;
L_9939D:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_993A6;
    goto L_9924F;
L_993A6:
    b0_far_call(cpu, 0x97D0U, 0x0000U); /* dmm_97d0_0000 */
    goto L_9924F;
L_993AE:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_993d_0000 @ 993D:0000 (phys 0x993D0, 243B, 39 insns)
 * @address 993D:0000 (phys 0x993D0, 243 bytes, 39 insns)
 * @ghidra uint FUN_9000_93d0(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5,byte *param_6,byte *param_7);
 * @calls dss_81ab_0000(81AB:0000)
 */
uint16_t dmm_993d_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0012U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x12U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81ABU, 0x0000U); /* dss_81ab_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0xAU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x16U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x18U), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x5U)));
    b0_misc_op(cpu, "cwde ");
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0006U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_9941F;
    goto L_994BD;
L_9941F:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x58U))); return cpu->ax;
L_994BD:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_994d_0000 @ 994D:0000 (phys 0x994D0, 543B, 31 insns)
 * @address 994D:0000 (phys 0x994D0, 543 bytes, 31 insns)
 * @ghidra void FUN_9000_94d0(undefined2 param_1,undefined1 *param_2,undefined4 param_3);
 * @calls dss_81ab_0000(81AB:0000)
 */
uint16_t dmm_994d_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0012U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x12U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    b0_far_call(cpu, 0x81ABU, 0x0000U); /* dss_81ab_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x5U)));
    b0_misc_op(cpu, "cwde ");
    cpu->ax = (uint16_t)(b0_dec16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0006U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_994FE;
    goto L_996DE;
L_994FE:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x37U))); return cpu->ax;
L_996DE:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x20U));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x10U), (uint8_t)((uint8_t)0x20U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9973_0000 @ 9973:0000 (phys 0x99730, 246B, 90 insns)
 * @address 9973:0000 (phys 0x99730, 246 bytes, 90 insns)
 * @ghidra void FUN_9000_9730(undefined2 param_1,int *param_2,char *param_3);
 * @calls common_sprintf_a(F8BE:0000), dss_81db_0000(81DB:0000), dss_81df_0000(81DF:0000)
 */
uint16_t dmm_9973_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0016U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    b0_far_call(cpu, 0x81DBU, 0x0000U); /* dss_81db_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xEU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xEU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_far_call(cpu, 0x81DFU, 0x0000U); /* dss_81df_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x16U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xEU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    b0_far_call(cpu, 0x81DFU, 0x0000U); /* dss_81df_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x16U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xEU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    b0_far_call(cpu, 0x81DFU, 0x0000U); /* dss_81df_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x16U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xEU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)))));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si + 0x18U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xEU), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)), (uint16_t)0x0002U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!B0_CF(cpu)) goto L_997EF;
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->cs);
    cpu->ax = (uint16_t)((uint16_t)0x00FAU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_far_call(cpu, 0xF8BEU, 0x0000U); /* common_sprintf_a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_99820;
L_997EF:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)((uint16_t)0x0000U));
L_997F4:
    { uint16_t _ea = (uint16_t)(0xF6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xEU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)))));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, cpu->ax));
    cpu->es = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_or8(cpu, B0_AL(cpu), B0_AL(cpu)));
    if (B0_ZF(cpu)) goto L_99820;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)))));
    goto L_997F4;
L_99820:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9983_0000 @ 9983:0000 (phys 0x99830, 604B, 214 insns)
 * @address 9983:0000 (phys 0x99830, 604 bytes, 214 insns)
 * @ghidra void FUN_9000_9830(void);
 * @calls bank0_nvram_init(8558:0099), common_io_in8_ptr(E07E:0000), common_io_in8_u16ptr(E080:0000), common_vrtx_delay_ms(EFEB:069E), common_vrtx_qsignal(EFEB:0704), dmm_9a05_002e(9A05:002E), dmm_9a05_0046(9A05:0046), dmm_9a11_0000(9A11:0000), dmm_9a1d_0000(9A1D:0000), dmm_9aca_0000(9ACA:0000), ... (+3 more)
 */
uint16_t dmm_9983_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0020U));
    { uint16_t _ea = (uint16_t)(0x25CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x260U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
    b0_far_call(cpu, 0x9544U, 0x010EU); /* dtex_9544_010e */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)((uint16_t)0x0046U));
    cpu->ax = (uint16_t)((uint16_t)0x0046U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9A05U, 0x002EU); /* dmm_9a05_002e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_far_call(cpu, 0x8674U, 0x0000U); /* fp_ctrl_pulse_reset */
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x202CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x202EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)), (uint16_t)0x003FU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x003FU)));
    b0_far_call(cpu, 0x8558U, 0x0099U); /* bank0_nvram_init */
    { uint16_t _ea = (uint16_t)(0x264U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xEFEBU, 0x0704U); /* common_vrtx_qsignal */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0000U));
L_998AA:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_998B3;
    goto L_99A86;
L_998B3:
    { uint16_t _ea = (uint16_t)(0x260U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_998D1;
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x0704U); /* common_vrtx_qsignal */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x260U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
L_998D1:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xCU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x268U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF2EBU, 0x0000U); /* far_f2eb_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_99901;
    cpu->ax = (uint16_t)((uint16_t)0x012CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x069EU); /* common_vrtx_delay_ms */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_99901:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x202CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1CU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x202EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)), (uint16_t)0x003FU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x003FU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U)));
    if (B0_ZF(cpu)) goto L_9994C;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9A05U, 0x0046U); /* dmm_9a05_0046 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_9994C:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)));
    if (B0_ZF(cpu)) goto L_9996B;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1EU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1CU));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9A05U, 0x0046U); /* dmm_9a05_0046 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_9996B:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1FU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1FU), (uint8_t)(b0_and8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1FU)), (uint8_t)0x01U)));
    { uint16_t _ea = (uint16_t)(0x25CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_99991;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    goto L_99993;
L_99991:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
L_99993:
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x26CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF2EBU, 0x0000U); /* far_f2eb_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_999D9;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1FU)), (uint8_t)0x01U);
    if (B0_ZF(cpu)) goto L_999D9;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_999C4;
    goto L_99901;
L_999C4:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_999D9;
    { uint16_t _ea = (uint16_t)(0x25CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_999D9;
    goto L_99901;
L_999D9:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_999FC;
    { uint16_t _ea = (uint16_t)(0x260U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    b0_far_call(cpu, 0x9A11U, 0x0000U); /* dmm_9a11_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_999F7:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    goto L_99A35;
L_999FC:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1FU)), (uint8_t)0x01U);
    if (!B0_ZF(cpu)) goto L_99A23;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x20U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9A1DU, 0x0000U); /* dmm_9a1d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_999F7;
L_99A23:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_99A30;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)((uint16_t)0x0015U));
    goto L_99A35;
L_99A30:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)((uint16_t)0xFFFFU));
L_99A35:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    b0_far_call(cpu, 0x9ACAU, 0x0000U); /* dmm_9aca_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)), (uint16_t)0x001AU);
    if (!B0_ZF(cpu)) goto L_99A57;
    { uint16_t _ea = (uint16_t)(0x270U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x10CU)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_99A57;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0001U));
L_99A57:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x202CU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1AU));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x202EU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE080U, 0x0000U); /* common_io_in8_u16ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)), (uint16_t)0x003FU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(b0_and16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x003FU)));
    goto L_998AA;
L_99A86:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_99ab_0000 @ 99AB:0000 (phys 0x99AB0, 1341B, 433 insns)
 * @address 99AB:0000 (phys 0x99AB0, 1341 bytes, 433 insns)
 * @ghidra void FUN_9000_9ab0(void);
 * @calls common_memcpy_ds(F9A4:0000), dbg_8def_2d60(8DEF:2D60), dmm_97bc_0000(97BC:0000), dmm_97dd_0000(97DD:0000), dmm_9829_0000(9829:0000), dmm_9878_0000(9878:0000), dss_81ab_0000(81AB:0000), dss_81b4_0000(81B4:0000), dss_81d0_0000(81D0:0000), dss_81db_0000(81DB:0000), ... (+1 more)
 */
uint16_t dmm_99ab_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x006EU));
    { uint16_t _ea = (uint16_t)(0x53EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x542U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x546U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x54EU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x550U)));
    { uint16_t _ea = (uint16_t)(0x54AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x552U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint16_t)((uint16_t)0x0000U));
L_99AF5:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)), (uint16_t)0x001DU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_99B34;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x55AU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x556U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x558U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x55AU)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x54EU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x550U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)))));
    goto L_99AF5;
L_99B34:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint16_t)((uint16_t)0x0000U));
L_99B39:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)), (uint16_t)0x000DU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_99B78;
    cpu->ax = (uint16_t)((uint16_t)0x0018U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x564U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x560U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x562U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x564U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x55CU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x55EU)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)))));
    goto L_99B39;
L_99B78:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint16_t)((uint16_t)0x0000U));
L_99B7D:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)), (uint16_t)0x0004U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_99BBA;
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x56AU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x56CU)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x566U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x568U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)))));
    goto L_99B7D;
L_99BBA:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint16_t)((uint16_t)0x0000U));
L_99BBF:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)), (uint16_t)0x0005U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_99BFC;
    cpu->ax = (uint16_t)((uint16_t)0x0010U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x572U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x574U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)));
    B0_SET_LO(cpu->cx, (uint8_t)0x04U);
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)(B0_CL(cpu))));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x56EU))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x570U)));
    b0_push(cpu, cpu->dx);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF9A4U, 0x0000U); /* common_memcpy_ds */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)))));
    goto L_99BBF;
L_99BFC:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x81DBU, 0x0000U); /* dss_81db_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x5U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x67U), (uint8_t)(B0_AL(cpu)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x81DBU, 0x0000U); /* dss_81db_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x5U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x68U), (uint8_t)(B0_AL(cpu)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x81DBU, 0x0000U); /* dss_81db_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x5U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x69U), (uint8_t)(B0_AL(cpu)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0005U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x81DBU, 0x0000U); /* dss_81db_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x5U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x6AU), (uint8_t)(B0_AL(cpu)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x81DBU, 0x0000U); /* dss_81db_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x5U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x6BU), (uint8_t)(B0_AL(cpu)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x81DBU, 0x0000U); /* dss_81db_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x5U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x6CU), (uint8_t)(B0_AL(cpu)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x81DBU, 0x0000U); /* dss_81db_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x5U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x6DU), (uint8_t)(B0_AL(cpu)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x67U)), (uint8_t)0x59U);
    if (!B0_ZF(cpu)) goto L_99CC7;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x68U)), (uint8_t)0x59U);
    if (!B0_ZF(cpu)) goto L_99CC7;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x69U)), (uint8_t)0x59U);
    if (B0_ZF(cpu)) goto L_99CD1;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x6AU)), (uint8_t)0x59U);
    if (B0_ZF(cpu)) goto L_99CD1;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x6BU)), (uint8_t)0x59U);
    if (B0_ZF(cpu)) goto L_99CD1;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x6CU)), (uint8_t)0x59U);
    if (B0_ZF(cpu)) goto L_99CD1;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x6DU)), (uint8_t)0x59U);
    if (B0_ZF(cpu)) goto L_99CD1;
L_99CC7:
    { uint16_t _ea = (uint16_t)(0x54EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x10CU), (uint8_t)((uint8_t)0x31U));
L_99CD1:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x62U), (uint16_t)((uint16_t)0x0000U));
L_99CDB:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)), (uint16_t)0x0008U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_99CE4;
    goto L_99D8C;
L_99CE4:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)));
    b0_far_call(cpu, 0x81DBU, 0x0000U); /* dss_81db_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_99D14;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x62U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x55AU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x54EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x550U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x32U));
    goto L_99D2C;
L_99D14:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x62U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x55AU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x54EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x550U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x31U));
L_99D2C:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x62U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x564U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x55CU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x55EU)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x66U), (uint16_t)((uint16_t)0x0003U));
L_99D4A:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x62U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x564U)));
    cpu->cx = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x66U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x55CU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x55EU)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, cpu->cx));
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x66U)));
    cpu->si = (uint16_t)(b0_sub16(cpu, cpu->si, (uint16_t)0x0003U));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, cpu->bp));
    b0_push(cpu, cpu->ss);
    cpu->es = (uint16_t)(b0_pop(cpu));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si - 0x10U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x6U), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_or8(cpu, B0_AL(cpu), B0_AL(cpu)));
    if (B0_ZF(cpu)) goto L_99D83;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x66U)), (uint16_t)0x000FU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_99D83;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x66U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x66U)))));
    goto L_99D4A;
L_99D83:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x62U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x62U)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)))));
    goto L_99CDB;
L_99D8C:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x81DBU, 0x0000U); /* dss_81db_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x5U)), (uint8_t)0x59U);
    if (!B0_ZF(cpu)) goto L_99DAE;
    { uint16_t _ea = (uint16_t)(0x576U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    goto L_99DB7;
L_99DAE:
    { uint16_t _ea = (uint16_t)(0x576U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0002U));
L_99DB7:
    { uint16_t _ea = (uint16_t)(0x57AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x57EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x582U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x586U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x58AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x58EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x592U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(0x596U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x66U), (uint16_t)((uint16_t)0x0000U));
L_99E04:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x66U)), (uint16_t)0x000DU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_99E73;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x66U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x55AU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x54EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x550U)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x32U);
    if (!B0_ZF(cpu)) goto L_99E6E;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x60U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x66U)));
    b0_far_call(cpu, 0x9688U, 0x0000U); /* dtex_9688_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x60U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_99E6E;
    { uint16_t _ea = (uint16_t)(0x582U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x66U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x58AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5CU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x58EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x592U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x596U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    goto L_99E73;
L_99E6E:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x66U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x66U)))));
    goto L_99E04;
L_99E73:
    { uint16_t _ea = (uint16_t)(0x582U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x55AU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x54EU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x550U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x8U), (uint8_t)((uint8_t)0x33U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x58AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x81DBU, 0x0000U); /* dss_81db_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint16_t)((uint16_t)0x0000U));
L_99EA8:
    { uint16_t _ea = (uint16_t)(0x566U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U))));
    cpu->si = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->es = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si - 0x10U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_or8(cpu, B0_AL(cpu), B0_AL(cpu)));
    if (B0_ZF(cpu)) goto L_99EC6;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)))));
    goto L_99EA8;
L_99EC6:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x58EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x58AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x81B4U, 0x0000U); /* dss_81b4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint16_t)((uint16_t)0x0000U));
L_99EE6:
    { uint16_t _ea = (uint16_t)(0x566U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U))));
    cpu->si = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->es = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si - 0x26U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x10U), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_or8(cpu, B0_AL(cpu), B0_AL(cpu)));
    if (B0_ZF(cpu)) goto L_99F05;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)))));
    goto L_99EE6;
L_99F05:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x38U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x592U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x58EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x58AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x81ABU, 0x0000U); /* dss_81ab_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint16_t)((uint16_t)0x0000U));
L_99F2C:
    { uint16_t _ea = (uint16_t)(0x566U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U))));
    cpu->si = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->es = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si - 0x38U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x20U), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_or8(cpu, B0_AL(cpu), B0_AL(cpu)));
    if (B0_ZF(cpu)) goto L_99F4B;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)))));
    goto L_99F2C;
L_99F4B:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x46U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x596U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x592U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x58EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x58AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x81D0U, 0x0000U); /* dss_81d0_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint16_t)((uint16_t)0x0000U));
L_99F79:
    { uint16_t _ea = (uint16_t)(0x566U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U))));
    cpu->si = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->es = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si - 0x46U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x30U), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_or8(cpu, B0_AL(cpu), B0_AL(cpu)));
    if (B0_ZF(cpu)) goto L_99F98;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x64U)))));
    goto L_99F79;
L_99F98:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x15U)), (uint8_t)0x00U);
    if (!B0_ZF(cpu)) goto L_99FA8;
    { uint16_t _ea = (uint16_t)(0x54EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0xE4U), (uint8_t)((uint8_t)0x31U));
L_99FA8:
    { uint16_t _ea = (uint16_t)(0x59AU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_99FC8;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x14U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_99FC8;
    { uint16_t _ea = (uint16_t)(0x54EU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x102U), (uint8_t)((uint8_t)0x32U));
L_99FC8:
    b0_far_call(cpu, 0x8DEFU, 0x2D60U); /* dbg_8def_2d60 */
    b0_far_call(cpu, 0x97DDU, 0x0000U); /* dmm_97dd_0000 */
    b0_far_call(cpu, 0x9878U, 0x0000U); /* dmm_9878_0000 */
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9829U, 0x0000U); /* dmm_9829_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_far_call(cpu, 0x97BCU, 0x0000U); /* dmm_97bc_0000 */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9a05_0000 @ 9A05:0000 (phys 0x9A050, 46B, 21 insns)
 * @address 9A05:0000 (phys 0x9A050, 46 bytes, 21 insns)
 * @ghidra void FUN_9000_a050(void);
 * @calls dtex_93d8_0000(93D8:0000)
 */
uint16_t dmm_9a05_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0xB2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xB6U)));
    b0_misc_op(cpu, "cdq ");
    b0_idiv16(cpu, b0_rd16(cpu->cs, (uint16_t)(0xB8U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x93D8U, 0x0000U); /* dtex_93d8_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9a05_002e @ 9A05:002E (phys 0x9A07E, 24B, 12 insns)
 * @address 9A05:002E (phys 0x9A07E, 24 bytes, 12 insns)
 * @ghidra void FUN_9000_a07e(undefined2 param_1,undefined2 param_2);
 * @calls dmm_9a05_0000(9A05:0000)
 */
uint16_t dmm_9a05_002e(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0xB2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_far_call(cpu, 0x9A05U, 0x0000U); /* dmm_9a05_0000 */
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9a05_0046 @ 9A05:0046 (phys 0x9A096, 107B, 43 insns)
 * @address 9A05:0046 (phys 0x9A096, 107 bytes, 43 insns)
 * @ghidra void FUN_9000_a096(undefined2 param_1,int *param_2,int *param_3,int *param_4);
 * @calls dmm_9a05_002e(9A05:002E)
 */
uint16_t dmm_9a05_0046(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0020U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_9A0B6;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0040U)));
    goto L_9A0C0;
L_9A0B6:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0xFFE0U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9A0C0;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0040U)));
L_9A0C0:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->ax)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0064U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_9A0E2;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0064U));
    goto L_9A0EE;
L_9A0E2:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9A0EE;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_9A0EE:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x9A05U, 0x002EU); /* dmm_9a05_002e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9a11_0000 @ 9A11:0000 (phys 0x9A110, 173B, 52 insns)
 * @address 9A11:0000 (phys 0x9A110, 173 bytes, 52 insns)
 * @ghidra uint FUN_9000_a110(undefined2 param_1,int param_2,uint param_3);
 */
uint16_t dmm_9a11_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x000BU);
    if (!B0_ZF(cpu)) goto L_9A155;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0009U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_9A129;
    goto L_9A1B4;
L_9A129:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x22U))); return cpu->ax;
L_9A155:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xAEU)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xB0U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_9A16A:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9A1B4;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9A196;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_9A196;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_9A196;
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9A196;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x32U);
    if (!B0_ZF(cpu)) goto L_9A19F;
L_9A191:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    goto L_9A1B7;
L_9A196:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x000AU)));
    goto L_9A16A;
L_9A19F:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_9A1B4;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0011U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9A1B4;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0015U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_9A191;
L_9A1B4:
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
L_9A1B7:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9a1d_0000 @ 9A1D:0000 (phys 0x9A1D0, 195B, 44 insns)
 * @address 9A1D:0000 (phys 0x9A1D0, 195 bytes, 44 insns)
 * @ghidra char * FUN_9000_a1d0(undefined2 param_1,undefined1 *param_2);
 */
uint16_t dmm_9a1d_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, (uint16_t)0x0042U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0015U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_9A218;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x1CU))); return cpu->ax;
L_9A218:
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC4U)));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0xC6U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_9A22D:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9A28A;
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x9U)));
    b0_misc_op(cpu, "cwde ");
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!B0_ZF(cpu)) goto L_9A249;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x32U);
    if (!B0_ZF(cpu)) goto L_9A275;
L_9A244:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    goto L_9A28D;
L_9A249:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x000AU)));
    goto L_9A22D;
L_9A275:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x6U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_9A28A;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0011U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9A28A;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0015U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_9A244;
L_9A28A:
    cpu->ax = (uint16_t)((uint16_t)0xFFFFU);
L_9A28D:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9a2a_0000 @ 9A2A:0000 (phys 0x9A2A0, 701B, 222 insns)
 * @address 9A2A:0000 (phys 0x9A2A0, 701 bytes, 222 insns)
 * @ghidra void FUN_9000_a2a0(void);
 * @calls dss_81a8_0000(81A8:0000), dss_81ab_0000(81AB:0000), dss_81b4_0000(81B4:0000), dss_81c5_0000(81C5:0000), dss_81db_0000(81DB:0000), dss_81df_0000(81DF:0000)
 */
uint16_t dmm_9a2a_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0066U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5CU), (uint16_t)((uint16_t)0x02CAU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU), (uint16_t)(cpu->cs));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x60U), (uint16_t)((uint16_t)0x02DEU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5EU), (uint16_t)(cpu->cs));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x54U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x2BEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x50U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x56U), (uint16_t)((uint16_t)0x0000U));
L_9A2CA:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)), (uint16_t)0x0013U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9A2E8;
    { uint16_t _ea = (uint16_t)(0x2C2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x5CU); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5CU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5CU)))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x56U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)))));
    goto L_9A2CA;
L_9A2E8:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU), (uint16_t)((uint16_t)0x0001U));
L_9A2ED:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)), (uint16_t)0x0008U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_9A2F6;
    goto L_9A541;
L_9A2F6:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x58U), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)));
    b0_far_call(cpu, 0x81DBU, 0x0000U); /* dss_81db_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x5U)), (uint8_t)0x59U);
    if (B0_ZF(cpu)) goto L_9A365;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)), (uint16_t)0x0017U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_9A32A;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x56U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x2C2U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2C4U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2CU));
L_9A32A:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x56U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x2C2U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2C4U)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)((uint16_t)0x0000U));
L_9A344:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)), (uint16_t)0x0004U);
    if ((B0_SF(cpu) != B0_OF(cpu))) goto L_9A34D;
    goto L_9A53B;
L_9A34D:
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x56U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x2C2U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2C4U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x3FU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)))));
    goto L_9A344;
L_9A365:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)((uint16_t)0x0001U));
L_9A36A:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_9A375;
    goto L_9A53B;
L_9A375:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)));
    b0_far_call(cpu, 0x81B4U, 0x0000U); /* dss_81b4_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU), (uint16_t)((uint16_t)0x0001U));
L_9A38D:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x17U)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_9A398;
    goto L_9A535;
L_9A398:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x38U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)));
    b0_far_call(cpu, 0x81ABU, 0x0000U); /* dss_81ab_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x50U), (uint16_t)((uint16_t)0x0001U));
L_9A3B3:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U)));
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_9A3BE;
    goto L_9A52F;
L_9A3BE:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x48U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)));
    b0_far_call(cpu, 0x81C5U, 0x0000U); /* dss_81c5_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x48U)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x81A8U, 0x0000U); /* dss_81a8_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_9A3EC;
    goto L_9A4A3;
L_9A3EC:
    { uint16_t _ea = (uint16_t)(0x2BEU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x50U);
    if (!B0_ZF(cpu)) goto L_9A41C;
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x46U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)((uint16_t)0x0000U));
L_9A3FE:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)), (uint16_t)0x0013U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9A41C;
    { uint16_t _ea = (uint16_t)(0x2C2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x60U); cpu->si = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->es = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x60U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x60U)))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)))));
    goto L_9A3FE;
L_9A41C:
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x66U), (uint8_t)(B0_AL(cpu)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)));
    b0_far_call(cpu, 0x81DFU, 0x0000U); /* dss_81df_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x65U), (uint8_t)(B0_AL(cpu)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU)));
    b0_far_call(cpu, 0x81DFU, 0x0000U); /* dss_81df_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x64U), (uint8_t)(B0_AL(cpu)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)));
    b0_far_call(cpu, 0x81DFU, 0x0000U); /* dss_81df_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x63U), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x48U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x62U), (uint8_t)(B0_AL(cpu)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9A4A9;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)), (uint16_t)0x0017U);
    if ((B0_ZF(cpu) || (B0_SF(cpu) != B0_OF(cpu)))) goto L_9A471;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x56U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x2C2U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2C4U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2CU));
L_9A471:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)((uint16_t)0x0000U));
L_9A476:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)), (uint16_t)0x0005U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9A49E;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x56U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x2C2U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2C4U)));
    cpu->si = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->es = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si - 0x66U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)))));
    goto L_9A476;
L_9A49E:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x58U), (uint16_t)((uint16_t)0x0001U));
L_9A4A3:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x50U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x50U)))));
    goto L_9A3B3;
L_9A4A9:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)), (uint16_t)0x0401U);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_9A4DD;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)((uint16_t)0x0000U));
L_9A4B5:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)), (uint16_t)0x0005U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9A4A3;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x54U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x2C6U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2C8U)));
    cpu->si = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->es = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_add16(cpu, cpu->si, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U))));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->es, (uint16_t)(cpu->si - 0x66U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(B0_AL(cpu)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x52U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x52U)))));
    goto L_9A4B5;
L_9A4DD:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)), (uint16_t)0x0406U);
    if ((!B0_ZF(cpu) && (B0_SF(cpu) == B0_OF(cpu)))) goto L_9A4A3;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x54U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x2C6U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x2C8U)));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2BU));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x54U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x2C6U))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2EU));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x54U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x2C6U))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2EU));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x54U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x2C6U))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x2EU));
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x54U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U)))));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x2C6U))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x20U));
L_9A52F:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4EU)))));
    goto L_9A38D;
L_9A535:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4CU)))));
    goto L_9A36A;
L_9A53B:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4AU)))));
    goto L_9A2ED;
L_9A541:
    { uint16_t _ea = (uint16_t)(0x2C2U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    { uint16_t _ea = (uint16_t)(0x2C6U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x54U))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x00U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9a5a_00ff @ 9A5A:00FF (phys 0x9A69F, 1217B, 393 insns)
 * @address 9A5A:00FF (phys 0x9A69F, 1217 bytes, 393 insns)
 * @ghidra void FUN_9000_a69f(void);
 * @calls DMM_find_next_failure(9A5A:0000), common_io_in8_ptr(E07E:0000), common_str_copy(F98B:00A0), common_str_len(F98B:00E6), common_vrtx_qsignal(EFEB:0704), diag_prepare_screen(82B5:00D6), dss_81a8_0000(81A8:0000), dss_81ba_0000(81BA:0000), dss_81c5_0000(81C5:0000), dss_81db_0000(81DB:0000), ... (+19 more)
 */
uint16_t dmm_9a5a_00ff(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x00AAU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU), (uint16_t)((uint16_t)0x0000U));
L_9A6AD:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU)), (uint16_t)0x0005U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9A6C4;
    cpu->di = (uint16_t)(cpu->bp);
    b0_push(cpu, cpu->ss);
    cpu->ds = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU))));
    b0_wr8(cpu->ds, (uint16_t)(cpu->di - 0x96U), (uint8_t)((uint8_t)0x20U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU)))));
    goto L_9A6AD;
L_9A6C4:
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x48U), (uint8_t)((uint8_t)0xFCU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x47U), (uint8_t)((uint8_t)0x02U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x46U), (uint8_t)((uint8_t)0x01U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x50U), (uint8_t)((uint8_t)0xFCU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x4FU), (uint8_t)((uint8_t)0x02U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x4EU), (uint8_t)((uint8_t)0x03U));
    b0_far_call(cpu, 0x82B5U, 0x00D6U); /* diag_prepare_screen */
    { uint16_t _ea = (uint16_t)(0x5CCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x5C8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x5C4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x5C0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x82B5U, 0x02ADU); /* post_hw_82b5_02ad */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_far_call(cpu, 0x91B6U, 0x02A0U); /* dtex_91b6_02a0 */
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x5EEU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x5ECU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x5D6U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x5D4U)));
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2EU), (uint8_t)((uint8_t)0xFBU));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2DU), (uint8_t)((uint8_t)0x07U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2CU), (uint8_t)((uint8_t)0x72U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2BU), (uint8_t)((uint8_t)0x66U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2AU), (uint8_t)((uint8_t)0x00U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5CU), (uint16_t)((uint16_t)0x0000U));
L_9A73F:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5CU)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9A769;
    { uint16_t _ea = (uint16_t)(0x5CCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x5C8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x5C4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x5C0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x82B5U, 0x01DAU); /* post_hw_82b5_01da */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_9A769:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU), (uint16_t)((uint16_t)0x0000U));
L_9A76E:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU)), (uint16_t)0x0003U);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9A792;
    cpu->di = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x5F2U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->di + 0x5F0U)));
    b0_far_call(cpu, 0x91B6U, 0x05DFU); /* dtex_91b6_05df */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x5AU)))));
    goto L_9A76E;
L_9A792:
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x91B6U, 0x0697U); /* dtex_91b6_0697 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x5C0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_9A7AD;
    goto L_9A82F;
L_9A7AD:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x38U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x5CCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x5C8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x5C4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x81BAU, 0x0000U); /* dss_81ba_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x38U)));
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(0x5D8U))));
    cpu->dx = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x5DAU)));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x60U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5EU), (uint16_t)(cpu->dx));
L_9A7E8:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x60U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (!B0_ZF(cpu)) goto L_9A7F5;
    goto L_9A934;
L_9A7F5:
    cpu->si = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x60U)));
    cpu->di = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->si)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_shl16(cpu, cpu->di, (uint8_t)((uint8_t)0x01U)));
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x5DCU))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x5DEU)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x91U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x96U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x91B6U, 0x05DFU); /* dtex_91b6_05df */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x60U), (uint16_t)(b0_add16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x60U)), (uint16_t)0x0002U)));
    goto L_9A7E8;
L_9A82F:
    { uint16_t _ea = (uint16_t)(0x5C4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x45U), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(0x5C8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x44U), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(0x5CCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x43U), (uint8_t)(B0_AL(cpu)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4CU));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x5C0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xE082U, 0x0000U); /* far_e082_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_9A868:
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x5FEU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x5FCU)));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x5C0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xE091U, 0x0127U); /* far_e091_0127 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x58U), (uint16_t)(cpu->ax));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x56U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x58U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x4U)), (uint8_t)0xFCU);
    if (!B0_ZF(cpu)) goto L_9A899;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x5U)), (uint8_t)0x02U);
    if (B0_ZF(cpu)) goto L_9A8B6;
L_9A899:
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x5FEU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x5FCU)));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x5C0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xE0B7U, 0x005EU); /* far_e0b7_005e */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_9A8B6:
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x58U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x65U), (uint8_t)(B0_AL(cpu)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if (B0_ZF(cpu)) goto L_9A902;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0007U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00E6U); /* common_str_len */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_or16(cpu, cpu->ax, cpu->ax));
    if (B0_ZF(cpu)) goto L_9A902;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U)));
    cpu->ax = (uint16_t)(b0_add16(cpu, cpu->ax, (uint16_t)0x0007U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x91U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x96U));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x91B6U, 0x05DFU); /* dtex_91b6_05df */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_9A902:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x56U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x58U)));
    b0_far_call(cpu, 0xF0BBU, 0x032AU); /* far_f0bb_032a */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x54U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x5C0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xE082U, 0x0000U); /* far_e082_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x65U)), (uint8_t)0x01U);
    if (!B0_ZF(cpu)) goto L_9A934;
    goto L_9A868;
L_9A934:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x32U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x91B6U, 0x09A8U); /* dtex_91b6_09a8 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x5CCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x5C8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x5C4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    { uint16_t _ea = (uint16_t)(0x5C0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x81C5U, 0x0000U); /* dss_81c5_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x20U)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x81A8U, 0x0000U); /* dss_81a8_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (B0_ZF(cpu)) goto L_9A983;
    goto L_9AA15;
L_9A983:
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x602U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x600U)));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAAU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xF98BU, 0x00A0U); /* common_str_copy */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x5C0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x81DBU, 0x0000U); /* dss_81db_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x9CU), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(0x5C4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x81DFU, 0x0000U); /* dss_81df_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x9BU), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(0x5C8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x81DFU, 0x0000U); /* dss_81df_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x9AU), (uint8_t)(B0_AL(cpu)));
    { uint16_t _ea = (uint16_t)(0x5CCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x81DFU, 0x0000U); /* dss_81df_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x99U), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x20U)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x98U), (uint8_t)(B0_AL(cpu)));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x97U), (uint8_t)((uint8_t)0x00U));
    cpu->ax = (uint16_t)((uint16_t)0x000BU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x91B6U, 0x0697U); /* dtex_91b6_0697 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAAU));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x91B6U, 0x05DFU); /* dtex_91b6_05df */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_9AA15:
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x91B6U, 0x0697U); /* dtex_91b6_0697 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_9AA21:
    { uint16_t _ea = (uint16_t)(0x5E0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0xFFFFU);
    if (B0_ZF(cpu)) goto L_9AA3F;
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xEFEBU, 0x0704U); /* common_vrtx_qsignal */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x5E0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0xFFFFU));
L_9AA3F:
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x42U));
    b0_push(cpu, cpu->ax);
    { uint16_t _ea = (uint16_t)(0x5E4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0xF2EBU, 0x0000U); /* far_f2eb_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x62U), (uint16_t)(cpu->ax));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x63U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4202U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x63U), (uint8_t)(b0_and8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x63U)), (uint8_t)0x01U)));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x62U)), (uint16_t)0x0000U);
    if (!B0_ZF(cpu)) goto L_9AA7E;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x63U)), (uint8_t)0x01U);
    if (!B0_ZF(cpu)) goto L_9AA3F;
L_9AA7E:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x62U)), (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_9AA9E;
    { uint16_t _ea = (uint16_t)(0x5E0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x42U)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x3AU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x3CU)));
    b0_far_call(cpu, 0x935FU, 0x0000U); /* dtex_935f_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_9AABD;
L_9AA9E:
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x64U));
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x4206U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE07EU, 0x0000U); /* common_io_in8_ptr */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x64U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9369U, 0x0000U); /* dtex_9369_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_9AABD:
    b0_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x66U), (uint8_t)(B0_AL(cpu)));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x66U)));
    B0_SET_HI(cpu->ax, b0_sub8(cpu, B0_AH(cpu), B0_AH(cpu)));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9386U, 0x0000U); /* dtex_9386_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x66U)), (uint8_t)0x0DU);
    if (!B0_ZF(cpu)) goto L_9AB2D;
    { uint16_t _ea = (uint16_t)(0x5E8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x72U);
    if (!B0_ZF(cpu)) goto L_9AB19;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x5CEU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x5CCU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x5CAU)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x5C8U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x5C6U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x5C4U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x5C2U)));
    b0_push(cpu, b0_rd16(cpu->cs, (uint16_t)(0x5C0U)));
    b0_far_call(cpu, 0x82E9U, 0x0000U); /* post_hw_82e9_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0012U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5CU), (uint16_t)((uint16_t)0x0001U));
    goto L_9AB21;
L_9AB19:
    b0_far_call(cpu, 0x9A5AU, 0x0000U); /* DMM_find_next_failure */
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x5CU), (uint16_t)(cpu->ax));
L_9AB21:
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x91B6U, 0x0413U); /* dtex_91b6_0413 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_9AB2D:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x66U)), (uint8_t)0x58U);
    if (B0_ZF(cpu)) goto L_9AB3C;
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x66U)), (uint8_t)0x0DU);
    if (B0_ZF(cpu)) goto L_9AB3C;
    goto L_9AA21;
L_9AB3C:
    (void)b0_sub8(cpu, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x66U)), (uint8_t)0x58U);
    if (B0_ZF(cpu)) goto L_9AB45;
    goto L_9A73F;
L_9AB45:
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
 * @brief dmm_9aca_0000 @ 9ACA:0000 (phys 0x9ACA0, 404B, 74 insns)
 * @address 9ACA:0000 (phys 0x9ACA0, 404 bytes, 74 insns)
 * @ghidra int * FUN_9000_aca0(undefined2 param_1,int param_2,undefined2 param_3,undefined4 param_4);
 * @calls dmm_9825_0000(9825:0000), dmm_9829_0000(9829:0000), dmm_98a5_0000(98A5:0000), dmm_9a2a_0000(9A2A:0000), dmm_9afc_0000(9AFC:0000), dtex_94f2_0000(94F2:0000)
 */
uint16_t dmm_9aca_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0015U);
    if (B0_ZF(cpu)) goto L_9ACC3;
    { uint16_t _ea = (uint16_t)(0x194U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xDAU)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_9ACC3;
    cpu->ax = (uint16_t)((uint16_t)0x0015U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x94F2U, 0x0000U); /* dtex_94f2_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_9ACC3:
    { uint16_t _ea = (uint16_t)(0x194U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x116U)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_9ACDB;
    cpu->ax = (uint16_t)((uint16_t)0x001BU);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x94F2U, 0x0000U); /* dtex_94f2_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_9ACDB:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x001AU);
    if (!B0_ZF(cpu)) goto L_9AD18;
    { uint16_t _ea = (uint16_t)(0x198U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9AD01;
    { uint16_t _ea = (uint16_t)(0x194U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr8(cpu->ds, (uint16_t)(cpu->di + 0x10CU), (uint8_t)((uint8_t)0x33U));
    b0_far_call(cpu, 0x9825U, 0x0000U); /* dmm_9825_0000 */
    b0_far_call(cpu, 0x9A2AU, 0x0000U); /* dmm_9a2a_0000 */
    goto L_9AD21;
L_9AD01:
    { uint16_t _ea = (uint16_t)(0x198U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)((uint16_t)0x0006U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9829U, 0x0000U); /* dmm_9829_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    goto L_9AD21;
L_9AD18:
    { uint16_t _ea = (uint16_t)(0x198U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_9AD21:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x001CU);
    if (!B0_ZF(cpu)) goto L_9AD30;
    { uint16_t _ea = (uint16_t)(0x19CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    goto L_9AD50;
L_9AD30:
    { uint16_t _ea = (uint16_t)(0x19CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0005U);
    if (!B0_ZF(cpu)) goto L_9AD47;
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x001DU);
    if (!B0_ZF(cpu)) goto L_9AD47;
    b0_far_call(cpu, 0x98A5U, 0x0000U); /* dmm_98a5_0000 */
L_9AD47:
    { uint16_t _ea = (uint16_t)(0x19CU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_9AD50:
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(b0_inc16(cpu, cpu->ax));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0023U);
    if ((B0_CF(cpu) || B0_ZF(cpu))) goto L_9AD5C;
    goto L_9AE0E;
L_9AD5C:
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xC5U))); return cpu->ax;
L_9AE0E:
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x94F2U, 0x0000U); /* dtex_94f2_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0015U);
    if (!B0_ZF(cpu)) goto L_9AE30;
    { uint16_t _ea = (uint16_t)(0x194U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xDAU)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_9AE30;
    b0_far_call(cpu, 0x9AFCU, 0x0000U); /* dmm_9afc_0000 */
L_9AE30:
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9ae5_0000 @ 9AE5:0000 (phys 0x9AE50, 351B, 67 insns)
 * @address 9AE5:0000 (phys 0x9AE50, 351 bytes, 67 insns)
 * @ghidra void FUN_9000_ae50(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5,int *param_6);
 * @calls dmm_993d_0000(993D:0000), dss_81a8_0000(81A8:0000), dss_81c5_0000(81C5:0000)
 */
uint16_t dmm_9ae5_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0012U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)((uint16_t)0x0000U));
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x81C5U, 0x0000U); /* dss_81c5_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    b0_misc_op(cpu, "cwde ");
    cpu->bx = (uint16_t)((uint16_t)0x003EU);
    cpu->cx = (uint16_t)((uint16_t)0x0005U);
L_9AE80:
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(b0_inc16(cpu, cpu->bx));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    if ((--cpu->cx, cpu->cx != 0U && !B0_ZF(cpu))) goto L_9AE80;
    if (B0_ZF(cpu)) goto L_9AE8C;
    goto L_9AF42;
L_9AE8C:
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xAU))); return cpu->ax;
L_9AF42:
    B0_SET_LO(cpu->ax, b0_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    b0_misc_op(cpu, "cwde ");
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x81A8U, 0x0000U); /* dss_81a8_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!B0_ZF(cpu)) goto L_9AF84;
    { uint16_t _ea = (uint16_t)(0x160U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if (B0_ZF(cpu)) goto L_9AF67;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    goto L_9AF6F;
L_9AF67:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xFU)));
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
L_9AF6F:
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x12U); cpu->di = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0006U);
    if (!B0_CF(cpu)) goto L_9AF84;
    b0_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)((uint16_t)0x0006U));
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)((uint16_t)0x0001U));
L_9AF84:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)), (uint16_t)0x0000U);
    if (B0_ZF(cpu)) goto L_9AFA9;
    b0_push(cpu, cpu->ss);
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    b0_far_call(cpu, 0x993DU, 0x0000U); /* dmm_993d_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0010U));
L_9AFA9:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9afc_0000 @ 9AFC:0000 (phys 0x9AFC0, 432B, 108 insns)
 * @address 9AFC:0000 (phys 0x9AFC0, 432 bytes, 108 insns)
 * @calls bank0_nvram_init(8558:0099), common_beeper_alert(E065:0000), common_vrtx_delay_ms(EFEB:069E), dmm_97d0_0000(97D0:0000), dmm_9847_0000(9847:0000), dtex_959e_0000(959E:0000), dtex_9646_0000(9646:0000), dtex_96a8_0000(96A8:0000), far_e206_0000(E206:0000)
 */
uint16_t dmm_9afc_0000(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->si);
    b0_push(cpu, cpu->di);
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x8558U, 0x0099U); /* bank0_nvram_init */
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x1B0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1B4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1B8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xB2U)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_9B001;
    b0_far_call(cpu, 0x97D0U, 0x0000U); /* dmm_97d0_0000 */
L_9B001:
    { uint16_t _ea = (uint16_t)(0x1BCU); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if ((!B0_CF(cpu) && !B0_ZF(cpu))) goto L_9B079;
    cpu->ax = (uint16_t)(b0_shl16(cpu, cpu->ax, (uint8_t)((uint8_t)0x01U)));
    cpu->bx = (uint16_t)(cpu->ax);
    b0_indirect_jmp(cpu, b0_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x56U))); return cpu->ax;
L_9B079:
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)(b0_sub16(cpu, cpu->ax, cpu->ax));
    b0_push(cpu, cpu->ax);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0xE206U, 0x0000U); /* far_e206_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x1B4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (B0_ZF(cpu)) goto L_9B0A5;
    cpu->ax = (uint16_t)((uint16_t)0x0032U);
    b0_push(cpu, cpu->ax);
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x9646U, 0x0000U); /* dtex_9646_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_9B0A5:
    { uint16_t _ea = (uint16_t)(0x1B4U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, (uint16_t)0x0003U);
    if (!B0_ZF(cpu)) goto L_9B0E1;
    { uint16_t _ea = (uint16_t)(0x1B8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xB2U)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_9B0E1;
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
L_9B0E1:
    { uint16_t _ea = (uint16_t)(0x1B8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xBCU)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_9B16A;
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xC6U)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_9B14A;
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_9B0F9:
    (void)b0_sub16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x000DU);
    if ((B0_SF(cpu) == B0_OF(cpu))) goto L_9B129;
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_imul16(cpu, b0_rd16(cpu->cs, (uint16_t)(0x1D4U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(b0_add16(cpu, cpu->di, b0_rd16(cpu->cs, (uint16_t)(0x1B8U))));
    cpu->ds = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(0x1BAU)));
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x30U);
    if (B0_ZF(cpu)) goto L_9B124;
    b0_push(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    b0_far_call(cpu, 0x9847U, 0x0000U); /* dmm_9847_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_9B124:
    b0_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(b0_inc16(cpu, b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_9B0F9;
L_9B129:
    { uint16_t _ea = (uint16_t)(0x1D6U); cpu->si = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->es = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x1C0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)b0_sub16(cpu, cpu->ax, b0_rd16(cpu->es, (uint16_t)(cpu->si)));
    if (B0_ZF(cpu)) goto L_9B159;
    b0_push(cpu, cpu->ax);
    b0_far_call(cpu, 0x959EU, 0x0000U); /* dtex_959e_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    b0_far_call(cpu, 0x96A8U, 0x0000U); /* dtex_96a8_0000 */
    goto L_9B159;
L_9B14A:
    { uint16_t _ea = (uint16_t)(0x1C0U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    b0_push(cpu, b0_rd16(cpu->ds, (uint16_t)(cpu->di)));
    b0_far_call(cpu, 0x9847U, 0x0000U); /* dmm_9847_0000 */
    cpu->sp = (uint16_t)(b0_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_9B159:
    { uint16_t _ea = (uint16_t)(0x1B8U); cpu->di = (uint16_t)(b0_rd16(cpu->cs, _ea)); cpu->ds = b0_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)b0_sub8(cpu, b0_rd8(cpu->ds, (uint16_t)(cpu->di + 0xB2U)), (uint8_t)0x33U);
    if (!B0_ZF(cpu)) goto L_9B16A;
    b0_far_call(cpu, 0x97D0U, 0x0000U); /* dmm_97d0_0000 */
L_9B16A:
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    cpu->di = (uint16_t)(b0_pop(cpu));
    cpu->si = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}

/**
 * @brief dmm_9b1a_0020 @ 9B1A:0020 (phys 0x9B1C0, 49B, 24 insns)
 * @address 9B1A:0020 (phys 0x9B1C0, 49 bytes, 24 insns)
 * @ghidra undefined2 FUN_9000_b1c0(undefined2 param_1,float *param_2);
 */
uint16_t dmm_9b1a_0020(b0_cpu_t *cpu)
{
    b0_push(cpu, cpu->bp);
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(b0_sub16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x6U); cpu->bx = (uint16_t)(b0_rd16(cpu->ss, _ea)); cpu->ds = b0_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    b0_fpu_op(cpu, "fld dword ptr [bx]");
    b0_fpu_op(cpu, "fxam ");
    b0_fpu_op(cpu, "fnstsw word ptr [bp - 2]");
    b0_fpu_op(cpu, "fstp st(0)");
    cpu->ax = (uint16_t)(b0_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    B0_SET_LO(cpu->bx, B0_AH(cpu));
    cpu->bx = (uint16_t)(b0_and16(cpu, cpu->bx, (uint16_t)0x0007U));
    B0_SET_HI(cpu->ax, b0_and8(cpu, B0_AH(cpu), (uint8_t)0x40U));
    B0_SET_HI(cpu->ax, b0_shr8(cpu, B0_AH(cpu), (uint8_t)((uint8_t)0x03U)));
    B0_SET_LO(cpu->bx, b0_or8(cpu, B0_BL(cpu), B0_AH(cpu)));
    cpu->bx = (uint16_t)(b0_shl16(cpu, cpu->bx, (uint8_t)((uint8_t)0x01U)));
    cpu->ax = (uint16_t)(b0_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(b0_pop(cpu));
    return cpu->ax;
}
