/**
 * @file exec_cmd_handlers.c
 * @brief Tektronix 11801 Executive Processor — Bank 1: VRTX Tasks T09/T18, Trigger Controller Init & Executive Command Handlers (AF03..B4CC).
 *
 * Physical ROM Region : 0xAF030 .. 0xB4CBF (124 functions)
 * Architecture        : Intel 80286 Real Mode + Intel 80287 FPU
 * Compiler            : Intel iC-86 (large memory model)
 */

#include "bank1_internal.h"
/* ============================================================================
 * AF03:0000 (phys 0xAF030..0xAF034, size=5B, 4 insns)
 * ============================================================================ */
uint16_t b1_af03_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF03U, es = 0xAF03U, ss = 0x1130U, cs = 0xAF03U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    ax = inw(0x5DU);
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * ADDA:1295 (phys 0xAF035..0xAF0CB, size=151B, 61 insns)
 * ============================================================================ */
uint16_t b1_adda_1295(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xADDAU, es = 0xADDAU, ss = 0x1130U, cs = 0xADDAU;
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
    ax = (uint16_t)(bp - 0x66);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0x6a), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x68), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_12c6;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_12f5;
    goto L_1326;
L_12c6:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_12d8;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) == (cmp_b)) goto L_12ed;
    goto L_1326;
L_12d8:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 2)));
L_12e2:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x12) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    goto L_1326;
L_12ed:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    goto L_131d;
L_12f5:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x46)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_1307;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) == (cmp_b)) goto L_1313;
    goto L_1326;
L_1307:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x44)));
    goto L_12e2;
L_1313:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x42)));
L_131d:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x12) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
L_1326:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * ADDA:132C (phys 0xAF0CC..0xAF164, size=153B, 60 insns)
 * ============================================================================ */
uint16_t b1_adda_132c(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xADDAU, es = 0xADDAU, ss = 0x1130U, cs = 0xADDAU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = b1_adda_142d(); /* ADDA:142D */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_13bc;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x11U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_13a6;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_13bc;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_13a1;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = b1_c52b_1442(); /* C52B:1442 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_13bc;
L_13a1:;
    ax = (uint16_t)(0x1U);
    goto L_13bf;
L_13a6:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_13bc;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = b1_call_far(0xE93EU, 0x07F3U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x107U);
    if ((cmp_a) != (cmp_b)) goto L_13a1;
L_13bc:;
    ax = (uint16_t)(0x238U);
L_13bf:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * ADDA:13C5 (phys 0xAF165..0xAF1CC, size=104B, 45 insns)
 * ============================================================================ */
uint16_t b1_adda_13c5(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xADDAU, es = 0xADDAU, ss = 0x1130U, cs = 0xADDAU;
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
    ax = (uint16_t)(bp - 0x66);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0x6a), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x68), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6a) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x42), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 4)));
    b1_wr16(ds, (uint16_t)(di + 0x46), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 2)));
    b1_wr16(ds, (uint16_t)(di + 0x44), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x66);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_828f_0b9c(); /* 828F:0B9C */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x237U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * ADDA:142D (phys 0xAF1CD..0xAF211, size=69B, 31 insns)
 * ============================================================================ */
uint16_t b1_adda_142d(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xADDAU, es = 0xADDAU, ss = 0x1130U, cs = 0xADDAU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_1445;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1a88)));
    ds = b1_rd16(cs, (uint16_t)((0x1a88) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_144a;
L_1445:;
    ax = (uint16_t)(0xFBU);
    goto L_146c;
L_144a:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_1469;
    ax = (uint16_t)(0x10DU);
    goto L_146c;
L_1469:;
    ax = (uint16_t)(0x1U);
L_146c:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * ADDA:1472 (phys 0xAF212..0xAF249, size=56B, 24 insns)
 * ============================================================================ */
uint16_t b1_adda_1472(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xADDAU, es = 0xADDAU, ss = 0x1130U, cs = 0xADDAU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x1U));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x13DU));
L_1484:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x14CU);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_14a4;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_822b_0134(); /* 822B:0134 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_1484;
L_14a4:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * ADDA:14AA (phys 0xAF24A..0xAF282, size=57B, 25 insns)
 * ============================================================================ */
uint16_t b1_adda_14aa(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xADDAU, es = 0xADDAU, ss = 0x1130U, cs = 0xADDAU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x66U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x66);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_828f_00e8(); /* 828F:00E8 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x66);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_828f_0b9c(); /* 828F:0B9C */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_adda_14e3(); /* ADDA:14E3 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * ADDA:14E3 (phys 0xAF283..0xAF3AF, size=301B, 118 insns)
 * ============================================================================ */
uint16_t b1_adda_14e3(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xADDAU, es = 0xADDAU, ss = 0x1130U, cs = 0xADDAU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xDCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x6e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_828f_09da(); /* 828F:09DA */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_1504;
    goto L_160a;
L_1504:;
    ax = (uint16_t)(bp - 0x6e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0x72), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x70), (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xd8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3E7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_828f_09da(); /* 828F:09DA */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(bp - 0xd8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0xdc), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0xda), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xdc)));
    es = b1_rd16(ss, (uint16_t)((bp - 0xdc) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x72)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x72) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x40)));
    b1_wr16(ds, (uint16_t)(di + 0x40), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xdc)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xdc) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x1c)))); /* fld dword ptr [di + 0x1c] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x72)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x72) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x1c), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x1c] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xdc)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xdc) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x20)))); /* fld dword ptr [di + 0x20] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x72)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x72) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x20), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x20] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xdc)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xdc) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x24)))); /* fld dword ptr [di + 0x24] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x72)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x72) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x24), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x24] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xdc)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xdc) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x28)))); /* fld dword ptr [di + 0x28] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x72)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x72) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x28), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x28] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xdc)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xdc) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x5c)))); /* fld dword ptr [di + 0x5c] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x72)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x72) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x5c), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x5c] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x1a)));
    b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x2c)));
    b1_wr16(ds, (uint16_t)(di + 0x2c), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xdc)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xdc) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x2e)))); /* fld dword ptr [di + 0x2e] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x72)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x72) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x2e), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x2e] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x32)));
    b1_wr16(ds, (uint16_t)(di + 0x32), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x34)));
    b1_wr16(ds, (uint16_t)(di + 0x34), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x36)));
    b1_wr16(ds, (uint16_t)(di + 0x36), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x6e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_828f_0b9c(); /* 828F:0B9C */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xdc)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xdc) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 6)))); /* fld dword ptr [di + 6] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xdc)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xdc) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0xa)))); /* fld dword ptr [di + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_160a:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * ADDA:1610 (phys 0xAF3B0..0xAF3B4, size=5B, 4 insns)
 * ============================================================================ */
uint16_t b1_adda_1610(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xADDAU, es = 0xADDAU, ss = 0x1130U, cs = 0xADDAU;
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
 * AF03:0385 (phys 0xAF3B5..0xAF3D8, size=36B, 14 insns)
 * ============================================================================ */
uint16_t b1_af03_0385(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF03U, es = 0xAF03U, ss = 0x1130U, cs = 0xAF03U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    cmp_a = (uint16_t)((sp) - (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 6)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    return ax;
}

/* ============================================================================
 * AF03:03A9 (phys 0xAF3D9..0xAF49F, size=199B, 76 insns)
 * ============================================================================ */
uint16_t b1_af03_03a9(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF03U, es = 0xAF03U, ss = 0x1130U, cs = 0xAF03U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_8112_0305(); /* 8112:0305 */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_03c1;
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(0xFFFEU));
    goto L_0467;
L_03c1:;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0xFFFFU));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_8112_0305(); /* 8112:0305 */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_03ef;
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(0xFFFFU));
    goto L_0467;
L_03ef:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_8112_012c(); /* 8112:012C */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0xa))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(cmp_a));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1a74)));
    es = b1_rd16(cs, (uint16_t)((0x1a74) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0461;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    if ((cmp_a) != (cmp_b)) goto L_0461;
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_822b_0134(); /* 822B:0134 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0461:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(ax));
L_0467:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * ADDA:1700 (phys 0xAF4A0..0xAF5E7, size=328B, 124 insns)
 * ============================================================================ */
uint16_t b1_adda_1700(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xADDAU, es = 0xADDAU, ss = 0x1130U, cs = 0xADDAU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 6)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0xFFFEU);
    if ((cmp_a) != (cmp_b)) goto L_1763;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    ax = b1_adda_1848(); /* ADDA:1848 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0xFFFFU));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x14U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(0x1U));
    goto L_183f;
L_1763:;
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_8112_0305(); /* 8112:0305 */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_178d;
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(0xFFFFU));
    goto L_183f;
L_178d:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0xFFFFU));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_8112_012c(); /* 8112:012C */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0xa))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(cmp_a));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1a74)));
    es = b1_rd16(cs, (uint16_t)((0x1a74) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_183f;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    if ((cmp_a) != (cmp_b)) goto L_183f;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_822b_0134(); /* 822B:0134 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x14U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    if ((cmp_a) != (cmp_b)) goto L_183f;
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0xFFFFU));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x14U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_183f:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * ADDA:1848 (phys 0xAF5E8..0xAF650, size=105B, 42 insns)
 * ============================================================================ */
uint16_t b1_adda_1848(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xADDAU, es = 0xADDAU, ss = 0x1130U, cs = 0xADDAU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
L_185e:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x6U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_18ab;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_8112_0197(); /* 8112:0197 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xc) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_18a6;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    es = b1_rd16(ss, (uint16_t)((bp - 0xc) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 2)));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    ax = b1_adda_1700(); /* ADDA:1700 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_18a6:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_185e;
L_18ab:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * ADDA:18B1 (phys 0xAF651..0xAF6A6, size=86B, 34 insns)
 * ============================================================================ */
uint16_t b1_adda_18b1(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xADDAU, es = 0xADDAU, ss = 0x1130U, cs = 0xADDAU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_81f6_0000(); /* 81F6:0000 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_8112_0027(); /* 8112:0027 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x11U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * ADDA:1907 (phys 0xAF6A7..0xAF71E, size=120B, 27 insns)
 * ============================================================================ */
uint16_t b1_adda_1907(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xADDAU, es = 0xADDAU, ss = 0x1130U, cs = 0xADDAU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa85_0036(); /* AA85:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    bx = (uint16_t)(0x1932U);
    cx = (uint16_t)(0xCU);
L_1927:;
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(cs, (uint16_t)(bx)));
    if (--cx != 0U) goto L_1927;
    if ((cmp_a) != (cmp_b)) goto L_1979;
    /* indirect cs jump: word ptr cs:[bx + 0x18] */
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(bx + si))) | (((uint8_t)(ax & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(bx + si), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((((uint8_t)(ax & 0xFFU))) - (0x0U)); cmp_b = 0U; ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(cmp_a) & 0xFFU));
    cmp_a = (uint16_t)((ax) - (0x1E00U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(bx + si))) + (((uint8_t)((ax >> 8) & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(bx + si), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(bx + di))) + (((uint8_t)((ax >> 8) & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(bx + di), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd8(ss, (uint16_t)(bp + si))) + (((uint8_t)((ax >> 8) & 0xFFU)))); cmp_b = 0U; b1_wr8(ss, (uint16_t)(bp + si), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(bx))) + (((uint8_t)((bx >> 8) & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(bx), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd8(ss, (uint16_t)(bp + si))) + (((uint8_t)(ax & 0xFFU)))); cmp_b = 0U; b1_wr8(ss, (uint16_t)(bp + si), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(si))) + (((uint8_t)(ax & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(si), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((bp) + 1U); cmp_b = 0U; bp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(si + 0x19))) + (((uint8_t)((ax >> 8) & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(si + 0x19), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(si + 0x19))) - (sp)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(si + 0x19), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(si + 0x19))) - (sp)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(si + 0x19), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(si + 0x19))) - (sp)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(si + 0x19), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(si + 0x19))) - (sp)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(si + 0x19), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(si + 0x19))) - (sp)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(si + 0x19), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((bp) - (ax)); cmp_b = 0U; bp = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_1971;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
L_1971:;
    ax = b1_86ec_0000(); /* 86EC:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_1979:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * ADDA:197F (phys 0xAF71F..0xAF796, size=120B, 46 insns)
 * ============================================================================ */
uint16_t b1_adda_197f(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xADDAU, es = 0xADDAU, ss = 0x1130U, cs = 0xADDAU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x1U));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_19d4;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_19bf;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_c52b_1442(); /* C52B:1442 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_19cc;
L_19bf:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_c7bf_107d(); /* C7BF:107D */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_19ec;
L_19cc:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    goto L_19ef;
L_19d4:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x270FU));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_19e9;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((ax) + (0x4U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_19ec;
L_19e9:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
L_19ec:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
L_19ef:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:0000 (phys 0xAF860..0xAF882, size=35B, 16 insns)
 * ============================================================================ */
uint16_t b1_af86_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x141c)));
    ds = b1_rd16(cs, (uint16_t)((0x141c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x6a))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8))));
    ax = b1_af86_008e(); /* AF86:008E */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:0023 (phys 0xAF883..0xAF8A5, size=35B, 16 insns)
 * ============================================================================ */
uint16_t b1_af86_0023(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x141c)));
    ds = b1_rd16(cs, (uint16_t)((0x141c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x6e))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8))));
    ax = b1_af86_008e(); /* AF86:008E */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:0046 (phys 0xAF8A6..0xAF8C9, size=36B, 16 insns)
 * ============================================================================ */
uint16_t b1_af86_0046(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x18U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x141c)));
    ds = b1_rd16(cs, (uint16_t)((0x141c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x102))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8))));
    ax = b1_af86_008e(); /* AF86:008E */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:006A (phys 0xAF8CA..0xAF8ED, size=36B, 16 insns)
 * ============================================================================ */
uint16_t b1_af86_006a(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x19U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x141c)));
    ds = b1_rd16(cs, (uint16_t)((0x141c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x106))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8))));
    ax = b1_af86_008e(); /* AF86:008E */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:008E (phys 0xAF8EE..0xAF9AD, size=192B, 72 insns)
 * ============================================================================ */
uint16_t b1_af86_008e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x14U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1420)));
    ds = b1_rd16(cs, (uint16_t)((0x1420) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1424)));
    es = b1_rd16(cs, (uint16_t)((0x1424) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x26), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0521(); /* 8073:0521 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_0139;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 0x14)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x12)))); /* fld qword ptr [di + 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp + 0xa)))); /* fild word ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_af86_132d(); /* AF86:132D */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0139:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1420)));
    ds = b1_rd16(cs, (uint16_t)((0x1420) + 2U));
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
 * AF86:014E (phys 0xAF9AE..0xAF9CB, size=30B, 15 insns)
 * ============================================================================ */
uint16_t b1_af86_014e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_af86_13b4(); /* AF86:13B4 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:016C (phys 0xAF9CC..0xAF9EF, size=36B, 16 insns)
 * ============================================================================ */
uint16_t b1_af86_016c(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x141c)));
    ds = b1_rd16(cs, (uint16_t)((0x141c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x8a))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8))));
    ax = b1_af86_01fc(); /* AF86:01FC */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:0190 (phys 0xAF9F0..0xAFA13, size=36B, 16 insns)
 * ============================================================================ */
uint16_t b1_af86_0190(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x141c)));
    ds = b1_rd16(cs, (uint16_t)((0x141c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x86))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8))));
    ax = b1_af86_01fc(); /* AF86:01FC */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:01B4 (phys 0xAFA14..0xAFA37, size=36B, 16 insns)
 * ============================================================================ */
uint16_t b1_af86_01b4(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x1DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x141c)));
    ds = b1_rd16(cs, (uint16_t)((0x141c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x112))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8))));
    ax = b1_af86_01fc(); /* AF86:01FC */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:01D8 (phys 0xAFA38..0xAFA5B, size=36B, 16 insns)
 * ============================================================================ */
uint16_t b1_af86_01d8(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x1CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x141c)));
    ds = b1_rd16(cs, (uint16_t)((0x141c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x10e))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8))));
    ax = b1_af86_01fc(); /* AF86:01FC */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:01FC (phys 0xAFA5C..0xAFB81, size=294B, 107 insns)
 * ============================================================================ */
uint16_t b1_af86_01fc(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x7EU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1420)));
    ds = b1_rd16(cs, (uint16_t)((0x1420) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1424)));
    es = b1_rd16(cs, (uint16_t)((0x1424) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x26), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_0233;
    goto L_030d;
L_0233:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x6e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_09da(); /* 828F:09DA */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(bp - 0x6e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0x72), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x70), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x72)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x72) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x40))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0259;
    goto L_030d;
L_0259:;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0264;
    goto L_030d;
L_0264:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x76);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0521(); /* 8073:0521 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_af86_1372(); /* AF86:1372 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x7e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x7e] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp + 0xa)))); /* fild word ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x7e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x74))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x76))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_af86_132d(); /* AF86:132D */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x72)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x72) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x38)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_02fb;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) != (cmp_b)) goto L_030d;
L_02fb:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_ac25_051a(); /* AC25:051A */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_030d:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1420)));
    ds = b1_rd16(cs, (uint16_t)((0x1420) + 2U));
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
 * AF86:0322 (phys 0xAFB82..0xAFBE8, size=103B, 40 insns)
 * ============================================================================ */
uint16_t b1_af86_0322(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_037b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_af86_1372(); /* AF86:1372 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 4), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 4] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 4)))); /* fld dword ptr [bp - 4] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_037e(); /* CF28:037E */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1470U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_call_far(0xF8BEU, 0x0000U, ax, dx); /* ext_sprintf_a */
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    goto L_0383;
L_037b:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    /* cwde  */
L_0383:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:0389 (phys 0xAFBE9..0xAFC0B, size=35B, 16 insns)
 * ============================================================================ */
uint16_t b1_af86_0389(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x141c)));
    ds = b1_rd16(cs, (uint16_t)((0x141c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x72))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8))));
    ax = b1_af86_043a(); /* AF86:043A */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:03AC (phys 0xAFC0C..0xAFC2E, size=35B, 16 insns)
 * ============================================================================ */
uint16_t b1_af86_03ac(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x141c)));
    ds = b1_rd16(cs, (uint16_t)((0x141c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x7a))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8))));
    ax = b1_af86_043a(); /* AF86:043A */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:03CF (phys 0xAFC2F..0xAFC51, size=35B, 16 insns)
 * ============================================================================ */
uint16_t b1_af86_03cf(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x9U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x141c)));
    ds = b1_rd16(cs, (uint16_t)((0x141c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x76))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8))));
    ax = b1_af86_043a(); /* AF86:043A */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:03F2 (phys 0xAFC52..0xAFC75, size=36B, 16 insns)
 * ============================================================================ */
uint16_t b1_af86_03f2(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x1EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x141c)));
    ds = b1_rd16(cs, (uint16_t)((0x141c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x116))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8))));
    ax = b1_af86_043a(); /* AF86:043A */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:0416 (phys 0xAFC76..0xAFC99, size=36B, 16 insns)
 * ============================================================================ */
uint16_t b1_af86_0416(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x141c)));
    ds = b1_rd16(cs, (uint16_t)((0x141c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x82))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8))));
    ax = b1_af86_043a(); /* AF86:043A */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:043A (phys 0xAFC9A..0xAFE45, size=428B, 158 insns)
 * ============================================================================ */
uint16_t b1_af86_043a(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x20U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_0451;
    goto L_05e0;
L_0451:;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1420)));
    ds = b1_rd16(cs, (uint16_t)((0x1420) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1424)));
    es = b1_rd16(cs, (uint16_t)((0x1424) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x26), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) != (cmp_b)) goto L_0487;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    goto L_048f;
L_0487:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
L_048f:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0521(); /* 8073:0521 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x15U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x11U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0539;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0556;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) != (cmp_b)) goto L_0519;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x16);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_af86_0f70(); /* AF86:0F70 */
    cmp_a = (uint16_t)((sp) + (0x12U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0552;
L_0519:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_af86_1372(); /* AF86:1372 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x20] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp + 0xa)))); /* fild word ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x20] */
    goto L_054e;
L_0539:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 0xc)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp + 0xa)))); /* fild word ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [di + 0x12] */
L_054e:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 8] */
L_0552:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
L_0556:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_af86_132d(); /* AF86:132D */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0xBU);
    if ((cmp_a) == (cmp_b)) goto L_05ad;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x1EU);
    if ((cmp_a) == (cmp_b)) goto L_05ad;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_adda_02dd(); /* ADDA:02DD */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_05d1;
L_05ad:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) == (cmp_b)) goto L_05bf;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_05d1;
L_05bf:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_ac25_051a(); /* AC25:051A */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_05d1:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1420)));
    ds = b1_rd16(cs, (uint16_t)((0x1420) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_05e0:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:05E6 (phys 0xAFE46..0xAFE6F, size=42B, 18 insns)
 * ============================================================================ */
uint16_t b1_af86_05e6(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x8U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_af86_06b8(); /* AF86:06B8 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:0610 (phys 0xAFE70..0xAFE99, size=42B, 18 insns)
 * ============================================================================ */
uint16_t b1_af86_0610(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0xAU));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_af86_06b8(); /* AF86:06B8 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:063A (phys 0xAFE9A..0xAFEC3, size=42B, 18 insns)
 * ============================================================================ */
uint16_t b1_af86_063a(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x9U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_af86_06b8(); /* AF86:06B8 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:0664 (phys 0xAFEC4..0xAFEED, size=42B, 18 insns)
 * ============================================================================ */
uint16_t b1_af86_0664(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0xBU));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_af86_06b8(); /* AF86:06B8 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:068E (phys 0xAFEEE..0xAFF17, size=42B, 18 insns)
 * ============================================================================ */
uint16_t b1_af86_068e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x1EU));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_af86_06b8(); /* AF86:06B8 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:06B8 (phys 0xAFF18..0xB0056, size=319B, 121 insns)
 * ============================================================================ */
uint16_t b1_af86_06b8(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x20U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_06d7;
L_06d2:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_07f1;
L_06d7:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x15U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_06f8;
    goto L_07dc;
L_06f8:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) == (cmp_b)) goto L_0740;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_070d;
    goto L_07ce;
L_070d:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_af86_1372(); /* AF86:1372 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x20), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x20] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x20)))); /* fld dword ptr [bp - 0x20] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_037e(); /* CF28:037E */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1474U);
    goto L_07bf;
L_0740:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) == (cmp_b)) goto L_0749;
    goto L_07ce;
L_0749:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    ax = (uint16_t)(0x3E7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0275(); /* 8073:0275 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp - 0x14] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0785;
    ax = (uint16_t)(0x1U);
    goto L_0787;
L_0785:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0787:;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0xc)))); /* fld qword ptr [bp - 0xc] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_af86_11c3(); /* AF86:11C3 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_af86_0fba(); /* AF86:0FBA */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x1c)))); /* fld qword ptr [bp - 0x1c] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1478U);
L_07bf:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_call_far(0xF8BEU, 0x0000U, ax, dx); /* ext_sprintf_a */
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_07ce:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_07d7;
    goto L_06d2;
L_07d7:;
    ax = (uint16_t)(0x1U);
    goto L_07f1;
L_07dc:;
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_af86_13b4(); /* AF86:13B4 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_07f1:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:07F7 (phys 0xB0057..0xB011F, size=201B, 76 insns)
 * ============================================================================ */
uint16_t b1_af86_07f7(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x14U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1420)));
    ds = b1_rd16(cs, (uint16_t)((0x1420) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1424)));
    es = b1_rd16(cs, (uint16_t)((0x1424) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x26), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0521(); /* 8073:0521 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_08ab;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x141c)));
    ds = b1_rd16(cs, (uint16_t)((0x141c) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0x7e)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 0x14)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x12)))); /* fld qword ptr [di + 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 8)))); /* fild word ptr [di + 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_af86_132d(); /* AF86:132D */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_08ab:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1420)));
    ds = b1_rd16(cs, (uint16_t)((0x1420) + 2U));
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
 * AF86:08C0 (phys 0xB0120..0xB022C, size=269B, 99 insns)
 * ============================================================================ */
uint16_t b1_af86_08c0(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x86U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1420)));
    ds = b1_rd16(cs, (uint16_t)((0x1420) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1424)));
    es = b1_rd16(cs, (uint16_t)((0x1424) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x26), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_08f8;
    goto L_09b8;
L_08f8:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0521(); /* 8073:0521 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x6a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_09da(); /* 828F:09DA */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(bp - 0x6a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0x6e), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x6c), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x141c)));
    ds = b1_rd16(cs, (uint16_t)((0x141c) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0xf2)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x12)))); /* fld qword ptr [di + 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x76), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x76] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 8)))); /* fild word ptr [di + 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x76] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x86), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x86] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6e)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6e) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x36)))); /* fild word ptr [di + 0x36] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x86] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_af86_132d(); /* AF86:132D */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x7e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x7e] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x7e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x10U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6e)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6e) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x38)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_09a5;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) != (cmp_b)) goto L_09b8;
L_09a5:;
    ax = (uint16_t)(0x10U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_ac25_051a(); /* AC25:051A */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_09b8:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1420)));
    ds = b1_rd16(cs, (uint16_t)((0x1420) + 2U));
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
 * AF86:09CD (phys 0xB022D..0xB0339, size=269B, 99 insns)
 * ============================================================================ */
uint16_t b1_af86_09cd(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x86U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1420)));
    ds = b1_rd16(cs, (uint16_t)((0x1420) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1424)));
    es = b1_rd16(cs, (uint16_t)((0x1424) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x26), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_0a05;
    goto L_0ac5;
L_0a05:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0521(); /* 8073:0521 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x6a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_09da(); /* 828F:09DA */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(bp - 0x6a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0x6e), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x6c), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x141c)));
    ds = b1_rd16(cs, (uint16_t)((0x141c) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0x12a)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x12)))); /* fld qword ptr [di + 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x76), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x76] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 8)))); /* fild word ptr [di + 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x76] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x86), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x86] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6e)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6e) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x62)))); /* fild word ptr [di + 0x62] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x86] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_af86_132d(); /* AF86:132D */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x7e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x7e] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x7e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x20U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6e)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6e) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x38)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0ab2;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) != (cmp_b)) goto L_0ac5;
L_0ab2:;
    ax = (uint16_t)(0x20U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_ac25_051a(); /* AC25:051A */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0ac5:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1420)));
    ds = b1_rd16(cs, (uint16_t)((0x1420) + 2U));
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
 * AF86:0ADA (phys 0xB033A..0xB0446, size=269B, 99 insns)
 * ============================================================================ */
uint16_t b1_af86_0ada(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x86U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1420)));
    ds = b1_rd16(cs, (uint16_t)((0x1420) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1424)));
    es = b1_rd16(cs, (uint16_t)((0x1424) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x26), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_0b12;
    goto L_0bd2;
L_0b12:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0521(); /* 8073:0521 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x6a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_09da(); /* 828F:09DA */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(bp - 0x6a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0x6e), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x6c), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x141c)));
    ds = b1_rd16(cs, (uint16_t)((0x141c) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0xf6)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x12)))); /* fld qword ptr [di + 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x76), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x76] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 8)))); /* fild word ptr [di + 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x76] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x86), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x86] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6e)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6e) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x34)))); /* fild word ptr [di + 0x34] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x86] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_af86_132d(); /* AF86:132D */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x7e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x7e] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x7e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6e)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6e) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x38)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0bbf;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) != (cmp_b)) goto L_0bd2;
L_0bbf:;
    ax = (uint16_t)(0xFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_ac25_051a(); /* AC25:051A */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0bd2:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1420)));
    ds = b1_rd16(cs, (uint16_t)((0x1420) + 2U));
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
 * AF86:0BE7 (phys 0xB0447..0xB0553, size=269B, 99 insns)
 * ============================================================================ */
uint16_t b1_af86_0be7(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x86U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1420)));
    ds = b1_rd16(cs, (uint16_t)((0x1420) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1424)));
    es = b1_rd16(cs, (uint16_t)((0x1424) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x26), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_0c1f;
    goto L_0cdf;
L_0c1f:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0521(); /* 8073:0521 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x6a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_09da(); /* 828F:09DA */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(bp - 0x6a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0x6e), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x6c), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x141c)));
    ds = b1_rd16(cs, (uint16_t)((0x141c) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0x11a)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x12)))); /* fld qword ptr [di + 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x76), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x76] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 8)))); /* fild word ptr [di + 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x76] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x86), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x86] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6e)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6e) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x60)))); /* fild word ptr [di + 0x60] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x86] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_af86_132d(); /* AF86:132D */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x7e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x7e] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x7e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1FU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x6e)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x6e) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x38)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0ccc;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3E7U);
    if ((cmp_a) != (cmp_b)) goto L_0cdf;
L_0ccc:;
    ax = (uint16_t)(0x1FU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_ac25_051a(); /* AC25:051A */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0cdf:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1420)));
    ds = b1_rd16(cs, (uint16_t)((0x1420) + 2U));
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
 * AF86:0CF4 (phys 0xB0554..0xB0649, size=246B, 103 insns)
 * ============================================================================ */
uint16_t b1_af86_0cf4(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x22U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x22);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8006_00d1(); /* 8006:00D1 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x22))); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_0d19;
    goto L_0de4;
L_0d19:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x22))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_81f6_00ac(); /* 81F6:00AC */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0275(); /* 8073:0275 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0275(); /* 8073:0275 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x20);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x141c)));
    ds = b1_rd16(cs, (uint16_t)((0x141c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x8e))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp - 0x10] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0d7f;
    ax = (uint16_t)(0x1U);
    goto L_0d81;
L_0d7f:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0d81:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8))));
    ax = b1_af86_0f70(); /* AF86:0F70 */
    cmp_a = (uint16_t)((sp) + (0x12U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp - 0x10] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_0db2;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x10)))); /* fld qword ptr [bp - 0x10] */
    goto L_0dc5;
L_0db2:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp - 0x18] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0dc9;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x18)))); /* fld qword ptr [bp - 0x18] */
L_0dc5:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
L_0dc9:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x22))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_81f6_0142(); /* 81F6:0142 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0de4:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:0DEA (phys 0xB064A..0xB0713, size=202B, 83 insns)
 * ============================================================================ */
uint16_t b1_af86_0dea(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x1CU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(0x0U));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) == (cmp_b)) goto L_0e01;
    goto L_0ea1;
L_0e01:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8006_00d1(); /* 8006:00D1 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1c))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_81f6_00ac(); /* 81F6:00AC */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0275(); /* 8073:0275 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp - 0x18] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0e58;
    ax = (uint16_t)(0x1U);
    goto L_0e5a;
L_0e58:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0e5a:;
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x10)))); /* fld qword ptr [bp - 0x10] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_af86_11c3(); /* AF86:11C3 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_af86_0fba(); /* AF86:0FBA */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x147CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_call_far(0xF8BEU, 0x0000U, ax, dx); /* ext_sprintf_a */
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0ea1:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0eac;
    ax = (uint16_t)(0x1U);
    goto L_0eae;
L_0eac:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0eae:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:0EB4 (phys 0xB0714..0xB071C, size=9B, 8 insns)
 * ============================================================================ */
uint16_t b1_af86_0eb4(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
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
 * AF86:0EBD (phys 0xB071D..0xB07AD, size=145B, 55 insns)
 * ============================================================================ */
uint16_t b1_af86_0ebd(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x1CU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1420)));
    ds = b1_rd16(cs, (uint16_t)((0x1420) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1424)));
    es = b1_rd16(cs, (uint16_t)((0x1424) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x26), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8073_0521(); /* 8073:0521 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x141c)));
    ds = b1_rd16(cs, (uint16_t)((0x141c) + 2U));
    di = (uint16_t)(b1_rd16(ds, (uint16_t)(si + 0xfa)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 0x14)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x12)))); /* fld qword ptr [di + 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 8)))); /* fild word ptr [di + 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x1c), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x1c] */
    (void)b1_fpu_pop();
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1424)));
    es = b1_rd16(cs, (uint16_t)((0x1424) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 6)))); /* fild word ptr [di + 6] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x1c] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_af86_132d(); /* AF86:132D */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    return ax;
}

/* ============================================================================
 * AF43:137E (phys 0xB07AE..0xB07CF, size=34B, 13 insns)
 * ============================================================================ */
uint16_t b1_af43_137e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF43U, es = 0xAF43U, ss = 0x1130U, cs = 0xAF43U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(bx + si + 0x2b))) + (((uint8_t)(dx & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(bx + si + 0x2b), (uint8_t)(cmp_a));
    b1_wr8(ds, (uint16_t)(bx + si - 0x66), (uint8_t)(b1_rot16(b1_rd8(ds, (uint16_t)(bx + si - 0x66)), 0xABU)));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(0x8380))) + (ax)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(0x8380), (uint16_t)(cmp_a));
    cx = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + si)));
    es = b1_rd16(ds, (uint16_t)((bx + si) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1420)));
    ds = b1_rd16(cs, (uint16_t)((0x1420) + 2U));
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
 * AF86:0F70 (phys 0xB07D0..0xB07F2, size=35B, 15 insns)
 * ============================================================================ */
uint16_t b1_af86_0f70(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x1a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x18))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14))));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x16))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_0f89;
    ax = (uint16_t)(0x1U);
    goto L_0f8c;
L_0f89:;
    ax = (uint16_t)(0x64U);
L_0f8c:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14))));
    return ax;
}

/* ============================================================================
 * AF43:13C3 (phys 0xB07F3..0xB0819, size=39B, 15 insns)
 * ============================================================================ */
uint16_t b1_af43_13c3(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF43U, es = 0xAF43U, ss = 0x1130U, cs = 0xAF43U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xc)))); /* fld qword ptr [bp + 0xc] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_af86_11c3(); /* AF86:11C3 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_af86_10eb(); /* AF86:10EB */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_af86_0fba(); /* AF86:0FBA */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:0FBA (phys 0xB081A..0xB094A, size=305B, 126 insns)
 * ============================================================================ */
uint16_t b1_af86_0fba(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x22U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0fd4;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0fe6;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0fe6;
L_0fd4:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x142c)))); /* fld qword ptr cs:[0x142c] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    goto L_10e5;
L_0fe6:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0ffc;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x1434))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)(ax));
    ax = (uint16_t)(0xFFFFU);
    goto L_0fff;
L_0ffc:;
    ax = (uint16_t)(0x1U);
L_0fff:;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    /* cdq  */
    { int16_t _d = (int16_t)(b1_rd16(cs, (uint16_t)(0x1436))); if (_d != 0) { int32_t _n = ((int32_t)(int16_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    cmp_a = (uint16_t)((ax) - (0x10U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF9CAU, 0x0020U, ax, dx); /* ext_fpu_load_i16 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0xa] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    /* cdq  */
    { int16_t _d = (int16_t)(b1_rd16(cs, (uint16_t)(0x1438))); if (_d != 0) { int32_t _n = ((int32_t)(int16_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    ax = b1_call_far(0xF9CAU, 0x0020U, ax, dx); /* ext_fpu_load_i16 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x1a] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    /* cdq  */
    { int16_t _d = (int16_t)(b1_rd16(cs, (uint16_t)(0x1436))); if (_d != 0) { int32_t _n = ((int32_t)(int16_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    ax = (uint16_t)(dx);
    /* cdq  */
    { int16_t _d = (int16_t)(b1_rd16(cs, (uint16_t)(0x1438))); if (_d != 0) { int32_t _n = ((int32_t)(int16_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_1067;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_1080;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x144e)))); /* fld qword ptr cs:[0x144e] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fst qword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x1a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x22), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x22] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x144c)))); /* fild word ptr cs:[0x144c] */
    goto L_109a;
L_1067:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x143a)))); /* fld qword ptr cs:[0x143a] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fst qword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x1a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x22), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x22] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fld1  */ 0U);
    goto L_109a;
L_1080:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1444)))); /* fld qword ptr cs:[0x1444] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fst qword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x1a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x22), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x22] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x1442)))); /* fild word ptr cs:[0x1442] */
L_109a:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x22] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x12] */
    (void)b1_fpu_pop();
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_10b4;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 2)))); /* fild word ptr [bp - 2] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x12] */
    (void)b1_fpu_pop();
L_10b4:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0xa)))); /* fld qword ptr [bp - 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1456)))); /* fld qword ptr cs:[0x1456] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9E6U, 0x00B4U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fst qword ptr [bp - 0xa] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x12)))); /* fld qword ptr [bp - 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0xa] */
L_10e5:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:10EB (phys 0xB094B..0xB0A22, size=216B, 82 insns)
 * ============================================================================ */
uint16_t b1_af86_10eb(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x12CU);
    cmp_a = (uint16_t)((ax) - (b1_rd16(ss, (uint16_t)(bp + 0xe)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_1106;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_111c;
L_1106:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_1113;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)(0U - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_1116;
L_1113:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
L_1116:;
    /* cdq  */
    { int16_t _d = (int16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); if (_d != 0) { int32_t _n = ((int32_t)(int16_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    ax = (uint16_t)(dx);
L_111c:;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_1146;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_113b;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(0U - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_113e;
L_113b:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
L_113e:;
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 6)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)(ax));
    goto L_11ba;
L_1146:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_1182;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_115e;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_115e;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 6))) + (ax)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(cmp_a));
L_115e:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    cmp_a = (uint16_t)((ax) - (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp + 0xa))) + (ax)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)(cmp_a));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_1179;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp + 0xa))) - (ax)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)(cmp_a));
    goto L_11ba;
L_1179:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x12CU);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_11ba;
    goto L_11b5;
L_1182:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_1191;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_1191;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp + 0xc))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp + 0xc), (uint16_t)(cmp_a));
L_1191:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 6)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp + 0xa))) + (ax)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)(cmp_a));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(0U - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_11ae;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp + 0xa))) + (ax)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)(cmp_a));
    goto L_11ba;
L_11ae:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0xFED4U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_11ba;
L_11b5:;
    b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)(0x0U));
L_11ba:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:11C3 (phys 0xB0A23..0xB0B5F, size=317B, 112 insns)
 * ============================================================================ */
uint16_t b1_af86_11c3(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x1EU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((cmp_a) != (cmp_b)) goto L_11de;
L_11d9:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_12fa;
L_11de:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_120b;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_11d9;
    ax = (uint16_t)(0xFFFFU);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF9CAU, 0x0020U, ax, dx); /* ext_fpu_load_i16 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp + 0xa] */
    (void)b1_fpu_pop();
    goto L_1210;
L_120b:;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x1U));
L_1210:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9E6U, 0x0078U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF8BBU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)((uint32_t)b1_fpu_top())); /* fst qword ptr [bp - 0xe] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9CAU, 0x0083U, ax, dx); /* ext_fpu_trunc_to_int */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFF1U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_11d9;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0x1442)))); /* fild word ptr cs:[0x1442] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x1e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x1e] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0xe)))); /* fld qword ptr [bp - 0xe] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr [bp - 0x1e] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1456)))); /* fld qword ptr cs:[0x1456] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9E6U, 0x00B4U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x16] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x16] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr cs:[0x145e] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF8BBU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9CAU, 0x0083U, ax, dx); /* ext_fpu_trunc_to_int */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xC8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_12b7;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x64U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_12af;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_12d8;
L_12af:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    cmp_a = (uint16_t)((ax) - (0x64U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_12d8;
L_12b7:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x1F4U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_12cc;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    cmp_a = (uint16_t)((ax) + (0x64U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    /* cdq  */
    { int16_t _d = (int16_t)(b1_rd16(cs, (uint16_t)(0x1466))); if (_d != 0) { int32_t _n = ((int32_t)(int16_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    goto L_12d8;
L_12cc:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    cmp_a = (uint16_t)((ax) + (0x1F4U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    /* cdq  */
    { int16_t _d = (int16_t)(b1_rd16(cs, (uint16_t)(0x144c))); if (_d != 0) { int32_t _n = ((int32_t)(int16_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
L_12d8:;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 6))) + (0x10U)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(cmp_a));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x64U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_12ec;
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x64U));
L_12ec:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x1436))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
L_12fa:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:1300 (phys 0xB0B60..0xB0B8C, size=45B, 21 insns)
 * ============================================================================ */
uint16_t b1_af86_1300(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_1310;
    ax = (uint16_t)(0xFFF1U);
    goto L_1329;
L_1310:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_131d;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)(0U - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_1320;
L_131d:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
L_1320:;
    /* cdq  */
    { int16_t _d = (int16_t)(b1_rd16(cs, (uint16_t)(0x1436))); if (_d != 0) { int32_t _n = ((int32_t)(int16_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    cmp_a = (uint16_t)((ax) - (0x10U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_1329:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:132D (phys 0xB0B8D..0xB0BD1, size=69B, 33 insns)
 * ============================================================================ */
uint16_t b1_af86_132d(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x12) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [di + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_134d;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x12) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0xa)))); /* fld qword ptr [di + 0xa] */
    goto L_1366;
L_134d:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x12) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [di + 2] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_136a;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x12) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 2)))); /* fld qword ptr [di + 2] */
L_1366:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp + 0xa] */
    (void)b1_fpu_pop();
L_136a:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:1372 (phys 0xB0BD2..0xB0C13, size=66B, 31 insns)
 * ============================================================================ */
uint16_t b1_af86_1372(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_139c;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x143a)))); /* fld qword ptr cs:[0x143a] */
    goto L_13a2;
L_139c:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x1468)))); /* fld qword ptr cs:[0x1468] */
L_13a2:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0xc] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 4)))); /* fld dword ptr [bp - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0xc] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * AF86:13B4 (phys 0xB0C14..0xB0C7B, size=104B, 45 insns)
 * ============================================================================ */
uint16_t b1_af86_13b4(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xAF86U, es = 0xAF86U, ss = 0x1130U, cs = 0xAF86U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1428)));
    ds = b1_rd16(cs, (uint16_t)((0x1428) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_13d2;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    /* cwde  */
    goto L_1416;
L_13d2:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    ax = b1_8073_0521(); /* 8073:0521 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 0xc)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x12)))); /* fld qword ptr [di + 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1480U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_call_far(0xF8BEU, 0x004AU, ax, dx); /* ext_sprintf_len */
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
L_1416:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B0CF:0000 (phys 0xB0CF0..0xB0FDF, size=752B, 275 insns)
 * ============================================================================ */
uint16_t b1_b0cf_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB0CFU, es = 0xB0CFU, ss = 0x1130U, cs = 0xB0CFU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xB0U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x42c)));
    ds = b1_rd16(cs, (uint16_t)((0x42c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x430)));
    es = b1_rd16(cs, (uint16_t)((0x430) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x26), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    b1_wr16(ss, (uint16_t)(bp - 0x1e), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e))));
    ax = b1_828f_09da(); /* 828F:09DA */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(bp - 0xa8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0x42), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x40), (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e))));
    ax = b1_90a4_0000(); /* 90A4:0000 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x42)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x42) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x38))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0066;
    goto L_0197;
L_0066:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x434)));
    ds = b1_rd16(cs, (uint16_t)((0x434) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0090;
    ax = b1_call_far(0xECF2U, 0x00AEU, ax, dx);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0089;
L_0089:;
    ax = b1_call_far(0xEFEBU, 0x060DU, ax, dx); /* ext_vrtx_sleep_80ms */
    goto L_0066;
L_0090:;
    b1_wr16(ss, (uint16_t)(bp - 0x1c), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_90a4_01c7(); /* 90A4:01C7 */
    ax = b1_90a4_02fc(); /* 90A4:02FC */
    ax = b1_90a4_0513(); /* 90A4:0513 */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x26);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12FU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_822b_0070(); /* 822B:0070 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x2e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x130U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_822b_0070(); /* 822B:0070 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x26);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x2e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x42)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x42) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3e)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x14CU);
    if ((cmp_a) != (cmp_b)) goto L_016c;
    ax = b1_9278_095e(); /* 9278:095E */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x36);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x138U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_822b_0070(); /* 822B:0070 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x3e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x139U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_822b_0070(); /* 822B:0070 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x36);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x3e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_016c:;
    b1_wr16(ss, (uint16_t)(bp - 0x1c), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x434)));
    ds = b1_rd16(cs, (uint16_t)((0x434) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0197:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x438)));
    ds = b1_rd16(cs, (uint16_t)((0x438) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF2EBU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0197;
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x8U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x42)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x42) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3e))));
    ax = b1_ac25_0904(); /* AC25:0904 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAC25U, 0x0870U, ax, dx); /* meas_ipc_notify */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(0x5FU));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x438)));
    ds = b1_rd16(cs, (uint16_t)((0x438) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x42)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x42) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAC25U, 0x0870U, ax, dx); /* meas_ipc_notify */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xEU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x438)));
    ds = b1_rd16(cs, (uint16_t)((0x438) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF5F3U, 0x0F3CU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0224;
L_0224:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_022d;
L_022d:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xb0);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xac);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e))));
    ax = b1_a785_0b8f(); /* A785:0B8F */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))));
    ax = b1_ac25_08ce(); /* AC25:08CE */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [bp - 0xac] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd dword ptr [bp - 0xb0] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x26), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x26] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))));
    ax = b1_ac25_08ce(); /* AC25:08CE */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [bp - 0xac] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd dword ptr [bp - 0xb0] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x2e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x2e] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x26);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x2e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x42)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x42) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3e)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x14CU);
    if ((cmp_a) == (cmp_b)) goto L_02b4;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x42)));
    if ((cmp_a) == (cmp_b)) goto L_02b4;
L_02b4:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xb0);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xac);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x42)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x42) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x42))));
    ax = b1_a785_0b8f(); /* A785:0B8F */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    ax = b1_ac25_08ce(); /* AC25:08CE */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [bp - 0xac] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd dword ptr [bp - 0xb0] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x36), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x36] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))));
    ax = b1_ac25_08ce(); /* AC25:08CE */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    return ax;
}

/* ============================================================================
 * B0FE:0000 (phys 0xB0FE0..0xB111A, size=315B, 109 insns)
 * ============================================================================ */
uint16_t b1_b0fe_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB0FEU, es = 0xB0FEU, ss = 0x1130U, cs = 0xB0FEU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + si)));
    es = b1_rd16(ss, (uint16_t)((bp + si) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [bp - 0xac] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd dword ptr [bp - 0xb0] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x3e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x3e] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x36);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x3e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1DU);
    goto L_0055;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x2e), (uint16_t)((uint32_t)b1_fpu_top())); /* fst qword ptr [bp - 0x2e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x26), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x26] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x26);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x2e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
L_0055:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x26);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12FU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_822b_0134(); /* 822B:0134 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x2e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x130U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_822b_0134(); /* 822B:0134 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x42)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x42) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3e)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x14CU);
    if ((cmp_a) != (cmp_b)) goto L_00c0;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x36);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x138U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_822b_0134(); /* 822B:0134 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x3e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x139U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_822b_0134(); /* 822B:0134 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_00c0:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x43e))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x43c))));
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x133U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x130U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12FU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_90a4_081f(); /* 90A4:081F */
    cmp_a = (uint16_t)((sp) + (0xEU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x42)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x42) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3e)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x14CU);
    if ((cmp_a) != (cmp_b)) goto L_0116;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x43e))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x43c))));
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x139U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x138U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_90a4_081f(); /* 90A4:081F */
    cmp_a = (uint16_t)((sp) + (0xEU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0116:;
    ax = b1_adda_10ab(); /* ADDA:10AB */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e))));
    ax = b1_adda_10e3(); /* ADDA:10E3 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x42c)));
    ds = b1_rd16(cs, (uint16_t)((0x42c) + 2U));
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
 * B113:0000 (phys 0xB1130..0xB1432, size=771B, 257 insns)
 * ============================================================================ */
uint16_t b1_b113_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB113U, es = 0xB113U, ss = 0x1130U, cs = 0xB113U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x16U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)(0x0U));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10e8)));
    ds = b1_rd16(cs, (uint16_t)((0x10e8) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10ec)));
    es = b1_rd16(cs, (uint16_t)((0x10ec) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x26), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16))));
    ax = b1_call_far(0x901BU, 0x067DU, ax, dx); /* meas_update_readout_visibility */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10ec)));
    es = b1_rd16(cs, (uint16_t)((0x10ec) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
L_0054:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xe)));
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0062;
    goto L_01b9;
L_0062:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_006b;
    goto L_01b9;
L_006b:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_009f;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_00a4;
L_009f:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 6))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(cmp_a));
    goto L_0054;
L_00a4:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_00c0;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_00c5;
L_00c0:;
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(0x270FU));
L_00c5:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x23U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x16U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_adda_132c(); /* ADDA:132C */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_011e;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_adda_13c5(); /* ADDA:13C5 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x16U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    goto L_0158;
L_011e:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_adda_197f(); /* ADDA:197F */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x17U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x24U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_828f_0560(); /* 828F:0560 */
L_0158:;
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x11U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0178;
    goto L_009f;
L_0178:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0191;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_b113_0f4b(); /* B113:0F4B */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0191;
    goto L_02e0;
L_0191:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    if ((cmp_a) != (cmp_b)) goto L_019c;
    goto L_009f;
L_019c:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_01a5;
    goto L_009f;
L_01a5:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b113_0f4b(); /* B113:0F4B */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_01b6;
    goto L_009f;
L_01b6:;
    goto L_02e0;
L_01b9:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10f0)));
    ds = b1_rd16(cs, (uint16_t)((0x10f0) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_01e3;
    ax = b1_call_far(0xECF2U, 0x00AEU, ax, dx);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_01dc;
    goto L_02e0;
L_01dc:;
    ax = b1_call_far(0xEFEBU, 0x060DU, ax, dx); /* ext_vrtx_sleep_80ms */
    goto L_01b9;
L_01e3:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bb96_0000(); /* BB96:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_020a;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1118U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAC25U, 0x0870U, ax, dx); /* meas_ipc_notify */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_020a:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10f4)));
    ds = b1_rd16(cs, (uint16_t)((0x10f4) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_b113_06f9(); /* B113:06F9 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0298;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    bx = (uint16_t)(0x23DU);
    cx = (uint16_t)(0x3U);
L_0232:;
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(cs, (uint16_t)(bx)));
    if (--cx != 0U) goto L_0232;
    if ((cmp_a) != (cmp_b)) goto L_0273;
    switch (bx >> 1) {
    default: break;
    }
    cmp_a = (uint16_t)((cx) - 1U); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(bx + di + 1))) + (((uint8_t)(cx & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(bx + di + 1), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((dx) - 1U); cmp_b = 0U; dx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(bx + si + 2))) + (bx)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(bx + si + 2), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((bx) - 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((((uint8_t)((ax >> 8) & 0xFFU))) + (b1_rd8(ds, (uint16_t)(di + 2)))); cmp_b = 0U; ax = (uint16_t)((ax & 0x00FFU) | (((uint16_t)(cmp_a) & 0xFFU) << 8));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_b113_0303(); /* B113:0303 */
    goto L_0270;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_b113_049a(); /* B113:049A */
    goto L_0270;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_b113_0519(); /* B113:0519 */
L_0270:;
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0273:;
    ax = b1_adda_10ab(); /* ADDA:10AB */
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10ec)));
    es = b1_rd16(cs, (uint16_t)((0x10ec) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0298;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_0298;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_adda_10e3(); /* ADDA:10E3 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0298:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10f4)));
    ds = b1_rd16(cs, (uint16_t)((0x10f4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_02b1;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1118U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAC25U, 0x0870U, ax, dx); /* meas_ipc_notify */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_02b1:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x110EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAC25U, 0x0870U, ax, dx); /* meas_ipc_notify */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_02d1;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1116U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAC25U, 0x0870U, ax, dx); /* meas_ipc_notify */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_02d1:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10f0)));
    ds = b1_rd16(cs, (uint16_t)((0x10f0) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_02e0:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10ec)));
    es = b1_rd16(cs, (uint16_t)((0x10ec) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10e8)));
    ds = b1_rd16(cs, (uint16_t)((0x10e8) + 2U));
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
 * B113:0303 (phys 0xB1433..0xB15C9, size=407B, 151 insns)
 * ============================================================================ */
uint16_t b1_b113_0303(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB113U, es = 0xB113U, ss = 0x1130U, cs = 0xB113U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xEU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1c)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1e)));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
L_0320:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xe)));
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_032e;
    goto L_03e8;
L_032e:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0337;
    goto L_03e8;
L_0337:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_03e2;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_03e2;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xCBU);
    if ((cmp_a) != (cmp_b)) goto L_037c;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x1U));
    goto L_0390;
L_037c:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0390:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_03cc;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x11U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_03b3;
    goto L_047b;
L_03b3:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_b113_0c2b(); /* B113:0C2B */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_03cc;
    goto L_0494;
L_03cc:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    ax = b1_call_far(0xEEB5U, 0x01B1U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_03e2:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_0320;
L_03e8:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_03f6;
    ax = (uint16_t)(0x8U);
L_03f6:;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
L_03f9:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xe)));
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0407;
    goto L_0494;
L_0407:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0475;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_call_far(0xE93EU, 0x07F3U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0475;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_045f;
    ax = (uint16_t)(0xFFFEU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_b113_0d14(); /* B113:0D14 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0494;
L_045f:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    ax = b1_call_far(0xEEB5U, 0x01B1U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0475:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_03f9;
L_047b:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_b113_0d14(); /* B113:0D14 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0494;
    goto L_03cc;
L_0494:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B113:049A (phys 0xB15CA..0xB1648, size=127B, 48 insns)
 * ============================================================================ */
uint16_t b1_b113_049a(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB113U, es = 0xB113U, ss = 0x1130U, cs = 0xB113U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1c)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1e)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x11U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_04fa;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc))));
    ax = b1_b113_0c2b(); /* B113:0C2B */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0513;
L_04e4:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc))));
    ax = b1_b113_0dba(); /* B113:0DBA */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0513;
L_04fa:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc))));
    ax = b1_b113_0d14(); /* B113:0D14 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_04e4;
L_0513:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B113:0519 (phys 0xB1649..0xB1828, size=480B, 185 insns)
 * ============================================================================ */
uint16_t b1_b113_0519(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB113U, es = 0xB113U, ss = 0x1130U, cs = 0xB113U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xA0U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x9a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc))));
    ax = b1_828f_09da(); /* 828F:09DA */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(bp - 0x9a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0x9e), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x9c), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc))));
    ax = b1_90a4_0000(); /* 90A4:0000 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x9e)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x9e) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x38))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_05bf;
    ax = (uint16_t)(0x14CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b113_0cbf(); /* B113:0CBF */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12FU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_822b_0070(); /* 822B:0070 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x130U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_822b_0070(); /* 822B:0070 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x138U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_822b_0070(); /* 822B:0070 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x20);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x139U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_822b_0070(); /* 822B:0070 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0697;
L_05bf:;
    ax = (uint16_t)(0xC8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x34);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10f8)));
    ds = b1_rd16(cs, (uint16_t)((0x10f8) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF2EBU, 0x014FU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_05eb;
    ax = b1_call_far(0xECF2U, 0x00AEU, ax, dx);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_05bf;
    goto L_06f3;
L_05eb:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8U);
    if ((uint16_t)(cmp_a) < (uint16_t)(cmp_b)) goto L_05fd;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x9e)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x9e) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
L_05fd:;
    b1_wr16(ss, (uint16_t)(bp - 0xa0), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x26), (uint16_t)(0x5FU));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10f8)));
    ds = b1_rd16(cs, (uint16_t)((0x10f8) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x24), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa0)));
    b1_wr16(ss, (uint16_t)(bp - 0x22), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x26);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAC25U, 0x0870U, ax, dx); /* meas_ipc_notify */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xEU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x34);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10f8)));
    ds = b1_rd16(cs, (uint16_t)((0x10f8) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF2EBU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x32))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0684;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x2c))));
    ax = b1_ac25_08ce(); /* AC25:08CE */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x2e))));
    ax = b1_ac25_08ce(); /* AC25:08CE */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x28))));
    ax = b1_ac25_08ce(); /* AC25:08CE */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x18] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x2a))));
    ax = b1_ac25_08ce(); /* AC25:08CE */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x20] */
    (void)b1_fpu_pop();
    goto L_0697;
L_0684:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)((uint32_t)b1_fpu_top())); /* fst qword ptr [bp - 0x20] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)((uint32_t)b1_fpu_top())); /* fst qword ptr [bp - 0x18] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fst qword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
L_0697:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x20);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_06f3:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B113:06F9 (phys 0xB1829..0xB1B38, size=784B, 282 insns)
 * ============================================================================ */
uint16_t b1_b113_06f9(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB113U, es = 0xB113U, ss = 0x1130U, cs = 0xB113U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x22U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_b113_0aa1(); /* B113:0AA1 */
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0711;
L_0711:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1c)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1e)));
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(dx));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x0U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
L_072b:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xe)));
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0739;
    goto L_08ee;
L_0739:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0742;
    goto L_0958;
L_0742:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x16);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0773;
    goto L_08e8;
L_0773:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_077c;
    goto L_08e8;
L_077c:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x1a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xCBU);
    if ((cmp_a) == (cmp_b)) goto L_07a1;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x14AU);
    if ((cmp_a) == (cmp_b)) goto L_07a1;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x49U);
    if ((cmp_a) != (cmp_b)) goto L_07a8;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x1a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFEU);
    if ((cmp_a) == (cmp_b)) goto L_07a8;
L_07a1:;
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(0x1U));
    goto L_07bc;
L_07a8:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_07bc:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_07c5;
    goto L_08e8;
L_07c5:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x16U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x11U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_07f6;
    goto L_08e8;
L_07f6:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_b113_0b37(); /* B113:0B37 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x11U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0845;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0845;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    if ((uint16_t)(cmp_a) < (uint16_t)(cmp_b)) goto L_0845;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xe)));
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0850;
L_0845:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    ax = b1_b113_0b37(); /* B113:0B37 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0850:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x22U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x22U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_08a6;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x24U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x24U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_08a6:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x1a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_ac25_0000(); /* AC25:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0xa))) + (ax)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(cmp_a));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x22U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_08e8;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x24U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_828f_0560(); /* 828F:0560 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_08e8:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_072b;
L_08ee:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_08f7;
L_08f7:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1116U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAC25U, 0x0870U, ax, dx); /* meas_ipc_notify */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10f4)));
    ds = b1_rd16(cs, (uint16_t)((0x10f4) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10fc)));
    ds = b1_rd16(cs, (uint16_t)((0x10fc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 0x22), (uint16_t)(0x5EU));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10f8)));
    ds = b1_rd16(cs, (uint16_t)((0x10f8) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))); cmp_b = (uint16_t)(0x18U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_0930;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    goto L_0933;
L_0930:;
    ax = (uint16_t)(0x18U);
L_0933:;
    b1_wr16(ss, (uint16_t)(bp - 0x1e), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    cmp_a = (uint16_t)((ax) - (b1_rd16(ss, (uint16_t)(bp - 0x1e)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1100)));
    ds = b1_rd16(cs, (uint16_t)((0x1100) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x1c), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x22);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAC25U, 0x0870U, ax, dx); /* meas_ipc_notify */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0958:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0975;
L_0975:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_call_far(0xE93EU, 0x07F3U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0988;
L_0988:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x14AU);
    if ((cmp_a) == (cmp_b)) goto L_09a3;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x49U);
    if ((cmp_a) != (cmp_b)) goto L_09aa;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x1a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFEU);
    if ((cmp_a) == (cmp_b)) goto L_09aa;
L_09a3:;
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(0x1U));
    goto L_09be;
L_09aa:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_09be:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_09c7;
L_09c7:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_b113_0b37(); /* B113:0B37 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x16U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_adda_132c(); /* ADDA:132C */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_adda_13c5(); /* ADDA:13C5 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    return ax;
}

/* ============================================================================
 * B0FE:0B59 (phys 0xB1B39..0xB1BD0, size=152B, 56 insns)
 * ============================================================================ */
uint16_t b1_b0fe_0b59(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB0FEU, es = 0xB0FEU, ss = 0x1130U, cs = 0xB0FEU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    ax = (uint16_t)(0x16U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x11U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0bac;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0bac;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    if ((uint16_t)(cmp_a) < (uint16_t)(cmp_b)) goto L_0bac;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xe)));
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0bb7;
L_0bac:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    ax = b1_b113_0b37(); /* B113:0B37 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0bb7:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x1a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_ac25_0000(); /* AC25:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0xa))) + (ax)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(cmp_a));
    ax = b1_call_far(0xECF2U, 0x00AEU, ax, dx);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0bdb;
L_0bdb:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1112U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAC25U, 0x0870U, ax, dx); /* meas_ipc_notify */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B113:0AA1 (phys 0xB1BD1..0xB1C66, size=150B, 58 insns)
 * ============================================================================ */
uint16_t b1_b113_0aa1(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB113U, es = 0xB113U, ss = 0x1130U, cs = 0xB113U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0aa9:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10f8)));
    ds = b1_rd16(cs, (uint16_t)((0x10f8) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF2EBU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0aa9;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x110CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAC25U, 0x0870U, ax, dx); /* meas_ipc_notify */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1110U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAC25U, 0x0870U, ax, dx); /* meas_ipc_notify */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x61U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10f8)));
    ds = b1_rd16(cs, (uint16_t)((0x10f8) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAC25U, 0x0870U, ax, dx); /* meas_ipc_notify */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0b01:;
    ax = (uint16_t)(0xC8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10f8)));
    ds = b1_rd16(cs, (uint16_t)((0x10f8) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF2EBU, 0x014FU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0b2e;
    ax = b1_call_far(0xECF2U, 0x00AEU, ax, dx);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0b01;
L_0b2e:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B113:0B37 (phys 0xB1C67..0xB1CD7, size=113B, 43 insns)
 * ============================================================================ */
uint16_t b1_b113_0b37(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB113U, es = 0xB113U, ss = 0x1130U, cs = 0xB113U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xFCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0b84;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x11U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_c7bf_107d(); /* C7BF:107D */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = b1_9b4e_0000(); /* 9B4E:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
L_0b84:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(cs, (uint16_t)(0x111a))); cmp_b = (uint16_t)(0x0U);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((ax) + (0x4U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    return ax;
}

/* ============================================================================
 * B0FE:0CF8 (phys 0xB1CD8..0xB1D0D, size=54B, 19 insns)
 * ============================================================================ */
uint16_t b1_b0fe_0cf8(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB0FEU, es = 0xB0FEU, ss = 0x1130U, cs = 0xB0FEU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xfc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_bada_0145(); /* BADA:0145 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xfc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_c99a_0796(); /* C99A:0796 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))); cmp_b = (uint16_t)(0x0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x1EU));
    return ax;
}

/* ============================================================================
 * B0FE:0D2E (phys 0xB1D0E..0xB1D5A, size=77B, 16 insns)
 * ============================================================================ */
uint16_t b1_b0fe_0d2e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB0FEU, es = 0xB0FEU, ss = 0x1130U, cs = 0xB0FEU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0xFEU));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAC25U, 0x0870U, ax, dx); /* meas_ipc_notify */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0d75;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x46);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a55e_0000(); /* A55E:0000 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0xFEU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x46);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a55e_0627(); /* A55E:0627 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0d75:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B113:0C2B (phys 0xB1D5B..0xB1D5D, size=3B, 3 insns)
 * ============================================================================ */
uint16_t b1_b113_0c2b(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB113U, es = 0xB113U, ss = 0x1130U, cs = 0xB113U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    return ax;
}

/* ============================================================================
 * B0FE:0D7E (phys 0xB1D5E..0xB1DEE, size=145B, 49 insns)
 * ============================================================================ */
uint16_t b1_b0fe_0d7e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB0FEU, es = 0xB0FEU, ss = 0x1130U, cs = 0xB0FEU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_90a4_0000(); /* 90A4:0000 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0e06;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0xFFFEU);
    if ((cmp_a) != (cmp_b)) goto L_0dfb;
    ax = b1_adda_10ab(); /* ADDA:10AB */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_adda_10e3(); /* ADDA:10E3 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x12CU));
L_0db2:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x14CU);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_0e06;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_822b_02a5(); /* 822B:02A5 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xc) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0df6;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_8189_00be(); /* 8189:00BE */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    es = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = b1_call_far(cs, (uint16_t)(b1_rd16(es, (uint16_t)(bx + 4))), ax, dx); /* indirect lcall */
    ax = b1_call_far(0xECF2U, 0x00AEU, ax, dx);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0e06;
L_0df6:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    goto L_0db2;
L_0dfb:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = b1_b113_0cbf(); /* B113:0CBF */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0e06:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B113:0CBF (phys 0xB1DEF..0xB1E43, size=85B, 35 insns)
 * ============================================================================ */
uint16_t b1_b113_0cbf(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB113U, es = 0xB113U, ss = 0x1130U, cs = 0xB113U;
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
    ax = b1_8189_00be(); /* 8189:00BE */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x10)));
    cmp_a = (uint16_t)((ax) | (b1_rd16(ds, (uint16_t)(di + 0x12)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0d07;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x10)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x12)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
L_0cee:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_0d07;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b113_0cbf(); /* B113:0CBF */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 8))) + (0x2U)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(cmp_a));
    goto L_0cee;
L_0d07:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = b1_call_far(cs, (uint16_t)(b1_rd16(es, (uint16_t)(bx + 4))), ax, dx); /* indirect lcall */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B113:0D14 (phys 0xB1E44..0xB1EE9, size=166B, 64 insns)
 * ============================================================================ */
uint16_t b1_b113_0d14(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB113U, es = 0xB113U, ss = 0x1130U, cs = 0xB113U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x7EU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_90a4_0000(); /* 90A4:0000 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0xFFFEU);
    if ((cmp_a) == (cmp_b)) goto L_0d39;
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(0x1U));
    goto L_0d68;
L_0d39:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x7a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_828f_09da(); /* 828F:09DA */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(bp - 0x7a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0x7e), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x7c), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x7e)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x7e) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3a)));
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3c)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_0d68;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x12))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(cmp_a));
L_0d68:;
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(0x0U));
L_0d6d:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0db1;
L_0d75:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b113_0eb6(); /* B113:0EB6 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0d96;
    ax = b1_call_far(0xECF2U, 0x00AEU, ax, dx);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(ax));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0d75;
    goto L_0db1;
L_0d96:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_933e_0000(); /* 933E:0000 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x14))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(cmp_a));
    goto L_0d6d;
L_0db1:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B113:0DBA (phys 0xB1EEA..0xB1FE5, size=252B, 101 insns)
 * ============================================================================ */
uint16_t b1_b113_0dba(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB113U, es = 0xB113U, ss = 0x1130U, cs = 0xB113U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0xFFFEU);
    if ((cmp_a) == (cmp_b)) goto L_0dcb;
    goto L_0e65;
L_0dcb:;
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
L_0dd5:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x6U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0dde;
    goto L_0eb0;
L_0dde:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_8112_0197(); /* 8112:0197 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_0e5f;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    ax = b1_822b_02a5(); /* 822B:02A5 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0e40;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x10))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0e5f;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x122U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    goto L_0e5c;
L_0e40:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    cmp_a = (uint16_t)((ax) + (0x1EU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_81f6_0142(); /* 81F6:0142 */
L_0e5c:;
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0e5f:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_0dd5;
L_0e65:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = b1_822b_02a5(); /* 822B:02A5 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0e94;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x122U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    goto L_0ead;
L_0e94:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    cmp_a = (uint16_t)((ax) + (0x1EU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_81f6_0142(); /* 81F6:0142 */
L_0ead:;
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0eb0:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B113:0EB6 (phys 0xB1FE6..0xB207A, size=149B, 55 insns)
 * ============================================================================ */
uint16_t b1_b113_0eb6(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB113U, es = 0xB113U, ss = 0x1130U, cs = 0xB113U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0xC8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xEU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10f8)));
    ds = b1_rd16(cs, (uint16_t)((0x10f8) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF2EBU, 0x014FU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0f43;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10fc)));
    ds = b1_rd16(cs, (uint16_t)((0x10fc) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) + 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di), (uint16_t)(cmp_a));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x12U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0f3e;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1100)));
    ds = b1_rd16(cs, (uint16_t)((0x1100) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0f3e;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x12U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0f01;
    ax = (uint16_t)(0x12U);
L_0f01:;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x5EU));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10f8)));
    ds = b1_rd16(cs, (uint16_t)((0x10f8) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAC25U, 0x0870U, ax, dx); /* meas_ipc_notify */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1100)));
    ds = b1_rd16(cs, (uint16_t)((0x1100) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) - (ax)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di), (uint16_t)(cmp_a));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10fc)));
    ds = b1_rd16(cs, (uint16_t)((0x10fc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
L_0f3e:;
    ax = (uint16_t)(0x1U);
    goto L_0f45;
L_0f43:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0f45:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B113:0F4B (phys 0xB207B..0xB2217, size=413B, 157 insns)
 * ============================================================================ */
uint16_t b1_b113_0f4b(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB113U, es = 0xB113U, ss = 0x1130U, cs = 0xB113U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bb96_0000(); /* BB96:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0f70;
    goto L_10df;
L_0f70:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x24U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0f8d;
    goto L_10df;
L_0f8d:;
    ax = b1_call_far(0xECF2U, 0x00AEU, ax, dx);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0f9c;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_10e2;
L_0f9c:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10ec)));
    es = b1_rd16(cs, (uint16_t)((0x10ec) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0fae;
    goto L_10d7;
L_0fae:;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x22)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_1030;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1104)));
    ds = b1_rd16(cs, (uint16_t)((0x1104) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF2EBU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0fe2;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10ec)));
    es = b1_rd16(cs, (uint16_t)((0x10ec) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_1030;
L_0fe2:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10ec)));
    es = b1_rd16(cs, (uint16_t)((0x10ec) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a))));
    ax = b1_adda_1295(); /* ADDA:1295 */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1104)));
    ds = b1_rd16(cs, (uint16_t)((0x1104) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_call_far(0xC7BFU, 0x07EFU, ax, dx); /* wfm_router_publish */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8006_01ab(); /* 8006:01AB */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_1030:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x16U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10ec)));
    es = b1_rd16(cs, (uint16_t)((0x10ec) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a))));
    ax = b1_828f_01ee(); /* 828F:01EE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10ec)));
    es = b1_rd16(cs, (uint16_t)((0x10ec) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x24)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_10d7;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1108)));
    ds = b1_rd16(cs, (uint16_t)((0x1108) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF2EBU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_1088;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10ec)));
    es = b1_rd16(cs, (uint16_t)((0x10ec) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_10d7;
L_1088:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x10ec)));
    es = b1_rd16(cs, (uint16_t)((0x10ec) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a))));
    ax = b1_adda_1295(); /* ADDA:1295 */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1108)));
    ds = b1_rd16(cs, (uint16_t)((0x1108) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_call_far(0xC7BFU, 0x07EFU, ax, dx); /* wfm_router_publish */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8006_01ab(); /* 8006:01AB */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_10d7:;
    ax = b1_call_far(0xEFEBU, 0x060DU, ax, dx); /* ext_vrtx_sleep_80ms */
    goto L_0f70;
L_10df:;
    ax = (uint16_t)(0x1U);
L_10e2:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B225:0000 (phys 0xB2250..0xB2490, size=577B, 219 insns)
 * ============================================================================ */
uint16_t b1_b225_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB225U, es = 0xB225U, ss = 0x1130U, cs = 0xB225U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x20U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x242)));
    ds = b1_rd16(cs, (uint16_t)((0x242) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x246)));
    ds = b1_rd16(cs, (uint16_t)((0x246) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x3c), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x3c] */
    (void)b1_fpu_pop();
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(0x69U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x24a)));
    ds = b1_rd16(cs, (uint16_t)((0x24a) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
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
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x20);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x24a)));
    ds = b1_rd16(cs, (uint16_t)((0x24a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF2EBU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1c))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e))));
    ax = b1_call_far(0xF9CAU, 0x0049U, ax, dx); /* ext_fpu_load_u32 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr cs:[0x24e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0xe] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa3d_00ca(); /* AA3D:00CA */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa3d_00ca(); /* AA3D:00CA */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x256)));
    ds = b1_rd16(cs, (uint16_t)((0x256) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0xe)))); /* fld qword ptr [bp - 0xe] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x246)));
    ds = b1_rd16(cs, (uint16_t)((0x246) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)((uint32_t)b1_fpu_top())); /* fst qword ptr [di + 0x1a] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x25a)));
    ds = b1_rd16(cs, (uint16_t)((0x25a) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
L_00c5:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_00e4;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_a927_0489(); /* A927:0489 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    goto L_00c5;
L_00e4:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x25e)))); /* fld qword ptr cs:[0x25e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0x266] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0xe] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x16] */
    (void)b1_fpu_pop();
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
L_00fd:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0138;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    si = (uint16_t)(((uint16_t)(si) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((si) + (b1_rd16(cs, (uint16_t)(0x26e)))); cmp_b = 0U; si = (uint16_t)(cmp_a);
    es = (uint16_t)(b1_rd16(cs, (uint16_t)(0x270)));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x276))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x272)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x274)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x16)))); /* fld qword ptr [bp - 0x16] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fst qword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(es, (uint16_t)(si), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr es:[si] */
    (void)b1_fpu_pop();
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_00fd;
L_0138:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0xe)))); /* fld qword ptr [bp - 0xe] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x278)));
    ds = b1_rd16(cs, (uint16_t)((0x278) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x1c), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x1c] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x27c)))); /* fld qword ptr cs:[0x27c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x14), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x14] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0xe)))); /* fld qword ptr [bp - 0xe] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x48), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x48] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0xe)))); /* fld qword ptr [bp - 0xe] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr cs:[0x284] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr cs:[0x28c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x40), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x40] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x284)))); /* fld qword ptr cs:[0x284] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x246)));
    ds = b1_rd16(cs, (uint16_t)((0x246) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x28c)))); /* fld qword ptr cs:[0x28c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x2c), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x2c] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x294)))); /* fld qword ptr cs:[0x294] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x29c)))); /* fld qword ptr cs:[0x29c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x34), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x34] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x266)))); /* fld qword ptr cs:[0x266] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x2a4)))); /* fld qword ptr cs:[0x2a4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x24), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x24] */
    (void)b1_fpu_pop();
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x200U));
    b1_wr16(ds, (uint16_t)(di + 0x22), (uint16_t)(0x200U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x2ac)))); /* fld qword ptr cs:[0x2ac] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x278)));
    ds = b1_rd16(cs, (uint16_t)((0x278) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x294)))); /* fld qword ptr cs:[0x294] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)(0x1400U));
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(0x200U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x266)))); /* fld qword ptr cs:[0x266] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x34), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x34] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x294)))); /* fld qword ptr cs:[0x294] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x2c), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x2c] */
    (void)b1_fpu_pop();
    b1_wr16(ds, (uint16_t)(di + 0x3e), (uint16_t)(0x1400U));
    b1_wr16(ds, (uint16_t)(di + 0x3c), (uint16_t)(0x200U));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x200U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_00f0(); /* A85C:00F0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_00f0(); /* A85C:00F0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x2b4)));
    ds = b1_rd16(cs, (uint16_t)((0x2b4) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xFFFFU));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(0xFFFFU));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 2] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0xc), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0xc] */
    (void)b1_fpu_pop();
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B251:0000 (phys 0xB2510..0xB263B, size=300B, 121 insns)
 * ============================================================================ */
uint16_t b1_b251_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB251U, es = 0xB251U, ss = 0x1130U, cs = 0xB251U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x1AU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x10)))); /* fld qword ptr [di + 0x10] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0402(); /* CF28:0402 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa3d_0000(); /* AA3D:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x71c)))); /* fld qword ptr cs:[0x71c] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x10)))); /* fld qword ptr [bp - 0x10] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_b38c_0372(); /* B38C:0372 */
    cmp_a = (uint16_t)((sp) + (0x18U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_009a;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa3d_0000(); /* AA3D:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x71c)))); /* fld qword ptr cs:[0x71c] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x10)))); /* fld qword ptr [bp - 0x10] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_b38c_032c(); /* B38C:032C */
    cmp_a = (uint16_t)((sp) + (0x18U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_00c2;
L_009a:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x10)))); /* fld qword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFF9DU);
    if ((cmp_a) == (cmp_b)) goto L_00c2;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x138DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_00c2:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x724)))); /* fld qword ptr cs:[0x724] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF7CBU, 0x0009U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x8U);
    cmp_a = (uint16_t)((sp) - (ax)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1a);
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
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0x71c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_00f0(); /* A85C:00F0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B251:012C (phys 0xB263C..0xB281F, size=484B, 186 insns)
 * ============================================================================ */
uint16_t b1_b251_012c(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB251U, es = 0xB251U, ss = 0x1130U, cs = 0xB251U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x22U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    cmp_a = (uint16_t)((ax) + (0xFFFFU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x10)))); /* fld qword ptr [di + 0x10] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0402(); /* CF28:0402 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0xa] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_8f0e_0000(); /* 8F0E:0000 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_01a4;
    ax = b1_call_far(0xD035U, 0x0000U, ax, dx); /* tbc_stop_and_sync */
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(ax));
L_016c:;
    ax = b1_88f6_1158(); /* 88F6:1158 */
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_9cba_1a4e(); /* 9CBA:1A4E */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0188;
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(0x2U));
L_0188:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bb96_0314(); /* BB96:0314 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_8b27_00e9(); /* 8B27:00E9 */
    goto L_030a;
L_01a4:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a55e_096b(); /* A55E:096B */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x16);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a55e_096b(); /* A55E:096B */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0203;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0203;
    ax = b1_call_far(0xD035U, 0x0000U, ax, dx); /* tbc_stop_and_sync */
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFF9DU);
    if ((cmp_a) == (cmp_b)) goto L_016c;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x11CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_016c;
L_0203:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa3d_0000(); /* AA3D:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x71c)))); /* fld qword ptr cs:[0x71c] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x12)))); /* fld qword ptr [bp - 0x12] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0xa)))); /* fld qword ptr [bp - 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_b38c_0372(); /* B38C:0372 */
    cmp_a = (uint16_t)((sp) + (0x18U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_027f;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa3d_0000(); /* AA3D:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x71c)))); /* fld qword ptr cs:[0x71c] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x12)))); /* fld qword ptr [bp - 0x12] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0xa)))); /* fld qword ptr [bp - 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_b38c_032c(); /* B38C:032C */
    cmp_a = (uint16_t)((sp) + (0x18U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_02a7;
L_027f:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x12)))); /* fld qword ptr [bp - 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0xa] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFF9DU);
    if ((cmp_a) == (cmp_b)) goto L_02a7;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13BBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_02a7:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x724)))); /* fld qword ptr cs:[0x724] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0xa] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0xa)))); /* fld qword ptr [bp - 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x22);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF7CBU, 0x0009U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x8U);
    cmp_a = (uint16_t)((sp) - (ax)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x22);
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
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0x71c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0xa] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a55e_0be9(); /* A55E:0BE9 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_030a:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B251:0310 (phys 0xB2820..0xB2915, size=246B, 101 insns)
 * ============================================================================ */
uint16_t b1_b251_0310(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB251U, es = 0xB251U, ss = 0x1130U, cs = 0xB251U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x20U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_0391;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0355;
    case 1U: goto L_0361;
    case 2U: goto L_0379;
    default: break;
    }
L_0355:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x72c)))); /* fld qword ptr cs:[0x72c] */
L_035b:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x10] */
    goto L_038d;
L_0361:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_036d;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    goto L_0400;
L_036d:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x72c)))); /* fld qword ptr cs:[0x72c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x18] */
    goto L_038d;
L_0379:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0387;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x734)))); /* fld qword ptr cs:[0x734] */
    goto L_035b;
L_0387:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x71c)))); /* fld qword ptr cs:[0x71c] */
L_038d:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
L_0391:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x724)))); /* fld qword ptr cs:[0x724] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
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
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0x71c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x71c] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_03fc;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x71c)))); /* fld qword ptr cs:[0x71c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
L_03fc:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
L_0400:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B251:0406 (phys 0xB2916..0xB2A3D, size=296B, 122 insns)
 * ============================================================================ */
uint16_t b1_b251_0406(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB251U, es = 0xB251U, ss = 0x1130U, cs = 0xB251U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x48U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_042f;
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x0U));
    goto L_0443;
L_042f:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x11U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0443:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0467;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    cmp_a = (uint16_t)(0U - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    goto L_049b;
L_0467:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x10U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x36), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_a55e_096b(); /* A55E:096B */
L_049b:;
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x48);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa85_0000(); /* AA85:0000 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x44);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x48)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x48) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_aad3_0035(); /* AAD3:0035 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x44))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_b251_0310(); /* B251:0310 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x20] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 2)))); /* fild word ptr [bp - 2] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x20] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x18] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x10)))); /* fld qword ptr [bp - 0x10] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0444(); /* CF28:0444 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    b1_wr16(ss, (uint16_t)(bp - 0x3e), (uint16_t)(0xFF9DU));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x10)))); /* fld qword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x32), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x32] */
    (void)b1_fpu_pop();
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_051b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x42);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b251_0000(); /* B251:0000 */
    goto L_0525;
L_051b:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x42);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b251_012c(); /* B251:012C */
L_0525:;
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B251:052E (phys 0xB2A3E..0xB2A66, size=41B, 22 insns)
 * ============================================================================ */
uint16_t b1_b251_052e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB251U, es = 0xB251U, ss = 0x1130U, cs = 0xB251U;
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
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xCU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_01d3(); /* A6B6:01D3 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B251:0557 (phys 0xB2A67..0xB2B3B, size=213B, 86 insns)
 * ============================================================================ */
uint16_t b1_b251_0557(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB251U, es = 0xB251U, ss = 0x1130U, cs = 0xB251U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xEU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_0580;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x0U));
    goto L_0594;
L_0580:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x11U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0594:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    ax = b1_b251_0310(); /* B251:0310 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((cmp_a) != (cmp_b)) goto L_05be;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(0x0U));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_0626;
L_05be:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x28U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0x7U);
    if ((cmp_a) == (cmp_b)) goto L_05f0;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0070(); /* CF28:0070 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
L_05f0:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x74CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_call_far(0xF8BEU, 0x006CU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp + 0xc), (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    ax = b1_bb67_0000(); /* BB67:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
L_0626:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B251:062C (phys 0xB2B3C..0xB2BC8, size=141B, 61 insns)
 * ============================================================================ */
uint16_t b1_b251_062c(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB251U, es = 0xB251U, ss = 0x1130U, cs = 0xB251U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x1AU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xCU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_06af;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_065f;
    case 1U: goto L_0665;
    case 2U: goto L_0681;
    default: break;
    }
L_065f:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xc)))); /* fld qword ptr [bp + 0xc] */
    goto L_06ab;
L_0665:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x73c)))); /* fld qword ptr cs:[0x73c] */
    goto L_069b;
L_0681:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x744)))); /* fld qword ptr cs:[0x744] */
L_069b:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x1a] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xc)))); /* fld qword ptr [bp + 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr [bp - 0x1a] */
L_06ab:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
L_06af:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B251:06B9 (phys 0xB2BC9..0xB2C2A, size=98B, 46 insns)
 * ============================================================================ */
uint16_t b1_b251_06b9(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB251U, es = 0xB251U, ss = 0x1130U, cs = 0xB251U;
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
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa3d_0000(); /* AA3D:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_06ed;
    goto L_0711;
L_06e7:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    goto L_0715;
L_06ed:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa3d_0000(); /* AA3D:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_06e7;
L_0711:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
L_0715:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B2C6:0000 (phys 0xB2C60..0xB2DBD, size=350B, 145 insns)
 * ============================================================================ */
uint16_t b1_b2c6_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB2C6U, es = 0xB2C6U, ss = 0x1130U, cs = 0xB2C6U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x20U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x10)))); /* fld qword ptr [di + 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0402(); /* CF28:0402 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x726)));
    ds = b1_rd16(cs, (uint16_t)((0x726) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_003b;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    goto L_004c;
L_003b:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa3d_0000(); /* AA3D:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_004c:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x72a)))); /* fld qword ptr cs:[0x72a] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x10)))); /* fld qword ptr [bp - 0x10] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_b38c_032c(); /* B38C:032C */
    cmp_a = (uint16_t)((sp) + (0x18U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_007b;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x10)))); /* fld qword ptr [bp - 0x10] */
    goto L_00bc;
L_007b:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa3d_0000(); /* AA3D:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x72a)))); /* fld qword ptr cs:[0x72a] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x18)))); /* fld qword ptr [bp - 0x18] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_b38c_0372(); /* B38C:0372 */
    cmp_a = (uint16_t)((sp) + (0x18U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_00e0;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x18)))); /* fld qword ptr [bp - 0x18] */
L_00bc:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFF9DU);
    if ((cmp_a) == (cmp_b)) goto L_00e0;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1392U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_00e0:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp - 0x10] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((cmp_a) != (cmp_b)) goto L_00f8;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x732)))); /* fld qword ptr cs:[0x732] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
L_00f8:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x10)))); /* fld qword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdivr qword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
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
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_00f0(); /* A85C:00F0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B2C6:015E (phys 0xB2DBE..0xB2F1A, size=349B, 144 insns)
 * ============================================================================ */
uint16_t b1_b2c6_015e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB2C6U, es = 0xB2C6U, ss = 0x1130U, cs = 0xB2C6U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x20U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x10)))); /* fld qword ptr [di + 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0402(); /* CF28:0402 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x726)));
    ds = b1_rd16(cs, (uint16_t)((0x726) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0199;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    goto L_01ad;
L_0199:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa3d_0000(); /* AA3D:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_01ad:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x72a)))); /* fld qword ptr cs:[0x72a] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x10)))); /* fld qword ptr [bp - 0x10] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_b38c_032c(); /* B38C:032C */
    cmp_a = (uint16_t)((sp) + (0x18U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_01dc;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x10)))); /* fld qword ptr [bp - 0x10] */
    goto L_021b;
L_01dc:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa3d_0000(); /* AA3D:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x72a)))); /* fld qword ptr cs:[0x72a] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x18)))); /* fld qword ptr [bp - 0x18] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_b38c_0372(); /* B38C:0372 */
    cmp_a = (uint16_t)((sp) + (0x18U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_023f;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x18)))); /* fld qword ptr [bp - 0x18] */
L_021b:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFF9DU);
    if ((cmp_a) == (cmp_b)) goto L_023f;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13C0U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_023f:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp - 0x10] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((cmp_a) != (cmp_b)) goto L_0257;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x732)))); /* fld qword ptr cs:[0x732] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
L_0257:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x10)))); /* fld qword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdivr qword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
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
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_00f0(); /* A85C:00F0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B2C6:02BB (phys 0xB2F1B..0xB30AB, size=401B, 152 insns)
 * ============================================================================ */
uint16_t b1_b2c6_02bb(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB2C6U, es = 0xB2C6U, ss = 0x1130U, cs = 0xB2C6U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x22U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_aa3d_0000(); /* AA3D:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_02f5;
    goto L_0442;
L_02f5:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0304;
    case 1U: goto L_030a;
    case 2U: goto L_03cb;
    default: break;
    }
L_0304:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    goto L_043e;
L_030a:;
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(0x0U));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0318;
    goto L_03c3;
L_0318:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a))); cmp_b = (uint16_t)(0x1DU);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0355;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x72a)))); /* fld qword ptr cs:[0x72a] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(di + 0x752)))); /* fld qword ptr cs:[di + 0x752] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x18)))); /* fld qword ptr [bp - 0x18] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_b38c_0372(); /* B38C:0372 */
    cmp_a = (uint16_t)((sp) + (0x18U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0355;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x1a))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(cmp_a));
    goto L_0318;
L_0355:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x72a)))); /* fld qword ptr cs:[0x72a] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(di + 0x752)))); /* fld qword ptr cs:[di + 0x752] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x18)))); /* fld qword ptr [bp - 0x18] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_b38c_032c(); /* B38C:032C */
    cmp_a = (uint16_t)((sp) + (0x18U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_038a;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x1a))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(cmp_a));
L_038a:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a))); cmp_b = (uint16_t)(0x1CU);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0395;
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(0x1CU));
L_0395:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_03a0;
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(0x0U));
L_03a0:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    si = (uint16_t)(((uint16_t)(si) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a)));
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(di + 0x752)))); /* fld qword ptr cs:[di + 0x752] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr cs:[si + 0x752] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0x73a] */
    goto L_03db;
L_03c3:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x742)))); /* fld qword ptr cs:[0x742] */
    goto L_03d7;
L_03cb:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_043a;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x73a)))); /* fld qword ptr cs:[0x73a] */
L_03d7:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x18] */
L_03db:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x10)))); /* fld qword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdivr qword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x22);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF7CBU, 0x0009U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x8U);
    cmp_a = (uint16_t)((sp) - (ax)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x22);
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
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp - 0x10] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_0442;
L_043a:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x10)))); /* fld qword ptr [bp - 0x10] */
L_043e:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
L_0442:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B2C6:044C (phys 0xB30AC..0xB32A7, size=508B, 188 insns)
 * ============================================================================ */
uint16_t b1_b2c6_044c(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB2C6U, es = 0xB2C6U, ss = 0x1130U, cs = 0xB2C6U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x52U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1c))); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_0475;
    b1_wr16(ss, (uint16_t)(bp - 0x22), (uint16_t)(0x0U));
    goto L_0489;
L_0475:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x22);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x11U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1c))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0489:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x22))));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    cmp_a = (uint16_t)(0U - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x4a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa85_0000(); /* AA85:0000 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x46);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x4a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x4a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_aad3_0035(); /* AAD3:0035 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x46)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_04d9;
    goto L_0601;
L_04d9:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_04e8;
    case 1U: goto L_05df;
    case 2U: goto L_05df;
    default: break;
    }
L_04e8:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x52);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x22))));
    ax = b1_aa3d_0000(); /* AA3D:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x52)))); /* fld qword ptr [bp - 0x52] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x74a] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0513;
    b1_wr16(ss, (uint16_t)(bp - 0x1e), (uint16_t)(0x2U));
    goto L_0530;
L_0513:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x52)))); /* fld qword ptr [bp - 0x52] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x732] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_052b;
    b1_wr16(ss, (uint16_t)(bp - 0x1e), (uint16_t)(0x3U));
    goto L_0530;
L_052b:;
    b1_wr16(ss, (uint16_t)(bp - 0x1e), (uint16_t)(0x0U));
L_0530:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e)));
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)(ax));
L_0536:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x20))); cmp_b = (uint16_t)(0x1DU);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0573;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x72a)))); /* fld qword ptr cs:[0x72a] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x20)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(di + 0x752)))); /* fld qword ptr cs:[di + 0x752] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0xa)))); /* fld qword ptr [bp - 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_b38c_0372(); /* B38C:0372 */
    cmp_a = (uint16_t)((sp) + (0x18U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0573;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x20))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)(cmp_a));
    goto L_0536;
L_0573:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x72a)))); /* fld qword ptr cs:[0x72a] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x20)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(di + 0x752)))); /* fld qword ptr cs:[di + 0x752] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0xa)))); /* fld qword ptr [bp - 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_b38c_032c(); /* B38C:032C */
    cmp_a = (uint16_t)((sp) + (0x18U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_05ae;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 0x20)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) - 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_05b4;
L_05ae:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 0x20)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_05b4:;
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x20))); cmp_b = (uint16_t)(0x1DU);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_05c2;
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)(0x1DU));
L_05c2:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x20)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e)));
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_05d0;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e)));
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)(ax));
L_05d0:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x20)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x3U) & 0xFFU));
    di = (uint16_t)(((uint16_t)(di) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(di + 0x752)))); /* fld qword ptr cs:[di + 0x752] */
    goto L_05fd;
L_05df:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x46))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x22))));
    ax = b1_b2c6_02bb(); /* B2C6:02BB */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x1a] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 2)))); /* fild word ptr [bp - 2] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x1a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0xa] */
L_05fd:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x12] */
    (void)b1_fpu_pop();
L_0601:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x12)))); /* fld qword ptr [bp - 0x12] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0444(); /* CF28:0444 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x12)))); /* fld qword ptr [bp - 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x34), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x34] */
    (void)b1_fpu_pop();
    b1_wr16(ss, (uint16_t)(bp - 0x40), (uint16_t)(0xFF9DU));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x22))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0635;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x44);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b2c6_0000(); /* B2C6:0000 */
    goto L_063f;
L_0635:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x44);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b2c6_015e(); /* B2C6:015E */
L_063f:;
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B2C6:0648 (phys 0xB32A8..0xB3384, size=221B, 89 insns)
 * ============================================================================ */
uint16_t b1_b2c6_0648(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB2C6U, es = 0xB2C6U, ss = 0x1130U, cs = 0xB2C6U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xEU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_0671;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x0U));
    goto L_0685;
L_0671:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x11U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0685:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    ax = b1_b2c6_02bb(); /* B2C6:02BB */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((cmp_a) != (cmp_b)) goto L_06b7;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x842U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_call_far(0xF98BU, 0x00A0U, ax, dx); /* ext_str_copy */
    goto L_0719;
L_06b7:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x28U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x7U);
    if ((cmp_a) == (cmp_b)) goto L_06e9;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0070(); /* CF28:0070 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
L_06e9:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x84DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_call_far(0xF8BEU, 0x006CU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp + 0xc), (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = b1_bb67_0000(); /* BB67:0000 */
L_0719:;
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B34C:0000 (phys 0xB34C0..0xB35AC, size=237B, 86 insns)
 * ============================================================================ */
uint16_t b1_b34c_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB34CU, es = 0xB34CU, ss = 0x1130U, cs = 0xB34CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x18U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0038;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
L_0038:;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    bx = (uint16_t)(0x4CU);
    cx = (uint16_t)(0x5U);
L_0041:;
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(cs, (uint16_t)(bx)));
    if (--cx != 0U) goto L_0041;
    if ((cmp_a) != (cmp_b)) goto L_0062;
    /* indirect cs jump: word ptr cs:[bx + 0xa] */
    cmp_a = (uint16_t)((b1_rd8(ss, (uint16_t)(bp + si))) + (((uint8_t)(ax & 0xFFU)))); cmp_b = 0U; b1_wr8(ss, (uint16_t)(bp + si), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(si))) + (((uint8_t)(ax & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(si), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(bx + si))) + (((uint8_t)(cx & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(bx + si), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(bx + si))) + (((uint8_t)(dx & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(bx + si), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(si))) + (((uint8_t)(dx & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(si), (uint8_t)(cmp_a));
    /* bound ax, dword ptr [bx + si] */
    /* bound ax, dword ptr [bx + si] */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(0x0U));
    if ((uint16_t)(cmp_a) < (uint16_t)(cmp_b)) goto L_0060;
L_0060:;
    if ((uint16_t)(cmp_a) < (uint16_t)(cmp_b)) goto L_0062;
L_0062:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x3b6)))); /* fld qword ptr cs:[0x3b6] */
    goto L_0078;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x3be)))); /* fld qword ptr cs:[0x3be] */
    goto L_0078;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x3c6)))); /* fld qword ptr cs:[0x3c6] */
L_0078:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    /* cdq  */
    { int16_t _d = (int16_t)(b1_rd16(cs, (uint16_t)(0x3ce))); if (_d != 0) { int32_t _n = ((int32_t)(int16_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x3d0))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x190U);
    if ((cmp_a) != (cmp_b)) goto L_0099;
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x1F4U));
L_0099:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 6)))); /* fild word ptr [bp - 6] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0x3d2] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x18] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x18)))); /* fld qword ptr [bp - 0x18] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x3da] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_00c2;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x3da)))); /* fld qword ptr cs:[0x3da] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x18] */
    (void)b1_fpu_pop();
L_00c2:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa3d_00ca(); /* AA3D:00CA */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa3d_00ca(); /* AA3D:00CA */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B34C:00ED (phys 0xB35AD..0xB364C, size=160B, 59 insns)
 * ============================================================================ */
uint16_t b1_b34c_00ed(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB34CU, es = 0xB34CU, ss = 0x1130U, cs = 0xB34CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x12U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    bx = (uint16_t)(0x11DU);
    cx = (uint16_t)(0x5U);
L_0112:;
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(cs, (uint16_t)(bx)));
    if (--cx != 0U) goto L_0112;
    if ((cmp_a) != (cmp_b)) goto L_0133;
    /* indirect cs jump: word ptr cs:[bx + 0xa] */
    cmp_a = (uint16_t)((b1_rd8(ss, (uint16_t)(bp + si))) + (((uint8_t)(ax & 0xFFU)))); cmp_b = 0U; b1_wr8(ss, (uint16_t)(bp + si), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(si))) + (((uint8_t)(ax & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(si), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(bx + si))) + (((uint8_t)(cx & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(bx + si), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(bx + si))) + (((uint8_t)(dx & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(bx + si), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(si))) + (((uint8_t)(dx & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(si), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((ax) ^ (b1_rd16(ds, (uint16_t)(bx + di)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) ^ (b1_rd16(ds, (uint16_t)(bx + di)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + di)));
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp + di + 1))) + (ax)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp + di + 1), (uint16_t)(cmp_a));
L_0133:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x3b6)))); /* fld qword ptr cs:[0x3b6] */
    goto L_0149;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x3be)))); /* fld qword ptr cs:[0x3be] */
    goto L_0149;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x3c6)))); /* fld qword ptr cs:[0x3c6] */
L_0149:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa3d_00ca(); /* AA3D:00CA */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa3d_00ca(); /* AA3D:00CA */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B34C:018D (phys 0xB364D..0xB371D, size=209B, 91 insns)
 * ============================================================================ */
uint16_t b1_b34c_018d(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB34CU, es = 0xB34CU, ss = 0x1130U, cs = 0xB34CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x1CU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xCU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa3d_0000(); /* AA3D:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_0230;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_01e8;
    case 1U: goto L_01f0;
    case 2U: goto L_020a;
    default: break;
    }
L_01e8:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x3e2)))); /* fld qword ptr cs:[0x3e2] */
    goto L_022c;
L_01f0:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x3ea)))); /* fld qword ptr cs:[0x3ea] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x3ea)))); /* fld qword ptr cs:[0x3ea] */
    goto L_0222;
L_020a:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x3f2)))); /* fld qword ptr cs:[0x3f2] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x3f2)))); /* fld qword ptr cs:[0x3f2] */
L_0222:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr cs:[0x3e2] */
L_022c:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x1a] */
    (void)b1_fpu_pop();
L_0230:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa3d_00ca(); /* AA3D:00CA */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa3d_00ca(); /* AA3D:00CA */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B34C:025E (phys 0xB371E..0xB3874, size=343B, 152 insns)
 * ============================================================================ */
uint16_t b1_b34c_025e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB34CU, es = 0xB34CU, ss = 0x1130U, cs = 0xB34CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x3AU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xCU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_02bf;
    goto L_036e;
L_02bf:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_02ce;
    case 1U: goto L_02f8;
    case 2U: goto L_033a;
    default: break;
    }
L_02ce:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0xa)))); /* fld qword ptr [bp - 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x22), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x22] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x3f2)))); /* fld qword ptr cs:[0x3f2] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x1a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x32), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x32] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x3f2)))); /* fld qword ptr cs:[0x3f2] */
L_02ea:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr [bp - 0x32] */
    goto L_036a;
L_02f8:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x3ea)))); /* fld qword ptr cs:[0x3ea] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x1a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x3a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x3a] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x3ea)))); /* fld qword ptr cs:[0x3ea] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x32), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x32] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0xa)))); /* fld qword ptr [bp - 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr [bp - 0x32] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x3a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x22), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x22] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x3ea)))); /* fld qword ptr cs:[0x3ea] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x1a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x32), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x32] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x3ea)))); /* fld qword ptr cs:[0x3ea] */
    goto L_02ea;
L_033a:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x3f2)))); /* fld qword ptr cs:[0x3f2] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x1a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x3a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x3a] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x3f2)))); /* fld qword ptr cs:[0x3f2] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x32), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x32] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0xa)))); /* fld qword ptr [bp - 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr [bp - 0x32] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x3a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x22), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x22] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0xa)))); /* fld qword ptr [bp - 0xa] */
L_036a:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x2a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x2a] */
    (void)b1_fpu_pop();
L_036e:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x2a)))); /* fld qword ptr [bp - 0x2a] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp - 0x22] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_0385;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x22)))); /* fld qword ptr [bp - 0x22] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x2a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x2a] */
    (void)b1_fpu_pop();
L_0385:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x22);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa3d_00ca(); /* AA3D:00CA */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x2a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa3d_00ca(); /* AA3D:00CA */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B38C:0000 (phys 0xB38C0..0xB3A16, size=343B, 135 insns)
 * ============================================================================ */
uint16_t b1_b38c_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB38CU, es = 0xB38CU, ss = 0x1130U, cs = 0xB38CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x32U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x20);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x28);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a55e_096b(); /* A55E:096B */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x28)))); /* fld qword ptr [bp - 0x28] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x20] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr cs:[0x444] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9CAU, 0x0083U, ax, dx); /* ext_fpu_trunc_to_int */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x1U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0081;
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x1U));
L_0081:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x18)))); /* fld qword ptr [bp - 0x18] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b251_062c(); /* B251:062C */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x18] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x10)))); /* fld qword ptr [bp - 0x10] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b251_062c(); /* B251:062C */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x10)))); /* fld qword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr [bp - 0x18] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x30), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x30] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x30)))); /* fld qword ptr [bp - 0x30] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x20] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9CAU, 0x0083U, ax, dx); /* ext_fpu_trunc_to_int */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 0x32), (uint16_t)(0x0U));
L_00e0:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x32);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_9e98_033c(); /* 9E98:033C */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0151;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x32))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_00e0;
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x450))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    si = (uint16_t)(ax);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x44c)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x44e)));
    cmp_a = (uint16_t)((di) + (si)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x10))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_00e0;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((ax) + (0x14U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((ax) + (0xCU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_00e0;
L_0151:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B38C:0157 (phys 0xB3A17..0xB3A79, size=99B, 43 insns)
 * ============================================================================ */
uint16_t b1_b38c_0157(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB38CU, es = 0xB38CU, ss = 0x1130U, cs = 0xB38CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
L_0164:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aae8_0077(); /* AAE8:0077 */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_01b4;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0164;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_01b4:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B38C:01BA (phys 0xB3A7A..0xB3B2E, size=181B, 66 insns)
 * ============================================================================ */
uint16_t b1_b38c_01ba(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB38CU, es = 0xB38CU, ss = 0x1130U, cs = 0xB38CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
L_01c7:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_01d0;
    goto L_0269;
L_01d0:;
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0263;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x450))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x44c)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x44e)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x2a)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0263;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_b3d2_075f(); /* B3D2:075F */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 6)))); /* fld dword ptr [bp - 6] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0xe] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0xe)))); /* fld qword ptr [bp - 0xe] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_b3d2_0321(); /* B3D2:0321 */
    cmp_a = (uint16_t)((sp) + (0xEU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x450))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x44c)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x44e)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x2c))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_b3d2_09ad(); /* B3D2:09AD */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0263:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_01c7;
L_0269:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B38C:026F (phys 0xB3B2F..0xB3BEB, size=189B, 87 insns)
 * ============================================================================ */
uint16_t b1_b38c_026f(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB38CU, es = 0xB38CU, ss = 0x1130U, cs = 0xB38CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp + 0x12] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((cmp_a) != (cmp_b)) goto L_02b0;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_029c;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
L_0297:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fchs  */ 0U);
    goto L_02a0;
L_029c:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
L_02a0:;
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp + 0x1a] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_0324;
L_02ab:;
    ax = (uint16_t)(0x1U);
    goto L_0326;
L_02b0:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((cmp_a) != (cmp_b)) goto L_02d8;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp + 0x12] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_02d2;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0x12)))); /* fld qword ptr [bp + 0x12] */
    goto L_0297;
L_02d2:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0x12)))); /* fld qword ptr [bp + 0x12] */
    goto L_02a0;
L_02d8:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp + 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr cs:[0x452] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_030b;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp + 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr cs:[0x452] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fchs  */ 0U);
    goto L_0319;
L_030b:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp + 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr cs:[0x452] */
L_0319:;
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp + 0x1a] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) < (uint16_t)(cmp_b)) goto L_02ab;
L_0324:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0326:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B38C:032C (phys 0xB3BEC..0xB3C31, size=70B, 30 insns)
 * ============================================================================ */
uint16_t b1_b38c_032c(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB38CU, es = 0xB38CU, ss = 0x1130U, cs = 0xB38CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp + 0x12] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_036c;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0x1a)))); /* fld qword ptr [bp + 0x1a] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0x12)))); /* fld qword ptr [bp + 0x12] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_b38c_026f(); /* B38C:026F */
    cmp_a = (uint16_t)((sp) + (0x18U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_036c;
    ax = (uint16_t)(0x1U);
    goto L_036e;
L_036c:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_036e:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B38C:0372 (phys 0xB3C32..0xB3C77, size=70B, 30 insns)
 * ============================================================================ */
uint16_t b1_b38c_0372(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB38CU, es = 0xB38CU, ss = 0x1130U, cs = 0xB38CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp + 0x12] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_03b2;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0x1a)))); /* fld qword ptr [bp + 0x1a] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0x12)))); /* fld qword ptr [bp + 0x12] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_b38c_026f(); /* B38C:026F */
    cmp_a = (uint16_t)((sp) + (0x18U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_03b2;
    ax = (uint16_t)(0x1U);
    goto L_03b4;
L_03b2:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_03b4:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B38C:03B8 (phys 0xB3C78..0xB3CBD, size=70B, 30 insns)
 * ============================================================================ */
uint16_t b1_b38c_03b8(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB38CU, es = 0xB38CU, ss = 0x1130U, cs = 0xB38CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp + 0x12] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) < (uint16_t)(cmp_b)) goto L_03f3;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0x1a)))); /* fld qword ptr [bp + 0x1a] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0x12)))); /* fld qword ptr [bp + 0x12] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_b38c_026f(); /* B38C:026F */
    cmp_a = (uint16_t)((sp) + (0x18U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_03f8;
L_03f3:;
    ax = (uint16_t)(0x1U);
    goto L_03fa;
L_03f8:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_03fa:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B38C:03FE (phys 0xB3CBE..0xB3D03, size=70B, 30 insns)
 * ============================================================================ */
uint16_t b1_b38c_03fe(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB38CU, es = 0xB38CU, ss = 0x1130U, cs = 0xB38CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp + 0x12] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_0439;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0x1a)))); /* fld qword ptr [bp + 0x1a] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0x12)))); /* fld qword ptr [bp + 0x12] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xa)))); /* fld qword ptr [bp + 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_b38c_026f(); /* B38C:026F */
    cmp_a = (uint16_t)((sp) + (0x18U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_043e;
L_0439:;
    ax = (uint16_t)(0x1U);
    goto L_0440;
L_043e:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0440:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B3D2:0000 (phys 0xB3D20..0xB3EDE, size=447B, 170 insns)
 * ============================================================================ */
uint16_t b1_b3d2_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB3D2U, es = 0xB3D2U, ss = 0x1130U, cs = 0xB3D2U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x14U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    cmp_a = (uint16_t)((ax) + (0xFFFFU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0020;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x7U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0038;
L_0020:;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xFBU);
L_002c:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_01b9;
L_0038:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa84))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0xa80)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa82)));
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0078;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x10DU);
    goto L_002c;
L_0078:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_00af;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_00a0;
    goto L_01b9;
L_00a0:;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x129U);
    goto L_002c;
L_00af:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_00e3;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_00e3;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12AU);
    goto L_002c;
L_00e3:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0140;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_00f7;
    goto L_01b9;
L_00f7:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_b3d2_075f(); /* B3D2:075F */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xc)))); /* fld dword ptr [bp - 0xc] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_b3d2_0321(); /* B3D2:0321 */
    cmp_a = (uint16_t)((sp) + (0xEU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x14) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x2c))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_b3d2_09ad(); /* B3D2:09AD */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x14) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x2a), (uint16_t)(0x1U));
    goto L_018f;
L_0140:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x14) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x26)));
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x2c)));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_b3d2_09ad(); /* B3D2:09AD */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xa86)))); /* fld qword ptr cs:[0xa86] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_b3d2_0321(); /* B3D2:0321 */
    cmp_a = (uint16_t)((sp) + (0xEU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x14) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x2a), (uint16_t)(0x0U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    b1_wr16(ds, (uint16_t)(di + 0x26), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    b1_wr16(ds, (uint16_t)(di + 0x2c), (uint16_t)(ax));
L_018f:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa8e)));
    es = b1_rd16(cs, (uint16_t)((0xa8e) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    ax = b1_86ec_0000(); /* 86EC:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_8b27_00e9(); /* 8B27:00E9 */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_88f6_1103(); /* 88F6:1103 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_01b9:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B3D2:01BF (phys 0xB3EDF..0xB3FDB, size=253B, 101 insns)
 * ============================================================================ */
uint16_t b1_b3d2_01bf(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB3D2U, es = 0xB3D2U, ss = 0x1130U, cs = 0xB3D2U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x10)))); /* fld qword ptr [di + 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0xa] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    cmp_a = (uint16_t)((ax) + (0xFFFFU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_01e7;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x7U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_01ff;
L_01e7:;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xFBU);
L_01f3:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_02b6;
L_01ff:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0227;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x10DU);
    goto L_01f3;
L_0227:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0247;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_0261;
L_0247:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa84))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xa80)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa82)));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x2a))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_026f;
L_0261:;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF9U);
    goto L_01f3;
L_026f:;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0xa)))); /* fld qword ptr [bp - 0xa] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_b3d2_0321(); /* B3D2:0321 */
    cmp_a = (uint16_t)((sp) + (0xEU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa84))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xa80)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa82)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x2c)));
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_b3d2_09ad(); /* B3D2:09AD */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_02b6:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B3D2:02BC (phys 0xB3FDC..0xB400F, size=52B, 20 insns)
 * ============================================================================ */
uint16_t b1_b3d2_02bc(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB3D2U, es = 0xB3D2U, ss = 0x1130U, cs = 0xB3D2U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa92)));
    ds = b1_rd16(cs, (uint16_t)((0xa92) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0xFFFFU);
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_b3d2_0321(); /* B3D2:0321 */
    cmp_a = (uint16_t)((sp) + (0xEU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    return ax;
}

/* ============================================================================
 * B401:0000 (phys 0xB4010..0xB4040, size=49B, 18 insns)
 * ============================================================================ */
uint16_t b1_b401_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB401U, es = 0xB401U, ss = 0x1130U, cs = 0xB401U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa84))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xa80)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa82)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x2c)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_b3d2_09ad(); /* B3D2:09AD */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B3D2:0321 (phys 0xB4041..0xB426A, size=554B, 207 insns)
 * ============================================================================ */
uint16_t b1_b3d2_0321(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB3D2U, es = 0xB3D2U, ss = 0x1130U, cs = 0xB3D2U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x20U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa84))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0xa80)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa82)));
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x1e), (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_b3d2_054b(); /* B3D2:054B */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x16))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_03e1;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0xc)))); /* fld qword ptr [bp + 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0xa86] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_038f;
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(0x0U));
L_0378:;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13A6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0409;
L_038f:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fild word ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp + 0xc] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_03a9;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    cmp_a = (uint16_t)((ax) - 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    goto L_0378;
L_03a9:;
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
L_03b6:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 8)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 4)))); /* fild word ptr [bp - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fidiv word ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp + 0xc] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_0409;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    cmp_a = (uint16_t)((ax) - 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0409;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0xc))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(cmp_a));
    goto L_03b6;
L_03e1:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x20)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x20) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ds, (uint16_t)(di + 0x26)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_03fa;
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(0x0U));
    goto L_0409;
L_03fa:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0409;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    cmp_a = (uint16_t)((ax) - 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
L_0409:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x24U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a006_0000(); /* A006:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x20)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x20) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x28)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x1000U);
    if ((cmp_a) != (cmp_b)) goto L_0439;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x1400U));
    b1_wr16(ss, (uint16_t)(bp - 0x1c), (uint16_t)(0x1U));
    goto L_043e;
L_0439:;
    b1_wr16(ss, (uint16_t)(bp - 0x1c), (uint16_t)(0x0U));
L_043e:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    si = (uint16_t)(((uint16_t)(si) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((si) + (b1_rd16(ss, (uint16_t)(bp - 8)))); cmp_b = 0U; si = (uint16_t)(cmp_a);
    es = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fild word ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fidiv word ptr es:[si] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x18), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x18] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x18)))); /* fld dword ptr [bp - 0x18] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr cs:[0xa96] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr cs:[0xa9e] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9CAU, 0x0083U, ax, dx); /* ext_fpu_trunc_to_int */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x14)))); /* fild word ptr [bp - 0x14] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr cs:[0xa96] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x18), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x18] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 2)))); /* fild word ptr [bp - 2] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv dword ptr [bp - 0x18] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9CAU, 0x0083U, ax, dx); /* ext_fpu_trunc_to_int */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 0x12)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_04b3;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) - (b1_rd16(ss, (uint16_t)(bp - 0x12)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(ax));
    goto L_04be;
L_04b3:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_04d2;
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(0x0U));
L_04be:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x24U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_04d2:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1c))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0502;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x18)))); /* fld dword ptr [bp - 0x18] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0xa86] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((cmp_a) != (cmp_b)) goto L_0502;
    ax = (uint16_t)(0x1U);
    goto L_0504;
L_0502:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0504:;
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a927_0489(); /* A927:0489 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_88f6_1103(); /* 88F6:1103 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_8b27_00e9(); /* 8B27:00E9 */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B3D2:054B (phys 0xB426B..0xB4456, size=492B, 142 insns)
 * ============================================================================ */
uint16_t b1_b3d2_054b(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB3D2U, es = 0xB3D2U, ss = 0x1130U, cs = 0xB3D2U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x24U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa84))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xa80)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa82)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x28)));
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))); cmp_b = (uint16_t)(0x800U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_0577;
    goto L_06af;
L_0577:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa84))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xa80)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x2e)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x5U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_05ff;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_05a3;
    case 1U: goto L_05a3;
    case 2U: goto L_05cd;
    case 3U: goto L_05f7;
    case 4U: goto L_05ff;
    case 5U: goto L_05cd;
    default: break;
    }
L_05a3:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x24);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x11U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x24))));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0609;
L_05cd:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x16);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_b38c_0157(); /* B38C:0157 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x22);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16))));
    ax = b1_a261_0000(); /* A261:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x22)))); /* fld dword ptr [bp - 0x22] */
    goto L_0605;
L_05f7:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xa86)))); /* fld qword ptr cs:[0xa86] */
    goto L_0605;
L_05ff:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xaa6)))); /* fld qword ptr cs:[0xaa6] */
L_0605:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x1e), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x1e] */
    (void)b1_fpu_pop();
L_0609:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x1e)))); /* fld qword ptr [bp - 0x1e] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0xaa6] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((cmp_a) != (cmp_b)) goto L_0622;
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(0x1U));
    goto L_06af;
L_0622:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x1e)))); /* fld qword ptr [bp - 0x1e] */
L_0626:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0xa86] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0647;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xa96)))); /* fld qword ptr cs:[0xa96] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdivr qword ptr [bp - 8] */
    goto L_0626;
L_0647:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_0676;
L_0655:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0xa86] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_0676;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xa96)))); /* fld qword ptr cs:[0xa96] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    goto L_0655;
L_0676:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xaae)))); /* fld qword ptr cs:[0xaae] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9CAU, 0x016EU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x10)))); /* fld qword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr cs:[0xa9e] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9CAU, 0x0083U, ax, dx); /* ext_fpu_trunc_to_int */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(ax));
L_06af:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14)));
    bx = (uint16_t)(0x6C3U);
    cx = (uint16_t)(0x5U);
L_06b8:;
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(cs, (uint16_t)(bx)));
    if (--cx != 0U) goto L_06b8;
    if ((cmp_a) != (cmp_b)) goto L_0731;
    /* indirect cs jump: word ptr cs:[bx + 0xa] */
    cmp_a = (uint16_t)((b1_rd8(ss, (uint16_t)(bp + si))) + (((uint8_t)(ax & 0xFFU)))); cmp_b = 0U; b1_wr8(ss, (uint16_t)(bp + si), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(si))) + (((uint8_t)(ax & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(si), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(bx + si))) + (((uint8_t)(cx & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(bx + si), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(bx + si))) + (((uint8_t)(dx & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(bx + si), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(si))) + (((uint8_t)(dx & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(si), (uint8_t)(cmp_a));
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(0x6ec)))); /* fld dword ptr [0x6ec] */
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(0x712))) + 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(0x712), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((((uint8_t)(ax & 0xFFU))) + (b1_rd8(ds, (uint16_t)(bx)))); cmp_b = 0U; ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(cmp_a) & 0xFFU));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xAD4U));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(cs));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    goto L_0731;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xAD6U));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(cs));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x2U));
    goto L_0731;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xADAU));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(cs));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x3U));
    goto L_0731;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))); cmp_b = (uint16_t)(0x5U);
    if ((cmp_a) != (cmp_b)) goto L_071d;
    ax = (uint16_t)(0xAE8U);
    goto L_0720;
L_071d:;
    ax = (uint16_t)(0xAE0U);
L_0720:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x4U));
L_0731:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B3D2:0737 (phys 0xB4457..0xB447E, size=40B, 21 insns)
 * ============================================================================ */
uint16_t b1_b3d2_0737(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB3D2U, es = 0xB3D2U, ss = 0x1130U, cs = 0xB3D2U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_b3d2_054b(); /* B3D2:054B */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B3D2:075F (phys 0xB447F..0xB4521, size=163B, 64 insns)
 * ============================================================================ */
uint16_t b1_b3d2_075f(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB3D2U, es = 0xB3D2U, ss = 0x1130U, cs = 0xB3D2U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_b3d2_054b(); /* B3D2:054B */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa84))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xa80)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa82)));
    si = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x26)));
    si = (uint16_t)(((uint16_t)(si) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((si) + (b1_rd16(ss, (uint16_t)(bp - 6)))); cmp_b = 0U; si = (uint16_t)(cmp_a);
    es = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fild word ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fidiv word ptr es:[si] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xc), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xc] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xc)))); /* fld dword ptr [bp - 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0xab6] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_07d3;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xc)))); /* fld dword ptr [bp - 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0xabe] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_07d3;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xac6)))); /* fld qword ptr cs:[0xac6] */
    goto L_07f6;
L_07d3:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xc)))); /* fld dword ptr [bp - 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr cs:[0xa9e] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9CAU, 0x0083U, ax, dx); /* ext_fpu_trunc_to_int */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF9CAU, 0x0020U, ax, dx); /* ext_fpu_load_i16 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_07f6:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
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
 * B3D2:0802 (phys 0xB4522..0xB45E4, size=195B, 81 insns)
 * ============================================================================ */
uint16_t b1_b3d2_0802(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB3D2U, es = 0xB3D2U, ss = 0x1130U, cs = 0xB3D2U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    cmp_a = (uint16_t)((ax) + (0xFFFFU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0822;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x7U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_083a;
L_0822:;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xFBU);
L_082e:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_08bf;
L_083a:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0862;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x10DU);
    goto L_082e;
L_0862:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0882;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_089c;
L_0882:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa84))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xa80)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa82)));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x2a))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_08aa;
L_089c:;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF9U);
    goto L_082e;
L_08aa:;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_b3d2_09ad(); /* B3D2:09AD */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_08bf:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B3D2:08C5 (phys 0xB45E5..0xB463C, size=88B, 35 insns)
 * ============================================================================ */
uint16_t b1_b3d2_08c5(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB3D2U, es = 0xB3D2U, ss = 0x1130U, cs = 0xB3D2U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa92)));
    ds = b1_rd16(cs, (uint16_t)((0xa92) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_a006_0000(); /* A006:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_0917;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_090f;
    case 1U: goto L_08ff;
    case 2U: goto L_08fa;
    default: break;
    }
L_08fa:;
    ax = (uint16_t)(0x1U);
    goto L_0917;
L_08ff:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_090a;
    ax = (uint16_t)(0x2U);
    goto L_0917;
L_090a:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    goto L_0917;
L_090f:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xace))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
L_0917:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B401:062D (phys 0xB463D..0xB4667, size=43B, 20 insns)
 * ============================================================================ */
uint16_t b1_b401_062d(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB401U, es = 0xB401U, ss = 0x1130U, cs = 0xB401U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = b1_b3d2_08c5(); /* B3D2:08C5 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0xAF4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_call_far(0xF8BEU, 0x0000U, ax, dx); /* ext_sprintf_a */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B3D2:0948 (phys 0xB4668..0xB46B1, size=74B, 28 insns)
 * ============================================================================ */
uint16_t b1_b3d2_0948(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB3D2U, es = 0xB3D2U, ss = 0x1130U, cs = 0xB3D2U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa92)));
    ds = b1_rd16(cs, (uint16_t)((0xa92) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x24U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a006_0000(); /* A006:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xad0)));
    ds = b1_rd16(cs, (uint16_t)((0xad0) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xe))));
    ax = b1_b3d2_08c5(); /* B3D2:08C5 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(ax);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    cmp_a = (uint16_t)(0U - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(si); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    return ax;
}

/* ============================================================================
 * B401:06A2 (phys 0xB46B2..0xB46CC, size=27B, 13 insns)
 * ============================================================================ */
uint16_t b1_b401_06a2(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB401U, es = 0xB401U, ss = 0x1130U, cs = 0xB401U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    /* cld  */
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_b3d2_09ad(); /* B3D2:09AD */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B3D2:09AD (phys 0xB46CD..0xB4785, size=185B, 71 insns)
 * ============================================================================ */
uint16_t b1_b3d2_09ad(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB3D2U, es = 0xB3D2U, ss = 0x1130U, cs = 0xB3D2U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa84))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0xa80)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa82)));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a006_0000(); /* A006:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x28)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0a27;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0a19;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0a19;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13A7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0a19:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0a48;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    b1_wr16(ss, (uint16_t)(bp + 0xc), (uint16_t)(ax));
    goto L_0a4d;
L_0a27:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0a4d;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0a48;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13A7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0a48:;
    b1_wr16(ss, (uint16_t)(bp + 0xc), (uint16_t)(0x0U));
L_0a4d:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    b1_wr16(ds, (uint16_t)(di + 0x2c), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x24U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a006_0255(); /* A006:0255 */
    return ax;
}

/* ============================================================================
 * B401:0776 (phys 0xB4786..0xB479F, size=26B, 13 insns)
 * ============================================================================ */
uint16_t b1_b401_0776(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB401U, es = 0xB401U, ss = 0x1130U, cs = 0xB401U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ds, (uint16_t)(0xc483))) & 0xFFU));
    cmp_a = (uint16_t)((((uint8_t)((bx >> 8) & 0xFFU))) | (((uint8_t)((bx >> 8) & 0xFFU)))); cmp_b = 0U; bx = (uint16_t)((bx & 0x00FFU) | (((uint16_t)(cmp_a) & 0xFFU) << 8));
    ax = b1_88f6_1103(); /* 88F6:1103 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_8b27_00e9(); /* 8B27:00E9 */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B482:0000 (phys 0xB4820..0xB49D3, size=436B, 171 insns)
 * ============================================================================ */
uint16_t b1_b482_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB482U, es = 0xB482U, ss = 0x1130U, cs = 0xB482U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x16U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa3d_0000(); /* AA3D:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0049;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa3d_0000(); /* AA3D:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_006f;
L_0049:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFF9DU);
    if ((cmp_a) == (cmp_b)) goto L_006f;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1390U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_006f:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x800U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_0079;
    goto L_0107;
L_0079:;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x0U));
L_007e:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0087;
    goto L_0107;
L_0087:;
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0101;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x11U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0101;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_0101;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x800U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFF9DU);
    if ((cmp_a) == (cmp_b)) goto L_0107;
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
    goto L_0107;
L_0101:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0xe))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(cmp_a));
    goto L_007e;
L_0107:;
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(0x0U));
L_010c:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x4U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0161;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(di + 0x4a2)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(di + 0x4a2)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_015c;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_015c;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 6)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    /* cdq  */
    { int16_t _d = (int16_t)(b1_rd16(cs, (uint16_t)(0x4a0))); if (_d != 0) { int32_t _n = ((int32_t)(int16_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0156;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    goto L_0159;
L_0156:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
L_0159:;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
L_015c:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0xc))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(cmp_a));
    goto L_010c;
L_0161:;
    ax = b1_call_far(0xD035U, 0x0000U, ax, dx); /* tbc_stop_and_sync */
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_ccbc_0000(); /* CCBC:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_018e;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_00f0(); /* A85C:00F0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_01a3;
L_018e:;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_01a3:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16))));
    ax = b1_d035_004e(); /* D035:004E */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B482:01B4 (phys 0xB49D4..0xB4B8D, size=442B, 172 insns)
 * ============================================================================ */
uint16_t b1_b482_01b4(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB482U, es = 0xB482U, ss = 0x1130U, cs = 0xB482U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x16U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa3d_0000(); /* AA3D:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_01ff;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_aa3d_0000(); /* AA3D:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0225;
L_01ff:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFF9DU);
    if ((cmp_a) == (cmp_b)) goto L_0225;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1390U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0225:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x800U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_022f;
    goto L_02bd;
L_022f:;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x0U));
L_0234:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_023d;
    goto L_02bd;
L_023d:;
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_02b7;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x11U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_02b7;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_02b7;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x800U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFF9DU);
    if ((cmp_a) == (cmp_b)) goto L_02bd;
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
    goto L_02bd;
L_02b7:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0xe))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(cmp_a));
    goto L_0234;
L_02bd:;
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(0x0U));
L_02c2:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x4U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0317;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(di + 0x4a2)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(di + 0x4a2)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0312;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0312;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 6)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    /* cdq  */
    { int16_t _d = (int16_t)(b1_rd16(cs, (uint16_t)(0x4a0))); if (_d != 0) { int32_t _n = ((int32_t)(int16_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_030c;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    goto L_030f;
L_030c:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
L_030f:;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
L_0312:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0xc))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(cmp_a));
    goto L_02c2;
L_0317:;
    ax = b1_call_far(0xD035U, 0x0000U, ax, dx); /* tbc_stop_and_sync */
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_ccbc_0000(); /* CCBC:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0348;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_00f0(); /* A85C:00F0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_035d;
L_0348:;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_035d:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16))));
    ax = b1_d035_004e(); /* D035:004E */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B482:036E (phys 0xB4B8E..0xB4C0E, size=129B, 49 insns)
 * ============================================================================ */
uint16_t b1_b482_036e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB482U, es = 0xB482U, ss = 0x1130U, cs = 0xB482U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x2AU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
L_0395:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(cs, (uint16_t)(di + 0x4a2)));
    if ((cmp_a) == (cmp_b)) goto L_03a9;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    goto L_0395;
L_03a9:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) + (ax)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x4U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_03bc;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x4U));
    goto L_03c7;
L_03bc:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_03c7;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
L_03c7:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(di + 0x4a2)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x26), (uint16_t)(0xFF9DU));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x2a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b482_0000(); /* B482:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B482:03EF (phys 0xB4C0F..0xB4C92, size=132B, 50 insns)
 * ============================================================================ */
uint16_t b1_b482_03ef(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB482U, es = 0xB482U, ss = 0x1130U, cs = 0xB482U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x2AU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
L_0419:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(cs, (uint16_t)(di + 0x4a2)));
    if ((cmp_a) == (cmp_b)) goto L_042d;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    goto L_0419;
L_042d:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) + (ax)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x4U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0440;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x4U));
    goto L_044b;
L_0440:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_044b;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
L_044b:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(di + 0x4a2)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x26), (uint16_t)(0xFF9DU));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x2a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b482_01b4(); /* B482:01B4 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * B482:0473 (phys 0xB4C93..0xB4CBF, size=45B, 19 insns)
 * ============================================================================ */
uint16_t b1_b482_0473(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xB482U, es = 0xB482U, ss = 0x1130U, cs = 0xB482U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(0x0U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_049c;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0495;
    case 1U: goto L_049a;
    case 2U: goto L_049a;
    default: break;
    }
L_0495:;
    ax = (uint16_t)(0x1U);
    goto L_049c;
L_049a:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_049c:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}
