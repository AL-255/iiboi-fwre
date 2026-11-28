/**
 * @file cal_dsp_boxcar.c
 * @brief Tektronix 11801 Executive Processor — Bank 1: Calibration Manager (C99A), Sliding-Window Boxcar Accumulators (CDF5) & DSP Helpers (CD00..CF27).
 *
 * Physical ROM Region : 0xC99A0 .. 0xCF256 (90 functions)
 * Architecture        : Intel 80286 Real Mode + Intel 80287 FPU
 * Compiler            : Intel iC-86 (large memory model)
 */

#include "bank1_internal.h"
/* ============================================================================
 * C99A:0000 (phys 0xC99A0..0xC9A61, size=194B, 73 insns)
 * ============================================================================ */
uint16_t b1_c99a_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xC99AU, es = 0xC99AU, ss = 0x1130U, cs = 0xC99AU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa5e)));
    ds = b1_rd16(cs, (uint16_t)((0xa5e) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_002c;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_001b;
    goto L_00bc;
L_001b:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_c99a_00c2(); /* C99A:00C2 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_00bc;
L_002c:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1c)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1e)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
L_0041:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xe)));
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_00bc;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a261_0000(); /* A261:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_00b7;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    cmp_a = (uint16_t)((ax) + (0x10U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a261_0000(); /* A261:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    cmp_a = (uint16_t)((ax) + (0xEU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a261_0000(); /* A261:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    ax = b1_call_far(0xEEB5U, 0x01B1U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_call_far(0xECF2U, 0x00AEU, ax, dx);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_00bc;
L_00b7:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_0041;
L_00bc:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * C99A:00C2 (phys 0xC9A62..0xC9BB1, size=336B, 127 insns)
 * ============================================================================ */
uint16_t b1_c99a_00c2(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xC99AU, es = 0xC99AU, ss = 0x1130U, cs = 0xC99AU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0xEU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_c99a_081d(); /* C99A:081D */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_00e0;
    goto L_020c;
L_00e0:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1c)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1e)));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(dx));
L_00f5:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xe)));
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_016e;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_016e;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0169;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    cmp_a = (uint16_t)((ax) + (0x10U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a006_0000(); /* A006:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_call_far(0xE93EU, 0x018DU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xa) + 2U));
    b1_wr16(ds, (uint16_t)(di + 0xe), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_wr16(ds, (uint16_t)(di + 0xa), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    ax = b1_call_far(0xEEB5U, 0x01B1U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_call_far(0xECF2U, 0x00AEU, ax, dx);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0169;
    goto L_01fe;
L_0169:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_00f5;
L_016e:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_bb96_0000(); /* BB96:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_01a5;
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(0x54U));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_01a5:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_01db;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xe)));
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_01db;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    ax = b1_c99a_0212(); /* C99A:0212 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_01db;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_c99a_0212(); /* C99A:0212 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_01db:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_01fe;
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(0x53U));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_01fe:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_c99a_08b2(); /* C99A:08B2 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_020c:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * C99A:0212 (phys 0xC9BB2..0xCA135, size=1412B, 538 insns)
 * ============================================================================ */
uint16_t b1_c99a_0212(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xC99AU, es = 0xC99AU, ss = 0x1130U, cs = 0xC99AU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x198U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
    cmp_a = (uint16_t)((di) - (di)); cmp_b = 0U; di = (uint16_t)(cmp_a);
L_0225:;
    cmp_a = (uint16_t)(di); cmp_b = (uint16_t)(0xEU);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0255;
    ax = (uint16_t)(di);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa62))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    bx = (uint16_t)(ax);
    cmp_a = (uint16_t)((bx) + (bp)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ds, (uint16_t)(bx - 0x194), (uint16_t)(0xFFFFU));
    ax = (uint16_t)(di);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa62))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cx = (uint16_t)(ax);
    bx = (uint16_t)(bp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    cmp_a = (uint16_t)((bx) + (cx)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(bx - 0x192), (uint16_t)(0xFFFFU));
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    goto L_0225;
L_0255:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8U);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_0267;
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(0x8U));
    goto L_0270;
L_0267:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + 0xc)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
L_0270:;
    cmp_a = (uint16_t)((si) | (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_028a;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a15f_0000(); /* A15F:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_028f;
L_028a:;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(0x1U));
L_028f:;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
L_0294:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + 0xe)));
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_02a2;
    goto L_0426;
L_02a2:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_02b0;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0xEU);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_02b0;
    goto L_0426;
L_02b0:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xec);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_bada_0145(); /* BADA:0145 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_02cc;
    goto L_0420;
L_02cc:;
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0xbb))) & 0xFFU));
    /* cwde  */
    cx = (uint16_t)(ax);
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(cx);
    if ((cmp_a) == (cmp_b)) goto L_02da;
    goto L_0420;
L_02da:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xec);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_c99a_0796(); /* C99A:0796 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa68))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    bx = (uint16_t)(ax);
    cmp_a = (uint16_t)((bx) + (b1_rd16(cs, (uint16_t)(0xa64)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa66)));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(bx))) & (0x100U)); cmp_b = 0U;
    if ((cmp_a) != (cmp_b)) goto L_0305;
    goto L_0420;
L_0305:;
    cmp_a = (uint16_t)((si) | (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_030c;
    goto L_03e2;
L_030c:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0xe9))) & 0xFFU));
    /* cwde  */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa62))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cx = (uint16_t)(ax);
    ax = (uint16_t)(bp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    cmp_a = (uint16_t)((ax) + (cx)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x198), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x196), (uint16_t)(dx));
    ax = (uint16_t)(0xFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = b1_cc53_0000(); /* CC53:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x198)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x198) + 2U));
    b1_wr16(ds, (uint16_t)(bx - 0x192), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0361;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_035e;
    goto L_0778;
L_035e:;
    goto L_0426;
L_0361:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa62))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    bx = (uint16_t)(ax);
    cmp_a = (uint16_t)((bx) + (bp)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    b1_wr16(ds, (uint16_t)(bx - 0x194), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa62))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cx = (uint16_t)(ax);
    ax = (uint16_t)(bp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    cmp_a = (uint16_t)((ax) + (cx)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x198), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x196), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa62))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cx = (uint16_t)(ax);
    bx = (uint16_t)(bp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    cmp_a = (uint16_t)((bx) + (cx)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(bx - 0x192))));
    ax = b1_call_far(0xF117U, 0x05CBU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x198)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x198) + 2U));
    b1_wr16(ds, (uint16_t)(bx - 0x18c), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(bx - 0x18a), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa62))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cx = (uint16_t)(ax);
    bx = (uint16_t)(bp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    cmp_a = (uint16_t)((bx) + (cx)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(bx - 0x190), (uint16_t)(0x1U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa62))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cx = (uint16_t)(ax);
    bx = (uint16_t)(bp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    cmp_a = (uint16_t)((bx) + (cx)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(bx - 0x18e), (uint16_t)(0x1U));
L_03e2:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0405;
    b1_wr16(ss, (uint16_t)(bp - 0x2a), (uint16_t)(0x2U));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x2a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0405:;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0xe9))) & 0xFFU));
    /* cwde  */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_cb88_01d2(); /* CB88:01D2 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
L_0420:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 6))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(cmp_a));
    goto L_0294;
L_0426:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_048e;
    b1_wr16(ss, (uint16_t)(bp - 0x28), (uint16_t)(0x5U));
    b1_wr16(ss, (uint16_t)(bp - 0x26), (uint16_t)(0xCU));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x10U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x28);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x26), (uint16_t)(0xDU));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x10U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x28);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x2e), (uint16_t)(0x3U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 0x2c), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x2e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_048e:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_04a3;
    cmp_a = (uint16_t)((si) | (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_04a8;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    cmp_a = (uint16_t)((ax) - 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + 0xe)));
    if ((cmp_a) != (cmp_b)) goto L_04a8;
L_04a3:;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x1U));
L_04a8:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + 0x1c)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + 0x1e)));
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)(dx));
L_04b7:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x0U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_04c0;
    goto L_075d;
L_04c0:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x36);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    bx = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa6a)));
    ds = b1_rd16(cs, (uint16_t)((0xa6a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(bx))));
    ax = b1_call_far(0xF2EBU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0504;
    ax = b1_call_far(0xECF2U, 0x00AEU, ax, dx);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_04fd;
L_04e9:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x194);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_c99a_0999(); /* C99A:0999 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    goto L_0790;
L_04fd:;
    ax = b1_call_far(0xEFEBU, 0x060DU, ax, dx); /* ext_vrtx_sleep_80ms */
    goto L_04c0;
L_0504:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x34)));
    cmp_a = (uint16_t)((ax) + (0xFFFCU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    cmp_a = (uint16_t)((si) | (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0547;
    cmp_a = (uint16_t)((di) - (di)); cmp_b = 0U; di = (uint16_t)(cmp_a);
L_0513:;
    cmp_a = (uint16_t)(di); cmp_b = (uint16_t)(0xEU);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0531;
    ax = (uint16_t)(di);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa62))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    bx = (uint16_t)(ax);
    cmp_a = (uint16_t)((bx) + (bp)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(bx - 0x194)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    if ((cmp_a) == (cmp_b)) goto L_0531;
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    goto L_0513;
L_0531:;
    cmp_a = (uint16_t)(di); cmp_b = (uint16_t)(0xEU);
    if ((cmp_a) != (cmp_b)) goto L_0547;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x194);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_c99a_0999(); /* C99A:0999 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_078d;
L_0547:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xec);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))));
    ax = b1_bada_0145(); /* BADA:0145 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ss, (uint16_t)(bp - 0xe9))) & 0xFFU));
    /* cwde  */
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x32))); cmp_b = (uint16_t)(0xCU);
    if ((cmp_a) != (cmp_b)) goto L_0589;
    bx = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa6e)));
    ds = b1_rd16(cs, (uint16_t)((0xa6e) + 2U));
L_057c:;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(bx)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + 2)));
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(dx));
    goto L_059b;
L_0589:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x32))); cmp_b = (uint16_t)(0xDU);
    if ((cmp_a) != (cmp_b)) goto L_0596;
    bx = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa72)));
    ds = b1_rd16(cs, (uint16_t)((0xa72) + 2U));
    goto L_057c;
L_0596:;
    ax = b1_call_far(0xFFFFU, 0x0005U, ax, dx); /* ext_fatal_panic_vector */
L_059b:;
    cmp_a = (uint16_t)((si) | (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_05a2;
    goto L_063f;
L_05a2:;
    ax = (uint16_t)(di);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa62))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cx = (uint16_t)(ax);
    bx = (uint16_t)(bp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    cmp_a = (uint16_t)((bx) + (cx)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(bx - 0x190)));
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_05bf;
    ax = (uint16_t)(0x1U);
    goto L_05c1;
L_05bf:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_05c1:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(di);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa62))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cx = (uint16_t)(ax);
    bx = (uint16_t)(bp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    cmp_a = (uint16_t)((bx) + (cx)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(bx - 0x18e))));
    ax = (uint16_t)(di);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa62))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cx = (uint16_t)(ax);
    bx = (uint16_t)(bp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    cmp_a = (uint16_t)((bx) + (cx)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(bx - 0x190))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14))));
    ax = (uint16_t)(di);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa62))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cx = (uint16_t)(ax);
    bx = (uint16_t)(bp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    cmp_a = (uint16_t)((bx) + (cx)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(bx - 0x18a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(bx - 0x18c))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))));
    ax = b1_cd8f_0197(); /* CD8F:0197 */
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(di);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa62))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cx = (uint16_t)(ax);
    bx = (uint16_t)(bp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    cmp_a = (uint16_t)((bx) + (cx)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(bx - 0x190)));
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(ax));
    ax = (uint16_t)(di);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa62))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cx = (uint16_t)(ax);
    bx = (uint16_t)(bp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    cmp_a = (uint16_t)((bx) + (cx)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(bx - 0x18c)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(bx - 0x18a)));
    goto L_064a;
L_063f:;
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(0x1U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
L_064a:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x18) + 2U));
    b1_wr16(ds, (uint16_t)(bx + 0x10), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(bx + 0x12), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_06cf;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    b1_wr16(ds, (uint16_t)(bx + 0xa), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    b1_wr16(ds, (uint16_t)(bx + 0xe), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bx));
    ax = b1_call_far(0xEEB5U, 0x01B1U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_call_far(0xECF2U, 0x00AEU, ax, dx);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0680;
    goto L_04e9;
L_0680:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((si) | (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_068a;
    goto L_073c;
L_068a:;
    ax = (uint16_t)(di);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa62))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cx = (uint16_t)(ax);
    bx = (uint16_t)(bp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    cmp_a = (uint16_t)((bx) + (cx)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(bx - 0x192))));
    ax = b1_call_far(0xF117U, 0x04C8U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(di);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa62))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cx = (uint16_t)(ax);
    bx = (uint16_t)(bp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    cmp_a = (uint16_t)((bx) + (cx)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(bx - 0x192), (uint16_t)(0xFFFFU));
    ax = (uint16_t)(di);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa62))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    bx = (uint16_t)(ax);
    cmp_a = (uint16_t)((bx) + (bp)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ds, (uint16_t)(bx - 0x194), (uint16_t)(0xFFFFU));
    goto L_073c;
L_06cf:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_073c;
    ax = (uint16_t)(di);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa62))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cx = (uint16_t)(ax);
    bx = (uint16_t)(bp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    cmp_a = (uint16_t)((bx) + (cx)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(bx - 0x190))) + 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(bx - 0x190), (uint16_t)(cmp_a));
    ax = (uint16_t)(di);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa62))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cx = (uint16_t)(ax);
    bx = (uint16_t)(bp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    cmp_a = (uint16_t)((bx) + (cx)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(bx - 0x18e)));
    b1_wr16(ss, (uint16_t)(bp - 0x198), (uint16_t)(ax));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x198)));
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(bx + 0xa86)));
    b1_wr16(ss, (uint16_t)(bp - 0x196), (uint16_t)(ax));
    ax = (uint16_t)(di);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa62))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cx = (uint16_t)(ax);
    bx = (uint16_t)(bp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    cmp_a = (uint16_t)((bx) + (cx)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(bx - 0x190)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x196)));
    if ((cmp_a) != (cmp_b)) goto L_073c;
    ax = (uint16_t)(di);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa62))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cx = (uint16_t)(ax);
    bx = (uint16_t)(bp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    cmp_a = (uint16_t)((bx) + (cx)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(bx - 0x18e))) + 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(bx - 0x18e), (uint16_t)(cmp_a));
L_073c:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x32)));
    b1_wr16(ss, (uint16_t)(bp - 0x26), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x10U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x28);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_04b7;
L_075d:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0766;
    goto L_028f;
L_0766:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x194);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_c99a_0999(); /* C99A:0999 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_0790;
L_0778:;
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
L_078d:;
    ax = (uint16_t)(0xFFFFU);
L_0790:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * C99A:0796 (phys 0xCA136..0xCA1BC, size=135B, 28 insns)
 * ============================================================================ */
uint16_t b1_c99a_0796(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xC99AU, es = 0xC99AU, ss = 0x1130U, cs = 0xC99AU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(b1_rd8(ds, (uint16_t)(di))) & 0xFFU));
    /* cwde  */
    bx = (uint16_t)(0x7B5U);
    cx = (uint16_t)(0xAU);
L_07aa:;
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(cs, (uint16_t)(bx)));
    if (--cx != 0U) goto L_07aa;
    if ((cmp_a) != (cmp_b)) goto L_0800;
    /* indirect cs jump: word ptr cs:[bx + 0x14] */
    cmp_a = (uint16_t)((cx) + 1U); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd8(ss, (uint16_t)(bp + si))) + (((uint8_t)(ax & 0xFFU)))); cmp_b = 0U; b1_wr8(ss, (uint16_t)(bp + si), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(si))) + (((uint8_t)(ax & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(si), (uint8_t)(cmp_a));
    cmp_a = (uint16_t)((bp) - 1U); cmp_b = 0U; bp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(bx + di))) + (((uint8_t)((ax >> 8) & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(bx + di), (uint8_t)(cmp_a));
    /* bound ax, dword ptr [bx + si] */
    /* arpl word ptr [bx + si], ax */
    cmp_a = (uint16_t)((b1_rd8(ds, (uint16_t)(di))) + (((uint8_t)((cx >> 8) & 0xFFU)))); cmp_b = 0U; b1_wr8(ds, (uint16_t)(di), (uint8_t)(cmp_a));
    outb(0x7U, (uint8_t)(ax & 0xFFU));
    ax = inw(dx);
    es = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    /* hlt  */
    es = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    int_enable();
    es = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(bx)))); /* fild word ptr [bx] */
    outb(0x7U, (uint8_t)(ax & 0xFFU));
    ax = inw(dx);
    es = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    /* hlt  */
    es = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    int_enable();
    es = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(bx)))); /* fild word ptr [bx] */
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0xFFFFU));
    goto L_0800;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x7U));
    goto L_0800;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x27U));
    goto L_0800;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x47U));
    goto L_0800;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x67U));
L_0800:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp + 0xa))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)(cmp_a));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_call_far(0xF818U, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 2)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * C99A:081D (phys 0xCA1BD..0xCA251, size=149B, 59 insns)
 * ============================================================================ */
uint16_t b1_c99a_081d(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xC99AU, es = 0xC99AU, ss = 0x1130U, cs = 0xC99AU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_c99a_0922(); /* C99A:0922 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0837:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa76)));
    ds = b1_rd16(cs, (uint16_t)((0xa76) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x04D7U, ax, dx); /* ext_vrtx_qaccept_or_pend */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0863;
    ax = b1_call_far(0xECF2U, 0x00AEU, ax, dx);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_085c;
    ax = (uint16_t)(0x1U);
    goto L_08ac;
L_085c:;
    ax = b1_call_far(0xEFEBU, 0x060DU, ax, dx); /* ext_vrtx_sleep_80ms */
    goto L_0837;
L_0863:;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x1U));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0880:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa6a)));
    ds = b1_rd16(cs, (uint16_t)((0xa6a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF2EBU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0880;
    ax = b1_95be_2f0a(); /* 95BE:2F0A */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa7a)));
    ds = b1_rd16(cs, (uint16_t)((0xa7a) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_08ac:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * C99A:08B2 (phys 0xCA252..0xCA2C1, size=112B, 46 insns)
 * ============================================================================ */
uint16_t b1_c99a_08b2(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xC99AU, es = 0xC99AU, ss = 0x1130U, cs = 0xC99AU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x4U));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xF00DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_08d7:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa6a)));
    ds = b1_rd16(cs, (uint16_t)((0xa6a) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF2EBU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_08d7;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa7a)));
    ds = b1_rd16(cs, (uint16_t)((0xa7a) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x1U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa76)));
    ds = b1_rd16(cs, (uint16_t)((0xa76) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_c99a_0922(); /* C99A:0922 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * C99A:0922 (phys 0xCA2C2..0xCA338, size=119B, 49 insns)
 * ============================================================================ */
uint16_t b1_c99a_0922(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xC99AU, es = 0xC99AU, ss = 0x1130U, cs = 0xC99AU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
L_0935:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xe)));
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_0993;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0993;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_098e;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_098e;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9e98_0186(); /* 9E98:0186 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_098e:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    goto L_0935;
L_0993:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * C99A:0999 (phys 0xCA339..0xCA379, size=65B, 28 insns)
 * ============================================================================ */
uint16_t b1_c99a_0999(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xC99AU, es = 0xC99AU, ss = 0x1130U, cs = 0xC99AU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_09a0:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0xEU);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_09d6;
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa62))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp + 0xa)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) == (cmp_b)) goto L_09d3;
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0xa62))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp + 0xa)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    ax = b1_call_far(0xF117U, 0x04C8U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_09d3:;
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_09a0;
L_09d6:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * C99A:09DA (phys 0xCA37A..0xCA3FD, size=132B, 49 insns)
 * ============================================================================ */
uint16_t b1_c99a_09da(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xC99AU, es = 0xC99AU, ss = 0x1130U, cs = 0xC99AU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0xFFFFU);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa82)));
    ds = b1_rd16(cs, (uint16_t)((0xa82) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa7e)));
    ds = b1_rd16(cs, (uint16_t)((0xa7e) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    ax = (uint16_t)(0xCU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1400U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_cc53_0000(); /* CC53:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa7e)));
    ds = b1_rd16(cs, (uint16_t)((0xa7e) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0a20;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF117U, 0x05CBU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa6e)));
    ds = b1_rd16(cs, (uint16_t)((0xa6e) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    goto L_0a25;
L_0a20:;
    ax = b1_call_far(0xFFFFU, 0x0005U, ax, dx); /* ext_fatal_panic_vector */
L_0a25:;
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1400U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_cc53_0000(); /* CC53:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa82)));
    ds = b1_rd16(cs, (uint16_t)((0xa82) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0a55;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF117U, 0x05CBU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa72)));
    ds = b1_rd16(cs, (uint16_t)((0xa72) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(dx));
    goto L_0a5a;
L_0a55:;
    ax = b1_call_far(0xFFFFU, 0x0005U, ax, dx); /* ext_fatal_panic_vector */
L_0a5a:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CA44:0000 (phys 0xCA440..0xCA47B, size=60B, 25 insns)
 * ============================================================================ */
uint16_t b1_ca44_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCA44U, es = 0xCA44U, ss = 0x1130U, cs = 0xCA44U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    ds = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    es = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF8B7U, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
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
 * CA44:003C (phys 0xCA47C..0xCA4DF, size=100B, 38 insns)
 * ============================================================================ */
uint16_t b1_ca44_003c(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCA44U, es = 0xCA44U, ss = 0x1130U, cs = 0xCA44U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x880)));
    es = b1_rd16(cs, (uint16_t)((0x880) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    es = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si + 4)));
    ds = b1_rd16(es, (uint16_t)((si + 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x88c)));
    ds = b1_rd16(cs, (uint16_t)((0x88c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x888)));
    ds = b1_rd16(cs, (uint16_t)((0x888) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_cdb7_0113(); /* CDB7:0113 */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x884)));
    ds = b1_rd16(cs, (uint16_t)((0x884) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CA44:00A0 (phys 0xCA4E0..0xCA629, size=330B, 120 insns)
 * ============================================================================ */
uint16_t b1_ca44_00a0(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCA44U, es = 0xCA44U, ss = 0x1130U, cs = 0xCA44U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x1AU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x880)));
    es = b1_rd16(cs, (uint16_t)((0x880) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    es = b1_rd16(ss, (uint16_t)((bp - 0xc) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si + 4)));
    ds = b1_rd16(es, (uint16_t)((si + 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x888)));
    ds = b1_rd16(cs, (uint16_t)((0x888) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_012f;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    ds = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_cdb7_01e9(); /* CDB7:01E9 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    ds = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_cdd8_0197(); /* CDD8:0197 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0123;
    ax = (uint16_t)(0x1U);
    goto L_0125;
L_0123:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0125:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x884)));
    ds = b1_rd16(cs, (uint16_t)((0x884) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    goto L_01e4;
L_012f:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    ds = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_cdd8_0197(); /* CDD8:0197 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_014f;
    ax = (uint16_t)(0x1U);
    goto L_0151;
L_014f:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0151:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x884)));
    ds = b1_rd16(cs, (uint16_t)((0x884) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_cdb7_01e9(); /* CDB7:01E9 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_cdd8_0197(); /* CDD8:0197 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_01b5;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_01b5;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    es = b1_rd16(ss, (uint16_t)((bp - 0xc) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(ax));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    es = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fidiv word ptr [bp - 0x1a] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x18] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 8)))); /* fld dword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd qword ptr [bp - 0x18] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
L_01b5:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_01cd;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    ds = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    goto L_01dc;
L_01cd:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    ds = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
L_01dc:;
    ax = b1_cdb7_01e9(); /* CDB7:01E9 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_01e4:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CA44:01EA (phys 0xCA62A..0xCA6D2, size=169B, 69 insns)
 * ============================================================================ */
uint16_t b1_ca44_01ea(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCA44U, es = 0xCA44U, ss = 0x1130U, cs = 0xCA44U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x20U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    es = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 8), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di - 4)))); /* fld dword ptr [di - 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xc), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xc] */
    (void)b1_fpu_pop();
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x880)));
    es = b1_rd16(cs, (uint16_t)((0x880) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    ds = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) - (0x4U)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di), (uint16_t)(cmp_a));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x1e), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x890)));
    ds = b1_rd16(cs, (uint16_t)((0x890) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di)))); /* fld qword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x1c), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x1c] */
    (void)b1_fpu_pop();
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    es = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x14), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x14] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 4)))); /* fld dword ptr [di + 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub dword ptr [bp - 0x14] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x1c] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x20)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x20) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x888)));
    ds = b1_rd16(cs, (uint16_t)((0x888) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0279;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x888)));
    es = b1_rd16(cs, (uint16_t)((0x888) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x894)));
    ds = b1_rd16(cs, (uint16_t)((0x894) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)((ax) - 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    if ((cmp_a) != (cmp_b)) goto L_028d;
L_0279:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    es = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x898)))); /* fld qword ptr cs:[0x898] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
L_028d:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CA44:0293 (phys 0xCA6D3..0xCA73E, size=108B, 41 insns)
 * ============================================================================ */
uint16_t b1_ca44_0293(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCA44U, es = 0xCA44U, ss = 0x1130U, cs = 0xCA44U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x880)));
    es = b1_rd16(cs, (uint16_t)((0x880) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    es = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si + 4)));
    ds = b1_rd16(es, (uint16_t)((si + 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x888)));
    ds = b1_rd16(cs, (uint16_t)((0x888) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)((ax) & (0x1U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x88c)));
    ds = b1_rd16(cs, (uint16_t)((0x88c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x888)));
    ds = b1_rd16(cs, (uint16_t)((0x888) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_cdb7_017f(); /* CDB7:017F */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x884)));
    ds = b1_rd16(cs, (uint16_t)((0x884) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CA44:02FF (phys 0xCA73F..0xCA91F, size=481B, 173 insns)
 * ============================================================================ */
uint16_t b1_ca44_02ff(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCA44U, es = 0xCA44U, ss = 0x1130U, cs = 0xCA44U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x1EU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x880)));
    es = b1_rd16(cs, (uint16_t)((0x880) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    es = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si + 4)));
    ds = b1_rd16(es, (uint16_t)((si + 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_035a;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x888)));
    ds = b1_rd16(cs, (uint16_t)((0x888) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    ds = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_cdb7_01e9(); /* CDB7:01E9 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_035a:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x888)));
    ds = b1_rd16(cs, (uint16_t)((0x888) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) & (0x1U)); cmp_b = 0U;
    if ((cmp_a) != (cmp_b)) goto L_037c;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_0396;
L_037c:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x888)));
    ds = b1_rd16(cs, (uint16_t)((0x888) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)((ax) - 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
L_0396:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_wr16(ss, (uint16_t)(bp - 0x1e), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x1c), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    ds = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_cdd8_0197(); /* CDD8:0197 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_03c6;
    ax = (uint16_t)(0x1U);
    goto L_03c8;
L_03c6:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_03c8:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x884)));
    ds = b1_rd16(cs, (uint16_t)((0x884) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1c))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e))));
    ax = b1_cdb7_01e9(); /* CDB7:01E9 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x12);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_cdd8_0197(); /* CDD8:0197 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_0416;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_0416;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    es = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp dword ptr [bp - 0x12] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_0442;
    goto L_042a;
L_0416:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 0xe)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)(b1_rd16(cs, (uint16_t)(di + 0x8d0))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0442;
L_042a:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1c))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    ds = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_cdb7_01e9(); /* CDB7:01E9 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0442:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x16);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a))));
    ax = b1_cdb7_01e9(); /* CDB7:01E9 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x16);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_cdd8_0197(); /* CDD8:0197 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_0489;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_0489;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    es = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp dword ptr [bp - 0x16] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_04b5;
    goto L_049d;
L_0489:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 0xe)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)(b1_rd16(cs, (uint16_t)(di + 0x8b0))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_04b5;
L_049d:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    ds = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_cdb7_01e9(); /* CDB7:01E9 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_04b5:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    ds = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x888)));
    ds = b1_rd16(cs, (uint16_t)((0x888) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_cdb7_01e9(); /* CDB7:01E9 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CA44:04E0 (phys 0xCA920..0xCA95B, size=60B, 25 insns)
 * ============================================================================ */
uint16_t b1_ca44_04e0(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCA44U, es = 0xCA44U, ss = 0x1130U, cs = 0xCA44U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    ds = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    es = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9E6U, 0x00A0U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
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
 * CA44:051C (phys 0xCA95C..0xCAADA, size=383B, 146 insns)
 * ============================================================================ */
uint16_t b1_ca44_051c(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCA44U, es = 0xCA44U, ss = 0x1130U, cs = 0xCA44U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x22U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    es = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x14), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x14] */
    (void)b1_fpu_pop();
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x880)));
    es = b1_rd16(cs, (uint16_t)((0x880) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si + 4)));
    ds = b1_rd16(es, (uint16_t)((si + 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 0x18), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    cmp_a = (uint16_t)((ax) + (0x4U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(dx));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    cmp_a = (uint16_t)((ax) + (0x8U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x1c), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x1a), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1c)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x1c) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x888)));
    ds = b1_rd16(cs, (uint16_t)((0x888) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_05ae;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    ds = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x888)));
    ds = b1_rd16(cs, (uint16_t)((0x888) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 0x18)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    goto L_068d;
L_05ae:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1c)));
    es = b1_rd16(ss, (uint16_t)((bp - 0x1c) + 2U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x888)));
    ds = b1_rd16(cs, (uint16_t)((0x888) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    if ((cmp_a) == (cmp_b)) goto L_05c0;
    goto L_0695;
L_05c0:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1c)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x1c) + 2U));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(di))) + 1U); cmp_b = 0U; b1_wr16(ds, (uint16_t)(di), (uint16_t)(cmp_a));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    ds = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_cdd8_0197(); /* CDD8:0197 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x1e), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x888)));
    ds = b1_rd16(cs, (uint16_t)((0x888) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0619;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) == (cmp_b)) goto L_05ef;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    goto L_0600;
L_05ef:;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    es = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr cs:[0x898] */
L_0600:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xc) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fst dword ptr [di] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    es = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    goto L_066d;
L_0619:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1e))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_0670;
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    es = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr cs:[0x898] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x10), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    ds = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 0x22), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x8a0)));
    es = b1_rd16(cs, (uint16_t)((0x8a0) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xc) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd dword ptr [bp - 0x10] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd dword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fst dword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr es:[si] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x22)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x22) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x10)))); /* fld dword ptr [bp - 0x10] */
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xc) + 2U));
L_066d:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
L_0670:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x888)));
    ds = b1_rd16(cs, (uint16_t)((0x888) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 0x18)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    ds = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
L_068d:;
    ax = b1_cdb7_01e9(); /* CDB7:01E9 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0695:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CA44:069B (phys 0xCAADB..0xCAB16, size=60B, 25 insns)
 * ============================================================================ */
uint16_t b1_ca44_069b(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCA44U, es = 0xCA44U, ss = 0x1130U, cs = 0xCA44U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    ds = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    es = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9E6U, 0x008CU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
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
 * CA44:06D7 (phys 0xCAB17..0xCAB52, size=60B, 25 insns)
 * ============================================================================ */
uint16_t b1_ca44_06d7(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCA44U, es = 0xCA44U, ss = 0x1130U, cs = 0xCA44U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    ds = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    es = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9E6U, 0x0078U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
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
 * CA44:0713 (phys 0xCAB53..0xCAB83, size=49B, 22 insns)
 * ============================================================================ */
uint16_t b1_ca44_0713(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCA44U, es = 0xCA44U, ss = 0x1130U, cs = 0xCA44U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    ds = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_cdd8_0145(); /* CDD8:0145 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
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
 * CA44:0744 (phys 0xCAB84..0xCABB9, size=54B, 24 insns)
 * ============================================================================ */
uint16_t b1_ca44_0744(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCA44U, es = 0xCA44U, ss = 0x1130U, cs = 0xCA44U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14)));
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_075c;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14)));
    cmp_a = (uint16_t)((ax) - 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    ax = (uint16_t)((uint16_t)((int16_t)(ax) >> ((0x1U) & 15U)));
    b1_wr16(ss, (uint16_t)(bp + 0x12), (uint16_t)(ax));
L_075c:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_call_far(0x951BU, 0x08C1U, ax, dx); /* wfm_boxcar_smooth */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CA44:077A (phys 0xCABBA..0xCAC75, size=188B, 69 insns)
 * ============================================================================ */
uint16_t b1_ca44_077a(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCA44U, es = 0xCA44U, ss = 0x1130U, cs = 0xCA44U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x12U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x8a0)));
    ds = b1_rd16(cs, (uint16_t)((0x8a0) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x8a4)))); /* fld qword ptr cs:[0x8a4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul qword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x12] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 0x12)))); /* fld qword ptr [bp + 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x12] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fst qword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* ficomp word ptr [bp + 0x1a] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_07b4;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x1a)));
    cmp_a = (uint16_t)((ax) - 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(ax));
    goto L_07d2;
L_07b4:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF7CBU, 0x002FU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(ax));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0xa))) & (0x1U)); cmp_b = 0U;
    if ((cmp_a) != (cmp_b)) goto L_07d2;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0xa))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(cmp_a));
L_07d2:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))); cmp_b = (uint16_t)(0x2U);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0819;
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)((uint16_t)((int16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))) >> ((0x1U) & 15U))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x1a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x8ac)));
    ds = b1_rd16(cs, (uint16_t)((0x8ac) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_call_far(0x951BU, 0x08C1U, ax, dx); /* wfm_boxcar_smooth */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x1a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x8ac)));
    ds = b1_rd16(cs, (uint16_t)((0x8ac) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0x951BU, 0x08C1U, ax, dx); /* wfm_boxcar_smooth */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0830;
L_0819:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x1a))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    ax = b1_call_far(0xF7DEU, 0x0053U, ax, dx); /* ext_memcpy_words */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0830:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CA44:0836 (phys 0xCAC76..0xCACB1, size=60B, 25 insns)
 * ============================================================================ */
uint16_t b1_ca44_0836(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCA44U, es = 0xCA44U, ss = 0x1130U, cs = 0xCA44U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    ds = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    si = (uint16_t)(b1_rd16(cs, (uint16_t)(0x87c)));
    es = b1_rd16(cs, (uint16_t)((0x87c) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    ds = b1_rd16(es, (uint16_t)((si) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF9E6U, 0x00D4U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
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
 * CA44:0872 (phys 0xCACB2..0xCACBA, size=9B, 8 insns)
 * ============================================================================ */
uint16_t b1_ca44_0872(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCA44U, es = 0xCA44U, ss = 0x1130U, cs = 0xCA44U;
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
 * CCBC:04A9 (phys 0xCD069..0xCD081, size=25B, 14 insns)
 * ============================================================================ */
uint16_t b1_ccbc_04a9(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCCBCU, es = 0xCCBCU, ss = 0x1130U, cs = 0xCCBCU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x1000U);
    if ((cmp_a) != (cmp_b)) goto L_04bc;
    ax = (uint16_t)(0x1400U);
    goto L_04be;
L_04bc:;
    ax = (uint16_t)(si);
L_04be:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CCBC:04C2 (phys 0xCD082..0xCD0DA, size=89B, 38 insns)
 * ============================================================================ */
uint16_t b1_ccbc_04c2(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCCBCU, es = 0xCCBCU, ss = 0x1130U, cs = 0xCCBCU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_04c9:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x548)));
    ds = b1_rd16(cs, (uint16_t)((0x548) + 2U));
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0517;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x544)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x546)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_9e98_0186(); /* 9E98:0186 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x544)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x546)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_9e98_0186(); /* 9E98:0186 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_04c9;
L_0517:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CCBC:051B (phys 0xCD0DB..0xCD0FE, size=36B, 16 insns)
 * ============================================================================ */
uint16_t b1_ccbc_051b(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCCBCU, es = 0xCCBCU, ss = 0x1130U, cs = 0xCCBCU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9b4e_0580(); /* 9B4E:0580 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_a006_09aa(); /* A006:09AA */
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_ccbc_04c2(); /* CCBC:04C2 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CD11:0000 (phys 0xCD110..0xCD49D, size=910B, 367 insns)
 * ============================================================================ */
uint16_t b1_cd11_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCD11U, es = 0xCD11U, ss = 0x1130U, cs = 0xCD11U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x88U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x30);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x30))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0037;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x7B4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = b1_call_far(0xF98BU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0037:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x34);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x32);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x88);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x3c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a006_0000(); /* A006:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xEU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_00bb;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9cba_1c99(); /* 9CBA:1C99 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_00bb;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(0x1U));
L_00bb:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x40);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x44);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_call_far(0xF1D1U, 0x0046U, ax, dx);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a317_021f(); /* A317:021F */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9be7_010d(); /* 9BE7:010D */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x7a2)));
    ds = b1_rd16(cs, (uint16_t)((0x7a2) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0188;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x30))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0130;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x7B4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x88);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF98BU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0130:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x88);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9be7_010d(); /* 9BE7:010D */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x36), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x7a6)));
    ds = b1_rd16(cs, (uint16_t)((0x7a6) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_0164;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x34))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_015e;
    ax = (uint16_t)(0x1U);
    goto L_0161;
L_015e:;
    ax = (uint16_t)(0x2U);
L_0161:;
    b1_wr16(ss, (uint16_t)(bp - 0x36), (uint16_t)(ax));
L_0164:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x36);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x9U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x32);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0188:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x3c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a006_0255(); /* A006:0255 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_d035_006b(); /* D035:006B */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x3a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x29U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x3a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1EU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x38), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x38);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x21U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x38);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1FU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a317_1044(); /* A317:1044 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_020a;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a317_0dd9(); /* A317:0DD9 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_020a:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x32))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_0222;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x32);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0222:;
    ax = (uint16_t)(si);
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x28), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x34)));
    b1_wr16(ss, (uint16_t)(bp - 0x26), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x2e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_8aad_043c(); /* 8AAD:043C */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0253;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xEU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0253:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x40);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x44);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9cba_0a91(); /* 9CBA:0A91 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x48);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x40)))); /* fld dword ptr [bp - 0x40] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_d0c2_03a2(); /* D0C2:03A2 */
    cmp_a = (uint16_t)((sp) + (0x10U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x44)))); /* fld dword ptr [bp - 0x44] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_d107_0500(); /* D107:0500 */
    cmp_a = (uint16_t)((sp) + (0xCU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a317_02b1(); /* A317:02B1 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) != (cmp_b)) goto L_02e6;
    b1_wr16(ss, (uint16_t)(bp - 0x38), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x38);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9e98_0186(); /* 9E98:0186 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_02e6:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x30))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0329;
    b1_wr16(ss, (uint16_t)(bp - 0x38), (uint16_t)(0x0U));
L_02f1:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x38))); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0352;
    ax = (uint16_t)(si);
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x7ae))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    cx = (uint16_t)(ax);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x38)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x7aa)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x7ac)));
    cmp_a = (uint16_t)((di) + (cx)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x10)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0324;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x38))));
    ax = b1_b38c_0000(); /* B38C:0000 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0324:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x38))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x38), (uint16_t)(cmp_a));
    goto L_02f1;
L_0329:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x30))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x30), (uint16_t)(cmp_a));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x50);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x30))));
    ax = b1_a55e_096b(); /* A55E:096B */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x50);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x30))));
    ax = b1_a55e_0be9(); /* A55E:0BE9 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0352:;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x7b0)));
    ds = b1_rd16(cs, (uint16_t)((0x7b0) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(ss, (uint16_t)(bp - 0x28), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x2e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_86ec_0000(); /* 86EC:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_call_far(0xF1D1U, 0x006CU, ax, dx);
    b1_wr16(ss, (uint16_t)(bp - 0x38), (uint16_t)(0x1U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x38);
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
 * CD11:038E (phys 0xCD49E..0xCD59D, size=256B, 107 insns)
 * ============================================================================ */
uint16_t b1_cd11_038e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCD11U, es = 0xCD11U, ss = 0x1130U, cs = 0xCD11U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x48U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(bp - 0x44);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_03b3:;
    di = (uint16_t)(si);
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(b1_rd8(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x28U);
    if ((cmp_a) != (cmp_b)) goto L_03c3;
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_03b3;
L_03c3:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_03ee;
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = (uint16_t)(si);
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF98BU, 0x00C1U, ax, dx); /* ext_str_ncopy */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    goto L_0475;
L_03ee:;
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(0x32U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_041d;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x7B4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF98BU, 0x00E6U, ax, dx); /* ext_str_len */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0xc))) - (ax)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(cmp_a));
L_041d:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    ax = b1_call_far(0xF98BU, 0x00E6U, ax, dx); /* ext_str_len */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0447;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xE4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0488;
L_0447:;
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x48);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF98BU, 0x00C1U, ax, dx); /* ext_str_ncopy */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x7BCU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x48);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF98BU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(bp - 0x48);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    dx = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
L_0475:;
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cd11_0000(); /* CD11:0000 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0488:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CD11:048E (phys 0xCD59E..0xCD60A, size=109B, 49 insns)
 * ============================================================================ */
uint16_t b1_cd11_048e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCD11U, es = 0xCD11U, ss = 0x1130U, cs = 0xCD11U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x3CU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x3c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_04ab:;
    di = (uint16_t)(si);
    cmp_a = (uint16_t)((di) + (bp)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ds = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    cmp_a = (uint16_t)(b1_rd8(ds, (uint16_t)(di - 0x3c))); cmp_b = (uint16_t)(0x28U);
    if ((cmp_a) != (cmp_b)) goto L_04ba;
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_04ab;
L_04ba:;
    ax = (uint16_t)(si);
    cmp_a = (uint16_t)((ax) + (0x4U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) + (bp)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(ss);
    cmp_a = (uint16_t)((ax) - (0x3CU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(dx));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF98BU, 0x00E6U, ax, dx); /* ext_str_len */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) - 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((di) - (si)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_wr8(ds, (uint16_t)(di), (uint8_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cd11_0000(); /* CD11:0000 */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CD11:04FB (phys 0xCD60B..0xCD6F7, size=237B, 97 insns)
 * ============================================================================ */
uint16_t b1_cd11_04fb(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCD11U, es = 0xCD11U, ss = 0x1130U, cs = 0xCD11U;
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
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_056c;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a196_0000(); /* A196:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))); cmp_b = (uint16_t)(0x9U);
    if ((cmp_a) != (cmp_b)) goto L_0570;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a196_0000(); /* A196:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    if ((cmp_a) == (cmp_b)) goto L_05df;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    if ((cmp_a) == (cmp_b)) goto L_05df;
L_056c:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_05e2;
L_0570:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))); cmp_b = (uint16_t)(0x8U);
    if ((cmp_a) != (cmp_b)) goto L_056c;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a196_0000(); /* A196:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a196_0000(); /* A196:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_056c;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_a196_0000(); /* A196:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa))); cmp_b = (uint16_t)(0x9U);
    if ((cmp_a) != (cmp_b)) goto L_056c;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_a196_0000(); /* A196:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    if ((cmp_a) == (cmp_b)) goto L_05df;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    if ((cmp_a) != (cmp_b)) goto L_056c;
L_05df:;
    ax = (uint16_t)(0x1U);
L_05e2:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CD11:05E8 (phys 0xCD6F8..0xCD75A, size=99B, 43 insns)
 * ============================================================================ */
uint16_t b1_cd11_05e8(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCD11U, es = 0xCD11U, ss = 0x1130U, cs = 0xCD11U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0643;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0643;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) == (cmp_b)) goto L_0643;
    ax = (uint16_t)(0x1U);
    goto L_0645;
L_0643:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0645:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CD11:064B (phys 0xCD75B..0xCD77F, size=37B, 18 insns)
 * ============================================================================ */
uint16_t b1_cd11_064b(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCD11U, es = 0xCD11U, ss = 0x1130U, cs = 0xCD11U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cd11_06d9(); /* CD11:06D9 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x7BEU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cd11_038e(); /* CD11:038E */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CD11:0670 (phys 0xCD780..0xCD7A4, size=37B, 18 insns)
 * ============================================================================ */
uint16_t b1_cd11_0670(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCD11U, es = 0xCD11U, ss = 0x1130U, cs = 0xCD11U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cd11_06bd(); /* CD11:06BD */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x7C3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cd11_038e(); /* CD11:038E */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CD11:0695 (phys 0xCD7A5..0xCD7B8, size=20B, 11 insns)
 * ============================================================================ */
uint16_t b1_cd11_0695(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCD11U, es = 0xCD11U, ss = 0x1130U, cs = 0xCD11U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cd11_048e(); /* CD11:048E */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CD11:06A9 (phys 0xCD7B9..0xCD7CC, size=20B, 11 insns)
 * ============================================================================ */
uint16_t b1_cd11_06a9(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCD11U, es = 0xCD11U, ss = 0x1130U, cs = 0xCD11U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cd11_048e(); /* CD11:048E */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CD11:06BD (phys 0xCD7CD..0xCD7E8, size=28B, 15 insns)
 * ============================================================================ */
uint16_t b1_cd11_06bd(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCD11U, es = 0xCD11U, ss = 0x1130U, cs = 0xCD11U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xCU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cd11_04fb(); /* CD11:04FB */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CD11:06D9 (phys 0xCD7E9..0xCD804, size=28B, 15 insns)
 * ============================================================================ */
uint16_t b1_cd11_06d9(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCD11U, es = 0xCD11U, ss = 0x1130U, cs = 0xCD11U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cd11_04fb(); /* CD11:04FB */
    cmp_a = (uint16_t)((sp) + (0x6U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CD11:06F5 (phys 0xCD805..0xCD818, size=20B, 11 insns)
 * ============================================================================ */
uint16_t b1_cd11_06f5(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCD11U, es = 0xCD11U, ss = 0x1130U, cs = 0xCD11U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cd11_05e8(); /* CD11:05E8 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CD11:0709 (phys 0xCD819..0xCD82C, size=20B, 11 insns)
 * ============================================================================ */
uint16_t b1_cd11_0709(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCD11U, es = 0xCD11U, ss = 0x1130U, cs = 0xCD11U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cd11_05e8(); /* CD11:05E8 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CD11:071D (phys 0xCD82D..0xCD86E, size=66B, 27 insns)
 * ============================================================================ */
uint16_t b1_cd11_071d(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCD11U, es = 0xCD11U, ss = 0x1130U, cs = 0xCD11U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cd11_06bd(); /* CD11:06BD */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_073f;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cd11_048e(); /* CD11:048E */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_075b;
L_073f:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cd11_06d9(); /* CD11:06D9 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x7C8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cd11_038e(); /* CD11:038E */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_075b:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CD11:075F (phys 0xCD86F..0xCD8B0, size=66B, 27 insns)
 * ============================================================================ */
uint16_t b1_cd11_075f(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCD11U, es = 0xCD11U, ss = 0x1130U, cs = 0xCD11U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cd11_06d9(); /* CD11:06D9 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0781;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cd11_048e(); /* CD11:048E */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_079d;
L_0781:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cd11_06bd(); /* CD11:06BD */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(cs));
    ax = (uint16_t)(0x7CDU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_cd11_038e(); /* CD11:038E */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_079d:;
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CD8F:0040 (phys 0xCD930..0xCD9C7, size=152B, 70 insns)
 * ============================================================================ */
uint16_t b1_cd8f_0040(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCD8FU, es = 0xCD8FU, ss = 0x1130U, cs = 0xCD8FU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x14) + 2U));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    dx = (uint16_t)(es);
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(si));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    es = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    dx = (uint16_t)(es);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(si));
    cx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_00d2;
L_0069:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    /* pushf  */
    (void)int_disable();
    bx = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    /* popf  */
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(si));
    ax = (uint16_t)(dx);
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8002U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_009f;
    ax = (uint16_t)(bx);
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8002U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_00be;
    ax = (uint16_t)(bx);
    cmp_a = (uint16_t)((ax) + (dx)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if (((int32_t)(int16_t)(cmp_a) - (int32_t)(int16_t)(cmp_b) == (int16_t)((cmp_a) - (cmp_b)))) goto L_00c5;
    if ((uint16_t)(cmp_a) < (uint16_t)(cmp_b)) goto L_0099;
    ax = (uint16_t)(0x7FFFU);
    goto L_00c5;
    /* nop  */
L_0099:;
    ax = (uint16_t)(0x8001U);
    goto L_00c5;
    /* nop  */
L_009f:;
    cmp_a = (uint16_t)((ax) ^ (0x8000U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(bx); cmp_b = (uint16_t)(0x8002U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_00ac;
    bx = (uint16_t)(0x8003U);
L_00ac:;
    cmp_a = (uint16_t)((bx) & (0x3U)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((bx) + (ax)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(bx)));
    goto L_00c5;
    /* nop  */
L_00be:;
    bx = (uint16_t)(ax);
    ax = (uint16_t)(0x3U);
    goto L_00ac;
L_00c5:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    es = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_wr16(es, (uint16_t)(si), (uint16_t)(ax));
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(si));
    if (--cx != 0U) goto L_0069;
L_00d2:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CD8F:00D8 (phys 0xCD9C8..0xCDA60, size=153B, 70 insns)
 * ============================================================================ */
uint16_t b1_cd8f_00d8(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCD8FU, es = 0xCD8FU, ss = 0x1130U, cs = 0xCD8FU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x14) + 2U));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    dx = (uint16_t)(es);
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(si));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    es = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    dx = (uint16_t)(es);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(si));
    cx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_016b;
L_0101:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    /* pushf  */
    (void)int_disable();
    bx = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    /* popf  */
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(si));
    ax = (uint16_t)(dx);
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8002U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0137;
    ax = (uint16_t)(bx);
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8002U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0157;
    ax = (uint16_t)(bx);
    cmp_a = (uint16_t)((ax) - (dx)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if (((int32_t)(int16_t)(cmp_a) - (int32_t)(int16_t)(cmp_b) == (int16_t)((cmp_a) - (cmp_b)))) goto L_015e;
    if ((uint16_t)(cmp_a) < (uint16_t)(cmp_b)) goto L_0131;
    ax = (uint16_t)(0x8001U);
    goto L_015e;
    /* nop  */
L_0131:;
    ax = (uint16_t)(0x7FFFU);
    goto L_015e;
    /* nop  */
L_0137:;
    cmp_a = (uint16_t)((ax) ^ (0x8000U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(bx); cmp_b = (uint16_t)(0x8002U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0144;
    bx = (uint16_t)(0x8003U);
L_0144:;
    cmp_a = (uint16_t)((bx) & (0x3U)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((bx) + (ax)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(bx + 0x20)));
    goto L_015e;
    /* nop  */
L_0157:;
    bx = (uint16_t)(ax);
    ax = (uint16_t)(0x3U);
    goto L_0144;
L_015e:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    es = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    b1_wr16(es, (uint16_t)(si), (uint16_t)(ax));
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(si));
    if (--cx != 0U) goto L_0101;
L_016b:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CD8F:0171 (phys 0xCDA61..0xCDA86, size=38B, 22 insns)
 * ============================================================================ */
uint16_t b1_cd8f_0171(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCD8FU, es = 0xCD8FU, ss = 0x1130U, cs = 0xCD8FU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    cx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0191;
L_0184:;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(0U - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(es, (uint16_t)(si), (uint16_t)(ax));
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    if (--cx != 0U) goto L_0184;
L_0191:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CD8F:0197 (phys 0xCDA87..0xCDB05, size=127B, 58 insns)
 * ============================================================================ */
uint16_t b1_cd8f_0197(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCD8FU, es = 0xCD8FU, ss = 0x1130U, cs = 0xCD8FU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    es = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    cx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_020d;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_01fa;
L_01b8:;
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) == (cmp_b)) goto L_01f1;
    bx = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(bx); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) == (cmp_b)) goto L_01ec;
    cmp_a = (uint16_t)((ax) - (bx)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if (((int32_t)(int16_t)(cmp_a) - (int32_t)(int16_t)(cmp_b) != (int16_t)((cmp_a) - (cmp_b)))) goto L_01d0;
    /* cdq  */
    goto L_01d3;
    /* nop  */
L_01d0:;
    /* cdq  */
    dx = (uint16_t)(~(dx));
L_01d3:;
    cmp_a = (uint16_t)(dx); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_01e1;
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp + 0x16)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((dx) + (0x0U)); cmp_b = 0U; dx = (uint16_t)(cmp_a);
    goto L_01e7;
    /* nop  */
L_01e1:;
    cmp_a = (uint16_t)((ax) - (b1_rd16(ss, (uint16_t)(bp + 0x16)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((dx) - (0x0U)); cmp_b = 0U; dx = (uint16_t)(cmp_a);
L_01e7:;
    { int16_t _d = (int16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14))); if (_d != 0) { int32_t _n = ((int32_t)(int16_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    cmp_a = (uint16_t)((ax) + (bx)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_01ec:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
L_01f1:;
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    if (--cx != 0U) goto L_01b8;
    goto L_020d;
    /* nop  */
L_01fa:;
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) == (cmp_b)) goto L_0207;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
L_0207:;
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    if (--cx != 0U) goto L_01fa;
L_020d:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CD8F:0216 (phys 0xCDB06..0xCDB61, size=92B, 42 insns)
 * ============================================================================ */
uint16_t b1_cd8f_0216(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCD8FU, es = 0xCD8FU, ss = 0x1130U, cs = 0xCD8FU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    es = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    cx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_0269;
L_0231:;
    bx = (uint16_t)(cx);
    cmp_a = (uint16_t)((bx) & (0x1U)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)(0U - (bx)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    cmp_a = (uint16_t)(dx); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) == (cmp_b)) goto L_0263;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 2))) + 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(cmp_a));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + di + 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) == (cmp_b)) goto L_0253;
    cmp_a = (uint16_t)(dx); cmp_b = (uint16_t)(ax);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0256;
L_0253:;
    b1_wr16(ds, (uint16_t)(bx + di + 2), (uint16_t)(dx));
L_0256:;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) == (cmp_b)) goto L_0261;
    cmp_a = (uint16_t)(dx); cmp_b = (uint16_t)(ax);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0263;
L_0261:;
    b1_wr16(ds, (uint16_t)(bx + di), (uint16_t)(dx));
L_0263:;
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    if (--cx != 0U) goto L_0231;
L_0269:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CDB7:0040 (phys 0xCDBB0..0xCDC0E, size=95B, 44 insns)
 * ============================================================================ */
uint16_t b1_cdb7_0040(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCDB7U, es = 0xCDB7U, ss = 0x1130U, cs = 0xCDB7U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    bx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    cx = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    ax = (uint16_t)(cx);
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8002U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0071;
    ax = (uint16_t)(bx);
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8002U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0090;
    ax = (uint16_t)(bx);
    cmp_a = (uint16_t)((ax) + (cx)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if (((int32_t)(int16_t)(cmp_a) - (int32_t)(int16_t)(cmp_b) == (int16_t)((cmp_a) - (cmp_b)))) goto L_0097;
    if ((uint16_t)(cmp_a) < (uint16_t)(cmp_b)) goto L_006b;
    ax = (uint16_t)(0x7FFFU);
    goto L_0097;
    /* nop  */
L_006b:;
    ax = (uint16_t)(0x8001U);
    goto L_0097;
    /* nop  */
L_0071:;
    cmp_a = (uint16_t)((ax) ^ (0x8000U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(bx); cmp_b = (uint16_t)(0x8002U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_007e;
    bx = (uint16_t)(0x8003U);
L_007e:;
    cmp_a = (uint16_t)((bx) & (0x3U)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((bx) + (ax)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(bx)));
    goto L_0097;
    /* nop  */
L_0090:;
    bx = (uint16_t)(ax);
    ax = (uint16_t)(0x3U);
    goto L_007e;
L_0097:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CDB7:009F (phys 0xCDC0F..0xCDC6E, size=96B, 44 insns)
 * ============================================================================ */
uint16_t b1_cdb7_009f(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCDB7U, es = 0xCDB7U, ss = 0x1130U, cs = 0xCDB7U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    bx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    cx = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    ax = (uint16_t)(cx);
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8002U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_00d0;
    ax = (uint16_t)(bx);
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8002U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_00f0;
    ax = (uint16_t)(cx);
    cmp_a = (uint16_t)((ax) - (bx)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if (((int32_t)(int16_t)(cmp_a) - (int32_t)(int16_t)(cmp_b) == (int16_t)((cmp_a) - (cmp_b)))) goto L_00f7;
    if ((uint16_t)(cmp_a) < (uint16_t)(cmp_b)) goto L_00ca;
    ax = (uint16_t)(0x8001U);
    goto L_00f7;
    /* nop  */
L_00ca:;
    ax = (uint16_t)(0x7FFFU);
    goto L_00f7;
    /* nop  */
L_00d0:;
    cmp_a = (uint16_t)((ax) ^ (0x8000U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(bx); cmp_b = (uint16_t)(0x8002U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_00dd;
    bx = (uint16_t)(0x8003U);
L_00dd:;
    cmp_a = (uint16_t)((bx) & (0x3U)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((bx) + (ax)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(bx + 0x20)));
    goto L_00f7;
    /* nop  */
L_00f0:;
    bx = (uint16_t)(ax);
    ax = (uint16_t)(0x3U);
    goto L_00dd;
L_00f7:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CDB7:00FF (phys 0xCDC6F..0xCDC82, size=20B, 13 insns)
 * ============================================================================ */
uint16_t b1_cdb7_00ff(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCDB7U, es = 0xCDB7U, ss = 0x1130U, cs = 0xCDB7U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(0U - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CDB7:0113 (phys 0xCDC83..0xCDCEE, size=108B, 48 insns)
 * ============================================================================ */
uint16_t b1_cdb7_0113(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCDB7U, es = 0xCDB7U, ss = 0x1130U, cs = 0xCDB7U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    bx = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0172;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) == (cmp_b)) goto L_0172;
    cmp_a = (uint16_t)(bx); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) == (cmp_b)) goto L_016b;
    bx = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    cmp_a = (uint16_t)((ax) - (bx)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if (((int32_t)(int16_t)(cmp_a) - (int32_t)(int16_t)(cmp_b) != (int16_t)((cmp_a) - (cmp_b)))) goto L_0141;
    /* cdq  */
    goto L_0144;
    /* nop  */
L_0141:;
    /* cdq  */
    dx = (uint16_t)(~(dx));
L_0144:;
    cmp_a = (uint16_t)(dx); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0152;
    cmp_a = (uint16_t)((ax) + (b1_rd16(ss, (uint16_t)(bp + 0x14)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((dx) + (0x0U)); cmp_b = 0U; dx = (uint16_t)(cmp_a);
    goto L_0158;
    /* nop  */
L_0152:;
    cmp_a = (uint16_t)((ax) - (b1_rd16(ss, (uint16_t)(bp + 0x14)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((dx) - (0x0U)); cmp_b = 0U; dx = (uint16_t)(cmp_a);
L_0158:;
    { int16_t _d = (int16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12))); if (_d != 0) { int32_t _n = ((int32_t)(int16_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    cmp_a = (uint16_t)((bx) + (ax)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(bx));
    b1_wr16(es, (uint16_t)(si), (uint16_t)(bx));
    ax = (uint16_t)(0x1U);
L_0165:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
L_016b:;
    b1_wr16(es, (uint16_t)(si), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_0165;
L_0172:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(bx); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) == (cmp_b)) goto L_017b;
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_017b:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(bx));
    goto L_0165;
    return ax;
}

/* ============================================================================
 * CDB7:017F (phys 0xCDCEF..0xCDD58, size=106B, 45 insns)
 * ============================================================================ */
uint16_t b1_cdb7_017f(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCDB7U, es = 0xCDB7U, ss = 0x1130U, cs = 0xCDB7U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    cx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14)));
    cmp_a = (uint16_t)((di) - (cx)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((di) - (cx)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cx = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) == (cmp_b)) goto L_019f;
    ax = (uint16_t)(0x1U);
L_019f:;
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    cmp_a = (uint16_t)(dx); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_01e2;
    bx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    cmp_a = (uint16_t)(bx); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) == (cmp_b)) goto L_01ba;
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) == (cmp_b)) goto L_01bd;
    cmp_a = (uint16_t)(bx); cmp_b = (uint16_t)(cx);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_01bd;
L_01ba:;
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(cx));
L_01bd:;
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(dx); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) == (cmp_b)) goto L_01cf;
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) == (cmp_b)) goto L_01d1;
    cmp_a = (uint16_t)(dx); cmp_b = (uint16_t)(cx);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_01d1;
L_01cf:;
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(cx));
L_01d1:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_01d9;
    dx = (uint16_t)(bx);
L_01d9:;
    b1_wr16(es, (uint16_t)(si), (uint16_t)(dx));
L_01dc:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
L_01e2:;
    b1_wr16(ds, (uint16_t)(di + 2), (uint16_t)(cx));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(cx));
    goto L_01dc;
    return ax;
}

/* ============================================================================
 * CDB7:01E9 (phys 0xCDD59..0xCDD77, size=31B, 19 insns)
 * ============================================================================ */
uint16_t b1_cdb7_01e9(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCDB7U, es = 0xCDB7U, ss = 0x1130U, cs = 0xCDB7U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(es, (uint16_t)(si), (uint16_t)(ax));
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((di) + 1U); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    b1_wr16(es, (uint16_t)(si), (uint16_t)(ax));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CDD8:006C (phys 0xCDDEC..0xCDE30, size=69B, 35 insns)
 * ============================================================================ */
uint16_t b1_cdd8_006c(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCDD8U, es = 0xCDD8U, ss = 0x1130U, cs = 0xCDD8U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 6)));
    ds = b1_rd16(ss, (uint16_t)((bp + 6) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(bx)))); /* fld dword ptr [bx] */
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcom dword ptr [bx] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fnstsw word ptr [bp - 2] */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) & (0x4500U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0091;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(bx), (uint32_t)((uint32_t)b1_fpu_top())); /* fst dword ptr [bx] */
L_0091:;
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcom dword ptr [bx] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fnstsw word ptr [bp - 2] */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) & (0x4500U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x100U);
    if ((cmp_a) != (cmp_b)) goto L_00aa;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(bx), (uint32_t)((uint32_t)b1_fpu_top())); /* fst dword ptr [bx] */
L_00aa:;
    b1_fpu_misc(/* wait  */ 0U);
    (void)b1_fpu_pop();
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CDD8:00B1 (phys 0xCDE31..0xCDE55, size=37B, 17 insns)
 * ============================================================================ */
uint16_t b1_cdd8_00b1(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCDD8U, es = 0xCDD8U, ss = 0x1130U, cs = 0xCDD8U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 6)));
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(bx); cmp_b = (uint16_t)(0x8002U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_00c4;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp + 6)))); /* fild word ptr [bp + 6] */
    goto L_00d2;
L_00c4:;
    cmp_a = (uint16_t)((bx) & (0x3U)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    bx = (uint16_t)(((uint16_t)(bx) << ((0x2U) & 15U)));
    cmp_a = (uint16_t)((bx) + (0x0U)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(bx)))); /* fld dword ptr cs:[bx] */
L_00d2:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CDD8:00D6 (phys 0xCDE56..0xCDEC4, size=111B, 54 insns)
 * ============================================================================ */
uint16_t b1_cdd8_00d6(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCDD8U, es = 0xCDD8U, ss = 0x1130U, cs = 0xCDD8U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 6)));
    ds = b1_rd16(ss, (uint16_t)((bp + 6) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(bx)))); /* fld dword ptr [bx] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fxam  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fnstsw word ptr [bp - 2] */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    bx = (uint16_t)((bx & 0xFF00U) | ((uint16_t)(((uint8_t)((ax >> 8) & 0xFFU))) & 0xFFU));
    cmp_a = (uint16_t)((bx) & (0x7U)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((((uint8_t)((ax >> 8) & 0xFFU))) & (0x40U)); cmp_b = 0U; ax = (uint16_t)((ax & 0x00FFU) | (((uint16_t)(cmp_a) & 0xFFU) << 8));
    ax = (uint16_t)((ax & 0x00FFU) | (((uint16_t)(((uint16_t)(((uint8_t)((ax >> 8) & 0xFFU))) >> ((0x3U) & 15U))) & 0xFFU) << 8));
    cmp_a = (uint16_t)((((uint8_t)(bx & 0xFFU))) | (((uint8_t)((ax >> 8) & 0xFFU)))); cmp_b = 0U; bx = (uint16_t)((bx & 0xFF00U) | ((uint16_t)(cmp_a) & 0xFFU));
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    /* indirect cs jump: word ptr cs:[bx + 0xc] */
    goto L_0141;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fistp word ptr [bp - 2] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) != (cmp_b)) goto L_0141;
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_0141;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)((uint32_t)b1_fpu_top())); /* fistp word ptr [bp - 2] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) != (cmp_b)) goto L_0141;
    cmp_a = (uint16_t)((ax) - 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    goto L_0141;
    b1_fpu_misc(/* wait  */ 0U);
    (void)b1_fpu_pop();
    ax = (uint16_t)(0x8001U);
    goto L_0141;
    b1_fpu_misc(/* wait  */ 0U);
    (void)b1_fpu_pop();
    ax = (uint16_t)(0x7FFFU);
    goto L_0141;
    b1_fpu_misc(/* wait  */ 0U);
    (void)b1_fpu_pop();
    ax = (uint16_t)(0x0U);
    goto L_0141;
    b1_fpu_misc(/* wait  */ 0U);
    (void)b1_fpu_pop();
    ax = (uint16_t)(0x8000U);
L_0141:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CDD8:0145 (phys 0xCDEC5..0xCDEE1, size=29B, 14 insns)
 * ============================================================================ */
uint16_t b1_cdd8_0145(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCDD8U, es = 0xCDD8U, ss = 0x1130U, cs = 0xCDD8U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 6)));
    ds = b1_rd16(ss, (uint16_t)((bp + 6) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(bx)))); /* fld dword ptr [bx] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fxam  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fnstsw word ptr [bp - 2] */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    bx = (uint16_t)((bx & 0xFF00U) | ((uint16_t)(((uint8_t)((ax >> 8) & 0xFFU))) & 0xFFU));
    cmp_a = (uint16_t)((bx) & (0x7U)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    return ax;
}

/* ============================================================================
 * CDCC:0222 (phys 0xCDEE2..0xCDEEF, size=14B, 5 insns)
 * ============================================================================ */
uint16_t b1_cdcc_0222(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCDCCU, es = 0xCDCCU, ss = 0x1130U, cs = 0xCDCCU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    cmp_a = (uint16_t)((((uint8_t)((ax >> 8) & 0xFFU))) & (0x40U)); cmp_b = 0U; ax = (uint16_t)((ax & 0x00FFU) | (((uint16_t)(cmp_a) & 0xFFU) << 8));
    ax = (uint16_t)((ax & 0x00FFU) | (((uint16_t)(((uint16_t)(((uint8_t)((ax >> 8) & 0xFFU))) >> ((0x3U) & 15U))) & 0xFFU) << 8));
    cmp_a = (uint16_t)((((uint8_t)(bx & 0xFFU))) | (((uint8_t)((ax >> 8) & 0xFFU)))); cmp_b = 0U; bx = (uint16_t)((bx & 0xFF00U) | ((uint16_t)(cmp_a) & 0xFFU));
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    /* indirect cs jump: word ptr cs:[bx + 0x2c] */
    return ax;
}

/* ============================================================================
 * CDD8:0197 (phys 0xCDF17..0xCDF48, size=50B, 24 insns)
 * ============================================================================ */
uint16_t b1_cdd8_0197(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCDD8U, es = 0xCDD8U, ss = 0x1130U, cs = 0xCDD8U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 6)));
    ds = b1_rd16(ss, (uint16_t)((bp + 6) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(bx)))); /* fld dword ptr [bx] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fxam  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fnstsw word ptr [bp - 2] */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    (void)b1_fpu_pop();
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    bx = (uint16_t)((bx & 0xFF00U) | ((uint16_t)(((uint8_t)((ax >> 8) & 0xFFU))) & 0xFFU));
    cmp_a = (uint16_t)((bx) & (0x7U)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((((uint8_t)((ax >> 8) & 0xFFU))) & (0x40U)); cmp_b = 0U; ax = (uint16_t)((ax & 0x00FFU) | (((uint16_t)(cmp_a) & 0xFFU) << 8));
    ax = (uint16_t)((ax & 0x00FFU) | (((uint16_t)(((uint16_t)(((uint8_t)((ax >> 8) & 0xFFU))) >> ((0x3U) & 15U))) & 0xFFU) << 8));
    cmp_a = (uint16_t)((((uint8_t)(bx & 0xFFU))) | (((uint8_t)((ax >> 8) & 0xFFU)))); cmp_b = 0U; bx = (uint16_t)((bx & 0xFF00U) | ((uint16_t)(cmp_a) & 0xFFU));
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(bx + 0x4c)));
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CDF5:005E (phys 0xCDFAE..0xCDFDF, size=50B, 23 insns)
 * ============================================================================ */
uint16_t b1_cdf5_005e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCDF5U, es = 0xCDF5U, ss = 0x1130U, cs = 0xCDF5U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 6)));
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(bx); cmp_b = (uint16_t)(0x8002U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_007d;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp + 6)))); /* fild word ptr [bp + 6] */
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [bx] */
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 8)));
    ds = b1_rd16(ss, (uint16_t)((bp + 8) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd dword ptr [bx] */
    goto L_008c;
L_007d:;
    cmp_a = (uint16_t)((bx) & (0x3U)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    bx = (uint16_t)(((uint16_t)(bx) << ((0x2U) & 15U)));
    cmp_a = (uint16_t)((bx) + (0x8U)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(bx)))); /* fld dword ptr cs:[bx] */
L_008c:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CDF5:0090 (phys 0xCDFE0..0xCE019, size=58B, 27 insns)
 * ============================================================================ */
uint16_t b1_cdf5_0090(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCDF5U, es = 0xCDF5U, ss = 0x1130U, cs = 0xCDF5U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    si = (uint16_t)(0x1EU);
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 6)));
    ds = b1_rd16(ss, (uint16_t)((bp + 6) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(bx)))); /* fld dword ptr [bx] */
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub dword ptr [bx] */
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv dword ptr [bx] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fxam  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fnstsw word ptr [bp - 2] */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    bx = (uint16_t)((bx & 0xFF00U) | ((uint16_t)(((uint8_t)((ax >> 8) & 0xFFU))) & 0xFFU));
    cmp_a = (uint16_t)((bx) & (0x7U)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((((uint8_t)((ax >> 8) & 0xFFU))) & (0x40U)); cmp_b = 0U; ax = (uint16_t)((ax & 0x00FFU) | (((uint16_t)(cmp_a) & 0xFFU) << 8));
    ax = (uint16_t)((ax & 0x00FFU) | (((uint16_t)(((uint16_t)(((uint8_t)((ax >> 8) & 0xFFU))) >> ((0x3U) & 15U))) & 0xFFU) << 8));
    cmp_a = (uint16_t)((((uint8_t)(bx & 0xFFU))) | (((uint8_t)((ax >> 8) & 0xFFU)))); cmp_b = 0U; bx = (uint16_t)((bx & 0xFF00U) | ((uint16_t)(cmp_a) & 0xFFU));
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    return ax;
}

/* ============================================================================
 * CDF5:010E (phys 0xCE05E..0xCE094, size=55B, 24 insns)
 * ============================================================================ */
uint16_t b1_cdf5_010e(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCDF5U, es = 0xCDF5U, ss = 0x1130U, cs = 0xCDF5U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    bx = (uint16_t)(sp);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bx + 4)));
    bx = (uint16_t)(ax);
    cmp_a = (uint16_t)((bx) + 1U); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(bx); cmp_b = (uint16_t)(0x8002U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0131;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x7F80U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_012d;
    cmp_a = (uint16_t)((ax) + (0x8080U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(((uint8_t)((ax >> 8) & 0xFFU))) & 0xFFU));
    ax = (uint16_t)((ax & 0x00FFU) | (((uint16_t)(0x0U) & 0xFFU) << 8));
    cmp_a = (uint16_t)((ax) + (0x2U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    return ax;
L_012d:;
    ax = (uint16_t)(0x102U);
    return ax;
L_0131:;
    if ((cmp_a) == (cmp_b)) goto L_013d;
    cmp_a = (uint16_t)(bx); cmp_b = (uint16_t)(0x8001U);
    if ((cmp_a) == (cmp_b)) goto L_0141;
    ax = (uint16_t)(0x103U);
    return ax;
L_013d:;
    ax = (uint16_t)(0x1U);
    return ax;
L_0141:;
    ax = (uint16_t)(0x0U);
    return ax;
}

/* ============================================================================
 * CDF5:0145 (phys 0xCE095..0xCE0B9, size=37B, 15 insns)
 * ============================================================================ */
uint16_t b1_cdf5_0145(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCDF5U, es = 0xCDF5U, ss = 0x1130U, cs = 0xCDF5U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    bx = (uint16_t)(sp);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bx + 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x102U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_015d;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x2U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0160;
    cmp_a = (uint16_t)((ax) - (0x82U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    ax = (uint16_t)((ax & 0x00FFU) | (((uint16_t)(((uint8_t)(ax & 0xFFU))) & 0xFFU) << 8));
    ax = (uint16_t)((ax & 0xFF00U) | ((uint16_t)(0x0U) & 0xFFU));
    return ax;
L_015d:;
    cmp_a = (uint16_t)((ax) - (0xFFU)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
L_0160:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(bx + 0x14)));
    return ax;
}

/* ============================================================================
 * CDF5:016A (phys 0xCE0BA..0xCE0E5, size=44B, 21 insns)
 * ============================================================================ */
uint16_t b1_cdf5_016a(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCDF5U, es = 0xCDF5U, ss = 0x1130U, cs = 0xCDF5U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 6)));
    cmp_a = (uint16_t)(bx); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) == (cmp_b)) goto L_0188;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp + 6)))); /* fild word ptr [bp + 6] */
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xc) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [bx] */
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 8)));
    ds = b1_rd16(ss, (uint16_t)((bp + 8) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd dword ptr [bx] */
    goto L_0192;
L_0188:;
    bx = (uint16_t)(0x8U);
    cmp_a = (uint16_t)((bx) + (0x4U)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(cs, (uint16_t)(bx)))); /* fld dword ptr cs:[bx] */
L_0192:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CDF5:0196 (phys 0xCE0E6..0xCE102, size=29B, 14 insns)
 * ============================================================================ */
uint16_t b1_cdf5_0196(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCDF5U, es = 0xCDF5U, ss = 0x1130U, cs = 0xCDF5U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    si = (uint16_t)(0x3EU);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp + 6)))); /* fld qword ptr [bp + 6] */
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsub dword ptr [bx] */
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x12) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv dword ptr [bx] */
    return ax;
}

/* ============================================================================
 * CDF5:01B3 (phys 0xCE103..0xCE157, size=85B, 41 insns)
 * ============================================================================ */
uint16_t b1_cdf5_01b3(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCDF5U, es = 0xCDF5U, ss = 0x1130U, cs = 0xCDF5U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    /* cld  */
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x14) + 2U));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(si)));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x18)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x18) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(si)));
    cx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    es = b1_rd16(ss, (uint16_t)((bp + 0x10) + 2U));
    bp = (uint16_t)(ax);
L_01ce:;
    b1_str_op(es, di, ds, si, cx); /* lodsw ax, word ptr [si] */
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(dx);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_01fb;
L_01d3:;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(bp);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_01ff;
L_01d7:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_cdf5_010e(); /* CDF5:010E */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bx = (uint16_t)(ax);
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((b1_rd16(es, (uint16_t)(bx + di))) + 1U); cmp_b = 0U; b1_wr16(es, (uint16_t)(bx + di), (uint16_t)(cmp_a));
    if (--cx != 0U) goto L_01ce;
    ax = (uint16_t)(bp);
    bp = (uint16_t)(sp);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x18)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x18) + 2U));
    b1_wr16(ds, (uint16_t)(si), (uint16_t)(ax));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x14) + 2U));
    b1_wr16(ds, (uint16_t)(si), (uint16_t)(dx));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
L_01fb:;
    dx = (uint16_t)(ax);
    goto L_01d3;
L_01ff:;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) == (cmp_b)) goto L_01d7;
    bp = (uint16_t)(ax);
    goto L_01d7;
    return ax;
}

/* ============================================================================
 * CDF5:0208 (phys 0xCE158..0xCE174, size=29B, 18 insns)
 * ============================================================================ */
uint16_t b1_cdf5_0208(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCDF5U, es = 0xCDF5U, ss = 0x1130U, cs = 0xCDF5U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    /* cld  */
    cx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    cmp_a = (uint16_t)((dx) - (dx)); cmp_b = 0U; dx = (uint16_t)(cmp_a);
L_0216:;
    b1_str_op(es, di, ds, si, cx); /* lodsw ax, word ptr [si] */
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) == (cmp_b)) goto L_021d;
    cmp_a = (uint16_t)((dx) + 1U); cmp_b = 0U; dx = (uint16_t)(cmp_a);
L_021d:;
    if (--cx != 0U) goto L_0216;
    ax = (uint16_t)(dx);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CDF5:0225 (phys 0xCE175..0xCE1A1, size=45B, 25 insns)
 * ============================================================================ */
uint16_t b1_cdf5_0225(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCDF5U, es = 0xCDF5U, ss = 0x1130U, cs = 0xCDF5U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    /* cld  */
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    cx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    bx = (uint16_t)(b1_rd16(ds, (uint16_t)(si)));
    dx = (uint16_t)(si);
    cmp_a = (uint16_t)((dx) + (0x2U)); cmp_b = 0U; dx = (uint16_t)(cmp_a);
L_0238:;
    b1_str_op(es, di, ds, si, cx); /* lodsw ax, word ptr [si] */
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(bx);
    if ((uint16_t)(cmp_a) > (uint16_t)(cmp_b)) goto L_024a;
    if (--cx != 0U) goto L_0238;
L_023f:;
    ax = (uint16_t)(dx);
    cmp_a = (uint16_t)((ax) - (0x2U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    dx = (uint16_t)(ds);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
L_024a:;
    bx = (uint16_t)(ax);
    dx = (uint16_t)(si);
    if (--cx != 0U) goto L_0238;
    goto L_023f;
    return ax;
}

/* ============================================================================
 * CDF5:0252 (phys 0xCE1A2..0xCE217, size=118B, 55 insns)
 * ============================================================================ */
uint16_t b1_cdf5_0252(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCDF5U, es = 0xCDF5U, ss = 0x1130U, cs = 0xCDF5U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    es = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x10)));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    bx = (uint16_t)(((uint16_t)(bx) << ((0x1U) & 15U)));
    cx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x16)));
L_0268:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(si)));
    /* cdq  */
    cmp_a = (uint16_t)((cx) - (ax)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((di) - (dx)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + si)));
    /* cdq  */
    cmp_a = (uint16_t)((cx) + (ax)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((di) + (dx)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((si) + (0x2U)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp + 0xa), (uint16_t)(si));
    cmp_a = (uint16_t)((di) | (di)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_02a9;
    ax = (uint16_t)(di);
    cmp_a = (uint16_t)((dx) - (dx)); cmp_b = 0U; dx = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    { uint16_t _d = (uint16_t)(si); if (_d != 0U) { uint32_t _n = ((uint32_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    ax = (uint16_t)(cx);
    { uint16_t _d = (uint16_t)(si); if (_d != 0U) { uint32_t _n = ((uint32_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
L_0290:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    b1_wr16(es, (uint16_t)(si), (uint16_t)(ax));
    cmp_a = (uint16_t)((si) + (0x2U)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp + 0xe), (uint16_t)(si));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp + 0x18))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp + 0x18), (uint16_t)(cmp_a));
    if ((cmp_a) != (cmp_b)) goto L_0268;
    ax = (uint16_t)(cx);
    dx = (uint16_t)(di);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
L_02a9:;
    cmp_a = (uint16_t)(0U - (cx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((di) + (0x0U)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(0U - (di)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ax = (uint16_t)(di);
    cmp_a = (uint16_t)((dx) - (dx)); cmp_b = 0U; dx = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    { uint16_t _d = (uint16_t)(si); if (_d != 0U) { uint32_t _n = ((uint32_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    ax = (uint16_t)(cx);
    { uint16_t _d = (uint16_t)(si); if (_d != 0U) { uint32_t _n = ((uint32_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    cmp_a = (uint16_t)(0U - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(0U - (cx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((di) + (0x0U)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(0U - (di)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    goto L_0290;
    return ax;
}

/* ============================================================================
 * CDF5:02C8 (phys 0xCE218..0xCE29A, size=131B, 62 insns)
 * ============================================================================ */
uint16_t b1_cdf5_02c8(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCDF5U, es = 0xCDF5U, ss = 0x1130U, cs = 0xCDF5U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    cx = (uint16_t)(ax);
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    bx = (uint16_t)(b1_rd16(ds, (uint16_t)(si)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(bx); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    { uint16_t _t = (uint16_t)(bx); bx = (uint16_t)(ax); ax = (uint16_t)(_t); }
    di = (uint16_t)(dx);
    /* cdq  */
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
L_02e7:;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(si)));
    cmp_a = (uint16_t)((si) + (0x2U)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    /* cdq  */
    cmp_a = (uint16_t)((bx) + (ax)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((di) + (dx)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    if (--cx != 0U) goto L_02e7;
    cx = (uint16_t)(di);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
L_02f8:;
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(si)));
    cmp_a = (uint16_t)((si) + (0x2U)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    /* cdq  */
    cmp_a = (uint16_t)((bx) + (ax)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((cx) + (dx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((bx) - (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((cx) - (b1_rd16(ss, (uint16_t)(bp - 2)))); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((cx) | (cx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_032d;
    ax = (uint16_t)(cx);
    cmp_a = (uint16_t)((dx) - (dx)); cmp_b = 0U; dx = (uint16_t)(cmp_a);
    { uint16_t _d = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14))); if (_d != 0U) { uint32_t _n = ((uint32_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    ax = (uint16_t)(bx);
    { uint16_t _d = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14))); if (_d != 0U) { uint32_t _n = ((uint32_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
L_0318:;
    b1_wr16(es, (uint16_t)(di), (uint16_t)(ax));
    cmp_a = (uint16_t)((di) + (0x2U)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp + 0x12))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp + 0x12), (uint16_t)(cmp_a));
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_02f8;
    ax = (uint16_t)(bx);
    dx = (uint16_t)(cx);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
L_032d:;
    cmp_a = (uint16_t)(0U - (bx)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((cx) + (0x0U)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(0U - (cx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    ax = (uint16_t)(cx);
    cmp_a = (uint16_t)((dx) - (dx)); cmp_b = 0U; dx = (uint16_t)(cmp_a);
    { uint16_t _d = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14))); if (_d != 0U) { uint32_t _n = ((uint32_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    ax = (uint16_t)(bx);
    { uint16_t _d = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14))); if (_d != 0U) { uint32_t _n = ((uint32_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    cmp_a = (uint16_t)(0U - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(0U - (bx)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((cx) + (0x0U)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(0U - (cx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    goto L_0318;
    return ax;
}

/* ============================================================================
 * CDF5:034B (phys 0xCE29B..0xCE30F, size=117B, 53 insns)
 * ============================================================================ */
uint16_t b1_cdf5_034b(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCDF5U, es = 0xCDF5U, ss = 0x1130U, cs = 0xCDF5U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    bx = (uint16_t)(si);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((bx) + (ax)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(bx)));
    /* cdq  */
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    es = b1_rd16(ss, (uint16_t)((bp + 0xe) + 2U));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x16)));
    cx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x18)));
L_0371:;
    cmp_a = (uint16_t)((bx) + (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((cx) + (b1_rd16(ss, (uint16_t)(bp - 2)))); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(si)));
    cmp_a = (uint16_t)((si) + (0x2U)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    /* cdq  */
    cmp_a = (uint16_t)((bx) - (ax)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((cx) - (dx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((cx) | (cx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_03a2;
    ax = (uint16_t)(cx);
    cmp_a = (uint16_t)((dx) - (dx)); cmp_b = 0U; dx = (uint16_t)(cmp_a);
    { uint16_t _d = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14))); if (_d != 0U) { uint32_t _n = ((uint32_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    ax = (uint16_t)(bx);
    { uint16_t _d = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14))); if (_d != 0U) { uint32_t _n = ((uint32_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
L_0391:;
    b1_wr16(es, (uint16_t)(di), (uint16_t)(ax));
    cmp_a = (uint16_t)((di) + (0x2U)); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp + 0x12))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp + 0x12), (uint16_t)(cmp_a));
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_0371;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
L_03a2:;
    cmp_a = (uint16_t)(0U - (bx)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((cx) + (0x0U)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(0U - (cx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    ax = (uint16_t)(cx);
    cmp_a = (uint16_t)((dx) - (dx)); cmp_b = 0U; dx = (uint16_t)(cmp_a);
    { uint16_t _d = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14))); if (_d != 0U) { uint32_t _n = ((uint32_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    ax = (uint16_t)(bx);
    { uint16_t _d = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x14))); if (_d != 0U) { uint32_t _n = ((uint32_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    cmp_a = (uint16_t)(0U - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(0U - (bx)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((cx) + (0x0U)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(0U - (cx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    goto L_0391;
    return ax;
}

/* ============================================================================
 * CDF5:03C3 (phys 0xCE313..0xCE58E, size=636B, 260 insns)
 * ============================================================================ */
uint16_t b1_cdf5_03c3(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCDF5U, es = 0xCDF5U, ss = 0x1130U, cs = 0xCDF5U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x16U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x12)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0x12) + 2U));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x16)));
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(bx);
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(si)));
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(ax));
    ax = (uint16_t)(sp);
    cmp_a = (uint16_t)((ax) - (0x2U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x14), (uint16_t)(ax));
    cx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x1a)));
L_03e8:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(bx);
    if ((cmp_a) == (cmp_b)) goto L_03f9;
    cmp_a = (uint16_t)((si) + (di)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(cx);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_03f5;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
L_03f5:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(si))));
    goto L_03e8;
L_03f9:;
    ax = (uint16_t)(sp);
    cmp_a = (uint16_t)((ax) - (0x2U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x16), (uint16_t)(ax));
    /* cld  */
    dx = (uint16_t)(0xFFC0U);
    cx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x1e)));
    dx = (uint16_t)(((uint16_t)(dx) << ((((uint8_t)(cx & 0xFFU))) & 15U)));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x1c))); cmp_b = (uint16_t)(0x200U);
    if ((cmp_a) != (cmp_b)) goto L_0453;
    es = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16)));
L_0419:;
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    cmp_a = (uint16_t)((ax) & (dx)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14)));
L_0421:;
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bx)));
    cx = (uint16_t)(b1_rd16(ds, (uint16_t)(si)));
    cmp_a = (uint16_t)((cx) & (dx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(ax);
    if ((cmp_a) == (cmp_b)) goto L_043f;
    cmp_a = (uint16_t)((bx) - (0x2U)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(bx); cmp_b = (uint16_t)(di);
    if ((cmp_a) != (cmp_b)) goto L_0421;
    cmp_a = (uint16_t)((si) + (0x2U)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x400U);
    if ((cmp_a) != (cmp_b)) goto L_0419;
    goto L_044d;
    /* nop  */
L_043f:;
    b1_wr16(es, (uint16_t)(si), (uint16_t)(0x8000U));
    cmp_a = (uint16_t)((si) + (0x2U)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x400U);
    if ((cmp_a) != (cmp_b)) goto L_0419;
L_044d:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
L_0453:;
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x1c)));
    cx = (uint16_t)(ax);
    cx = (uint16_t)(((uint16_t)(cx) >> ((0x2U) & 15U)));
L_0460:;
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(si))) & (dx)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(si), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(si + 2))) & (dx)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(si + 2), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(si + 4))) & (dx)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(si + 4), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ds, (uint16_t)(si + 6))) & (dx)); cmp_b = 0U; b1_wr16(ds, (uint16_t)(si + 6), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((si) + (0x8U)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    if (--cx != 0U) goto L_0460;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    cx = (uint16_t)(0x2U);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x400U);
    if ((cmp_a) == (cmp_b)) goto L_048e;
    cx = (uint16_t)(0x4U);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x800U);
    if ((cmp_a) == (cmp_b)) goto L_048e;
    cx = (uint16_t)(0xAU);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1400U);
    if ((cmp_a) == (cmp_b)) goto L_048e;
    ax = (uint16_t)(0x1004U);
L_048e:;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(cx));
    cmp_a = (uint16_t)((dx) - (dx)); cmp_b = 0U; dx = (uint16_t)(cmp_a);
    { uint16_t _d = (uint16_t)(cx); if (_d != 0U) { uint32_t _n = ((uint32_t)dx << 16) | ax; ax = (uint16_t)(_n / _d); dx = (uint16_t)(_n % _d); } }
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    cmp_a = (uint16_t)((cx) - 1U); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cx = (uint16_t)(((uint16_t)(cx) << ((0x1U) & 15U)));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(cx));
    cmp_a = (uint16_t)((cx) + (0x2U)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(cx));
    { uint32_t _p = (uint32_t)ax * (uint32_t)(cx); ax = (uint16_t)_p; dx = (uint16_t)(_p >> 16); }
    b1_wr16(ss, (uint16_t)(bp - 0xe), (uint16_t)(ax));
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
L_04b1:;
    di = (uint16_t)(si);
    cmp_a = (uint16_t)((cx) - (cx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
L_04b5:;
    b1_str_op(es, di, ds, si, cx); /* lodsw ax, word ptr [si] */
    bx = (uint16_t)(cx);
    cmp_a = (uint16_t)((bx) + (0x2U)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
L_04bb:;
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(bx + di))); cmp_b = (uint16_t)(ax);
    if ((cmp_a) != (cmp_b)) goto L_04c3;
    b1_wr16(ds, (uint16_t)(bx + di), (uint16_t)(0x8000U));
L_04c3:;
    cmp_a = (uint16_t)((bx) + (0x2U)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(bx); cmp_b = (uint16_t)(dx);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_04bb;
    cmp_a = (uint16_t)((cx) + (0x2U)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(dx);
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_04b5;
    cmp_a = (uint16_t)((si) + (0x2U)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    if ((cmp_a) != (cmp_b)) goto L_04b1;
    dx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe)));
    cmp_a = (uint16_t)((ax) - (b1_rd16(ss, (uint16_t)(bp - 0xc)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(ax));
    es = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10)));
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    di = (uint16_t)(si);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x1c))); cmp_b = (uint16_t)(0x400U);
    if ((cmp_a) != (cmp_b)) goto L_0541;
L_04f3:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
L_04f9:;
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) != (cmp_b)) goto L_0514;
L_0501:;
    cmp_a = (uint16_t)((si) + (0x2U)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 8))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(cmp_a));
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_04f9;
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 0xc)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_04f3;
    goto L_044d;
L_0514:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16)));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14)));
L_051b:;
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bx)));
    cx = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)((cx) & (dx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(ax);
    if ((cmp_a) == (cmp_b)) goto L_0539;
    cx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    cmp_a = (uint16_t)((cx) & (dx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(ax);
    if ((cmp_a) == (cmp_b)) goto L_0539;
    cmp_a = (uint16_t)((bx) - (0x2U)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(bx); cmp_b = (uint16_t)(si);
    if ((cmp_a) != (cmp_b)) goto L_051b;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    goto L_0501;
L_0539:;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(es, (uint16_t)(si), (uint16_t)(0x8000U));
    goto L_0501;
L_0541:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0x1c))); cmp_b = (uint16_t)(0x800U);
    if ((cmp_a) != (cmp_b)) goto L_05a8;
L_0548:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
L_054e:;
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) != (cmp_b)) goto L_0569;
L_0556:;
    cmp_a = (uint16_t)((si) + (0x2U)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 8))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(cmp_a));
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_054e;
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 0xc)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0548;
    goto L_044d;
L_0569:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16)));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14)));
L_0570:;
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bx)));
    cx = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)((cx) & (dx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(ax);
    if ((cmp_a) == (cmp_b)) goto L_05a0;
    cx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    cmp_a = (uint16_t)((cx) & (dx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(ax);
    if ((cmp_a) == (cmp_b)) goto L_05a0;
    cx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    cmp_a = (uint16_t)((cx) & (dx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(ax);
    if ((cmp_a) == (cmp_b)) goto L_05a0;
    cx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 6)));
    cmp_a = (uint16_t)((cx) & (dx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(ax);
    if ((cmp_a) == (cmp_b)) goto L_05a0;
    cmp_a = (uint16_t)((bx) - (0x2U)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(bx); cmp_b = (uint16_t)(si);
    if ((cmp_a) != (cmp_b)) goto L_0570;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    goto L_0556;
L_05a0:;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(es, (uint16_t)(si), (uint16_t)(0x8000U));
    goto L_0556;
L_05a8:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
L_05ae:;
    ax = (uint16_t)(b1_rd16(es, (uint16_t)(si)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x8000U);
    if ((cmp_a) != (cmp_b)) goto L_05c9;
L_05b6:;
    cmp_a = (uint16_t)((si) + (0x2U)); cmp_b = 0U; si = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 8))) - 1U); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(cmp_a));
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_05ae;
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 0xc)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_05a8;
    goto L_044d;
L_05c9:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16)));
    bx = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x14)));
L_05d0:;
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bx)));
    cx = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)((cx) & (dx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(ax);
    if ((cmp_a) == (cmp_b)) goto L_0636;
    cx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    cmp_a = (uint16_t)((cx) & (dx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(ax);
    if ((cmp_a) == (cmp_b)) goto L_0636;
    cx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    cmp_a = (uint16_t)((cx) & (dx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(ax);
    if ((cmp_a) == (cmp_b)) goto L_0636;
    cx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 6)));
    cmp_a = (uint16_t)((cx) & (dx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(ax);
    if ((cmp_a) == (cmp_b)) goto L_0636;
    cx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    cmp_a = (uint16_t)((cx) & (dx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(ax);
    if ((cmp_a) == (cmp_b)) goto L_0636;
    cx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa)));
    cmp_a = (uint16_t)((cx) & (dx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(ax);
    if ((cmp_a) == (cmp_b)) goto L_0636;
    cx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xc)));
    cmp_a = (uint16_t)((cx) & (dx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(ax);
    if ((cmp_a) == (cmp_b)) goto L_0636;
    cx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xe)));
    cmp_a = (uint16_t)((cx) & (dx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(ax);
    if ((cmp_a) == (cmp_b)) goto L_0636;
    cx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x10)));
    cmp_a = (uint16_t)((cx) & (dx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(ax);
    if ((cmp_a) == (cmp_b)) goto L_0636;
    cx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x12)));
    cmp_a = (uint16_t)((cx) & (dx)); cmp_b = 0U; cx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(cx); cmp_b = (uint16_t)(ax);
    if ((cmp_a) == (cmp_b)) goto L_0636;
    cmp_a = (uint16_t)((bx) - (0x2U)); cmp_b = 0U; bx = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(bx); cmp_b = (uint16_t)(si);
    if ((cmp_a) != (cmp_b)) goto L_05d0;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    goto L_05b6;
L_0636:;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    b1_wr16(es, (uint16_t)(si), (uint16_t)(0x8000U));
    goto L_05b6;
    return ax;
}

/* ============================================================================
 * CE59:0000 (phys 0xCE590..0xCE5C9, size=58B, 29 insns)
 * ============================================================================ */
uint16_t b1_ce59_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCE59U, es = 0xCE59U, ss = 0x1130U, cs = 0xCE59U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((si) - (si)); cmp_b = 0U; si = (uint16_t)(cmp_a);
L_0008:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0x8U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_0031;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_002e;
    ax = (uint16_t)(si);
    goto L_0034;
L_002e:;
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_0008;
L_0031:;
    ax = (uint16_t)(0xFFFFU);
L_0034:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CE59:003A (phys 0xCE5CA..0xCE71E, size=341B, 143 insns)
 * ============================================================================ */
uint16_t b1_ce59_003a(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCE59U, es = 0xCE59U, ss = 0x1130U, cs = 0xCE59U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x1AU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x14), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x14] */
    (void)b1_fpu_pop();
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
L_004e:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a1e9_026a(); /* A1E9:026A */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_006e;
    goto L_0185;
L_006e:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x16);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x9U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x18);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xAU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x16))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_00a2;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_00ae;
L_00a2:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x18))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_004e;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_004e;
L_00ae:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_012e;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_9b4e_0000(); /* 9B4E:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xAAE8U, 0x0009U, ax, dx); /* param_db_get */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_011b:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x10)))); /* fld dword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [bp - 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd dword ptr [bp - 0x14] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x14), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x14] */
    (void)b1_fpu_pop();
    goto L_004e;
L_012e:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x1a))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0137;
    goto L_004e;
L_0137:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a1e9_0000(); /* A1E9:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_016f;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x5U);
    goto L_0177;
L_016f:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
L_0177:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_a261_0000(); /* A261:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_011b;
L_0185:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x14)))); /* fld dword ptr [bp - 0x14] */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CE72:0000 (phys 0xCE720..0xCE73F, size=32B, 16 insns)
 * ============================================================================ */
uint16_t b1_ce72_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCE72U, es = 0xCE72U, ss = 0x1130U, cs = 0xCE72U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x44U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0575U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x94)));
    ds = b1_rd16(cs, (uint16_t)((0x94) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CE72:0020 (phys 0xCE740..0xCE75F, size=32B, 16 insns)
 * ============================================================================ */
uint16_t b1_ce72_0020(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCE72U, es = 0xCE72U, ss = 0x1130U, cs = 0xCE72U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x45U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF2EBU, 0x0575U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x98)));
    ds = b1_rd16(cs, (uint16_t)((0x98) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CE72:0040 (phys 0xCE760..0xCE7B3, size=84B, 28 insns)
 * ============================================================================ */
uint16_t b1_ce72_0040(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCE72U, es = 0xCE72U, ss = 0x1130U, cs = 0xCE72U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x94)));
    ds = b1_rd16(cs, (uint16_t)((0x94) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x98)));
    ds = b1_rd16(cs, (uint16_t)((0x98) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x1800U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF0BBU, 0x0034U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa0)));
    ds = b1_rd16(cs, (uint16_t)((0xa0) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x9c)));
    ds = b1_rd16(cs, (uint16_t)((0x9c) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(ax));
    ax = b1_c190_0ac3(); /* C190:0AC3 */
    ax = b1_c38a_0000(); /* C38A:0000 */
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0xa4)));
    ds = b1_rd16(cs, (uint16_t)((0xa4) + 2U));
    b1_wr16(ds, (uint16_t)(di), (uint16_t)(0x0U));
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CE7D:0000 (phys 0xCE7D0..0xCE7FF, size=48B, 22 insns)
 * ============================================================================ */
uint16_t b1_ce7d_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCE7DU, es = 0xCE7DU, ss = 0x1130U, cs = 0xCE7DU;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_a006_0000(); /* A006:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    cmp_a = (uint16_t)((ax) | (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    return ax;
}

/* ============================================================================
 * C7F0:6900 (phys 0xCE800..0xCE822, size=35B, 14 insns)
 * ============================================================================ */
uint16_t b1_c7f0_6900(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xC7F0U, es = 0xC7F0U, ss = 0x1130U, cs = 0xC7F0U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    ax = b1_a006_0000(); /* A006:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(0x8000U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_call_far(0xF7DAU, 0x0028U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CE83:0000 (phys 0xCE830..0xCEB45, size=790B, 269 insns)
 * ============================================================================ */
uint16_t b1_ce83_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCE83U, es = 0xCE83U, ss = 0x1130U, cs = 0xCE83U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x16U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa))));
    ax = b1_9e98_0000(); /* 9E98:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xe))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_0025;
    goto L_010f;
L_0025:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x4U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0030;
    goto L_0304;
L_0030:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_00c8;
    case 1U: goto L_0043;
    case 2U: goto L_0043;
    case 3U: goto L_00ce;
    case 4U: goto L_00d7;
    default: break;
    }
L_0043:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x316)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x318)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1e)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x31e))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x31a)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x31c)));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1e))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0093;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x320)))); /* fld qword ptr cs:[0x320] */
    goto L_0099;
L_0093:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x328)))); /* fld qword ptr cs:[0x328] */
L_0099:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x16), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x16] */
    (void)b1_fpu_pop();
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) == (cmp_b)) goto L_00a6;
    goto L_030c;
L_00a6:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1e)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(cs, (uint16_t)(0x31e))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    di = (uint16_t)(ax);
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x31a)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x31c)));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 0x14)))); /* fld dword ptr [di + 0x14] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [bp - 0x16] */
    goto L_0310;
L_00c8:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    goto L_0310;
L_00ce:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x320)))); /* fld qword ptr cs:[0x320] */
    goto L_0310;
L_00d7:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x316)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x318)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1e)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    if ((cmp_a) != (cmp_b)) goto L_00c8;
    goto L_00ce;
L_010f:;
    ax = (uint16_t)(b1_rd16(cs, (uint16_t)(0x330)));
    dx = (uint16_t)(b1_rd16(cs, (uint16_t)(0x332)));
    b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x10), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(cs, (uint16_t)(0x316)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(cs, (uint16_t)(0x318)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
L_0135:;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(dx));
    cmp_a = (uint16_t)((ax) | (dx)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) != (cmp_b)) goto L_0142;
    goto L_0304;
L_0142:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x11U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_014f;
    goto L_02f8;
L_014f:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_017c;
    case 1U: goto L_018d;
    case 2U: goto L_019e;
    case 3U: goto L_017c;
    case 4U: goto L_018d;
    case 5U: goto L_019e;
    case 6U: goto L_01aa;
    case 7U: goto L_01bb;
    case 8U: goto L_02f8;
    case 9U: goto L_02f8;
    case 10U: goto L_01cc;
    case 11U: goto L_01dd;
    case 12U: goto L_02f8;
    case 13U: goto L_02f8;
    case 14U: goto L_01ee;
    case 15U: goto L_01ee;
    case 16U: goto L_02f8;
    case 17U: goto L_029f;
    default: break;
    }
L_017c:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x12))) - (0x4U)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(cmp_a));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x12) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 4)))); /* fld dword ptr [di + 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd dword ptr [di] */
    goto L_02f5;
L_018d:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x12))) - (0x4U)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(cmp_a));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x12) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 4)))); /* fld dword ptr [di + 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsubr dword ptr [di] */
    goto L_02f5;
L_019e:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x12) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fchs  */ 0U);
    goto L_02f5;
L_01aa:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x12))) - (0x4U)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(cmp_a));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x12) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 4)))); /* fld dword ptr [di + 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [di] */
    goto L_02f5;
L_01bb:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x12))) - (0x4U)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(cmp_a));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x12) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di + 4)))); /* fld dword ptr [di + 4] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdivr dword ptr [di] */
    goto L_02f5;
L_01cc:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x12))) + (0x4U)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(cmp_a));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si + 2)));
    ds = b1_rd16(es, (uint16_t)((si + 2) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    goto L_02f2;
L_01dd:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x12))) + (0x4U)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(cmp_a));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    es = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si + 2)));
    ds = b1_rd16(es, (uint16_t)((si + 2) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fild word ptr [di] */
    goto L_02f2;
L_01ee:;
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x12))) + (0x4U)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x12), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_01fe;
L_01f8:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_misc(/* fldz  */ 0U);
    goto L_02f2;
L_01fe:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x18)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0224;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    es = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x14)));
    ds = b1_rd16(es, (uint16_t)((si + 0x14) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    goto L_023e;
L_0224:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    es = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x14)));
    ds = b1_rd16(es, (uint16_t)((si + 0x14) + 2U));
    cmp_a = (uint16_t)(b1_rd16(ds, (uint16_t)(di))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0238;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x320)))); /* fld qword ptr cs:[0x320] */
    goto L_023e;
L_0238:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x328)))); /* fld qword ptr cs:[0x328] */
L_023e:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x16), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x16] */
    (void)b1_fpu_pop();
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc)));
    cmp_a = (uint16_t)((ax) - 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_024e;
    goto L_02f8;
L_024e:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_025f;
    case 1U: goto L_0270;
    case 2U: goto L_0276;
    case 3U: goto L_0289;
    default: break;
    }
L_025f:;
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    es = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    di = (uint16_t)(b1_rd16(es, (uint16_t)(si + 0x10)));
    ds = b1_rd16(es, (uint16_t)((si + 0x10) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_MUL); /* fmul dword ptr [bp - 0x16] */
    goto L_02f2;
L_0270:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x16)))); /* fld dword ptr [bp - 0x16] */
    goto L_02f2;
L_0276:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x16)))); /* fld dword ptr [bp - 0x16] */
L_027a:;
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF8B7U, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_02f2;
L_0289:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8)));
    ds = b1_rd16(ss, (uint16_t)((bp - 8) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0x1e)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xe)));
    if ((cmp_a) == (cmp_b)) goto L_0297;
    goto L_01f8;
L_0297:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x320)))); /* fld qword ptr cs:[0x320] */
    goto L_02f2;
L_029f:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0xa), (uint16_t)(dx));
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xc) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa)));
    cmp_a = (uint16_t)(dx); cmp_b = (uint16_t)(b1_rd16(cs, (uint16_t)(0x336)));
    if ((cmp_a) != (cmp_b)) goto L_02cd;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(cs, (uint16_t)(0x334)));
    if ((cmp_a) != (cmp_b)) goto L_02cd;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x12) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    goto L_027a;
L_02cd:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0xc) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa)));
    cmp_a = (uint16_t)(dx); cmp_b = (uint16_t)(b1_rd16(cs, (uint16_t)(0x33a)));
    if ((cmp_a) != (cmp_b)) goto L_02f8;
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(cs, (uint16_t)(0x338)));
    if ((cmp_a) != (cmp_b)) goto L_02f8;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x10))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12))));
    ax = b1_cdd8_0145(); /* CDD8:0145 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_02f2:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x12) + 2U));
L_02f5:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ds, (uint16_t)(di), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [di] */
    (void)b1_fpu_pop();
L_02f8:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    ds = b1_rd16(ss, (uint16_t)((bp - 4) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 6)));
    dx = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    goto L_0135;
L_0304:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x12)));
    ds = b1_rd16(ss, (uint16_t)((bp - 0x12) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ds, (uint16_t)(di)))); /* fld dword ptr [di] */
    goto L_0310;
L_030c:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x16)))); /* fld dword ptr [bp - 0x16] */
L_0310:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CEB7:0000 (phys 0xCEB70..0xCEBC4, size=85B, 35 insns)
 * ============================================================================ */
uint16_t b1_ceb7_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCEB7U, es = 0xCEB7U, ss = 0x1130U, cs = 0xCEB7U;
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
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x0U);
    if ((cmp_a) != (cmp_b)) goto L_0036;
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_cfc9_037a(); /* CFC9:037A */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_002f;
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(0x1U));
    ax = b1_cfc9_0045(); /* CFC9:0045 */
L_002f:;
    ax = b1_8b27_002b(); /* 8B27:002B */
    goto L_003b;
L_0036:;
    ax = b1_cfc9_0045(); /* CFC9:0045 */
L_003b:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2DU);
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
 * CEB7:0055 (phys 0xCEBC5..0xCEC52, size=142B, 55 insns)
 * ============================================================================ */
uint16_t b1_ceb7_0055(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCEB7U, es = 0xCEB7U, ss = 0x1130U, cs = 0xCEB7U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x28U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 4)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 2)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x1F40U);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_0099;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))));
    ax = b1_a785_012b(); /* A785:012B */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)((ax) - (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    si = (uint16_t)(ax);
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0xCU);
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_0099;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(0xFFF4U);
    if ((int16_t)(cmp_a) >= (int16_t)(cmp_b)) goto L_00dd;
L_0099:;
    ax = (uint16_t)(0xF000U);
    b1_wr16(ss, (uint16_t)(bp - 0x26), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x28), (uint16_t)(ax));
    b1_wr16(ss, (uint16_t)(bp - 0x24), (uint16_t)(0x150U));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    b1_wr16(ss, (uint16_t)(bp - 0x1e), (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x22U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x28);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1b0)));
    ds = b1_rd16(cs, (uint16_t)((0x1b0) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xF2EBU, 0x029DU, ax, dx); /* ext_ipc_send_msg */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x1b4)));
    ds = b1_rd16(cs, (uint16_t)((0x1b4) + 2U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ds, (uint16_t)(di))));
    ax = b1_call_far(0xEFEBU, 0x0704U, ax, dx); /* ext_vrtx_qsignal */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_00dd:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CEB7:00E3 (phys 0xCEC53..0xCED1E, size=204B, 90 insns)
 * ============================================================================ */
uint16_t b1_ceb7_00e3(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCEB7U, es = 0xCEB7U, ss = 0x1130U, cs = 0xCEB7U;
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
    ax = (uint16_t)(0x2DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x1U);
    if ((cmp_a) != (cmp_b)) goto L_0108;
    goto L_01a9;
L_0108:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 0xa)));
    b1_wr16(ss, (uint16_t)(bp - 2), (uint16_t)(ax));
    si = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0x1F40U);
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0137;
    ax = (uint16_t)(0xF000U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xE1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE29DU, 0x0000U, ax, dx);
    cmp_a = (uint16_t)((sp) + (0xEU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_01a9;
L_0137:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a785_012b(); /* A785:012B */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a785_012b(); /* A785:012B */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    cmp_a = (uint16_t)((ax) - (b1_rd16(ss, (uint16_t)(bp - 2)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_cfc9_0000(); /* CFC9:0000 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xe), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xe] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xe)))); /* fld dword ptr [bp - 0xe] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsubr dword ptr [bp - 0xa] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xa), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xa] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    ax = b1_a785_04e9(); /* A785:04E9 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xe);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_cfc9_0470(); /* CFC9:0470 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_8b27_002b(); /* 8B27:002B */
    ax = b1_call_far(0xFAD2U, 0x0085U, ax, dx);
L_01a9:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CED3:0000 (phys 0xCED30..0xCED56, size=39B, 19 insns)
 * ============================================================================ */
uint16_t b1_ced3_0000(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCED3U, es = 0xCED3U, ss = 0x1130U, cs = 0xCED3U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xc))));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    cmp_a = (uint16_t)((ax) + (0x8U)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x28U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_01d3(); /* A6B6:01D3 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_8b27_00e9(); /* 8B27:00E9 */
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CED3:0027 (phys 0xCED57..0xCEE26, size=208B, 88 insns)
 * ============================================================================ */
uint16_t b1_ced3_0027(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCED3U, es = 0xCED3U, ss = 0x1130U, cs = 0xCED3U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x28U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di + 8)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) != (cmp_b)) goto L_00a0;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x1U));
L_0043:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x29U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_01d3(); /* A6B6:01D3 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2DU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    if ((cmp_a) == (cmp_b)) goto L_0088;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    b1_wr16(ss, (uint16_t)(bp - 0x20), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x28);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_ceb7_0000(); /* CEB7:0000 */
    cmp_a = (uint16_t)((sp) + (0x4U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0099;
L_0088:;
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6))); cmp_b = (uint16_t)(0x2U);
    if ((cmp_a) == (cmp_b)) goto L_0099;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_cfc9_037a(); /* CFC9:037A */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_0099:;
    ax = b1_8b27_002b(); /* 8B27:002B */
    goto L_00f1;
L_00a0:;
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(0x0U));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 8);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_00cd;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xFAU);
    goto L_00e8;
L_00cd:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_9cba_1b1b(); /* 9CBA:1B1B */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) | (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    if ((cmp_a) == (cmp_b)) goto L_00df;
    goto L_0043;
L_00df:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xDFU);
L_00e8:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_00f1:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CED3:00F7 (phys 0xCEE27..0xCEE43, size=29B, 17 insns)
 * ============================================================================ */
uint16_t b1_ced3_00f7(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCED3U, es = 0xCED3U, ss = 0x1130U, cs = 0xCED3U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp + 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x29U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_01d3(); /* A6B6:01D3 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CED3:0114 (phys 0xCEE44..0xCEEE1, size=158B, 73 insns)
 * ============================================================================ */
uint16_t b1_ced3_0114(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCED3U, es = 0xCED3U, ss = 0x1130U, cs = 0xCED3U;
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
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x10)))); /* fld qword ptr [di + 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xc), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xc] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x528)))); /* fld qword ptr cs:[0x528] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x10), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0xc)))); /* fld dword ptr [bp - 0xc] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp dword ptr [bp - 0x10] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_0160;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13C2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x10)))); /* fld dword ptr [bp - 0x10] */
    goto L_018f;
L_0160:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x530] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_018b;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13C2U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x530)))); /* fld qword ptr cs:[0x530] */
    goto L_018f;
L_018b:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
L_018f:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xc), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xc] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2AU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_01d3(); /* A6B6:01D3 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_8b27_00e9(); /* 8B27:00E9 */
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CED3:01B2 (phys 0xCEEE2..0xCEF5E, size=125B, 57 insns)
 * ============================================================================ */
uint16_t b1_ced3_01b2(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCED3U, es = 0xCED3U, ss = 0x1130U, cs = 0xCED3U;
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
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x10)))); /* fld qword ptr [di + 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 8] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x538] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) >= (uint16_t)(cmp_b)) goto L_01f4;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x538)))); /* fld qword ptr cs:[0x538] */
L_01dc:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xc), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xc] */
    (void)b1_fpu_pop();
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x13C3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0215;
L_01f4:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    cmp_a = b1_fpu_cmp(); cmp_b = 0U; /* fcomp qword ptr cs:[0x530] */
    ax = b1_call_far(0xF9CAU, 0x0004U, ax, dx); /* ext_fpu_status_to_flags */
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_020d;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(cs, (uint16_t)(0x530)))); /* fld qword ptr cs:[0x530] */
    goto L_01dc;
L_020d:;
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ss, (uint16_t)(bp - 8)))); /* fld qword ptr [bp - 8] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0xc), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0xc] */
    (void)b1_fpu_pop();
L_0215:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xc);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2BU);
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
 * CED3:022F (phys 0xCEF5F..0xCEFC1, size=99B, 43 insns)
 * ============================================================================ */
uint16_t b1_ced3_022f(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCED3U, es = 0xCED3U, ss = 0x1130U, cs = 0xCED3U;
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
    if ((int16_t)(cmp_a) < (int16_t)(cmp_b)) goto L_0252;
    di = (uint16_t)(b1_rd16(cs, (uint16_t)(0x540)));
    ds = b1_rd16(cs, (uint16_t)((0x540) + 2U));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_0268;
L_0252:;
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xFBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_028c;
L_0268:;
    di = (uint16_t)(b1_rd16(ss, (uint16_t)(bp + 0xa)));
    ds = b1_rd16(ss, (uint16_t)((bp + 0xa) + 2U));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd64(ds, (uint16_t)(di + 0x10)))); /* fld qword ptr [di + 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 6), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 6] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2AU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a927_0489(); /* A927:0489 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_8b27_002b(); /* 8B27:002B */
L_028c:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}

/* ============================================================================
 * CED3:0292 (phys 0xCEFC2..0xCF256, size=661B, 268 insns)
 * ============================================================================ */
uint16_t b1_ced3_0292(void)
{
    uint16_t ax = 0U, bx = 0U, cx = 0U, dx = 0U;
    uint16_t si = 0U, di = 0U, bp = 0xFF00U, sp = 0xFF00U;
    uint16_t ds = 0xCED3U, es = 0xCED3U, ss = 0x1130U, cs = 0xCED3U;
    uint16_t cmp_a = 0U, cmp_b = 0U;
    (void)bx; (void)cx; (void)dx; (void)si; (void)di; (void)bp; (void)sp;
    (void)ds; (void)es; (void)ss; (void)cs; (void)cmp_a; (void)cmp_b;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(si));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(di));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(bp));
    bp = (uint16_t)(sp);
    cmp_a = (uint16_t)((sp) - (0x36U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 2);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xBU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))); cmp_b = (uint16_t)(0xFFFFU);
    if ((cmp_a) != (cmp_b)) goto L_02cc;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xFAU);
L_02c0:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xE63AU, 0x0000U, ax, dx); /* ext_report_instrument_error */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    goto L_0521;
L_02cc:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x2a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x29U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_a6b6_0000(); /* A6B6:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x2a))); cmp_b = (uint16_t)(0x3U);
    if ((cmp_a) == (cmp_b)) goto L_02f4;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0xD5U);
    goto L_02c0;
L_02f4:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x2c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x12U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x2c)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(0x3U);
    if ((uint16_t)(cmp_a) <= (uint16_t)(cmp_b)) goto L_0313;
    goto L_03a0;
L_0313:;
    ax = (uint16_t)(((uint16_t)(ax) << ((0x1U) & 15U)));
    bx = (uint16_t)(ax);
    switch (bx >> 1) {
    case 0U: goto L_03a0;
    case 1U: goto L_0391;
    case 2U: goto L_03a0;
    case 3U: goto L_0324;
    default: break;
    }
L_0324:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x7U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x2e);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9be7_0000(); /* 9BE7:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0xa);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x2e))));
    ax = b1_a85c_0036(); /* A85C:0036 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xa)));
    cx = (uint16_t)((cx & 0xFF00U) | ((uint16_t)(0x9U) & 0xFFU));
    ax = (uint16_t)((uint16_t)((int16_t)(ax) >> ((((uint8_t)(cx & 0xFFU))) & 15U)));
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    { int32_t _p = (int32_t)(int16_t)ax * (int32_t)(int16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc))); ax = (uint16_t)_p; dx = (uint16_t)((uint32_t)_p >> 16); }
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
    goto L_03c8;
L_0391:;
    ax = (uint16_t)(0xFFFFU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    cmp_a = (uint16_t)((ax) - (ax)); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x100U);
    goto L_02c0;
L_03a0:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 4);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x3U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 6);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x4U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
L_03c8:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
    cmp_a = (uint16_t)(ax); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    if ((int16_t)(cmp_a) <= (int16_t)(cmp_b)) goto L_03df;
    b1_wr16(ss, (uint16_t)(bp - 0xc), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    b1_wr16(ss, (uint16_t)(bp - 4), (uint16_t)(ax));
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0xc)));
    b1_wr16(ss, (uint16_t)(bp - 6), (uint16_t)(ax));
L_03df:;
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x24);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x1U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a006_0000(); /* A006:0000 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 0x28), (uint16_t)(0x0U));
    b1_wr16(ss, (uint16_t)(bp - 0x26), (uint16_t)(0x0U));
    si = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 4)));
L_0400:;
    cmp_a = (uint16_t)(si); cmp_b = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    if ((int16_t)(cmp_a) > (int16_t)(cmp_b)) goto L_041b;
    di = (uint16_t)(si);
    di = (uint16_t)(((uint16_t)(di) << ((0x1U) & 15U)));
    cmp_a = (uint16_t)((di) + (b1_rd16(ss, (uint16_t)(bp - 0x24)))); cmp_b = 0U; di = (uint16_t)(cmp_a);
    ds = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 0x22)));
    ax = (uint16_t)(b1_rd16(ds, (uint16_t)(di)));
    /* cdq  */
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x28))) + (ax)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x28), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((b1_rd16(ss, (uint16_t)(bp - 0x26))) + (dx)); cmp_b = 0U; b1_wr16(ss, (uint16_t)(bp - 0x26), (uint16_t)(cmp_a));
    cmp_a = (uint16_t)((si) + 1U); cmp_b = 0U; si = (uint16_t)(cmp_a);
    goto L_0400;
L_041b:;
    ax = (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 6)));
    cmp_a = (uint16_t)((ax) - (b1_rd16(ss, (uint16_t)(bp - 4)))); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    cmp_a = (uint16_t)((ax) + 1U); cmp_b = 0U; ax = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = b1_call_far(0xF9CAU, 0x0020U, ax, dx); /* ext_fpu_load_i16 */
    cmp_a = (uint16_t)((sp) + (0x2U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr16(ss, (uint16_t)(bp - 0x36), (uint16_t)((uint32_t)b1_fpu_top())); /* fstp qword ptr [bp - 0x36] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x28)))); /* fild dword ptr [bp - 0x28] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_DIV); /* fdiv qword ptr [bp - 0x36] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_call_far(0xF7CBU, 0x002FU, ax, dx);
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_wr16(ss, (uint16_t)(bp - 8), (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x6U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x20);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x8U);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_9cba_0023(); /* 9CBA:0023 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x20);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x1c);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 8))));
    ax = b1_cdf5_016a(); /* CDF5:016A */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x18), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x18] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2AU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2BU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a927_00bc(); /* A927:00BC */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x14)))); /* fld dword ptr [bp - 0x14] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_SUB); /* fsubr dword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x10), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2AU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a927_0489(); /* A927:0489 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x18)))); /* fld dword ptr [bp - 0x18] */
    ax = b1_call_far(0xF9CAU, 0x0011U, ax, dx); /* ext_fpu_push_double */
    ax = b1_cf28_0278(); /* CF28:0278 */
    cmp_a = (uint16_t)((sp) + (0xAU)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x14), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x14] */
    (void)b1_fpu_pop();
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_push((double)(b1_rd32(ss, (uint16_t)(bp - 0x14)))); /* fld dword ptr [bp - 0x14] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_fpu_op(B1_FPU_ADD); /* fadd dword ptr [bp - 0x10] */
    b1_fpu_misc(/* wait  */ 0U);
    b1_wr32(ss, (uint16_t)(bp - 0x10), (uint32_t)((uint32_t)b1_fpu_top())); /* fstp dword ptr [bp - 0x10] */
    (void)b1_fpu_pop();
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x10);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2AU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a927_0489(); /* A927:0489 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ss));
    ax = (uint16_t)(bp - 0x14);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    ax = (uint16_t)(0x2BU);
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(ax));
    sp -= 2U; b1_wr16(ss, sp, (uint16_t)(b1_rd16(ss, (uint16_t)(bp - 2))));
    ax = b1_a927_0489(); /* A927:0489 */
    cmp_a = (uint16_t)((sp) + (0x8U)); cmp_b = 0U; sp = (uint16_t)(cmp_a);
    ax = b1_8b27_002b(); /* 8B27:002B */
L_0521:;
    sp = (uint16_t)(bp);
    bp = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    di = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    si = (uint16_t)(b1_rd16(ss, sp)); sp += 2U;
    return ax;
}
