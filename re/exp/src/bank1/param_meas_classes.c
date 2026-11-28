/**
 * @file param_meas_classes.c
 * @brief Tektronix 11801 Executive Processor — Bank 1: Parameter Database Measurement Classes 11..16, 18..20 (8006..828F) & Task T03 (8061).
 *
 * Physical ROM Region : 0x80060 .. 0x83A11 (64 functions)
 * Architecture        : Intel 80286 Real Mode + Intel 80287 FPU
 * Compiler            : Intel iC-86 (large memory model)
 */

#include "bank1_internal.h"
/* ============================================================================
 * 8006:0000 (phys 0x80060..0x80130, size=209B, 53 insns)
 * ============================================================================ */
uint16_t b1_8006_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8006U, es = 0x8006U, ss = 0x1130U, cs = 0x8006U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x662)));
    ds = b1_rd16(cs, (uint16_t)((0x662) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x666)));
    ds = b1_rd16(cs, (uint16_t)((0x666) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x66a)));
    ds = b1_rd16(cs, (uint16_t)((0x66a) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x66e)));
    ds = b1_rd16(cs, (uint16_t)((0x66e) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x20U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x672)));
    ds = b1_rd16(cs, (uint16_t)((0x672) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x676)));
    ds = b1_rd16(cs, (uint16_t)((0x676) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x67a)));
    ds = b1_rd16(cs, (uint16_t)((0x67a) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x67e)));
    ds = b1_rd16(cs, (uint16_t)((0x67e) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x682)));
    ds = b1_rd16(cs, (uint16_t)((0x682) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x686)));
    ds = b1_rd16(cs, (uint16_t)((0x686) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x68a)));
    ds = b1_rd16(cs, (uint16_t)((0x68a) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x68e)));
    ds = b1_rd16(cs, (uint16_t)((0x68e) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xFFFFU));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x692)));
    ds = b1_rd16(cs, (uint16_t)((0x692) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xFFFFU));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x696)));
    ds = b1_rd16(cs, (uint16_t)((0x696) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xFFFFU));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69a)));
    ds = b1_rd16(cs, (uint16_t)((0x69a) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xFFFFU));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69e)));
    ds = b1_rd16(cs, (uint16_t)((0x69e) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xFFFFU));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a2)));
    ds = b1_rd16(cs, (uint16_t)((0x6a2) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a6)));
    ds = b1_rd16(cs, (uint16_t)((0x6a6) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6aa)));
    ds = b1_rd16(cs, (uint16_t)((0x6aa) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6ae)));
    ds = b1_rd16(cs, (uint16_t)((0x6ae) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(0x662)));
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x664)));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6b2)));
    ds = b1_rd16(cs, (uint16_t)((0x6b2) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8006:00D1 (phys 0x80131..0x8020A, size=218B, 57 insns)
 * ============================================================================ */
uint16_t b1_8006_00d1(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8006U, es = 0x8006U, ss = 0x1130U, cs = 0x8006U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x14U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_00e1;
    goto L_01a7;
L_00e1:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0114;
    case 1U: goto L_011c;
    case 2U: goto L_0123;
    case 3U: goto L_012a;
    case 4U: goto L_0131;
    case 5U: goto L_0138;
    case 6U: goto L_013f;
    case 7U: goto L_0146;
    case 8U: goto L_014d;
    case 9U: goto L_0154;
    case 10U: goto L_015b;
    case 11U: goto L_0162;
    case 12U: goto L_0169;
    case 13U: goto L_0170;
    case 14U: goto L_0177;
    case 15U: goto L_017e;
    case 16U: goto L_0185;
    case 17U: goto L_018c;
    case 18U: goto L_0193;
    case 19U: goto L_01a7;
    case 20U: goto L_019a;
    default: break;
    }
L_0114:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x662)));
    es = b1_rd16(cs, (uint16_t)((0x662) + 2U));
    goto L_019f;
L_011c:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x666)));
    es = b1_rd16(cs, (uint16_t)((0x666) + 2U));
    goto L_019f;
L_0123:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x66a)));
    es = b1_rd16(cs, (uint16_t)((0x66a) + 2U));
    goto L_019f;
L_012a:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x66e)));
    es = b1_rd16(cs, (uint16_t)((0x66e) + 2U));
    goto L_019f;
L_0131:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6b6)));
    es = b1_rd16(cs, (uint16_t)((0x6b6) + 2U));
    goto L_019f;
L_0138:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x672)));
    es = b1_rd16(cs, (uint16_t)((0x672) + 2U));
    goto L_019f;
L_013f:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x676)));
    es = b1_rd16(cs, (uint16_t)((0x676) + 2U));
    goto L_019f;
L_0146:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x67a)));
    es = b1_rd16(cs, (uint16_t)((0x67a) + 2U));
    goto L_019f;
L_014d:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x67e)));
    es = b1_rd16(cs, (uint16_t)((0x67e) + 2U));
    goto L_019f;
L_0154:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x682)));
    es = b1_rd16(cs, (uint16_t)((0x682) + 2U));
    goto L_019f;
L_015b:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x686)));
    es = b1_rd16(cs, (uint16_t)((0x686) + 2U));
    goto L_019f;
L_0162:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x68a)));
    es = b1_rd16(cs, (uint16_t)((0x68a) + 2U));
    goto L_019f;
L_0169:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x68e)));
    es = b1_rd16(cs, (uint16_t)((0x68e) + 2U));
    goto L_019f;
L_0170:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x692)));
    es = b1_rd16(cs, (uint16_t)((0x692) + 2U));
    goto L_019f;
L_0177:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x696)));
    es = b1_rd16(cs, (uint16_t)((0x696) + 2U));
    goto L_019f;
L_017e:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69a)));
    es = b1_rd16(cs, (uint16_t)((0x69a) + 2U));
    goto L_019f;
L_0185:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69e)));
    es = b1_rd16(cs, (uint16_t)((0x69e) + 2U));
    goto L_019f;
L_018c:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a2)));
    es = b1_rd16(cs, (uint16_t)((0x6a2) + 2U));
    goto L_019f;
L_0193:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a6)));
    es = b1_rd16(cs, (uint16_t)((0x6a6) + 2U));
    goto L_019f;
L_019a:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6ae)));
    es = b1_rd16(cs, (uint16_t)((0x6ae) + 2U));
L_019f:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
L_01a7:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8006:01AB (phys 0x8020B..0x803D7, size=461B, 145 insns)
 * ============================================================================ */
uint16_t b1_8006_01ab(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8006U, es = 0x8006U, ss = 0x1130U, cs = 0x8006U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x14U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_01bc;
    goto L_0372;
L_01bc:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_01ef;
    case 1U: goto L_01fa;
    case 2U: goto L_0205;
    case 3U: goto L_0210;
    case 4U: goto L_0296;
    case 5U: goto L_02a1;
    case 6U: goto L_02d1;
    case 7U: goto L_02dc;
    case 8U: goto L_02e7;
    case 9U: goto L_02f7;
    case 10U: goto L_0301;
    case 11U: goto L_030b;
    case 12U: goto L_0315;
    case 13U: goto L_031f;
    case 14U: goto L_0329;
    case 15U: goto L_0333;
    case 16U: goto L_033d;
    case 17U: goto L_0347;
    case 18U: goto L_0351;
    case 19U: goto L_035b;
    case 20U: goto L_0365;
    default: break;
    }
L_01ef:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x662)));
    ds = b1_rd16(cs, (uint16_t)((0x662) + 2U));
    goto L_036d;
L_01fa:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x666)));
    ds = b1_rd16(cs, (uint16_t)((0x666) + 2U));
    goto L_036d;
L_0205:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x66a)));
    ds = b1_rd16(cs, (uint16_t)((0x66a) + 2U));
    goto L_036d;
L_0210:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x6ba)))); /* fild word ptr cs:[0x6ba] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_0240;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13C5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x6ba)))); /* fild word ptr cs:[0x6ba] */
    goto L_026e;
L_0240:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x6bc)))); /* fild word ptr cs:[0x6bc] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0274;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13C5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x6bc)))); /* fild word ptr cs:[0x6bc] */
L_026e:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
L_0274:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF7CBU, 0x002FU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x66e)));
    ds = b1_rd16(cs, (uint16_t)((0x66e) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    ax = b1_942d_0218(); /* 942D:0218 */
    goto L_0372;
L_0296:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6b6)));
    ds = b1_rd16(cs, (uint16_t)((0x6b6) + 2U));
    goto L_036d;
L_02a1:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x15U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6b2)));
    es = b1_rd16(cs, (uint16_t)((0x6b2) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = b1_8006_0416(); /* 8006:0416 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0372;
L_02d1:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x676)));
    ds = b1_rd16(cs, (uint16_t)((0x676) + 2U));
    goto L_036d;
L_02dc:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x67a)));
    ds = b1_rd16(cs, (uint16_t)((0x67a) + 2U));
    goto L_036d;
L_02e7:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = b1_8006_0393(); /* 8006:0393 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0372;
L_02f7:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x682)));
    ds = b1_rd16(cs, (uint16_t)((0x682) + 2U));
    goto L_036d;
L_0301:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x686)));
    ds = b1_rd16(cs, (uint16_t)((0x686) + 2U));
    goto L_036d;
L_030b:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x68a)));
    ds = b1_rd16(cs, (uint16_t)((0x68a) + 2U));
    goto L_036d;
L_0315:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x68e)));
    ds = b1_rd16(cs, (uint16_t)((0x68e) + 2U));
    goto L_036d;
L_031f:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x692)));
    ds = b1_rd16(cs, (uint16_t)((0x692) + 2U));
    goto L_036d;
L_0329:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x696)));
    ds = b1_rd16(cs, (uint16_t)((0x696) + 2U));
    goto L_036d;
L_0333:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69a)));
    ds = b1_rd16(cs, (uint16_t)((0x69a) + 2U));
    goto L_036d;
L_033d:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x69e)));
    ds = b1_rd16(cs, (uint16_t)((0x69e) + 2U));
    goto L_036d;
L_0347:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a2)));
    ds = b1_rd16(cs, (uint16_t)((0x6a2) + 2U));
    goto L_036d;
L_0351:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6a6)));
    ds = b1_rd16(cs, (uint16_t)((0x6a6) + 2U));
    goto L_036d;
L_035b:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6aa)));
    ds = b1_rd16(cs, (uint16_t)((0x6aa) + 2U));
    goto L_036d;
L_0365:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6ae)));
    ds = b1_rd16(cs, (uint16_t)((0x6ae) + 2U));
L_036d:;
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
L_0372:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8006:0378 (phys 0x803D8..0x803F2, size=27B, 13 insns)
 * ============================================================================ */
uint16_t b1_8006_0378(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8006U, es = 0x8006U, ss = 0x1130U, cs = 0x8006U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(0x662)));
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x664)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8006:0393 (phys 0x803F3..0x80475, size=131B, 51 insns)
 * ============================================================================ */
uint16_t b1_8006_0393(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8006U, es = 0x8006U, ss = 0x1130U, cs = 0x8006U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6CU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x67e)));
    ds = b1_rd16(cs, (uint16_t)((0x67e) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x692)));
    ds = b1_rd16(cs, (uint16_t)((0x692) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_0410;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x68);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_09da(); /* 828F:09DA */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(bp - 0x68);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0x6c), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x6a), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x67e)));
    ds = b1_rd16(cs, (uint16_t)((0x67e) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_03ec;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6c) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3e)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_03ec;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x1U));
    goto L_0400;
L_03ec:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x672)));
    ds = b1_rd16(cs, (uint16_t)((0x672) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0410;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6c) + 2U));
L_0400:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x40))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8006_0416(); /* 8006:0416 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0410:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8006:0416 (phys 0x80476..0x80592, size=285B, 104 insns)
 * ============================================================================ */
uint16_t b1_8006_0416(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8006U, es = 0x8006U, ss = 0x1130U, cs = 0x8006U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x74U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x6e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x692)));
    ds = b1_rd16(cs, (uint16_t)((0x692) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_09da(); /* 828F:09DA */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(bp - 0x6e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0x72), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x70), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x672)));
    ds = b1_rd16(cs, (uint16_t)((0x672) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    if ((cmp_a) != (cmp_b)) goto L_044f;
    goto L_052d;
L_044f:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x72)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x72) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3e)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_045d;
    goto L_052d;
L_045d:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x67e)));
    ds = b1_rd16(cs, (uint16_t)((0x67e) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_046c;
    goto L_052d;
L_046c:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x672)));
    ds = b1_rd16(cs, (uint16_t)((0x672) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x72)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x72) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3e))));
    ax = b1_8189_00be(); /* 8189:00BE */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x72)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x72) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x38)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_049f;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xe)));
    goto L_04a8;
L_049f:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa)));
L_04a8:;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    cmp_a = (uint16_t)((ax) | (dx)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_04eb;
    ax = b1_bcc9_12c3(); /* BCC9:12C3 */
L_04b7:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_04eb;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_04d1;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x12FU);
    if ((cmp_a) == (cmp_b)) goto L_04e5;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x130U);
    if ((cmp_a) == (cmp_b)) goto L_04e5;
L_04d1:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x672)));
    ds = b1_rd16(cs, (uint16_t)((0x672) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_bcc9_023c(); /* BCC9:023C */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_04e5:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) + (0x2U)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    goto L_04b7;
L_04eb:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x672)));
    ds = b1_rd16(cs, (uint16_t)((0x672) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x72)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x72) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3e))));
    ax = b1_bcc9_023c(); /* BCC9:023C */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x74);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8006_00d1(); /* 8006:00D1 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x674))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x672))));
    ax = (uint16_t)(0x2EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x74))));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_052d:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8006:0533 (phys 0x80593..0x8060B, size=121B, 45 insns)
 * ============================================================================ */
uint16_t b1_8006_0533(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8006U, es = 0x8006U, ss = 0x1130U, cs = 0x8006U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x1U));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6be)));
    ds = b1_rd16(cs, (uint16_t)((0x6be) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x662)));
    ds = b1_rd16(cs, (uint16_t)((0x662) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0597;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x692)));
    ds = b1_rd16(cs, (uint16_t)((0x692) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_058e;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_058e;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_adda_0c50(); /* ADDA:0C50 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_adda_0fd2(); /* ADDA:0FD2 */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8006_01ab(); /* 8006:01AB */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_058e:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x662)));
    ds = b1_rd16(cs, (uint16_t)((0x662) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
L_0597:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6be)));
    ds = b1_rd16(cs, (uint16_t)((0x6be) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8006:05AC (phys 0x8060C..0x8060F, size=4B, 4 insns)
 * ============================================================================ */
uint16_t b1_8006_05ac(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8006U, es = 0x8006U, ss = 0x1130U, cs = 0x8006U;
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
 * 8061:0000 (phys 0x80610..0x806C1, size=178B, 64 insns)
 * ============================================================================ */
uint16_t b1_8061_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8061U, es = 0x8061U, ss = 0x1130U, cs = 0x8061U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)((uint8_t)inb(dx)) & 0xFFU));
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6be)));
    ds = b1_rd16(cs, (uint16_t)((0x6be) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x662)));
    ds = b1_rd16(cs, (uint16_t)((0x662) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_009d;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x692)));
    ds = b1_rd16(cs, (uint16_t)((0x692) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0094;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0094;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_006b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x692)));
    ds = b1_rd16(cs, (uint16_t)((0x692) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
L_006b:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x692)));
    ds = b1_rd16(cs, (uint16_t)((0x692) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0094;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0094;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_adda_0f72(); /* ADDA:0F72 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x692)));
    ds = b1_rd16(cs, (uint16_t)((0x692) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_adda_0ce9(); /* ADDA:0CE9 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0094:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x662)));
    ds = b1_rd16(cs, (uint16_t)((0x662) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
L_009d:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x6be)));
    ds = b1_rd16(cs, (uint16_t)((0x6be) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8073:0000 (phys 0x80730..0x809A4, size=629B, 260 insns)
 * ============================================================================ */
uint16_t b1_8073_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8073U, es = 0x8073U, ss = 0x1130U, cs = 0x8073U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0521(); /* 8073:0521 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x742)))); /* fld qword ptr cs:[0x742] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x74a)))); /* fld qword ptr cs:[0x74a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x74a)))); /* fld qword ptr cs:[0x74a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x752)))); /* fld qword ptr cs:[0x752] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x22), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x22] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0521(); /* 8073:0521 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x75a)))); /* fld qword ptr cs:[0x75a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x74a)))); /* fld qword ptr cs:[0x74a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x752)))); /* fld qword ptr cs:[0x752] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x1a] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x762)))); /* fld qword ptr cs:[0x762] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x22), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x22] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0521(); /* 8073:0521 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x75a)))); /* fld qword ptr cs:[0x75a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x74a)))); /* fld qword ptr cs:[0x74a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x76a)))); /* fld qword ptr cs:[0x76a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x1a] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x752)))); /* fld qword ptr cs:[0x752] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x22), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x22] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0521(); /* 8073:0521 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x3U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x772)))); /* fld qword ptr cs:[0x772] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x77a)))); /* fld qword ptr cs:[0x77a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x752)))); /* fld qword ptr cs:[0x752] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x762)))); /* fld qword ptr cs:[0x762] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x22), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x22] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0521(); /* 8073:0521 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x4U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x782)))); /* fild word ptr cs:[0x782] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fld1  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fld1  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0521(); /* 8073:0521 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x5U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x784)))); /* fild word ptr cs:[0x784] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fld1  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fld1  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0521(); /* 8073:0521 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x6U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x786)))); /* fild word ptr cs:[0x786] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x788)))); /* fild word ptr cs:[0x788] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fld1  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0521(); /* 8073:0521 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x7U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x78a)))); /* fld qword ptr cs:[0x78a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x792)))); /* fld qword ptr cs:[0x792] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x74a)))); /* fld qword ptr cs:[0x74a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x762)))); /* fld qword ptr cs:[0x762] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x22), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x22] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0521(); /* 8073:0521 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x8U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x75a)))); /* fld qword ptr cs:[0x75a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x74a)))); /* fld qword ptr cs:[0x74a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x76a)))); /* fld qword ptr cs:[0x76a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x1a] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x752)))); /* fld qword ptr cs:[0x752] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x22), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x22] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x9U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0521(); /* 8073:0521 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x9U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x772)))); /* fld qword ptr cs:[0x772] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x77a)))); /* fld qword ptr cs:[0x77a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x752)))); /* fld qword ptr cs:[0x752] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x762)))); /* fld qword ptr cs:[0x762] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x22), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x22] */
    (void)b1_fpu_pop();
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8073:0275 (phys 0x809A5..0x80BBA, size=534B, 190 insns)
 * ============================================================================ */
uint16_t b1_8073_0275(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8073U, es = 0x8073U, ss = 0x1130U, cs = 0x8073U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x79a)));
    ds = b1_rd16(cs, (uint16_t)((0x79a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) != (cmp_b)) goto L_02a1;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_0296;
    b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)(0x8U));
    goto L_02a1;
L_0296:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_02a1;
    b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)(0x9U));
L_02a1:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_8073_0521(); /* 8073:0521 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_02b9;
    goto L_0485;
L_02b9:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xDU);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_02c4;
    goto L_0485;
L_02c4:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_02e9;
    case 1U: goto L_02f7;
    case 2U: goto L_0301;
    case 3U: goto L_030b;
    case 4U: goto L_0315;
    case 5U: goto L_031f;
    case 6U: goto L_0329;
    case 7U: goto L_0354;
    case 8U: goto L_036a;
    case 9U: goto L_0384;
    case 10U: goto L_038d;
    case 11U: goto L_03dd;
    case 12U: goto L_042c;
    case 13U: goto L_0445;
    default: break;
    }
L_02e9:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
L_02f2:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_0485;
L_02f7:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 2)))); /* fld qword ptr [di + 2] */
    goto L_047f;
L_0301:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xa)))); /* fld qword ptr [di + 0xa] */
    goto L_047f;
L_030b:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x12)))); /* fld qword ptr [di + 0x12] */
    goto L_047f;
L_0315:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x1a)))); /* fld qword ptr [di + 0x1a] */
    goto L_047f;
L_031f:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x22)))); /* fld qword ptr [di + 0x22] */
    goto L_047f;
L_0329:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x79a)));
    ds = b1_rd16(cs, (uint16_t)((0x79a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) == (cmp_b)) goto L_02f7;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xCU);
L_033d:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x79a)));
    ds = b1_rd16(cs, (uint16_t)((0x79a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 8)))); /* fld dword ptr [bp - 8] */
    goto L_047f;
L_0354:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x79a)));
    ds = b1_rd16(cs, (uint16_t)((0x79a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) == (cmp_b)) goto L_0301;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xAU);
    goto L_033d;
L_036a:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 2)))); /* fld qword ptr [di + 2] */
L_0371:;
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9CAU, 0x0083U, ax, dx); /* ext_fpu_trunc_to_int */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    goto L_02f2;
L_0384:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xa)))); /* fld qword ptr [di + 0xa] */
    goto L_0371;
L_038d:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) == (cmp_b)) goto L_0399;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((cmp_a) != (cmp_b)) goto L_03d4;
L_0399:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x15U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x79a)));
    ds = b1_rd16(cs, (uint16_t)((0x79a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x79a)));
    ds = b1_rd16(cs, (uint16_t)((0x79a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) != (cmp_b)) goto L_03c0;
    goto L_02f7;
L_03c0:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_03c9;
    goto L_02f7;
L_03c9:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
L_03ca:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 2)))); /* fld qword ptr [di + 2] */
    goto L_0472;
L_03d4:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x79a)));
    ds = b1_rd16(cs, (uint16_t)((0x79a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    goto L_03ca;
L_03dd:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) == (cmp_b)) goto L_03e9;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((cmp_a) != (cmp_b)) goto L_0423;
L_03e9:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x15U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x79a)));
    ds = b1_rd16(cs, (uint16_t)((0x79a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x79a)));
    ds = b1_rd16(cs, (uint16_t)((0x79a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) != (cmp_b)) goto L_0410;
    goto L_0301;
L_0410:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0419;
    goto L_0301;
L_0419:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
L_041a:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xa)))); /* fld qword ptr [di + 0xa] */
    goto L_0472;
L_0423:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x79a)));
    ds = b1_rd16(cs, (uint16_t)((0x79a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    goto L_041a;
L_042c:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x79a)));
    ds = b1_rd16(cs, (uint16_t)((0x79a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) != (cmp_b)) goto L_043b;
    goto L_02f7;
L_043b:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xCU);
    goto L_045c;
L_0445:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x79a)));
    ds = b1_rd16(cs, (uint16_t)((0x79a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) != (cmp_b)) goto L_0454;
    goto L_0301;
L_0454:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xAU);
L_045c:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x79a)));
    ds = b1_rd16(cs, (uint16_t)((0x79a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 8)))); /* fld dword ptr [bp - 8] */
L_0472:;
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_05ce(); /* CF28:05CE */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_047f:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
L_0485:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8073:048B (phys 0x80BBB..0x80C50, size=150B, 63 insns)
 * ============================================================================ */
uint16_t b1_8073_048b(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8073U, es = 0x8073U, ss = 0x1130U, cs = 0x8073U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_8073_0521(); /* 8073:0521 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_051b;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x5U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_051b;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_04c5;
    case 1U: goto L_04d2;
    case 2U: goto L_04e1;
    case 3U: goto L_04f0;
    case 4U: goto L_04ff;
    case 5U: goto L_050e;
    default: break;
    }
L_04c5:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_051b;
L_04d2:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    goto L_051b;
L_04e1:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    goto L_051b;
L_04f0:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    goto L_051b;
L_04ff:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x1a] */
    (void)b1_fpu_pop();
    goto L_051b;
L_050e:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x22), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x22] */
    (void)b1_fpu_pop();
L_051b:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8073:0521 (phys 0x80C51..0x80C86, size=54B, 22 insns)
 * ============================================================================ */
uint16_t b1_8073_0521(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8073U, es = 0x8073U, ss = 0x1130U, cs = 0x8073U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0551;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0xAU);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0551;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x7a2))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x79e)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x7a0)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    ax = (uint16_t)(0x1U);
    goto L_0553;
L_0551:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0553:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8073:0557 (phys 0x80C87..0x80E70, size=490B, 206 insns)
 * ============================================================================ */
uint16_t b1_8073_0557(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8073U, es = 0x8073U, ss = 0x1130U, cs = 0x8073U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x20U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) != (cmp_b)) goto L_0581;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0521(); /* 8073:0521 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x9U);
    goto L_059a;
L_0581:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0521(); /* 8073:0521 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
L_059a:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0521(); /* 8073:0521 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_05ac;
    goto L_064c;
L_05ac:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_060e;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x75a)))); /* fld qword ptr cs:[0x75a] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x74a)))); /* fld qword ptr cs:[0x74a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x76a)))); /* fld qword ptr cs:[0x76a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x1a] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x752)))); /* fld qword ptr cs:[0x752] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x22), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x22] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x772)))); /* fld qword ptr cs:[0x772] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x77a)))); /* fld qword ptr cs:[0x77a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x74a)))); /* fld qword ptr cs:[0x74a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x752)))); /* fld qword ptr cs:[0x752] */
    goto L_0737;
L_060e:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x75a)))); /* fld qword ptr cs:[0x75a] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x74a)))); /* fld qword ptr cs:[0x74a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x752)))); /* fld qword ptr cs:[0x752] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x22), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x22] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x7a4)))); /* fld qword ptr cs:[0x7a4] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x7ac)))); /* fld qword ptr cs:[0x7ac] */
    goto L_0723;
L_064c:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_069d;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x772)))); /* fld qword ptr cs:[0x772] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x77a)))); /* fld qword ptr cs:[0x77a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x74a)))); /* fld qword ptr cs:[0x74a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x76a)))); /* fld qword ptr cs:[0x76a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x1a] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x752)))); /* fld qword ptr cs:[0x752] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x22), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x22] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x772)))); /* fld qword ptr cs:[0x772] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x77a)))); /* fld qword ptr cs:[0x77a] */
    goto L_0723;
L_069d:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) != (cmp_b)) goto L_06b4;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fld1  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xc), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xc] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x10), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    goto L_06c9;
L_06b4:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a785_0b8f(); /* A785:0B8F */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_06c9:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xc)))); /* fld dword ptr [bp - 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0x7a4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd dword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x20] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xc)))); /* fld dword ptr [bp - 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0x7ac] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd dword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x18] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x20)))); /* fld qword ptr [bp - 0x20] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x18)))); /* fld qword ptr [bp - 0x18] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x752)))); /* fld qword ptr cs:[0x752] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x762)))); /* fld qword ptr cs:[0x762] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x22), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x22] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x20)))); /* fld qword ptr [bp - 0x20] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x18)))); /* fld qword ptr [bp - 0x18] */
L_0723:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x752)))); /* fld qword ptr cs:[0x752] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x762)))); /* fld qword ptr cs:[0x762] */
L_0737:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x22), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x22] */
    (void)b1_fpu_pop();
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 80EF:0000 (phys 0x80EF0..0x80F3D, size=78B, 28 insns)
 * ============================================================================ */
uint16_t b1_80ef_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x80EFU, es = 0x80EFU, ss = 0x1130U, cs = 0x80EFU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_80ef_01ec(); /* 80EF:01EC */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(0x222)));
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x224)));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(dx));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0xc), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)(0x0U));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 80EF:004E (phys 0x80F3E..0x81028, size=235B, 81 insns)
 * ============================================================================ */
uint16_t b1_80ef_004e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x80EFU, es = 0x80EFU, ss = 0x1130U, cs = 0x80EFU;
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
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_80ef_01ec(); /* 80EF:01EC */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_006e;
    goto L_0133;
L_006e:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x6U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0079;
    goto L_0133;
L_0079:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0090;
    case 1U: goto L_00a8;
    case 2U: goto L_00bb;
    case 3U: goto L_00d3;
    case 4U: goto L_00eb;
    case 5U: goto L_0103;
    case 6U: goto L_011b;
    default: break;
    }
L_0090:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    goto L_0131;
L_00a8:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    goto L_0133;
L_00bb:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 6)));
    goto L_0131;
L_00d3:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 8)));
    goto L_0131;
L_00eb:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xa)));
    goto L_0131;
L_0103:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xc)));
    goto L_0131;
L_011b:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xe)));
L_0131:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
L_0133:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 80EF:0139 (phys 0x81029..0x810DB, size=179B, 64 insns)
 * ============================================================================ */
uint16_t b1_80ef_0139(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x80EFU, es = 0x80EFU, ss = 0x1130U, cs = 0x80EFU;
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
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_80ef_01ec(); /* 80EF:01EC */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0159;
    goto L_01e6;
L_0159:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x6U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0164;
    goto L_01e6;
L_0164:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_017b;
    case 1U: goto L_0188;
    case 2U: goto L_01a2;
    case 3U: goto L_01b0;
    case 4U: goto L_01be;
    case 5U: goto L_01cc;
    case 6U: goto L_01da;
    default: break;
    }
L_017b:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
L_0184:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_01e6;
L_0188:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    goto L_0184;
L_01a2:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(ax));
    goto L_01e6;
L_01b0:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(ax));
    goto L_01e6;
L_01be:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(ax));
    goto L_01e6;
L_01cc:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0xc), (uint16_t)(ax));
    goto L_01e6;
L_01da:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)(ax));
L_01e6:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 80EF:01EC (phys 0x810DC..0x81110, size=53B, 23 insns)
 * ============================================================================ */
uint16_t b1_80ef_01ec(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x80EFU, es = 0x80EFU, ss = 0x1130U, cs = 0x80EFU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_021b;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x1U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_021b;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    ax = (uint16_t)(((uint16_t)(ax) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x226)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x228)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    ax = (uint16_t)(0x1U);
    goto L_021d;
L_021b:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_021d:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8112:0000 (phys 0x81120..0x81146, size=39B, 18 insns)
 * ============================================================================ */
uint16_t b1_8112_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8112U, es = 0x8112U, ss = 0x1130U, cs = 0x8112U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
L_000b:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0021;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_8112_0027(); /* 8112:0027 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_000b;
L_0021:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8112:0027 (phys 0x81147..0x8118D, size=71B, 26 insns)
 * ============================================================================ */
uint16_t b1_8112_0027(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8112U, es = 0x8112U, ss = 0x1130U, cs = 0x8112U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x396))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x392)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x394)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(dx));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
L_004c:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x6U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0068;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(0xFFFFU));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 6))) + (0x4U)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_004c;
L_0068:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8112:006E (phys 0x8118E..0x811C1, size=52B, 22 insns)
 * ============================================================================ */
uint16_t b1_8112_006e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8112U, es = 0x8112U, ss = 0x1130U, cs = 0x8112U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x398)));
    es = b1_rd16(cs, (uint16_t)((0x398) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_009e;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_009e;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8112_00a2(); /* 8112:00A2 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_009e:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8112:00A2 (phys 0x811C2..0x81217, size=86B, 38 insns)
 * ============================================================================ */
uint16_t b1_8112_00a2(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8112U, es = 0x8112U, ss = 0x1130U, cs = 0x8112U;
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
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_8112_0197(); /* 8112:0197 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_00f2;
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_00db;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_00e6;
    goto L_00f2;
L_00db:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    es = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    goto L_00f0;
L_00e6:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    es = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 2)));
L_00f0:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
L_00f2:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8112:00F8 (phys 0x81218..0x8124B, size=52B, 22 insns)
 * ============================================================================ */
uint16_t b1_8112_00f8(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8112U, es = 0x8112U, ss = 0x1130U, cs = 0x8112U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x398)));
    es = b1_rd16(cs, (uint16_t)((0x398) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0128;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0128;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8112_012c(); /* 8112:012C */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0128:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8112:012C (phys 0x8124C..0x812B6, size=107B, 46 insns)
 * ============================================================================ */
uint16_t b1_8112_012c(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8112U, es = 0x8112U, ss = 0x1130U, cs = 0x8112U;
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
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_8112_0197(); /* 8112:0197 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0191;
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0165;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0172;
    goto L_017e;
L_0165:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    es = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_017e;
L_0172:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    es = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(ax));
L_017e:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_8112_0229(); /* 8112:0229 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0191:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8112:0197 (phys 0x812B7..0x81348, size=146B, 58 insns)
 * ============================================================================ */
uint16_t b1_8112_0197(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8112U, es = 0x8112U, ss = 0x1130U, cs = 0x8112U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xB6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_01ed;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_01ed;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_01e9;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x6U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_01e9;
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x396))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x392)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x394)));
    cmp_a = (uint16_t)((ax) + (di)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = b1_call_far(0xF9A4U, 0x0000U, ax, dx); /* ext_memcpy_ds */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0220;
L_01e9:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_0223;
L_01ed:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_01e9;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xb6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_bada_0145(); /* BADA:0145 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_01e9;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    si = (uint16_t)(((uint16_t)(si) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((si) + (bp)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    es = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si - 0x84)));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(ax));
L_0220:;
    ax = (uint16_t)(0x1U);
L_0223:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8112:0229 (phys 0x81349..0x813E7, size=159B, 62 insns)
 * ============================================================================ */
uint16_t b1_8112_0229(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8112U, es = 0x8112U, ss = 0x1130U, cs = 0x8112U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xB6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_027f;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_027f;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_027b;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x6U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_027b;
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x396))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x392)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x394)));
    cmp_a = (uint16_t)((ax) + (di)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF9A4U, 0x0000U, ax, dx); /* ext_memcpy_ds */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_02bf;
L_027b:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_02c2;
L_027f:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_027b;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xb6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_bada_0145(); /* BADA:0145 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (bp)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 2)));
    b1_wr16(ds, (uint16_t)(di - 0x84), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xb6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_bada_0211(); /* BADA:0211 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_02bf:;
    ax = (uint16_t)(0x1U);
L_02c2:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8112:02C8 (phys 0x813E8..0x81424, size=61B, 26 insns)
 * ============================================================================ */
uint16_t b1_8112_02c8(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8112U, es = 0x8112U, ss = 0x1130U, cs = 0x8112U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x398)));
    es = b1_rd16(cs, (uint16_t)((0x398) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_02fc;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_02fc;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8112_0305(); /* 8112:0305 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
L_02fc:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8112:0305 (phys 0x81425..0x814B0, size=140B, 53 insns)
 * ============================================================================ */
uint16_t b1_8112_0305(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8112U, es = 0x8112U, ss = 0x1130U, cs = 0x8112U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x12) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(0x0U));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0383;
L_0320:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0362;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))); cmp_b = (uint16_t)(0x6U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0362;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_8112_0197(); /* 8112:0197 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    if ((cmp_a) != (cmp_b)) goto L_035d;
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(0x1U));
L_035d:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0xa))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(cmp_a));
    goto L_0320;
L_0362:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0376;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0xFFFFU));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x12) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    goto L_0388;
L_0376:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0xa))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(cmp_a));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x12) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_0388;
L_0383:;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0xFFFEU));
L_0388:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 814C:0000 (phys 0x814C0..0x81565, size=166B, 75 insns)
 * ============================================================================ */
uint16_t b1_814c_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x814CU, es = 0x814CU, ss = 0x1130U, cs = 0x814CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_814c_0394(); /* 814C:0394 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x1a] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x22), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x22] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x2a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x2a] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x3a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x3a] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x42), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x42] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x32), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x32] */
    (void)b1_fpu_pop();
    b1_wr16(ds, (uint16_t)(di + 0x4a), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x4c), (uint16_t)(0x0U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x4e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x4e] */
    (void)b1_fpu_pop();
    b1_wr16(ds, (uint16_t)(di + 0x56), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x58), (uint16_t)(0x0U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x5a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x5a] */
    (void)b1_fpu_pop();
    b1_wr16(ds, (uint16_t)(di + 0x62), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x64), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x66), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x68), (uint16_t)(0x0U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x6a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x6a] */
    (void)b1_fpu_pop();
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 814C:00A6 (phys 0x81566..0x816B5, size=336B, 113 insns)
 * ============================================================================ */
uint16_t b1_814c_00a6(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x814CU, es = 0x814CU, ss = 0x1130U, cs = 0x814CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_814c_0394(); /* 814C:0394 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_00c6;
    goto L_01f0;
L_00c6:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x14U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_00d1;
    goto L_01f0;
L_00d1:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0104;
    case 1U: goto L_0112;
    case 2U: goto L_011c;
    case 3U: goto L_0126;
    case 4U: goto L_0130;
    case 5U: goto L_013a;
    case 6U: goto L_0144;
    case 7U: goto L_014e;
    case 8U: goto L_0158;
    case 9U: goto L_0162;
    case 10U: goto L_016b;
    case 11U: goto L_0177;
    case 12U: goto L_0183;
    case 13U: goto L_018c;
    case 14U: goto L_0199;
    case 15U: goto L_01a6;
    case 16U: goto L_01af;
    case 17U: goto L_01bc;
    case 18U: goto L_01c9;
    case 19U: goto L_01d6;
    case 20U: goto L_01e3;
    default: break;
    }
L_0104:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
L_010d:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_01f0;
L_0112:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 2)))); /* fld qword ptr [di + 2] */
    goto L_01ea;
L_011c:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xa)))); /* fld qword ptr [di + 0xa] */
    goto L_01ea;
L_0126:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x12)))); /* fld qword ptr [di + 0x12] */
    goto L_01ea;
L_0130:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x1a)))); /* fld qword ptr [di + 0x1a] */
    goto L_01ea;
L_013a:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x22)))); /* fld qword ptr [di + 0x22] */
    goto L_01ea;
L_0144:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x2a)))); /* fld qword ptr [di + 0x2a] */
    goto L_01ea;
L_014e:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x3a)))); /* fld qword ptr [di + 0x3a] */
    goto L_01ea;
L_0158:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x42)))); /* fld qword ptr [di + 0x42] */
    goto L_01ea;
L_0162:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x32)))); /* fld qword ptr [di + 0x32] */
    goto L_01ea;
L_016b:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x4a)));
    goto L_010d;
L_0177:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x4c)));
    goto L_010d;
L_0183:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x4e)))); /* fld qword ptr [di + 0x4e] */
    goto L_01ea;
L_018c:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x56)));
    goto L_010d;
L_0199:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x58)));
    goto L_010d;
L_01a6:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x5a)))); /* fld qword ptr [di + 0x5a] */
    goto L_01ea;
L_01af:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x62)));
    goto L_010d;
L_01bc:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x64)));
    goto L_010d;
L_01c9:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x66)));
    goto L_010d;
L_01d6:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x68)));
    goto L_010d;
L_01e3:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x6a)))); /* fld qword ptr [di + 0x6a] */
L_01ea:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
L_01f0:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 814C:01F6 (phys 0x816B6..0x81853, size=414B, 154 insns)
 * ============================================================================ */
uint16_t b1_814c_01f6(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x814CU, es = 0x814CU, ss = 0x1130U, cs = 0x814CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_814c_0394(); /* 814C:0394 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0216;
    goto L_038e;
L_0216:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x14U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0221;
    goto L_038e;
L_0221:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0254;
    case 1U: goto L_0262;
    case 2U: goto L_0272;
    case 3U: goto L_0282;
    case 4U: goto L_0292;
    case 5U: goto L_02a2;
    case 6U: goto L_02b2;
    case 7U: goto L_02c2;
    case 8U: goto L_02d2;
    case 9U: goto L_02e2;
    case 10U: goto L_02f2;
    case 11U: goto L_0301;
    case 12U: goto L_030f;
    case 13U: goto L_031e;
    case 14U: goto L_032c;
    case 15U: goto L_033a;
    case 16U: goto L_0349;
    case 17U: goto L_0357;
    case 18U: goto L_0365;
    case 19U: goto L_0373;
    case 20U: goto L_0381;
    default: break;
    }
L_0254:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_038e;
L_0262:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    goto L_038e;
L_0272:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    goto L_038e;
L_0282:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    goto L_038e;
L_0292:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x1a] */
    (void)b1_fpu_pop();
    goto L_038e;
L_02a2:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x22), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x22] */
    (void)b1_fpu_pop();
    goto L_038e;
L_02b2:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x2a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x2a] */
    (void)b1_fpu_pop();
    goto L_038e;
L_02c2:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x3a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x3a] */
    (void)b1_fpu_pop();
    goto L_038e;
L_02d2:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x42), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x42] */
    (void)b1_fpu_pop();
    goto L_038e;
L_02e2:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x32), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x32] */
    (void)b1_fpu_pop();
    goto L_038e;
L_02f2:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x4a), (uint16_t)(ax));
    goto L_038e;
L_0301:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x4c), (uint16_t)(ax));
    goto L_038e;
L_030f:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x4e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x4e] */
    (void)b1_fpu_pop();
    goto L_038e;
L_031e:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x56), (uint16_t)(ax));
    goto L_038e;
L_032c:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x58), (uint16_t)(ax));
    goto L_038e;
L_033a:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x5a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x5a] */
    (void)b1_fpu_pop();
    goto L_038e;
L_0349:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x62), (uint16_t)(ax));
    goto L_038e;
L_0357:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x64), (uint16_t)(ax));
    goto L_038e;
L_0365:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x66), (uint16_t)(ax));
    goto L_038e;
L_0373:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x68), (uint16_t)(ax));
    goto L_038e;
L_0381:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x6a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x6a] */
    (void)b1_fpu_pop();
L_038e:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 814C:0394 (phys 0x81854..0x81889, size=54B, 22 insns)
 * ============================================================================ */
uint16_t b1_814c_0394(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x814CU, es = 0x814CU, ss = 0x1130U, cs = 0x814CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_03c4;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x1U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_03c4;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x3ce))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x3ca)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x3cc)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    ax = (uint16_t)(0x1U);
    goto L_03c6;
L_03c4:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_03c6:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8189:0000 (phys 0x81890..0x81898, size=9B, 8 insns)
 * ============================================================================ */
uint16_t b1_8189_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8189U, es = 0x8189U, ss = 0x1130U, cs = 0x8189U;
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
 * 8189:0009 (phys 0x81899..0x81944, size=172B, 60 insns)
 * ============================================================================ */
uint16_t b1_8189_0009(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8189U, es = 0x8189U, ss = 0x1130U, cs = 0x8189U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_8189_00be(); /* 8189:00BE */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0029;
    goto L_00af;
L_0029:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_00af;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_004c;
    case 1U: goto L_0057;
    case 2U: goto L_0063;
    case 3U: goto L_0076;
    case 4U: goto L_00af;
    case 5U: goto L_0081;
    case 6U: goto L_008c;
    case 7U: goto L_0098;
    case 8U: goto L_00a3;
    default: break;
    }
L_004c:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    goto L_00ad;
L_0057:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 2)));
    goto L_00ad;
L_0063:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 6)));
L_006c:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    goto L_00af;
L_0076:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa)));
    goto L_006c;
L_0081:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x10)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x12)));
    goto L_006c;
L_008c:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x14)));
    goto L_00ad;
L_0098:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x16)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18)));
    goto L_006c;
L_00a3:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x1a)));
L_00ad:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
L_00af:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 8189:00B5 (phys 0x81945..0x8194D, size=9B, 8 insns)
 * ============================================================================ */
uint16_t b1_8189_00b5(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8189U, es = 0x8189U, ss = 0x1130U, cs = 0x8189U;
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
 * 8189:00BE (phys 0x8194E..0x81983, size=54B, 23 insns)
 * ============================================================================ */
uint16_t b1_8189_00be(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x8189U, es = 0x8189U, ss = 0x1130U, cs = 0x8189U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp + 0xa))) - (0x12CU)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_00ee;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x25U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_00ee;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xf4))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (0x2B8U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(cs);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    ax = (uint16_t)(0x1U);
    goto L_00f0;
L_00ee:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_00f0:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 81F6:0000 (phys 0x81F60..0x81FB0, size=81B, 31 insns)
 * ============================================================================ */
uint16_t b1_81f6_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x81F6U, es = 0x81F6U, ss = 0x1130U, cs = 0x81F6U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x13DU));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x31e))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x31a)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x31c)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
L_002a:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x10U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_004b;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 8))) + (0xAU)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_002a;
L_004b:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 81F6:0051 (phys 0x81FB1..0x81FD7, size=39B, 18 insns)
 * ============================================================================ */
uint16_t b1_81f6_0051(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x81F6U, es = 0x81F6U, ss = 0x1130U, cs = 0x81F6U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
L_005c:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0072;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_81f6_0000(); /* 81F6:0000 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_005c;
L_0072:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 81F6:0078 (phys 0x81FD8..0x8200B, size=52B, 22 insns)
 * ============================================================================ */
uint16_t b1_81f6_0078(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x81F6U, es = 0x81F6U, ss = 0x1130U, cs = 0x81F6U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x320)));
    es = b1_rd16(cs, (uint16_t)((0x320) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_00a8;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_00a8;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_81f6_00ac(); /* 81F6:00AC */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_00a8:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 81F6:00AC (phys 0x8200C..0x8206D, size=98B, 41 insns)
 * ============================================================================ */
uint16_t b1_81f6_00ac(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x81F6U, es = 0x81F6U, ss = 0x1130U, cs = 0x81F6U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xEU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_81f6_01b2(); /* 81F6:01B2 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0108;
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_0108;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_00ee;
    case 1U: goto L_00fb;
    case 2U: goto L_00fb;
    default: break;
    }
L_00ee:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_0108;
L_00fb:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 2)))); /* fld qword ptr [di + 2] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
L_0108:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 81F6:010E (phys 0x8206E..0x820A1, size=52B, 22 insns)
 * ============================================================================ */
uint16_t b1_81f6_010e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x81F6U, es = 0x81F6U, ss = 0x1130U, cs = 0x81F6U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x320)));
    es = b1_rd16(cs, (uint16_t)((0x320) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_013e;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_013e;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_81f6_0142(); /* 81F6:0142 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_013e:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 81F6:0142 (phys 0x820A2..0x82111, size=112B, 47 insns)
 * ============================================================================ */
uint16_t b1_81f6_0142(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x81F6U, es = 0x81F6U, ss = 0x1130U, cs = 0x81F6U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xEU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_81f6_01b2(); /* 81F6:01B2 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_01ac;
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_0199;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0184;
    case 1U: goto L_018c;
    case 2U: goto L_018c;
    default: break;
    }
L_0184:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fild word ptr [di] */
    goto L_0192;
L_018c:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
L_0192:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
L_0199:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_81f6_0252(); /* 81F6:0252 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_01ac:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 81F6:01B2 (phys 0x82112..0x821B1, size=160B, 61 insns)
 * ============================================================================ */
uint16_t b1_81f6_01b2(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x81F6U, es = 0x81F6U, ss = 0x1130U, cs = 0x81F6U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xB6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp + 0xc))) - (0x13DU)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp + 0xc), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0200;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0200;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_01fc;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x10U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_01fc;
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x324))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x31e))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x31a)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x31c)));
    cmp_a = (uint16_t)((ax) + (di)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_0239;
L_01fc:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_024c;
L_0200:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_01fc;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xb6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_bada_0145(); /* BADA:0145 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    si = (uint16_t)(((uint16_t)(si) << ((0x1U) & 15U)));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(si + 0x326)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x324))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    ax = (uint16_t)(bp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    cmp_a = (uint16_t)((ax) + (di)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) - (0x78U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0239:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = b1_call_far(0xF9A4U, 0x0000U, ax, dx); /* ext_memcpy_ds */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
L_024c:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 81F6:0252 (phys 0x821B2..0x82278, size=199B, 75 insns)
 * ============================================================================ */
uint16_t b1_81f6_0252(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x81F6U, es = 0x81F6U, ss = 0x1130U, cs = 0x81F6U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xB6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp + 0xc))) - (0x13DU)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp + 0xc), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_02b5;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_02b5;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0275;
    goto L_0313;
L_0275:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x10U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_027e;
    goto L_0313;
L_027e:;
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x324))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x31e))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x31a)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x31c)));
    cmp_a = (uint16_t)((ax) + (di)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF9A4U, 0x0000U, ax, dx); /* ext_memcpy_ds */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_02b0:;
    ax = (uint16_t)(0x1U);
    goto L_0313;
L_02b5:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0311;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xb6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_bada_0145(); /* BADA:0145 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    si = (uint16_t)(((uint16_t)(si) << ((0x1U) & 15U)));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(si + 0x326)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x324))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    ax = (uint16_t)(bp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    cmp_a = (uint16_t)((ax) + (di)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) - (0x78U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF9A4U, 0x0000U, ax, dx); /* ext_memcpy_ds */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xb6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_bada_0211(); /* BADA:0211 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_02b0;
L_0311:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0313:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 822B:0000 (phys 0x822B0..0x8231F, size=112B, 44 insns)
 * ============================================================================ */
uint16_t b1_822b_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x822BU, es = 0x822BU, ss = 0x1130U, cs = 0x822BU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x151U));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x12CU));
L_0012:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_006a;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_822b_02a5(); /* 822B:02A5 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(0x1U));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(0x0U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)(0xFFFFU));
    b1_wr16(ds, (uint16_t)(di + 0x1c), (uint16_t)(0xFFFFU));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x1e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x1e] */
    (void)b1_fpu_pop();
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 6))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(cmp_a));
    goto L_0012;
L_006a:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 822B:0070 (phys 0x82320..0x823E3, size=196B, 69 insns)
 * ============================================================================ */
uint16_t b1_822b_0070(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x822BU, es = 0x822BU, ss = 0x1130U, cs = 0x822BU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_822b_02a5(); /* 822B:02A5 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0090;
    goto L_012e;
L_0090:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xAU);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_009b;
    goto L_012e;
L_009b:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_00ba;
    case 1U: goto L_00c7;
    case 2U: goto L_00d3;
    case 3U: goto L_00df;
    case 4U: goto L_00eb;
    case 5U: goto L_00f7;
    case 6U: goto L_0100;
    case 7U: goto L_0109;
    case 8U: goto L_0115;
    case 9U: goto L_0121;
    case 10U: goto L_0100;
    default: break;
    }
L_00ba:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
L_00c3:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_012e;
L_00c7:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 2)));
    goto L_00c3;
L_00d3:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 4)));
    goto L_00c3;
L_00df:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 6)));
    goto L_00c3;
L_00eb:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 8)));
    goto L_00c3;
L_00f7:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xa)))); /* fld qword ptr [di + 0xa] */
    goto L_0128;
L_0100:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x12)))); /* fld qword ptr [di + 0x12] */
    goto L_0128;
L_0109:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x1a)));
    goto L_00c3;
L_0115:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x1c)));
    goto L_00c3;
L_0121:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x1e)))); /* fld qword ptr [di + 0x1e] */
L_0128:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
L_012e:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 822B:0134 (phys 0x823E4..0x82554, size=369B, 127 insns)
 * ============================================================================ */
uint16_t b1_822b_0134(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x822BU, es = 0x822BU, ss = 0x1130U, cs = 0x822BU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x14U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_822b_02a5(); /* 822B:02A5 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0154;
    goto L_029f;
L_0154:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xAU);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_015f;
    goto L_029f;
L_015f:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_017e;
    case 1U: goto L_018c;
    case 2U: goto L_019b;
    case 3U: goto L_01aa;
    case 4U: goto L_01b9;
    case 5U: goto L_0200;
    case 6U: goto L_0292;
    case 7U: goto L_029f;
    case 8U: goto L_029f;
    case 9U: goto L_029f;
    case 10U: goto L_0292;
    default: break;
    }
L_017e:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_029f;
L_018c:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(ax));
    goto L_029f;
L_019b:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(ax));
    goto L_029f;
L_01aa:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(ax));
    goto L_029f;
L_01b9:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_01e3;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(0x1U));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(0x9U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_822b_0365(); /* 822B:0365 */
L_01dd:;
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_029f;
L_01e3:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_01f1;
    goto L_029f;
L_01f1:;
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_822b_03e1(); /* 822B:03E1 */
    goto L_01dd;
L_0200:;
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_822b_045d(); /* 822B:045D */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x13DU);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0264;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x14CU);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_0264;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x632)));
    ds = b1_rd16(cs, (uint16_t)((0x632) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_81f6_01b2(); /* 81F6:01B2 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x12) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x1e)))); /* fld qword ptr [di + 0x1e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr es:[si + 2] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x12] */
    (void)b1_fpu_pop();
L_0264:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x636)));
    es = b1_rd16(cs, (uint16_t)((0x636) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_029f;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x10)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_029f;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_bcc9_0131(); /* BCC9:0131 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_029f;
L_0292:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x12] */
    (void)b1_fpu_pop();
L_029f:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 822B:02A5 (phys 0x82555..0x8258F, size=59B, 23 insns)
 * ============================================================================ */
uint16_t b1_822b_02a5(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x822BU, es = 0x822BU, ss = 0x1130U, cs = 0x822BU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp + 0xa))) - (0x12CU)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_02da;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x25U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_02da;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x63e))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x63a)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x63c)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    ax = (uint16_t)(0x1U);
    goto L_02dc;
L_02da:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_02dc:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 822B:02E0 (phys 0x82590..0x82614, size=133B, 49 insns)
 * ============================================================================ */
uint16_t b1_822b_02e0(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x822BU, es = 0x822BU, ss = 0x1130U, cs = 0x822BU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x151U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x0U));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x4U);
    if ((cmp_a) != (cmp_b)) goto L_0357;
L_0300:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0336;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0336;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_822b_02a5(); /* 822B:02A5 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    if ((cmp_a) != (cmp_b)) goto L_0331;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x1U));
L_0331:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 6))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(cmp_a));
    goto L_0300;
L_0336:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_034a;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x12CU));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0xFFFFU));
    goto L_035c;
L_034a:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 6))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(cmp_a));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_035c;
L_0357:;
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0xFFFEU));
L_035c:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 822B:0365 (phys 0x82615..0x82690, size=124B, 51 insns)
 * ============================================================================ */
uint16_t b1_822b_0365(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x822BU, es = 0x822BU, ss = 0x1130U, cs = 0x822BU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xEU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_822b_02a5(); /* 822B:02A5 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_822b_0134(); /* 822B:0134 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_8189_00be(); /* 8189:00BE */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x10)));
    cmp_a = (uint16_t)((ax) | (b1_rd16(ds, (uint16_t)(di + 0x12)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_03db;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x10)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x12)));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(dx));
L_03c2:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_03db;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_822b_0365(); /* 822B:0365 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0xe))) + (0x2U)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(cmp_a));
    goto L_03c2;
L_03db:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 822B:03E1 (phys 0x82691..0x8270C, size=124B, 51 insns)
 * ============================================================================ */
uint16_t b1_822b_03e1(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x822BU, es = 0x822BU, ss = 0x1130U, cs = 0x822BU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xEU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_822b_02a5(); /* 822B:02A5 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    cmp_a = (uint16_t)((ax) - 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_822b_0134(); /* 822B:0134 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_8189_00be(); /* 8189:00BE */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x10)));
    cmp_a = (uint16_t)((ax) | (b1_rd16(ds, (uint16_t)(di + 0x12)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0457;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x10)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x12)));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(dx));
L_043e:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_0457;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_822b_03e1(); /* 822B:03E1 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0xe))) + (0x2U)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(cmp_a));
    goto L_043e;
L_0457:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 822B:045D (phys 0x8270D..0x82828, size=284B, 78 insns)
 * ============================================================================ */
uint16_t b1_822b_045d(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x822BU, es = 0x822BU, ss = 0x1130U, cs = 0x822BU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((ax) - (0x12CU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x23U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0471;
    goto L_0568;
L_0471:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_04c2;
    case 1U: goto L_04c2;
    case 2U: goto L_0568;
    case 3U: goto L_0500;
    case 4U: goto L_0500;
    case 5U: goto L_0500;
    case 6U: goto L_0500;
    case 7U: goto L_0500;
    case 8U: goto L_0568;
    case 9U: goto L_0500;
    case 10U: goto L_0568;
    case 11U: goto L_0568;
    case 12U: goto L_051a;
    case 13U: goto L_051a;
    case 14U: goto L_04e3;
    case 15U: goto L_04e3;
    case 16U: goto L_051a;
    case 17U: goto L_04c2;
    case 18U: goto L_0568;
    case 19U: goto L_0500;
    case 20U: goto L_0500;
    case 21U: goto L_0537;
    case 22U: goto L_0500;
    case 23U: goto L_0500;
    case 24U: goto L_0500;
    case 25U: goto L_04c2;
    case 26U: goto L_04c2;
    case 27U: goto L_04c2;
    case 28U: goto L_04c2;
    case 29U: goto L_0568;
    case 30U: goto L_0568;
    case 31U: goto L_0568;
    case 32U: goto L_04c2;
    case 33U: goto L_0568;
    case 34U: goto L_0551;
    case 35U: goto L_0551;
    default: break;
    }
L_04c2:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x632)));
    ds = b1_rd16(cs, (uint16_t)((0x632) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
L_04c9:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xa)))); /* fld qword ptr [di + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0444(); /* CF28:0444 */
L_04da:;
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    goto L_056f;
L_04e3:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x16U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x632)));
    ds = b1_rd16(cs, (uint16_t)((0x632) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    goto L_04c9;
L_0500:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x632)));
    ds = b1_rd16(cs, (uint16_t)((0x632) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
L_0507:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xa)))); /* fld qword ptr [di + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_05ce(); /* CF28:05CE */
    goto L_04da;
L_051a:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x16U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x632)));
    ds = b1_rd16(cs, (uint16_t)((0x632) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    goto L_0507;
L_0537:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x632)));
    ds = b1_rd16(cs, (uint16_t)((0x632) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xa)))); /* fld qword ptr [di + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_037e(); /* CF28:037E */
    goto L_04da;
L_0551:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xa)))); /* fld qword ptr [di + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_822b_0579(); /* 822B:0579 */
    goto L_04da;
L_0568:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xa)))); /* fld qword ptr [di + 0xa] */
L_056f:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x1e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x1e] */
    (void)b1_fpu_pop();
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 822B:0579 (phys 0x82829..0x828E0, size=184B, 57 insns)
 * ============================================================================ */
uint16_t b1_822b_0579(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x822BU, es = 0x822BU, ss = 0x1130U, cs = 0x822BU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x14U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x632)));
    ds = b1_rd16(cs, (uint16_t)((0x632) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) - (0x13DU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFU);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_05a7;
    goto L_0627;
L_05a7:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_05d0;
    case 1U: goto L_061f;
    case 2U: goto L_05ea;
    case 3U: goto L_05ea;
    case 4U: goto L_0608;
    case 5U: goto L_05ea;
    case 6U: goto L_05ea;
    case 7U: goto L_05ea;
    case 8U: goto L_05d0;
    case 9U: goto L_05d0;
    case 10U: goto L_05d0;
    case 11U: goto L_05d0;
    case 12U: goto L_061f;
    case 13U: goto L_061f;
    case 14U: goto L_061f;
    case 15U: goto L_05d0;
    default: break;
    }
L_05d0:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x632)));
    ds = b1_rd16(cs, (uint16_t)((0x632) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0444(); /* CF28:0444 */
L_05e5:;
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0623;
L_05ea:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))); cmp_b = (uint16_t)(0x14EU);
    if ((cmp_a) != (cmp_b)) goto L_0608;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x632)));
    ds = b1_rd16(cs, (uint16_t)((0x632) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_05ce(); /* CF28:05CE */
    goto L_05e5;
L_0608:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x632)));
    ds = b1_rd16(cs, (uint16_t)((0x632) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_037e(); /* CF28:037E */
    goto L_05e5;
L_061f:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
L_0623:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0xa] */
    (void)b1_fpu_pop();
L_0627:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0xa)))); /* fld qword ptr [bp - 0xa] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 828F:0000 (phys 0x828F0..0x829D7, size=232B, 91 insns)
 * ============================================================================ */
uint16_t b1_828f_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x828FU, es = 0x828FU, ss = 0x1130U, cs = 0x828FU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x68U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x66);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_828f_00e8(); /* 828F:00E8 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x68), (uint16_t)(0x0U));
L_001d:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x68))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0044;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x68)));
    b1_wr16(ss, (uint16_t)(bp - 0x66), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x68)));
    b1_wr16(ss, (uint16_t)(bp - 0x24), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x66);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x68))));
    ax = b1_828f_0b9c(); /* 828F:0B9C */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x68))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x68), (uint16_t)(cmp_a));
    goto L_001d;
L_0044:;
    b1_wr16(ss, (uint16_t)(bp - 0x66), (uint16_t)(0x3E7U));
    b1_wr16(ss, (uint16_t)(bp - 0x24), (uint16_t)(0x3E7U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x66);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3E7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_828f_0b9c(); /* 828F:0B9C */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1122)));
    ds = b1_rd16(cs, (uint16_t)((0x1122) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x112a)))); /* fld qword ptr cs:[0x112a] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1126)));
    ds = b1_rd16(cs, (uint16_t)((0x1126) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1136)))); /* fld qword ptr cs:[0x1136] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1132)));
    ds = b1_rd16(cs, (uint16_t)((0x1132) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x113e)));
    ds = b1_rd16(cs, (uint16_t)((0x113e) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1142)));
    ds = b1_rd16(cs, (uint16_t)((0x1142) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x114a)))); /* fld qword ptr cs:[0x114a] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1146)));
    ds = b1_rd16(cs, (uint16_t)((0x1146) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1156)))); /* fld qword ptr cs:[0x1156] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1152)));
    ds = b1_rd16(cs, (uint16_t)((0x1152) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1162)))); /* fld qword ptr cs:[0x1162] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x115e)));
    ds = b1_rd16(cs, (uint16_t)((0x115e) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x114a)))); /* fld qword ptr cs:[0x114a] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x116a)));
    ds = b1_rd16(cs, (uint16_t)((0x116a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x114a)))); /* fld qword ptr cs:[0x114a] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x116e)));
    ds = b1_rd16(cs, (uint16_t)((0x116e) + 2U));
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
 * 828F:00E8 (phys 0x829D8..0x82ADD, size=262B, 90 insns)
 * ============================================================================ */
uint16_t b1_828f_00e8(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x828FU, es = 0x828FU, ss = 0x1130U, cs = 0x828FU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(0x1U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 6), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 6] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1172)))); /* fld qword ptr cs:[0x1172] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0xa), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(0x1FFU));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x117a)))); /* fld qword ptr cs:[0x117a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x12), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1182)))); /* fld qword ptr cs:[0x1182] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x16), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x16] */
    (void)b1_fpu_pop();
    b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)(0x0U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1156)))); /* fld qword ptr cs:[0x1156] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x1c), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x1c] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x114a)))); /* fld qword ptr cs:[0x114a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x20), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x20] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1162)))); /* fld qword ptr cs:[0x1162] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x24), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x24] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x114a)))); /* fld qword ptr cs:[0x114a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x28), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x28] */
    (void)b1_fpu_pop();
    b1_wr16(ds, (uint16_t)(di + 0x2c), (uint16_t)(0x0U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1156)))); /* fld qword ptr cs:[0x1156] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x2e), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x2e] */
    (void)b1_fpu_pop();
    b1_wr16(ds, (uint16_t)(di + 0x32), (uint16_t)(0x1U));
    b1_wr16(ds, (uint16_t)(di + 0x34), (uint16_t)(0x1U));
    b1_wr16(ds, (uint16_t)(di + 0x36), (uint16_t)(0x3U));
    b1_wr16(ds, (uint16_t)(di + 0x38), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x3a), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x3c), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x3e), (uint16_t)(0xFFFFU));
    b1_wr16(ds, (uint16_t)(di + 0x40), (uint16_t)(0x0U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ds, (uint16_t)(di + 0x42), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0x44), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x46), (uint16_t)(0x1U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x48), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x48] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1172)))); /* fld qword ptr cs:[0x1172] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x4c), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x4c] */
    (void)b1_fpu_pop();
    b1_wr16(ds, (uint16_t)(di + 0x50), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x52), (uint16_t)(0x1FFU));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x117a)))); /* fld qword ptr cs:[0x117a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x54), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x54] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1182)))); /* fld qword ptr cs:[0x1182] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x58), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x58] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x114a)))); /* fld qword ptr cs:[0x114a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x5c), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x5c] */
    (void)b1_fpu_pop();
    b1_wr16(ds, (uint16_t)(di + 0x60), (uint16_t)(0x1U));
    b1_wr16(ds, (uint16_t)(di + 0x62), (uint16_t)(0x3U));
    b1_wr16(ds, (uint16_t)(di + 0x64), (uint16_t)(0x0U));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 828F:01EE (phys 0x82ADE..0x82E4F, size=882B, 281 insns)
 * ============================================================================ */
uint16_t b1_828f_01ee(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x828FU, es = 0x828FU, ss = 0x1130U, cs = 0x828FU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6AU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x66);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_828f_09da(); /* 828F:09DA */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_020e;
    goto L_055a;
L_020e:;
    ax = (uint16_t)(bp - 0x66);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0x6a), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x68), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2FU);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0224;
    goto L_055a;
L_0224:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_028d;
    case 1U: goto L_02b3;
    case 2U: goto L_02bd;
    case 3U: goto L_02c7;
    case 4U: goto L_02d3;
    case 5U: goto L_02df;
    case 6U: goto L_02e9;
    case 7U: goto L_02f3;
    case 8U: goto L_02ff;
    case 9U: goto L_0309;
    case 10U: goto L_0313;
    case 11U: goto L_031d;
    case 12U: goto L_0327;
    case 13U: goto L_0334;
    case 14U: goto L_033e;
    case 15U: goto L_034b;
    case 16U: goto L_0365;
    case 17U: goto L_0372;
    case 18U: goto L_037f;
    case 19U: goto L_038c;
    case 20U: goto L_0399;
    case 21U: goto L_0358;
    case 22U: goto L_03a6;
    case 23U: goto L_03c0;
    case 24U: goto L_03cd;
    case 25U: goto L_03d7;
    case 26U: goto L_03e1;
    case 27U: goto L_03ee;
    case 28U: goto L_03fb;
    case 29U: goto L_0405;
    case 30U: goto L_040f;
    case 31U: goto L_0419;
    case 32U: goto L_0426;
    case 33U: goto L_0433;
    case 34U: goto L_029b;
    case 35U: goto L_02a7;
    case 36U: goto L_03b3;
    case 37U: goto L_0440;
    case 38U: goto L_0457;
    case 39U: goto L_047b;
    case 40U: goto L_049c;
    case 41U: goto L_04bd;
    case 42U: goto L_04df;
    case 43U: goto L_0463;
    case 44U: goto L_046f;
    case 45U: goto L_0501;
    case 46U: goto L_0523;
    case 47U: goto L_0536;
    default: break;
    }
L_028d:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
L_0296:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_055a;
L_029b:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 2)));
    goto L_0296;
L_02a7:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 4)));
    goto L_0296;
L_02b3:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 6)))); /* fld dword ptr [di + 6] */
    goto L_0554;
L_02bd:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0xa)))); /* fld dword ptr [di + 0xa] */
    goto L_0554;
L_02c7:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xe)));
    goto L_0296;
L_02d3:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x10)));
    goto L_0296;
L_02df:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x12)))); /* fld dword ptr [di + 0x12] */
    goto L_0554;
L_02e9:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x16)))); /* fld dword ptr [di + 0x16] */
    goto L_0554;
L_02f3:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x1a)));
    goto L_0296;
L_02ff:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x1c)))); /* fld dword ptr [di + 0x1c] */
    goto L_0554;
L_0309:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x20)))); /* fld dword ptr [di + 0x20] */
    goto L_0554;
L_0313:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x24)))); /* fld dword ptr [di + 0x24] */
    goto L_0554;
L_031d:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x28)))); /* fld dword ptr [di + 0x28] */
    goto L_0554;
L_0327:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x2c)));
    goto L_0296;
L_0334:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x2e)))); /* fld dword ptr [di + 0x2e] */
    goto L_0554;
L_033e:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x32)));
    goto L_0296;
L_034b:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x34)));
    goto L_0296;
L_0358:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x40)));
    goto L_0296;
L_0365:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x36)));
    goto L_0296;
L_0372:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x38)));
    goto L_0296;
L_037f:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x3a)));
    goto L_0296;
L_038c:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x3c)));
    goto L_0296;
L_0399:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x3e)));
    goto L_0296;
L_03a6:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x42)));
    goto L_0296;
L_03b3:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x44)));
    goto L_0296;
L_03c0:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x46)));
    goto L_0296;
L_03cd:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x48)))); /* fld dword ptr [di + 0x48] */
    goto L_0554;
L_03d7:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x4c)))); /* fld dword ptr [di + 0x4c] */
    goto L_0554;
L_03e1:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x50)));
    goto L_0296;
L_03ee:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x52)));
    goto L_0296;
L_03fb:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x54)))); /* fld dword ptr [di + 0x54] */
    goto L_0554;
L_0405:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x58)))); /* fld dword ptr [di + 0x58] */
    goto L_0554;
L_040f:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x5c)))); /* fld dword ptr [di + 0x5c] */
    goto L_0554;
L_0419:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x60)));
    goto L_0296;
L_0426:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x62)));
    goto L_0296;
L_0433:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x64)));
    goto L_0296;
L_0440:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x12)))); /* fld dword ptr [di + 0x12] */
L_044a:;
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_05ce(); /* CF28:05CE */
    goto L_0551;
L_0457:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x16)))); /* fld dword ptr [di + 0x16] */
    goto L_044a;
L_0463:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x42))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x54)))); /* fld dword ptr [di + 0x54] */
    goto L_044a;
L_046f:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x42))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x58)))); /* fld dword ptr [di + 0x58] */
    goto L_044a;
L_047b:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x40)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0489;
    goto L_02ff;
L_0489:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) != (cmp_b)) goto L_0493;
    goto L_02ff;
L_0493:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x1c)))); /* fld dword ptr [di + 0x1c] */
    goto L_044a;
L_049c:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x40)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_04aa;
    goto L_0309;
L_04aa:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) != (cmp_b)) goto L_04b4;
    goto L_0309;
L_04b4:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x20)))); /* fld dword ptr [di + 0x20] */
    goto L_044a;
L_04bd:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x40)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_04cb;
    goto L_0313;
L_04cb:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) != (cmp_b)) goto L_04d5;
    goto L_0313;
L_04d5:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x24)))); /* fld dword ptr [di + 0x24] */
    goto L_044a;
L_04df:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x40)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_04ed;
    goto L_031d;
L_04ed:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) != (cmp_b)) goto L_04f7;
    goto L_031d;
L_04f7:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x28)))); /* fld dword ptr [di + 0x28] */
    goto L_044a;
L_0501:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x40)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_050f;
    goto L_040f;
L_050f:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) != (cmp_b)) goto L_0519;
    goto L_040f;
L_0519:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x42))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x5c)))); /* fld dword ptr [di + 0x5c] */
    goto L_044a;
L_0523:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) == (cmp_b)) goto L_055a;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x42))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x48)))); /* fld dword ptr [di + 0x48] */
    goto L_0547;
L_0536:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) == (cmp_b)) goto L_055a;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x42))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x4c)))); /* fld dword ptr [di + 0x4c] */
L_0547:;
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0444(); /* CF28:0444 */
L_0551:;
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0554:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
L_055a:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 828F:0560 (phys 0x82E50..0x832C9, size=1146B, 388 insns)
 * ============================================================================ */
uint16_t b1_828f_0560(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x828FU, es = 0x828FU, ss = 0x1130U, cs = 0x828FU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x70U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x66);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_828f_09da(); /* 828F:09DA */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0580;
    goto L_09d4;
L_0580:;
    ax = (uint16_t)(bp - 0x66);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0x6a), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x68), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x24U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0596;
    goto L_09c3;
L_0596:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_09c3;
    case 1U: goto L_0607;
    case 2U: goto L_062e;
    case 3U: goto L_0651;
    case 4U: goto L_0660;
    case 5U: goto L_066f;
    case 6U: goto L_06a0;
    case 7U: goto L_06d1;
    case 8U: goto L_06e0;
    case 9U: goto L_06f0;
    case 10U: goto L_0700;
    case 11U: goto L_0710;
    case 12U: goto L_0720;
    case 13U: goto L_072f;
    case 14U: goto L_073f;
    case 15U: goto L_074e;
    case 16U: goto L_076a;
    case 17U: goto L_0786;
    case 18U: goto L_0795;
    case 19U: goto L_07a4;
    case 20U: goto L_07b3;
    case 21U: goto L_07d0;
    case 22U: goto L_07df;
    case 23U: goto L_08ae;
    case 24U: goto L_08bd;
    case 25U: goto L_08da;
    case 26U: goto L_08f7;
    case 27U: goto L_0906;
    case 28U: goto L_0915;
    case 29U: goto L_0945;
    case 30U: goto L_0972;
    case 31U: goto L_0981;
    case 32U: goto L_099c;
    case 33U: goto L_09b7;
    case 34U: goto L_05e9;
    case 35U: goto L_05f8;
    case 36U: goto L_089f;
    default: break;
    }
L_05e9:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(ax));
    goto L_09c3;
L_05f8:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(ax));
    goto L_09c3;
L_0607:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0617;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) == (cmp_b)) goto L_0617;
    goto L_09c3;
L_0617:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x68))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a))));
    ax = b1_828f_0cf1(); /* 828F:0CF1 */
L_0628:;
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_09c3;
L_062e:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_063e;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) == (cmp_b)) goto L_063e;
    goto L_09c3;
L_063e:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x68))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a))));
    ax = b1_828f_0dd2(); /* 828F:0DD2 */
    goto L_0628;
L_0651:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)(ax));
    goto L_09c3;
L_0660:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(ax));
    goto L_09c3;
L_066f:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x12), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x12)))); /* fld dword ptr [di + 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp dword ptr es:[si + 0x16] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) < (uint16_t)(cmp_b)) goto L_0692;
    goto L_09c3;
L_0692:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x12)))); /* fld dword ptr [di + 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x16), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x16] */
    (void)b1_fpu_pop();
    goto L_09c3;
L_06a0:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x16), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x16] */
    (void)b1_fpu_pop();
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x16)))); /* fld dword ptr [di + 0x16] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp dword ptr es:[si + 0x12] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_06c3;
    goto L_09c3;
L_06c3:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x16)))); /* fld dword ptr [di + 0x16] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x12), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    goto L_09c3;
L_06d1:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)(ax));
    goto L_09c3;
L_06e0:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x1c), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x1c] */
    (void)b1_fpu_pop();
    goto L_09c3;
L_06f0:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x20), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x20] */
    (void)b1_fpu_pop();
    goto L_09c3;
L_0700:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x24), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x24] */
    (void)b1_fpu_pop();
    goto L_09c3;
L_0710:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x28), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x28] */
    (void)b1_fpu_pop();
    goto L_09c3;
L_0720:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x2c), (uint16_t)(ax));
    goto L_09c3;
L_072f:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x2e), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x2e] */
    (void)b1_fpu_pop();
    goto L_09c3;
L_073f:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x32), (uint16_t)(ax));
    goto L_09c3;
L_074e:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9CAU, 0x0083U, ax, dx); /* ext_fpu_trunc_to_int */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x34), (uint16_t)(ax));
    goto L_09c3;
L_076a:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9CAU, 0x0083U, ax, dx); /* ext_fpu_trunc_to_int */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x36), (uint16_t)(ax));
    goto L_09c3;
L_0786:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x38), (uint16_t)(ax));
    goto L_09c3;
L_0795:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x3a), (uint16_t)(ax));
    goto L_09c3;
L_07a4:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x3c), (uint16_t)(ax));
    goto L_09c3;
L_07b3:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_07bc;
    goto L_09c3;
L_07bc:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x68))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a))));
    ax = b1_828f_1077(); /* 828F:1077 */
    goto L_0628;
L_07d0:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x40), (uint16_t)(ax));
    goto L_09c3;
L_07df:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x42)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_0845;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    if ((cmp_a) == (cmp_b)) goto L_0845;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0845;
    b1_wr16(ss, (uint16_t)(bp - 0x6c), (uint16_t)(0x8U));
    b1_wr16(ss, (uint16_t)(bp - 0x6e), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 0x70), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x6c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x31U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x42))));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x6e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x30U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x42))));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x70);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x42))));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0845:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3e)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x14CU);
    if ((cmp_a) != (cmp_b)) goto L_0864;
    b1_wr16(ss, (uint16_t)(bp - 0x70), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x70))));
    ax = (uint16_t)(0x14CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bcc9_023c(); /* BCC9:023C */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0864:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x42), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x118a)));
    ds = b1_rd16(cs, (uint16_t)((0x118a) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3e)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x14CU);
    if ((cmp_a) == (cmp_b)) goto L_0888;
    goto L_09c3;
L_0888:;
    b1_wr16(ss, (uint16_t)(bp - 0x70), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x70))));
    ax = (uint16_t)(0x14CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bcc9_023c(); /* BCC9:023C */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_09c3;
L_089f:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x44), (uint16_t)(ax));
    goto L_09c3;
L_08ae:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x46), (uint16_t)(ax));
    goto L_09c3;
L_08bd:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_08c6;
    goto L_09c3;
L_08c6:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x68))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a))));
    ax = b1_828f_0eb3(); /* 828F:0EB3 */
    goto L_0628;
L_08da:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_08e3;
    goto L_09c3;
L_08e3:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x68))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a))));
    ax = b1_828f_0f95(); /* 828F:0F95 */
    goto L_0628;
L_08f7:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x50), (uint16_t)(ax));
    goto L_09c3;
L_0906:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x52), (uint16_t)(ax));
    goto L_09c3;
L_0915:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x54), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x54] */
    (void)b1_fpu_pop();
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x54)))); /* fld dword ptr [di + 0x54] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp dword ptr es:[si + 0x58] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) < (uint16_t)(cmp_b)) goto L_0938;
    goto L_09c3;
L_0938:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x54)))); /* fld dword ptr [di + 0x54] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x58), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x58] */
    (void)b1_fpu_pop();
    goto L_09c3;
L_0945:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x58), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x58] */
    (void)b1_fpu_pop();
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x58)))); /* fld dword ptr [di + 0x58] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp dword ptr es:[si + 0x54] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_09c3;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x58)))); /* fld dword ptr [di + 0x58] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x54), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x54] */
    (void)b1_fpu_pop();
    goto L_09c3;
L_0972:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x5c), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x5c] */
    (void)b1_fpu_pop();
    goto L_09c3;
L_0981:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9CAU, 0x0083U, ax, dx); /* ext_fpu_trunc_to_int */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x60), (uint16_t)(ax));
    goto L_09c3;
L_099c:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9CAU, 0x0083U, ax, dx); /* ext_fpu_trunc_to_int */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x62), (uint16_t)(ax));
    goto L_09c3;
L_09b7:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x64), (uint16_t)(ax));
L_09c3:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x68))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_828f_0b9c(); /* 828F:0B9C */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_09d4:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 828F:09DA (phys 0x832CA..0x8348B, size=450B, 170 insns)
 * ============================================================================ */
uint16_t b1_828f_09da(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x828FU, es = 0x828FU, ss = 0x1130U, cs = 0x828FU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xBAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xb8), (uint16_t)(0x1U));
    b1_wr16(ss, (uint16_t)(bp - 0xba), (uint16_t)(0x1U));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0a24;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0a24;
    ax = (uint16_t)(0x66U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x1192))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x118e)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1190)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
L_0a12:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = b1_call_far(0xF9A4U, 0x0000U, ax, dx); /* ext_memcpy_ds */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0b92;
L_0a24:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) != (cmp_b)) goto L_0a3e;
    ax = (uint16_t)(0x66U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x1190))));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(0x118e)));
    cmp_a = (uint16_t)((ax) + (0x330U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_0a12;
L_0a3e:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0a47;
    goto L_0b8c;
L_0a47:;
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
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xba))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0a73;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((ax) + (0x4U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_0a76;
L_0a73:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
L_0a76:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(0x270FU));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 6), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 6] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1172)))); /* fld qword ptr cs:[0x1172] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0xa), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(0x1FFU));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x20)))); /* fld dword ptr [bp - 0x20] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x12), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x1c)))); /* fld dword ptr [bp - 0x1c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x16), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x16] */
    (void)b1_fpu_pop();
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0x21))) & 0xFFU));
    /* cwde  */
    b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x2c)))); /* fld dword ptr [bp - 0x2c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x1c), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x1c] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x30)))); /* fld dword ptr [bp - 0x30] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x20), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x20] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x28)))); /* fld dword ptr [bp - 0x28] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x24), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x24] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x18)))); /* fld dword ptr [bp - 0x18] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x28), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x28] */
    (void)b1_fpu_pop();
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0x22))) & 0xFFU));
    /* cwde  */
    b1_wr16(ds, (uint16_t)(di + 0x2c), (uint16_t)(ax));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0x24))) & 0xFFU));
    /* cwde  */
    b1_wr16(ds, (uint16_t)(di + 0x34), (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1156)))); /* fld qword ptr cs:[0x1156] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x2e), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x2e] */
    (void)b1_fpu_pop();
    b1_wr16(ds, (uint16_t)(di + 0x32), (uint16_t)(0x0U));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0x23))) & 0xFFU));
    /* cwde  */
    b1_wr16(ds, (uint16_t)(di + 0x36), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0x38), (uint16_t)(0x1U));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0x32))) & 0xFFU));
    /* cwde  */
    b1_wr16(ds, (uint16_t)(di + 0x3a), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_wr16(ds, (uint16_t)(di + 0x3c), (uint16_t)(ax));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 6))) & 0xFFU));
    /* cwde  */
    b1_wr16(ds, (uint16_t)(di + 0x40), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    b1_wr16(ds, (uint16_t)(di + 0x42), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0x46), (uint16_t)(0x270FU));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x48), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x48] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1172)))); /* fld qword ptr cs:[0x1172] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x4c), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x4c] */
    (void)b1_fpu_pop();
    b1_wr16(ds, (uint16_t)(di + 0x50), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x52), (uint16_t)(0x1FFU));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x14)))); /* fld dword ptr [bp - 0x14] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x54), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x54] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x10)))); /* fld dword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x58), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x58] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xc)))); /* fld dword ptr [bp - 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x5c), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x5c] */
    (void)b1_fpu_pop();
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 8))) & 0xFFU));
    /* cwde  */
    b1_wr16(ds, (uint16_t)(di + 0x60), (uint16_t)(ax));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 7))) & 0xFFU));
    /* cwde  */
    b1_wr16(ds, (uint16_t)(di + 0x62), (uint16_t)(ax));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 5))) & 0xFFU));
    /* cwde  */
    b1_wr16(ds, (uint16_t)(di + 0x64), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0b75;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x42)));
L_0b70:;
    b1_wr16(ds, (uint16_t)(di + 0x44), (uint16_t)(ax));
    goto L_0b92;
L_0b75:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xba))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0b84;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    cmp_a = (uint16_t)((ax) + (0x4U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_0b87;
L_0b84:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
L_0b87:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    goto L_0b70;
L_0b8c:;
    b1_wr16(ss, (uint16_t)(bp - 0xb8), (uint16_t)(0x0U));
L_0b92:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xb8)));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 828F:0B9C (phys 0x8348C..0x835E0, size=341B, 143 insns)
 * ============================================================================ */
uint16_t b1_828f_0b9c(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x828FU, es = 0x828FU, ss = 0x1130U, cs = 0x828FU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xB6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0bdd;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0bdd;
    ax = (uint16_t)(0x66U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x1192))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x118e)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1190)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
L_0bce:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF9A4U, 0x0000U, ax, dx); /* ext_memcpy_ds */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0bd7:;
    ax = (uint16_t)(0x1U);
    goto L_0ceb;
L_0bdd:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) != (cmp_b)) goto L_0bfd;
    ax = (uint16_t)(0x66U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x1190))));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(0x118e)));
    cmp_a = (uint16_t)((ax) + (0x330U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_0bce;
L_0bfd:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0c06;
    goto L_0ce9;
L_0c06:;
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
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x12)))); /* fld dword ptr [di + 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x20), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x20] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x16)))); /* fld dword ptr [di + 0x16] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x1c), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x1c] */
    (void)b1_fpu_pop();
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ds, (uint16_t)(di + 0x1a))) & 0xFFU));
    /* cwde  */
    cx = (uint16_t)(ax);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(((uint8_t)(cx & 0xFFU))) & 0xFFU));
    b1_wr8(ss, (uint16_t)(bp - 0x21), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x1c)))); /* fld dword ptr [di + 0x1c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x2c), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x2c] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x20)))); /* fld dword ptr [di + 0x20] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x30), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x30] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x24)))); /* fld dword ptr [di + 0x24] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x28), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x28] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x28)))); /* fld dword ptr [di + 0x28] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x18), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x18] */
    (void)b1_fpu_pop();
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ds, (uint16_t)(di + 0x2c))) & 0xFFU));
    /* cwde  */
    cx = (uint16_t)(ax);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(((uint8_t)(cx & 0xFFU))) & 0xFFU));
    b1_wr8(ss, (uint16_t)(bp - 0x22), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ds, (uint16_t)(di + 0x34))) & 0xFFU));
    /* cwde  */
    cx = (uint16_t)(ax);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(((uint8_t)(cx & 0xFFU))) & 0xFFU));
    b1_wr8(ss, (uint16_t)(bp - 0x24), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ds, (uint16_t)(di + 0x36))) & 0xFFU));
    /* cwde  */
    cx = (uint16_t)(ax);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(((uint8_t)(cx & 0xFFU))) & 0xFFU));
    b1_wr8(ss, (uint16_t)(bp - 0x23), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ds, (uint16_t)(di + 0x3a))) & 0xFFU));
    /* cwde  */
    cx = (uint16_t)(ax);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(((uint8_t)(cx & 0xFFU))) & 0xFFU));
    b1_wr8(ss, (uint16_t)(bp - 0x32), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ds, (uint16_t)(di + 0x40))) & 0xFFU));
    /* cwde  */
    cx = (uint16_t)(ax);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(((uint8_t)(cx & 0xFFU))) & 0xFFU));
    b1_wr8(ss, (uint16_t)(bp - 6), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3c)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x42)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x54)))); /* fld dword ptr [di + 0x54] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x14), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x14] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x58)))); /* fld dword ptr [di + 0x58] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x10), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x5c)))); /* fld dword ptr [di + 0x5c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xc), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xc] */
    (void)b1_fpu_pop();
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ds, (uint16_t)(di + 0x60))) & 0xFFU));
    /* cwde  */
    cx = (uint16_t)(ax);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(((uint8_t)(cx & 0xFFU))) & 0xFFU));
    b1_wr8(ss, (uint16_t)(bp - 8), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ds, (uint16_t)(di + 0x62))) & 0xFFU));
    /* cwde  */
    cx = (uint16_t)(ax);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(((uint8_t)(cx & 0xFFU))) & 0xFFU));
    b1_wr8(ss, (uint16_t)(bp - 7), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ds, (uint16_t)(di + 0x64))) & 0xFFU));
    /* cwde  */
    cx = (uint16_t)(ax);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(((uint8_t)(cx & 0xFFU))) & 0xFFU));
    b1_wr8(ss, (uint16_t)(bp - 5), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xb6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_bada_0211(); /* BADA:0211 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0bd7;
L_0ce9:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0ceb:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 828F:0CF1 (phys 0x835E1..0x836C1, size=225B, 90 insns)
 * ============================================================================ */
uint16_t b1_828f_0cf1(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x828FU, es = 0x828FU, ss = 0x1130U, cs = 0x828FU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x12U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 6), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 6] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 6)))); /* fld dword ptr [di + 6] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x1194] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_0d21;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 6), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 6] */
    (void)b1_fpu_pop();
L_0d21:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) == (cmp_b)) goto L_0d9a;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0xFFFFU));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x27U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_0d9a;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 6)))); /* fld dword ptr [di + 6] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr cs:[0x1172] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 2)))); /* fild word ptr [bp - 2] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr cs:[0x119c] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9CAU, 0x0083U, ax, dx); /* ext_fpu_trunc_to_int */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xe))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0d89;
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)(0x0U));
L_0d89:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xe)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0d9a;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)(ax));
L_0d9a:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 6)))); /* fld dword ptr [di + 6] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp dword ptr es:[si + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0dcc;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 6)))); /* fld dword ptr [di + 6] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0xa] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    ax = b1_828f_0dd2(); /* 828F:0DD2 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0dcc:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 828F:0DD2 (phys 0x836C2..0x837A2, size=225B, 89 insns)
 * ============================================================================ */
uint16_t b1_828f_0dd2(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x828FU, es = 0x828FU, ss = 0x1130U, cs = 0x828FU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x12U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0xa), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0xa)))); /* fld dword ptr [di + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x1172] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0e05;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1172)))); /* fld qword ptr cs:[0x1172] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0xa), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0xa] */
    (void)b1_fpu_pop();
L_0e05:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) == (cmp_b)) goto L_0e7b;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0xFFFFU));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x27U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_0e7b;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0xa)))); /* fld dword ptr [di + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr cs:[0x1172] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 2)))); /* fild word ptr [bp - 2] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr cs:[0x119c] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9CAU, 0x0083U, ax, dx); /* ext_fpu_trunc_to_int */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(ax));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0e6d;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(ax));
L_0e6d:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x10))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0e7b;
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(0x0U));
L_0e7b:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 6)))); /* fld dword ptr [di + 6] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp dword ptr es:[si + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0ead;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0xa)))); /* fld dword ptr [di + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0xa] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    ax = b1_828f_0cf1(); /* 828F:0CF1 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0ead:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 828F:0EB3 (phys 0x837A3..0x83884, size=226B, 90 insns)
 * ============================================================================ */
uint16_t b1_828f_0eb3(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x828FU, es = 0x828FU, ss = 0x1130U, cs = 0x828FU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x12U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x48), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x48] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x48)))); /* fld dword ptr [di + 0x48] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x1194] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_0ee3;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x48), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x48] */
    (void)b1_fpu_pop();
L_0ee3:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) == (cmp_b)) goto L_0f5d;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0xFFFFU));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x27U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x42))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_0f5d;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x48)))); /* fld dword ptr [di + 0x48] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr cs:[0x1172] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 2)))); /* fild word ptr [bp - 2] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr cs:[0x119c] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9CAU, 0x0083U, ax, dx); /* ext_fpu_trunc_to_int */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x50), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x50))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0f4c;
    b1_wr16(ds, (uint16_t)(di + 0x50), (uint16_t)(0x0U));
L_0f4c:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x50)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0f5d;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_wr16(ds, (uint16_t)(di + 0x50), (uint16_t)(ax));
L_0f5d:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x48)))); /* fld dword ptr [di + 0x48] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp dword ptr es:[si + 0x4c] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0f8f;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x48)))); /* fld dword ptr [di + 0x48] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0xa] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    ax = b1_828f_0f95(); /* 828F:0F95 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0f8f:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 828F:0F95 (phys 0x83885..0x83966, size=226B, 89 insns)
 * ============================================================================ */
uint16_t b1_828f_0f95(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x828FU, es = 0x828FU, ss = 0x1130U, cs = 0x828FU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x12U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x4c), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x4c] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x4c)))); /* fld dword ptr [di + 0x4c] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x1172] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0fc8;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1172)))); /* fld qword ptr cs:[0x1172] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x4c), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x4c] */
    (void)b1_fpu_pop();
L_0fc8:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) == (cmp_b)) goto L_103f;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0xFFFFU));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x27U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x42))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_103f;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x4c)))); /* fld dword ptr [di + 0x4c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr cs:[0x1172] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 2)))); /* fild word ptr [bp - 2] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr cs:[0x119c] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9CAU, 0x0083U, ax, dx); /* ext_fpu_trunc_to_int */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x52), (uint16_t)(ax));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_1031;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_wr16(ds, (uint16_t)(di + 0x52), (uint16_t)(ax));
L_1031:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x52))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_103f;
    b1_wr16(ds, (uint16_t)(di + 0x52), (uint16_t)(0x0U));
L_103f:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x48)))); /* fld dword ptr [di + 0x48] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp dword ptr es:[si + 0x4c] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_1071;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x4c)))); /* fld dword ptr [di + 0x4c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0xa] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    ax = b1_828f_0eb3(); /* 828F:0EB3 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_1071:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * 828F:1077 (phys 0x83967..0x83A11, size=171B, 70 insns)
 * ============================================================================ */
uint16_t b1_828f_1077(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0x828FU, es = 0x828FU, ss = 0x1130U, cs = 0x828FU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3e)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_10b1;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x11a4)));
    es = b1_rd16(cs, (uint16_t)((0x11a4) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_10b1;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8006_01ab(); /* 8006:01AB */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_10b1:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x3e), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_0b9c(); /* 828F:0B9C */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3e)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_1103;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x14CU);
    if ((cmp_a) == (cmp_b)) goto L_10f4;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x14U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8006_01ab(); /* 8006:01AB */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_10f4:;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    goto L_1110;
L_1103:;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x14U);
L_1110:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8006_01ab(); /* 8006:01AB */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}
