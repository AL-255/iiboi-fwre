/**
 * @file param_channel_trig.c
 * @brief Tektronix 11801 Executive Processor — Bank 1: Channel, Trigger, Waveform Store & Math Expression Parameter Classes 2, 3, 4, 6, 8, 9 (A006..A4AA).
 *
 * Physical ROM Region : 0xA0060 .. 0xA49C6 (86 functions)
 * Architecture        : Intel 80286 Real Mode + Intel 80287 FPU
 * Compiler            : Intel iC-86 (large memory model)
 */

#include "bank1_internal.h"
/* ============================================================================
 * A006:0000 (phys 0xA0060..0xA0268, size=521B, 147 insns)
 * ============================================================================ */
uint16_t b1_a006_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA006U, es = 0xA006U, ss = 0x1130U, cs = 0xA006U;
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
    ax = b1_a006_070a(); /* A006:070A */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_001f;
    goto L_0203;
L_001f:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x31U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_002a;
    goto L_0203;
L_002a:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0097;
    case 1U: goto L_00a6;
    case 2U: goto L_00e2;
    case 3U: goto L_00bc;
    case 4U: goto L_00c8;
    case 5U: goto L_00d6;
    case 6U: goto L_00f6;
    case 7U: goto L_0112;
    case 8U: goto L_0104;
    case 9U: goto L_0147;
    case 10U: goto L_0154;
    case 11U: goto L_0203;
    case 12U: goto L_018d;
    case 13U: goto L_018d;
    case 14U: goto L_018d;
    case 15U: goto L_018d;
    case 16U: goto L_018d;
    case 17U: goto L_018d;
    case 18U: goto L_018d;
    case 19U: goto L_018d;
    case 20U: goto L_01a5;
    case 21U: goto L_01a5;
    case 22U: goto L_01a5;
    case 23U: goto L_01a5;
    case 24U: goto L_01a5;
    case 25U: goto L_01a5;
    case 26U: goto L_01a5;
    case 27U: goto L_01a5;
    case 28U: goto L_01bd;
    case 29U: goto L_01bd;
    case 30U: goto L_01bd;
    case 31U: goto L_01bd;
    case 32U: goto L_01bd;
    case 33U: goto L_01bd;
    case 34U: goto L_01bd;
    case 35U: goto L_01bd;
    case 36U: goto L_01d5;
    case 37U: goto L_00ea;
    case 38U: goto L_0120;
    case 39U: goto L_012d;
    case 40U: goto L_0203;
    case 41U: goto L_01db;
    case 42U: goto L_01e8;
    case 43U: goto L_01f0;
    case 44U: goto L_00b0;
    case 45U: goto L_013a;
    case 46U: goto L_0159;
    case 47U: goto L_0166;
    case 48U: goto L_0173;
    case 49U: goto L_0180;
    default: break;
    }
L_0097:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x4c)));
L_00a1:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_0203;
L_00a6:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si + 4)));
    ds = b1_rd16(es, (uint16_t)((si + 4) + 2U));
    goto L_01f6;
L_00b0:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
L_00b3:;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 6)));
    goto L_01fb;
L_00bc:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x52)));
    goto L_00a1;
L_00c8:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    si = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    es = b1_rd16(ds, (uint16_t)((di) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 8)));
    goto L_00a1;
L_00d6:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x54)));
    goto L_00a1;
L_00e2:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    goto L_00b3;
L_00ea:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x56)));
    goto L_00a1;
L_00f6:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    si = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    es = b1_rd16(ds, (uint16_t)((di) + 2U));
L_00fb:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x10)));
    goto L_00a1;
L_0104:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    si = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    es = b1_rd16(ds, (uint16_t)((di) + 2U));
L_0109:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xc)));
    goto L_00a1;
L_0112:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    si = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    es = b1_rd16(ds, (uint16_t)((di) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xa)));
    goto L_00a1;
L_0120:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x4e)));
    goto L_00a1;
L_012d:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x50)));
    goto L_00a1;
L_013a:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x5a)));
    goto L_00a1;
L_0147:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xe)));
    goto L_00a1;
L_0154:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    goto L_00fb;
L_0159:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
L_015c:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x12)));
    goto L_00a1;
L_0166:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x14)));
    goto L_00a1;
L_0173:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x16)));
    goto L_00a1;
L_0180:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x18)));
    goto L_00a1;
L_018d:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)((si) - (0xCU)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    si = (uint16_t)(((uint16_t)(si) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((si) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; si = (uint16_t)(cmp_a);
    es = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x1c)));
    goto L_00a1;
L_01a5:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)((si) - (0x14U)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    si = (uint16_t)(((uint16_t)(si) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((si) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; si = (uint16_t)(cmp_a);
    es = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x2c)));
    goto L_00a1;
L_01bd:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)((si) - (0x1CU)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    si = (uint16_t)(((uint16_t)(si) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((si) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; si = (uint16_t)(cmp_a);
    es = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x3c)));
    goto L_00a1;
L_01d5:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    goto L_0109;
L_01db:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x58)));
    goto L_00a1;
L_01e8:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    si = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    es = b1_rd16(ds, (uint16_t)((di) + 2U));
    goto L_015c;
L_01f0:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
L_01f6:;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
L_01fb:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
L_0203:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A006:0209 (phys 0xA0269..0xA02B4, size=76B, 34 insns)
 * ============================================================================ */
uint16_t b1_a006_0209(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA006U, es = 0xA006U, ss = 0x1130U, cs = 0xA006U;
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
    ax = b1_a006_070a(); /* A006:070A */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_024f;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0234;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x4U);
    if ((cmp_a) == (cmp_b)) goto L_023c;
    goto L_024f;
L_0234:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    goto L_0244;
L_023c:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
L_0244:;
    cmp_a = (uint16_t)((ax) + (0x8U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
L_024f:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A006:0255 (phys 0xA02B5..0xA0769, size=1205B, 384 insns)
 * ============================================================================ */
uint16_t b1_a006_0255(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA006U, es = 0xA006U, ss = 0x1130U, cs = 0xA006U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x20U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a006_070a(); /* A006:070A */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0287;
    goto L_0704;
L_0287:;
    ax = b1_call_far(0xF1D1U, 0x0046U, ax, dx);
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)(0x1U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x31U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_029c;
    goto L_0682;
L_029c:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0309;
    case 1U: goto L_0682;
    case 2U: goto L_0682;
    case 3U: goto L_031d;
    case 4U: goto L_03a3;
    case 5U: goto L_0452;
    case 6U: goto L_0682;
    case 7U: goto L_04ff;
    case 8U: goto L_0480;
    case 9U: goto L_0513;
    case 10U: goto L_0522;
    case 11U: goto L_0682;
    case 12U: goto L_056d;
    case 13U: goto L_056d;
    case 14U: goto L_056d;
    case 15U: goto L_056d;
    case 16U: goto L_056d;
    case 17U: goto L_056d;
    case 18U: goto L_056d;
    case 19U: goto L_056d;
    case 20U: goto L_0587;
    case 21U: goto L_0587;
    case 22U: goto L_0587;
    case 23U: goto L_0587;
    case 24U: goto L_0587;
    case 25U: goto L_0587;
    case 26U: goto L_0587;
    case 27U: goto L_0587;
    case 28U: goto L_05cc;
    case 29U: goto L_05cc;
    case 30U: goto L_05cc;
    case 31U: goto L_05cc;
    case 32U: goto L_05cc;
    case 33U: goto L_05cc;
    case 34U: goto L_05cc;
    case 35U: goto L_05cc;
    case 36U: goto L_05e6;
    case 37U: goto L_04bb;
    case 38U: goto L_04ac;
    case 39U: goto L_0682;
    case 40U: goto L_0634;
    case 41U: goto L_0676;
    case 42U: goto L_0617;
    case 43U: goto L_0682;
    case 44U: goto L_0376;
    case 45U: goto L_049d;
    case 46U: goto L_0531;
    case 47U: goto L_0540;
    case 48U: goto L_054f;
    case 49U: goto L_055e;
    default: break;
    }
L_0309:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    b1_wr16(ds, (uint16_t)(di + 0x4c), (uint16_t)(ax));
L_0315:;
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)(0x0U));
    goto L_0682;
L_031d:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    b1_wr16(ds, (uint16_t)(di + 0x52), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x52))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0315;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF117U, 0x05CBU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    cmp_a = (uint16_t)((ax) + (0x8U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(dx));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(es, (uint16_t)(bx + 8)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(es, (uint16_t)(bx + 0xa)));
L_036b:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x1a) + 2U));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(dx));
    goto L_0315;
L_0376:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(dx));
    bx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    es = b1_rd16(ds, (uint16_t)((di + 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(es, (uint16_t)(bx)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(es, (uint16_t)(bx + 2)));
    goto L_036b;
L_03a3:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x1a) + 2U));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(ax));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    ds = b1_rd16(es, (uint16_t)((bx) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    /* cdq  */
    { int16_t _d = (int16_t)(b1_rd16(cs, (uint16_t)(0x1032))); if (_d != 0) { int32_t _n = ((int32_t)(int16_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x16))) | (0x2U)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_03f9;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    ds = b1_rd16(es, (uint16_t)((bx) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
L_03ee:;
    b1_wr16(ds, (uint16_t)(di + 0xc), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x1a) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)(ax));
    goto L_042f;
L_03f9:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0418;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(dx));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    ds = b1_rd16(es, (uint16_t)((bx) + 2U));
    ax = (uint16_t)(0x1U);
    goto L_03ee;
L_0418:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_042f;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    ds = b1_rd16(es, (uint16_t)((bx) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0xc), (uint16_t)(0x1U));
L_042f:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) == (cmp_b)) goto L_044a;
    goto L_0682;
L_044a:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x16))) | (0x4U)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)(cmp_a));
    goto L_0682;
L_0452:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    b1_wr16(ds, (uint16_t)(di + 0x54), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x54))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0472;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    ds = b1_rd16(es, (uint16_t)((bx) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x10))) | (0x1U)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(cmp_a));
    goto L_0682;
L_0472:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    ds = b1_rd16(es, (uint16_t)((bx) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x10))) & (0xFFFEU)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(cmp_a));
    goto L_0682;
L_0480:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x1a) + 2U));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    b1_wr16(ds, (uint16_t)(di + 0xc), (uint16_t)(ax));
    goto L_0682;
L_049d:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    b1_wr16(ds, (uint16_t)(di + 0x5a), (uint16_t)(ax));
    goto L_0682;
L_04ac:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    b1_wr16(ds, (uint16_t)(di + 0x4e), (uint16_t)(ax));
    goto L_0682;
L_04bb:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    b1_wr16(ds, (uint16_t)(di + 0x56), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x56))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_04e9;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_04de;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    ds = b1_rd16(es, (uint16_t)((bx) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x10))) | (0x2U)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(cmp_a));
L_04de:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x50), (uint16_t)(0x1U));
    goto L_0682;
L_04e9:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    ds = b1_rd16(es, (uint16_t)((bx) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x10))) & (0xFFFDU)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(cmp_a));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x50), (uint16_t)(0x0U));
    goto L_0682;
L_04ff:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    bx = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    es = b1_rd16(ds, (uint16_t)((di) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)((ax) | (0x1U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(es, (uint16_t)(bx + 0xa), (uint16_t)(ax));
    goto L_0682;
L_0513:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)(ax));
    goto L_0682;
L_0522:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(ax));
    goto L_0682;
L_0531:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)(ax));
    goto L_0682;
L_0540:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    b1_wr16(ds, (uint16_t)(di + 0x14), (uint16_t)(ax));
    goto L_0682;
L_054f:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    b1_wr16(ds, (uint16_t)(di + 0x16), (uint16_t)(ax));
    goto L_0682;
L_055e:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    b1_wr16(ds, (uint16_t)(di + 0x18), (uint16_t)(ax));
    goto L_0682;
L_056d:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)((di) - (0xCU)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 0xe)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    b1_wr16(ds, (uint16_t)(di + 0x1c), (uint16_t)(ax));
    goto L_0682;
L_0587:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)((di) - (0x14U)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 0xe)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    b1_wr16(ds, (uint16_t)(di + 0x2c), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_05ba;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_05b4;
    goto L_0682;
L_05b4:;
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x1a))) + 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)(cmp_a));
    goto L_0682;
L_05ba:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1a))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_05c6;
    goto L_0682;
L_05c6:;
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di + 0x1a))) - 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)(cmp_a));
    goto L_0682;
L_05cc:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)((di) - (0x1CU)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 0xe)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    b1_wr16(ds, (uint16_t)(di + 0x3c), (uint16_t)(ax));
    goto L_0682;
L_05e6:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    b1_wr16(ds, (uint16_t)(di + 0xc), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(dx));
    bx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    es = b1_rd16(ds, (uint16_t)((di + 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(es, (uint16_t)(bx)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(es, (uint16_t)(bx + 2)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x1a) + 2U));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(dx));
    goto L_0682;
L_0617:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x1a) + 2U));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)(ax));
    goto L_0315;
L_0634:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(bx + 4)));
    ds = b1_rd16(es, (uint16_t)((bx + 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)((ax) | (b1_rd16(ds, (uint16_t)(di + 2)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0682;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x27U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x8000U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(bx + 4)));
    ds = b1_rd16(es, (uint16_t)((bx + 4) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF7DAU, 0x0028U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)(0x2U));
    goto L_0682;
L_0676:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    b1_wr16(ds, (uint16_t)(di + 0x58), (uint16_t)(ax));
L_0682:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x16))) & (0x2U)); cmp_b = 0U;
    if ((cmp_a) != (cmp_b)) goto L_0696;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_06b7;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x16))) & (0x1U)); cmp_b = 0U;
    if ((cmp_a) == (cmp_b)) goto L_06b7;
L_0696:;
    b1_wr16(ss, (uint16_t)(bp - 0x1c), (uint16_t)(0x13U));
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(si));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x20);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF004U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_06b7:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x16))) & (0x4U)); cmp_b = 0U;
    if ((cmp_a) == (cmp_b)) goto L_06ec;
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(0x2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9e98_0186(); /* 9E98:0186 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9e98_0186(); /* 9E98:0186 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_06ec:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x16))) & (0x1U)); cmp_b = 0U;
    if ((cmp_a) == (cmp_b)) goto L_06ff;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a006_0a31(); /* A006:0A31 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_06ff:;
    ax = b1_call_far(0xF1D1U, 0x006CU, ax, dx);
L_0704:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A006:070A (phys 0xA076A..0xA07B3, size=74B, 30 insns)
 * ============================================================================ */
uint16_t b1_a006_070a(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA006U, es = 0xA006U, ss = 0x1130U, cs = 0xA006U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((si) | (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_074e;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_074e;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1034)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1036)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_074e;
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x103c))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x1038)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x103a)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    ax = (uint16_t)(0x1U);
    goto L_0750;
L_074e:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0750:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A006:0754 (phys 0xA07B4..0xA0811, size=94B, 43 insns)
 * ============================================================================ */
uint16_t b1_a006_0754(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA006U, es = 0xA006U, ss = 0x1130U, cs = 0xA006U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    si = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x9U);
    if ((cmp_a) == (cmp_b)) goto L_076e;
    si = (uint16_t)(0xFFFFU);
    goto L_0791;
L_076e:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a006_070a(); /* A006:070A */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_078e;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xe)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    if ((cmp_a) == (cmp_b)) goto L_0791;
L_078e:;
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_076e;
L_0791:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x8U);
    if ((cmp_a) != (cmp_b)) goto L_07a2;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    ax = (uint16_t)(0xFFFFU);
    goto L_07ac;
L_07a2:;
    ax = (uint16_t)(si);
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    ax = (uint16_t)(si);
L_07ac:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A006:07B2 (phys 0xA0812..0xA09B1, size=416B, 133 insns)
 * ============================================================================ */
uint16_t b1_a006_07b2(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA006U, es = 0xA006U, ss = 0x1130U, cs = 0xA006U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0xFFFFU));
    cmp_a = (uint16_t)((si) | (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_07c9;
    goto L_094c;
L_07c9:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_07d1;
    goto L_094c;
L_07d1:;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1034)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1036)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    if ((cmp_a) != (cmp_b)) goto L_07e9;
    goto L_0949;
L_07e9:;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1034)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x1U));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0805;
    goto L_0949;
L_0805:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a006_070a(); /* A006:070A */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_081a;
    goto L_0949;
L_081a:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x4c), (uint16_t)(si));
    b1_wr16(ds, (uint16_t)(di + 0x52), (uint16_t)(0xFFFFU));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(0x0U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    cmp_a = (uint16_t)((ax) + (0x8U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(dx));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    es = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    ds = b1_rd16(es, (uint16_t)((bx) + 2U));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(0x400U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    ds = b1_rd16(es, (uint16_t)((bx) + 2U));
    ax = (uint16_t)(0x2U);
    b1_wr16(ds, (uint16_t)(di + 0xc), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    ds = b1_rd16(es, (uint16_t)((bx) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x54), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    cmp_a = (uint16_t)((ax) + (0x56U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x25U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAAE8U, 0x0009U, ax, dx); /* param_db_get */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x56))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_08b6;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    es = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    ds = b1_rd16(es, (uint16_t)((bx) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(0x3U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x50), (uint16_t)(0x1U));
    goto L_08c9;
L_08b6:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    es = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    ds = b1_rd16(es, (uint16_t)((bx) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x50), (uint16_t)(0x0U));
L_08c9:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x5a), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x4e), (uint16_t)(0x1U));
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(0x8U));
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x14), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x16), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x18), (uint16_t)(0xFU));
    b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
L_08fe:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0933;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 8)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    b1_wr16(ds, (uint16_t)(di + 0x1c), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 8)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di + 0x2c), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 8)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di + 0x3c), (uint16_t)(0xFU));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    goto L_08fe;
L_0933:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0xc), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x58), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a006_0a58(); /* A006:0A58 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0949:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
L_094c:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A006:0952 (phys 0xA09B2..0xA0A09, size=88B, 31 insns)
 * ============================================================================ */
uint16_t b1_a006_0952(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA006U, es = 0xA006U, ss = 0x1130U, cs = 0xA006U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_0959:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_099c;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1034)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1036)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x103c))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1038)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x103a)));
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x1042))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x103e)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1040)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_0959;
L_099c:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1034)));
    ds = b1_rd16(cs, (uint16_t)((0x1034) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(0x1U));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A006:09AA (phys 0xA0A0A..0xA0A90, size=135B, 50 insns)
 * ============================================================================ */
uint16_t b1_a006_09aa(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA006U, es = 0xA006U, ss = 0x1130U, cs = 0xA006U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_09b4:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0a2b;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1034)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1036)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0a28;
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x103c))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x1038)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x103a)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x52))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0a02;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x52))));
    ax = b1_call_far(0xF117U, 0x05CBU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(dx));
L_0a02:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    bx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    es = b1_rd16(ds, (uint16_t)((di + 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(es, (uint16_t)(bx)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(es, (uint16_t)(bx + 2)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(dx));
L_0a28:;
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_09b4;
L_0a2b:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A006:0A31 (phys 0xA0A91..0xA0AB7, size=39B, 20 insns)
 * ============================================================================ */
uint16_t b1_a006_0a31(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA006U, es = 0xA006U, ss = 0x1130U, cs = 0xA006U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a006_0a58(); /* A006:0A58 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9e98_0186(); /* 9E98:0186 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A006:0A58 (phys 0xA0AB8..0xA0E2A, size=883B, 303 insns)
 * ============================================================================ */
uint16_t b1_a006_0a58(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA006U, es = 0xA006U, ss = 0x1130U, cs = 0xA006U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x48U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a006_070a(); /* A006:070A */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0a77;
    goto L_0dc5;
L_0a77:;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1044)));
    ds = b1_rd16(cs, (uint16_t)((0x1044) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xc) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x19U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x48);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF7DEU, 0x008BU, ax, dx); /* ext_memset_words */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr8(ss, (uint16_t)(bp - 0x3e), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xe)));
    cmp_a = (uint16_t)((ax) & (0xFU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x3d))) & (0xFFF0U)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x3d), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x3d))) | (ax)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x3d), (uint16_t)(cmp_a));
    b1_wr16(ss, (uint16_t)(bp - 0x44), (uint16_t)(0xF00BU));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xc) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xe)));
    b1_wr16(ss, (uint16_t)(bp - 0x3a), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 0x3c), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0afd;
    goto L_0d0b;
L_0afd:;
    ax = (uint16_t)(0xF004U);
    b1_wr16(ss, (uint16_t)(bp - 0x42), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x48), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    /* cdq  */
    { int16_t _d = (int16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))); if (_d != 0) { int32_t _n = ((int32_t)(int16_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(0x104c)));
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x104e)));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1048)));
    ds = b1_rd16(cs, (uint16_t)((0x1048) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(0x104c)));
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x104e)));
    cmp_a = (uint16_t)((ax) + (0xEU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1050)));
    ds = b1_rd16(cs, (uint16_t)((0x1050) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1054)));
    ds = b1_rd16(cs, (uint16_t)((0x1054) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1048)));
    ds = b1_rd16(cs, (uint16_t)((0x1048) + 2U));
    bx = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    es = b1_rd16(ds, (uint16_t)((di) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1050)));
    ds = b1_rd16(cs, (uint16_t)((0x1050) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(es, (uint16_t)(bx + 6), (uint16_t)(ax));
    b1_wr16(es, (uint16_t)(bx + 8), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1048)));
    ds = b1_rd16(cs, (uint16_t)((0x1048) + 2U));
    bx = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    es = b1_rd16(ds, (uint16_t)((di) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(es, (uint16_t)(bx + 0xa), (uint16_t)(ax));
    b1_wr16(es, (uint16_t)(bx + 0xc), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1050)));
    ds = b1_rd16(cs, (uint16_t)((0x1050) + 2U));
    bx = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    es = b1_rd16(ds, (uint16_t)((di) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1048)));
    ds = b1_rd16(cs, (uint16_t)((0x1048) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(es, (uint16_t)(bx + 0xa), (uint16_t)(ax));
    b1_wr16(es, (uint16_t)(bx + 0xc), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1050)));
    ds = b1_rd16(cs, (uint16_t)((0x1050) + 2U));
    bx = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    es = b1_rd16(ds, (uint16_t)((di) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(es, (uint16_t)(bx + 6), (uint16_t)(ax));
    b1_wr16(es, (uint16_t)(bx + 8), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x5a)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0bdb;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x105a))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x1058))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))));
    ax = b1_a006_0dcb(); /* A006:0DCB */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0bdb:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x12)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0bff;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x16))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x14))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))));
    ax = b1_a006_0dcb(); /* A006:0DCB */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0c38;
L_0bff:;
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_0c01:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0c38;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 8)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x3c))));
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 8)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x2c))));
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 8)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1c))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))));
    ax = b1_a006_0dcb(); /* A006:0DCB */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_0c01;
L_0c38:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))));
    ax = b1_a006_0dcb(); /* A006:0DCB */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1048)));
    es = b1_rd16(cs, (uint16_t)((0x1048) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    ds = b1_rd16(es, (uint16_t)((bx) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 6)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    b1_wr16(ss, (uint16_t)(bp - 0x40), (uint16_t)(0x1FU));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14)));
    b1_wr16(ss, (uint16_t)(bp - 0x38), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x56))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0c84;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))); cmp_b = (uint16_t)(0x200U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0c84;
    ax = (uint16_t)(0x1U);
    goto L_0c86;
L_0c84:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0c86:;
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x6U) & 0xFFU));
    ax = (uint16_t)(((uint16_t)(ax) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((ax) & (0xC0U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x3d))) & (0xFF3FU)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x3d), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x3d))) | (ax)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x3d), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_0c97:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1050)));
    ds = b1_rd16(cs, (uint16_t)((0x1050) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(dx); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    if ((cmp_a) != (cmp_b)) goto L_0cab;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    if ((cmp_a) == (cmp_b)) goto L_0cf5;
L_0cab:;
    ax = (uint16_t)(si);
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cx = (uint16_t)(ax);
    bx = (uint16_t)(bp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    es = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    cmp_a = (uint16_t)((bx) + (cx)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    cmp_a = (uint16_t)((ax) - 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) & (0xFFFU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(es, (uint16_t)(bx - 0x34))) & (0xF000U)); cmp_b = 0U; b1_wr16(es, (uint16_t)(bx - 0x34), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(es, (uint16_t)(bx - 0x34))) | (ax)); cmp_b = 0U; b1_wr16(es, (uint16_t)(bx - 0x34), (uint16_t)(cmp_a));
    bx = (uint16_t)(si);
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((bx) + (bp)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    es = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    ax = (uint16_t)(((uint16_t)(ax) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((ax) & (0xF0U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(es, (uint16_t)(bx - 0x33))) & (0xFF0FU)); cmp_b = 0U; b1_wr16(es, (uint16_t)(bx - 0x33), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(es, (uint16_t)(bx - 0x33))) | (ax)); cmp_b = 0U; b1_wr16(es, (uint16_t)(bx - 0x33), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 6)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    goto L_0c97;
L_0cf5:;
    b1_wr16(ss, (uint16_t)(bp - 0x36), (uint16_t)(si));
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x6U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_0d00;
    goto L_0d8e;
L_0d00:;
    ax = (uint16_t)(si);
    cmp_a = (uint16_t)((ax) - (0x6U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x46), (uint16_t)(ax));
    goto L_0d8e;
L_0d0b:;
    ax = (uint16_t)(0xF00AU);
    b1_wr16(ss, (uint16_t)(bp - 0x42), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x48), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    b1_wr16(ss, (uint16_t)(bp - 0x38), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x4e)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    ax = (uint16_t)(((uint16_t)(ax) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((ax) & (0x30U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x3d))) & (0xFFCFU)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x3d), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x3d))) | (ax)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x3d), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0d51;
    b1_wr16(ss, (uint16_t)(bp - 0x40), (uint16_t)(0x1EU));
    b1_wr16(ss, (uint16_t)(bp - 0x38), (uint16_t)(((uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x38))) >> ((0x1U) & 15U))));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x50)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x6U) & 0xFFU));
    ax = (uint16_t)(((uint16_t)(ax) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((ax) & (0xC0U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x3d))) & (0xFF3FU)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x3d), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x3d))) | (ax)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x3d), (uint16_t)(cmp_a));
    goto L_0d66;
L_0d51:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_0d66;
    b1_wr16(ss, (uint16_t)(bp - 0x40), (uint16_t)(0x1DU));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x3d))) & (0xFF3FU)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x3d), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x3d))) | (0x0U)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x3d), (uint16_t)(cmp_a));
L_0d66:;
    b1_wr16(ss, (uint16_t)(bp - 0x36), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x10)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x4U) & 0xFFU));
    ax = (uint16_t)(((uint16_t)(ax) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)((ax) & (0xF0U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x33))) & (0xFF0FU)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x33), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x33))) | (ax)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x33), (uint16_t)(cmp_a));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x38)));
    cmp_a = (uint16_t)((ax) & (0xFFFU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x34))) & (0xF000U)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x34), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x34))) | (ax)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x34), (uint16_t)(cmp_a));
L_0d8e:;
    ax = b1_call_far(0xF1D1U, 0x0046U, ax, dx);
    ax = (uint16_t)(0x19U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x48);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xc) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    cmp_a = (uint16_t)((ax) - (0x4U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF7DEU, 0x0053U, ax, dx); /* ext_memcpy_words */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_call_far(0xF1D1U, 0x006CU, ax, dx);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1044)));
    ds = b1_rd16(cs, (uint16_t)((0x1044) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0dc5:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A006:0DCB (phys 0xA0E2B..0xA1050, size=550B, 188 insns)
 * ============================================================================ */
uint16_t b1_a006_0dcb(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA006U, es = 0xA006U, ss = 0x1130U, cs = 0xA006U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp + 0xe))) - (ax)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp + 0xe), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x1U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0e0e;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp + 0x10)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) - 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    /* cdq  */
    { int16_t _d = (int16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); if (_d != 0) { int32_t _n = ((int32_t)(int16_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    b1_wr16(ss, (uint16_t)(bp + 0x10), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0e04;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    cmp_a = (uint16_t)(0U - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp + 0xa)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) - 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    /* cdq  */
    { int16_t _d = (int16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); if (_d != 0) { int32_t _n = ((int32_t)(int16_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    cmp_a = (uint16_t)(0U - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_0e0b;
L_0e04:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    /* cdq  */
    { int16_t _d = (int16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); if (_d != 0) { int32_t _n = ((int32_t)(int16_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
L_0e0b:;
    b1_wr16(ss, (uint16_t)(bp + 0xe), (uint16_t)(ax));
L_0e0e:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0e1f;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp + 0x10))) + (ax)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp + 0x10), (uint16_t)(cmp_a));
    b1_wr16(ss, (uint16_t)(bp + 0xe), (uint16_t)(0x0U));
L_0e1f:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x200U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0e29;
    goto L_0feb;
L_0e29:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_0e32;
    goto L_0feb;
L_0e32:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1048)));
    es = b1_rd16(cs, (uint16_t)((0x1048) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
L_0e3a:;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 6)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1050)));
    ds = b1_rd16(cs, (uint16_t)((0x1050) + 2U));
    cmp_a = (uint16_t)(dx); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    if ((cmp_a) != (cmp_b)) goto L_0e57;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    if ((cmp_a) != (cmp_b)) goto L_0e57;
    goto L_0f56;
L_0e57:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0e65;
    goto L_0f1e;
L_0e65:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1054)));
    ds = b1_rd16(cs, (uint16_t)((0x1054) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x105c))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x104c)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x104e)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) + 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di), (uint16_t)(cmp_a));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0xc), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xa)));
    ds = b1_rd16(es, (uint16_t)((si + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0xc), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp + 0x10)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x200U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0ee8;
    ax = (uint16_t)(0x200U);
    cmp_a = (uint16_t)((ax) - (b1_rd16(ss, (uint16_t)(bp + 0xe)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp + 0x10), (uint16_t)(ax));
L_0ee8:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp + 0x10)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_0f07;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp + 0x10), (uint16_t)(0x0U));
    goto L_0feb;
L_0f07:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    cmp_a = (uint16_t)((ax) - (b1_rd16(ss, (uint16_t)(bp + 0xe)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(ax));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    goto L_0f30;
L_0f1e:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(es, (uint16_t)(si + 4)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0f50;
L_0f30:;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    cmp_a = (uint16_t)((ax) - (b1_rd16(ss, (uint16_t)(bp + 0xe)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) + (b1_rd16(es, (uint16_t)(si + 2)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp + 0x10))) - (ax)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp + 0x10), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_0f46;
    goto L_0feb;
L_0f46:;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(es, (uint16_t)(si + 4)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp + 0xe), (uint16_t)(ax));
L_0f50:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    goto L_0e3a;
L_0f56:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_0f5f;
    goto L_0feb;
L_0f5f:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1054)));
    ds = b1_rd16(cs, (uint16_t)((0x1054) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x105c))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x104c)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x104e)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) + 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di), (uint16_t)(cmp_a));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0xc), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xa)));
    ds = b1_rd16(es, (uint16_t)((si + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0xc), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp + 0x10)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x200U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0fe2;
    ax = (uint16_t)(0x200U);
    cmp_a = (uint16_t)((ax) - (b1_rd16(ss, (uint16_t)(bp + 0xe)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp + 0x10), (uint16_t)(ax));
L_0fe2:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(ax));
L_0feb:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A006:0FF1 (phys 0xA1051..0xA1090, size=64B, 30 insns)
 * ============================================================================ */
uint16_t b1_a006_0ff1(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA006U, es = 0xA006U, ss = 0x1130U, cs = 0xA006U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) == (cmp_b)) goto L_102b;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9e98_0186(); /* 9E98:0186 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_102b:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A10C:0000 (phys 0xA10C0..0xA11FF, size=320B, 102 insns)
 * ============================================================================ */
uint16_t b1_a10c_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA10CU, es = 0xA10CU, ss = 0x1130U, cs = 0xA10CU;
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
    ax = b1_a10c_0140(); /* A10C:0140 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_001f;
    goto L_013a;
L_001f:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x10U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_002a;
    goto L_013a;
L_002a:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0055;
    case 1U: goto L_0061;
    case 2U: goto L_007c;
    case 3U: goto L_0089;
    case 4U: goto L_0096;
    case 5U: goto L_00a3;
    case 6U: goto L_00c2;
    case 7U: goto L_00e6;
    case 8U: goto L_00f2;
    case 9U: goto L_00fe;
    case 10U: goto L_00ce;
    case 11U: goto L_00da;
    case 12U: goto L_010a;
    case 13U: goto L_0122;
    case 14U: goto L_0116;
    case 15U: goto L_00b7;
    case 16U: goto L_012e;
    default: break;
    }
L_0055:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    goto L_0138;
L_0061:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    cmp_a = (uint16_t)((ax) + (0x2U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = b1_call_far(0xF98BU, 0x00A0U, ax, dx); /* ext_str_copy */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_013a;
L_007c:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x1e)));
    goto L_0138;
L_0089:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xc)));
    goto L_0138;
L_0096:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xe)));
    goto L_0138;
L_00a3:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x14)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x16)));
L_00ac:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    goto L_013a;
L_00b7:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x10)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x12)));
    goto L_00ac;
L_00c2:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x18)));
    goto L_0138;
L_00ce:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x1a)));
    goto L_0138;
L_00da:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x1c)));
    goto L_0138;
L_00e6:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x20)));
    goto L_0138;
L_00f2:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x22)));
    goto L_0138;
L_00fe:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x24)));
    goto L_0138;
L_010a:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x26)));
    goto L_0138;
L_0116:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x2a)));
    goto L_0138;
L_0122:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x28)));
    goto L_0138;
L_012e:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x2c)));
L_0138:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
L_013a:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A10C:0140 (phys 0xA1200..0xA122F, size=48B, 23 insns)
 * ============================================================================ */
uint16_t b1_a10c_0140(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA10CU, es = 0xA10CU, ss = 0x1130U, cs = 0xA10CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((si) | (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_016a;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0xEU);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_016a;
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x2aa))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (0x2ACU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(cs);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    ax = (uint16_t)(0x1U);
    goto L_016c;
L_016a:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_016c:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A10C:0170 (phys 0xA1230..0xA135C, size=301B, 118 insns)
 * ============================================================================ */
uint16_t b1_a10c_0170(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA10CU, es = 0xA10CU, ss = 0x1130U, cs = 0xA10CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x18U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    si = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x7U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_018d;
    goto L_027b;
L_018d:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_01a6;
    case 1U: goto L_01d3;
    case 2U: goto L_027b;
    case 3U: goto L_027b;
    case 4U: goto L_027b;
    case 5U: goto L_027b;
    case 6U: goto L_027b;
    case 7U: goto L_0255;
    default: break;
    }
L_01a6:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a10c_0140(); /* A10C:0140 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_01bb;
    goto L_027b;
L_01bb:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    if ((cmp_a) != (cmp_b)) goto L_01d0;
L_01c8:;
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x1U));
    goto L_027b;
L_01d0:;
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_01a6;
L_01d3:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a10c_0140(); /* A10C:0140 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_01e8;
    goto L_027b;
L_01e8:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(dx));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)(dx));
L_0201:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x14) + 2U));
    cmp_a = (uint16_t)(b1_rd8(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0231;
    cmp_a = (uint16_t)(b1_rd8(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x61U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_021e;
    cmp_a = (uint16_t)(b1_rd8(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x7AU);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_021e;
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ds, (uint16_t)(di))) & 0xFFU));
    /* cwde  */
    cmp_a = (uint16_t)((ax) - (0x20U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x18) + 2U));
    goto L_0227;
L_021e:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x14) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x18) + 2U));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(es, (uint16_t)(bx))) & 0xFFU));
L_0227:;
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(((uint8_t)(ax & 0xFFU))));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x18))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x14))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(cmp_a));
    goto L_0201;
L_0231:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x18) + 2U));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF98BU, 0x0050U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0251;
    goto L_01c8;
L_0251:;
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_01d3;
L_0255:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a10c_0140(); /* A10C:0140 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_027b;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x20)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    if ((cmp_a) != (cmp_b)) goto L_0278;
    goto L_01c8;
L_0278:;
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_0255;
L_027b:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_028d;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    ax = (uint16_t)(0xFFFFU);
    goto L_0297;
L_028d:;
    ax = (uint16_t)(si);
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    ax = (uint16_t)(si);
L_0297:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A10C:029D (phys 0xA135D..0xA1368, size=12B, 9 insns)
 * ============================================================================ */
uint16_t b1_a10c_029d(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA10CU, es = 0xA10CU, ss = 0x1130U, cs = 0xA10CU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0xCU);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A15F:0000 (phys 0xA15F0..0xA16D8, size=233B, 71 insns)
 * ============================================================================ */
uint16_t b1_a15f_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA15FU, es = 0xA15FU, ss = 0x1130U, cs = 0xA15FU;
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
    ax = b1_a15f_02cd(); /* A15F:02CD */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_001f;
    goto L_00e3;
L_001f:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x12U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_002a;
    goto L_00e3;
L_002a:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0059;
    case 1U: goto L_00e3;
    case 2U: goto L_0065;
    case 3U: goto L_00e3;
    case 4U: goto L_0071;
    case 5U: goto L_007b;
    case 6U: goto L_0082;
    case 7U: goto L_0089;
    case 8U: goto L_0095;
    case 9U: goto L_00a1;
    case 10U: goto L_00ad;
    case 11U: goto L_00cb;
    case 12U: goto L_00d7;
    case 13U: goto L_00e3;
    case 14U: goto L_00e3;
    case 15U: goto L_00b9;
    case 16U: goto L_00c2;
    case 17U: goto L_00b9;
    case 18U: goto L_00c2;
    default: break;
    }
L_0059:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 2)));
    goto L_00e1;
L_0065:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 8)));
    goto L_00e1;
L_0071:;
    ax = b1_a10c_029d(); /* A10C:029D */
L_0076:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    goto L_00e1;
L_007b:;
    ax = b1_9bce_00ef(); /* 9BCE:00EF */
    goto L_0076;
L_0082:;
    ax = b1_a261_0b1c(); /* A261:0B1C */
    goto L_0076;
L_0089:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xa)));
    goto L_00e1;
L_0095:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xc)));
    goto L_00e1;
L_00a1:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xe)));
    goto L_00e1;
L_00ad:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x10)));
    goto L_00e1;
L_00b9:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x2U));
    goto L_00e3;
L_00c2:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1000U));
    goto L_00e3;
L_00cb:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x12)));
    goto L_00e1;
L_00d7:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x14)));
L_00e1:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
L_00e3:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A15F:00E9 (phys 0xA16D9..0xA18BC, size=484B, 170 insns)
 * ============================================================================ */
uint16_t b1_a15f_00e9(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA15FU, es = 0xA15FU, ss = 0x1130U, cs = 0xA15FU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x2EU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a15f_02cd(); /* A15F:02CD */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0108;
    goto L_02c7;
L_0108:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xCU);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0113;
    goto L_02c7;
L_0113:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0136;
    case 1U: goto L_02c7;
    case 2U: goto L_0145;
    case 3U: goto L_02c7;
    case 4U: goto L_02c7;
    case 5U: goto L_02c7;
    case 6U: goto L_02c7;
    case 7U: goto L_015e;
    case 8U: goto L_02c7;
    case 9U: goto L_02c7;
    case 10U: goto L_0299;
    case 11U: goto L_016d;
    case 12U: goto L_021f;
    default: break;
    }
L_0136:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(ax));
    goto L_02c7;
L_0145:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x354)));
    ds = b1_rd16(cs, (uint16_t)((0x354) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_02c7;
L_015e:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(ax));
    goto L_02c7;
L_016d:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0181;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)(0x2U));
    goto L_0193;
L_0181:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1000U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0193;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)(0x1000U));
L_0193:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x1U));
L_01a9:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bb96_07ef(); /* BB96:07EF */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_01dc;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_01a9;
L_01dc:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x358)));
    ds = b1_rd16(cs, (uint16_t)((0x358) + 2U));
L_01e4:;
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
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
    if ((cmp_a) != (cmp_b)) goto L_0208;
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(0x2U));
L_0208:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bb96_0314(); /* BB96:0314 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_02c7;
L_021f:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0233;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)(0x2U));
    goto L_0245;
L_0233:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1000U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0245;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)(0x1000U));
L_0245:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x14), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x1U));
L_025b:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xCU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bb96_07ef(); /* BB96:07EF */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_028e;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_025b;
L_028e:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x35c)));
    ds = b1_rd16(cs, (uint16_t)((0x35c) + 2U));
    goto L_01e4;
L_0299:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    ax = b1_cc5b_0000(); /* CC5B:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_02ba;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(0xFFFFU));
    goto L_02c7;
L_02ba:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    es = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 2)));
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(ax));
L_02c7:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A15F:02CD (phys 0xA18BD..0xA18EC, size=48B, 20 insns)
 * ============================================================================ */
uint16_t b1_a15f_02cd(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA15FU, es = 0xA15FU, ss = 0x1130U, cs = 0xA15FU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_02f7;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x364))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x360)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x362)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    ax = (uint16_t)(0x1U);
    goto L_02f9;
L_02f7:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_02f9:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A15F:02FD (phys 0xA18ED..0xA1943, size=87B, 28 insns)
 * ============================================================================ */
uint16_t b1_a15f_02fd(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA15FU, es = 0xA15FU, ss = 0x1130U, cs = 0xA15FU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x360)));
    ds = b1_rd16(cs, (uint16_t)((0x360) + 2U));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(0xFFFFU));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x354)));
    ds = b1_rd16(cs, (uint16_t)((0x354) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x360)));
    ds = b1_rd16(cs, (uint16_t)((0x360) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0xc), (uint16_t)(0xFFFFU));
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)(0xFFFFU));
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(0x0U));
    ax = (uint16_t)(0x20U);
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x358)));
    ds = b1_rd16(cs, (uint16_t)((0x358) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    ax = (uint16_t)(0x20U);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x360)));
    ds = b1_rd16(cs, (uint16_t)((0x360) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x14), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x35c)));
    ds = b1_rd16(cs, (uint16_t)((0x35c) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A196:0000 (phys 0xA1960..0xA1A82, size=291B, 94 insns)
 * ============================================================================ */
uint16_t b1_a196_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA196U, es = 0xA196U, ss = 0x1130U, cs = 0xA196U;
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
    ax = b1_a196_029f(); /* A196:029F */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_001f;
    goto L_011d;
L_001f:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xDU);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_002a;
    goto L_011d;
L_002a:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_004f;
    case 1U: goto L_005d;
    case 2U: goto L_0069;
    case 3U: goto L_0075;
    case 4U: goto L_00a9;
    case 5U: goto L_009d;
    case 6U: goto L_00b4;
    case 7U: goto L_00c0;
    case 8U: goto L_00cc;
    case 9U: goto L_00d8;
    case 10U: goto L_00e5;
    case 11U: goto L_00ff;
    case 12U: goto L_00f2;
    case 13U: goto L_010c;
    default: break;
    }
L_004f:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
L_0058:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_011d;
L_005d:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x16)));
    goto L_0058;
L_0069:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 2)));
    goto L_0058;
L_0075:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0092;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18))));
    ax = b1_call_far(0xF117U, 0x05CBU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(dx));
L_0092:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 6)));
    goto L_0115;
L_009d:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x18)));
    goto L_0058;
L_00a9:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa)));
    goto L_0115;
L_00b4:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xc)));
    goto L_0058;
L_00c0:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x1a)));
    goto L_0058;
L_00cc:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xe)));
    goto L_0058;
L_00d8:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x1c)));
    goto L_0058;
L_00e5:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x10)));
    goto L_0058;
L_00f2:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x20)));
    goto L_0058;
L_00ff:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x1e)));
    goto L_0058;
L_010c:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x12)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x14)));
L_0115:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
L_011d:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A196:0123 (phys 0xA1A83..0xA1ACD, size=75B, 33 insns)
 * ============================================================================ */
uint16_t b1_a196_0123(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA196U, es = 0xA196U, ss = 0x1130U, cs = 0xA196U;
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
    ax = b1_a196_029f(); /* A196:029F */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0168;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) == (cmp_b)) goto L_0157;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x5U);
    if ((cmp_a) != (cmp_b)) goto L_0168;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + (0x18U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_0160;
L_0157:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + (0x4U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0160:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
L_0168:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A196:016E (phys 0xA1ACE..0xA1BFE, size=305B, 103 insns)
 * ============================================================================ */
uint16_t b1_a196_016e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA196U, es = 0xA196U, ss = 0x1130U, cs = 0xA196U;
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
    ax = b1_a196_029f(); /* A196:029F */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_018d;
    goto L_0299;
L_018d:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xDU);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0198;
    goto L_0299;
L_0198:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_01bd;
    case 1U: goto L_01cb;
    case 2U: goto L_01da;
    case 3U: goto L_0299;
    case 4U: goto L_0213;
    case 5U: goto L_01e9;
    case 6U: goto L_0226;
    case 7U: goto L_0234;
    case 8U: goto L_0242;
    case 9U: goto L_0250;
    case 10U: goto L_025e;
    case 11U: goto L_027a;
    case 12U: goto L_026c;
    case 13U: goto L_0288;
    default: break;
    }
L_01bd:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_0299;
L_01cb:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x16), (uint16_t)(ax));
    goto L_0299;
L_01da:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(ax));
    goto L_0299;
L_01e9:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x18), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_01fe;
    goto L_0299;
L_01fe:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF117U, 0x05CBU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(dx));
    goto L_0299;
L_0213:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(dx));
    goto L_0299;
L_0226:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0xc), (uint16_t)(ax));
    goto L_0299;
L_0234:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)(ax));
    goto L_0299;
L_0242:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)(ax));
    goto L_0299;
L_0250:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x1c), (uint16_t)(ax));
    goto L_0299;
L_025e:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(ax));
    goto L_0299;
L_026c:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x20), (uint16_t)(ax));
    goto L_0299;
L_027a:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x1e), (uint16_t)(ax));
    goto L_0299;
L_0288:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0x14), (uint16_t)(dx));
L_0299:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A196:029F (phys 0xA1BFF..0xA1C48, size=74B, 30 insns)
 * ============================================================================ */
uint16_t b1_a196_029f(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA196U, es = 0xA196U, ss = 0x1130U, cs = 0xA196U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((si) | (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_02e3;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x28U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_02e3;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x518)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x51a)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_02e3;
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x520))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x51c)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x51e)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    ax = (uint16_t)(0x1U);
    goto L_02e5;
L_02e3:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_02e5:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A196:02E9 (phys 0xA1C49..0xA1CE4, size=156B, 57 insns)
 * ============================================================================ */
uint16_t b1_a196_02e9(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA196U, es = 0xA196U, ss = 0x1130U, cs = 0xA196U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    si = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
L_02f6:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x28U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0375;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a196_029f(); /* A196:029F */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0337;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((ax) - 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xBU);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_0375;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_033a;
    case 1U: goto L_0354;
    case 2U: goto L_0375;
    case 3U: goto L_0375;
    case 4U: goto L_0375;
    case 5U: goto L_0375;
    case 6U: goto L_0375;
    case 7U: goto L_0375;
    case 8U: goto L_0375;
    case 9U: goto L_035f;
    case 10U: goto L_0375;
    case 11U: goto L_036a;
    default: break;
    }
L_0337:;
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_02f6;
L_033a:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x16)));
L_0343:;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    if ((cmp_a) != (cmp_b)) goto L_0337;
    ax = (uint16_t)(si);
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    ax = (uint16_t)(si);
    goto L_037f;
L_0354:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    goto L_0343;
L_035f:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x10)));
    goto L_0343;
L_036a:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x20)));
    goto L_0343;
L_0375:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    ax = (uint16_t)(0xFFFFU);
L_037f:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A196:0385 (phys 0xA1CE5..0xA1D43, size=95B, 38 insns)
 * ============================================================================ */
uint16_t b1_a196_0385(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA196U, es = 0xA196U, ss = 0x1130U, cs = 0xA196U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0xFFFFU));
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_0392:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x28U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_03db;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x518)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x51a)));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_03d8;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(si));
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x518)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x520))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x51c)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x51e)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a196_04cc(); /* A196:04CC */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_03db;
L_03d8:;
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_0392;
L_03db:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A196:03E4 (phys 0xA1D44..0xA1D81, size=62B, 27 insns)
 * ============================================================================ */
uint16_t b1_a196_03e4(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA196U, es = 0xA196U, ss = 0x1130U, cs = 0xA196U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((si) | (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_041b;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x28U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_041b;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x518)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x51a)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_041b;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x518)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    ax = (uint16_t)(si);
    goto L_041e;
L_041b:;
    ax = (uint16_t)(0xFFFFU);
L_041e:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A196:0422 (phys 0xA1D82..0xA1DCA, size=73B, 28 insns)
 * ============================================================================ */
uint16_t b1_a196_0422(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA196U, es = 0xA196U, ss = 0x1130U, cs = 0xA196U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_0429:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x28U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0443;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x518)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x51a)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_0429;
L_0443:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x518)));
    ds = b1_rd16(cs, (uint16_t)((0x518) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x50), (uint16_t)(0x1U));
    ax = (uint16_t)(0x28U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x51e))));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(0x51c)));
    cmp_a = (uint16_t)((ax) + (0x550U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a196_04cc(); /* A196:04CC */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A196:046B (phys 0xA1DCB..0xA1E2B, size=97B, 37 insns)
 * ============================================================================ */
uint16_t b1_a196_046b(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA196U, es = 0xA196U, ss = 0x1130U, cs = 0xA196U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_0475:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x28U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_04c6;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x518)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x51a)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_04c3;
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x520))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x51c)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x51e)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_04c3;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18))));
    ax = b1_call_far(0xF117U, 0x05CBU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(dx));
L_04c3:;
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_0475;
L_04c6:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A196:04CC (phys 0xA1E2C..0xA1E76, size=75B, 29 insns)
 * ============================================================================ */
uint16_t b1_a196_04cc(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA196U, es = 0xA196U, ss = 0x1130U, cs = 0xA196U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(ax);
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(dx));
    b1_wr16(ds, (uint16_t)(di + 0x16), (uint16_t)(0x1U));
    ax = (uint16_t)(0xFFFFU);
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0xc), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0x18), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    b1_wr16(ds, (uint16_t)(di + 0x1c), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0x1a), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0x20), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x1e), (uint16_t)(0x3U));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A1E9:0000 (phys 0xA1E90..0xA1F64, size=213B, 73 insns)
 * ============================================================================ */
uint16_t b1_a1e9_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA1E9U, es = 0xA1E9U, ss = 0x1130U, cs = 0xA1E9U;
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
    ax = b1_a1e9_0220(); /* A1E9:0220 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_001f;
    goto L_00cf;
L_001f:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xAU);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_002a;
    goto L_00cf;
L_002a:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0049;
    case 1U: goto L_0054;
    case 2U: goto L_0060;
    case 3U: goto L_007b;
    case 4U: goto L_006c;
    case 5U: goto L_0093;
    case 6U: goto L_009f;
    case 7U: goto L_00ab;
    case 8U: goto L_0087;
    case 9U: goto L_00b7;
    case 10U: goto L_00c3;
    default: break;
    }
L_0049:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    goto L_00cd;
L_0054:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x12)));
    goto L_00cd;
L_0060:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 2)));
    goto L_00cd;
L_006c:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0xc)))); /* fld dword ptr [di + 0xc] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    goto L_00cf;
L_007b:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 4)));
    goto L_00cd;
L_0087:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x10)));
    goto L_00cd;
L_0093:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 6)));
    goto L_00cd;
L_009f:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 8)));
    goto L_00cd;
L_00ab:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0xa)));
    goto L_00cd;
L_00b7:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x14)));
    goto L_00cd;
L_00c3:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x16)));
L_00cd:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
L_00cf:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A1E9:00D5 (phys 0xA1F65..0xA1FC7, size=99B, 39 insns)
 * ============================================================================ */
uint16_t b1_a1e9_00d5(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA1E9U, es = 0xA1E9U, ss = 0x1130U, cs = 0xA1E9U;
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
    ax = b1_a1e9_0220(); /* A1E9:0220 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0132;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)((ax) - (0x3U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_0132;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0116;
    case 1U: goto L_010b;
    case 2U: goto L_0121;
    default: break;
    }
L_010b:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + (0xCU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_012a;
L_0116:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + (0x4U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_012a;
L_0121:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + (0x6U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_012a:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
L_0132:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A1E9:0138 (phys 0xA1FC8..0xA20AF, size=232B, 82 insns)
 * ============================================================================ */
uint16_t b1_a1e9_0138(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA1E9U, es = 0xA1E9U, ss = 0x1130U, cs = 0xA1E9U;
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
    ax = b1_a1e9_0220(); /* A1E9:0220 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0157;
    goto L_021a;
L_0157:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xAU);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0162;
    goto L_021a;
L_0162:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0181;
    case 1U: goto L_018f;
    case 2U: goto L_019d;
    case 3U: goto L_01ba;
    case 4U: goto L_01ab;
    case 5U: goto L_01d6;
    case 6U: goto L_01e4;
    case 7U: goto L_01f2;
    case 8U: goto L_01c8;
    case 9U: goto L_0200;
    case 10U: goto L_020e;
    default: break;
    }
L_0181:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_021a;
L_018f:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)(ax));
    goto L_021a;
L_019d:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(ax));
    goto L_021a;
L_01ab:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0xc), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0xc] */
    (void)b1_fpu_pop();
    goto L_021a;
L_01ba:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(ax));
    goto L_021a;
L_01c8:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(ax));
    goto L_021a;
L_01d6:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(ax));
    goto L_021a;
L_01e4:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(ax));
    goto L_021a;
L_01f2:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(ax));
    goto L_021a;
L_0200:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x14), (uint16_t)(ax));
    goto L_021a;
L_020e:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x16), (uint16_t)(ax));
L_021a:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A1E9:0220 (phys 0xA20B0..0xA20F9, size=74B, 30 insns)
 * ============================================================================ */
uint16_t b1_a1e9_0220(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA1E9U, es = 0xA1E9U, ss = 0x1130U, cs = 0xA1E9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((si) | (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0264;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x40U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_0264;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x760)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x762)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0264;
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x768))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x764)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x766)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    ax = (uint16_t)(0x1U);
    goto L_0266;
L_0264:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0266:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A1E9:026A (phys 0xA20FA..0xA2162, size=105B, 47 insns)
 * ============================================================================ */
uint16_t b1_a1e9_026a(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA1E9U, es = 0xA1E9U, ss = 0x1130U, cs = 0xA1E9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    si = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
L_0277:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x40U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_029b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a1e9_0220(); /* A1E9:0220 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_02a7;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_02aa;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x7U);
    if ((cmp_a) == (cmp_b)) goto L_02b5;
L_029b:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    ax = (uint16_t)(0xFFFFU);
    goto L_02cd;
L_02a7:;
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_0277;
L_02aa:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x12)));
    goto L_02be;
L_02b5:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa)));
L_02be:;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    if ((cmp_a) != (cmp_b)) goto L_02a7;
    ax = (uint16_t)(si);
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    ax = (uint16_t)(si);
L_02cd:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A1E9:02D3 (phys 0xA2163..0xA224F, size=237B, 82 insns)
 * ============================================================================ */
uint16_t b1_a1e9_02d3(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA1E9U, es = 0xA1E9U, ss = 0x1130U, cs = 0xA1E9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_02e2:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x40U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_02ea;
    goto L_03b7;
L_02ea:;
    bx = (uint16_t)(si);
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((bx) + (b1_rd16(cs, (uint16_t)(0x760)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x762)));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(bx))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0300;
    goto L_03b3;
L_0300:;
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x768))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    bx = (uint16_t)(ax);
    cmp_a = (uint16_t)((bx) + (b1_rd16(cs, (uint16_t)(0x764)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x766)));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + 0x12))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_031c;
    goto L_03b3;
L_031c:;
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x768))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    bx = (uint16_t)(ax);
    cmp_a = (uint16_t)((bx) + (b1_rd16(cs, (uint16_t)(0x764)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + 2)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x76e))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    bx = (uint16_t)(ax);
    cmp_a = (uint16_t)((bx) + (b1_rd16(cs, (uint16_t)(0x76a)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x76c)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + 4)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x76e))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    bx = (uint16_t)(ax);
    cmp_a = (uint16_t)((bx) + (b1_rd16(cs, (uint16_t)(0x76a)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + 2)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 8)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    if ((cmp_a) != (cmp_b)) goto L_03b3;
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x768))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    bx = (uint16_t)(ax);
    cmp_a = (uint16_t)((bx) + (b1_rd16(cs, (uint16_t)(0x764)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x766)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)((di) - (di)); cmp_b = 0U; di = (uint16_t)(cmp_a);
L_037c:;
    cmp_a = (uint16_t)(di); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0395;
    bx = (uint16_t)(di);
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((bx) + (b1_rd16(ss, (uint16_t)(bp + 0xc)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(bx)));
    if ((cmp_a) == (cmp_b)) goto L_03b3;
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    goto L_037c;
L_0395:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((bx) + (b1_rd16(ss, (uint16_t)(bp + 0xc)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_wr16(ds, (uint16_t)(bx), (uint16_t)(ax));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_03b3;
    ax = b1_call_far(0xFFFFU, 0x0005U, ax, dx); /* ext_fatal_panic_vector */
L_03b3:;
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_02e2;
L_03b7:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A1E9:03C0 (phys 0xA2250..0xA23B3, size=356B, 121 insns)
 * ============================================================================ */
uint16_t b1_a1e9_03c0(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA1E9U, es = 0xA1E9U, ss = 0x1130U, cs = 0xA1E9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0444;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x774))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    bx = (uint16_t)(ax);
    cmp_a = (uint16_t)((bx) + (b1_rd16(cs, (uint16_t)(0x770)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x772)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(bx + 2))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x76e))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    bx = (uint16_t)(ax);
    cmp_a = (uint16_t)((bx) + (b1_rd16(cs, (uint16_t)(0x76a)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x76c)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + 4)));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x76e))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    bx = (uint16_t)(ax);
    cmp_a = (uint16_t)((bx) + (b1_rd16(cs, (uint16_t)(0x76a)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + 2)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 0xa)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(bx), (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    goto L_051e;
L_0444:;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_044b:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x40U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0453;
    goto L_051b;
L_0453:;
    bx = (uint16_t)(si);
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((bx) + (b1_rd16(cs, (uint16_t)(0x760)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x762)));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(bx))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0469;
    goto L_0517;
L_0469:;
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x768))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    bx = (uint16_t)(ax);
    cmp_a = (uint16_t)((bx) + (b1_rd16(cs, (uint16_t)(0x764)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x766)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + 0xa)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    if ((cmp_a) == (cmp_b)) goto L_0487;
    goto L_0517;
L_0487:;
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x768))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    bx = (uint16_t)(ax);
    cmp_a = (uint16_t)((bx) + (b1_rd16(cs, (uint16_t)(0x764)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + 0x12))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0517;
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x768))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    bx = (uint16_t)(ax);
    cmp_a = (uint16_t)((bx) + (b1_rd16(cs, (uint16_t)(0x764)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + 2)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x76e))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    bx = (uint16_t)(ax);
    cmp_a = (uint16_t)((bx) + (b1_rd16(cs, (uint16_t)(0x76a)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x76c)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + 4)));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x76e))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    bx = (uint16_t)(ax);
    cmp_a = (uint16_t)((bx) + (b1_rd16(cs, (uint16_t)(0x76a)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + 2)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 0xa)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)((di) - (di)); cmp_b = 0U; di = (uint16_t)(cmp_a);
L_04e0:;
    cmp_a = (uint16_t)(di); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_04f9;
    bx = (uint16_t)(di);
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((bx) + (b1_rd16(ss, (uint16_t)(bp + 0xc)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(bx)));
    if ((cmp_a) == (cmp_b)) goto L_0517;
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    goto L_04e0;
L_04f9:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((bx) + (b1_rd16(ss, (uint16_t)(bp + 0xc)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_wr16(ds, (uint16_t)(bx), (uint16_t)(ax));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0xCU);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0517;
    ax = b1_call_far(0xFFFFU, 0x0005U, ax, dx); /* ext_fatal_panic_vector */
L_0517:;
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_044b;
L_051b:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
L_051e:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A1E9:0524 (phys 0xA23B4..0xA2453, size=160B, 60 insns)
 * ============================================================================ */
uint16_t b1_a1e9_0524(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA1E9U, es = 0xA1E9U, ss = 0x1130U, cs = 0xA1E9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_0533:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0xCU);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_053b;
    goto L_05bb;
L_053b:;
    bx = (uint16_t)(si);
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((bx) + (b1_rd16(cs, (uint16_t)(0x776)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x778)));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(bx))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_05b7;
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x76e))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    bx = (uint16_t)(ax);
    cmp_a = (uint16_t)((bx) + (b1_rd16(cs, (uint16_t)(0x76a)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x76c)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + 4)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x76e))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    bx = (uint16_t)(ax);
    cmp_a = (uint16_t)((bx) + (b1_rd16(cs, (uint16_t)(0x76a)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + 2)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 6)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)((di) - (di)); cmp_b = 0U; di = (uint16_t)(cmp_a);
L_0580:;
    cmp_a = (uint16_t)(di); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0599;
    bx = (uint16_t)(di);
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((bx) + (b1_rd16(ss, (uint16_t)(bp + 0xa)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(bx)));
    if ((cmp_a) == (cmp_b)) goto L_05b7;
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    goto L_0580;
L_0599:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((bx) + (b1_rd16(ss, (uint16_t)(bp + 0xa)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_wr16(ds, (uint16_t)(bx), (uint16_t)(ax));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0xCU);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_05b7;
    ax = b1_call_far(0xFFFFU, 0x0005U, ax, dx); /* ext_fatal_panic_vector */
L_05b7:;
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_0533;
L_05bb:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A1E9:05C4 (phys 0xA2454..0xA24B2, size=95B, 38 insns)
 * ============================================================================ */
uint16_t b1_a1e9_05c4(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA1E9U, es = 0xA1E9U, ss = 0x1130U, cs = 0xA1E9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0xFFFFU));
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_05d1:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x40U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_061a;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x760)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x762)));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0617;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(si));
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x760)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x768))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x764)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x766)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a1e9_06ab(); /* A1E9:06AB */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_061a;
L_0617:;
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_05d1;
L_061a:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A1E9:0623 (phys 0xA24B3..0xA24F0, size=62B, 27 insns)
 * ============================================================================ */
uint16_t b1_a1e9_0623(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA1E9U, es = 0xA1E9U, ss = 0x1130U, cs = 0xA1E9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((si) | (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_065a;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x40U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_065a;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x760)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x762)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_065a;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x760)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    ax = (uint16_t)(si);
    goto L_065d;
L_065a:;
    ax = (uint16_t)(0xFFFFU);
L_065d:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A1E9:0661 (phys 0xA24F1..0xA253A, size=74B, 28 insns)
 * ============================================================================ */
uint16_t b1_a1e9_0661(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA1E9U, es = 0xA1E9U, ss = 0x1130U, cs = 0xA1E9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_0668:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x40U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0682;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x760)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x762)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_0668;
L_0682:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x760)));
    ds = b1_rd16(cs, (uint16_t)((0x760) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x80), (uint16_t)(0x1U));
    ax = (uint16_t)(0x40U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x766))));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(0x764)));
    cmp_a = (uint16_t)((ax) + (0x600U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a1e9_06ab(); /* A1E9:06AB */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A1E9:06AB (phys 0xA253B..0xA257A, size=64B, 26 insns)
 * ============================================================================ */
uint16_t b1_a1e9_06ab(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA1E9U, es = 0xA1E9U, ss = 0x1130U, cs = 0xA1E9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    ax = (uint16_t)(0xFFFFU);
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(0x1U));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)(0x3U));
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(0x1U));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di + 0x16), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0x14), (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0xc), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0xc] */
    (void)b1_fpu_pop();
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A1E9:06EB (phys 0xA257B..0xA25EF, size=117B, 51 insns)
 * ============================================================================ */
uint16_t b1_a1e9_06eb(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA1E9U, es = 0xA1E9U, ss = 0x1130U, cs = 0xA1E9U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_06f5:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x40U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_072a;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a1e9_0220(); /* A1E9:0220 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0727;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    if ((cmp_a) != (cmp_b)) goto L_0727;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x12)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    if ((cmp_a) != (cmp_b)) goto L_0727;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    if ((cmp_a) == (cmp_b)) goto L_0758;
L_0727:;
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_06f5;
L_072a:;
    ax = b1_a1e9_05c4(); /* A1E9:05C4 */
    si = (uint16_t)(ax);
    cmp_a = (uint16_t)((si) | (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0758;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a1e9_0220(); /* A1E9:0220 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    b1_wr16(ds, (uint16_t)(di + 0x12), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(ax));
L_0758:;
    ax = (uint16_t)(si);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A261:0000 (phys 0xA2610..0xA281A, size=523B, 176 insns)
 * ============================================================================ */
uint16_t b1_a261_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA261U, es = 0xA261U, ss = 0x1130U, cs = 0xA261U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0xEU);
    if ((cmp_a) != (cmp_b)) goto L_0077;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb2c)));
    ds = b1_rd16(cs, (uint16_t)((0xb2c) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0024;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xFFFFU));
    goto L_0205;
L_0024:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0038;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb30)));
    es = b1_rd16(cs, (uint16_t)((0xb30) + 2U));
L_002f:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    goto L_0203;
L_0038:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb30)));
    ds = b1_rd16(cs, (uint16_t)((0xb30) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x1U));
L_0047:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    if ((cmp_a) == (cmp_b)) goto L_006e;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    si = (uint16_t)(((uint16_t)(si) << ((0x1U) & 15U)));
    si = (uint16_t)(((uint16_t)(si) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((si) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; si = (uint16_t)(cmp_a);
    es = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb36)));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x28)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 8))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(cmp_a));
    goto L_0047;
L_006e:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    goto L_0203;
L_0077:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0xDU);
    if ((cmp_a) != (cmp_b)) goto L_00af;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a261_0487(); /* A261:0487 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_009b;
    goto L_0205;
L_009b:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x101U);
    if ((cmp_a) != (cmp_b)) goto L_00a5;
    goto L_0205;
L_00a5:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    goto L_0205;
L_00af:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a261_0487(); /* A261:0487 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_00c6;
    goto L_0205;
L_00c6:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x15U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_00d1;
    goto L_0205;
L_00d1:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_0106;
    case 1U: goto L_010c;
    case 2U: goto L_0119;
    case 3U: goto L_014a;
    case 4U: goto L_0157;
    case 5U: goto L_0167;
    case 6U: goto L_0170;
    case 7U: goto L_0179;
    case 8U: goto L_0185;
    case 9U: goto L_018e;
    case 10U: goto L_0197;
    case 11U: goto L_01a0;
    case 12U: goto L_01ac;
    case 13U: goto L_0205;
    case 14U: goto L_0205;
    case 15U: goto L_01b8;
    case 16U: goto L_01c7;
    case 17U: goto L_01d0;
    case 18U: goto L_01d9;
    case 19U: goto L_01e5;
    case 20U: goto L_01ef;
    case 21U: goto L_01f9;
    default: break;
    }
L_0106:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    goto L_002f;
L_010c:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 2)));
    goto L_0203;
L_0119:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x22))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0136;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x22))));
    ax = b1_call_far(0xF117U, 0x05CBU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x24), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0x26), (uint16_t)(dx));
L_0136:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x24)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x26)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    goto L_0205;
L_014a:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x22)));
    goto L_0203;
L_0157:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0xa)))); /* fld dword ptr [di + 0xa] */
L_015e:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    goto L_0205;
L_0167:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0xe)))); /* fld dword ptr [di + 0xe] */
    goto L_015e;
L_0170:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x12)))); /* fld dword ptr [di + 0x12] */
    goto L_015e;
L_0179:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 4)));
    goto L_0203;
L_0185:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x16)))); /* fld dword ptr [di + 0x16] */
    goto L_015e;
L_018e:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x1a)))); /* fld dword ptr [di + 0x1a] */
    goto L_015e;
L_0197:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x1e)))); /* fld dword ptr [di + 0x1e] */
    goto L_015e;
L_01a0:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 6)));
    goto L_0203;
L_01ac:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 8)));
    goto L_0203;
L_01b8:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x2a)))); /* fld qword ptr [di + 0x2a] */
L_01bf:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
    goto L_0205;
L_01c7:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x32)))); /* fld qword ptr [di + 0x32] */
    goto L_01bf;
L_01d0:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x3a)))); /* fld qword ptr [di + 0x3a] */
    goto L_01bf;
L_01d9:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x42)));
    goto L_0203;
L_01e5:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x44)))); /* fld dword ptr [di + 0x44] */
    goto L_015e;
L_01ef:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x48)))); /* fld dword ptr [di + 0x48] */
    goto L_015e;
L_01f9:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x4c)));
L_0203:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
L_0205:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A261:020B (phys 0xA281B..0xA28EF, size=213B, 70 insns)
 * ============================================================================ */
uint16_t b1_a261_020b(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA261U, es = 0xA261U, ss = 0x1130U, cs = 0xA261U;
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
    ax = b1_a261_0487(); /* A261:0487 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_022a;
    goto L_02da;
L_022a:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)((ax) - 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x13U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0236;
    goto L_02da;
L_0236:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_02ca;
    case 1U: goto L_02a9;
    case 2U: goto L_029e;
    case 3U: goto L_0267;
    case 4U: goto L_0272;
    case 5U: goto L_02da;
    case 6U: goto L_02da;
    case 7U: goto L_027d;
    case 8U: goto L_0288;
    case 9U: goto L_0293;
    case 10U: goto L_02da;
    case 11U: goto L_02da;
    case 12U: goto L_02da;
    case 13U: goto L_02da;
    case 14U: goto L_02da;
    case 15U: goto L_02da;
    case 16U: goto L_02da;
    case 17U: goto L_02da;
    case 18U: goto L_02b4;
    case 19U: goto L_02bf;
    default: break;
    }
L_0267:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + (0xAU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_02d2;
L_0272:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + (0xEU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_02d2;
L_027d:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + (0x16U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_02d2;
L_0288:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + (0x1AU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_02d2;
L_0293:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + (0x1EU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_02d2;
L_029e:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + (0x22U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_02d2;
L_02a9:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + (0x24U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_02d2;
L_02b4:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + (0x44U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_02d2;
L_02bf:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + (0x48U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_02d2;
L_02ca:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_02d2:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
L_02da:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A261:02E0 (phys 0xA28F0..0xA2A96, size=423B, 155 insns)
 * ============================================================================ */
uint16_t b1_a261_02e0(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA261U, es = 0xA261U, ss = 0x1130U, cs = 0xA261U;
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
    ax = b1_a261_0487(); /* A261:0487 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_02ff;
    goto L_0481;
L_02ff:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x15U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_030a;
    goto L_0481;
L_030a:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_033f;
    case 1U: goto L_034d;
    case 2U: goto L_0481;
    case 3U: goto L_035c;
    case 4U: goto L_0386;
    case 5U: goto L_03a2;
    case 6U: goto L_03b1;
    case 7U: goto L_03c1;
    case 8U: goto L_03d0;
    case 9U: goto L_03e0;
    case 10U: goto L_03f0;
    case 11U: goto L_0400;
    case 12U: goto L_040e;
    case 13U: goto L_0481;
    case 14U: goto L_0481;
    case 15U: goto L_041c;
    case 16U: goto L_042b;
    case 17U: goto L_043a;
    case 18U: goto L_0449;
    case 19U: goto L_0457;
    case 20U: goto L_0466;
    case 21U: goto L_0475;
    default: break;
    }
L_033f:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_0481;
L_034d:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(ax));
    goto L_0481;
L_035c:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x22), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x22))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0371;
    goto L_0481;
L_0371:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF117U, 0x05CBU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x24), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0x26), (uint16_t)(dx));
    goto L_0481;
L_0386:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0xa), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0xa] */
    (void)b1_fpu_pop();
L_0393:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    ax = b1_a261_0a5d(); /* A261:0A5D */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0481;
L_03a2:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0xe), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0xe] */
    (void)b1_fpu_pop();
    goto L_0393;
L_03b1:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x12), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    goto L_0481;
L_03c1:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(ax));
    goto L_0481;
L_03d0:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x16), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x16] */
    (void)b1_fpu_pop();
    goto L_0481;
L_03e0:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x1a), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x1a] */
    (void)b1_fpu_pop();
    goto L_0481;
L_03f0:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x1e), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x1e] */
    (void)b1_fpu_pop();
    goto L_0481;
L_0400:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(ax));
    goto L_0481;
L_040e:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(ax));
    goto L_0481;
L_041c:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x2a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x2a] */
    (void)b1_fpu_pop();
    goto L_0481;
L_042b:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x32), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x32] */
    (void)b1_fpu_pop();
    goto L_0481;
L_043a:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x3a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x3a] */
    (void)b1_fpu_pop();
    goto L_0481;
L_0449:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x42), (uint16_t)(ax));
    goto L_0481;
L_0457:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x44), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x44] */
    (void)b1_fpu_pop();
    goto L_0481;
L_0466:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x48), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x48] */
    (void)b1_fpu_pop();
    goto L_0481;
L_0475:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 0x4c), (uint16_t)(ax));
L_0481:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A261:0487 (phys 0xA2A97..0xA2AE4, size=78B, 32 insns)
 * ============================================================================ */
uint16_t b1_a261_0487(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA261U, es = 0xA261U, ss = 0x1130U, cs = 0xA261U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_04cf;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x101U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_04cf;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb36)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)((ax) | (b1_rd16(ds, (uint16_t)(di + 2)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_04cf;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    ax = (uint16_t)(0x1U);
    goto L_04d1;
L_04cf:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_04d1:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A261:04D5 (phys 0xA2AE5..0xA2BD1, size=237B, 42 insns)
 * ============================================================================ */
uint16_t b1_a261_04d5(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA261U, es = 0xA261U, ss = 0x1130U, cs = 0xA261U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = (uint16_t)(0x101U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a261_02e0(); /* A261:02E0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    bx = (uint16_t)(0x511U);
    cx = (uint16_t)(0x3U);
L_0503:;
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(cs, (uint16_t)(bx)));
    if (--cx != 0U) goto L_0503;
    if ((cmp_a) == (cmp_b)) goto L_050f;
    goto L_0595;
L_050f:;
    /* indirect cs jump: word ptr cs:[bx + 6] */
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(bx + si))) + (((uint8_t)(ax & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(bx + si), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(bx + si))) + (ax)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(bx + si), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((ax) | (0x1F00U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) + (0x54DU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0524;
L_051f:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
L_0524:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a261_0487(); /* A261:0487 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0548;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    if ((cmp_a) == (cmp_b)) goto L_059a;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x28)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    goto L_051f;
L_0548:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_051f;
L_054d:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a261_0487(); /* A261:0487 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0577;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    if ((cmp_a) == (cmp_b)) goto L_059a;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x28)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    goto L_054d;
L_0577:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_054d;
L_057c:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a261_0487(); /* A261:0487 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_059a;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_057c;
L_0595:;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0xFFFFU));
L_059a:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x101U);
    if ((cmp_a) != (cmp_b)) goto L_05ad;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    ax = (uint16_t)(0xFFFFU);
    goto L_05bc;
L_05ad:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    es = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x28)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
L_05bc:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A261:05C2 (phys 0xA2BD2..0xA2BDD, size=12B, 9 insns)
 * ============================================================================ */
uint16_t b1_a261_05c2(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA261U, es = 0xA261U, ss = 0x1130U, cs = 0xA261U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0xFFFFU);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A261:05CE (phys 0xA2BDE..0xA2D2E, size=337B, 118 insns)
 * ============================================================================ */
uint16_t b1_a261_05ce(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA261U, es = 0xA261U, ss = 0x1130U, cs = 0xA261U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_05df;
    goto L_06d6;
L_05df:;
    ax = (uint16_t)(0xFFFEU);
    goto L_0719;
L_05e5:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb36)));
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xb3c))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0xb38)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb3a)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a261_07b5(); /* A261:07B5 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb30)));
    ds = b1_rd16(cs, (uint16_t)((0xb30) + 2U));
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_069b;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_069b;
    ax = (uint16_t)(si);
    cmp_a = (uint16_t)((ax) - 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
L_062c:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x1U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_064f;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb36)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)((ax) | (b1_rd16(ds, (uint16_t)(di + 2)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_064f;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_062c;
L_064f:;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb36)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    bx = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    es = b1_rd16(ds, (uint16_t)((di) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx + 0x28)));
    b1_wr16(ds, (uint16_t)(di + 0x28), (uint16_t)(ax));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((bx) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    es = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb36)));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    ds = b1_rd16(es, (uint16_t)((bx) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x28), (uint16_t)(si));
    goto L_06cb;
L_069b:;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb36)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    bx = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb30)));
    es = b1_rd16(cs, (uint16_t)((0xb30) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(bx)));
    b1_wr16(ds, (uint16_t)(di + 0x28), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb30)));
    ds = b1_rd16(cs, (uint16_t)((0xb30) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(si));
L_06cb:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb2c)));
    ds = b1_rd16(cs, (uint16_t)((0xb2c) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) + 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di), (uint16_t)(cmp_a));
    ax = (uint16_t)(si);
    goto L_0719;
L_06d6:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0707;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x101U);
    if ((cmp_a) != (cmp_b)) goto L_06e6;
    goto L_05df;
L_06e6:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb36)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)((ax) | (b1_rd16(ds, (uint16_t)(di + 2)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0701;
    goto L_05df;
L_0701:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    goto L_05e5;
L_0707:;
    ax = b1_a261_071f(); /* A261:071F */
    si = (uint16_t)(ax);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_0716;
    goto L_05e5;
L_0716:;
    ax = (uint16_t)(0xFFFFU);
L_0719:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A261:071F (phys 0xA2D2F..0xA2D61, size=51B, 24 insns)
 * ============================================================================ */
uint16_t b1_a261_071f(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA261U, es = 0xA261U, ss = 0x1130U, cs = 0xA261U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    si = (uint16_t)(0x1U);
L_0727:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x101U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_074b;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb36)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)((ax) | (b1_rd16(ds, (uint16_t)(di + 2)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0748;
    ax = (uint16_t)(si);
    goto L_074e;
L_0748:;
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_0727;
L_074b:;
    ax = (uint16_t)(0xFFFFU);
L_074e:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A261:0752 (phys 0xA2D62..0xA2DC4, size=99B, 39 insns)
 * ============================================================================ */
uint16_t b1_a261_0752(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA261U, es = 0xA261U, ss = 0x1130U, cs = 0xA261U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a261_05ce(); /* A261:05CE */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_0773;
L_076e:;
    ax = (uint16_t)(0xFFFFU);
    goto L_07af;
L_0773:;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = b1_cc53_0000(); /* CC53:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0798;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a261_0842(); /* A261:0842 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_076e;
L_0798:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a261_02e0(); /* A261:02E0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
L_07af:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A261:07B5 (phys 0xA2DC5..0xA2E51, size=141B, 57 insns)
 * ============================================================================ */
uint16_t b1_a261_07b5(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA261U, es = 0xA261U, ss = 0x1130U, cs = 0xA261U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(0x400U));
    b1_wr16(ds, (uint16_t)(di + 0x22), (uint16_t)(0xFFFFU));
    b1_wr16(ds, (uint16_t)(di + 0x24), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x26), (uint16_t)(0x0U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xb3e)))); /* fld qword ptr cs:[0xb3e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0xa), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0xa] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0xe), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0xe] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0xb3e)))); /* fld qword ptr cs:[0xb3e] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x12), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9CAU, 0x0083U, ax, dx); /* ext_fpu_trunc_to_int */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_wr16(ds, (uint16_t)(di + 4), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(0x7U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x2a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x2a] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x32), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x32] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x3a), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x3a] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x44), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x44] */
    (void)b1_fpu_pop();
    b1_wr16(ds, (uint16_t)(di + 0x4c), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    ax = b1_a261_0a5d(); /* A261:0A5D */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A261:0842 (phys 0xA2E52..0xA2F90, size=319B, 107 insns)
 * ============================================================================ */
uint16_t b1_a261_0842(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA261U, es = 0xA261U, ss = 0x1130U, cs = 0xA261U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0853;
    goto L_097b;
L_0853:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x101U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_085d;
    goto L_097b;
L_085d:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb36)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)((ax) | (b1_rd16(ds, (uint16_t)(di + 2)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0878;
    goto L_097b;
L_0878:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    si = (uint16_t)(((uint16_t)(si) << ((0x1U) & 15U)));
    si = (uint16_t)(((uint16_t)(si) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((si) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; si = (uint16_t)(cmp_a);
    es = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb36)));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x22))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_08ac;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    si = (uint16_t)(((uint16_t)(si) << ((0x1U) & 15U)));
    si = (uint16_t)(((uint16_t)(si) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((si) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; si = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x22))));
    ax = b1_call_far(0xF117U, 0x04C8U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_08ac:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((ax) - 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
L_08b3:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x1U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_08d6;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb36)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)((ax) | (b1_rd16(ds, (uint16_t)(di + 2)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_08d6;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_08b3;
L_08d6:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x1U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0912;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb36)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    es = b1_rd16(ds, (uint16_t)((di) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x28)));
    b1_wr16(ds, (uint16_t)(di + 0x28), (uint16_t)(ax));
    goto L_0957;
L_0912:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    si = (uint16_t)(((uint16_t)(si) << ((0x1U) & 15U)));
    si = (uint16_t)(((uint16_t)(si) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((si) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; si = (uint16_t)(cmp_a);
    es = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb36)));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x28)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_0939;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb30)));
    ds = b1_rd16(cs, (uint16_t)((0xb30) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xFFFFU));
    goto L_0957;
L_0939:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb36)));
    si = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    es = b1_rd16(ds, (uint16_t)((di) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb30)));
    ds = b1_rd16(cs, (uint16_t)((0xb30) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x28)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
L_0957:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb36)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb2c)));
    ds = b1_rd16(cs, (uint16_t)((0xb2c) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) - 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di), (uint16_t)(cmp_a));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
L_097b:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A261:0981 (phys 0xA2F91..0xA3010, size=128B, 40 insns)
 * ============================================================================ */
uint16_t b1_a261_0981(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA261U, es = 0xA261U, ss = 0x1130U, cs = 0xA261U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
L_098c:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x101U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_09b2;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb36)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(0x0U));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_098c;
L_09b2:;
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb46)));
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb48)));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb34)));
    ds = b1_rd16(cs, (uint16_t)((0xb34) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x404), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0x406), (uint16_t)(dx));
    ax = (uint16_t)(0x101U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x404))));
    ax = b1_a261_07b5(); /* A261:07B5 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb34)));
    es = b1_rd16(cs, (uint16_t)((0xb34) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x404)));
    ds = b1_rd16(es, (uint16_t)((si + 0x404) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x28), (uint16_t)(0xFFFFU));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb30)));
    ds = b1_rd16(cs, (uint16_t)((0xb30) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x101U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb2c)));
    ds = b1_rd16(cs, (uint16_t)((0xb2c) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A261:0A01 (phys 0xA3011..0xA306C, size=92B, 35 insns)
 * ============================================================================ */
uint16_t b1_a261_0a01(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA261U, es = 0xA261U, ss = 0x1130U, cs = 0xA261U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
L_0a0e:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x101U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0a57;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0xb34)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb36)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(dx));
    cmp_a = (uint16_t)((ax) | (dx)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_0a52;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x22))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0a52;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x22))));
    ax = b1_call_far(0xF117U, 0x05CBU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    ds = b1_rd16(ss, (uint16_t)((bp - 6) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x24), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0x26), (uint16_t)(dx));
L_0a52:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_0a0e;
L_0a57:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A261:0A5D (phys 0xA306D..0xA312B, size=191B, 83 insns)
 * ============================================================================ */
uint16_t b1_a261_0a5d(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA261U, es = 0xA261U, ss = 0x1130U, cs = 0xA261U;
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
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(0xb4a)))); /* fild word ptr cs:[0xb4a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x16] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0xa)))); /* fld dword ptr [di + 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr [bp - 0x16] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((cmp_a) != (cmp_b)) goto L_0a8b;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fld1  */ 0U);
    goto L_0a92;
L_0a8b:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0xa)))); /* fld dword ptr [di + 0xa] */
L_0a92:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr cs:[0xb4c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xe), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xe] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a261_02e0(); /* A261:02E0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((ax) + (0xEU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7FFEU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_cdf5_005e(); /* CDF5:005E */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 6), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 6] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a261_02e0(); /* A261:02E0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((ax) + (0xEU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8002U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_cdf5_005e(); /* CDF5:005E */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xa), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xa] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x9U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a261_02e0(); /* A261:02E0 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A261:0B1C (phys 0xA312C..0xA313B, size=16B, 10 insns)
 * ============================================================================ */
uint16_t b1_a261_0b1c(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA261U, es = 0xA261U, ss = 0x1130U, cs = 0xA261U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xb2c)));
    ds = b1_rd16(cs, (uint16_t)((0xb2c) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A317:0000 (phys 0xA3170..0xA3178, size=9B, 8 insns)
 * ============================================================================ */
uint16_t b1_a317_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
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
 * A317:0009 (phys 0xA3179..0xA3181, size=9B, 8 insns)
 * ============================================================================ */
uint16_t b1_a317_0009(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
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
 * A317:0012 (phys 0xA3182..0xA318A, size=9B, 8 insns)
 * ============================================================================ */
uint16_t b1_a317_0012(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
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
 * A317:001B (phys 0xA318B..0xA31E3, size=89B, 38 insns)
 * ============================================================================ */
uint16_t b1_a317_001b(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
L_0028:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_006c;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_0067;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0067;
    ax = (uint16_t)(0x1U);
    goto L_006e;
L_0067:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_0028;
L_006c:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_006e:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A317:0074 (phys 0xA31E4..0xA3316, size=307B, 88 insns)
 * ============================================================================ */
uint16_t b1_a317_0074(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xEU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1858)));
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x185a)));
    cmp_a = (uint16_t)((ax) + (0x18U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(0x3U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x3U));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1858)));
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x185a)));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x185c)));
    ds = b1_rd16(cs, (uint16_t)((0x185c) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1860)));
    ds = b1_rd16(cs, (uint16_t)((0x1860) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1864)));
    ds = b1_rd16(cs, (uint16_t)((0x1864) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xFFFFU));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1868)));
    ds = b1_rd16(cs, (uint16_t)((0x1868) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0xFFFFU));
    b1_wr16(ds, (uint16_t)(di + 0x36), (uint16_t)(0xFFFFU));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(0x186c)));
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x186e)));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(dx));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
L_00f5:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x4EU);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0110;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xa) + 2U));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0xa))) + (0x4U)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_00f5;
L_0110:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x186c)));
    ds = b1_rd16(cs, (uint16_t)((0x186c) + 2U));
    b1_wr16(ds, (uint16_t)(di + 8), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0xc), (uint16_t)(0x3U));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
L_0124:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_015f;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
L_012f:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_015a;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x1874))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    si = (uint16_t)(ax);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1870)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1872)));
    cmp_a = (uint16_t)((di) + (si)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(0x0U));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    goto L_012f;
L_015a:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_0124;
L_015f:;
    ax = b1_8aad_063d(); /* 8AAD:063D */
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bb96_0314(); /* BB96:0314 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1876)));
    ds = b1_rd16(cs, (uint16_t)((0x1876) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x187a)));
    ds = b1_rd16(cs, (uint16_t)((0x187a) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x187e)));
    ds = b1_rd16(cs, (uint16_t)((0x187e) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1882)));
    ds = b1_rd16(cs, (uint16_t)((0x1882) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A317:01A7 (phys 0xA3317..0xA332D, size=23B, 12 insns)
 * ============================================================================ */
uint16_t b1_a317_01a7(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x185c)));
    ds = b1_rd16(cs, (uint16_t)((0x185c) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 8)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A317:01BE (phys 0xA332E..0xA338E, size=97B, 35 insns)
 * ============================================================================ */
uint16_t b1_a317_01be(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x188a))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1886)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1888)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x188a))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1886)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 2), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 2] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x188a))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1886)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(0x0U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x188a))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1886)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 8), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 8] */
    (void)b1_fpu_pop();
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A317:021F (phys 0xA338F..0xA3420, size=146B, 52 insns)
 * ============================================================================ */
uint16_t b1_a317_021f(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1876)));
    ds = b1_rd16(cs, (uint16_t)((0x1876) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_023d;
    ax = b1_8b51_02ca(); /* 8B51:02CA */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    goto L_0244;
L_023d:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
L_0244:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8006_00d1(); /* 8006:00D1 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0269;
    ax = b1_8006_0533(); /* 8006:0533 */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    goto L_0270;
L_0269:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
L_0270:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x188c)));
    ds = b1_rd16(cs, (uint16_t)((0x188c) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_029f;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1890)));
    ds = b1_rd16(cs, (uint16_t)((0x1890) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x188c)));
    ds = b1_rd16(cs, (uint16_t)((0x188c) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x12) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    goto L_02a6;
L_029f:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x12) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
L_02a6:;
    ax = b1_9e98_0887(); /* 9E98:0887 */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A317:02B1 (phys 0xA3421..0xA3462, size=66B, 23 insns)
 * ============================================================================ */
uint16_t b1_a317_02b1(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = b1_9e98_08d7(); /* 9E98:08D7 */
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_02d9;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1890)));
    ds = b1_rd16(cs, (uint16_t)((0x1890) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x188c)));
    ds = b1_rd16(cs, (uint16_t)((0x188c) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
L_02d9:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_02e4;
    ax = b1_8006_05ac(); /* 8006:05AC */
L_02e4:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_02ef;
    ax = b1_8b51_01bc(); /* 8B51:01BC */
L_02ef:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A317:02F3 (phys 0xA3463..0xA393D, size=1243B, 445 insns)
 * ============================================================================ */
uint16_t b1_a317_02f3(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x7EU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    cmp_a = (uint16_t)((ax) + (0xFFFFU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_032c;
    cmp_a = (uint16_t)((si) | (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0321;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1894)));
    ds = b1_rd16(cs, (uint16_t)((0x1894) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)((ax) - 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_032c;
L_0321:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0344;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x7U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0344;
L_032c:;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xFBU);
L_0338:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_07c8;
L_0344:;
    cmp_a = (uint16_t)((si) | (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_035f;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x7U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_035f;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_bada_0675(); /* BADA:0675 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_07c8;
L_035f:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1e))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1c))));
    ax = b1_call_far(0xF98BU, 0x00E6U, ax, dx); /* ext_str_len */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x37U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0383;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xE4U);
    goto L_0338;
L_0383:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x16);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a317_021f(); /* A317:021F */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1898)));
    ds = b1_rd16(cs, (uint16_t)((0x1898) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x189c)));
    ds = b1_rd16(cs, (uint16_t)((0x189c) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_03cb;
    ax = (uint16_t)(0x1U);
    goto L_03cd;
L_03cb:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_03cd:;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_03d9;
    goto L_0487;
L_03d9:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x18a4))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x18a0)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18a2)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    ax = b1_a317_17b6(); /* A317:17B6 */
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x1874))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1870)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1872)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x7e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1FU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x24);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a006_0000(); /* A006:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0487:;
    ax = b1_call_far(0xF1D1U, 0x0046U, ax, dx);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a317_01be(); /* A317:01BE */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_04b5;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_04b5;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a317_1260(); /* A317:1260 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_04b5:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1e))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1c))));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9be7_010d(); /* 9BE7:010D */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18a6)));
    ds = b1_rd16(cs, (uint16_t)((0x18a6) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_04d9;
    goto L_06bf;
L_04d9:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_04e2;
    goto L_069b;
L_04e2:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x22);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a15f_0000(); /* A15F:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x24);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a15f_00e9(); /* A15F:00E9 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x7e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9be7_010d(); /* 9BE7:010D */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x22);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a15f_00e9(); /* A15F:00E9 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1860)));
    ds = b1_rd16(cs, (uint16_t)((0x1860) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_0553;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_054d;
    ax = (uint16_t)(0x1U);
    goto L_0550;
L_054d:;
    ax = (uint16_t)(0x2U);
L_0550:;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
L_0553:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x9U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1FU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_d035_006b(); /* D035:006B */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_05c6;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_d035_006b(); /* D035:006B */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_05c6:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x20);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x29U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x20);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1858)));
    ds = b1_rd16(cs, (uint16_t)((0x1858) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x40), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x46);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_86ec_0000(); /* 86EC:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x1874))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1870)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1872)));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    b1_wr16(ds, (uint16_t)(di + 0x22), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_064b;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a317_1260(); /* A317:1260 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_064b:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1c))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_067e;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9e98_0186(); /* 9E98:0186 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_067e:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x18a4))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x18a0)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18a2)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    ax = b1_a317_180e(); /* A317:180E */
L_069b:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1898)));
    ds = b1_rd16(cs, (uint16_t)((0x1898) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x189c)));
    ds = b1_rd16(cs, (uint16_t)((0x189c) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    ax = b1_8b27_002b(); /* 8B27:002B */
    ax = b1_8b27_00e9(); /* 8B27:00E9 */
    ax = b1_call_far(0xF1D1U, 0x006CU, ax, dx);
    goto L_07b7;
L_06bf:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x1874))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1870)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1872)));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    b1_wr16(ds, (uint16_t)(di + 0x22), (uint16_t)(ax));
    cmp_a = (uint16_t)((si) | (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0706;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_070f;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0701;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_070c;
L_0701:;
    ax = (uint16_t)(0x1U);
    goto L_070c;
L_0706:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 6)));
L_070c:;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
L_070f:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a317_0803(); /* A317:0803 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_075d;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x1874))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1870)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1872)));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    if ((cmp_a) == (cmp_b)) goto L_0758;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x40), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    b1_wr16(ss, (uint16_t)(bp - 0x3e), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x46);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8aad_043c(); /* 8AAD:043C */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0758:;
    ax = b1_a317_180e(); /* A317:180E */
L_075d:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1c))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_0790;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9e98_0186(); /* 9E98:0186 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0790:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1898)));
    ds = b1_rd16(cs, (uint16_t)((0x1898) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x189c)));
    ds = b1_rd16(cs, (uint16_t)((0x189c) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    ax = b1_8b27_002b(); /* 8B27:002B */
    ax = b1_8b27_00e9(); /* 8B27:00E9 */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_8b51_0085(); /* 8B51:0085 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_07b7:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16))));
    ax = b1_a317_02b1(); /* A317:02B1 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_07c8:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A317:07CE (phys 0xA393E..0xA3957, size=26B, 14 insns)
 * ============================================================================ */
uint16_t b1_a317_07ce(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a317_02f3(); /* A317:02F3 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A317:07E8 (phys 0xA3958..0xA3972, size=27B, 14 insns)
 * ============================================================================ */
uint16_t b1_a317_07e8(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a317_02f3(); /* A317:02F3 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A317:0803 (phys 0xA3973..0xA3D7C, size=1034B, 375 insns)
 * ============================================================================ */
uint16_t b1_a317_0803(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x46U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x1874))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x1870)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1872)));
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x1e), (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_adda_14aa(); /* ADDA:14AA */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_adda_18b1(); /* ADDA:18B1 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x20)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x20) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x0U));
L_0846:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0861;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 0x20)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e)));
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(0x0U));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 6))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(cmp_a));
    goto L_0846;
L_0861:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x16);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a006_0000(); /* A006:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x1400U);
    if ((cmp_a) != (cmp_b)) goto L_08af;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a006_0000(); /* A006:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_08af;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x1000U));
L_08af:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x20)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x20) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_wr16(ds, (uint16_t)(di + 0x28), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 0x4c), (uint16_t)(0x0U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x50), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x50] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x54), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x54] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fld1  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di + 0x58), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di + 0x58] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16)));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_08e4;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_08e1;
    goto L_0aa8;
L_08e1:;
    goto L_0bb1;
L_08e4:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x20)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x20) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x30), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x26), (uint16_t)(0x0U));
    b1_wr16(ds, (uint16_t)(di + 0x2c), (uint16_t)(0x0U));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1c))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_0917;
    b1_wr16(ds, (uint16_t)(di + 0x2a), (uint16_t)(0x1U));
    goto L_091f;
L_0917:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x20)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x20) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x2a), (uint16_t)(0x0U));
L_091f:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_d035_006b(); /* D035:006B */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x29U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_098f;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18aa)));
    ds = b1_rd16(cs, (uint16_t)((0x18aa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x1a)))); /* fld qword ptr [di + 0x1a] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b251_062c(); /* B251:062C */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x20)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x20) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di + 0x42), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di + 0x42] */
    (void)b1_fpu_pop();
L_098f:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1864)));
    ds = b1_rd16(cs, (uint16_t)((0x1864) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_01d3(); /* A6B6:01D3 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cfc9_02e7(); /* CFC9:02E7 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_a317_001b(); /* A317:001B */
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_09ee;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x187a)));
    ds = b1_rd16(cs, (uint16_t)((0x187a) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1860)));
    ds = b1_rd16(cs, (uint16_t)((0x1860) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_09ee;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x10U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1910U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF004U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_09ee:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0a65;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a317_1260(); /* A317:1260 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a317_175b(); /* A317:175B */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0a70;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1860)));
    ds = b1_rd16(cs, (uint16_t)((0x1860) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0a70;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x42);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8aad_022e(); /* 8AAD:022E */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    if ((cmp_a) == (cmp_b)) goto L_0a70;
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x1874))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1870)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1872)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0a70;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a9ff_00de(); /* A9FF:00DE */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0a70;
L_0a65:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a317_15c2(); /* A317:15C2 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0a70:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1860)));
    ds = b1_rd16(cs, (uint16_t)((0x1860) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) == (cmp_b)) goto L_0a7f;
    goto L_0bb1;
L_0a7f:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0a8c;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x1U));
    goto L_0a91;
L_0a8c:;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x2U));
L_0a91:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x9U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0bb1;
L_0aa8:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_d035_006b(); /* D035:006B */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_d035_006b(); /* D035:006B */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x29U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1860)));
    ds = b1_rd16(cs, (uint16_t)((0x1860) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_0b06;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x42);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0x8AADU, 0x0000U, ax, dx); /* display_panel_reconfigure */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0b06:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x20)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x20) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0x30), (uint16_t)(0x1U));
    b1_wr16(ds, (uint16_t)(di + 0x2a), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x10U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0b53;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) == (cmp_b)) goto L_0b53;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0b53;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_0b71;
L_0b53:;
    ax = b1_a317_16a1(); /* A317:16A1 */
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x10U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_01d3(); /* A6B6:01D3 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0b71:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_01d3(); /* A6B6:01D3 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0bb1;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a317_1260(); /* A317:1260 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0bb1:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1858)));
    ds = b1_rd16(cs, (uint16_t)((0x1858) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x3c), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x42);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_86ec_0000(); /* 86EC:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_call_far(0xF1D1U, 0x006CU, ax, dx);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a317_1044(); /* A317:1044 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0be8;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a317_0dd9(); /* A317:0DD9 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0be8:;
    ax = b1_83aa_0211(); /* 83AA:0211 */
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x23U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bc66_0111(); /* BC66:0111 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A317:0C0D (phys 0xA3D7D..0xA3F48, size=460B, 178 insns)
 * ============================================================================ */
uint16_t b1_a317_0c0d(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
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
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    cmp_a = (uint16_t)((ax) + (0xFFFFU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0c2d;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x7U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0c45;
L_0c2d:;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xFBU);
L_0c39:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0dd3;
L_0c45:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x19U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0c81;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) == (cmp_b)) goto L_0c81;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) == (cmp_b)) goto L_0c73;
    goto L_0dd3;
L_0c73:;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x128U);
    goto L_0c39;
L_0c81:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_0cb7;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) == (cmp_b)) goto L_0ca9;
    goto L_0dd3;
L_0ca9:;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF0U);
    goto L_0c39;
L_0cb7:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) == (cmp_b)) goto L_0cc5;
    goto L_0d8c;
L_0cc5:;
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0cf3;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x10DU);
    goto L_0c39;
L_0cf3:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x18ae))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x18aa)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18ac)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x800U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0d31;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x127U);
    goto L_0c39;
L_0d31:;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a317_175b(); /* A317:175B */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0d45;
    goto L_0c73;
L_0d45:;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x0U));
L_0d4f:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0d71;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    cmp_a = (uint16_t)((ax) + (0x8U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a927_0489(); /* A927:0489 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 6))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(cmp_a));
    goto L_0d4f;
L_0d71:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((ax) + (0x8U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0db5;
L_0d8c:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a317_15c2(); /* A317:15C2 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((ax) + (0x8U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_83aa_0211(); /* 83AA:0211 */
L_0db5:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x1874))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1870)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1872)));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si + 8)));
    b1_wr16(ds, (uint16_t)(di + 0x30), (uint16_t)(ax));
L_0dd3:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A317:0DD9 (phys 0xA3F49..0xA41B3, size=619B, 210 insns)
 * ============================================================================ */
uint16_t b1_a317_0dd9(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x18a4))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x18a0)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18a2)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x18a4))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x18a0)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18a2)));
    bx = (uint16_t)(ax);
    cx = (uint16_t)(dx);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cx));
    ax = (uint16_t)(bx);
    cmp_a = (uint16_t)((ax) + (0x2U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x18a4))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x18a0)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18a2)));
    bx = (uint16_t)(ax);
    cx = (uint16_t)(dx);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cx));
    ax = (uint16_t)(bx);
    cmp_a = (uint16_t)((ax) + (0x4U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x18a4))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x18a0)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18a2)));
    bx = (uint16_t)(ax);
    cx = (uint16_t)(dx);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cx));
    ax = (uint16_t)(bx);
    cmp_a = (uint16_t)((ax) + (0x8U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x18a4))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x18a0)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18a2)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0ef1;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x18a4))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x18a0)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18a2)));
    bx = (uint16_t)(ax);
    cx = (uint16_t)(dx);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cx));
    ax = (uint16_t)(bx);
    cmp_a = (uint16_t)((ax) + (0xCU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x16U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x18a4))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x18a0)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18a2)));
    bx = (uint16_t)(ax);
    cx = (uint16_t)(dx);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cx));
    ax = (uint16_t)(bx);
    cmp_a = (uint16_t)((ax) + (0x10U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x17U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0ef1:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x18a4))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x18a0)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18a2)));
    bx = (uint16_t)(ax);
    cx = (uint16_t)(dx);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cx));
    ax = (uint16_t)(bx);
    cmp_a = (uint16_t)((ax) + (0x14U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x18a4))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cmp_a = (uint16_t)((ax) + (b1_rd16(cs, (uint16_t)(0x18a0)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18a2)));
    cmp_a = (uint16_t)((ax) + (0x16U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0f48:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    cmp_a = (uint16_t)(b1_rd8(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0f55;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    goto L_0f48;
L_0f55:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x18a4))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x18a0)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18a2)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0fae;
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x192AU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_call_far(0xF98BU, 0x00C1U, ax, dx); /* ext_str_ncopy */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) + (0x4U)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0fa1:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    cmp_a = (uint16_t)(b1_rd8(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0fae;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    goto L_0fa1;
L_0fae:;
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x192FU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_call_far(0xF98BU, 0x00C1U, ax, dx); /* ext_str_ncopy */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) + (0x4U)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_1038;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_1000;
    case 1U: goto L_101d;
    case 2U: goto L_101d;
    case 3U: goto L_101d;
    case 4U: goto L_101d;
    case 5U: goto L_101d;
    case 6U: goto L_101d;
    case 7U: goto L_101d;
    case 8U: goto L_101d;
    default: break;
    }
L_1000:;
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1934U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_call_far(0xF98BU, 0x00C1U, ax, dx); /* ext_str_ncopy */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) + (0x4U)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    goto L_1038;
L_101d:;
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1939U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_call_far(0xF98BU, 0x00C1U, ax, dx); /* ext_str_ncopy */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) + (0x3U)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
L_1038:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(0x0U));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A317:1044 (phys 0xA41B4..0xA4205, size=82B, 37 insns)
 * ============================================================================ */
uint16_t b1_a317_1044(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
L_1051:;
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
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_108d;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_1051;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_1090;
L_108d:;
    ax = (uint16_t)(0x1U);
L_1090:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A317:1096 (phys 0xA4206..0xA4239, size=52B, 21 insns)
 * ============================================================================ */
uint16_t b1_a317_1096(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
L_10a1:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_10c4;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x18a4))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x18a0)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18a2)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_10a1;
L_10c4:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A317:10CA (phys 0xA423A..0xA4329, size=240B, 91 insns)
 * ============================================================================ */
uint16_t b1_a317_10ca(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    cmp_a = (uint16_t)((ax) + (0xFFFFU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_10e7;
    goto L_11b4;
L_10e7:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0xFFFEU);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_10f3;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x7U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_110b;
L_10f3:;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xFBU);
L_10ff:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_11b4;
L_110b:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0xFFFEU);
    if ((cmp_a) == (cmp_b)) goto L_113e;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_1143;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x10DU);
    goto L_10ff;
L_113e:;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0xFFFFU));
L_1143:;
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1876)));
    ds = b1_rd16(cs, (uint16_t)((0x1876) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_115c;
    ax = b1_8b51_02ca(); /* 8B51:02CA */
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x1U));
L_115c:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_01d3(); /* A6B6:01D3 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1858)));
    es = b1_rd16(cs, (uint16_t)((0x1858) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di + 6), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    ax = b1_86ec_0000(); /* 86EC:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_1195;
    ax = b1_8b51_01bc(); /* 8B51:01BC */
L_1195:;
    ax = b1_83aa_0211(); /* 83AA:0211 */
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x23U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bc66_0111(); /* BC66:0111 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_11b4:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A317:11BA (phys 0xA432A..0xA436F, size=70B, 34 insns)
 * ============================================================================ */
uint16_t b1_a317_11ba(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bb96_0a00(); /* BB96:0A00 */
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_11e5;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bb96_0314(); /* BB96:0314 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_11fa;
L_11e5:;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x22CU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_11fa:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A317:1200 (phys 0xA4370..0xA4394, size=37B, 20 insns)
 * ============================================================================ */
uint16_t b1_a317_1200(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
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
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bb96_0314(); /* BB96:0314 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A317:1225 (phys 0xA4395..0xA43CF, size=59B, 28 insns)
 * ============================================================================ */
uint16_t b1_a317_1225(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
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
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 6))));
    ax = b1_aa85_0036(); /* AA85:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((ax) + (0x8U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_aad3_007f(); /* AAD3:007F */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A317:1260 (phys 0xA43D0..0xA4731, size=866B, 318 insns)
 * ============================================================================ */
uint16_t b1_a317_1260(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xBAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(0xFFFFU));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x26);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x26))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_128b;
    goto L_15bc;
L_128b:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x26))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x26), (uint16_t)(cmp_a));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0xFFFFU));
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(0xFFFFU));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x2a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x2a))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_12b5;
    goto L_1356;
L_12b5:;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
L_12ba:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_12d3;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (bp)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ds, (uint16_t)(di - 0x24), (uint16_t)(0xFFFFU));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_12ba;
L_12d3:;
    b1_wr16(ss, (uint16_t)(bp - 0x2c), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xb2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_12f1:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xb2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_9be7_032a(); /* 9BE7:032A */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_1356;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x2a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x2a))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_12f1;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x28);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x28))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_12f1;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x12))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(cmp_a));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (bp)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_wr16(ds, (uint16_t)(di - 0x24), (uint16_t)(ax));
    goto L_12f1;
L_1356:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_135f;
    goto L_1502;
L_135f:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x26))));
    ax = b1_a55e_0be9(); /* A55E:0BE9 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18aa)));
    ds = b1_rd16(cs, (uint16_t)((0x18aa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 2)))); /* fld qword ptr [di + 2] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x34), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x34] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x12)))); /* fld qword ptr [di + 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x44), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x44] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x1a)))); /* fld qword ptr [di + 0x1a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x3c), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x3c] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18b0)));
    ds = b1_rd16(cs, (uint16_t)((0x18b0) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_13df;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_13ab;
    case 1U: goto L_13bb;
    case 2U: goto L_13c3;
    default: break;
    }
L_13ab:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x18b4)))); /* fld qword ptr cs:[0x18b4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x34] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x3c] */
    goto L_13db;
L_13bb:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x18bc)))); /* fld qword ptr cs:[0x18bc] */
    goto L_13c9;
L_13c3:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x18c4)))); /* fld qword ptr cs:[0x18c4] */
L_13c9:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [bp - 0x34] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0xba), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0xba] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x3c)))); /* fld qword ptr [bp - 0x3c] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub qword ptr [bp - 0xba] */
L_13db:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x4c), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x4c] */
    (void)b1_fpu_pop();
L_13df:;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
L_13e4:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_1405;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x18cc)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18ce)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_1405;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 4))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cmp_a));
    goto L_13e4;
L_1405:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_1417;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x34)))); /* fld qword ptr [bp - 0x34] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr cs:[0x18d0] */
    goto L_1420;
L_1417:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18aa)));
    ds = b1_rd16(cs, (uint16_t)((0x18aa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x24)))); /* fld qword ptr [di + 0x24] */
L_1420:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x54), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x54] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x54)))); /* fld qword ptr [bp - 0x54] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0444(); /* CF28:0444 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x54), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x54] */
    (void)b1_fpu_pop();
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))); cmp_b = (uint16_t)(0xFFFFU);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_1447;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    goto L_144c;
L_1447:;
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x0U));
L_144c:;
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(0x0U));
L_1451:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_145c;
    goto L_15bc;
L_145c:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))); cmp_b = (uint16_t)(0xFFFFU);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_14a6;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (bp)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di - 0x24)));
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x1874))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    si = (uint16_t)(ax);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x26)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1870)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1872)));
    cmp_a = (uint16_t)((di) + (si)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x10))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_14a6;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x26)));
    cmp_a = (uint16_t)((ax) + (0x8U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    ax = b1_a927_0489(); /* A927:0489 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_14a6:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x26)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x18cc)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18ce)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x2c), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x2c))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_14fc;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x26)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x18cc)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x4c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x26))));
    ax = b1_a55e_0be9(); /* A55E:0BE9 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x72), (uint16_t)(0xCU));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 0x54)))); /* fld qword ptr [bp - 0x54] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x66), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x66] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x76);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b2c6_015e(); /* B2C6:015E */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_14fc:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x10))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(cmp_a));
    goto L_1451;
L_1502:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x1874))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1870)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1872)));
    b1_wr16(ds, (uint16_t)(di + 0x20), (uint16_t)(0xFFFFU));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))); cmp_b = (uint16_t)(0xFFFFU);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_1586;
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(0x0U));
L_1526:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_1586;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (bp)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di - 0x24)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x1874))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    si = (uint16_t)(ax);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x26)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x1870)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1872)));
    cmp_a = (uint16_t)((di) + (si)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di + 0x10), (uint16_t)(0x0U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x26)));
    cmp_a = (uint16_t)((ax) + (0x14U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (bp)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di - 0x24))));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x10))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(cmp_a));
    goto L_1526;
L_1586:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x26)));
    cmp_a = (uint16_t)((ax) + (0x3U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_01d3(); /* A6B6:01D3 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x26))));
    ax = b1_a55e_0be9(); /* A55E:0BE9 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x26))));
    ax = b1_a55e_1446(); /* A55E:1446 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_15bc:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A317:15C2 (phys 0xA4732..0xA4810, size=223B, 94 insns)
 * ============================================================================ */
uint16_t b1_a317_15c2(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x7CU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_15e7;
    goto L_169b;
L_15e7:;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x1U));
    b1_wr16(ss, (uint16_t)(bp - 0x7c), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x78);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
L_1601:;
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_1604:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x7c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x78);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_9be7_032a(); /* 9BE7:032A */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x7a), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_169b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x7a))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_1640;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_1604;
L_1640:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x7a))));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_1604;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x7a))));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + (0x7U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a927_0489(); /* A927:0489 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_01d3(); /* A6B6:01D3 */
    goto L_1601;
L_169b:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A317:16A1 (phys 0xA4811..0xA4861, size=81B, 41 insns)
 * ============================================================================ */
uint16_t b1_a317_16a1(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1920U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF004U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x16U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x18FAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF004U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x16U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x18E4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF004U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A317:16F2 (phys 0xA4862..0xA48CA, size=105B, 52 insns)
 * ============================================================================ */
uint16_t b1_a317_16f2(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1920U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF004U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x10U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x1910U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF004U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x16U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x18FAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF004U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x16U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x18E4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF004U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A317:175B (phys 0xA48CB..0xA4925, size=91B, 39 insns)
 * ============================================================================ */
uint16_t b1_a317_175b(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
L_1768:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_17ae;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_17a9;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    if ((cmp_a) != (cmp_b)) goto L_17a9;
    ax = (uint16_t)(0x1U);
    goto L_17b0;
L_17a9:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_1768;
L_17ae:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_17b0:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A317:17B6 (phys 0xA4926..0xA497D, size=88B, 33 insns)
 * ============================================================================ */
uint16_t b1_a317_17b6(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1864)));
    es = b1_rd16(cs, (uint16_t)((0x1864) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18d8)));
    ds = b1_rd16(cs, (uint16_t)((0x18d8) + 2U));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x18de))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x18dc))));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_a55e_096b(); /* A55E:096B */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18aa)));
    ds = b1_rd16(cs, (uint16_t)((0x18aa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x24)))); /* fld qword ptr [di + 0x24] */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18e0)));
    ds = b1_rd16(cs, (uint16_t)((0x18e0) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0444(); /* CF28:0444 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18e0)));
    ds = b1_rd16(cs, (uint16_t)((0x18e0) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [di] */
    (void)b1_fpu_pop();
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * A317:180E (phys 0xA497E..0xA49C6, size=73B, 29 insns)
 * ============================================================================ */
uint16_t b1_a317_180e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xA317U, es = 0xA317U, ss = 0x1130U, cs = 0xA317U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x22U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x18de))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(cs, (uint16_t)(0x18dc))));
    ax = (uint16_t)(0x13U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18d8)));
    ds = b1_rd16(cs, (uint16_t)((0x18d8) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_a55e_0be9(); /* A55E:0BE9 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x1e), (uint16_t)(0xCU));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x18e0)));
    ds = b1_rd16(cs, (uint16_t)((0x18e0) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x12] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x22);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_b2c6_015e(); /* B2C6:015E */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}
