/**
 * @file post_and_rom_verify.c
 * @brief Tektronix 11801 Executive Processor — Power-On Self-Test (POST) Sequencer,
 *        Scope-Loop Failure Handler, and Interleaved Fletcher-16 ROM Verification.
 *
 * Common ROM segments: E02E, E035, E065, E071, E16B, E17D, E18E, E201.
 * Compiler: Intel iC-86 (Large Model, cdecl far calls, 80186/80286 codegen).
 */

#include "../include/hw_regs.h"
#include "common_internal.h"

/* Diagnostic status flags shared with VRTX startup & Extended Diagnostics (seg 0x1897) */
typedef struct {
    uint8_t  post_status_a;     /* 1897:0000 ('0' = pass) */
    uint8_t  reserved_1;
    uint8_t  post_status_b;     /* 1897:0002 ('0' = pass) */
    uint8_t  reserved_3;
    uint16_t diag_mode_flags;   /* 1897:0004 (bit 0 = 1 -> boot 4-task diag mode vs 20-task normal) */
} exp_diag_flags_t;

typedef struct {
    char     status_char;       /* '0' = pass, '?' = skipped/not installed, else failure code */
    uint8_t  detail[8];
    uint16_t diag_magic;        /* 0x07CF triggers extended diagnostic entry (838A:0428) */
} post_result_t;

typedef void (*post_test_fn_t)(post_result_t *result);

/* External routines */
extern void     io_in8_u16ptr(uint16_t port, uint16_t *out); /* E080:0000 */
extern void     io_out8(uint16_t port, uint8_t val);         /* E07F:0000 */
extern void     post_display_led(uint16_t mode, uint16_t code); /* E071:0000 */
extern void     beeper_alert(uint16_t count);                /* E065:0000 */
extern void     kernel_start_vrtx(void);                     /* EFEB:0280 */

/* Bank 0 POST & Extended Diagnostic handoff routines */
extern void     bank0_nvram_init(void);                      /* 8558:0099 */
extern void     bank0_check_diag_request(post_result_t *r);  /* 85BB:0000 */
extern void     bank0_enter_ext_diag(void);                  /* 838A:0428 */
extern void     bank0_post_loop_entry(post_result_t *r);     /* 88C9:0800 */

/* ============================================================================
 * 24-Entry Power-On Self-Test Table (E035:0112 .. E035:0171)
 * Executed in order while LED diagnostic countdown decrements 0x1C -> 0x05.
 * ============================================================================ */
static const post_test_fn_t g_post_table[24] = {
    (post_test_fn_t)0xE18E0135UL, /* [ 0] LED 0x1C: Common — ROM wait-state / location check */
    (post_test_fn_t)0xE16B0047UL, /* [ 1] LED 0x1B: Common — ROM Location Lo */
    (post_test_fn_t)0xE17D0043UL, /* [ 2] LED 0x1A: Common — ROM Location Hi */
    (post_test_fn_t)0xE16B0000UL, /* [ 3] LED 0x19: Common — ROM Checksum Lo (Fletcher-16) */
    (post_test_fn_t)0xE17D0000UL, /* [ 4] LED 0x18: Common — ROM Checksum Hi (Fletcher-16) */
    (post_test_fn_t)0xE16B008EUL, /* [ 5] LED 0x17: Common — Banked ROM Location Lo */
    (post_test_fn_t)0xE17D0086UL, /* [ 6] LED 0x16: Common — Banked ROM Location Hi */
    (post_test_fn_t)0xE16B00D3UL, /* [ 7] LED 0x15: Common — Banked ROM Checksum Lo */
    (post_test_fn_t)0xE17D00C7UL, /* [ 8] LED 0x14: Common — Banked ROM Checksum Hi */
    (post_test_fn_t)0x84050473UL, /* [ 9] LED 0x13: Bank 0 — NVRAM non-banked test */
    (post_test_fn_t)0x84050584UL, /* [10] LED 0x12: Bank 0 — NVRAM banked test */
    (post_test_fn_t)0x840506B8UL, /* [11] LED 0x11: Bank 0 — Expansion RAM test */
    (post_test_fn_t)0x84DC0000UL, /* [12] LED 0x10: Bank 0 — 8259A PIC register test */
    (post_test_fn_t)0x84F4029CUL, /* [13] LED 0x0F: Bank 0 — 8253 PIT timer test */
    (post_test_fn_t)0x85580539UL, /* [14] LED 0x0E: Bank 0 — 8279 / Front-panel interface */
    (post_test_fn_t)0x87DF00B9UL, /* [15] LED 0x0D: Bank 0 — RS-232 SCN2681 DUART test */
    (post_test_fn_t)0x87FA009DUL, /* [16] LED 0x0C: Bank 0 — GPIB TMS9914A test */
    (post_test_fn_t)0x88430000UL, /* [17] LED 0x0B: Bank 0 — Centronics / Parallel port test */
    (post_test_fn_t)0x888700DDUL, /* [18] LED 0x0A: Bank 0 — TBC / Acq interrupt interface */
    (post_test_fn_t)0x88C903E2UL, /* [19] LED 0x09: Bank 0 — WCA Control register test */
    (post_test_fn_t)0x896300CEUL, /* [20] LED 0x08: Bank 0 — WCA Compressor test */
    (post_test_fn_t)0x896301CAUL, /* [21] LED 0x07: Bank 0 — WCA Adder test */
    (post_test_fn_t)0x896302FFUL, /* [22] LED 0x06: Bank 0 — WCA Memory / pipeline test */
    (post_test_fn_t)0x84F40132UL, /* [23] LED 0x05: Bank 0 — Timer IRQ / pre-RTOS check */
};

/**
 * @brief E201:0004 — Fletcher-16 checksum over a single 64 KiB interleaved EPROM.
 *
 * Each 128 KiB ROM window consists of an even (LSB) EPROM and an odd (MSB) EPROM.
 * This routine sums every 2nd byte (stride = 2) starting at physical offset +4
 * (skipping the 2-byte stored checksum per chip) across both 64 KiB physical halves.
 * Uses ones-complement (mod 255) accumulation matching manifest.json checksums.
 */
uint16_t fletcher16_rom_chip(const uint8_t *rom_base)
{
    uint16_t sum1 = 0;
    uint16_t sum2 = 0;
    const uint8_t *p = rom_base + 4; /* Skip 2-byte stored checksum (4 physical bytes) */

    /* Lower 64 KiB physical half: 32,766 bytes of this chip */
    for (uint16_t i = 0; i < 0x7FFE; i++, p += 2) {
        sum1 += *p;
        sum1 = (sum1 & 0xFF) + (sum1 >> 8); /* mod 255 */
        sum2 += sum1;
        sum2 = (sum2 & 0xFF) + (sum2 >> 8); /* mod 255 */
    }

    /* Upper 64 KiB physical half: 32,768 bytes of this chip */
    for (uint16_t i = 0; i < 0x8000; i++, p += 2) {
        sum1 += *p;
        sum1 = (sum1 & 0xFF) + (sum1 >> 8);
        sum2 += sum1;
        sum2 = (sum2 & 0xFF) + (sum2 >> 8);
    }

    return (uint16_t)((sum2 << 8) | (sum1 & 0xFF));
}

/**
 * @brief E02E:0000 — Fatal POST failure scope-loop trap.
 *
 * Latches the failing POST code on the diagnostic LEDs (0x8002 | 0x80), sounds
 * an audible alert, then repeats the failing test forever while toggling bit 5
 * (0x20) of port 0x8002 as an external oscilloscope trigger strobe.
 */
void post_fail_scope_loop(uint16_t led_code, post_test_fn_t failing_test)
{
    post_result_t dummy;
    uint8_t trig_hi = (uint8_t)(led_code | 0xA0U);
    uint8_t trig_lo = (uint8_t)(trig_hi & ~0x20U);

    post_display_led(1, led_code);
    beeper_alert(1);

    for (;;) {
        io_out8(IO_DIAG_LED_PORT, trig_hi);
        failing_test(&dummy);
        io_out8(IO_DIAG_LED_PORT, trig_lo);
    }
}

/**
 * @brief E035:0000 — Main Power-On Self-Test (POST) Sequencer.
 *
 * Called from E006:0273 after low 192 KiB RAM, byte-enables, and PICs pass.
 * Diagnostic jumper port 0x3900 bits[1:0] selects POST mode:
 *   0 = Bypass POST (internal service jumper installed)
 *   1 = Run POST, then enter continuous burn-in / loop test (88C9:0800)
 *   2 = Run POST, ignore failures (force boot for debugging)
 *   3 = Normal POST (halt in scope-loop on any failure)
 */
void post_main(void)
{
    uint16_t jumper_mode = 0;
    uint16_t led_code = 0x1C;
    post_result_t res;

    io_in8_u16ptr(IO_DIAG_JUMPERS, &jumper_mode);
    jumper_mode &= 0x03U;

    post_display_led(0, led_code);

    if (jumper_mode != 0) {
        for (uint16_t idx = 0; idx < 24; idx++) {
            g_post_table[idx](&res);
            if (res.status_char != '0' && res.status_char != '?' && jumper_mode != 2) {
                post_fail_scope_loop(led_code, g_post_table[idx]);
            }
            led_code--;
            post_display_led(0, led_code);
        }
    }

    if (jumper_mode == 1) {
        post_fail_scope_loop(led_code, bank0_post_loop_entry);
    }

    /* Initialize NVRAM and check whether Extended Diagnostics were requested */
    bank0_nvram_init();
    bank0_check_diag_request(&res);
    if (res.diag_magic == 0x07CF) {
        bank0_enter_ext_diag();
    }

    /* Populate shared status flags at seg 0x1897 and boot count at 3C00:0028 */
    volatile exp_diag_flags_t *flags = (volatile exp_diag_flags_t *)0x18970000UL;
    volatile uint16_t *boot_count    = (volatile uint16_t *)0x3C000028UL;
    flags->post_status_b   = '0';
    flags->post_status_a   = '0';
    (*boot_count)++;
    flags->diag_mode_flags = 1;

    /* Hand off to VRTX/86 Rev. 3.04 RTOS startup (never returns) */
    kernel_start_vrtx();
}


/* ============================================================================
 * Complete Instruction-Lifted Common ROM Functions (61 functions)
 * Reconstructed directly from firmware/exp_bank0_80286.bin (0xE0000..0xFFFFF).
 * ============================================================================ */

/**
 * @brief task01_sys_supervisor @ E04D:0000 (phys 0xE04D0, 320 B, 112 insns)
 * @calls sub_F2EB_0549(F2EB:0549), sub_F0BB_0034(F0BB:0034), sub_F2EB_0575(F2EB:0575), vrtx_tpriority(EFEB:04A9), vrtx_qsignal(EFEB:0704), vrtx_qwait(EFEB:07A1), vrtx_tdelete_self(EFEB:078C)
 */
uint16_t task01_sys_supervisor(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x11AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (CMN_ZF(cpu)) goto L_0015;
    goto L_00f8;
L_0015:;
    cpu->ax = (uint16_t)((uint16_t)0x008CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0023U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0549U); /* sub_F2EB_0549 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x11EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x008CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0024U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0549U); /* sub_F2EB_0549 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x122U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0025U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0549U); /* sub_F2EB_0549 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x126U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x5000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF0BBU, 0x0034U); /* sub_F0BB_0034 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(0x12AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x132U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0026U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0575U); /* sub_F2EB_0575 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x12EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x136U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)((uint16_t)0x00FFU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x04A9U); /* vrtx_tpriority */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_00aa:;
    { uint16_t _ea = (uint16_t)(0x136U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x132U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    if ((!CMN_ZF(cpu) && (CMN_SF(cpu) == CMN_OF(cpu)))) goto L_00aa;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x04A9U); /* vrtx_tpriority */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_00cc:;
    { uint16_t _ea = (uint16_t)(0x132U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_00ed;
    { uint16_t _ea = (uint16_t)(0x12EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x0704U); /* vrtx_qsignal */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_00cc;
L_00ed:;
    cpu->ax = (uint16_t)((uint16_t)0x00FFU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x04A9U); /* vrtx_tpriority */
    goto L_010b;
L_00f8:;
    { uint16_t _ea = (uint16_t)(0x136U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    { uint16_t _ea = (uint16_t)(0x12EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
L_010b:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_far_call(cpu, 0xEFEBU, 0x078CU); /* vrtx_tdelete_self */
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->si), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0x18U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x18U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x218U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x218U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di - 0x6FE8U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di - 0x6FE8U)), CMN_DL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x97U)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di - 0x73E8U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di - 0x73E8U)), CMN_DL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x97U)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DH(cpu), CMN_CL(cpu))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->si - 0x68FCU), (uint16_t)(cmn_sbb16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si - 0x68FCU)), cpu->cx)));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_sbb8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_E061_0000 @ E061:0000 (phys 0xE0610, 64 B, 24 insns)
 */
uint16_t sub_E061_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->dx = (uint16_t)(cmn_sub16(cpu, cpu->dx, cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->dx = (uint16_t)(cmn_sub16(cpu, cpu->dx, cpu->dx));
    cpu->cx = (uint16_t)((uint16_t)0x0004U);
L_001b:;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->dx = (uint16_t)(cmn_rcl16(cpu, cpu->dx, (uint8_t)((uint16_t)0x0001U)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U)) goto L_001b;
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cpu->dx = (uint16_t)(cmn_adc16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief beeper_alert @ E065:0000 (phys 0xE0650, 192 B, 68 insns)
 * @calls io_out16(E07D:0000), dtex_9452_0118(9452:0118)
 */
uint16_t cmn_e065_0000_beeper_alert(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_000d:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!CMN_CF(cpu)) goto L_007c;
    cpu->ax = (uint16_t)((uint16_t)0x0100U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3800U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07DU, 0x0000U); /* io_out16 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_002a:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0002U);
    if (!CMN_CF(cpu)) goto L_0046;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
L_0035:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x3E80U);
    if (!CMN_CF(cpu)) goto L_0041;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    goto L_0035;
L_0041:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_002a;
L_0046:;
    cpu->ax = (uint16_t)((uint16_t)0x013FU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3800U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07DU, 0x0000U); /* io_out16 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
L_005b:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0002U);
    if (!CMN_CF(cpu)) goto L_0077;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
L_0066:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x3E80U);
    if (!CMN_CF(cpu)) goto L_0072;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    goto L_0066;
L_0072:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)))));
    goto L_005b;
L_0077:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_000d;
L_007c:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3800U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07DU, 0x0000U); /* io_out16 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0xBCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_00b5;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_009c:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    if (!CMN_CF(cpu)) goto L_00b5;
    cpu->ax = (uint16_t)((uint16_t)0x0007U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0x9452U, 0x0118U); /* dtex_9452_0118 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_009c;
L_00b5:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_display_led @ E071:0000 (phys 0xE0710, 176 B, 61 insns)
 * @calls io_out8(E07F:0000)
 */
uint16_t cmn_e071_0000_post_display_led(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0004U);
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_0058;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x19U)))); return cpu->ax;
    cmn_misc_op(cpu, "das");
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_AH(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), CMN_BH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx)), CMN_AL(cpu))));
    cpu->si = (uint16_t)(cmn_dec16(cpu, cpu->si));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_AL(cpu))));
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_inc8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0080U));
    goto L_0058;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0020U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0040U));
    goto L_0058;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    goto L_0058;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0060U));
    goto L_0053;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0020U));
L_0053:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x00C0U));
L_0058:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x8002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0090U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3302U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
L_0080:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0008U);
    if (!CMN_CF(cpu)) goto L_009e;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3300U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    goto L_0080;
L_009e:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E082_0000 @ E082:0000 (phys 0xE0820, 240 B, 84 insns)
 * @calls ipc_send_msg(F2EB:029D), sub_E0B7_005E(E0B7:005E), sub_F0BB_032A(F0BB:032A)
 */
uint16_t sub_E082_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x0002U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0006U);
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_0065;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x28U)))); return cpu->ax;
    cmn_wr8(cpu->ss, (uint16_t)(cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->di)), CMN_BH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_AL(cpu))));
    cpu->bx = (uint16_t)(cmn_dec16(cpu, cpu->bx));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_DL(cpu))));
    cpu->cx = (uint16_t)(cmn_pop(cpu));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0xF004U));
    goto L_0065;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0xF00DU));
    goto L_0065;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0xF00EU));
    goto L_0065;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0xF00FU));
    goto L_0065;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0xF010U));
    goto L_0065;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0xF011U));
    goto L_0065;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0xF012U));
L_0065:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (CMN_ZF(cpu)) goto L_0084;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xCU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0002U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0xEAU); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x10U), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)), (uint16_t)0x0002U)));
    goto L_0097;
L_0084:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xCU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xE6U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->ax));
L_0097:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_far_call(cpu, 0xF2EBU, 0x029DU); /* ipc_send_msg */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_00cb;
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x00EEU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE0B7U, 0x005EU); /* sub_E0B7_005E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_00cb:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_00df;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cmn_far_call(cpu, 0xF0BBU, 0x032AU); /* sub_F0BB_032A */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
L_00df:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x218U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x218U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x18U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x18U)), CMN_DL(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_E091_0000 @ E091:0000 (phys 0xE0910, 295 B, 103 insns)
 * @calls sub_F0BB_01A7(F0BB:01A7), sub_F2EB_0000(F2EB:0000), sub_E0B7_005E(E0B7:005E), sub_F0BB_032A(F0BB:032A)
 */
uint16_t sub_E091_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x001AU));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (CMN_ZF(cpu)) goto L_0017;
    { uint16_t _ea = (uint16_t)(0x254U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_001c;
L_0017:;
    { uint16_t _ea = (uint16_t)(0x250U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
L_001c:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)((uint16_t)0x008CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x258U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF0BBU, 0x01A7U); /* sub_F0BB_01A7 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
L_0044:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x008CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xF2EBU, 0x0000U); /* sub_F2EB_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_007b;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_sbb16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U)));
    cpu->dx = (uint16_t)(cmn_or16(cpu, cpu->dx, cpu->dx));
    if (CMN_SF(cpu)) goto L_007b;
    if (!CMN_ZF(cpu)) goto L_0044;
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_0044;
L_007b:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0097;
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x025CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE0B7U, 0x005EU); /* sub_E0B7_005E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_0121;
L_0097:;
    cpu->ax = (uint16_t)((uint16_t)0x008CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x258U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF0BBU, 0x01A7U); /* sub_F0BB_01A7 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x10U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0002U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0002U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!CMN_ZF(cpu)) goto L_00e6;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0002U)));
L_00e6:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0002U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
L_00ef:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0044U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_010d;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x10U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0002U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0002U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)))));
    goto L_00ef;
L_010d:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U))));
    cmn_far_call(cpu, 0xF0BBU, 0x032AU); /* sub_F0BB_032A */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
L_0121:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E091_0127 @ E091:0127 (phys 0xE0A37, 313 B, 106 insns)
 * @calls sub_F0BB_01A7(F0BB:01A7), sub_F2EB_0000(F2EB:0000), sub_E0B7_005E(E0B7:005E), sub_F0BB_032A(F0BB:032A)
 */
uint16_t sub_E091_0127(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x001AU));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (CMN_ZF(cpu)) goto L_013e;
    { uint16_t _ea = (uint16_t)(0x254U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    goto L_0143;
L_013e:;
    { uint16_t _ea = (uint16_t)(0x250U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
L_0143:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)((uint16_t)0x008CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x258U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF0BBU, 0x01A7U); /* sub_F0BB_01A7 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->dx));
L_016b:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x008CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xF2EBU, 0x0000U); /* sub_F2EB_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_01a2;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0001U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_sbb16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U)));
    cpu->dx = (uint16_t)(cmn_or16(cpu, cpu->dx, cpu->dx));
    if (CMN_SF(cpu)) goto L_01a2;
    if (!CMN_ZF(cpu)) goto L_016b;
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_016b;
L_01a2:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_01bf;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE0B7U, 0x005EU); /* sub_E0B7_005E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    goto L_0249;
L_01bf:;
    cpu->ax = (uint16_t)((uint16_t)0x008CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x258U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF0BBU, 0x01A7U); /* sub_F0BB_01A7 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x10U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0002U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0002U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!CMN_ZF(cpu)) goto L_020e;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0002U)));
L_020e:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0002U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)((uint16_t)0x0000U));
L_0217:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x0044U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0235;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x10U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint16_t)0x0002U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xCU); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)), (uint16_t)0x0002U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)))));
    goto L_0217;
L_0235:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U))));
    cmn_far_call(cpu, 0xF0BBU, 0x032AU); /* sub_F0BB_032A */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U)));
L_0249:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x218U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x218U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x418U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x418U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x18U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x18U)), CMN_DL(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_E0B7_0000 @ E0B7:0000 (phys 0xE0B70, 94 B, 37 insns)
 * @calls vrtx_unlock(EFEB:07C3), io_out8(E07F:0000), beeper_alert(E065:0000), post_display_led(E071:0000), vrtx_delay_ms(EFEB:069E)
 */
uint16_t sub_E0B7_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_far_call(cpu, 0xEFEBU, 0x07C3U); /* vrtx_unlock */
    cpu->ax = (uint16_t)((uint16_t)0x00FBU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0902U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE065U, 0x0000U); /* beeper_alert */
L_0023:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE071U, 0x0000U); /* post_display_led */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0190U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x069EU); /* vrtx_delay_ms */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE071U, 0x0000U); /* post_display_led */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0190U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xEFEBU, 0x069EU); /* vrtx_delay_ms */
    goto L_0023;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E0B7_005E @ E0B7:005E (phys 0xE0BCE, 1122 B, 451 insns)
 * @calls io_out8(E07F:0000), sub_F1D1_0E40(F1D1:0E40), sub_F1D1_0E53(F1D1:0E53), sub_E061_0000(E061:0000), str_copy(F98B:00A0), sprintf_a(F8BE:0000), b1_9420_0000(9420:0000), str_len(F98B:00E6), ... (+1 more)
 */
uint16_t sub_E0B7_005E(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0090U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0002U);
    if (!CMN_ZF(cpu)) goto L_007a;
    { uint16_t _ea = (uint16_t)(0x356U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_007a;
    goto L_0345;
L_007a:;
    cpu->ax = (uint16_t)((uint16_t)0x00F9U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0902U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00FAU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0202U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00FCU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0402U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_far_call(cpu, 0xF1D1U, 0x0E40U); /* sub_F1D1_0E40 */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU), (uint16_t)(cpu->dx));
    cmn_far_call(cpu, 0xF1D1U, 0x0E53U); /* sub_F1D1_0E53 */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1EU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U))));
    cmn_far_call(cpu, 0xE061U, 0x0000U); /* sub_E061_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U))));
    cmn_far_call(cpu, 0xE061U, 0x0000U); /* sub_E061_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x0398U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x5CU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF98BU, 0x00A0U); /* str_copy */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x0398U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x90U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF98BU, 0x00A0U); /* str_copy */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x12U))));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x04A3U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x5CU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF8BEU, 0x0000U); /* sprintf_a */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U))));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x04A8U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x90U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF8BEU, 0x0000U); /* sprintf_a */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0000U));
L_0143:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x0008U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_01a0;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x35AU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x000BU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x20U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x20U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x20U)), (uint16_t)0x0002U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x04ADU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cpu->bp);
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x005CU));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF8BEU, 0x0000U); /* sprintf_a */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x24U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)), (uint16_t)0x0002U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x04B2U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cpu->bp);
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x18U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x0090U));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF8BEU, 0x0000U); /* sprintf_a */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)))));
    goto L_0143;
L_01a0:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)((uint16_t)0x0000U));
L_01a5:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint16_t)0x0032U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_01d7;
    cpu->di = (uint16_t)(cpu->bp);
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ds = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU))));
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di - 0x5CU)), (uint8_t)0x00U);
    if (!CMN_ZF(cpu)) goto L_01d2;
    cpu->si = (uint16_t)(cpu->bp);
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU))));
    cpu->di = (uint16_t)(cpu->bp);
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ds = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU))));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di - 0x90U), (uint8_t)(CMN_AL(cpu)));
    cmn_misc_op(cpu, "cwde");
    cmn_wr8(cpu->es, (uint16_t)(cpu->si - 0x5CU), (uint8_t)(CMN_AL(cpu)));
L_01d2:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)))));
    goto L_01a5;
L_01d7:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)((uint16_t)0x0003U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x356U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0016U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0032U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x5CU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0x9420U, 0x0000U); /* b1_9420_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0018U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x90U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0x9420U, 0x0000U); /* b1_9420_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0010U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x35EU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x35CU))));
    cmn_far_call(cpu, 0xF98BU, 0x00E6U); /* str_len */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x35EU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x35CU))));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0x9420U, 0x0000U); /* b1_9420_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x380U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x382U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x28U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), cpu->ax)));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U))));
    cmn_far_call(cpu, 0xF98BU, 0x00E6U); /* str_len */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x28U))));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0x9420U, 0x0000U); /* b1_9420_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xEU)), cpu->ax)));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(cmn_dec16(cpu, cpu->di));
    cpu->di = (uint16_t)(cmn_dec16(cpu, cpu->di));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x366U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x364U))));
    cmn_far_call(cpu, 0xF98BU, 0x00E6U); /* str_len */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(cmn_dec16(cpu, cpu->di));
    cpu->di = (uint16_t)(cmn_dec16(cpu, cpu->di));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x366U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x364U))));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0x9420U, 0x0000U); /* b1_9420_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_far_call(cpu, 0xF98BU, 0x00E6U); /* str_len */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x0012U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0x9420U, 0x0000U); /* b1_9420_0000 */
L_0311:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)((uint16_t)0x001CU));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x362U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x360U))));
    cmn_far_call(cpu, 0xF98BU, 0x00E6U); /* str_len */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x362U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x360U))));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xEU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0x9420U, 0x0000U); /* b1_9420_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_0345:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_far_call(cpu, 0xE0B7U, 0x0000U); /* sub_E0B7_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cpu->flags = (uint16_t)(cpu->flags & ~CMN_FLAG_CF);
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0xD8U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->di)))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AH(cpu), CMN_CL(cpu))));
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx - 0x2120U))));
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x6E0U))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0xB7U)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) { cmn_tail_jump(cpu, 0xE0B7U, 0x0374U); return cpu->ax; }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0xB7U)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) goto L_037d;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0xB7U)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) goto L_0389;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0xB7U)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) { cmn_tail_jump(cpu, 0xE0B7U, 0x0398U); return cpu->ax; }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0xB7U)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) goto L_03a7;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0xB7U)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) { cmn_tail_jump(cpu, 0xE0B7U, 0x03B6U); return cpu->ax; }
L_037d:;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0xB7U)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) goto L_03c5;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0xB7U)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) { cmn_tail_jump(cpu, 0xE0B7U, 0x03D5U); return cpu->ax; }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0xB7U)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) goto L_03e6;
L_0389:;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0xB7U)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) { cmn_tail_jump(cpu, 0xE0B7U, 0x03FDU); return cpu->ax; }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0xB7U)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) goto L_0311;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0xB7U)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) { cmn_tail_jump(cpu, 0xE0B7U, 0x0325U); return cpu->ax; }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0xB7U)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) goto L_03b9;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    (void)cmn_sub8(cpu, CMN_AH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
L_03a7:;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
L_03b9:;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
L_03c5:;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x6EU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x6EU)), CMN_CL(cpu))));
    if (CMN_ZF(cpu)) goto L_0435;
    if (CMN_CF(cpu)) goto L_0440;
    cmn_misc_op(cpu, "popaw");
    cmn_misc_op(cpu, "insb byte ptr es:[di], dx");
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x72U), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x72U)), CMN_AL(cpu))));
    if (CMN_CF(cpu)) { cmn_tail_jump(cpu, 0xE0B7U, 0x0448U); return cpu->ax; }
    if (CMN_CF(cpu)) { cmn_tail_jump(cpu, 0xE0B7U, 0x03FBU); return cpu->ax; }
    (void)cmn_sub8(cpu, CMN_AH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x52U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x52U)), CMN_DL(cpu))));
    cpu->cx = (uint16_t)(cmn_pop(cpu));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x4FU), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x4FU)), CMN_DL(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cpu->bp = (uint16_t)(cmn_inc16(cpu, cpu->bp));
L_03e6:;
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x4F44U));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cpu->si = (uint16_t)(cmn_dec16(cpu, cpu->si));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x4EU), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x4EU)), CMN_AL(cpu))));
    cpu->sp = (uint16_t)(cmn_inc16(cpu, cpu->sp));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x4FU), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x4FU)), CMN_DL(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cpu->bp = (uint16_t)(cmn_inc16(cpu, cpu->bp));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x5055U));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x4FU), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x4FU)), CMN_DL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x4FU), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x4FU)), CMN_AL(cpu))));
    cpu->si = (uint16_t)(cmn_dec16(cpu, cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->sp));
    cpu->cx = (uint16_t)(cmn_dec16(cpu, cpu->cx));
    cpu->si = (uint16_t)(cmn_dec16(cpu, cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cmn_inc16(cpu, cpu->bp));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cpu->sp = (uint16_t)(cmn_inc16(cpu, cpu->sp));
    cmn_push(cpu, (uint16_t)(cpu->bx));
    cpu->cx = (uint16_t)(cmn_pop(cpu));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->sp));
    cpu->dx = (uint16_t)(cmn_inc16(cpu, cpu->dx));
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cpu->bp = (uint16_t)(cmn_dec16(cpu, cpu->bp));
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x43U), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x43U)), CMN_AL(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->cx));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cpu->bp = (uint16_t)(cmn_dec16(cpu, cpu->bp));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->ax = (uint16_t)(cmn_pop(cpu));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x20U), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x20U)), CMN_AL(cpu))));
    cpu->cx = (uint16_t)(cmn_inc16(cpu, cpu->cx));
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cmn_push(cpu, (uint16_t)(cpu->cx));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cpu->bp = (uint16_t)(cmn_dec16(cpu, cpu->bp));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->ax = (uint16_t)(cmn_pop(cpu));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x20U), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x20U)), CMN_AL(cpu))));
    cpu->cx = (uint16_t)(cmn_inc16(cpu, cpu->cx));
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cmn_push(cpu, (uint16_t)(cpu->cx));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cpu->bp = (uint16_t)(cmn_dec16(cpu, cpu->bp));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->ax = (uint16_t)(cmn_pop(cpu));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x20U), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0x20U)), CMN_AL(cpu))));
L_0435:;
    cpu->cx = (uint16_t)(cmn_inc16(cpu, cpu->cx));
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cmn_push(cpu, (uint16_t)(cpu->cx));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cpu->bp = (uint16_t)(cmn_dec16(cpu, cpu->bp));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->ax = (uint16_t)(cmn_pop(cpu));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x20U), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x20U)), CMN_AL(cpu))));
L_0440:;
    cpu->cx = (uint16_t)(cmn_inc16(cpu, cpu->cx));
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cmn_push(cpu, (uint16_t)(cpu->cx));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x6FU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x6FU)), CMN_CL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x73U), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x73U)), CMN_CH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(0U + 0x72U), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(0U + 0x72U)), CMN_AH(cpu))));
    cmn_misc_op(cpu, "outsw dx, word ptr [si]");
    cmn_misc_op(cpu, "insw word ptr es:[di], dx");
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x61U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x61U)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x73U), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x73U)), CMN_CH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(0U + 0x72U), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(0U + 0x72U)), CMN_AH(cpu))));
    cmn_misc_op(cpu, "outsw dx, word ptr [si]");
    cmn_misc_op(cpu, "insw word ptr es:[di], dx");
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x61U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x61U)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bp + cpu->di + 0x6DU), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bp + cpu->di + 0x6DU)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0x72U), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x72U)), CMN_AH(cpu))));
    cmn_misc_op(cpu, "outsw dx, word ptr [si]");
    if (!CMN_ZF(cpu)) { cmn_tail_jump(cpu, 0xE0B7U, 0x04DAU); return cpu->ax; }
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x72U), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x72U)), CMN_AH(cpu))));
    cmn_misc_op(cpu, "outsw dx, word ptr [si]");
    cmn_misc_op(cpu, "insw word ptr es:[di], dx");
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x61U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x61U)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bp + cpu->di + 0x6DU), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bp + cpu->di + 0x6DU)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x64U), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x64U)), CMN_CH(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x72U), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x72U)), CMN_AH(cpu))));
    cmn_misc_op(cpu, "outsw dx, word ptr [si]");
    cmn_misc_op(cpu, "insw word ptr es:[di], dx");
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x73U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x73U)), CMN_CL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(0U + 0x6FU), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(0U + 0x6FU)), CMN_CH(cpu))));
    if (CMN_ZF(cpu)) { cmn_tail_jump(cpu, 0xE0B7U, 0x04A8U); return cpu->ax; }
    if (!CMN_CF(cpu)) { cmn_tail_jump(cpu, 0xE0B7U, 0x04EFU); return cpu->ax; }
    cmn_misc_op(cpu, "outsb dx, byte ptr [si]");
    if (CMN_ZF(cpu)) { cmn_tail_jump(cpu, 0xE0B7U, 0x04ADU); return cpu->ax; }
    if (CMN_ZF(cpu)) { cmn_tail_jump(cpu, 0xE0B7U, 0x04FEU); return cpu->ax; }
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x61U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0x61U)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x65U), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x65U)), CMN_AH(cpu))));
    cmn_misc_op(cpu, "insb byte ptr es:[di], dx");
    cpu->bp = (uint16_t)(cmn_imul16_imm(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x69U)), (int16_t)25972));
    if (CMN_CF(cpu)) { cmn_tail_jump(cpu, 0xE0B7U, 0x04BEU); return cpu->ax; }
    if (CMN_CF(cpu)) { cmn_tail_jump(cpu, 0xE0B7U, 0x0510U); return cpu->ax; }
    cmn_misc_op(cpu, "insw word ptr es:[di], dx");
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_xor8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_BH(cpu))));
    cpu->ax = (uint16_t)(cmn_pop(cpu));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_xor8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_BH(cpu))));
    cpu->ax = (uint16_t)(cmn_pop(cpu));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_xor8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_DH(cpu))));
    if (CMN_SF(cpu)) goto L_04b2;
L_04b2:;
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x3430U));
    if (CMN_SF(cpu)) { cmn_tail_jump(cpu, 0xE0B7U, 0x04B7U); return cpu->ax; }
    return cpu->ax;
}

/**
 * @brief sub_E103_0000 @ E103:0000 (phys 0xE1030, 55 B, 21 insns)
 */
uint16_t sub_E103_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x1F4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1F8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si + 0x2U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1FCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si + 0x4U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x200U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si + 0x6U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E103_0037 @ E103:0037 (phys 0xE1067, 489 B, 164 insns)
 * @calls sub_E153_0000(E153:0000), sub_F5F3_0B83(F5F3:0B83), sub_E103_0000(E103:0000)
 */
uint16_t sub_E103_0037(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x001AU));
    { uint16_t _ea = (uint16_t)(0x204U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0052;
    goto L_01c7;
L_0052:;
    { uint16_t _ea = (uint16_t)(0x208U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_00d6;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_mul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x20CU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0015U);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x05U));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0032U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x001FU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1F4U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (CMN_CF(cpu)) goto L_00bb;
    { uint16_t _ea = (uint16_t)(0x1F8U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (CMN_CF(cpu)) goto L_00bb;
    { uint16_t _ea = (uint16_t)(0x1FCU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_00bb;
    { uint16_t _ea = (uint16_t)(0x200U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_00bb;
    goto L_01ee;
L_00bb:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0000U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE153U, 0x0000U); /* sub_E153_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x208U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_00d6:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x20EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x18U), (uint16_t)(cpu->dx));
L_00eb:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x1AU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_012c;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_012c;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    if (CMN_CF(cpu)) goto L_0126;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_0126;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_0126;
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    if (CMN_CF(cpu)) goto L_0126;
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x33U);
    if (CMN_ZF(cpu)) goto L_011f;
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint8_t)0x32U);
    if (!CMN_ZF(cpu)) goto L_0126;
L_011f:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    goto L_00eb;
L_0126:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint16_t)0x000AU)));
    goto L_00eb;
L_012c:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0173;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x1AU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x20CU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0015U);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U))));
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x05U));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x20CU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0015U);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U))));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x05U));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    cpu->ax = (uint16_t)(cmn_dec16(cpu, cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF5F3U, 0x0B83U); /* sub_F5F3_0B83 */
    goto L_01a2;
L_0173:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0002U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_mul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x20CU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0015U);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x05U));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x16U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0032U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x12U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x14U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x001FU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x10U), (uint16_t)(cpu->ax));
L_01a2:;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE103U, 0x0000U); /* sub_E103_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE153U, 0x0000U); /* sub_E153_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x208U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
    goto L_01ee;
L_01c7:;
    { uint16_t _ea = (uint16_t)(0x208U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_01ee;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)((uint16_t)0x0000U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x16U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE153U, 0x0000U); /* sub_E153_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x208U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_01ee:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    { uint16_t _tmp = cpu->sp; cpu->sp = (uint16_t)(cpu->ax); cpu->ax = (uint16_t)(_tmp); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_sbb8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x618U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x618U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x818U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x818U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si - 0x7E8U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si - 0x7E8U)), CMN_DL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0xD8U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x3218U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x3218U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)0xD803U, (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)0xD803U), CMN_DL(cpu))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_sub8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_E125_0000 @ E125:0000 (phys 0xE1250, 154 B, 54 insns)
 * @calls dbg_8def_0000(8DEF:0000), switch_ram_bank(EFEB:0618), switch_rom_bank(EFEB:0638)
 */
uint16_t sub_E125_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
L_0008:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x10U), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)), (uint16_t)0x0001U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x12U), (uint16_t)(cmn_sbb16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)), (uint16_t)0x0000U)));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->dx));
    if (CMN_ZF(cpu)) goto L_0094;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x8DEFU, 0x0000U); /* dbg_8def_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0008U);
    if (CMN_CF(cpu)) goto L_003c;
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_0062;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if (!CMN_CF(cpu)) goto L_0062;
L_003c:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0618U); /* switch_ram_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x14U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x14U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0618U); /* switch_ram_bank */
    goto L_0086;
L_0062:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x14U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x14U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)))));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->es, (uint16_t)(cpu->si))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
L_0086:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0001U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xCU), (uint16_t)(cmn_adc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0000U)));
    goto L_0008;
L_0094:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E125_009A @ E125:009A (phys 0xE12EA, 156 B, 54 insns)
 * @calls dbg_8def_0000(8DEF:0000), switch_ram_bank(EFEB:0618), switch_rom_bank(EFEB:0638)
 */
uint16_t sub_E125_009A(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
L_00a2:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x10U), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)), (uint16_t)0x0001U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x12U), (uint16_t)(cmn_sbb16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)), (uint16_t)0x0000U)));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->dx));
    if (CMN_ZF(cpu)) goto L_0130;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x8DEFU, 0x0000U); /* dbg_8def_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0008U);
    if (CMN_CF(cpu)) goto L_00d6;
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_00fd;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if (!CMN_CF(cpu)) goto L_00fd;
L_00d6:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0618U); /* switch_ram_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x14U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x14U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)), (uint16_t)0x0002U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0618U); /* switch_ram_bank */
    goto L_0122;
L_00fd:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0x14U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x14U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)), (uint16_t)0x0002U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
L_0122:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0002U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xCU), (uint16_t)(cmn_adc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0000U)));
    goto L_00a2;
L_0130:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E125_0136 @ E125:0136 (phys 0xE1386, 141 B, 50 insns)
 * @calls dbg_8def_0000(8DEF:0000), switch_ram_bank(EFEB:0618), switch_rom_bank(EFEB:0638)
 */
uint16_t sub_E125_0136(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
L_013e:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x10U), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)), (uint16_t)0x0001U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x12U), (uint16_t)(cmn_sbb16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)), (uint16_t)0x0000U)));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->dx));
    if (CMN_ZF(cpu)) goto L_01bd;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x8DEFU, 0x0000U); /* dbg_8def_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0008U);
    if (CMN_CF(cpu)) goto L_0172;
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_0192;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if (!CMN_CF(cpu)) goto L_0192;
L_0172:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0618U); /* switch_ram_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0618U); /* switch_ram_bank */
    goto L_01b0;
L_0192:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)(CMN_AL(cpu)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
L_01b0:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0001U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xCU), (uint16_t)(cmn_adc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0000U)));
    goto L_013e;
L_01bd:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E125_01C3 @ E125:01C3 (phys 0xE1413, 141 B, 50 insns)
 * @calls dbg_8def_0000(8DEF:0000), switch_ram_bank(EFEB:0618), switch_rom_bank(EFEB:0638)
 */
uint16_t sub_E125_01C3(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
L_01cb:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x10U), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)), (uint16_t)0x0001U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0x12U), (uint16_t)(cmn_sbb16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)), (uint16_t)0x0000U)));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->dx));
    if (CMN_ZF(cpu)) goto L_024a;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x8DEFU, 0x0000U); /* dbg_8def_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0008U);
    if (CMN_CF(cpu)) goto L_01ff;
    if ((!CMN_CF(cpu) && !CMN_ZF(cpu))) goto L_021f;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0000U);
    if (!CMN_CF(cpu)) goto L_021f;
L_01ff:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0618U); /* switch_ram_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0618U); /* switch_ram_bank */
    goto L_023d;
L_021f:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
L_023d:;
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xAU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)), (uint16_t)0x0002U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + 0xCU), (uint16_t)(cmn_adc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0000U)));
    goto L_01cb;
L_024a:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E14A_0000 @ E14A:0000 (phys 0xE14A0, 144 B, 51 insns)
 * @calls sub_E091_0127(E091:0127), sub_E0B7_005E(E0B7:005E), sub_F0BB_032A(F0BB:032A)
 */
uint16_t sub_E14A_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x66U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x64U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE091U, 0x0127U); /* sub_E091_0127 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x4U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x4U)), (uint8_t)0xFEU);
    if (!CMN_ZF(cpu)) goto L_0036;
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x6U)), (uint8_t)0x03U);
    if (CMN_ZF(cpu)) goto L_0050;
L_0036:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x66U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x64U))));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE0B7U, 0x005EU); /* sub_E0B7_005E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_0050:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF0BBU, 0x032AU); /* sub_F0BB_032A */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_push(cpu, (uint16_t)((uint16_t)0x4A00U));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && CMN_ZF(cpu)) { cmn_tail_jump(cpu, 0xE14AU, 0x00ADU); return cpu->ax; }
    cmn_push(cpu, (uint16_t)(cpu->bx));
    cpu->bp = (uint16_t)(cmn_dec16(cpu, cpu->bp));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cmn_misc_op(cpu, "popaw");
    cmn_misc_op(cpu, "arpl word ptr [bp + di + 0x20], bp");
    (void)cmn_sub8(cpu, CMN_AH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)));
    if (CMN_SF(cpu)) { cmn_tail_jump(cpu, 0xE14AU, 0x00E5U); return cpu->ax; }
    cmn_misc_op(cpu, "arpl word ptr gs:[si + 0x65], si");
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x73U), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x73U)), CMN_AH(cpu))));
    if (!CMN_SF(cpu)) { cmn_tail_jump(cpu, 0xE14AU, 0x009FU); return cpu->ax; }
    cmn_misc_op(cpu, "popaw");
    cmn_misc_op(cpu, "arpl word ptr [bp + di], bp");
    return cpu->ax;
}

/**
 * @brief sub_E153_0000 @ E153:0000 (phys 0xE1530, 303 B, 111 insns)
 * @calls ipc_send_msg(F2EB:029D), sub_F2EB_0000(F2EB:0000), sub_E0B7_005E(E0B7:005E)
 */
uint16_t sub_E153_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0026U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0xAU)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_0016;
    goto L_0129;
L_0016:;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x1FU)))); return cpu->ax;
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x2900U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->di)), cpu->bp)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cpu->ax));
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    cmn_near_call(cpu, 0xE153U, 0x002CU); /* near_e153_002c */
    { uint16_t _ea = (uint16_t)(0x154U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x16U), (uint16_t)(cpu->ax));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->cs, (uint16_t)(0x158U))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x14U), (uint8_t)(CMN_AL(cpu)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_004c;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->cs, (uint16_t)(0x159U))));
    goto L_0085;
L_004c:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x4U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x6U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_0075;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->cs, (uint16_t)(0x15AU))));
    goto L_0085;
L_0075:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x8U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0002U);
    if (!CMN_ZF(cpu)) goto L_0088;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->cs, (uint16_t)(0x15BU))));
L_0085:;
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x13U), (uint8_t)(CMN_AL(cpu)));
L_0088:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0018U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x18U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0xF004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x029DU); /* ipc_send_msg */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)((uint16_t)0x0010U));
L_00aa:;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0008U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x20U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x154U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF2EBU, 0x0000U); /* sub_F2EB_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x22U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_00e4;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x26U), (uint16_t)(cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x26U)), (uint16_t)0x0001U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x24U), (uint16_t)(cmn_sbb16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x24U)), (uint16_t)0x0000U)));
    cpu->dx = (uint16_t)(cmn_or16(cpu, cpu->dx, cpu->dx));
    if (CMN_SF(cpu)) goto L_00e4;
    if (!CMN_ZF(cpu)) goto L_00aa;
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_00aa;
L_00e4:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x22U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0103;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x15EU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x15CU))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE0B7U, 0x005EU); /* sub_E0B7_005E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_0103:;
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1CU)), (uint8_t)0xFEU);
    if (!CMN_ZF(cpu)) goto L_010f;
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x1AU)), (uint8_t)0x03U);
    if (CMN_ZF(cpu)) goto L_0129;
L_010f:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x15EU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x15CU))));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE0B7U, 0x005EU); /* sub_E0B7_005E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
L_0129:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E153_012F @ E153:012F (phys 0xE165F, 81 B, 38 insns)
 * @calls sub_F2EB_0549(F2EB:0549)
 */
uint16_t sub_E153_012F(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x001EU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x004EU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF2EBU, 0x0549U); /* sub_F2EB_0549 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x154U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di - 0x1E8U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di - 0x1E8U)), CMN_DL(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->es));
    cpu->es = (uint16_t)(cmn_pop(cpu));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1U), (uint8_t)(cmn_or8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1U)), CMN_AH(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->bx));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && CMN_ZF(cpu)) { cmn_tail_jump(cpu, 0xE153U, 0x01A5U); return cpu->ax; }
    cmn_push(cpu, (uint16_t)(cpu->bx));
    cpu->bp = (uint16_t)(cmn_dec16(cpu, cpu->bp));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    if (CMN_ZF(cpu)) { cmn_tail_jump(cpu, 0xE153U, 0x01D5U); return cpu->ax; }
    if (!CMN_ZF(cpu)) { cmn_tail_jump(cpu, 0xE153U, 0x01CBU); return cpu->ax; }
    cmn_push(cpu, (uint16_t)((uint16_t)0x3A20U));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0x78U), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x78U)), CMN_AH(cpu))));
    if (CMN_OF(cpu)) { cmn_tail_jump(cpu, 0xE153U, 0x01D5U); return cpu->ax; }
    cmn_misc_op(cpu, "arpl word ptr [si + 0x65], si");
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x73U), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x73U)), CMN_AH(cpu))));
    if (!CMN_SF(cpu)) { cmn_tail_jump(cpu, 0xE153U, 0x0199U); return cpu->ax; }
    cmn_misc_op(cpu, "popaw");
    cmn_misc_op(cpu, "arpl word ptr [bp + di], bp");
    return cpu->ax;
}

/**
 * @brief post_rom_cksum_lo @ E16B:0000 (phys 0xE16B0, 71 B, 33 insns)
 * @calls sub_E1D4_0000(E1D4:0000), sub_E1D4_012E(E1D4:012E)
 */
uint16_t post_rom_cksum_lo(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0xE000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE1D4U, 0x0000U); /* sub_E1D4_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!CMN_ZF(cpu)) goto L_0043;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x00FAU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0xE000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE1D4U, 0x012EU); /* sub_E1D4_012E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_0043:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_rom_loc_lo @ E16B:0047 (phys 0xE16F7, 71 B, 33 insns)
 * @calls sub_E1D4_0000(E1D4:0000), sub_E1D4_012E(E1D4:012E)
 */
uint16_t post_rom_loc_lo(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0xE000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE1D4U, 0x0000U); /* sub_E1D4_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!CMN_ZF(cpu)) goto L_008a;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x00FBU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0xE000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE1D4U, 0x012EU); /* sub_E1D4_012E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_008a:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_bank_rom_loc_lo @ E16B:008E (phys 0xE173E, 69 B, 33 insns)
 * @calls sub_E1D4_0000(E1D4:0000), sub_E1D4_012E(E1D4:012E)
 */
uint16_t post_bank_rom_loc_lo(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x8000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE1D4U, 0x0000U); /* sub_E1D4_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!CMN_ZF(cpu)) goto L_00cf;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0099U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x8000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000DU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE1D4U, 0x012EU); /* sub_E1D4_012E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_00cf:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_bank_rom_cksum_lo @ E16B:00D3 (phys 0xE1783, 77 B, 33 insns)
 * @calls sub_E1D4_0000(E1D4:0000), sub_E1D4_012E(E1D4:012E)
 */
uint16_t post_bank_rom_cksum_lo(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x8000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE1D4U, 0x0000U); /* sub_E1D4_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!CMN_ZF(cpu)) goto L_0114;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0098U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x8000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE1D4U, 0x012EU); /* sub_E1D4_012E */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
L_0114:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_rom_cksum_hi @ E17D:0000 (phys 0xE17D0, 67 B, 31 insns)
 * @calls sub_E1D4_0000(E1D4:0000), sub_E1D4_0092(E1D4:0092)
 */
uint16_t post_rom_cksum_hi(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0xE000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE1D4U, 0x0000U); /* sub_E1D4_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!CMN_ZF(cpu)) goto L_003f;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0xE000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE1D4U, 0x0092U); /* sub_E1D4_0092 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_003f:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_rom_loc_hi @ E17D:0043 (phys 0xE1813, 67 B, 31 insns)
 * @calls sub_E1D4_0000(E1D4:0000), sub_E1D4_0092(E1D4:0092)
 */
uint16_t post_rom_loc_hi(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0xE000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE1D4U, 0x0000U); /* sub_E1D4_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!CMN_ZF(cpu)) goto L_0082;
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0xE000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE1D4U, 0x0092U); /* sub_E1D4_0092 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_0082:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_bank_rom_loc_hi @ E17D:0086 (phys 0xE1856, 65 B, 31 insns)
 * @calls sub_E1D4_0000(E1D4:0000), sub_E1D4_0092(E1D4:0092)
 */
uint16_t post_bank_rom_loc_hi(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x8000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE1D4U, 0x0000U); /* sub_E1D4_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!CMN_ZF(cpu)) goto L_00c3;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x8000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE1D4U, 0x0092U); /* sub_E1D4_0092 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_00c3:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_bank_rom_cksum_hi @ E17D:00C7 (phys 0xE1897, 73 B, 31 insns)
 * @calls sub_E1D4_0000(E1D4:0000), sub_E1D4_0092(E1D4:0092)
 */
uint16_t post_bank_rom_cksum_hi(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x8000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE1D4U, 0x0000U); /* sub_E1D4_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (!CMN_ZF(cpu)) goto L_0104;
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x8000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xE1D4U, 0x0092U); /* sub_E1D4_0092 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_0104:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E18E_0000 @ E18E:0000 (phys 0xE18E0, 33 B, 14 insns)
 * @calls b1_8550_0000(8550:0000)
 */
uint16_t sub_E18E_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x444U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x442U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0x8550U, 0x0000U); /* b1_8550_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E18E_0021 @ E18E:0021 (phys 0xE1901, 276 B, 108 insns)
 * @calls io_out8(E07F:0000), io_in8_u16ptr(E080:0000), sub_F7FE_0000(F7FE:0000)
 */
uint16_t sub_E18E_0021(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00B0U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0064U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x8020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0080U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
L_008b:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x2E2CU);
    if (!CMN_CF(cpu)) goto L_0094;
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    goto L_008b;
L_0094:;
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x00D8U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE080U, 0x0000U); /* io_in8_u16ptr */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3104U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE080U, 0x0000U); /* io_in8_u16ptr */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x00B0U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x8020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x08U));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x57C4U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x5804U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x57E4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7FEU, 0x0000U); /* sub_F7FE_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0020U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_012f;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_012f:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief post_rom_wait_states @ E18E:0135 (phys 0xE1A15, 376 B, 129 insns)
 * @calls io_in8_u16ptr(E080:0000), io_in8_ptr(E07E:0000), io_out16(E07D:0000)
 */
uint16_t post_rom_wait_states(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x8040U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE080U, 0x0000U); /* io_in8_u16ptr */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)((uint16_t)0x8040U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0095U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)((uint16_t)0x0095U));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x0080U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0080U);
    if (CMN_ZF(cpu)) goto L_018e;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0080U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x0080U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_018e:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x0040U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0040U);
    if (!CMN_ZF(cpu)) goto L_01b8;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_01b8;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0000U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x0040U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_01b8:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x0030U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0030U);
    if (CMN_ZF(cpu)) goto L_01ca;
    (void)cmn_and16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x0030U);
    if (!CMN_ZF(cpu)) goto L_01e9;
L_01ca:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_01e9;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x33U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x0010U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x0030U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_01e9:;
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07EU, 0x0000U); /* io_in8_ptr */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)((uint16_t)0x0000U));
L_01fe:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)), (uint16_t)0x0004U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0207;
    goto L_0293;
L_0207:;
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x446U))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07DU, 0x0000U); /* io_out16 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x7U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07EU, 0x0000U); /* io_in8_ptr */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x7U), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x7U)), (uint8_t)0x0FU)));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x4U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x8040U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE080U, 0x0000U); /* io_in8_u16ptr */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cmn_and16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)), (uint16_t)0x000FU)));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x446U)));
    if (!CMN_ZF(cpu)) goto L_0266;
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x7U))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x446U)));
    if (CMN_ZF(cpu)) goto L_028d;
L_0266:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_028d;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x34U));
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->si = (uint16_t)(cmn_shl16(cpu, cpu->si, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->si + 0x446U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
L_028d:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)))));
    goto L_01fe;
L_0293:;
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, (uint16_t)0x000FU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07DU, 0x0000U); /* io_out16 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E18E_02AD @ E18E:02AD (phys 0xE1B8D, 31 B, 16 insns)
 * @calls sub_E1D4_01E6(E1D4:01E6)
 */
uint16_t sub_E18E_02AD(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x3000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0xBFFEU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE1D4U, 0x01E6U); /* sub_E1D4_01E6 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E18E_02CC @ E18E:02CC (phys 0xE1BAC, 404 B, 145 insns)
 * @calls post_hw_8538_0000(8538:0000), post_hw_8535_0000(8535:0000), post_hw_8553_0000(8553:0000), memcpy_ds(F9A4:0000)
 */
uint16_t sub_E18E_02CC(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0010U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->ax = (uint16_t)((uint16_t)0x8000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x2C00U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0x8538U, 0x0000U); /* post_hw_8538_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di)), (uint8_t)0x30U);
    if (CMN_ZF(cpu)) goto L_02f9;
    goto L_043b;
L_02f9:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
L_02fe:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0003U);
    if (CMN_CF(cpu)) goto L_0307;
    goto L_043b;
L_0307:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0001U);
    if (CMN_ZF(cpu)) goto L_0310;
    goto L_0398;
L_0310:;
    cpu->ax = (uint16_t)((uint16_t)0x1C00U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x44EU))));
    cpu->ax = (uint16_t)((uint16_t)0x2C00U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x456U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x454U))));
    cmn_far_call(cpu, 0x8535U, 0x0000U); /* post_hw_8535_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x44EU))));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x456U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x454U))));
    cmn_far_call(cpu, 0x8538U, 0x0000U); /* post_hw_8538_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)((uint16_t)0xE400U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x44EU))));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x456U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x454U))));
    cpu->ax = (uint16_t)((uint16_t)0x2C00U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0x8535U, 0x0000U); /* post_hw_8535_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    goto L_0416;
L_0398:;
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x44EU))));
    cpu->ax = (uint16_t)((uint16_t)0x2C00U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x456U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x454U))));
    cmn_far_call(cpu, 0x8553U, 0x0000U); /* post_hw_8553_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x44EU))));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x456U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x454U))));
    cmn_far_call(cpu, 0x8538U, 0x0000U); /* post_hw_8538_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x44EU))));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x456U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x454U))));
    cpu->ax = (uint16_t)((uint16_t)0x2C00U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0000U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0x8553U, 0x0000U); /* post_hw_8553_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
L_0416:;
    (void)cmn_sub8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x10U)), (uint8_t)0x31U);
    if (!CMN_ZF(cpu)) goto L_0435;
    cpu->ax = (uint16_t)((uint16_t)0x000EU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x10U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xF9A4U, 0x0000U); /* memcpy_ds */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_043b;
L_0435:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)))));
    goto L_02fe;
L_043b:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->di)))); return cpu->ax;
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0x1E1U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0x1E1U)), CMN_CL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_CL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), (uint8_t)0x80U)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_adc8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_E1D4_0000 @ E1D4:0000 (phys 0xE1D40, 146 B, 53 insns)
 * @calls switch_rom_bank(EFEB:0638), sub_E061_0000(E061:0000)
 */
uint16_t sub_E1D4_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000EU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)((uint16_t)0x0000U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, (uint16_t)0x0008U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cmn_far_call(cpu, 0xE061U, 0x0000U); /* sub_E061_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)((uint16_t)0x00FFU));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->ax = (uint16_t)(cmn_xor16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x9U)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x00FFU);
    if (CMN_ZF(cpu)) goto L_008c;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
L_008c:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E1D4_0092 @ E1D4:0092 (phys 0xE1DD2, 156 B, 59 insns)
 * @calls switch_rom_bank(EFEB:0638), fletcher16_rom_chip(E201:0004), sub_E061_0000(E061:0000)
 */
uint16_t sub_E1D4_0092(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000EU));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_far_call(cpu, 0xE201U, 0x0004U); /* fletcher16_rom_chip */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cpu->ax = (uint16_t)(cmn_inc16(cpu, cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    cpu->si = (uint16_t)(cpu->ax);
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    CMN_SET_LO(cpu->cx, (uint8_t)((uint8_t)0x08U));
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)(CMN_CL(cpu))));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->si));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_far_call(cpu, 0xE061U, 0x0000U); /* sub_E061_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    if (CMN_ZF(cpu)) goto L_0128;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
L_0128:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E1D4_012E @ E1D4:012E (phys 0xE1E6E, 184 B, 72 insns)
 * @calls switch_rom_bank(EFEB:0638)
 */
uint16_t sub_E1D4_012E(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U))));
    cmn_far_call(cpu, 0xEFEBU, 0x0638U); /* switch_rom_bank */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di - 0x8U))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    cmn_misc_op(cpu, "cdq");
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di - 0x6U))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    cmn_misc_op(cpu, "cdq");
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->cx = (uint16_t)((uint16_t)0x0008U);
L_0168:;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->dx = (uint16_t)(cmn_rcl16(cpu, cpu->dx, (uint8_t)((uint16_t)0x0001U)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U)) goto L_0168;
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cpu->dx = (uint16_t)(cmn_or16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di - 0x4U))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    cmn_misc_op(cpu, "cdq");
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x6U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cpu->cx = (uint16_t)((uint16_t)0x0008U);
L_0192:;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->dx = (uint16_t)(cmn_rcl16(cpu, cpu->dx, (uint8_t)((uint16_t)0x0001U)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U)) goto L_0192;
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU))));
    cpu->dx = (uint16_t)(cmn_or16(cpu, cpu->dx, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x8U))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    if (CMN_ZF(cpu)) goto L_01d5;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x32U));
L_01d5:;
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
 * @brief sub_E1D4_01E6 @ E1D4:01E6 (phys 0xE1F26, 238 B, 82 insns)
 * @calls sub_E061_0000(E061:0000)
 */
uint16_t sub_E1D4_01E6(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000EU));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_far_call(cpu, 0xE061U, 0x0000U); /* sub_E061_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x1U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x3U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x2D0U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si + 0x1EU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si + 0x1EU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x30U));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp + 0xEU));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->dx = (uint16_t)(cmn_pop(cpu));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)((uint16_t)0x0000U));
L_0238:;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)), (uint16_t)0x0010U);
    if (CMN_CF(cpu)) goto L_0241;
    goto L_02c1;
L_0241:;
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xEU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->si = (uint16_t)(cmn_shl16(cpu, cpu->si, (uint8_t)((uint16_t)0x0001U)));
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cmn_rd16(cpu->cs, (uint16_t)(0x2D0U))));
    cpu->es = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x2D2U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x2D0U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x2D2U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xCU), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->si = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->es = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->si); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xCU)));
    if (CMN_ZF(cpu)) goto L_02bb;
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_02bb;
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)));
    cpu->si = (uint16_t)(cmn_shl16(cpu, cpu->si, (uint8_t)((uint16_t)0x0001U)));
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cmn_rd16(cpu->cs, (uint16_t)(0x2D0U))));
    cpu->es = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x2D2U)));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x5U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(cpu->bp - 0x8U); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->di); cpu->si = (uint16_t)(cmn_rd16(cpu->ds, _ea)); cpu->es = cmn_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x9U), (uint16_t)(cpu->ax));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di), (uint8_t)((uint8_t)0x31U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
L_02bb:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0xAU)))));
    goto L_0238;
L_02c1:;
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xEU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AH(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_E206_0000 @ E206:0000 (phys 0xE2060, 103 B, 40 insns)
 * @calls io_in8_u16ptr(E080:0000), io_out8(E07F:0000)
 */
uint16_t sub_E206_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x862U))));
    cmn_far_call(cpu, 0xE080U, 0x0000U); /* io_in8_u16ptr */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)), (uint16_t)0x0001U);
    if (!CMN_ZF(cpu)) goto L_0039;
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x7FEU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x800U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    goto L_0046;
L_0039:;
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x852U)));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
L_0046:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x862U))));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E206_0067 @ E206:0067 (phys 0xE20C7, 55 B, 23 insns)
 */
uint16_t sub_E206_0067(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->si = (uint16_t)((uint16_t)0x0020U);
L_006f:;
    (void)cmn_sub16(cpu, cpu->si, (uint16_t)0x0100U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_009a;
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->cs, (uint16_t)(0x802U))));
    cpu->es = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x804U)));
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x806U)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x808U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    goto L_006f;
L_009a:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E206_009E @ E206:009E (phys 0xE20FE, 81 B, 32 insns)
 * @calls io_out8(E07F:0000), io_in8_u16ptr(E080:0000)
 */
uint16_t sub_E206_009E(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->cs, (uint16_t)(cpu->di + 0x868U))));
    CMN_SET_HI(cpu->ax, (uint8_t)(cmn_sub8(cpu, CMN_AH(cpu), CMN_AH(cpu))));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x86CU))));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->di + 0x86CU))));
    cmn_far_call(cpu, 0xE080U, 0x0000U); /* io_in8_u16ptr */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x7FEU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x800U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->ax = (uint16_t)(cmn_and16(cpu, cpu->ax, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U))));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E206_00EF @ E206:00EF (phys 0xE214F, 620 B, 52 insns)
 */
uint16_t sub_E206_00EF(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->si = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->bx = (uint16_t)(cpu->si);
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_shl16(cpu, cpu->bx, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->cs, (uint16_t)(0x802U))));
    cpu->es = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x804U)));
    { uint16_t _ea = (uint16_t)(cpu->bx); cpu->di = (uint16_t)(cmn_rd16(cpu->es, _ea)); cpu->ds = cmn_rd16(cpu->es, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    { uint16_t _ea = (uint16_t)(0x80AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di + 0x2U), (uint16_t)(cpu->dx));
    { uint16_t _ea = (uint16_t)(0x80EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x00FFU));
    { uint16_t _ea = (uint16_t)(0x812U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->si));
    cpu->ax = (uint16_t)(cpu->si);
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, (uint16_t)0x0022U));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x001CU);
    if ((CMN_CF(cpu) || CMN_ZF(cpu))) goto L_0136;
    cmn_tail_jump(cpu, 0xE206U, 0x0335U); return cpu->ax;
L_0136:;
    cpu->ax = (uint16_t)(cmn_shl16(cpu, cpu->ax, (uint8_t)((uint16_t)0x0001U)));
    cpu->bx = (uint16_t)(cpu->ax);
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0x13FU)))); return cpu->ax;
    if (!CMN_SF(cpu)) { cmn_tail_jump(cpu, 0xE206U, 0x0142U); return cpu->ax; }
    cpu->ax = (uint16_t)(cmn_xor16(cpu, cpu->ax, (uint16_t)0xD903U));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->si)));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x2U))));
    cpu->ax = (uint16_t)(cmn_xor16(cpu, cpu->ax, (uint16_t)0x9903U));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di - 0x27FEU)))));
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cpu->di));
    CMN_SET_HI(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cpu->cx));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), cpu->si)));
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->si = (uint16_t)(cmn_add16(cpu, cpu->si, cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cpu->bx = (uint16_t)(cmn_add16(cpu, cpu->bx, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->di - 0x46FFU))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x2U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x2U)), cpu->di)));
    cpu->ax = (uint16_t)(cmn_xor16(cpu, cpu->ax, (uint16_t)0x1903U));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di)))));
    CMN_SET_LO(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DL(cpu), cmn_rd8(cpu->ds, (uint16_t)0x8B03U))));
    return cpu->ax;
}

/**
 * @brief sub_E206_035B @ E206:035B (phys 0xE23BB, 45 B, 19 insns)
 */
uint16_t sub_E206_035B(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->di = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_shl16(cpu, cpu->di, (uint8_t)((uint16_t)0x0001U)));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x802U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x804U)));
    { uint16_t _ea = (uint16_t)(cpu->di); cpu->si = (uint16_t)(cmn_rd16(cpu->ds, _ea)); cpu->es = cmn_rd16(cpu->ds, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x80AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x2U)));
    cmn_wr16(cpu->es, (uint16_t)(cpu->si), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->es, (uint16_t)(cpu->si + 0x2U), (uint16_t)(cpu->dx));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E206_0388 @ E206:0388 (phys 0xE23E8, 57 B, 26 insns)
 * @calls io_out8(E07F:0000)
 */
uint16_t sub_E206_0388(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0900U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0400U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E206_03C1 @ E206:03C1 (phys 0xE2421, 76 B, 33 insns)
 * @calls io_out8(E07F:0000), io_in8_u16ptr(E080:0000)
 */
uint16_t sub_E206_03C1(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x812U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x80EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0034U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE080U, 0x0000U); /* io_in8_u16ptr */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0900U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E206_040D @ E206:040D (phys 0xE246D, 72 B, 30 insns)
 * @calls io_out8(E07F:0000)
 */
uint16_t sub_E206_040D(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x812U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x80EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0070U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0900U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0400U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E206_0455 @ E206:0455 (phys 0xE24B5, 72 B, 30 insns)
 * @calls io_out8(E07F:0000)
 */
uint16_t sub_E206_0455(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x812U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x80EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x00B0U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0900U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0400U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E206_049D @ E206:049D (phys 0xE24FD, 56 B, 24 insns)
 * @calls io_out8(E07F:0000)
 */
uint16_t sub_E206_049D(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x812U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x80EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x00E0U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3302U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0900U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E206_04D5 @ E206:04D5 (phys 0xE2535, 72 B, 30 insns)
 * @calls io_out8(E07F:0000)
 */
uint16_t sub_E206_04D5(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x812U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x80EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0018U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0A00U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0900U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E206_051D @ E206:051D (phys 0xE257D, 92 B, 39 insns)
 * @calls io_out8(E07F:0000), io_in8_ptr(E07E:0000)
 */
uint16_t sub_E206_051D(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4206U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07EU, 0x0000U); /* io_in8_ptr */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    { uint16_t _ea = (uint16_t)(0x812U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x80EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0900U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0400U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E206_0579 @ E206:0579 (phys 0xE25D9, 92 B, 39 insns)
 * @calls io_in8_ptr(E07E:0000), io_out8(E07F:0000)
 */
uint16_t sub_E206_0579(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x6106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07EU, 0x0000U); /* io_in8_ptr */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0040U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x812U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x80EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0900U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0400U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E206_05D5 @ E206:05D5 (phys 0xE2635, 56 B, 24 insns)
 * @calls io_out8(E07F:0000)
 */
uint16_t sub_E206_05D5(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x812U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x80EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x000CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x6206U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0900U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E206_060D @ E206:060D (phys 0xE266D, 76 B, 33 insns)
 * @calls io_in8_u16ptr(E080:0000), io_out8(E07F:0000)
 */
uint16_t sub_E206_060D(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x812U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x80EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x2U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4100U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE080U, 0x0000U); /* io_in8_u16ptr */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0900U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0400U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E206_0659 @ E206:0659 (phys 0xE26B9, 81 B, 32 insns)
 * @calls wca_diag_set_ctrl_bit(894C:00FF), io_out8(E07F:0000)
 */
uint16_t sub_E206_0659(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x84EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x812U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x80EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0003U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0900U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E206_06AA @ E206:06AA (phys 0xE270A, 72 B, 30 insns)
 * @calls wca_diag_set_ctrl_bit(894C:00FF), io_out8(E07F:0000)
 */
uint16_t sub_E206_06AA(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x812U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x80EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0900U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E206_06F2 @ E206:06F2 (phys 0xE2752, 72 B, 30 insns)
 * @calls wca_diag_set_ctrl_bit(894C:00FF), io_out8(E07F:0000)
 */
uint16_t sub_E206_06F2(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x812U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x80EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0002U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0x894CU, 0x00FFU); /* wca_diag_set_ctrl_bit */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0900U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E206_073A @ E206:073A (phys 0xE279A, 104 B, 44 insns)
 * @calls sub_E206_0000(E206:0000), io_out8(E07F:0000)
 */
uint16_t sub_E206_073A(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    { uint16_t _ea = (uint16_t)(0x812U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x80EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE206U, 0x0000U); /* sub_E206_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0004U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0001U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE206U, 0x0000U); /* sub_E206_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x203CU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0900U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0200U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E206_07A2 @ E206:07A2 (phys 0xE2802, 462 B, 82 insns)
 * @calls io_out8(E07F:0000), io_in8_ptr(E07E:0000)
 */
uint16_t sub_E206_07A2(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x812U); cpu->si = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->es = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    { uint16_t _ea = (uint16_t)(0x80EU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->es, (uint16_t)(cpu->si)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3720U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x1U));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x3720U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07EU, 0x0000U); /* io_in8_ptr */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0900U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->ax = (uint16_t)((uint16_t)0x0020U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x0400U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE07FU, 0x0000U); /* io_out8 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_and8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), (uint8_t)0x22U)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), (uint8_t)0x00U)));
    { uint16_t _tmp = cpu->cx; cpu->cx = (uint16_t)(cpu->ax); cpu->ax = (uint16_t)(_tmp); }
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U)) goto L_0813;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AL(cpu), (uint8_t)0x02U)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
L_0813:;
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AL(cpu), (uint8_t)0x00U)));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0xE2U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0xE2U)), CMN_CL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0xE2U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0xE2U)), CMN_CL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0xE2U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0xE2U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0xE2U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0xE2U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0xE2U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0xE2U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0xE2U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0xE2U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->di + 0xE2U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0xE2U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + 0xE2U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + 0xE2U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0xE2U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0xE2U)), CMN_DL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0xE2U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0xE2U)), CMN_BL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0xE2U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0xE2U)), CMN_BL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0xE2U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si + 0xE2U)), CMN_BL(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0xE2U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->di + 0xE2U)), CMN_BL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si + 0x6E2U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si + 0x6E2U)), CMN_BL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_sbb8(cpu, CMN_AL(cpu), (uint8_t)0xFEU)));
    CMN_SET_HI(cpu->cx, (uint8_t)(cmn_add8(cpu, CMN_CH(cpu), CMN_BH(cpu))));
    CMN_SET_LO(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BL(cpu), CMN_BH(cpu))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_DH(cpu))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_CH(cpu))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_BL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0x7F00U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0x7F00U)), CMN_BH(cpu))));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), CMN_AL(cpu))));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint16_t)(cmn_or16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), cpu->ax)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x0AU)));
    CMN_SET_LO(cpu->cx, (uint8_t)(cmn_or8(cpu, CMN_CL(cpu), cmn_rd8(cpu->ss, (uint16_t)(cpu->bp + cpu->si)))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint16_t)(cmn_or16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), cpu->ax)));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)))));
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0xFFU)));
    return cpu->ax;
}

/**
 * @brief sub_E29D_0000 @ E29D:0000 (phys 0xE29D0, 138 B, 59 insns)
 * @calls sub_E29D_008A(E29D:008A), sub_E2C3_0000(E2C3:0000), sub_E2DA_0000(E2DA:0000)
 */
uint16_t sub_E29D_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x000AU));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0xAU), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x8U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint8_t)(CMN_AL(cpu)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x10U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x12U)));
    cmn_wr8(cpu->ss, (uint16_t)(cpu->bp - 0x1U), (uint8_t)(CMN_AL(cpu)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x14U)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x6U), (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU)));
    cpu->bx = (uint16_t)((uint16_t)0x0040U);
    cpu->cx = (uint16_t)((uint16_t)0x0006U);
L_0035:;
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    cpu->bx = (uint16_t)(cmn_inc16(cpu, cpu->bx));
    (void)cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(cpu->bx)));
    cpu->cx = (uint16_t)(cpu->cx - 1U); if ((cpu->cx != 0U) && !CMN_ZF(cpu)) goto L_0035;
    if (!CMN_ZF(cpu)) goto L_005a;
    cmn_indirect_jmp(cpu, (uint32_t)(cmn_rd16(cpu->cs, (uint16_t)(cpu->bx + 0xCU)))); return cpu->ax;
    { uint16_t _tmp = cpu->bx; cpu->bx = (uint16_t)(cpu->ax); cpu->ax = (uint16_t)(_tmp); }
    cpu->dx = (uint16_t)(cmn_add16(cpu, cpu->dx, cpu->ax));
    cpu->cx = (uint16_t)(cmn_add16(cpu, cpu->cx, cpu->cx));
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cpu->cx));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cpu->dx));
    cpu->cx = (uint16_t)(cmn_add16(cpu, cpu->cx, cpu->dx));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->si), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->si)), cpu->bp)));
    cmn_push(cpu, (uint16_t)((uint16_t)0x0000U));
    cmn_push(cpu, (uint16_t)((uint16_t)0x0000U));
    cmn_push(cpu, (uint16_t)((uint16_t)0x0000U));
    cmn_push(cpu, (uint16_t)((uint16_t)0x0000U));
    cmn_push(cpu, (uint16_t)((uint16_t)0x0000U));
L_005a:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0x16U))));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE29DU, 0x008AU); /* sub_E29D_008A */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0006U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE2C3U, 0x0000U); /* sub_E2C3_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xAU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE2DAU, 0x0000U); /* sub_E2DA_0000 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E29D_008A @ E29D:008A (phys 0xE2A5A, 102 B, 43 insns)
 * @calls sub_E55F_07A1(E55F:07A1), ipc_send_msg(F2EB:029D), vrtx_qwait(EFEB:07A1)
 */
uint16_t sub_E29D_008A(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x007AU));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x7AU), (uint16_t)(cpu->ax));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x78U), (uint16_t)((uint16_t)0x0001U));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cpu->ax = (uint16_t)((uint16_t)0x006EU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6EU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xE55FU, 0x07A1U); /* sub_E55F_07A1 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000CU));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x007AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->ss));
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x7AU));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0xEAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di))));
    cmn_far_call(cpu, 0xF2EBU, 0x029DU); /* ipc_send_msg */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU)), (uint16_t)0xF000U);
    if (CMN_ZF(cpu)) goto L_00e4;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xEU))));
    cmn_far_call(cpu, 0xEFEBU, 0x07A1U); /* vrtx_qwait */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
L_00e4:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    /* nop */
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_add8(cpu, CMN_AL(cpu), (uint8_t)0x97U)));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_sbb8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_E2AC_0000 @ E2AC:0000 (phys 0xE2AC0, 162 B, 52 insns)
 * @calls vrtx_lock(EFEB:07BD), memcpy_ds(F9A4:0000), sub_E55F_0B73(E55F:0B73), vrtx_unlock(EFEB:07C3)
 */
uint16_t sub_E2AC_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_far_call(cpu, 0xEFEBU, 0x07BDU); /* vrtx_lock */
L_000a:;
    { uint16_t _ea = (uint16_t)(0x13AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0031;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x0164U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x140U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x13EU))));
    cmn_far_call(cpu, 0xF9A4U, 0x0000U); /* memcpy_ds */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_0099;
L_0031:;
    { uint16_t _ea = (uint16_t)(0x142U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_003f;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0028U));
L_003f:;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x142U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x14AU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(0x146U))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x148U)));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x140U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x13EU))));
    cmn_far_call(cpu, 0xF9A4U, 0x0000U); /* memcpy_ds */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x13AU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x14EU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x14CU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x140U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x13EU))));
    cmn_far_call(cpu, 0xE55FU, 0x0B73U); /* sub_E55F_0B73 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_0099;
    goto L_000a;
L_0099:;
    cmn_far_call(cpu, 0xEFEBU, 0x07C3U); /* vrtx_unlock */
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E2AC_00A2 @ E2AC:00A2 (phys 0xE2B62, 206 B, 69 insns)
 * @calls memcpy_ds(F9A4:0000), sub_E55F_0B73(E55F:0B73)
 */
uint16_t sub_E2AC_00A2(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
L_00a7:;
    { uint16_t _ea = (uint16_t)(0x150U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_00ce;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cpu->cs));
    cpu->ax = (uint16_t)((uint16_t)0x0164U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x156U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x154U))));
    cmn_far_call(cpu, 0xF9A4U, 0x0000U); /* memcpy_ds */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_0136;
L_00ce:;
    { uint16_t _ea = (uint16_t)(0x158U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_00dc;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0028U));
L_00dc:;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x158U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x14AU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(0x15CU))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x15EU)));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x156U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x154U))));
    cmn_far_call(cpu, 0xF9A4U, 0x0000U); /* memcpy_ds */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x150U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_dec16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x162U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x160U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x156U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x154U))));
    cmn_far_call(cpu, 0xE55FU, 0x0B73U); /* sub_E55F_0B73 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_0136;
    goto L_00a7;
L_0136:;
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cmn_push(cpu, cpu->flags);
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + 0x26U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + 0x26U)), cpu->ax)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx - 0x65DAU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx - 0x65DAU)), CMN_AL(cpu))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + 0xA26U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + 0xA26U)), cpu->ax)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + 0xA26U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + 0xA26U)), CMN_AL(cpu))));
    CMN_SET_LO(cpu->dx, (uint8_t)(cmn_add8(cpu, CMN_DL(cpu), CMN_BL(cpu))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0xA8U);
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x26U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x26U)), cpu->sp)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di - 0x59DAU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di - 0x59DAU)), CMN_AH(cpu))));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x1626U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x1626U)), cpu->sp)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di - 0x39DAU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di - 0x39DAU)), CMN_AH(cpu))));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x90U);
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp + cpu->di), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + cpu->di)), cpu->sp)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    CMN_SET_HI(cpu->bx, (uint8_t)(cmn_add8(cpu, CMN_BH(cpu), CMN_BH(cpu))));
    return cpu->ax;
}

/**
 * @brief sub_E2C3_0000 @ E2C3:0000 (phys 0xE2C30, 368 B, 107 insns)
 * @calls sub_E55F_0B73(E55F:0B73), vrtx_lock(EFEB:07BD), memcpy_ds(F9A4:0000), sub_E519_0196(E519:0196), vrtx_unlock(EFEB:07C3)
 */
uint16_t sub_E2C3_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x152U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x150U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE55FU, 0x0B73U); /* sub_E55F_0B73 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_0025;
    goto L_0149;
L_0025:;
    cmn_far_call(cpu, 0xEFEBU, 0x07BDU); /* vrtx_lock */
    { uint16_t _ea = (uint16_t)(0x154U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0190U);
    if (!CMN_ZF(cpu)) goto L_0051;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x156U))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xF9A4U, 0x0000U); /* memcpy_ds */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    goto L_0144;
L_0051:;
    { uint16_t _ea = (uint16_t)(0x158U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_0062;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0028U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_006b;
L_0062:;
    { uint16_t _ea = (uint16_t)(0x158U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_006b:;
    { uint16_t _ea = (uint16_t)(0x15CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_007c;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0028U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_0085;
L_007c:;
    { uint16_t _ea = (uint16_t)(0x15CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_0085:;
    { uint16_t _ea = (uint16_t)(0x15CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0028U);
    if (!CMN_ZF(cpu)) goto L_00fa;
    { uint16_t _ea = (uint16_t)(0x158U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0028U);
    if (!CMN_ZF(cpu)) goto L_00a4;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    goto L_00ae;
L_00a4:;
    { uint16_t _ea = (uint16_t)(0x158U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)(cpu->ax));
L_00ae:;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x164U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x160U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x162U)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0193U);
    if (!CMN_ZF(cpu)) goto L_00fa;
    { uint16_t _ea = (uint16_t)(0x150U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_00fa;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x164U)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x160U))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x162U)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_far_call(cpu, 0xE519U, 0x0196U); /* sub_E519_0196 */
    { uint16_t _ea = (uint16_t)(0x166U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_00fa:;
    { uint16_t _ea = (uint16_t)(0x158U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0028U);
    if (!CMN_ZF(cpu)) goto L_010a;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_010a:;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    { uint16_t _ea = (uint16_t)(0x158U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x164U)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(0x160U))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x162U)));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF9A4U, 0x0000U); /* memcpy_ds */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x15CU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0028U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_0144;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
L_0144:;
    cmn_far_call(cpu, 0xEFEBU, 0x07C3U); /* vrtx_unlock */
L_0149:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
}

/**
 * @brief sub_E2DA_0000 @ E2DA:0000 (phys 0xE2DA0, 4096 B, 152 insns)
 * @calls sub_E55F_0B73(E55F:0B73), sub_F78E_010E(F78E:010E), int_disable(F7DE:002B), memcpy_ds(F9A4:0000), outb(F7DE:0015), sub_F78E_0070(F78E:0070), int_restore(F7DE:002F), sub_E519_0196(E519:0196)
 */
uint16_t sub_E2DA_0000(cmn_cpu_t *cpu)
{
    cmn_push(cpu, (uint16_t)(cpu->si));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_push(cpu, (uint16_t)(cpu->bp));
    cpu->bp = (uint16_t)(cpu->sp);
    cpu->sp = (uint16_t)(cmn_sub16(cpu, cpu->sp, (uint16_t)0x0004U));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1B4U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1B2U))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_far_call(cpu, 0xE55FU, 0x0B73U); /* sub_E55F_0B73 */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0008U));
    cpu->ax = (uint16_t)(cmn_or16(cpu, cpu->ax, cpu->ax));
    if (!CMN_ZF(cpu)) goto L_0027;
    goto L_01ab;
L_0027:;
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0000U));
    { uint16_t _ea = (uint16_t)(0x1B6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_003b;
    cmn_far_call(cpu, 0xF78EU, 0x010EU); /* sub_F78E_010E */
L_003b:;
    cmn_far_call(cpu, 0xF7DEU, 0x002BU); /* int_disable */
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x4U), (uint16_t)(cpu->ax));
    { uint16_t _ea = (uint16_t)(0x1BAU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0190U);
    if (!CMN_ZF(cpu)) goto L_009b;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1BCU))));
    cmn_push(cpu, (uint16_t)(cpu->di));
    cmn_far_call(cpu, 0xF9A4U, 0x0000U); /* memcpy_ds */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(cpu->bp + 0xAU); cpu->di = (uint16_t)(cmn_rd16(cpu->ss, _ea)); cpu->ds = cmn_rd16(cpu->ss, (uint16_t)(_ea + 2U)); }
    CMN_SET_LO(cpu->ax, (uint8_t)(cmn_rd8(cpu->ds, (uint16_t)(cpu->di + 0x8U))));
    cmn_misc_op(cpu, "cwde");
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x410AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    { uint16_t _ea = (uint16_t)(0x1BEU); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_0088;
    goto L_017d;
L_0088:;
    cpu->ax = (uint16_t)((uint16_t)0x0098U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cpu->ax = (uint16_t)((uint16_t)0x4106U);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF7DEU, 0x0015U); /* outb */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0004U));
    goto L_017d;
L_009b:;
    { uint16_t _ea = (uint16_t)(0x1C2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_00ac;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0028U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_00b5;
L_00ac:;
    { uint16_t _ea = (uint16_t)(0x1C2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_00b5:;
    { uint16_t _ea = (uint16_t)(0x1C6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if ((CMN_SF(cpu) != CMN_OF(cpu))) goto L_00c6;
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0028U);
    if ((CMN_ZF(cpu) || (CMN_SF(cpu) != CMN_OF(cpu)))) goto L_00cf;
L_00c6:;
    { uint16_t _ea = (uint16_t)(0x1C6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_00cf:;
    { uint16_t _ea = (uint16_t)(0x1C6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0028U);
    if (!CMN_ZF(cpu)) goto L_0133;
    { uint16_t _ea = (uint16_t)(0x1C2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0028U);
    if (!CMN_ZF(cpu)) goto L_00eb;
    cpu->si = (uint16_t)(cmn_sub16(cpu, cpu->si, cpu->si));
    goto L_00f2;
L_00eb:;
    { uint16_t _ea = (uint16_t)(0x1C2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->si = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
L_00f2:;
    cpu->ax = (uint16_t)(cpu->si);
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x1CEU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x1CAU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1CCU)));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0193U);
    if (!CMN_ZF(cpu)) goto L_0133;
    { uint16_t _ea = (uint16_t)(0x1B2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di + 0x10U)), (uint16_t)0x0000U);
    if (!CMN_ZF(cpu)) goto L_0133;
    cpu->ax = (uint16_t)(cpu->si);
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x1CEU)));
    cpu->di = (uint16_t)(cpu->ax);
    cpu->di = (uint16_t)(cmn_add16(cpu, cpu->di, cmn_rd16(cpu->cs, (uint16_t)(0x1CAU))));
    cpu->ds = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1CCU)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
    cmn_wr16(cpu->ss, (uint16_t)(cpu->bp - 0x2U), (uint16_t)((uint16_t)0x0001U));
L_0133:;
    { uint16_t _ea = (uint16_t)(0x1C2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0028U);
    if (!CMN_ZF(cpu)) goto L_0143;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0000U));
L_0143:;
    cpu->ax = (uint16_t)((uint16_t)0x000AU);
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xCU))));
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp + 0xAU))));
    { uint16_t _ea = (uint16_t)(0x1C2U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
    cmn_imul16(cpu, cmn_rd16(cpu->cs, (uint16_t)(0x1CEU)));
    cpu->ax = (uint16_t)(cmn_add16(cpu, cpu->ax, cmn_rd16(cpu->cs, (uint16_t)(0x1CAU))));
    cpu->dx = (uint16_t)(cmn_rd16(cpu->cs, (uint16_t)(0x1CCU)));
    cmn_push(cpu, (uint16_t)(cpu->dx));
    cmn_push(cpu, (uint16_t)(cpu->ax));
    cmn_far_call(cpu, 0xF9A4U, 0x0000U); /* memcpy_ds */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x000AU));
    { uint16_t _ea = (uint16_t)(0x1C6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(cpu->di)));
    (void)cmn_sub16(cpu, cpu->ax, (uint16_t)0x0028U);
    if ((CMN_SF(cpu) == CMN_OF(cpu))) goto L_017d;
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)(cmn_inc16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)))));
L_017d:;
    { uint16_t _ea = (uint16_t)(0x1B6U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->di)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_018c;
    cmn_far_call(cpu, 0xF78EU, 0x0070U); /* sub_F78E_0070 */
L_018c:;
    cmn_push(cpu, (uint16_t)(cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x4U))));
    cmn_far_call(cpu, 0xF7DEU, 0x002FU); /* int_restore */
    cpu->sp = (uint16_t)(cmn_add16(cpu, cpu->sp, (uint16_t)0x0002U));
    (void)cmn_sub16(cpu, cmn_rd16(cpu->ss, (uint16_t)(cpu->bp - 0x2U)), (uint16_t)0x0000U);
    if (CMN_ZF(cpu)) goto L_01ab;
    cmn_far_call(cpu, 0xE519U, 0x0196U); /* sub_E519_0196 */
    { uint16_t _ea = (uint16_t)(0x1D0U); cpu->di = (uint16_t)(cmn_rd16(cpu->cs, _ea)); cpu->ds = cmn_rd16(cpu->cs, (uint16_t)(_ea + 2U)); }
    cmn_wr16(cpu->ds, (uint16_t)(cpu->di), (uint16_t)((uint16_t)0x0001U));
L_01ab:;
    cpu->sp = (uint16_t)(cpu->bp);
    cpu->bp = (uint16_t)(cmn_pop(cpu));
    cpu->di = (uint16_t)(cmn_pop(cpu));
    cpu->si = (uint16_t)(cmn_pop(cpu));
    return cpu->ax;
    cpu->si = (uint16_t)(cmn_inc16(cpu, cpu->si));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0x00U);
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1BU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si + 0x1BU)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cpu->ax = (uint16_t)(cmn_rd16(cpu->ds, (uint16_t)(0xC426U)));
    cpu->ax = (uint16_t)(cmn_sub16(cpu, cpu->ax, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->si))));
    (void)cmn_sub8(cpu, CMN_AL(cpu), (uint8_t)0xA6U);
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->di - 0x57DAU), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->di - 0x57DAU)), cpu->sp)));
    cmn_wr16(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x1626U), (uint16_t)(cmn_add16(cpu, cmn_rd16(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0x1626U)), cpu->sp)));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0xA26U), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->di + 0xA26U)), CMN_AH(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->bx + cpu->si), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->bx + cpu->si)), CMN_AL(cpu))));
    cmn_wr8(cpu->ds, (uint16_t)(cpu->si - 0xDAU), (uint8_t)(cmn_add8(cpu, cmn_rd8(cpu->ds, (uint16_t)(cpu->si - 0xDAU)), CMN_BH(cpu))));
    return cpu->ax;
}

