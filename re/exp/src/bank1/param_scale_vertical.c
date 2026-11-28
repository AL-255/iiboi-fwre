/**
 * @file param_scale_vertical.c
 * @brief Tektronix 11801 Executive Processor — Bank 1: Scale Engine, Instrument Master, Vertical/Horizontal/Probe/Cursor/TDR Classes 25..39 (A55E..AAE7).
 *
 * Physical ROM Region : 0xA55E0 .. 0xAAE6E (69 functions)
 * Architecture        : Intel 80286 Real Mode + Intel 80287 FPU
 * Compiler            : Intel iC-86 (large memory model)
 */

#include "bank1_internal.h"
/* ============================================================================
 * A55E:0000 (phys 0xA55E0..0xA56AC, size=205B, 80 insns)
 * ============================================================================ */
uint16_t b1_a55e_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA55EU, es = 0xA55EU, ss = 0x1130U, cs = 0xA55EU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xB6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0043;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0043;
    ax = (uint16_t)(0x38U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x150a))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x1506)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1508)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = b1_call_far(0xF9A4U, 0x0000U, ax, dx); /* ext_memcpy_ds */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_00c4;
L_003e:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_00c7;
L_0043:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_003e;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xb6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_bada_0145(); /* BADA:0145 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_003e;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(ax));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0x9e))) & 0xFFU));
    /* cwde  */
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0xa6)))); /* fld qword ptr [bp - 0xa6] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xe] */
    (void)b1_fpu_pop();
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0x9d))) & 0xFFU));
    /* cwde  */
    b1_wr16(ds, (uint16_t)(di + 0x18), (uint16_t)(ax));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0x9c))) & 0xFFU));
    /* cwde  */
    b1_wr16(ds, (uint16_t)(di + 0xc), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x9a)));
    b1_wr16(ds, (uint16_t)(di + 0x16), (uint16_t)(ax));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0x9b))) & 0xFFU));
    /* cwde  */
    b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)(ax));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0x88))) & 0xFFU));
    /* cwde  */
    b1_wr16(ds, (uint16_t)(di + 0x1c), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x87)));
    b1_wr16(ds, (uint16_t)(di + 0x36), (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0xae)))); /* fld qword ptr [bp - 0xae] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x90)))); /* fld qword ptr [bp - 0x90] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x26), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x26] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x98)))); /* fld qword ptr [bp - 0x98] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x1e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x1e] */
    (void)b1_fpu_pop();
L_00c4:;
    ax = (uint16_t)(0x1U);
L_00c7:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A55E:00CD (phys 0xA56AD..0xA578F, size=227B, 89 insns)
 * ============================================================================ */
uint16_t b1_a55e_00cd(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA55EU, es = 0xA55EU, ss = 0x1130U, cs = 0xA55EU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xB6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0110;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0110;
    ax = (uint16_t)(0x38U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x150a))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x1506)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1508)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF9A4U, 0x0000U, ax, dx); /* ext_memcpy_ds */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_01a7;
L_010b:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_01aa;
L_0110:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_010b;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xb6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_bada_0145(); /* BADA:0145 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ds, (uint16_t)(di + 0xa))) & 0xFFU));
    /* cwde  */
    cx = (uint16_t)(ax);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(((uint8_t)(cx & 0xFFU))) & 0xFFU));
    b1_wr8(ss, (uint16_t)(bp - 0x9e), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xe)))); /* fld qword ptr [di + 0xe] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0xa6), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0xa6] */
    (void)b1_fpu_pop();
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ds, (uint16_t)(di + 0x18))) & 0xFFU));
    /* cwde  */
    cx = (uint16_t)(ax);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(((uint8_t)(cx & 0xFFU))) & 0xFFU));
    b1_wr8(ss, (uint16_t)(bp - 0x9d), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ds, (uint16_t)(di + 0xc))) & 0xFFU));
    /* cwde  */
    cx = (uint16_t)(ax);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(((uint8_t)(cx & 0xFFU))) & 0xFFU));
    b1_wr8(ss, (uint16_t)(bp - 0x9c), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x16)));
    b1_wr16(ss, (uint16_t)(bp - 0x9a), (uint16_t)(ax));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ds, (uint16_t)(di + 0x1a))) & 0xFFU));
    /* cwde  */
    cx = (uint16_t)(ax);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(((uint8_t)(cx & 0xFFU))) & 0xFFU));
    b1_wr8(ss, (uint16_t)(bp - 0x9b), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1c)));
    b1_wr8(ss, (uint16_t)(bp - 0x88), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x36)));
    b1_wr16(ss, (uint16_t)(bp - 0x87), (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0xae), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0xae] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x26)))); /* fld qword ptr [di + 0x26] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x90), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x90] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x1e)))); /* fld qword ptr [di + 0x1e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x98), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x98] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xb6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_bada_0211(); /* BADA:0211 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_01a7:;
    ax = (uint16_t)(0x1U);
L_01aa:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A55E:01B0 (phys 0xA5790..0xA5813, size=132B, 48 insns)
 * ============================================================================ */
uint16_t b1_a55e_01b0(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA55EU, es = 0xA55EU, ss = 0x1130U, cs = 0xA55EU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
L_01bd:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_022e;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x150c)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x150e)));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0229;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x150a))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1506)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1508)));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0229;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x150a))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1506)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0229;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a55e_03a9(); /* A55E:03A9 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a55e_0be9(); /* A55E:0BE9 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0229:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_01bd;
L_022e:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A55E:0234 (phys 0xA5814..0xA58E9, size=214B, 88 insns)
 * ============================================================================ */
uint16_t b1_a55e_0234(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA55EU, es = 0xA55EU, ss = 0x1130U, cs = 0xA55EU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x20U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8))));
    ax = b1_a785_0bc1(); /* A785:0BC1 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x1522)))); /* fild word ptr cs:[0x1522] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x20] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 4)))); /* fld dword ptr [bp - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [di + 0x1e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr cs:[0x151a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x18] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1512)))); /* fld qword ptr cs:[0x1512] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr cs:[0x151a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x1510)))); /* fild word ptr cs:[0x1510] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x18] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x20] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF7CBU, 0x002FU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0xc), (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x1522)))); /* fild word ptr cs:[0x1522] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x20] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 4)))); /* fld dword ptr [bp - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [di + 0x26] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr cs:[0x151a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x18] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1512)))); /* fld qword ptr cs:[0x1512] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr cs:[0x151a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x1510)))); /* fild word ptr cs:[0x1510] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x18] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x20] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF7CBU, 0x002FU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)(ax));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A55E:030A (phys 0xA58EA..0xA5988, size=159B, 55 insns)
 * ============================================================================ */
uint16_t b1_a55e_030a(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA55EU, es = 0xA55EU, ss = 0x1130U, cs = 0xA55EU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x24U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x24), (uint16_t)(0x0U));
L_0317:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x24))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0320;
    goto L_03a3;
L_0320:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x24)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x150c)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x150e)));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_039d;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x24)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x150a))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1506)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1508)));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_039d;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x24)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x150a))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1506)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_039d;
    b1_wr16(ss, (uint16_t)(bp - 0x1e), (uint16_t)(0x157U));
    ax = (uint16_t)(0xF000U);
    b1_wr16(ss, (uint16_t)(bp - 0x22), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x22U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x22);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1524)));
    ds = b1_rd16(cs, (uint16_t)((0x1524) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1528)));
    ds = b1_rd16(cs, (uint16_t)((0x1528) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_03a3;
L_039d:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x24))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x24), (uint16_t)(cmp_a));
    goto L_0317;
L_03a3:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A55E:03A9 (phys 0xA5989..0xA5C06, size=638B, 253 insns)
 * ============================================================================ */
uint16_t b1_a55e_03a9(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA55EU, es = 0xA55EU, ss = 0x1130U, cs = 0xA55EU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x9EU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_c52b_1442(); /* C52B:1442 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_03c6;
    ax = b1_call_far(0xFFFFU, 0x0005U, ax, dx); /* ext_fatal_panic_vector */
L_03c6:;
    ax = (uint16_t)(bp - 0x38);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0x3c), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x3a), (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a55e_0000(); /* A55E:0000 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x42), (uint16_t)(0x60U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x152c)));
    ds = b1_rd16(cs, (uint16_t)((0x152c) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x40), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0400;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_c7bf_107d(); /* C7BF:107D */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0406;
L_0400:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((ax) + (0x4U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0406:;
    b1_wr16(ss, (uint16_t)(bp - 0x3e), (uint16_t)(ax));
L_0409:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x4c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x152c)));
    ds = b1_rd16(cs, (uint16_t)((0x152c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF2EBU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0409;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x42);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x4c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x152c)));
    ds = b1_rd16(cs, (uint16_t)((0x152c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF5F3U, 0x0F3CU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0464;
    ax = (uint16_t)(0x1U);
    goto L_0621;
L_0464:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0470;
    goto L_0539;
L_0470:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x86);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x82);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a785_0b8f(); /* A785:0B8F */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1512)))); /* fld qword ptr cs:[0x1512] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr cs:[0x151a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x9e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x9e] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x46)));
    cmp_a = (uint16_t)((ax) + (0x1F40U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF9CAU, 0x0020U, ax, dx); /* ext_fpu_load_i16 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x96), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x96] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x1510)))); /* fild word ptr cs:[0x1510] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x9e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x8e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x8e] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fld1  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x8e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x96] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr cs:[0x151a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [bp - 0x82] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd dword ptr [bp - 0x86] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x1e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x1e] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1512)))); /* fld qword ptr cs:[0x1512] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr cs:[0x151a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x9e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x9e] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x44)));
    cmp_a = (uint16_t)((ax) + (0x1F40U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF9CAU, 0x0020U, ax, dx); /* ext_fpu_load_i16 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x96), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x96] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x1510)))); /* fild word ptr cs:[0x1510] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x9e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x8e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x8e] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fld1  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x8e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x96] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr cs:[0x151a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [bp - 0x82] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd dword ptr [bp - 0x86] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x26), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x26] */
    (void)b1_fpu_pop();
L_0539:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x48)));
    b1_wr16(ds, (uint16_t)(di + 0x36), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a55e_00cd(); /* A55E:00CD */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x54);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x54)))); /* fld qword ptr [bp - 0x54] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b251_062c(); /* B251:062C */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x5c), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x5c] */
    (void)b1_fpu_pop();
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x48))); cmp_b = (uint16_t)(0xFFFFU);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_0588;
    b1_wr16(ss, (uint16_t)(bp - 0x48), (uint16_t)(0x0U));
L_0588:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x64);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x48)))); /* fild word ptr [bp - 0x48] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x64] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x5c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x6c), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x6c] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x6e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xCU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6e))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0600;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6e))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_05d4;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1530)))); /* fld qword ptr cs:[0x1530] */
    goto L_05da;
L_05d4:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1538)))); /* fld qword ptr cs:[0x1538] */
L_05da:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x76), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x76] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x7e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x76)))); /* fld qword ptr [bp - 0x76] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x7e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x6c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x6c), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x6c] */
    (void)b1_fpu_pop();
L_0600:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x6c)))); /* fld qword ptr [bp - 0x6c] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_b251_06b9(); /* B251:06B9 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x6c), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x6c] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x6c)))); /* fld qword ptr [bp - 0x6c] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0621:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A55E:0627 (phys 0xA5C07..0xA5ECC, size=710B, 267 insns)
 * ============================================================================ */
uint16_t b1_a55e_0627(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA55EU, es = 0xA55EU, ss = 0x1130U, cs = 0xA55EU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6AU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8))));
    ax = b1_c52b_1442(); /* C52B:1442 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0646;
    ax = b1_call_far(0xFFFFU, 0x0005U, ax, dx); /* ext_fatal_panic_vector */
L_0646:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0654;
    goto L_071f;
L_0654:;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x15U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_b251_06b9(); /* B251:06B9 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x4a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x4a] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x4a)))); /* fld qword ptr [bp - 0x4a] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b251_062c(); /* B251:062C */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x4a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x4a] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1540)))); /* fld qword ptr cs:[0x1540] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x4a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x4a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x4a] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x4a)))); /* fld qword ptr [bp - 0x4a] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x52);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF7CBU, 0x0009U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(0x1CU));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x52);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF9A4U, 0x0000U, ax, dx); /* ext_memcpy_ds */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1548)));
    ds = b1_rd16(cs, (uint16_t)((0x1548) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0710;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_07e0(); /* A85C:07E0 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0710:;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xCU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    goto L_089c;
L_071f:;
    b1_wr16(ss, (uint16_t)(bp - 0x24), (uint16_t)(0x16U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    b1_wr16(ss, (uint16_t)(bp - 0x22), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    b1_wr16(ss, (uint16_t)(bp - 0x1e), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0748;
    b1_wr16(ss, (uint16_t)(bp - 0x1c), (uint16_t)(0x1U));
    goto L_074d;
L_0748:;
    b1_wr16(ss, (uint16_t)(bp - 0x1c), (uint16_t)(0x0U));
L_074d:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_075d;
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(0x1U));
    goto L_0762;
L_075d:;
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(0x0U));
L_0762:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x24);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a55e_0234(); /* A55E:0234 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x10U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x24);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    b1_wr16(ss, (uint16_t)(bp - 0x28), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_07a4;
    b1_wr16(ss, (uint16_t)(bp - 0x26), (uint16_t)(0x1U));
    goto L_07a9;
L_07a4:;
    b1_wr16(ss, (uint16_t)(bp - 0x26), (uint16_t)(0xFFFFU));
L_07a9:;
    b1_wr16(ss, (uint16_t)(bp - 0x2a), (uint16_t)(0x18U));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x2a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    b1_wr16(ss, (uint16_t)(bp - 0x2e), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0814;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x1522)))); /* fild word ptr cs:[0x1522] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x6a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x6a] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xe)))); /* fld qword ptr [di + 0xe] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr cs:[0x151a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x62), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x62] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1512)))); /* fld qword ptr cs:[0x1512] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr cs:[0x151a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x5a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x5a] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x1510)))); /* fild word ptr cs:[0x1510] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x5a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x62] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x6a] */
    goto L_0821;
L_0814:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xe)))); /* fld qword ptr [di + 0xe] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0x154c] */
L_0821:;
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF7CBU, 0x002FU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x2c), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x30), (uint16_t)(0x17U));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x30);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    b1_wr16(ss, (uint16_t)(bp - 0x34), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x16)));
    b1_wr16(ss, (uint16_t)(bp - 0x32), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x36), (uint16_t)(0x19U));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x36);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    b1_wr16(ss, (uint16_t)(bp - 0x3a), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1c)));
    b1_wr16(ss, (uint16_t)(bp - 0x38), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x3c), (uint16_t)(0x1AU));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x3c);
L_089c:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x42);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = b1_9b4e_0000(); /* 9B4E:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x42))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_08e7;
    b1_wr16(ss, (uint16_t)(bp - 0x40), (uint16_t)(0x20U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    b1_wr16(ss, (uint16_t)(bp - 0x3e), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x40);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_08e7:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A55E:08ED (phys 0xA5ECD..0xA5F4A, size=126B, 53 insns)
 * ============================================================================ */
uint16_t b1_a55e_08ed(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA55EU, es = 0xA55EU, ss = 0x1130U, cs = 0xA55EU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
L_08fa:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a1e9_026a(); /* A1E9:026A */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0965;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_08fa;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)((ax) + (0x2U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_08fa;
L_0965:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A55E:096B (phys 0xA5F4B..0xA61C8, size=638B, 226 insns)
 * ============================================================================ */
uint16_t b1_a55e_096b(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA55EU, es = 0xA55EU, ss = 0x1130U, cs = 0xA55EU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x56U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x38);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a55e_0000(); /* A55E:0000 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(bp - 0x38);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0x3c), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x3a), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1AU);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0999;
    goto L_0be3;
L_0999:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_09d8;
    case 1U: goto L_0a14;
    case 2U: goto L_0a05;
    case 3U: goto L_0a20;
    case 4U: goto L_0a2c;
    case 5U: goto L_0a54;
    case 6U: goto L_0a60;
    case 7U: goto L_0a6c;
    case 8U: goto L_0a78;
    case 9U: goto L_0a91;
    case 10U: goto L_0aa7;
    case 11U: goto L_0abd;
    case 12U: goto L_0a84;
    case 13U: goto L_0b4d;
    case 14U: goto L_0ba3;
    case 15U: goto L_0bca;
    case 16U: goto L_0bd3;
    case 17U: goto L_0bca;
    case 18U: goto L_0bdc;
    case 19U: goto L_0be3;
    case 20U: goto L_09e7;
    case 21U: goto L_0a35;
    case 22U: goto L_0a9b;
    case 23U: goto L_0ab1;
    case 24U: goto L_0b01;
    case 25U: goto L_0bbf;
    case 26U: goto L_0b77;
    default: break;
    }
L_09d8:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
L_09de:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
    goto L_0be3;
L_09e7:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0444(); /* CF28:0444 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_09de;
L_0a05:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xa)));
L_0a0f:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_0be3;
L_0a14:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 8)));
    goto L_0a0f;
L_0a20:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xc)));
    goto L_0a0f;
L_0a2c:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
L_0a2f:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xe)))); /* fld qword ptr [di + 0xe] */
    goto L_09de;
L_0a35:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0a2f;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xe)))); /* fld qword ptr [di + 0xe] */
L_0a45:;
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_05ce(); /* CF28:05CE */
L_0a4f:;
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_09de;
L_0a54:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x16)));
    goto L_0a0f;
L_0a60:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x18)));
    goto L_0a0f;
L_0a6c:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x1a)));
    goto L_0a0f;
L_0a78:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x1c)));
    goto L_0a0f;
L_0a84:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x36)));
    goto L_0a0f;
L_0a91:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x1e)))); /* fld qword ptr [di + 0x1e] */
    goto L_09de;
L_0a9b:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x1e)))); /* fld qword ptr [di + 0x1e] */
    goto L_0a45;
L_0aa7:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x26)))); /* fld qword ptr [di + 0x26] */
    goto L_09de;
L_0ab1:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x26)))); /* fld qword ptr [di + 0x26] */
    goto L_0a45;
L_0abd:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0ace;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xe)))); /* fld qword ptr [di + 0xe] */
    goto L_0afb;
L_0ace:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x1e)))); /* fld qword ptr [di + 0x1e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x4e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x4e] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xe)))); /* fld qword ptr [di + 0xe] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x46), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x46] */
    (void)b1_fpu_pop();
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x26)))); /* fld qword ptr [di + 0x26] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr es:[si + 0x1e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x46] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr cs:[0x1554] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x4e] */
L_0afb:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
L_0b01:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0b12;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xe)))); /* fld qword ptr [di + 0xe] */
    goto L_0b3f;
L_0b12:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x1e)))); /* fld qword ptr [di + 0x1e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x56), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x56] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xe)))); /* fld qword ptr [di + 0xe] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x4e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x4e] */
    (void)b1_fpu_pop();
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x26)))); /* fld qword ptr [di + 0x26] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr es:[si + 0x1e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x4e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr cs:[0x1554] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x56] */
L_0b3f:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x46), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x46] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x46)))); /* fld qword ptr [bp - 0x46] */
    goto L_0a45;
L_0b4d:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0b6e;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x151a)))); /* fld qword ptr cs:[0x151a] */
L_0b5e:;
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a785_0c00(); /* A785:0C00 */
    goto L_0a4f;
L_0b6e:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x155c)))); /* fld qword ptr cs:[0x155c] */
    goto L_09de;
L_0b77:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = (uint16_t)(0xDU);
L_0b80:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a55e_096b(); /* A55E:096B */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0be3;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    goto L_0a45;
L_0ba3:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0bb6;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1512)))); /* fld qword ptr cs:[0x1512] */
    goto L_0b5e;
L_0bb6:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1564)))); /* fld qword ptr cs:[0x1564] */
    goto L_09de;
L_0bbf:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = (uint16_t)(0xEU);
    goto L_0b80;
L_0bca:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    goto L_0be3;
L_0bd3:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xFU));
    goto L_0be3;
L_0bdc:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x7U));
L_0be3:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A55E:0BE9 (phys 0xA61C9..0xA6A25, size=2141B, 742 insns)
 * ============================================================================ */
uint16_t b1_a55e_0be9(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA55EU, es = 0xA55EU, ss = 0x1130U, cs = 0xA55EU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x9EU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x38);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a55e_0000(); /* A55E:0000 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(bp - 0x38);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0x3c), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x3a), (uint16_t)(dx));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0c21;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_c7bf_107d(); /* C7BF:107D */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x4e), (uint16_t)(ax));
L_0c21:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x50);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x4e))));
    ax = b1_9b4e_0000(); /* 9B4E:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x13U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0c40;
    goto L_1440;
L_0c40:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0cb1;
    case 1U: goto L_12a2;
    case 2U: goto L_1238;
    case 3U: goto L_12b1;
    case 4U: goto L_130f;
    case 5U: goto L_1380;
    case 6U: goto L_0dfc;
    case 7U: goto L_1075;
    case 8U: goto L_13d2;
    case 9U: goto L_1104;
    case 10U: goto L_11b4;
    case 11U: goto L_1440;
    case 12U: goto L_1425;
    case 13U: goto L_1440;
    case 14U: goto L_1440;
    case 15U: goto L_1440;
    case 16U: goto L_1440;
    case 17U: goto L_1440;
    case 18U: goto L_1440;
    case 19U: goto L_0c71;
    default: break;
    }
L_0c71:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x156c)));
    ds = b1_rd16(cs, (uint16_t)((0x156c) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0ca8;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0ca8;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    si = (uint16_t)(((uint16_t)(si) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((si) + (b1_rd16(cs, (uint16_t)(0x1570)))); cmp_b = 0U; si = (uint16_t)(cmp_a);
    es = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1572)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(es, (uint16_t)(si), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr es:[si] */
    (void)b1_fpu_pop();
L_0ca8:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c))));
    goto L_1435;
L_0cb1:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x156c)));
    ds = b1_rd16(cs, (uint16_t)((0x156c) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0ce8;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0ce8;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    si = (uint16_t)(((uint16_t)(si) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((si) + (b1_rd16(cs, (uint16_t)(0x1570)))); cmp_b = 0U; si = (uint16_t)(cmp_a);
    es = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1572)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(es, (uint16_t)(si), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr es:[si] */
    (void)b1_fpu_pop();
L_0ce8:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a55e_00cd(); /* A55E:00CD */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0d02;
    goto L_1440;
L_0d02:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b251_062c(); /* B251:062C */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x4c), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x4c] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x4c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a927_0489(); /* A927:0489 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0d47;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0d47;
    goto L_0de9;
L_0d47:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1540)))); /* fld qword ptr cs:[0x1540] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x4c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x4c), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x4c] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x4c)))); /* fld qword ptr [bp - 0x4c] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x44);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF7CBU, 0x0009U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x44);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x5a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF9A4U, 0x0000U, ax, dx); /* ext_memcpy_ds */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x5e), (uint16_t)(0x1CU));
    ax = b1_call_far(0xD035U, 0x0000U, ax, dx); /* tbc_stop_and_sync */
    b1_wr16(ss, (uint16_t)(bp - 0x52), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1548)));
    ds = b1_rd16(cs, (uint16_t)((0x1548) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0da5;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x5a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_07e0(); /* A85C:07E0 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0da5:;
    ax = (uint16_t)(0xCU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x5e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a55e_08ed(); /* A55E:08ED */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_88f6_1158(); /* 88F6:1158 */
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_9cba_1a4e(); /* 9CBA:1A4E */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x52))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0dd5;
    b1_wr16(ss, (uint16_t)(bp - 0x52), (uint16_t)(0x2U));
L_0dd5:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x52);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bb96_0314(); /* BB96:0314 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0de9:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_b38c_0000(); /* B38C:0000 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_8b27_00e9(); /* 8B27:00E9 */
    goto L_1440;
L_0dfc:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x18)));
    if ((cmp_a) != (cmp_b)) goto L_0e0d;
    goto L_0f2e;
L_0e0d:;
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0e7d;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0e7d;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x26)))); /* fld qword ptr [di + 0x26] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr es:[si + 0x1e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x8e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x8e] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xe)))); /* fld qword ptr [di + 0xe] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr es:[si + 0x1e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0x1554] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x8e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xe] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xe)))); /* fld qword ptr [di + 0xe] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x155c] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_0e5d;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x155c)))); /* fld qword ptr cs:[0x155c] */
    goto L_0f27;
L_0e5d:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xe)))); /* fld qword ptr [di + 0xe] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x1564] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_0e74;
    goto L_0f2e;
L_0e74:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1564)))); /* fld qword ptr cs:[0x1564] */
    goto L_0f27;
L_0e7d:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0e8a;
    goto L_0f2e;
L_0e8a:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0e96;
    goto L_0f2e;
L_0e96:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x26)))); /* fld qword ptr [di + 0x26] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr es:[si + 0x1e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x9e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x9e] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xe)))); /* fld qword ptr [di + 0xe] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr cs:[0x1554] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x9e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr es:[si + 0x1e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xe] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x151a)))); /* fld qword ptr cs:[0x151a] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a785_0c00(); /* A785:0C00 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x8e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x8e] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1512)))); /* fld qword ptr cs:[0x1512] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a785_0c00(); /* A785:0C00 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x96), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x96] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xe)))); /* fld qword ptr [di + 0xe] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp - 0x8e] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_0f0f;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x8e)))); /* fld qword ptr [bp - 0x8e] */
    goto L_0f27;
L_0f0f:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xe)))); /* fld qword ptr [di + 0xe] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp - 0x96] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0f2e;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x96)))); /* fld qword ptr [bp - 0x96] */
L_0f27:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xe] */
    (void)b1_fpu_pop();
L_0f2e:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x18), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a55e_00cd(); /* A55E:00CD */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0f52;
    goto L_1440;
L_0f52:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0f5e;
    goto L_104c;
L_0f5e:;
    b1_wr16(ss, (uint16_t)(bp - 0x6e), (uint16_t)(0x16U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x4e)));
    b1_wr16(ss, (uint16_t)(bp - 0x6c), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x50)));
    b1_wr16(ss, (uint16_t)(bp - 0x6a), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x4e)));
    b1_wr16(ss, (uint16_t)(bp - 0x68), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0f84;
    b1_wr16(ss, (uint16_t)(bp - 0x66), (uint16_t)(0x1U));
    goto L_0f89;
L_0f84:;
    b1_wr16(ss, (uint16_t)(bp - 0x66), (uint16_t)(0x0U));
L_0f89:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0f99;
    b1_wr16(ss, (uint16_t)(bp - 0x64), (uint16_t)(0x1U));
    goto L_0f9e;
L_0f99:;
    b1_wr16(ss, (uint16_t)(bp - 0x64), (uint16_t)(0x0U));
L_0f9e:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x6e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c))));
    ax = b1_a55e_0234(); /* A55E:0234 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x10U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x6e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x4e)));
    b1_wr16(ss, (uint16_t)(bp - 0x78), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0fde;
    goto L_1370;
L_0fde:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x1522)))); /* fild word ptr cs:[0x1522] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x9e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x9e] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xe)))); /* fld qword ptr [di + 0xe] */
L_0fed:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr cs:[0x151a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x96), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x96] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1512)))); /* fld qword ptr cs:[0x1512] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr cs:[0x151a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x8e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x8e] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x1510)))); /* fild word ptr cs:[0x1510] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x8e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x96] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x9e] */
L_101e:;
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF7CBU, 0x002FU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x76), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x7a), (uint16_t)(0x17U));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x7a);
L_103f:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
L_1049:;
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_104c:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_1058;
    goto L_1440;
L_1058:;
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_1061;
    goto L_1440;
L_1061:;
    ax = b1_88f6_1158(); /* 88F6:1158 */
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_9cba_1a4e(); /* 9CBA:1A4E */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_1440;
L_1075:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a55e_00cd(); /* A55E:00CD */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_1099;
    goto L_1440;
L_1099:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_104c;
    b1_wr16(ss, (uint16_t)(bp - 0x6e), (uint16_t)(0x16U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x4e)));
    b1_wr16(ss, (uint16_t)(bp - 0x6c), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x50)));
    b1_wr16(ss, (uint16_t)(bp - 0x6a), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x4e)));
    b1_wr16(ss, (uint16_t)(bp - 0x68), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_10c8;
    b1_wr16(ss, (uint16_t)(bp - 0x66), (uint16_t)(0x1U));
    goto L_10cd;
L_10c8:;
    b1_wr16(ss, (uint16_t)(bp - 0x66), (uint16_t)(0x0U));
L_10cd:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_10dd;
    b1_wr16(ss, (uint16_t)(bp - 0x64), (uint16_t)(0x1U));
    goto L_10e2;
L_10dd:;
    b1_wr16(ss, (uint16_t)(bp - 0x64), (uint16_t)(0x0U));
L_10e2:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x6e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c))));
    ax = b1_a55e_0234(); /* A55E:0234 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x10U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x6e);
    goto L_103f;
L_1104:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x1e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x1e] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a55e_00cd(); /* A55E:00CD */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_1129;
    goto L_1440;
L_1129:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_1135;
    goto L_1440;
L_1135:;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_1140;
    goto L_1440;
L_1140:;
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_1149;
    goto L_1440;
L_1149:;
    b1_wr16(ss, (uint16_t)(bp - 0x6e), (uint16_t)(0x16U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x4e)));
    b1_wr16(ss, (uint16_t)(bp - 0x6c), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x50)));
    b1_wr16(ss, (uint16_t)(bp - 0x6a), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x4e)));
    b1_wr16(ss, (uint16_t)(bp - 0x68), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_116f;
    b1_wr16(ss, (uint16_t)(bp - 0x66), (uint16_t)(0x1U));
    goto L_1174;
L_116f:;
    b1_wr16(ss, (uint16_t)(bp - 0x66), (uint16_t)(0x0U));
L_1174:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_1180;
    goto L_1230;
L_1180:;
    b1_wr16(ss, (uint16_t)(bp - 0x64), (uint16_t)(0x1U));
L_1185:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x6e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c))));
    ax = b1_a55e_0234(); /* A55E:0234 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x10U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x6e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_1440;
L_11b4:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x26), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x26] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a55e_00cd(); /* A55E:00CD */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_11d9;
    goto L_1440;
L_11d9:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_11e5;
    goto L_1440;
L_11e5:;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_11f0;
    goto L_1440;
L_11f0:;
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_11f9;
    goto L_1440;
L_11f9:;
    b1_wr16(ss, (uint16_t)(bp - 0x6e), (uint16_t)(0x16U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x4e)));
    b1_wr16(ss, (uint16_t)(bp - 0x6c), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x50)));
    b1_wr16(ss, (uint16_t)(bp - 0x6a), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x4e)));
    b1_wr16(ss, (uint16_t)(bp - 0x68), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_121f;
    b1_wr16(ss, (uint16_t)(bp - 0x66), (uint16_t)(0x1U));
    goto L_1224;
L_121f:;
    b1_wr16(ss, (uint16_t)(bp - 0x66), (uint16_t)(0x0U));
L_1224:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_1230;
    goto L_1180;
L_1230:;
    b1_wr16(ss, (uint16_t)(bp - 0x64), (uint16_t)(0x0U));
    goto L_1185;
L_1238:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xa)));
    if ((cmp_a) != (cmp_b)) goto L_1249;
    goto L_1440;
L_1249:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(ax));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_125f;
    b1_wr16(ds, (uint16_t)(di + 0x36), (uint16_t)(0xFFFFU));
L_125f:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a55e_00cd(); /* A55E:00CD */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_1279;
    goto L_104c;
L_1279:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_c52b_1442(); /* C52B:1442 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_128b;
    goto L_104c;
L_128b:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x4e))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x50))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x4e))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c))));
    ax = b1_a55e_0627(); /* A55E:0627 */
    goto L_1049;
L_12a2:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(ax));
    goto L_1431;
L_12b1:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0xc), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a55e_00cd(); /* A55E:00CD */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_12d5;
    goto L_1440;
L_12d5:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_12e1;
    goto L_104c;
L_12e1:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x4e)));
    b1_wr16(ss, (uint16_t)(bp - 0x72), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_12f6;
    b1_wr16(ss, (uint16_t)(bp - 0x70), (uint16_t)(0x1U));
    goto L_12fb;
L_12f6:;
    b1_wr16(ss, (uint16_t)(bp - 0x70), (uint16_t)(0xFFFFU));
L_12fb:;
    b1_wr16(ss, (uint16_t)(bp - 0x74), (uint16_t)(0x18U));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x74);
    goto L_103f;
L_130f:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xe] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a55e_00cd(); /* A55E:00CD */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_1334;
    goto L_1440;
L_1334:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_1340;
    goto L_104c;
L_1340:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x4e)));
    b1_wr16(ss, (uint16_t)(bp - 0x78), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_1370;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x1522)))); /* fild word ptr cs:[0x1522] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x9e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x9e] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xe)))); /* fld qword ptr [di + 0xe] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a785_0c2f(); /* A785:0C2F */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0fed;
L_1370:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xe)))); /* fld qword ptr [di + 0xe] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0x154c] */
    goto L_101e;
L_1380:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x16), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a55e_00cd(); /* A55E:00CD */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_13a4;
    goto L_1440;
L_13a4:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_13b0;
    goto L_104c;
L_13b0:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x4e)));
    b1_wr16(ss, (uint16_t)(bp - 0x7e), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x7c), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x80), (uint16_t)(0x19U));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x80);
    goto L_103f;
L_13d2:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x1c), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a55e_00cd(); /* A55E:00CD */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_1440;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_13ff;
    goto L_104c;
L_13ff:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x4e)));
    b1_wr16(ss, (uint16_t)(bp - 0x84), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x82), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x86), (uint16_t)(0x1AU));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x86);
    goto L_103f;
L_1425:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x3c) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x36), (uint16_t)(ax));
L_1431:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x3a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
L_1435:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a55e_00cd(); /* A55E:00CD */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_1440:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A55E:1446 (phys 0xA6A26..0xA6A8F, size=106B, 36 insns)
 * ============================================================================ */
uint16_t b1_a55e_1446(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA55EU, es = 0xA55EU, ss = 0x1130U, cs = 0xA55EU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x150a))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x1506)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1508)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(0x1U));
    b1_wr16(ds, (uint16_t)(di + 0xc), (uint16_t)(0x0U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x1574)))); /* fild word ptr cs:[0x1574] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xe] */
    (void)b1_fpu_pop();
    b1_wr16(ds, (uint16_t)(di + 0x16), (uint16_t)(0x1U));
    b1_wr16(ds, (uint16_t)(di + 0x18), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x1c), (uint16_t)(0x3U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x151a)))); /* fld qword ptr cs:[0x151a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x1e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x1e] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1512)))); /* fld qword ptr cs:[0x1512] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x26), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x26] */
    (void)b1_fpu_pop();
    b1_wr16(ds, (uint16_t)(di + 0x36), (uint16_t)(0xFFFFU));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A55E:14B0 (phys 0xA6A90..0xA6AAF, size=32B, 16 insns)
 * ============================================================================ */
uint16_t b1_a55e_14b0(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA55EU, es = 0xA55EU, ss = 0x1130U, cs = 0xA55EU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x49U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0575U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1576)));
    ds = b1_rd16(cs, (uint16_t)((0x1576) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A55E:14D0 (phys 0xA6AB0..0xA6AE5, size=54B, 22 insns)
 * ============================================================================ */
uint16_t b1_a55e_14d0(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA55EU, es = 0xA55EU, ss = 0x1130U, cs = 0xA55EU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1576)));
    ds = b1_rd16(cs, (uint16_t)((0x1576) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
L_14ea:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_1500;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a55e_1446(); /* A55E:1446 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_14ea;
L_1500:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A6B6:0000 (phys 0xA6B60..0xA6D32, size=467B, 117 insns)
 * ============================================================================ */
uint16_t b1_a6b6_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA6B6U, es = 0xA6B6U, ss = 0x1130U, cs = 0xA6B6U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2FU);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0013;
    goto L_01cd;
L_0013:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_007c;
    case 1U: goto L_0084;
    case 2U: goto L_01cd;
    case 3U: goto L_00ac;
    case 4U: goto L_00ac;
    case 5U: goto L_00ac;
    case 6U: goto L_00ac;
    case 7U: goto L_00ac;
    case 8U: goto L_00ac;
    case 9U: goto L_00ac;
    case 10U: goto L_00ac;
    case 11U: goto L_00c7;
    case 12U: goto L_00cf;
    case 13U: goto L_011f;
    case 14U: goto L_0107;
    case 15U: goto L_00d7;
    case 16U: goto L_00df;
    case 17U: goto L_00e7;
    case 18U: goto L_00ef;
    case 19U: goto L_00f7;
    case 20U: goto L_00ff;
    case 21U: goto L_010f;
    case 22U: goto L_0117;
    case 23U: goto L_0147;
    case 24U: goto L_014e;
    case 25U: goto L_015c;
    case 26U: goto L_0163;
    case 27U: goto L_0155;
    case 28U: goto L_016a;
    case 29U: goto L_017e;
    case 31U: goto L_0127;
    case 32U: goto L_0127;
    case 33U: goto L_0127;
    case 34U: goto L_0127;
    case 35U: goto L_0127;
    case 36U: goto L_0127;
    case 37U: goto L_009c;
    case 38U: goto L_008c;
    case 39U: goto L_01cd;
    case 43U: goto L_01a4;
    case 44U: goto L_01ab;
    case 45U: goto L_01b2;
    case 46U: goto L_01b9;
    case 47U: goto L_01c0;
    default: break;
    }
L_007c:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc08)));
    es = b1_rd16(cs, (uint16_t)((0xc08) + 2U));
    goto L_01c5;
L_0084:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc0c)));
    es = b1_rd16(cs, (uint16_t)((0xc0c) + 2U));
    goto L_01c5;
L_008c:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc10)));
    ds = b1_rd16(cs, (uint16_t)((0xc10) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)((ax) & (0xFU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0096:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    goto L_01cb;
L_009c:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc10)));
    ds = b1_rd16(cs, (uint16_t)((0xc10) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    ax = (uint16_t)(((uint16_t)(ax) >> ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((ax) & (0x7U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_0096;
L_00ac:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)((ax) - (0x3U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    si = (uint16_t)(((uint16_t)(si) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((si) + (b1_rd16(cs, (uint16_t)(0xc14)))); cmp_b = 0U; si = (uint16_t)(cmp_a);
    es = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc16)));
    goto L_01c5;
L_00c7:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc18)));
    es = b1_rd16(cs, (uint16_t)((0xc18) + 2U));
    goto L_01c5;
L_00cf:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc1c)));
    es = b1_rd16(cs, (uint16_t)((0xc1c) + 2U));
    goto L_01c5;
L_00d7:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc20)));
    es = b1_rd16(cs, (uint16_t)((0xc20) + 2U));
    goto L_01c5;
L_00df:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc24)));
    es = b1_rd16(cs, (uint16_t)((0xc24) + 2U));
    goto L_01c5;
L_00e7:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc28)));
    es = b1_rd16(cs, (uint16_t)((0xc28) + 2U));
    goto L_01c5;
L_00ef:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc2c)));
    es = b1_rd16(cs, (uint16_t)((0xc2c) + 2U));
    goto L_01c5;
L_00f7:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc30)));
    es = b1_rd16(cs, (uint16_t)((0xc30) + 2U));
    goto L_01c5;
L_00ff:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc34)));
    es = b1_rd16(cs, (uint16_t)((0xc34) + 2U));
    goto L_01c5;
L_0107:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc38)));
    es = b1_rd16(cs, (uint16_t)((0xc38) + 2U));
    goto L_01c5;
L_010f:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc3c)));
    es = b1_rd16(cs, (uint16_t)((0xc3c) + 2U));
    goto L_01c5;
L_0117:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc40)));
    es = b1_rd16(cs, (uint16_t)((0xc40) + 2U));
    goto L_01c5;
L_011f:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc44)));
    es = b1_rd16(cs, (uint16_t)((0xc44) + 2U));
    goto L_01c5;
L_0127:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc18)));
    ds = b1_rd16(cs, (uint16_t)((0xc18) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_8b51_1f3d(); /* 8B51:1F3D */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_013e:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    goto L_01cd;
L_0147:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc48)));
    es = b1_rd16(cs, (uint16_t)((0xc48) + 2U));
    goto L_01c5;
L_014e:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc4c)));
    es = b1_rd16(cs, (uint16_t)((0xc4c) + 2U));
    goto L_01c5;
L_0155:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc50)));
    es = b1_rd16(cs, (uint16_t)((0xc50) + 2U));
    goto L_01c5;
L_015c:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc54)));
    es = b1_rd16(cs, (uint16_t)((0xc54) + 2U));
    goto L_01c5;
L_0163:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc58)));
    es = b1_rd16(cs, (uint16_t)((0xc58) + 2U));
    goto L_01c5;
L_016a:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc5c)));
    ds = b1_rd16(cs, (uint16_t)((0xc5c) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    goto L_01cd;
L_017e:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc60)));
    es = b1_rd16(cs, (uint16_t)((0xc60) + 2U));
    cmp_a = (uint16_t)((bp) - (b1_rd16(ds, (uint16_t)(0x3ec5)))); cmp_b = 0U; bp = (uint16_t)(cmp_a);
    if (((int32_t)(int16_t)(cmp_a) - (int32_t)(int16_t)(cmp_b) != (int16_t)((cmp_a) - (cmp_b)))) goto L_01ab;
L_019f:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    goto L_013e;
L_01a4:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc74)));
    ds = b1_rd16(cs, (uint16_t)((0xc74) + 2U));
    goto L_019f;
L_01ab:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc78)));
    es = b1_rd16(cs, (uint16_t)((0xc78) + 2U));
    goto L_01c5;
L_01b2:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc7c)));
    es = b1_rd16(cs, (uint16_t)((0xc7c) + 2U));
    goto L_01c5;
L_01b9:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc80)));
    es = b1_rd16(cs, (uint16_t)((0xc80) + 2U));
    goto L_01c5;
L_01c0:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc84)));
    es = b1_rd16(cs, (uint16_t)((0xc84) + 2U));
L_01c5:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
L_01cb:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
L_01cd:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A6B6:01D3 (phys 0xA6D33..0xA73EE, size=1724B, 557 insns)
 * ============================================================================ */
uint16_t b1_a6b6_01d3(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA6B6U, es = 0xA6B6U, ss = 0x1130U, cs = 0xA6B6U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x24U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2FU);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_01e6;
    goto L_0889;
L_01e6:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_024f;
    case 1U: goto L_025a;
    case 2U: goto L_0889;
    case 3U: goto L_0265;
    case 4U: goto L_0265;
    case 5U: goto L_0265;
    case 6U: goto L_0265;
    case 7U: goto L_0265;
    case 8U: goto L_0265;
    case 9U: goto L_0265;
    case 10U: goto L_0265;
    case 11U: goto L_0283;
    case 12U: goto L_046e;
    case 13U: goto L_05e5;
    case 14U: goto L_067a;
    case 15U: goto L_05f0;
    case 16U: goto L_05fb;
    case 17U: goto L_061d;
    case 18U: goto L_0628;
    case 19U: goto L_0633;
    case 20U: goto L_066f;
    case 21U: goto L_06a8;
    case 22U: goto L_06b3;
    case 23U: goto L_06ef;
    case 24U: goto L_06fa;
    case 25U: goto L_0705;
    case 26U: goto L_0710;
    case 27U: goto L_071b;
    case 28U: goto L_0726;
    case 29U: goto L_073b;
    case 30U: goto L_0746;
    case 31U: goto L_0889;
    case 32U: goto L_0889;
    case 33U: goto L_0889;
    case 34U: goto L_0889;
    case 35U: goto L_0889;
    case 36U: goto L_0889;
    case 37U: goto L_0889;
    case 38U: goto L_0889;
    case 39U: goto L_0889;
    case 40U: goto L_0751;
    case 41U: goto L_075c;
    case 42U: goto L_0771;
    case 43U: goto L_0782;
    case 44U: goto L_079d;
    case 45U: goto L_0868;
    case 46U: goto L_0872;
    case 47U: goto L_087c;
    default: break;
    }
L_024f:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc08)));
    ds = b1_rd16(cs, (uint16_t)((0xc08) + 2U));
    goto L_0884;
L_025a:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc0c)));
    ds = b1_rd16(cs, (uint16_t)((0xc0c) + 2U));
    goto L_0884;
L_0265:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)((ax) - (0x3U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xc14)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc16)));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    goto L_0884;
L_0283:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_02a9;
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xc8c))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xc88)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc8a)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    goto L_02b8;
L_02a9:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc08)));
    ds = b1_rd16(cs, (uint16_t)((0xc08) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    ax = b1_88f6_09ca(); /* 88F6:09CA */
L_02b8:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc18)));
    ds = b1_rd16(cs, (uint16_t)((0xc18) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_02dc;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_02dc:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc08)));
    ds = b1_rd16(cs, (uint16_t)((0xc08) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc0c)));
    ds = b1_rd16(cs, (uint16_t)((0xc0c) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_02f5;
    goto L_0387;
L_02f5:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc18)));
    ds = b1_rd16(cs, (uint16_t)((0xc18) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_0304;
    goto L_0387;
L_0304:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_033a;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc18)));
    ds = b1_rd16(cs, (uint16_t)((0xc18) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_033a:;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x4U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc18)));
    ds = b1_rd16(cs, (uint16_t)((0xc18) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x8U));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
L_0361:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0387;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + (0x1CU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc18)));
    ds = b1_rd16(cs, (uint16_t)((0xc18) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_0361;
L_0387:;
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc18)));
    ds = b1_rd16(cs, (uint16_t)((0xc18) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_cb88_0338(); /* CB88:0338 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1BU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc18)));
    ds = b1_rd16(cs, (uint16_t)((0xc18) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_cb88_0338(); /* CB88:0338 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_a9ff_00de(); /* A9FF:00DE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_088f(); /* A6B6:088F */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_call_far(0xFAD2U, 0x060AU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_a9ff_00de(); /* A9FF:00DE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_ab45_0be1(); /* AB45:0BE1 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8006_00d1(); /* 8006:00D1 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc18)));
    ds = b1_rd16(cs, (uint16_t)((0xc18) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc8e)));
    ds = b1_rd16(cs, (uint16_t)((0xc8e) + 2U));
L_0467:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    goto L_0889;
L_046e:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc1c)));
    ds = b1_rd16(cs, (uint16_t)((0xc1c) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    if ((cmp_a) != (cmp_b)) goto L_048b;
    goto L_05bf;
L_048b:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x24);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x1c)))); /* fld qword ptr [bp - 0x1c] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b251_062c(); /* B251:062C */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x1c), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x1c] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_0502;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_04e2;
    case 1U: goto L_04e8;
    case 2U: goto L_04f0;
    default: break;
    }
L_04e2:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x1c)))); /* fld qword ptr [bp - 0x1c] */
    goto L_04fe;
L_04e8:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xc92)))); /* fld qword ptr cs:[0xc92] */
    goto L_04f6;
L_04f0:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xc9a)))); /* fld qword ptr cs:[0xc9a] */
L_04f6:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x24] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x1c] */
L_04fe:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x14] */
    (void)b1_fpu_pop();
L_0502:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0000(); /* A85C:0000 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x14)))); /* fld qword ptr [bp - 0x14] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xc) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)((uint32_t)b1_fpu_top())); /* fst qword ptr [di + 0x1a] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xca2)));
    ds = b1_rd16(cs, (uint16_t)((0xca2) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x24);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
L_053c:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_05bf;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_a55e_096b(); /* A55E:096B */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x1c)))); /* fld qword ptr [bp - 0x1c] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b251_062c(); /* B251:062C */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x1c), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x1c] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_05a5;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0585;
    case 1U: goto L_058b;
    case 2U: goto L_0593;
    default: break;
    }
L_0585:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x1c)))); /* fld qword ptr [bp - 0x1c] */
    goto L_05a1;
L_058b:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xc92)))); /* fld qword ptr cs:[0xc92] */
    goto L_0599;
L_0593:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xc9a)))); /* fld qword ptr cs:[0xc9a] */
L_0599:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x24] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x1c] */
L_05a1:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x14] */
    (void)b1_fpu_pop();
L_05a5:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_a55e_0be9(); /* A55E:0BE9 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    goto L_053c;
L_05bf:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc1c)));
    ds = b1_rd16(cs, (uint16_t)((0xc1c) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xca6)));
    ds = b1_rd16(cs, (uint16_t)((0xca6) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_05d8;
    ax = b1_a6b6_0af5(); /* A6B6:0AF5 */
L_05d8:;
    ax = b1_b34c_018d(); /* B34C:018D */
    ax = b1_b34c_025e(); /* B34C:025E */
    goto L_0889;
L_05e5:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc44)));
    ds = b1_rd16(cs, (uint16_t)((0xc44) + 2U));
    goto L_0884;
L_05f0:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc20)));
    ds = b1_rd16(cs, (uint16_t)((0xc20) + 2U));
    goto L_0884;
L_05fb:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc24)));
    ds = b1_rd16(cs, (uint16_t)((0xc24) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0615;
    ax = b1_a317_16f2(); /* A317:16F2 */
    goto L_0889;
L_0615:;
    ax = b1_call_far(0x847EU, 0x012CU, ax, dx); /* ipc_send_display_sync */
    goto L_0889;
L_061d:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc28)));
    ds = b1_rd16(cs, (uint16_t)((0xc28) + 2U));
    goto L_0884;
L_0628:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc2c)));
    ds = b1_rd16(cs, (uint16_t)((0xc2c) + 2U));
    goto L_0884;
L_0633:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_064d;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc38)));
    ds = b1_rd16(cs, (uint16_t)((0xc38) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_064d;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
L_064d:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc30)));
    ds = b1_rd16(cs, (uint16_t)((0xc30) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0667;
    goto L_0889;
L_0667:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc34)));
    ds = b1_rd16(cs, (uint16_t)((0xc34) + 2U));
    goto L_0467;
L_066f:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc34)));
    ds = b1_rd16(cs, (uint16_t)((0xc34) + 2U));
    goto L_0884;
L_067a:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_069d;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc30)));
    ds = b1_rd16(cs, (uint16_t)((0xc30) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_069d;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc34)));
    ds = b1_rd16(cs, (uint16_t)((0xc34) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
L_069d:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc38)));
    ds = b1_rd16(cs, (uint16_t)((0xc38) + 2U));
    goto L_0884;
L_06a8:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc3c)));
    ds = b1_rd16(cs, (uint16_t)((0xc3c) + 2U));
    goto L_0884;
L_06b3:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc40)));
    ds = b1_rd16(cs, (uint16_t)((0xc40) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_06cb;
    goto L_0889;
L_06cb:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc30)));
    ds = b1_rd16(cs, (uint16_t)((0xc30) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc34)));
    ds = b1_rd16(cs, (uint16_t)((0xc34) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc38)));
    ds = b1_rd16(cs, (uint16_t)((0xc38) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) == (cmp_b)) goto L_06ec;
    goto L_0889;
L_06ec:;
    goto L_0467;
L_06ef:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc48)));
    ds = b1_rd16(cs, (uint16_t)((0xc48) + 2U));
    goto L_0884;
L_06fa:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc4c)));
    ds = b1_rd16(cs, (uint16_t)((0xc4c) + 2U));
    goto L_0884;
L_0705:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc54)));
    ds = b1_rd16(cs, (uint16_t)((0xc54) + 2U));
    goto L_0884;
L_0710:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc58)));
    ds = b1_rd16(cs, (uint16_t)((0xc58) + 2U));
    goto L_0884;
L_071b:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc50)));
    ds = b1_rd16(cs, (uint16_t)((0xc50) + 2U));
    goto L_0884;
L_0726:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc5c)));
    ds = b1_rd16(cs, (uint16_t)((0xc5c) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    goto L_0889;
L_073b:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc60)));
    ds = b1_rd16(cs, (uint16_t)((0xc60) + 2U));
    goto L_0884;
L_0746:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc64)));
    ds = b1_rd16(cs, (uint16_t)((0xc64) + 2U));
    goto L_0884;
L_0751:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc68)));
    ds = b1_rd16(cs, (uint16_t)((0xc68) + 2U));
    goto L_0884;
L_075c:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc6c)));
    ds = b1_rd16(cs, (uint16_t)((0xc6c) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcaa)));
    ds = b1_rd16(cs, (uint16_t)((0xcaa) + 2U));
    goto L_0467;
L_0771:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc70)));
    ds = b1_rd16(cs, (uint16_t)((0xc70) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    goto L_0889;
L_0782:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc74)));
    ds = b1_rd16(cs, (uint16_t)((0xc74) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    ax = b1_cfc9_0418(); /* CFC9:0418 */
    ax = b1_8b27_002b(); /* 8B27:002B */
    goto L_0889;
L_079d:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc78)));
    es = b1_rd16(cs, (uint16_t)((0xc78) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    if ((cmp_a) != (cmp_b)) goto L_07af;
    goto L_0833;
L_07af:;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_080d;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1404U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_cc53_0000(); /* CC53:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcae)));
    ds = b1_rd16(cs, (uint16_t)((0xcae) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1404U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_cc53_0000(); /* CC53:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcb2)));
    ds = b1_rd16(cs, (uint16_t)((0xcb2) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcae)));
    ds = b1_rd16(cs, (uint16_t)((0xcae) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_07f6;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcb2)));
    ds = b1_rd16(cs, (uint16_t)((0xcb2) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0833;
L_07f6:;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xD9U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0889;
L_080d:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0833;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcae)));
    ds = b1_rd16(cs, (uint16_t)((0xcae) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF117U, 0x04C8U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcb2)));
    ds = b1_rd16(cs, (uint16_t)((0xcb2) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF117U, 0x04C8U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0833:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc78)));
    ds = b1_rd16(cs, (uint16_t)((0xc78) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x6AU));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0854;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x1U));
    goto L_0859;
L_0854:;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x2U));
L_0859:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAC25U, 0x0870U, ax, dx); /* meas_ipc_notify */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0889;
L_0868:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc7c)));
    ds = b1_rd16(cs, (uint16_t)((0xc7c) + 2U));
    goto L_0884;
L_0872:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc80)));
    ds = b1_rd16(cs, (uint16_t)((0xc80) + 2U));
    goto L_0884;
L_087c:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc84)));
    ds = b1_rd16(cs, (uint16_t)((0xc84) + 2U));
L_0884:;
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
L_0889:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A6B6:088F (phys 0xA73EF..0xA74A8, size=186B, 67 insns)
 * ============================================================================ */
uint16_t b1_a6b6_088f(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA6B6U, es = 0xA6B6U, ss = 0x1130U, cs = 0xA6B6U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x22U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc6c)));
    ds = b1_rd16(cs, (uint16_t)((0xc6c) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_08f7;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc18)));
    ds = b1_rd16(cs, (uint16_t)((0xc18) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_08b2;
    goto L_0943;
L_08b2:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_9cba_1b1b(); /* 9CBA:1B1B */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_08c2;
    goto L_0943;
L_08c2:;
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_ced3_00f7(); /* CED3:00F7 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcaa)));
    ds = b1_rd16(cs, (uint16_t)((0xcaa) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcb6)));
    ds = b1_rd16(cs, (uint16_t)((0xcb6) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x48U);
    if ((cmp_a) != (cmp_b)) goto L_0943;
    b1_wr16(ss, (uint16_t)(bp - 0x1c), (uint16_t)(0x2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x22);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_86ec_0000(); /* 86EC:0000 */
L_08f2:;
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0943;
L_08f7:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc18)));
    ds = b1_rd16(cs, (uint16_t)((0xc18) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_0943;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcaa)));
    ds = b1_rd16(cs, (uint16_t)((0xcaa) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0943;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc18)));
    ds = b1_rd16(cs, (uint16_t)((0xc18) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_9cba_1b1b(); /* 9CBA:1B1B */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0943;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0937;
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(0x3U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x22);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_ced3_0027(); /* CED3:0027 */
    goto L_08f2;
L_0937:;
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_ced3_00f7(); /* CED3:00F7 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0943:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A6B6:0949 (phys 0xA74A9..0xA7654, size=428B, 129 insns)
 * ============================================================================ */
uint16_t b1_a6b6_0949(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA6B6U, es = 0xA6B6U, ss = 0x1130U, cs = 0xA6B6U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x2EU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xca6)));
    ds = b1_rd16(cs, (uint16_t)((0xca6) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc08)));
    ds = b1_rd16(cs, (uint16_t)((0xc08) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc0c)));
    ds = b1_rd16(cs, (uint16_t)((0xc0c) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcaa)));
    ds = b1_rd16(cs, (uint16_t)((0xcaa) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc18)));
    ds = b1_rd16(cs, (uint16_t)((0xc18) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xFFFFU));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc1c)));
    ds = b1_rd16(cs, (uint16_t)((0xc1c) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 0x2e), (uint16_t)(0x0U));
L_098c:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x2e))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_09aa;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x2e)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xc14)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc16)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x2e))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x2e), (uint16_t)(cmp_a));
    goto L_098c;
L_09aa:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcbe)));
    es = b1_rd16(cs, (uint16_t)((0xcbe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcba)));
    ds = b1_rd16(cs, (uint16_t)((0xcba) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    if ((cmp_a) == (cmp_b)) goto L_09ce;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcc2)));
    es = b1_rd16(cs, (uint16_t)((0xcc2) + 2U));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    if ((cmp_a) == (cmp_b)) goto L_09ce;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc3c)));
    ds = b1_rd16(cs, (uint16_t)((0xc3c) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
L_09ce:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc30)));
    ds = b1_rd16(cs, (uint16_t)((0xc30) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc34)));
    ds = b1_rd16(cs, (uint16_t)((0xc34) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc38)));
    ds = b1_rd16(cs, (uint16_t)((0xc38) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc20)));
    ds = b1_rd16(cs, (uint16_t)((0xc20) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xFFFFU));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc48)));
    ds = b1_rd16(cs, (uint16_t)((0xc48) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xFFFFU));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc4c)));
    ds = b1_rd16(cs, (uint16_t)((0xc4c) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc5c)));
    ds = b1_rd16(cs, (uint16_t)((0xc5c) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc60)));
    ds = b1_rd16(cs, (uint16_t)((0xc60) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xC8U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc68)));
    ds = b1_rd16(cs, (uint16_t)((0xc68) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x7U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc6c)));
    ds = b1_rd16(cs, (uint16_t)((0xc6c) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xcc6)))); /* fld qword ptr cs:[0xcc6] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc70)));
    ds = b1_rd16(cs, (uint16_t)((0xc70) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xcce)))); /* fld qword ptr cs:[0xcce] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc74)));
    ds = b1_rd16(cs, (uint16_t)((0xc74) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcd6)));
    ds = b1_rd16(cs, (uint16_t)((0xcd6) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x8U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc78)));
    ds = b1_rd16(cs, (uint16_t)((0xc78) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc7c)));
    ds = b1_rd16(cs, (uint16_t)((0xc7c) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    ax = b1_cfc9_0045(); /* CFC9:0045 */
    b1_wr16(ss, (uint16_t)(bp - 0x22), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x2a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_84f6_0000(); /* 84F6:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x67U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcda)));
    ds = b1_rd16(cs, (uint16_t)((0xcda) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcda)));
    ds = b1_rd16(cs, (uint16_t)((0xcda) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF2EBU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcde)));
    ds = b1_rd16(cs, (uint16_t)((0xcde) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x2c), (uint16_t)(0x5BU));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc84)));
    ds = b1_rd16(cs, (uint16_t)((0xc84) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x2c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A6B6:0AF5 (phys 0xA7655..0xA7722, size=206B, 71 insns)
 * ============================================================================ */
uint16_t b1_a6b6_0af5(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA6B6U, es = 0xA6B6U, ss = 0x1130U, cs = 0xA6B6U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x1AU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xca6)));
    ds = b1_rd16(cs, (uint16_t)((0xca6) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xc1c)));
    ds = b1_rd16(cs, (uint16_t)((0xc1c) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_0b34;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0b21;
    case 1U: goto L_0b28;
    case 2U: goto L_0b2f;
    default: break;
    }
L_0b21:;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x4CU));
    goto L_0b34;
L_0b28:;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x43U));
    goto L_0b34;
L_0b2f:;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x52U));
L_0b34:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_0b73;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0b6c;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x2B0U));
    goto L_0b78;
L_0b6c:;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x190U));
    goto L_0b78;
L_0b73:;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x2A0U));
L_0b78:;
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(0xFU));
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(0x3U));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x67U));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xce2)));
    ds = b1_rd16(cs, (uint16_t)((0xce2) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3a)));
    cmp_a = (uint16_t)((ax) + (0x9CU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0xAU));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x2U));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x16U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x16);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF004U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A6B6:0BC3 (phys 0xA7723..0xA7766, size=68B, 28 insns)
 * ============================================================================ */
uint16_t b1_a6b6_0bc3(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA6B6U, es = 0xA6B6U, ss = 0x1130U, cs = 0xA6B6U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x16U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xca6)));
    ds = b1_rd16(cs, (uint16_t)((0xca6) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0c01;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(0x7U));
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(0x3U));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x67U));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x16U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x16);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF004U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0c01:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A785:0000 (phys 0xA7850..0xA78F0, size=161B, 63 insns)
 * ============================================================================ */
uint16_t b1_a785_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA785U, es = 0xA785U, ss = 0x1130U, cs = 0xA785U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x16U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(di + 0xd2e))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_d194_00ba(); /* D194:00BA */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(di + 0xd30))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_d194_00ba(); /* D194:00BA */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(di + 0xd32)));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(di + 0xd34)));
    cmp_a = (uint16_t)((ax) - (b1_rd16(ss, (uint16_t)(bp - 0xe)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF9CAU, 0x0020U, ax, dx); /* ext_fpu_load_i16 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x16] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xc)))); /* fld dword ptr [bp - 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub dword ptr [bp - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x16] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 8), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 8)))); /* fld dword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 4)))); /* fld dword ptr [bp - 4] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = b1_991e_01e9(); /* 991E:01E9 */
    cmp_a = (uint16_t)((sp) + (0x14U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A785:00A1 (phys 0xA78F1..0xA797A, size=138B, 45 insns)
 * ============================================================================ */
uint16_t b1_a785_00a1(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA785U, es = 0xA785U, ss = 0x1130U, cs = 0xA785U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xcca))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0xcc6)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcc8)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_0120;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_00e4;
    case 1U: goto L_00f4;
    case 2U: goto L_00ff;
    case 3U: goto L_010a;
    case 4U: goto L_0120;
    case 5U: goto L_0120;
    case 6U: goto L_0120;
    case 7U: goto L_0120;
    case 8U: goto L_0115;
    default: break;
    }
L_00e4:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
L_00ea:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    goto L_0125;
L_00f4:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + (0x4U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_00ea;
L_00ff:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + (0x8U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_00ea;
L_010a:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + (0x14U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_00ea;
L_0115:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + (0x1EU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_00ea;
L_0120:;
    ax = b1_call_far(0xFFFFU, 0x0005U, ax, dx); /* ext_fatal_panic_vector */
L_0125:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A785:012B (phys 0xA797B..0xA797F, size=5B, 4 insns)
 * ============================================================================ */
uint16_t b1_a785_012b(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA785U, es = 0xA785U, ss = 0x1130U, cs = 0xA785U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    return ax;
}

/* ============================================================================
 * A6B8:0E00 (phys 0xA7980..0xA7D38, size=953B, 19 insns)
 * ============================================================================ */
uint16_t b1_a6b8_0e00(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA6B8U, es = 0xA6B8U, ss = 0x1130U, cs = 0xA6B8U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xcca))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0xcc6)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcc8)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x23U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0e26;
    goto L_11b3;
L_0e26:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    default: break;
    }
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    goto L_11ad;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x29U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) == (cmp_b)) goto L_0ea9;
    goto L_11b3;
L_0ea9:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0278(); /* CF28:0278 */
L_0ed0:;
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_11ad;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 4)))); /* fld dword ptr [di + 4] */
    goto L_11ad;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 4)))); /* fld dword ptr [di + 4] */
L_0efe:;
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_037e(); /* CF28:037E */
    goto L_0ed0;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 8)))); /* fld dword ptr [di + 8] */
    goto L_11ad;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x14)))); /* fld dword ptr [di + 0x14] */
    goto L_11ad;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x12)));
L_0f28:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_11b3;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ax = (uint16_t)(((uint16_t)(ax) >> ((0x1U) & 15U)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xcca))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xcc6)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcc8)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc))));
    ax = b1_991e_0273(); /* 991E:0273 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_11ad;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x10)));
    goto L_0f28;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x1c)));
    goto L_0f28;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x1e)));
    goto L_0f28;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x20))));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0f80:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a785_0000(); /* A785:0000 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_11ad;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x22)));
    goto L_0f28;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x24)));
    goto L_0f28;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x26))));
    ax = (uint16_t)(0x1U);
    goto L_0f80;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1e))));
    ax = (uint16_t)(0x2U);
    goto L_0f80;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x20))));
    ax = (uint16_t)(0x3U);
    goto L_0f80;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x22))));
    ax = (uint16_t)(0x4U);
    goto L_0f80;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x24))));
    ax = (uint16_t)(0x5U);
    goto L_0f80;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x26))));
    ax = (uint16_t)(0x6U);
    goto L_0f80;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x18)))); /* fld dword ptr [di + 0x18] */
    goto L_11ad;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a785_0b52(); /* A785:0B52 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0xccc] */
    goto L_11ad;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a785_0b52(); /* A785:0B52 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0xcd4] */
    goto L_11ad;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xce0))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xcdc)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcde)));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) & (0x100U)); cmp_b = 0U;
    if ((cmp_a) == (cmp_b)) goto L_1076;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xce0))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xcdc)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) & (0x20U)); cmp_b = 0U;
    if ((cmp_a) == (cmp_b)) goto L_1076;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_d194_00ba(); /* D194:00BA */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a785_0b52(); /* A785:0B52 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fchs  */ 0U);
L_106d:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [di] */
    goto L_11b0;
L_1076:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a785_0b52(); /* A785:0B52 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0xce2] */
    goto L_11ad;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xce0))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xcdc)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcde)));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) & (0x100U)); cmp_b = 0U;
    if ((cmp_a) == (cmp_b)) goto L_10db;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xce0))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xcdc)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) & (0x20U)); cmp_b = 0U;
    if ((cmp_a) == (cmp_b)) goto L_10db;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_d194_00ba(); /* D194:00BA */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a785_0b52(); /* A785:0B52 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_106d;
L_10db:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a785_0b52(); /* A785:0B52 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0xcea] */
    goto L_11ad;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = (uint16_t)(0x12U);
L_10f8:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a785_012b(); /* A785:012B */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    goto L_0efe;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = (uint16_t)(0x13U);
    goto L_10f8;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = (uint16_t)(0x14U);
L_1138:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a785_012b(); /* A785:012B */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_04c8(); /* CF28:04C8 */
    goto L_0ed0;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = (uint16_t)(0x15U);
    goto L_1138;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xcf2)))); /* fld qword ptr cs:[0xcf2] */
    goto L_11ad;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xcfa)))); /* fld qword ptr cs:[0xcfa] */
    goto L_11ad;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xd02)))); /* fld qword ptr cs:[0xd02] */
    goto L_11ad;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xd0a)))); /* fld qword ptr cs:[0xd0a] */
    goto L_11ad;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x18)))); /* fld dword ptr [di + 0x18] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_991e_0598(); /* 991E:0598 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_11ad:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
L_11b0:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
L_11b3:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A785:04E9 (phys 0xA7D39..0xA83A1, size=1641B, 558 insns)
 * ============================================================================ */
uint16_t b1_a785_04e9(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA785U, es = 0xA785U, ss = 0x1130U, cs = 0xA785U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x16U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xcca))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0xcc6)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcc8)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x23U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0514;
    goto L_0b4c;
L_0514:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0565;
    case 1U: goto L_067a;
    case 2U: goto L_0b4c;
    case 3U: goto L_0740;
    case 4U: goto L_0750;
    case 5U: goto L_075f;
    case 6U: goto L_0788;
    case 7U: goto L_0797;
    case 8U: goto L_07e5;
    case 9U: goto L_0886;
    case 10U: goto L_08ff;
    case 11U: goto L_09c6;
    case 12U: goto L_0a01;
    case 13U: goto L_0a43;
    case 14U: goto L_0a7e;
    case 15U: goto L_0ab3;
    case 16U: goto L_0ae8;
    case 17U: goto L_0afe;
    case 18U: goto L_0b4c;
    case 19U: goto L_0b4c;
    case 20U: goto L_0b4c;
    case 21U: goto L_0b4c;
    case 22U: goto L_0b4c;
    case 23U: goto L_0b4c;
    case 24U: goto L_0b4c;
    case 25U: goto L_0b4c;
    case 26U: goto L_0b4c;
    case 27U: goto L_0b4c;
    case 28U: goto L_0b06;
    case 29U: goto L_0b3f;
    case 30U: goto L_0b4c;
    case 31U: goto L_0b4c;
    case 32U: goto L_0b4c;
    case 33U: goto L_0b4c;
    case 34U: goto L_0b4c;
    case 35U: goto L_097f;
    default: break;
    }
L_0565:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fchs  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x16), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x16] */
    (void)b1_fpu_pop();
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x45U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xd12)));
    ds = b1_rd16(cs, (uint16_t)((0xd12) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = (uint16_t)(0xE0C0U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xce2)))); /* fld qword ptr cs:[0xce2] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x16)))); /* fld dword ptr [bp - 0x16] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_991e_01b6(); /* 991E:01B6 */
    cmp_a = (uint16_t)((sp) + (0x1AU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a785_0b52(); /* A785:0B52 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x12), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x12] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xd12)));
    ds = b1_rd16(cs, (uint16_t)((0xd12) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = (uint16_t)(0xE0C0U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xce2)))); /* fld qword ptr cs:[0xce2] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x16)))); /* fld dword ptr [bp - 0x16] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv dword ptr [bp - 0x12] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_991e_01b6(); /* 991E:01B6 */
    cmp_a = (uint16_t)((sp) + (0x1AU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    ax = b1_call_far(0xD035U, 0x0000U, ax, dx); /* tbc_stop_and_sync */
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
L_061d:;
    ax = b1_88f6_1158(); /* 88F6:1158 */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_192f(); /* 9CBA:192F */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0638;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x2U));
L_0638:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bb96_0314(); /* BB96:0314 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_8b27_002b(); /* 8B27:002B */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x10U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAAE8U, 0x0009U, ax, dx); /* param_db_get */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0672;
    goto L_0b4c;
L_0672:;
    ax = b1_8b27_00e9(); /* 8B27:00E9 */
    goto L_0b4c;
L_067a:;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x44U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xd16)));
    ds = b1_rd16(cs, (uint16_t)((0xd16) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xccc)))); /* fld qword ptr cs:[0xccc] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_991e_01b6(); /* 991E:01B6 */
    cmp_a = (uint16_t)((sp) + (0x1AU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a785_0b52(); /* A785:0B52 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x12), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x12] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xd16)));
    ds = b1_rd16(cs, (uint16_t)((0xd16) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xccc)))); /* fld qword ptr cs:[0xccc] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv dword ptr [bp - 0x12] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_991e_01b6(); /* 991E:01B6 */
    cmp_a = (uint16_t)((sp) + (0x1AU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    ax = b1_call_far(0xD035U, 0x0000U, ax, dx); /* tbc_stop_and_sync */
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 4), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 4] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr cs:[0xd1a] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 8), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 8] */
    (void)b1_fpu_pop();
    goto L_061d;
L_0740:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x14), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x14] */
    (void)b1_fpu_pop();
    goto L_0b4c;
L_0750:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)(ax));
    goto L_0b4c;
L_075f:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ax = (uint16_t)(((uint16_t)(ax) >> ((0x1U) & 15U)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xcca))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    si = (uint16_t)(ax);
    cmp_a = (uint16_t)((si) + (b1_rd16(cs, (uint16_t)(0xcc6)))); cmp_b = 0U; si = (uint16_t)(cmp_a);
    es = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcc8)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(es, (uint16_t)(si + 0xc), (uint16_t)(ax));
    b1_wr16(es, (uint16_t)(si + 0xe), (uint16_t)(dx));
    goto L_0b4c;
L_0788:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(ax));
    goto L_0b4c;
L_0797:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_07a6;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x3FU));
    goto L_07ab;
L_07a6:;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x3EU));
L_07ab:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x1c), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_088f(); /* A6B6:088F */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0b4c;
L_07e5:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_07f6;
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0xFFFFU));
    goto L_07fb;
L_07f6:;
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x1U));
L_07fb:;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x40U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x1e), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x29U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) == (cmp_b)) goto L_0852;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xd22)));
    ds = b1_rd16(cs, (uint16_t)((0xd22) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0852;
    goto L_0b4c;
L_0852:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_cfc9_006f(); /* CFC9:006F */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) != (cmp_b)) goto L_086d;
    goto L_0b4c;
L_086d:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = b1_cfc9_0470(); /* CFC9:0470 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_8b27_002b(); /* 8B27:002B */
    goto L_0b4c;
L_0886:;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x33U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x20), (uint16_t)(ax));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp + 0xa))) & (0x1U)); cmp_b = 0U;
    if ((cmp_a) == (cmp_b)) goto L_08e5;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((ax) + (0xFFFFU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    { uint32_t _p = (uint32_t)ax * (uint32_t)(b1_rd16(cs, (uint16_t)(0xcca))); ax = (uint16_t)_p; dx = (uint16_t)(_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xcc6)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcc8)));
L_08dc:;
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x20), (uint16_t)(ax));
    goto L_0b4c;
L_08e5:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    { uint32_t _p = (uint32_t)ax * (uint32_t)(b1_rd16(cs, (uint16_t)(0xcca))); ax = (uint16_t)_p; dx = (uint16_t)(_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xcc6)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcc8)));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    goto L_08dc;
L_08ff:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_090e;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x42U));
    goto L_0913;
L_090e:;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x41U));
L_0913:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x22), (uint16_t)(ax));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp + 0xa))) & (0x1U)); cmp_b = 0U;
    if ((cmp_a) == (cmp_b)) goto L_0965;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((ax) + (0xFFFFU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    { uint32_t _p = (uint32_t)ax * (uint32_t)(b1_rd16(cs, (uint16_t)(0xcca))); ax = (uint16_t)_p; dx = (uint16_t)(_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xcc6)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcc8)));
L_095c:;
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x22), (uint16_t)(ax));
    goto L_0b4c;
L_0965:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    { uint32_t _p = (uint32_t)ax * (uint32_t)(b1_rd16(cs, (uint16_t)(0xcca))); ax = (uint16_t)_p; dx = (uint16_t)(_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xcc6)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xcc8)));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    goto L_095c;
L_097f:;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x6BU));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0999;
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x0U));
    goto L_099e;
L_0999:;
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x1U));
L_099e:;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x24), (uint16_t)(ax));
    goto L_0b4c;
L_09c6:;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x34U));
L_09cb:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x26), (uint16_t)(ax));
    goto L_0b4c;
L_0a01:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0a10;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x3BU));
    goto L_0a15;
L_0a10:;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x3AU));
L_0a15:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x1c), (uint16_t)(ax));
    goto L_0b4c;
L_0a43:;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x35U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x1e), (uint16_t)(ax));
    goto L_0b4c;
L_0a7e:;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x36U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    goto L_08dc;
L_0ab3:;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x39U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    goto L_095c;
L_0ae8:;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x37U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    goto L_099e;
L_0afe:;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x38U));
    goto L_09cb;
L_0b06:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x18)))); /* fld dword ptr [di + 0x18] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 8), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 8] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x18), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x18] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 8)))); /* fld dword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_95be_30d5(); /* 95BE:30D5 */
    cmp_a = (uint16_t)((sp) + (0x12U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0b4c;
L_0b3f:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x18), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x18] */
    (void)b1_fpu_pop();
L_0b4c:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A785:0B52 (phys 0xA83A2..0xA83DE, size=61B, 30 insns)
 * ============================================================================ */
uint16_t b1_a785_0b52(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA785U, es = 0xA785U, ss = 0x1130U, cs = 0xA785U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_d194_00ba(); /* D194:00BA */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a785_012b(); /* A785:012B */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 4)))); /* fild dword ptr [bp - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [bp - 8] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A785:0B8F (phys 0xA83DF..0xA8410, size=50B, 25 insns)
 * ============================================================================ */
uint16_t b1_a785_0b8f(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA785U, es = 0xA785U, ss = 0x1130U, cs = 0xA785U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a785_0c5e(); /* A785:0C5E */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a785_0b52(); /* A785:0B52 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A785:0BC1 (phys 0xA8411..0xA844F, size=63B, 31 insns)
 * ============================================================================ */
uint16_t b1_a785_0bc1(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA785U, es = 0xA785U, ss = 0x1130U, cs = 0xA785U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a785_0c5e(); /* A785:0C5E */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a785_0b52(); /* A785:0B52 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 6), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 6] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fld1  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv dword ptr [bp - 6] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A785:0C00 (phys 0xA8450..0xA847E, size=47B, 25 insns)
 * ============================================================================ */
uint16_t b1_a785_0c00(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA785U, es = 0xA785U, ss = 0x1130U, cs = 0xA785U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a785_0b8f(); /* A785:0B8F */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 4)))); /* fld dword ptr [bp - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp + 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd dword ptr [bp - 8] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A785:0C2F (phys 0xA847F..0xA84AD, size=47B, 25 insns)
 * ============================================================================ */
uint16_t b1_a785_0c2f(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA785U, es = 0xA785U, ss = 0x1130U, cs = 0xA785U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a785_0bc1(); /* A785:0BC1 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 4)))); /* fld dword ptr [bp - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp + 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd dword ptr [bp - 8] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A785:0C5E (phys 0xA84AE..0xA84FC, size=79B, 34 insns)
 * ============================================================================ */
uint16_t b1_a785_0c5e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA785U, es = 0xA785U, ss = 0x1130U, cs = 0xA785U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xD0U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0c82;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a1e9_03c0(); /* A1E9:03C0 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18)));
    goto L_0ca4;
L_0c82:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xd0);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_bada_0145(); /* BADA:0145 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xd0);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_c99a_0796(); /* C99A:0796 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0ca4:;
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(ax));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A785:0CAD (phys 0xA84FD..0xA8514, size=24B, 12 insns)
 * ============================================================================ */
uint16_t b1_a785_0cad(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA785U, es = 0xA785U, ss = 0x1130U, cs = 0xA785U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xd2a)));
    es = b1_rd16(cs, (uint16_t)((0xd2a) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xd26)));
    ds = b1_rd16(cs, (uint16_t)((0xd26) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(es, (uint16_t)(si)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A85C:0000 (phys 0xA85C0..0xA85F5, size=54B, 22 insns)
 * ============================================================================ */
uint16_t b1_a85c_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA85CU, es = 0xA85CU, ss = 0x1130U, cs = 0xA85CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0011;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0030;
L_0011:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x822))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x81e)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x820)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    ax = (uint16_t)(0x1U);
    goto L_0032;
L_0030:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0032:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A85C:0036 (phys 0xA85F6..0xA86AF, size=186B, 67 insns)
 * ============================================================================ */
uint16_t b1_a85c_0036(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA85CU, es = 0xA85CU, ss = 0x1130U, cs = 0xA85CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x822))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x81e)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x820)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x7U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0061;
    goto L_00ea;
L_0061:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0089;
    case 1U: goto L_00b5;
    case 2U: goto L_007a;
    case 3U: goto L_0096;
    case 4U: goto L_00c7;
    case 5U: goto L_00be;
    case 6U: goto L_00d6;
    case 7U: goto L_009f;
    default: break;
    }
L_007a:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xa)))); /* fld qword ptr [di + 0xa] */
L_0081:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
    goto L_00ea;
L_0089:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_00ea;
L_0096:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x12)))); /* fld qword ptr [di + 0x12] */
    goto L_0081;
L_009f:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x12)))); /* fld qword ptr [di + 0x12] */
L_00a6:;
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0444(); /* CF28:0444 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0081;
L_00b5:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 2)))); /* fld qword ptr [di + 2] */
    goto L_0081;
L_00be:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 2)))); /* fld qword ptr [di + 2] */
    goto L_00a6;
L_00c7:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_00e5;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x1a)))); /* fld qword ptr [di + 0x1a] */
    goto L_0081;
L_00d6:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_00e5;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x1a)))); /* fld qword ptr [di + 0x1a] */
    goto L_00a6;
L_00e5:;
    ax = b1_call_far(0xFFFFU, 0x0005U, ax, dx); /* ext_fatal_panic_vector */
L_00ea:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A85C:00F0 (phys 0xA86B0..0xA8D63, size=1716B, 602 insns)
 * ============================================================================ */
uint16_t b1_a85c_00f0(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA85CU, es = 0xA85CU, ss = 0x1130U, cs = 0xA85CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x9AU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x822))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x81e)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x820)));
    b1_wr16(ss, (uint16_t)(bp - 0x44), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x42), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x4U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_011c;
    goto L_079e;
L_011c:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_012f;
    case 1U: goto L_0334;
    case 2U: goto L_079e;
    case 3U: goto L_079e;
    case 4U: goto L_05e1;
    default: break;
    }
L_012f:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x44)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x44) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    /* cdq  */
    { int16_t _d = (int16_t)(b1_rd16(cs, (uint16_t)(0x824))); if (_d != 0) { int32_t _n = ((int32_t)(int16_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x824))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0xFA0U);
    if ((cmp_a) != (cmp_b)) goto L_0154;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x1388U));
L_0154:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x44)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x44) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 2)))); /* fld qword ptr [di + 2] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x2e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x2e] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x826)))); /* fild word ptr cs:[0x826] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x2e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fidiv word ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x10)))); /* fld qword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x828] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_018a;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x828)))); /* fld qword ptr cs:[0x828] */
    goto L_01a1;
L_018a:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x10)))); /* fld qword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x830] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_01a5;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x830)))); /* fld qword ptr cs:[0x830] */
L_01a1:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
L_01a5:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x10)))); /* fld qword ptr [bp - 0x10] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x44)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x44) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x838)))); /* fld qword ptr cs:[0x838] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x10)))); /* fld qword ptr [bp - 0x10] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x20);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF7CBU, 0x0009U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x20);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x4e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF9A4U, 0x0000U, ax, dx); /* ext_memcpy_ds */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x54), (uint16_t)(0x47U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x50), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0204;
    b1_wr16(ss, (uint16_t)(bp - 0x52), (uint16_t)(0x1U));
    goto L_0209;
L_0204:;
    b1_wr16(ss, (uint16_t)(bp - 0x52), (uint16_t)(0x0U));
L_0209:;
    ax = b1_call_far(0xD035U, 0x0000U, ax, dx); /* tbc_stop_and_sync */
    b1_wr16(ss, (uint16_t)(bp - 0x46), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(cs, (uint16_t)(0x872))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0226;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x4e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_07a4(); /* A85C:07A4 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0226:;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xEU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x54);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
L_0244:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_024d;
    goto L_02e7;
L_024d:;
    b1_wr16(ss, (uint16_t)(bp - 0x22), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x22);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x22))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_02e1;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x24);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x24))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) == (cmp_b)) goto L_02e1;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x26);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x26)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    if ((cmp_a) != (cmp_b)) goto L_02e1;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x844))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x840)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x842)));
    cmp_a = (uint16_t)((ax) + (0x28U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x9a), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x98), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x9a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x9a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_8b51_2c41(); /* 8B51:2C41 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x9a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x9a) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
L_02e1:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    goto L_0244;
L_02e7:;
    ax = b1_b38c_01ba(); /* B38C:01BA */
    ax = b1_b34c_0000(); /* B34C:0000 */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x86);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x86)))); /* fld qword ptr [bp - 0x86] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0444(); /* CF28:0444 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x86), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x86] */
    (void)b1_fpu_pop();
    b1_wr16(ss, (uint16_t)(bp - 0x92), (uint16_t)(0xFF9DU));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x96);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b2c6_0000(); /* B2C6:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_079e;
L_0334:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x44)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x44) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x846)));
    ds = b1_rd16(cs, (uint16_t)((0x846) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0371;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x44)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x44) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 2)))); /* fld qword ptr [di + 2] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0x84e] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x84a)));
    ds = b1_rd16(cs, (uint16_t)((0x84a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    b1_wr16(ss, (uint16_t)(bp - 0x5e), (uint16_t)(0x1U));
    goto L_038b;
L_0371:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x44)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x44) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 2)))); /* fld qword ptr [di + 2] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0x84e] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x856)));
    ds = b1_rd16(cs, (uint16_t)((0x856) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    b1_wr16(ss, (uint16_t)(bp - 0x5e), (uint16_t)(0x0U));
L_038b:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x44)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x44) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    /* cdq  */
    { int16_t _d = (int16_t)(b1_rd16(cs, (uint16_t)(0x824))); if (_d != 0) { int32_t _n = ((int32_t)(int16_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x824))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0xFA0U);
    if ((cmp_a) != (cmp_b)) goto L_03aa;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x1388U));
L_03aa:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x44)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x44) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x826)))); /* fild word ptr cs:[0x826] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [di + 2] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fidiv word ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x3e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x3e] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x3e)))); /* fld qword ptr [bp - 0x3e] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* ftst  */
    b1_fpu_misc(/* wait  */ 0U);
    (void)b1_fpu_pop();
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((cmp_a) == (cmp_b)) goto L_03de;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x838)))); /* fld qword ptr cs:[0x838] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x3e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x3e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x3e] */
    (void)b1_fpu_pop();
L_03de:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x3e)))); /* fld qword ptr [bp - 0x3e] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x20);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF7CBU, 0x0009U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x8U);
    cmp_a = (uint16_t)((sp) - (ax)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x20);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(sp);
    cmp_a = (uint16_t)((ax) + (0x8U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF9A4U, 0x0000U, ax, dx); /* ext_memcpy_ds */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_call_far(0xF7CBU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr cs:[0x838] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x3e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x3e] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 8)))); /* fild word ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x3e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr cs:[0x84e] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x44)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x44) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x3e)))); /* fld qword ptr [bp - 0x3e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 2)))); /* fld qword ptr [di + 2] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0x85a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    b1_wr16(ss, (uint16_t)(bp - 0x60), (uint16_t)(0x46U));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x20);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x5c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF9A4U, 0x0000U, ax, dx); /* ext_memcpy_ds */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_call_far(0xD035U, 0x0000U, ax, dx); /* tbc_stop_and_sync */
    b1_wr16(ss, (uint16_t)(bp - 0x46), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(cs, (uint16_t)(0x872))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0483;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x5c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_07a4(); /* A85C:07A4 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0483:;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xCU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x60);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x92), (uint16_t)(0xFF9DU));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_051e;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x862)));
    ds = b1_rd16(cs, (uint16_t)((0x862) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    ax = b1_b34c_00ed(); /* B34C:00ED */
    ax = b1_b34c_018d(); /* B34C:018D */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x86);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x86)))); /* fld qword ptr [bp - 0x86] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0444(); /* CF28:0444 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x86), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x86] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x96);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b2c6_015e(); /* B2C6:015E */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x866)));
    ds = b1_rd16(cs, (uint16_t)((0x866) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0444(); /* CF28:0444 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x86), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x86] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x96);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b251_0000(); /* B251:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_05d4;
L_051e:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x862)));
    ds = b1_rd16(cs, (uint16_t)((0x862) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_052b;
    goto L_05d4;
L_052b:;
    ax = b1_b34c_025e(); /* B34C:025E */
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 0x74), (uint16_t)(0x0U));
L_053a:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x74))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_059a;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x74)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x86a)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x86c)));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0595;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x74)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x86e)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x870)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0444(); /* CF28:0444 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x86), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x86] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x74)));
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x8a), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x96);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b251_012c(); /* B251:012C */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0595:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x74))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x74), (uint16_t)(cmp_a));
    goto L_053a;
L_059a:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_05d4;
    ax = b1_88f6_1158(); /* 88F6:1158 */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_1a4e(); /* 9CBA:1A4E */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x46))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_05bb;
    b1_wr16(ss, (uint16_t)(bp - 0x46), (uint16_t)(0x2U));
L_05bb:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x46);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bb96_0314(); /* BB96:0314 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_8b27_00e9(); /* 8B27:00E9 */
L_05d4:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x846)));
    ds = b1_rd16(cs, (uint16_t)((0x846) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_079e;
L_05e1:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_05ef;
    ax = b1_call_far(0xFFFFU, 0x0005U, ax, dx); /* ext_fatal_panic_vector */
    goto L_079e;
L_05ef:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x44)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x44) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x1a] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x846)));
    ds = b1_rd16(cs, (uint16_t)((0x846) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0615;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x44)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x44) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x1a)))); /* fld qword ptr [di + 0x1a] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x866)));
    ds = b1_rd16(cs, (uint16_t)((0x866) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
L_0615:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x44)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x44) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x1a)))); /* fld qword ptr [di + 0x1a] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b251_062c(); /* B251:062C */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x18] */
    (void)b1_fpu_pop();
    b1_wr16(ss, (uint16_t)(bp - 0x40), (uint16_t)(0x0U));
L_0635:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x40))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_066e;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x26);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x11U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x40))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x26))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0669;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x40))));
    ax = b1_a927_0489(); /* A927:0489 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0669:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x40))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x40), (uint16_t)(cmp_a));
    goto L_0635;
L_066e:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x18)))); /* fld qword ptr [bp - 0x18] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0x838] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x18] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x18)))); /* fld qword ptr [bp - 0x18] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x36);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF7CBU, 0x0009U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x36);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x68);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF9A4U, 0x0000U, ax, dx); /* ext_memcpy_ds */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x6a), (uint16_t)(0x48U));
    ax = b1_call_far(0xD035U, 0x0000U, ax, dx); /* tbc_stop_and_sync */
    b1_wr16(ss, (uint16_t)(bp - 0x46), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(cs, (uint16_t)(0x872))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_06ca;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x68);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_07e0(); /* A85C:07E0 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_06ca:;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x6a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_b34c_025e(); /* B34C:025E */
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 0x74), (uint16_t)(0x0U));
L_06f2:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x74))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_075b;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x74)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x86a)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x86c)));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0756;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x72);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x74))));
    ax = b1_a55e_096b(); /* A55E:096B */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x72)))); /* fld qword ptr [bp - 0x72] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0444(); /* CF28:0444 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x86), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x86] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x74)));
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x8a), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x92), (uint16_t)(0xFF9DU));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x96);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b251_012c(); /* B251:012C */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0756:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x74))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x74), (uint16_t)(cmp_a));
    goto L_06f2;
L_075b:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_078a;
    ax = b1_88f6_1158(); /* 88F6:1158 */
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x46))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0771;
    b1_wr16(ss, (uint16_t)(bp - 0x46), (uint16_t)(0x2U));
L_0771:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x46);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bb96_0314(); /* BB96:0314 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_8b27_00e9(); /* 8B27:00E9 */
L_078a:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_9cba_1a4e(); /* 9CBA:1A4E */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x862)));
    ds = b1_rd16(cs, (uint16_t)((0x862) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
L_079e:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A85C:07A4 (phys 0xA8D64..0xA8D9F, size=60B, 23 insns)
 * ============================================================================ */
uint16_t b1_a85c_07a4(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA85CU, es = 0xA85CU, ss = 0x1130U, cs = 0xA85CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 6))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_07c6;
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_07c6;
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))); cmp_b = (uint16_t)(0xFU);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_07c6;
    if ((uint16_t)(cmp_a) < (uint16_t)(cmp_b)) goto L_07dc;
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x4240U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_07dc;
L_07c6:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x4240U));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(0xFU));
L_07dc:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A85C:07E0 (phys 0xA8DA0..0xA8DDC, size=61B, 23 insns)
 * ============================================================================ */
uint16_t b1_a85c_07e0(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA85CU, es = 0xA85CU, ss = 0x1130U, cs = 0xA85CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 6))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0803;
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0803;
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))); cmp_b = (uint16_t)(0x5F5U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_0803;
    if ((uint16_t)(cmp_a) < (uint16_t)(cmp_b)) goto L_0819;
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0xE100U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0819;
L_0803:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xE100U));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(0x5F5U));
L_0819:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A8E4:0000 (phys 0xA8E40..0xA90FC, size=701B, 234 insns)
 * ============================================================================ */
uint16_t b1_a8e4_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA8E4U, es = 0xA8E4U, ss = 0x1130U, cs = 0xA8E4U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x13U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0013;
    goto L_02b7;
L_0013:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0044;
    case 1U: goto L_0057;
    case 2U: goto L_005c;
    case 3U: goto L_0061;
    case 4U: goto L_0066;
    case 5U: goto L_006b;
    case 6U: goto L_008d;
    case 7U: goto L_0161;
    case 8U: goto L_0260;
    case 9U: goto L_0269;
    case 10U: goto L_0260;
    case 11U: goto L_0272;
    case 12U: goto L_0260;
    case 13U: goto L_0272;
    case 14U: goto L_027b;
    case 15U: goto L_0284;
    case 16U: goto L_027b;
    case 17U: goto L_028d;
    case 18U: goto L_0260;
    case 19U: goto L_02b0;
    default: break;
    }
L_0044:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0046:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF74CU, 0x0086U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
L_0052:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_02b7;
L_0057:;
    ax = (uint16_t)(0x1U);
    goto L_0046;
L_005c:;
    ax = (uint16_t)(0x2U);
    goto L_0046;
L_0061:;
    ax = (uint16_t)(0x3U);
    goto L_0046;
L_0066:;
    ax = (uint16_t)(0x4U);
    goto L_0046;
L_006b:;
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF74CU, 0x0086U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0077:;
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x64U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0085;
    cmp_a = (uint16_t)((ax) - (0x64U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_0077;
L_0085:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    goto L_0052;
L_008d:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF74CU, 0x0086U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF74CU, 0x0086U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF74CU, 0x0086U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x40CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = b1_call_far(0xF98BU, 0x00A0U, ax, dx); /* ext_str_copy */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0xAU);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_00d9;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x1U));
    goto L_00de;
L_00d9:;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x0U));
L_00de:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x415U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp + 0xe)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF8BEU, 0x0000U, ax, dx); /* ext_sprintf_a */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0xAU);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0106;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x4U));
    goto L_010b;
L_0106:;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x3U));
L_010b:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x418U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp + 0xe)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF8BEU, 0x0000U, ax, dx); /* ext_sprintf_a */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0xAU);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0133;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x7U));
    goto L_0138;
L_0133:;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x6U));
L_0138:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x41BU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp + 0xe)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF8BEU, 0x0000U, ax, dx); /* ext_sprintf_a */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr8(ds, (uint16_t)(di + 2), (uint8_t)(0x3AU));
    b1_wr8(ds, (uint16_t)(di + 5), (uint8_t)(0x3AU));
    goto L_02b7;
L_0161:;
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF74CU, 0x0086U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF74CU, 0x0086U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF74CU, 0x0086U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_018b:;
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x64U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0199;
    cmp_a = (uint16_t)((ax) - (0x64U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_018b;
L_0199:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x41EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = b1_call_far(0xF98BU, 0x00A0U, ax, dx); /* ext_str_copy */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))); cmp_b = (uint16_t)(0xAU);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_01b9;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x1U));
    goto L_01be;
L_01b9:;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x0U));
L_01be:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x428U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp + 0xe)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF8BEU, 0x0000U, ax, dx); /* ext_sprintf_a */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x1U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_01e6;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x1U));
    goto L_01f1;
L_01e6:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0xCU);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0200;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0xCU));
L_01f1:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF74CU, 0x0039U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0200:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    cmp_a = (uint16_t)((ax) - 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x404)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x406)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    cmp_a = (uint16_t)((ax) + (0x3U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF98BU, 0x00A0U, ax, dx); /* ext_str_copy */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0xAU);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0233;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x8U));
    goto L_0238;
L_0233:;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x7U));
L_0238:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x42BU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp + 0xe)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF8BEU, 0x0000U, ax, dx); /* ext_sprintf_a */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr8(ds, (uint16_t)(di + 2), (uint8_t)(0x2DU));
    b1_wr8(ds, (uint16_t)(di + 6), (uint8_t)(0x2DU));
    goto L_02b7;
L_0260:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    goto L_02b7;
L_0269:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x17U));
    goto L_02b7;
L_0272:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x3BU));
    goto L_02b7;
L_027b:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    goto L_02b7;
L_0284:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xCU));
    goto L_02b7;
L_028d:;
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF74CU, 0x0086U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(ax);
    si = (uint16_t)(((uint16_t)(si) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((si) + (b1_rd16(cs, (uint16_t)(0x408)))); cmp_b = 0U; si = (uint16_t)(cmp_a);
    es = (uint16_t)(b1_rd16(cs, (uint16_t)(0x40a)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    goto L_0052;
L_02b0:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x63U));
L_02b7:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A8E4:02BD (phys 0xA90FD..0xA91E1, size=229B, 75 insns)
 * ============================================================================ */
uint16_t b1_a8e4_02bd(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA8E4U, es = 0xA8E4U, ss = 0x1130U, cs = 0xA8E4U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x5U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_02d0;
    goto L_039c;
L_02d0:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_02e5;
    case 1U: goto L_0307;
    case 2U: goto L_031f;
    case 3U: goto L_0337;
    case 4U: goto L_034f;
    case 5U: goto L_0367;
    default: break;
    }
L_02e5:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF74CU, 0x0039U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x26U));
L_02fa:;
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x24U));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x2CU));
    goto L_038b;
L_0307:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF74CU, 0x0039U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x27U));
    goto L_02fa;
L_031f:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF74CU, 0x0039U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x28U));
    goto L_02fa;
L_0337:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF74CU, 0x0039U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x2AU));
    goto L_0381;
L_034f:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF74CU, 0x0039U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x2BU));
    goto L_0381;
L_0367:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF74CU, 0x0039U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x29U));
L_0381:;
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x25U));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x2DU));
L_038b:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_a8e4_03ab(); /* A8E4:03AB */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_039c:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A8E4:03A2 (phys 0xA91E2..0xA91EA, size=9B, 8 insns)
 * ============================================================================ */
uint16_t b1_a8e4_03a2(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA8E4U, es = 0xA8E4U, ss = 0x1130U, cs = 0xA8E4U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A8E4:03AB (phys 0xA91EB..0xA9243, size=89B, 41 insns)
 * ============================================================================ */
uint16_t b1_a8e4_03ab(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA8E4U, es = 0xA8E4U, ss = 0x1130U, cs = 0xA8E4U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x17U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAAE8U, 0x0040U, ax, dx); /* param_db_set */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x17U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAAE8U, 0x0040U, ax, dx); /* param_db_set */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x17U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAAE8U, 0x0040U, ax, dx); /* param_db_set */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A927:0000 (phys 0xA9270..0xA92A5, size=54B, 22 insns)
 * ============================================================================ */
uint16_t b1_a927_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA927U, es = 0xA927U, ss = 0x1130U, cs = 0xA927U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0030;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0030;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x748))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x744)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x746)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    ax = (uint16_t)(0x1U);
    goto L_0032;
L_0030:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0032:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A927:0036 (phys 0xA92A6..0xA932B, size=134B, 55 insns)
 * ============================================================================ */
uint16_t b1_a927_0036(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA927U, es = 0xA927U, ss = 0x1130U, cs = 0xA927U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xBAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x74a)));
    ds = b1_rd16(cs, (uint16_t)((0x74a) + 2U));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp + 0xa)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd8(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_00b6;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xb6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_bada_0145(); /* BADA:0145 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2AU);
    if ((cmp_a) == (cmp_b)) goto L_006f;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2CU);
    if ((cmp_a) == (cmp_b)) goto L_0076;
    goto L_00b6;
L_006f:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xb2)))); /* fld dword ptr [bp - 0xb2] */
    goto L_00b0;
L_0076:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xb6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_c99a_0796(); /* C99A:0796 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xb8), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xba);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xb8))));
    ax = b1_a785_012b(); /* A785:012B */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xba))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_00aa;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fld1  */ 0U);
    goto L_00b0;
L_00aa:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x74e)))); /* fild word ptr cs:[0x74e] */
L_00b0:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
L_00b6:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A927:00BC (phys 0xA932C..0xA96A3, size=888B, 278 insns)
 * ============================================================================ */
uint16_t b1_a927_00bc(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA927U, es = 0xA927U, ss = 0x1130U, cs = 0xA927U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_00e1;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a927_0036(); /* A927:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_042e;
L_00e1:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x748))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x744)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x746)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x30U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0104;
    goto L_042e;
L_0104:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_016f;
    case 1U: goto L_017d;
    case 2U: goto L_0189;
    case 3U: goto L_0195;
    case 4U: goto L_01a1;
    case 5U: goto L_01ad;
    case 6U: goto L_01b9;
    case 7U: goto L_01c5;
    case 8U: goto L_01d1;
    case 9U: goto L_01d1;
    case 10U: goto L_01d1;
    case 11U: goto L_01d1;
    case 12U: goto L_01d1;
    case 13U: goto L_01d1;
    case 14U: goto L_01d1;
    case 15U: goto L_01d1;
    case 16U: goto L_01fb;
    case 17U: goto L_0208;
    case 18U: goto L_01ee;
    case 19U: goto L_0215;
    case 20U: goto L_0222;
    case 21U: goto L_022f;
    case 22U: goto L_023c;
    case 23U: goto L_0276;
    case 24U: goto L_0283;
    case 25U: goto L_0309;
    case 26U: goto L_0316;
    case 27U: goto L_0330;
    case 28U: goto L_0339;
    case 29U: goto L_03be;
    case 30U: goto L_03da;
    case 31U: goto L_03cd;
    case 32U: goto L_0290;
    case 33U: goto L_0299;
    case 34U: goto L_02b0;
    case 35U: goto L_02ba;
    case 36U: goto L_02f7;
    case 37U: goto L_02ee;
    case 38U: goto L_02f7;
    case 39U: goto L_0300;
    case 40U: goto L_03e9;
    case 41U: goto L_03f1;
    case 42U: goto L_03f9;
    case 43U: goto L_0402;
    case 44U: goto L_040b;
    case 45U: goto L_0346;
    case 46U: goto L_0380;
    case 47U: goto L_0414;
    case 48U: goto L_0421;
    default: break;
    }
L_016f:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
L_0178:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_042e;
L_017d:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 2)));
    goto L_0178;
L_0189:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 4)));
    goto L_0178;
L_0195:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 6)));
    goto L_0178;
L_01a1:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 8)));
    goto L_0178;
L_01ad:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xa)));
    goto L_0178;
L_01b9:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xc)));
    goto L_0178;
L_01c5:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xe)));
    goto L_0178;
L_01d1:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)((ax) - (0x8U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    si = (uint16_t)(((uint16_t)(si) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((si) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; si = (uint16_t)(cmp_a);
    es = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x10)));
    goto L_0178;
L_01ee:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x24)));
    goto L_0178;
L_01fb:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x20)));
    goto L_0178;
L_0208:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x22)));
    goto L_0178;
L_0215:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x26)));
    goto L_0178;
L_0222:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x28)));
    goto L_0178;
L_022f:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x2a)));
    goto L_0178;
L_023c:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a006_0000(); /* A006:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x28)));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x1000U);
    if ((cmp_a) != (cmp_b)) goto L_0265;
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(0x1400U));
L_0265:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xc)))); /* fild word ptr [bp - 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0x750] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fidiv word ptr [bp - 0xa] */
    goto L_0428;
L_0276:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x2c)));
    goto L_0178;
L_0283:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x2e)));
    goto L_0178;
L_0290:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x750)))); /* fld qword ptr cs:[0x750] */
    goto L_0428;
L_0299:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_b3d2_0737(); /* B3D2:0737 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF9CAU, 0x0020U, ax, dx); /* ext_fpu_load_i16 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0428;
L_02b0:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    goto L_042e;
L_02ba:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a006_0000(); /* A006:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x28)));
    cmp_a = (uint16_t)((ax) - (b1_rd16(ss, (uint16_t)(bp - 0xa)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_02e5;
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(0x0U));
L_02e5:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    goto L_0178;
L_02ee:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x758)))); /* fld qword ptr cs:[0x758] */
    goto L_0428;
L_02f7:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x760)))); /* fld qword ptr cs:[0x760] */
    goto L_0428;
L_0300:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x768)))); /* fld qword ptr cs:[0x768] */
    goto L_0428;
L_0309:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x30)));
    goto L_0178;
L_0316:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x32)))); /* fld qword ptr [di + 0x32] */
L_031d:;
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9CAU, 0x0083U, ax, dx); /* ext_fpu_trunc_to_int */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    goto L_0178;
L_0330:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x3a)))); /* fld qword ptr [di + 0x3a] */
    goto L_031d;
L_0339:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x4a)));
    goto L_0178;
L_0346:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x28U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x9U);
    if ((cmp_a) == (cmp_b)) goto L_036c;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x5U);
    if ((cmp_a) == (cmp_b)) goto L_036c;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x4U);
    if ((cmp_a) != (cmp_b)) goto L_0339;
L_036c:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x4a)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x7U);
    if ((cmp_a) != (cmp_b)) goto L_0339;
L_0377:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    goto L_0178;
L_0380:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x28U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x9U);
    if ((cmp_a) == (cmp_b)) goto L_03a6;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x5U);
    if ((cmp_a) == (cmp_b)) goto L_03a6;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x4U);
    if ((cmp_a) != (cmp_b)) goto L_03b1;
L_03a6:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x4a)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x7U);
    if ((cmp_a) == (cmp_b)) goto L_0377;
L_03b1:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x4e)));
    goto L_0178;
L_03be:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x42)))); /* fld qword ptr [di + 0x42] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
    goto L_042e;
L_03cd:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x4c)));
    goto L_0178;
L_03da:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x4c)))); /* fild word ptr [di + 0x4c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr cs:[0x770] */
    goto L_0428;
L_03e9:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x778)))); /* fld qword ptr cs:[0x778] */
    goto L_0428;
L_03f1:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x780)))); /* fld qword ptr cs:[0x780] */
    goto L_0428;
L_03f9:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x50)))); /* fld dword ptr [di + 0x50] */
    goto L_0428;
L_0402:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x54)))); /* fld dword ptr [di + 0x54] */
    goto L_0428;
L_040b:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x58)))); /* fld dword ptr [di + 0x58] */
    goto L_0428;
L_0414:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x5c)));
    goto L_0178;
L_0421:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x5e)))); /* fld dword ptr [di + 0x5e] */
L_0428:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
L_042e:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A927:0434 (phys 0xA96A4..0xA96F8, size=85B, 36 insns)
 * ============================================================================ */
uint16_t b1_a927_0434(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA927U, es = 0xA927U, ss = 0x1130U, cs = 0xA927U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xB6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x74a)));
    ds = b1_rd16(cs, (uint16_t)((0x74a) + 2U));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp + 0xa)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd8(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0483;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xb6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_bada_0145(); /* BADA:0145 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2AU);
    if ((cmp_a) != (cmp_b)) goto L_0472;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xb2), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xb2] */
    (void)b1_fpu_pop();
L_0472:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xb6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_bada_0211(); /* BADA:0211 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0483:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A927:0489 (phys 0xA96F9..0xA99B2, size=698B, 216 insns)
 * ============================================================================ */
uint16_t b1_a927_0489(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA927U, es = 0xA927U, ss = 0x1130U, cs = 0xA927U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_04ae;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a927_0434(); /* A927:0434 */
L_04a8:;
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_073d;
L_04ae:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x748))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x744)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x746)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x30U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_04d1;
    goto L_073d;
L_04d1:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_053c;
    case 1U: goto L_054a;
    case 2U: goto L_0559;
    case 3U: goto L_0568;
    case 4U: goto L_0577;
    case 5U: goto L_0586;
    case 6U: goto L_0595;
    case 7U: goto L_05a4;
    case 8U: goto L_05b3;
    case 9U: goto L_05b3;
    case 10U: goto L_05b3;
    case 11U: goto L_05b3;
    case 12U: goto L_05b3;
    case 13U: goto L_05b3;
    case 14U: goto L_05b3;
    case 15U: goto L_05b3;
    case 16U: goto L_0611;
    case 17U: goto L_0620;
    case 18U: goto L_0602;
    case 19U: goto L_062f;
    case 20U: goto L_063e;
    case 21U: goto L_073d;
    case 22U: goto L_073d;
    case 23U: goto L_073d;
    case 24U: goto L_073d;
    case 25U: goto L_066c;
    case 26U: goto L_073d;
    case 27U: goto L_073d;
    case 28U: goto L_073d;
    case 29U: goto L_067b;
    case 30U: goto L_073d;
    case 31U: goto L_068b;
    case 32U: goto L_073d;
    case 33U: goto L_073d;
    case 34U: goto L_073d;
    case 35U: goto L_073d;
    case 36U: goto L_073d;
    case 37U: goto L_073d;
    case 38U: goto L_073d;
    case 39U: goto L_073d;
    case 40U: goto L_073d;
    case 41U: goto L_073d;
    case 42U: goto L_06f5;
    case 43U: goto L_0704;
    case 44U: goto L_0713;
    case 45U: goto L_073d;
    case 46U: goto L_073d;
    case 47U: goto L_0722;
    case 48U: goto L_0730;
    default: break;
    }
L_053c:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_073d;
L_054a:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(ax));
    goto L_073d;
L_0559:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(ax));
    goto L_073d;
L_0568:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(ax));
    goto L_073d;
L_0577:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(ax));
    goto L_073d;
L_0586:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(ax));
    goto L_073d;
L_0595:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0xc), (uint16_t)(ax));
    goto L_073d;
L_05a4:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)(ax));
    goto L_073d;
L_05b3:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)((ax) - (0x8U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 8)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_05f4;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    cmp_a = (uint16_t)((ax) + (0x14U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a006_0255(); /* A006:0255 */
    goto L_04a8;
L_05f4:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_b38c_0000(); /* B38C:0000 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_073d;
L_0602:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x24), (uint16_t)(ax));
    goto L_073d;
L_0611:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x20), (uint16_t)(ax));
    goto L_073d;
L_0620:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x22), (uint16_t)(ax));
    goto L_073d;
L_062f:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x26), (uint16_t)(ax));
    goto L_073d;
L_063e:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x28))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_065d;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x28))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_8b51_2c41(); /* 8B51:2C41 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_065d:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x28), (uint16_t)(ax));
    goto L_073d;
L_066c:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x30), (uint16_t)(ax));
    goto L_073d;
L_067b:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x42), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x42] */
    (void)b1_fpu_pop();
    goto L_073d;
L_068b:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x4c), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x788)));
    ds = b1_rd16(cs, (uint16_t)((0x788) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_06b8;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x4c)))); /* fild word ptr [di + 0x4c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0x780] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0x78c] */
    goto L_06cb;
L_06b8:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x4c)))); /* fild word ptr [di + 0x4c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0x794] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0x79c] */
L_06cb:;
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9CAU, 0x0083U, ax, dx); /* ext_fpu_trunc_to_int */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAAE8U, 0x0040U, ax, dx); /* param_db_set */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_073d;
L_06f5:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x50), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x50] */
    (void)b1_fpu_pop();
    goto L_073d;
L_0704:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x54), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x54] */
    (void)b1_fpu_pop();
    goto L_073d;
L_0713:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x58), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x58] */
    (void)b1_fpu_pop();
    goto L_073d;
L_0722:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x5c), (uint16_t)(ax));
    goto L_073d;
L_0730:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x5e), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x5e] */
    (void)b1_fpu_pop();
L_073d:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A9A2:0000 (phys 0xA9A20..0xA9A8F, size=112B, 44 insns)
 * ============================================================================ */
uint16_t b1_a9a2_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA9A2U, es = 0xA9A2U, ss = 0x1130U, cs = 0xA9A2U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x590)));
    ds = b1_rd16(cs, (uint16_t)((0x590) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x594)));
    ds = b1_rd16(cs, (uint16_t)((0x594) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0030;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0030;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x598)))); /* fld qword ptr cs:[0x598] */
    goto L_0062;
L_0030:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) == (cmp_b)) goto L_003c;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x4U);
    if ((cmp_a) != (cmp_b)) goto L_005c;
L_003c:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x5a0)));
    ds = b1_rd16(cs, (uint16_t)((0x5a0) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0054;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x5a4)))); /* fld qword ptr cs:[0x5a4] */
    goto L_0062;
L_0054:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x5ac)))); /* fld qword ptr cs:[0x5ac] */
    goto L_0062;
L_005c:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x5b4)))); /* fld qword ptr cs:[0x5b4] */
L_0062:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0xc] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0xc)))); /* fld qword ptr [bp - 0xc] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A9A2:0070 (phys 0xA9A90..0xA9BF7, size=360B, 108 insns)
 * ============================================================================ */
uint16_t b1_a9a2_0070(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA9A2U, es = 0xA9A2U, ss = 0x1130U, cs = 0xA9A2U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(0x590)));
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x592)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x11U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0093;
    goto L_01d2;
L_0093:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0146;
    case 1U: goto L_00c0;
    case 2U: goto L_00cf;
    case 3U: goto L_00ff;
    case 4U: goto L_0117;
    case 5U: goto L_012e;
    case 6U: goto L_013a;
    case 7U: goto L_00db;
    case 8U: goto L_010b;
    case 9U: goto L_00e7;
    case 10U: goto L_01d2;
    case 11U: goto L_00f3;
    case 12U: goto L_018c;
    case 13U: goto L_0164;
    case 14U: goto L_01bd;
    case 15U: goto L_01c7;
    case 16U: goto L_0152;
    case 17U: goto L_015b;
    default: break;
    }
L_00c0:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 2)));
L_00ca:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_01d2;
L_00cf:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 4)));
    goto L_00ca;
L_00db:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x14)));
    goto L_00ca;
L_00e7:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x18)));
    goto L_00ca;
L_00f3:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x1a)));
    goto L_00ca;
L_00ff:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 6)));
    goto L_00ca;
L_010b:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x16)));
    goto L_00ca;
L_0117:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 8)))); /* fld qword ptr [di + 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0xc] */
    (void)b1_fpu_pop();
    ax = b1_a9a2_0000(); /* A9A2:0000 */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0xc] */
    goto L_01cc;
L_012e:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x10)));
    goto L_00ca;
L_013a:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x12)));
    goto L_00ca;
L_0146:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    goto L_00ca;
L_0152:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    goto L_01d2;
L_015b:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xFFFU));
    goto L_01d2;
L_0164:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x590)));
    ds = b1_rd16(cs, (uint16_t)((0x590) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x4U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_01d2;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0183;
    case 1U: goto L_0183;
    case 2U: goto L_0152;
    case 3U: goto L_0183;
    case 4U: goto L_0183;
    default: break;
    }
L_0183:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1AU));
    goto L_01d2;
L_018c:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x590)));
    ds = b1_rd16(cs, (uint16_t)((0x590) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x4U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_01d2;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_01ab;
    case 1U: goto L_01ab;
    case 2U: goto L_01b4;
    case 3U: goto L_01ab;
    case 4U: goto L_01ab;
    default: break;
    }
L_01ab:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xE6U));
    goto L_01d2;
L_01b4:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xFFU));
    goto L_01d2;
L_01bd:;
    ax = b1_a9a2_0000(); /* A9A2:0000 */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fchs  */ 0U);
    goto L_01cc;
L_01c7:;
    ax = b1_a9a2_0000(); /* A9A2:0000 */
L_01cc:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
L_01d2:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A9A2:01D8 (phys 0xA9BF8..0xA9FAF, size=952B, 341 insns)
 * ============================================================================ */
uint16_t b1_a9a2_01d8(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA9A2U, es = 0xA9A2U, ss = 0x1130U, cs = 0xA9A2U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x22U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(0x590)));
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x592)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xBU);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_01fb;
    goto L_056e;
L_01fb:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_034b;
    case 1U: goto L_032d;
    case 2U: goto L_033c;
    case 3U: goto L_03e6;
    case 4U: goto L_0496;
    case 5U: goto L_04ef;
    case 6U: goto L_052d;
    case 7U: goto L_024a;
    case 8U: goto L_0435;
    case 9U: goto L_02b3;
    case 10U: goto L_056e;
    case 11U: goto L_021c;
    default: break;
    }
L_021c:;
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(0x50U));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x5c0)));
    es = b1_rd16(cs, (uint16_t)((0x5c0) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x5bc)));
    ds = b1_rd16(cs, (uint16_t)((0x5bc) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(es, (uint16_t)(si)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)(ax));
    goto L_056e;
L_024a:;
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(0x4FU));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_025e;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x0U));
    goto L_0263;
L_025e:;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x1U));
L_0263:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x14), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
L_027b:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a9a2_0070(); /* A9A2:0070 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
L_02a4:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a9a2_01d8(); /* A9A2:01D8 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_056e;
L_02b3:;
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(0x51U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_02c7;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x0U));
    goto L_02cc;
L_02c7:;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x1U));
L_02cc:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x18), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a9a2_0070(); /* A9A2:0070 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a9a2_01d8(); /* A9A2:01D8 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x16)));
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    goto L_02a4;
L_032d:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(ax));
    goto L_056e;
L_033c:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(ax));
    goto L_056e;
L_034b:;
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)(0x49U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x4U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_038e;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_036d;
    case 1U: goto L_0374;
    case 2U: goto L_037b;
    case 3U: goto L_0382;
    case 4U: goto L_0389;
    default: break;
    }
L_036d:;
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(0x0U));
    goto L_038e;
L_0374:;
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(0x1U));
    goto L_038e;
L_037b:;
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(0x2U));
    goto L_038e;
L_0382:;
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(0x3U));
    goto L_038e;
L_0389:;
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(0x4U));
L_038e:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_03a4;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(es, (uint16_t)(si + 2)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(ax));
L_03a4:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xCU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a9a2_0070(); /* A9A2:0070 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a9a2_0070(); /* A9A2:0070 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x16);
    goto L_027b;
L_03e6:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_03f6;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_03fd;
    goto L_0402;
L_03f6:;
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(0x0U));
    goto L_0402;
L_03fd:;
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(0x1U));
L_0402:;
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(0x4DU));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(ax));
    goto L_056e;
L_0435:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0447;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
L_0447:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0457;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_045e;
    goto L_0463;
L_0457:;
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(0x0U));
    goto L_0463;
L_045e:;
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(0x1U));
L_0463:;
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(0x52U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x16), (uint16_t)(ax));
    goto L_056e;
L_0496:;
    ax = b1_a9a2_0000(); /* A9A2:0000 */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x22), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x22] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x22] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x16] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x16)))); /* fld qword ptr [bp - 0x16] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_8412_0000(); /* 8412:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(0x4EU));
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x16)))); /* fld qword ptr [bp - 0x16] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 8] */
    (void)b1_fpu_pop();
    goto L_056e;
L_04ef:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0504;
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(0x4AU));
    goto L_0509;
L_0504:;
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(0x4BU));
L_0509:;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(ax));
    goto L_056e;
L_052d:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(0x4CU));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0547;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x1U));
    goto L_054c;
L_0547:;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0xFFFFU));
L_054c:;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)(ax));
L_056e:;
    ax = b1_88f6_1158(); /* 88F6:1158 */
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_9cba_1a4e(); /* 9CBA:1A4E */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_9cba_1a4e(); /* 9CBA:1A4E */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A9FF:0000 (phys 0xA9FF0..0xAA025, size=54B, 22 insns)
 * ============================================================================ */
uint16_t b1_a9ff_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA9FFU, es = 0xA9FFU, ss = 0x1130U, cs = 0xA9FFU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0030;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x2U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0030;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x3d6))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x3d2)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x3d4)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    ax = (uint16_t)(0x1U);
    goto L_0032;
L_0030:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0032:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A9FF:0036 (phys 0xAA026..0xAA0CD, size=168B, 61 insns)
 * ============================================================================ */
uint16_t b1_a9ff_0036(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA9FFU, es = 0xA9FFU, ss = 0x1130U, cs = 0xA9FFU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x3d6))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x3d2)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x3d4)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_00d8;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0079;
    case 1U: goto L_0086;
    case 2U: goto L_008f;
    case 3U: goto L_009b;
    case 4U: goto L_00a4;
    case 5U: goto L_00ad;
    case 6U: goto L_00b6;
    case 7U: goto L_00c2;
    case 8U: goto L_00cb;
    default: break;
    }
L_0079:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
L_0082:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_00d8;
L_0086:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 2)))); /* fld qword ptr [di + 2] */
    goto L_00d2;
L_008f:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xa)));
    goto L_0082;
L_009b:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xc)))); /* fld qword ptr [di + 0xc] */
    goto L_00d2;
L_00a4:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x14)))); /* fld qword ptr [di + 0x14] */
    goto L_00d2;
L_00ad:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x1c)))); /* fld qword ptr [di + 0x1c] */
    goto L_00d2;
L_00b6:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x24)));
    goto L_0082;
L_00c2:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x26)))); /* fld qword ptr [di + 0x26] */
    goto L_00d2;
L_00cb:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x2e)))); /* fld qword ptr [di + 0x2e] */
L_00d2:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
L_00d8:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A9FF:00DE (phys 0xAA0CE..0xAA256, size=393B, 129 insns)
 * ============================================================================ */
uint16_t b1_a9ff_00de(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA9FFU, es = 0xA9FFU, ss = 0x1130U, cs = 0xA9FFU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x1AU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x3d6))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x3d2)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x3d4)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0109;
L_0109:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0124;
    default: break;
    }
L_0124:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x3d6))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x3d2)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x3d4)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_014e;
    goto L_01d1;
L_014e:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_018c;
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    ax = b1_a317_15c2(); /* A317:15C2 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_018c:;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x4U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x8U));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x0U));
L_01af:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_01d1;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    cmp_a = (uint16_t)((ax) + (0x1CU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 8))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(cmp_a));
    goto L_01af;
L_01d1:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_01da;
L_01da:;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x8U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0xCU));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x0U));
L_01fd:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_021f;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    cmp_a = (uint16_t)((ax) + (0x1CU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 8))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(cmp_a));
    goto L_01fd;
L_021f:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x3dc))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x3d8)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x3da)));
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x1a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x30)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3U);
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x28)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x800U);
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x127U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x1a) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x30), (uint16_t)(0x0U));
    return ax;
}

/* ============================================================================
 * 9A35:FF07 (phys 0xAA257..0xAA347, size=241B, 54 insns)
 * ============================================================================ */
uint16_t b1_9a35_ff07(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x9A35U, es = 0x9A35U, ss = 0x1130U, cs = 0x9A35U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    goto L_ff4e;
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x0U));
L_ff13:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_ff35;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    cmp_a = (uint16_t)((ax) + (0x8U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = b1_a927_0489(); /* A927:0489 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 8))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(cmp_a));
    goto L_ff13;
L_ff35:;
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)(0x3U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x16);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_ff4e:;
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x21U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1FU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_ff88;
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x0U));
    goto L_ff8d;
L_ff88:;
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x1U));
L_ff8d:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x3d6))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x3d2)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x3d4)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    if ((cmp_a) != (cmp_b)) goto L_ffbb;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x3d6))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x3d2)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xFFFFU));
L_ffbb:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    ax = b1_88f6_09ca(); /* 88F6:09CA */
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_ffec;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x3d6))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x3d2)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x3d4)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_ffec;
L_ffec:;
    ax = b1_8b27_002b(); /* 8B27:002B */
    ax = b1_8b27_00e9(); /* 8B27:00E9 */
    return ax;
}

/* ============================================================================
 * AA3D:0000 (phys 0xAA3D0..0xAA499, size=202B, 73 insns)
 * ============================================================================ */
uint16_t b1_aa3d_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAA3DU, es = 0xAA3DU, ss = 0x1130U, cs = 0xAA3DU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x220))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x21c)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x21e)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xAU);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_002b;
    goto L_00c4;
L_002b:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_004a;
    case 1U: goto L_0067;
    case 2U: goto L_0079;
    case 3U: goto L_0087;
    case 4U: goto L_0093;
    case 5U: goto L_00a5;
    case 6U: goto L_00b7;
    case 7U: goto L_0052;
    case 8U: goto L_0070;
    case 9U: goto L_009c;
    case 10U: goto L_00ae;
    default: break;
    }
L_004a:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    goto L_00be;
L_0052:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
L_0058:;
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0444(); /* CF28:0444 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_00be;
L_0067:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 8)))); /* fld qword ptr [di + 8] */
    goto L_00be;
L_0070:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 8)))); /* fld qword ptr [di + 8] */
    goto L_0058;
L_0079:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x10)));
L_0083:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_00c4;
L_0087:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x12)));
    goto L_0083;
L_0093:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x1c)))); /* fld qword ptr [di + 0x1c] */
    goto L_00be;
L_009c:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x1c)))); /* fld qword ptr [di + 0x1c] */
    goto L_0058;
L_00a5:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x14)))); /* fld qword ptr [di + 0x14] */
    goto L_00be;
L_00ae:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x14)))); /* fld qword ptr [di + 0x14] */
    goto L_0058;
L_00b7:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x24)))); /* fld qword ptr [di + 0x24] */
L_00be:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
L_00c4:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AA3D:00CA (phys 0xAA49A..0xAA542, size=169B, 66 insns)
 * ============================================================================ */
uint16_t b1_aa3d_00ca(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAA3DU, es = 0xAA3DU, ss = 0x1130U, cs = 0xAA3DU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x220))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x21c)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x21e)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x6U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_016d;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0109;
    case 1U: goto L_0117;
    case 2U: goto L_0126;
    case 3U: goto L_0134;
    case 4U: goto L_0142;
    case 5U: goto L_0151;
    case 6U: goto L_0160;
    default: break;
    }
L_0109:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
    goto L_016d;
L_0117:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 8] */
    (void)b1_fpu_pop();
    goto L_016d;
L_0126:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(ax));
    goto L_016d;
L_0134:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)(ax));
    goto L_016d;
L_0142:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x1c), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x1c] */
    (void)b1_fpu_pop();
    goto L_016d;
L_0151:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x14), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x14] */
    (void)b1_fpu_pop();
    goto L_016d;
L_0160:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x24), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x24] */
    (void)b1_fpu_pop();
L_016d:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AA3D:0173 (phys 0xAA543..0xAA590, size=78B, 33 insns)
 * ============================================================================ */
uint16_t b1_aa3d_0173(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAA3DU, es = 0xAA3DU, ss = 0x1130U, cs = 0xAA3DU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x226))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x222)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x224)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_01a1;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_01ae;
    goto L_01bb;
L_01a1:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_01bb;
L_01ae:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 2)))); /* fld qword ptr [di + 2] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
L_01bb:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AA3D:01C1 (phys 0xAA591..0xAA5EA, size=90B, 37 insns)
 * ============================================================================ */
uint16_t b1_aa3d_01c1(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAA3DU, es = 0xAA3DU, ss = 0x1130U, cs = 0xAA3DU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_01d5;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0215;
L_01d5:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x226))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x222)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x224)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_01fb;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0208;
    goto L_0215;
L_01fb:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_0215;
L_0208:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
L_0215:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AA60:0000 (phys 0xAA600..0xAA6A5, size=166B, 52 insns)
 * ============================================================================ */
uint16_t b1_aa60_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAA60U, es = 0xAA60U, ss = 0x1130U, cs = 0xAA60U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xDU);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0010;
    goto L_00a2;
L_0010:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0035;
    case 1U: goto L_0044;
    case 2U: goto L_004b;
    case 3U: goto L_005b;
    case 4U: goto L_0062;
    case 5U: goto L_0069;
    case 6U: goto L_0070;
    case 7U: goto L_00a2;
    case 8U: goto L_0077;
    case 9U: goto L_007e;
    case 10U: goto L_0085;
    case 11U: goto L_008a;
    case 12U: goto L_0092;
    case 13U: goto L_009b;
    default: break;
    }
L_0035:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1f4)));
    es = b1_rd16(cs, (uint16_t)((0x1f4) + 2U));
L_003a:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_00a2;
L_0044:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1f8)));
    es = b1_rd16(cs, (uint16_t)((0x1f8) + 2U));
    goto L_003a;
L_004b:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1fc)));
    ds = b1_rd16(cs, (uint16_t)((0x1fc) + 2U));
L_0050:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
L_0053:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
    goto L_00a2;
L_005b:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x200)));
    es = b1_rd16(cs, (uint16_t)((0x200) + 2U));
    goto L_003a;
L_0062:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x204)));
    es = b1_rd16(cs, (uint16_t)((0x204) + 2U));
    goto L_003a;
L_0069:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x208)));
    ds = b1_rd16(cs, (uint16_t)((0x208) + 2U));
    goto L_0050;
L_0070:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x20c)));
    es = b1_rd16(cs, (uint16_t)((0x20c) + 2U));
    goto L_003a;
L_0077:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x210)));
    es = b1_rd16(cs, (uint16_t)((0x210) + 2U));
    goto L_003a;
L_007e:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x214)));
    es = b1_rd16(cs, (uint16_t)((0x214) + 2U));
    goto L_003a;
L_0085:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    goto L_0053;
L_008a:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x218)))); /* fld qword ptr cs:[0x218] */
    goto L_0053;
L_0092:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x6EU));
    goto L_00a2;
L_009b:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x4B00U));
L_00a2:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AA60:00A6 (phys 0xAA6A6..0xAA7F3, size=334B, 106 insns)
 * ============================================================================ */
uint16_t b1_aa60_00a6(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAA60U, es = 0xAA60U, ss = 0x1130U, cs = 0xAA60U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x9U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_00b9;
    goto L_01ee;
L_00b9:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_00d6;
    case 1U: goto L_00ee;
    case 2U: goto L_00f9;
    case 3U: goto L_0152;
    case 4U: goto L_016d;
    case 5U: goto L_0177;
    case 6U: goto L_01c0;
    case 7U: goto L_01ee;
    case 8U: goto L_01d7;
    case 9U: goto L_01e1;
    default: break;
    }
L_00d6:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF4C5U, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1f4)));
    ds = b1_rd16(cs, (uint16_t)((0x1f4) + 2U));
    goto L_01e9;
L_00ee:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1f8)));
    ds = b1_rd16(cs, (uint16_t)((0x1f8) + 2U));
    goto L_01e9;
L_00f9:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x220] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_011b;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x2U));
    goto L_0138;
L_011b:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x228] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0133;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x1U));
    goto L_0138;
L_0133:;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x0U));
L_0138:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    ax = b1_call_far(0xF4C5U, 0x0096U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1fc)));
    ds = b1_rd16(cs, (uint16_t)((0x1fc) + 2U));
L_014c:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
    goto L_01ee;
L_0152:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF4C5U, 0x010AU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x200)));
    ds = b1_rd16(cs, (uint16_t)((0x200) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    goto L_01ec;
L_016d:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x204)));
    ds = b1_rd16(cs, (uint16_t)((0x204) + 2U));
    goto L_01e9;
L_0177:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0x234] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr cs:[0x23c] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF8BBU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9CAU, 0x00A6U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x230)));
    ds = b1_rd16(cs, (uint16_t)((0x230) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF9CAU, 0x0028U, ax, dx); /* ext_fpu_load_u16 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0x244] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x208)));
    ds = b1_rd16(cs, (uint16_t)((0x208) + 2U));
    goto L_014c;
L_01c0:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF4C5U, 0x0184U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x20c)));
    ds = b1_rd16(cs, (uint16_t)((0x20c) + 2U));
    goto L_01e9;
L_01d7:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x210)));
    ds = b1_rd16(cs, (uint16_t)((0x210) + 2U));
    goto L_01e9;
L_01e1:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x214)));
    ds = b1_rd16(cs, (uint16_t)((0x214) + 2U));
L_01e9:;
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
L_01ec:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
L_01ee:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AA85:0000 (phys 0xAA850..0xAA885, size=54B, 22 insns)
 * ============================================================================ */
uint16_t b1_aa85_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAA85U, es = 0xAA85U, ss = 0x1130U, cs = 0xAA85U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0030;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x2U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0030;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x202))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x1fe)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x200)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    ax = (uint16_t)(0x1U);
    goto L_0032;
L_0030:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0032:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AA85:0036 (phys 0xAA886..0xAA95F, size=218B, 70 insns)
 * ============================================================================ */
uint16_t b1_aa85_0036(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAA85U, es = 0xAA85U, ss = 0x1130U, cs = 0xAA85U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x202))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x1fe)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x200)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xAU);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0061;
    goto L_010a;
L_0061:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0080;
    case 1U: goto L_008d;
    case 2U: goto L_0099;
    case 3U: goto L_00a5;
    case 4U: goto L_00b1;
    case 5U: goto L_00bd;
    case 6U: goto L_00c9;
    case 7U: goto L_00d5;
    case 8U: goto L_00e1;
    case 9U: goto L_00ed;
    case 10U: goto L_00f9;
    default: break;
    }
L_0080:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
L_0089:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_010a;
L_008d:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 2)));
    goto L_0089;
L_0099:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 4)));
    goto L_0089;
L_00a5:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 6)));
    goto L_0089;
L_00b1:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 8)));
    goto L_0089;
L_00bd:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xa)));
    goto L_0089;
L_00c9:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xc)));
    goto L_0089;
L_00d5:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xe)));
    goto L_0089;
L_00e1:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x10)));
    goto L_0089;
L_00ed:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x12)));
    goto L_0089;
L_00f9:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x14)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x16)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
L_010a:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AA85:0110 (phys 0xAA960..0xAAA4D, size=238B, 79 insns)
 * ============================================================================ */
uint16_t b1_aa85_0110(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAA85U, es = 0xAA85U, ss = 0x1130U, cs = 0xAA85U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x202))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x1fe)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x200)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xAU);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_013b;
    goto L_01f8;
L_013b:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_015a;
    case 1U: goto L_0168;
    case 2U: goto L_0177;
    case 3U: goto L_0185;
    case 4U: goto L_0193;
    case 5U: goto L_01a1;
    case 6U: goto L_01af;
    case 7U: goto L_01bd;
    case 8U: goto L_01cb;
    case 9U: goto L_01d9;
    case 10U: goto L_01e7;
    default: break;
    }
L_015a:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_01f8;
L_0168:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(ax));
    goto L_01f8;
L_0177:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(ax));
    goto L_01f8;
L_0185:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(ax));
    goto L_01f8;
L_0193:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(ax));
    goto L_01f8;
L_01a1:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(ax));
    goto L_01f8;
L_01af:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0xc), (uint16_t)(ax));
    goto L_01f8;
L_01bd:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)(ax));
    goto L_01f8;
L_01cb:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(ax));
    goto L_01f8;
L_01d9:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)(ax));
    goto L_01f8;
L_01e7:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x14), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0x16), (uint16_t)(dx));
L_01f8:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AAA6:0000 (phys 0xAAA60..0xAAAD6, size=119B, 36 insns)
 * ============================================================================ */
uint16_t b1_aaa6_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAAA6U, es = 0xAAA6U, ss = 0x1130U, cs = 0xAAA6U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x9U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_0073;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_002a;
    case 1U: goto L_0039;
    case 2U: goto L_0040;
    case 3U: goto L_0073;
    case 4U: goto L_0047;
    case 5U: goto L_004e;
    case 6U: goto L_005c;
    case 7U: goto L_0055;
    case 8U: goto L_0063;
    case 9U: goto L_006c;
    default: break;
    }
L_002a:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x16a)));
    es = b1_rd16(cs, (uint16_t)((0x16a) + 2U));
L_002f:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_0073;
L_0039:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x16e)));
    es = b1_rd16(cs, (uint16_t)((0x16e) + 2U));
    goto L_002f;
L_0040:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x172)));
    es = b1_rd16(cs, (uint16_t)((0x172) + 2U));
    goto L_002f;
L_0047:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x176)));
    es = b1_rd16(cs, (uint16_t)((0x176) + 2U));
    goto L_002f;
L_004e:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x17a)));
    es = b1_rd16(cs, (uint16_t)((0x17a) + 2U));
    goto L_002f;
L_0055:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x17e)));
    es = b1_rd16(cs, (uint16_t)((0x17e) + 2U));
    goto L_002f;
L_005c:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x182)));
    es = b1_rd16(cs, (uint16_t)((0x182) + 2U));
    goto L_002f;
L_0063:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    goto L_0073;
L_006c:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x64U));
L_0073:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AAA6:0077 (phys 0xAAAD7..0xAAB49, size=115B, 36 insns)
 * ============================================================================ */
uint16_t b1_aaa6_0077(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAAA6U, es = 0xAAA6U, ss = 0x1130U, cs = 0xAAA6U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x7U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_00e6;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_009d;
    case 1U: goto L_00a7;
    case 2U: goto L_00b1;
    case 3U: goto L_00e6;
    case 4U: goto L_00bb;
    case 5U: goto L_00c5;
    case 6U: goto L_00d9;
    case 7U: goto L_00cf;
    default: break;
    }
L_009d:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x16a)));
    ds = b1_rd16(cs, (uint16_t)((0x16a) + 2U));
    goto L_00e1;
L_00a7:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x16e)));
    ds = b1_rd16(cs, (uint16_t)((0x16e) + 2U));
    goto L_00e1;
L_00b1:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x172)));
    ds = b1_rd16(cs, (uint16_t)((0x172) + 2U));
    goto L_00e1;
L_00bb:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x176)));
    ds = b1_rd16(cs, (uint16_t)((0x176) + 2U));
    goto L_00e1;
L_00c5:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x17a)));
    ds = b1_rd16(cs, (uint16_t)((0x17a) + 2U));
    goto L_00e1;
L_00cf:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x17e)));
    ds = b1_rd16(cs, (uint16_t)((0x17e) + 2U));
    goto L_00e1;
L_00d9:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x182)));
    ds = b1_rd16(cs, (uint16_t)((0x182) + 2U));
L_00e1:;
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
L_00e6:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AAA6:00EA (phys 0xAAB4A..0xAABC8, size=127B, 41 insns)
 * ============================================================================ */
uint16_t b1_aaa6_00ea(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAAA6U, es = 0xAAA6U, ss = 0x1130U, cs = 0xAAA6U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(0x16a)));
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x16c)));
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x10) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x3CU));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0xc), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x186)));
    ds = b1_rd16(cs, (uint16_t)((0x186) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0xF004U));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x5U));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x99U));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xCU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF004U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AABF:0000 (phys 0xAABF0..0xAAC4B, size=92B, 30 insns)
 * ============================================================================ */
uint16_t b1_aabf_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAABFU, es = 0xAABFU, ss = 0x1130U, cs = 0xAABFU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x6U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_0058;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0024;
    case 1U: goto L_002b;
    case 2U: goto L_0044;
    case 3U: goto L_004b;
    case 4U: goto L_0058;
    case 5U: goto L_0032;
    case 6U: goto L_003b;
    default: break;
    }
L_0024:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x128)));
    es = b1_rd16(cs, (uint16_t)((0x128) + 2U));
    goto L_0050;
L_002b:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x12c)));
    es = b1_rd16(cs, (uint16_t)((0x12c) + 2U));
    goto L_0050;
L_0032:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    goto L_0058;
L_003b:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1EU));
    goto L_0058;
L_0044:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x130)));
    es = b1_rd16(cs, (uint16_t)((0x130) + 2U));
    goto L_0050;
L_004b:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x134)));
    es = b1_rd16(cs, (uint16_t)((0x134) + 2U));
L_0050:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
L_0058:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AABF:005C (phys 0xAAC4C..0xAAD17, size=204B, 64 insns)
 * ============================================================================ */
uint16_t b1_aabf_005c(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAABFU, es = 0xAABFU, ss = 0x1130U, cs = 0xAABFU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_006d;
    goto L_0122;
L_006d:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_007e;
    case 1U: goto L_00e7;
    case 2U: goto L_00fe;
    case 3U: goto L_0115;
    default: break;
    }
L_007e:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_00b3;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0099;
    case 1U: goto L_00a0;
    case 2U: goto L_00a7;
    case 3U: goto L_00ae;
    default: break;
    }
L_0099:;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x60U));
    goto L_00b3;
L_00a0:;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x40U));
    goto L_00b3;
L_00a7:;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x20U));
    goto L_00b3;
L_00ae:;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
L_00b3:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_call_far(0xF509U, 0x0039U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_00dd;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x138)));
    ds = b1_rd16(cs, (uint16_t)((0x138) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_00dd;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x128)));
    ds = b1_rd16(cs, (uint16_t)((0x128) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_00dd;
    ax = b1_call_far(0xE539U, 0x00A7U, ax, dx);
L_00dd:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x128)));
    ds = b1_rd16(cs, (uint16_t)((0x128) + 2U));
    goto L_011d;
L_00e7:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF509U, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x12c)));
    ds = b1_rd16(cs, (uint16_t)((0x12c) + 2U));
    goto L_011d;
L_00fe:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF509U, 0x012BU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x130)));
    ds = b1_rd16(cs, (uint16_t)((0x130) + 2U));
    goto L_011d;
L_0115:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x134)));
    ds = b1_rd16(cs, (uint16_t)((0x134) + 2U));
L_011d:;
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
L_0122:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AAD3:0000 (phys 0xAAD30..0xAAD64, size=53B, 23 insns)
 * ============================================================================ */
uint16_t b1_aad3_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAAD3U, es = 0xAAD3U, ss = 0x1130U, cs = 0xAAD3U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_002f;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x4EU);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_002f;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x140)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x142)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    ax = (uint16_t)(0x1U);
    goto L_0031;
L_002f:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0031:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AAD3:0035 (phys 0xAAD65..0xAADAE, size=74B, 31 insns)
 * ============================================================================ */
uint16_t b1_aad3_0035(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAAD3U, es = 0xAAD3U, ss = 0x1130U, cs = 0xAAD3U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x140)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x142)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0062;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_006d;
    goto L_0079;
L_0062:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    goto L_0077;
L_006d:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 2)));
L_0077:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
L_0079:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AAD3:007F (phys 0xAADAF..0xAAE6E, size=192B, 41 insns)
 * ============================================================================ */
uint16_t b1_aad3_007f(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAAD3U, es = 0xAAD3U, ss = 0x1130U, cs = 0xAAD3U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x140)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x142)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_00ad;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_00ba;
    goto L_0139;
L_00ad:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_0139;
L_00ba:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    bx = (uint16_t)(0xCEU);
    cx = (uint16_t)(0x6U);
L_00c3:;
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(cs, (uint16_t)(bx)));
    if (--cx != 0U) goto L_00c3;
    if ((cmp_a) != (cmp_b)) goto L_012d;
    /* indirect cs jump: word ptr cs:[bx + 0xc] */
    cmp_a = (uint16_t)((ax) + (0x600U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(di))) + (((uint8_t)(bx & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(di), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(bx))) + (((uint8_t)((bx >> 8) & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(bx), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd8(ss, (uint16_t)(bp + si))) + (((uint8_t)(ax & 0xFFU)))); cmp_b = 0U; b1_wr8(ss, (uint16_t)(bp + si), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((bp) + 1U); cmp_b = 0U; bp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((((uint8_t)(ax & 0xFFU))) + (((uint8_t)((cx >> 8) & 0xFFU)))); cmp_b = 0U; ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(cmp_a) & 0xFFU));
    cmp_a = (uint16_t)((((uint8_t)(ax & 0xFFU))) + (((uint8_t)((cx >> 8) & 0xFFU)))); cmp_b = 0U; ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(cmp_a) & 0xFFU));
    cmp_a = (uint16_t)((((uint8_t)((dx >> 8) & 0xFFU))) + (((uint8_t)((bx >> 8) & 0xFFU)))); cmp_b = 0U; dx = (uint16_t)((dx & 0x00FFU) | (((uint16_t)(cmp_a) & 0xFFU) << 8));
    cmp_a = (uint16_t)((((uint8_t)((dx >> 8) & 0xFFU))) + (((uint8_t)((bx >> 8) & 0xFFU)))); cmp_b = 0U; dx = (uint16_t)((dx & 0x00FFU) | (((uint16_t)(cmp_a) & 0xFFU) << 8));
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(di))) + (((uint8_t)(dx & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(di), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) + (dx)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((sp) + (ax)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_00f9;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x140)));
    ds = b1_rd16(cs, (uint16_t)((0x140) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x16), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
L_00f9:;
    b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)(ax));
    goto L_0139;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x140)));
    ds = b1_rd16(cs, (uint16_t)((0x140) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x76), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0xfe), (uint16_t)(ax));
    goto L_0139;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x140)));
    ds = b1_rd16(cs, (uint16_t)((0x140) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x116), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x10a), (uint16_t)(ax));
    goto L_0139;
L_012d:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(ax));
L_0139:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}
