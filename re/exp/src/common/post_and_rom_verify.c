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
 * Diagnostic jumper port 0x3900 (IO_DIAG_JUMPERS, read) exposes active-low
 * pulled-up hardware straps on bits [6:0] (0x7F = normal, no jumpers installed)
 * and the Temperature Sensor comparator U120C-8 on bit 7 (writes program the
 * 8-bit SAR Temperature Sensor DAC U212):
 *   bits [1:0]: POST mode
 *     0 = Bypass POST (internal service jumper installed)
 *     1 = Run POST, then enter continuous burn-in / loop test (88C9:0800)
 *     2 = Run POST, ignore failures (force boot for debugging)
 *     3 = Normal POST (halt in scope-loop on any failure)
 *   bit 2 (0x04, active-low): Power-On Self-Test bypass (1 = run POST)
 *   bit 3 (0x08, active-low): Extended Diagnostics bypass (1 = normal)
 *   bits [5:4] (0x30):        RS-232 default baud rate jumpers
 *   bit 7 (0x80):             Temperature Sensor comparator (1 when DAC <= ambient)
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
 * Decompiled Common ROM Functions (61 functions)
 * Reconstructed from firmware/exp_bank0_80286.bin (0xE0000..0xFFFFF).
 * ============================================================================ */

/**
 * @brief task01_sys_supervisor @ E04D:0000 (phys 0xE04D0, 320 B, 112 insns)
 *        VRTX Task 1 (prio 5, Bank 0): System/IPC supervisor
 */
uint16_t task01_sys_supervisor(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    bool carry_flag = false;
    dst = (uint16_t)(mem_read16(0xE04DU, 0x11AU));
    seg_ds = mem_read16(0xE04DU, (uint16_t)(0x11AU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(1U)) { goto L_0015; }
    goto L_00F8;
L_0015:
    acc = (uint16_t)ipc_create_msg_queue(0x0023U, 3U, 0x008CU);
    dst = (uint16_t)(mem_read16(0xE04DU, 0x11EU));
    seg_ds = mem_read16(0xE04DU, (uint16_t)(0x11EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)ipc_create_msg_queue(0x0024U, 3U, 0x008CU);
    dst = (uint16_t)(mem_read16(0xE04DU, 0x122U));
    seg_ds = mem_read16(0xE04DU, (uint16_t)(0x122U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)ipc_create_msg_queue(0x0025U, 3U, 0x000AU);
    dst = (uint16_t)(mem_read16(0xE04DU, 0x126U));
    seg_ds = mem_read16(0xE04DU, (uint16_t)(0x126U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)mem_pool_alloc_block(0x5000U);
    dst = (uint16_t)(mem_read16(0xE04DU, 0x12AU));
    seg_ds = mem_read16(0xE04DU, (uint16_t)(0x12AU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xE04DU, 0x132U));
    seg_ds = mem_read16(0xE04DU, (uint16_t)(0x132U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc - 1U);
    acc = (uint16_t)ipc_create_signal_queue(0x0026U, acc);
    dst = (uint16_t)(mem_read16(0xE04DU, 0x12EU));
    seg_ds = mem_read16(0xE04DU, (uint16_t)(0x12EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xE04DU, 0x136U));
    seg_ds = mem_read16(0xE04DU, (uint16_t)(0x136U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    acc = (uint16_t)vrtx_tpriority(0x00FFU, 0U);
L_00AA:
    src = (uint16_t)(mem_read16(0xE04DU, 0x136U));
    seg_es = mem_read16(0xE04DU, (uint16_t)(0x136U + 2U));
    dst = (uint16_t)(mem_read16(0xE04DU, 0x132U));
    seg_ds = mem_read16(0xE04DU, (uint16_t)(0x132U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc - 1U);
    if ((int16_t)(acc) > (int16_t)(mem_read16(seg_es, src))) { goto L_00AA; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)vrtx_tpriority(acc, 0U);
    slot_a = (uint16_t)(0U);
L_00CC:
    dst = (uint16_t)(mem_read16(0xE04DU, 0x132U));
    seg_ds = mem_read16(0xE04DU, (uint16_t)(0x132U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc - 1U);
    if ((int16_t)(acc) <= (int16_t)(slot_a)) { goto L_00ED; }
    dst = (uint16_t)(mem_read16(0xE04DU, 0x12EU));
    seg_ds = mem_read16(0xE04DU, (uint16_t)(0x12EU + 2U));
    vrtx_qsignal(mem_read16(seg_ds, dst));
    slot_a = (uint16_t)(slot_a + 1U);
    goto L_00CC;
L_00ED:
    acc = (uint16_t)vrtx_tpriority(0U, 0U);
    goto L_010B;
L_00F8:
    dst = (uint16_t)(mem_read16(0xE04DU, 0x136U));
    seg_ds = mem_read16(0xE04DU, (uint16_t)(0x136U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    dst = (uint16_t)(mem_read16(0xE04DU, 0x12EU));
    seg_ds = mem_read16(0xE04DU, (uint16_t)(0x12EU + 2U));
    vrtx_qwait(mem_read16(seg_ds, dst));
L_010B:
    stk_sp = (uint16_t)(stk_sp + 2U);
    acc = (uint16_t)vrtx_tdelete_self();
    return acc;
    mem_write16(seg_ds, src, (uint16_t)(mem_read16(seg_ds, src) + 1U));
    mem_write8(seg_ds, (uint16_t)(base + 0x18U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0x18U)) + lo8(data)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x218U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x218U)) + lo8(data)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst - 0x6FE8U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst - 0x6FE8U)) + lo8(data)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x97U));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) - lo8(acc) - (uint16_t)carry_flag));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst - 0x73E8U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst - 0x73E8U)) + lo8(data)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x97U));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) - lo8(acc) - (uint16_t)carry_flag));
    data = set_hi8(data, (uint8_t)(hi8(data) + lo8(cnt)));
    mem_write16(seg_ss, (uint16_t)(frame_bp + src - 0x68FCU), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + src - 0x68FCU)) - cnt - (uint16_t)carry_flag));
    base = set_hi8(base, (uint8_t)(hi8(base) - hi8(base) - (uint16_t)carry_flag));
    return acc;
}

/**
 * @brief post_busy_delay_loop @ E061:0000 (phys 0xE0610, 64 B, 24 insns)
 *        Calibrated CPU busy-wait delay loop for POST/LED timing
 */
uint16_t post_busy_delay_loop(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    bool carry_flag = false;
    (void)slot_a;
    (void)slot_b;
    acc = (uint16_t)(arg_a);
    data = (uint16_t)(data - data);
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    acc = (uint16_t)(arg_b);
    data = (uint16_t)(data - data);
    cnt = (uint16_t)(4U);
L_001B:
    acc = (uint16_t)(acc << (1U & 0x1FU));
    data = (uint16_t)(rotl16(data, (uint8_t)(1U)));
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_001B; }
    acc = (uint16_t)(acc + slot_d);
    data = (uint16_t)(data + slot_c + (uint16_t)carry_flag);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    return acc;
}

/**
 * @brief beeper_alert @ E065:0000 (phys 0xE0650, 192 B, 68 insns)
 *        Audible two-tone alert via A14 555 timer + U212 Tone DAC (port 0x3800):
 *        bit 8 (0x0100) enables tone output; low bits [7:0] set pitch divider
 *        f ~= 192000 / (96 + dac) Hz (~1.2-2.0 kHz):
 *          0x0100 (DAC=0x00) -> ~2000 Hz high alert / key click
 *          0x013F (DAC=0x3F) -> ~1207 Hz low alert
 *          0x0000            -> silence
 */
uint16_t beeper_alert(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    slot_a = (uint16_t)(0U);
L_000D:
    acc = (uint16_t)(slot_a);
    if ((uint16_t)(acc) >= (uint16_t)(arg_a)) { goto L_007C; }
    outw(IO_BEEPER_TONE, 0x0100U);
    slot_b = (uint16_t)(0U);
L_002A:
    if ((uint16_t)(slot_b) >= (uint16_t)(2U)) { goto L_0046; }
    slot_c = (uint16_t)(0U);
L_0035:
    if ((uint16_t)(slot_c) >= (uint16_t)(0x3E80U)) { goto L_0041; }
    slot_c = (uint16_t)(slot_c + 1U);
    goto L_0035;
L_0041:
    slot_b = (uint16_t)(slot_b + 1U);
    goto L_002A;
L_0046:
    outw(IO_BEEPER_TONE, 0x013FU);
    slot_b = (uint16_t)(0U);
L_005B:
    if ((uint16_t)(slot_b) >= (uint16_t)(2U)) { goto L_0077; }
    slot_c = (uint16_t)(0U);
L_0066:
    if ((uint16_t)(slot_c) >= (uint16_t)(0x3E80U)) { goto L_0072; }
    slot_c = (uint16_t)(slot_c + 1U);
    goto L_0066;
L_0072:
    slot_b = (uint16_t)(slot_b + 1U);
    goto L_005B;
L_0077:
    slot_a = (uint16_t)(slot_a + 1U);
    goto L_000D;
L_007C:
    acc = (uint16_t)(acc - acc);
    outw(IO_BEEPER_TONE, acc);
    dst = (uint16_t)(mem_read16(0xE065U, 0xBCU));
    seg_ds = mem_read16(0xE065U, (uint16_t)(0xBCU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_00B5; }
    slot_a = (uint16_t)(0U);
L_009C:
    acc = (uint16_t)(slot_a);
    if ((uint16_t)(acc) >= (uint16_t)(arg_a)) { goto L_00B5; }
    acc = (uint16_t)bank0_dtex_beeper_hook(7U);
    slot_a = (uint16_t)(slot_a + 1U);
    goto L_009C;
L_00B5:
    return acc;
}

/**
 * @brief post_display_led @ E071:0000 (phys 0xE0710, 176 B, 61 insns)
 *        Display POST code on 8279 (0x3300/0x3302) and LED port (0x8002)
 */
uint16_t post_display_led(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    acc = (uint16_t)(arg_a);
    if ((uint16_t)(acc) > (uint16_t)(4U)) { goto L_0058; }
    acc = (uint16_t)(acc << (1U & 0x1FU));
    base = (uint16_t)(acc);
    return acc;
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) + hi8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst)) + hi8(base)));
    mem_write8(seg_ds, base, (uint8_t)(mem_read8(seg_ds, base) + lo8(acc)));
    src = (uint16_t)(src - 1U);
    base = set_hi8(base, (uint8_t)(hi8(base) + lo8(acc)));
    src = (uint16_t)(src + 1U);
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + 1U));
    slot_b = (uint16_t)(0x0080U);
    goto L_0058;
    slot_a = (uint16_t)(0x0020U);
    slot_b = (uint16_t)(0x0040U);
    goto L_0058;
    slot_a = (uint16_t)(0U);
    slot_b = (uint16_t)(0U);
    goto L_0058;
    slot_a = (uint16_t)(0x0060U);
    goto L_0053;
    slot_a = (uint16_t)(0x0020U);
L_0053:
    slot_b = (uint16_t)(0x00C0U);
L_0058:
    acc = (uint16_t)(arg_b);
    acc = (uint16_t)(acc | slot_b);
    outb(IO_DIAG_LED_PORT, (uint8_t)(acc));
    outb(IO_8279_CMD_STAT, (uint8_t)(0x0090U));
    slot_c = (uint16_t)(0U);
L_0080:
    if ((uint16_t)(slot_c) >= (uint16_t)(8U)) { goto L_009E; }
    acc = (uint16_t)(arg_b);
    acc = (uint16_t)(acc | slot_a);
    outb(IO_8279_DATA, (uint8_t)(acc));
    slot_c = (uint16_t)(slot_c + 1U);
    goto L_0080;
L_009E:
    return acc;
}

/**
 * @brief post_send_diag_result @ E082:0000 (phys 0xE0820, 240 B, 84 insns)
 *        Send POST diagnostic result packet via IPC and free pool block
 */
uint16_t post_send_diag_result(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_cs = 0xE082U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    acc = (uint16_t)(arg_b);
    data = (uint16_t)(arg_c);
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    acc = (uint16_t)(arg_a);
    acc = (uint16_t)(acc - 2U);
    if ((uint16_t)(acc) > (uint16_t)(6U)) { goto L_0065; }
    acc = (uint16_t)(acc << (1U & 0x1FU));
    base = (uint16_t)(acc);
    return acc;
    mem_write8(seg_ss, dst, (uint8_t)(mem_read8(seg_ss, dst) + hi8(base)));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + lo8(acc)));
    base = (uint16_t)(base - 1U);
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + lo8(data)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + hi8(acc)));
    slot_a = (uint16_t)(0xF004U);
    goto L_0065;
    slot_a = (uint16_t)(0xF00DU);
    goto L_0065;
    slot_a = (uint16_t)(0xF00EU);
    goto L_0065;
    slot_a = (uint16_t)(0xF00FU);
    goto L_0065;
    slot_a = (uint16_t)(0xF010U);
    goto L_0065;
    slot_a = (uint16_t)(0xF011U);
    goto L_0065;
    slot_a = (uint16_t)(0xF012U);
L_0065:
    acc = (uint16_t)(arg_a);
    if ((uint16_t)(acc) == (uint16_t)(2U)) { goto L_0084; }
    arg_b = (uint16_t)(arg_b + 2U);
    dst = (uint16_t)(arg_b);
    seg_ds = seg_ds;
    src = (uint16_t)(mem_read16(0xE082U, 0xEAU));
    seg_es = mem_read16(0xE082U, (uint16_t)(0xEAU + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    arg_d = (uint16_t)(arg_d - 2U);
    goto L_0097;
L_0084:
    dst = (uint16_t)(arg_b);
    seg_ds = seg_ds;
    acc = (uint16_t)(arg_a);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    src = (uint16_t)(mem_read16(0xE082U, 0xE6U));
    seg_es = mem_read16(0xE082U, (uint16_t)(0xE6U + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(acc));
L_0097:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)ipc_send_msg(slot_a, arg_b, arg_c, arg_d, acc);
    slot_b = (uint16_t)(acc);
    if ((uint16_t)(slot_b) != (uint16_t)(0U)) { goto L_00CB; }
    acc = (uint16_t)post_log_diagnostic_fault(arg_a, 4U, 0x00EEU, seg_cs);
L_00CB:
    if ((uint16_t)(arg_e) == (uint16_t)(0U)) { goto L_00DF; }
    acc = (uint16_t)mem_pool_free_block(slot_d, slot_c);
L_00DF:
    return acc;
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + 1U));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x218U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x218U)) + lo8(data)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x18U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x18U)) + lo8(data)));
    return acc;
}

/**
 * @brief post_run_diag_request_a @ E091:0000 (phys 0xE0910, 295 B, 103 insns)
 *        Execute POST diagnostic request type A with pool allocation
 */
uint16_t post_run_diag_request_a(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_cs = 0xE091U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    uint16_t slot_h = 0U;
    uint16_t slot_i = 0U;
    uint16_t slot_j = 0U;
    uint16_t slot_k = 0U;
    uint16_t slot_l = 0U;
    uint16_t slot_m = 0U;
    bool carry_flag = false;
    (void)slot_g;
    acc = (uint16_t)(arg_a);
    if ((uint16_t)(acc) == (uint16_t)(2U)) { goto L_0017; }
    dst = (uint16_t)(mem_read16(0xE091U, 0x254U));
    seg_ds = mem_read16(0xE091U, (uint16_t)(0x254U + 2U));
    goto L_001C;
L_0017:
    dst = (uint16_t)(mem_read16(0xE091U, 0x250U));
    seg_ds = mem_read16(0xE091U, (uint16_t)(0x250U + 2U));
L_001C:
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(0U);
    slot_a = (uint16_t)(1U);
    dst = (uint16_t)(mem_read16(0xE091U, 0x258U));
    seg_ds = mem_read16(0xE091U, (uint16_t)(0x258U + 2U));
    acc = (uint16_t)mem_pool_get_typed_block(mem_read16(seg_ds, dst), 0x008CU);
    slot_f = (uint16_t)(acc);
    slot_e = (uint16_t)(data);
L_0044:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)ipc_recv_msg(slot_c, slot_f, slot_e, 0x008CU, acc);
    slot_d = (uint16_t)(acc);
    if ((acc) != 0U) { goto L_007B; }
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    slot_b = (uint16_t)(slot_b - 1U);
    slot_a = (uint16_t)(slot_a - 0U - (uint16_t)carry_flag);
    if ((int16_t)(data) < 0) { goto L_007B; }
    if ((data) != 0U) { goto L_0044; }
    if ((acc) != 0U) { goto L_0044; }
L_007B:
    if ((uint16_t)(slot_d) != (uint16_t)(0U)) { goto L_0097; }
    acc = (uint16_t)post_log_diagnostic_fault(arg_a, arg_b, 0x025CU, seg_cs);
    goto L_0121;
L_0097:
    dst = (uint16_t)(mem_read16(0xE091U, 0x258U));
    seg_ds = mem_read16(0xE091U, (uint16_t)(0x258U + 2U));
    acc = (uint16_t)mem_pool_get_typed_block(mem_read16(seg_ds, dst), 0x008CU);
    slot_h = (uint16_t)(acc);
    slot_g = (uint16_t)(data);
    slot_j = (uint16_t)(acc);
    slot_i = (uint16_t)(data);
    acc = (uint16_t)(slot_f);
    data = (uint16_t)(slot_e);
    slot_l = (uint16_t)(acc);
    slot_k = (uint16_t)(data);
    dst = (uint16_t)(slot_h);
    seg_ds = seg_ds;
    slot_h = (uint16_t)(slot_h + 2U);
    acc = (uint16_t)(slot_c);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(slot_h);
    slot_h = (uint16_t)(slot_h + 2U);
    acc = (uint16_t)(arg_a);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)(arg_a);
    if ((uint16_t)(acc) != (uint16_t)(2U)) { goto L_00E6; }
    slot_f = (uint16_t)(slot_f + 2U);
L_00E6:
    slot_f = (uint16_t)(slot_f + 2U);
    slot_m = (uint16_t)(0U);
L_00EF:
    if ((int16_t)(slot_m) >= (int16_t)(0x0044U)) { goto L_010D; }
    dst = (uint16_t)(slot_h);
    seg_ds = seg_ds;
    slot_h = (uint16_t)(slot_h + 2U);
    src = (uint16_t)(slot_f);
    seg_es = seg_ds;
    slot_f = (uint16_t)(slot_f + 2U);
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    slot_m = (uint16_t)(slot_m + 1U);
    goto L_00EF;
L_010D:
    acc = (uint16_t)mem_pool_free_block(slot_l, slot_k);
    acc = (uint16_t)(slot_j);
    data = (uint16_t)(slot_i);
L_0121:
    return acc;
}

/**
 * @brief post_run_diag_request_b @ E091:0127 (phys 0xE0A37, 313 B, 106 insns)
 *        Execute POST diagnostic request type B with pool allocation
 */
uint16_t post_run_diag_request_b(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    uint16_t slot_h = 0U;
    uint16_t slot_i = 0U;
    uint16_t slot_j = 0U;
    uint16_t slot_k = 0U;
    uint16_t slot_l = 0U;
    uint16_t slot_m = 0U;
    bool carry_flag = false;
    (void)slot_g;
    acc = (uint16_t)(arg_a);
    if ((uint16_t)(acc) == (uint16_t)(2U)) { goto L_0017; }
    dst = (uint16_t)(mem_read16(0xE091U, 0x254U));
    seg_ds = mem_read16(0xE091U, (uint16_t)(0x254U + 2U));
    goto L_001C;
L_0017:
    dst = (uint16_t)(mem_read16(0xE091U, 0x250U));
    seg_ds = mem_read16(0xE091U, (uint16_t)(0x250U + 2U));
L_001C:
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(0U);
    slot_a = (uint16_t)(1U);
    dst = (uint16_t)(mem_read16(0xE091U, 0x258U));
    seg_ds = mem_read16(0xE091U, (uint16_t)(0x258U + 2U));
    acc = (uint16_t)mem_pool_get_typed_block(mem_read16(seg_ds, dst), 0x008CU);
    slot_f = (uint16_t)(acc);
    slot_e = (uint16_t)(data);
L_0044:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)ipc_recv_msg(slot_c, slot_f, slot_e, 0x008CU, acc);
    slot_d = (uint16_t)(acc);
    if ((acc) != 0U) { goto L_007B; }
    acc = (uint16_t)(slot_b);
    data = (uint16_t)(slot_a);
    slot_b = (uint16_t)(slot_b - 1U);
    slot_a = (uint16_t)(slot_a - 0U - (uint16_t)carry_flag);
    if ((int16_t)(data) < 0) { goto L_007B; }
    if ((data) != 0U) { goto L_0044; }
    if ((acc) != 0U) { goto L_0044; }
L_007B:
    if ((uint16_t)(slot_d) != (uint16_t)(0U)) { goto L_0098; }
    acc = (uint16_t)post_log_diagnostic_fault(arg_a, arg_b, arg_c, arg_d);
    goto L_0122;
L_0098:
    dst = (uint16_t)(mem_read16(0xE091U, 0x258U));
    seg_ds = mem_read16(0xE091U, (uint16_t)(0x258U + 2U));
    acc = (uint16_t)mem_pool_get_typed_block(mem_read16(seg_ds, dst), 0x008CU);
    slot_h = (uint16_t)(acc);
    slot_g = (uint16_t)(data);
    slot_j = (uint16_t)(acc);
    slot_i = (uint16_t)(data);
    acc = (uint16_t)(slot_f);
    data = (uint16_t)(slot_e);
    slot_l = (uint16_t)(acc);
    slot_k = (uint16_t)(data);
    dst = (uint16_t)(slot_h);
    seg_ds = seg_ds;
    slot_h = (uint16_t)(slot_h + 2U);
    acc = (uint16_t)(slot_c);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(slot_h);
    slot_h = (uint16_t)(slot_h + 2U);
    acc = (uint16_t)(arg_a);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)(arg_a);
    if ((uint16_t)(acc) != (uint16_t)(2U)) { goto L_00E7; }
    slot_f = (uint16_t)(slot_f + 2U);
L_00E7:
    slot_f = (uint16_t)(slot_f + 2U);
    slot_m = (uint16_t)(0U);
L_00F0:
    if ((int16_t)(slot_m) >= (int16_t)(0x0044U)) { goto L_010E; }
    dst = (uint16_t)(slot_h);
    seg_ds = seg_ds;
    slot_h = (uint16_t)(slot_h + 2U);
    src = (uint16_t)(slot_f);
    seg_es = seg_ds;
    slot_f = (uint16_t)(slot_f + 2U);
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    slot_m = (uint16_t)(slot_m + 1U);
    goto L_00F0;
L_010E:
    acc = (uint16_t)mem_pool_free_block(slot_l, slot_k);
    acc = (uint16_t)(slot_j);
    data = (uint16_t)(slot_i);
L_0122:
    return acc;
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + 1U));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x218U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x218U)) + lo8(data)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x418U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x418U)) + lo8(data)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x18U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x18U)) + lo8(data)));
    return acc;
}

/**
 * @brief post_signal_fault_alert @ E0B7:0000 (phys 0xE0B70, 94 B, 37 insns)
 *        Unlock VRTX, sound beeper, and latch POST fault code on LEDs
 */
uint16_t post_signal_fault_alert(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t stk_sp = 0U;
    vrtx_unlock();
    outb(IO_PIC_MASTER_DATA, (uint8_t)(0x00FBU));
    acc = (uint16_t)beeper_alert(4U);
L_0023:
    stk_sp = (uint16_t)(stk_sp + 2U);
    acc = (uint16_t)post_display_led(1U, arg_a);
    vrtx_delay_ms(0x0190U);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)post_display_led(acc, arg_a);
    vrtx_delay_ms(0U);
    goto L_0023;
    return acc;
}

/**
 * @brief post_log_diagnostic_fault @ E0B7:005E (phys 0xE0BCE, 1122 B, 451 insns)
 *        Format and record POST diagnostic failure code and message
 */
uint16_t post_log_diagnostic_fault(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_cs = 0xE0B7U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    uint16_t slot_h = 0U;
    uint16_t slot_i = 0U;
    uint16_t slot_j = 0U;
    uint16_t slot_k = 0U;
    uint16_t slot_l = 0U;
    uint16_t slot_m = 0U;
    uint16_t slot_n = 0U;
    uint16_t slot_o = 0U;
    uint16_t slot_p = 0U;
    uint16_t slot_q = 0U;
    uint16_t slot_r = 0U;
    uint16_t slot_s = 0U;
    uint16_t slot_t = 0U;
    uint16_t slot_u = 0U;
    bool carry_flag = false;
    (void)slot_a;
    (void)slot_b;
    (void)slot_c;
    (void)slot_d;
    (void)slot_e;
    (void)slot_f;
    if ((uint16_t)(arg_a) != (uint16_t)(2U)) { goto L_001C; }
    dst = (uint16_t)(mem_read16(0xE0B7U, 0x356U));
    seg_ds = mem_read16(0xE0B7U, (uint16_t)(0x356U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_001C; }
    goto L_02E7;
L_001C:
    outb(IO_PIC_MASTER_DATA, (uint8_t)(0x00F9U));
    outb(IO_PIC_SLAVE1_DATA, (uint8_t)(0x00FAU));
    outb(IO_PIC_SLAVE2_DATA, (uint8_t)(0x00FCU));
    acc = (uint16_t)wca_set_diag_flag();
    slot_p = (uint16_t)(acc);
    slot_o = (uint16_t)(data);
    acc = (uint16_t)wca_clear_diag_flag();
    slot_r = (uint16_t)(acc);
    slot_q = (uint16_t)(data);
    acc = (uint16_t)post_busy_delay_loop(slot_p, slot_o);
    slot_i = (uint16_t)(acc);
    slot_h = (uint16_t)(data);
    acc = (uint16_t)post_busy_delay_loop(slot_r, slot_q);
    slot_k = (uint16_t)(acc);
    slot_j = (uint16_t)(data);
    acc = (uint16_t)str_copy_far(slot_u, seg_ss, 0x0398U, seg_cs);
    acc = (uint16_t)str_copy_far((uint16_t)(frame_bp - 0x90U), seg_ss, 0x0398U, seg_cs);
    acc = (uint16_t)sprintf_ret_buf(slot_u, seg_ss, 0x04A3U, seg_cs, slot_i, slot_h);
    acc = (uint16_t)sprintf_ret_buf((uint16_t)(frame_bp - 0x90U), seg_ss, 0x04A8U, seg_cs, slot_k, slot_j);
    slot_n = (uint16_t)(0U);
L_00E5:
    if ((int16_t)(slot_n) >= (int16_t)(8U)) { goto L_0142; }
    acc = (uint16_t)(slot_n);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE0B7U, 0x35AU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)(acc + 0x000BU);
    slot_l = (uint16_t)(acc);
    dst = (uint16_t)(slot_p);
    seg_ds = seg_ds;
    slot_p = (uint16_t)(slot_p + 2U);
    acc = (uint16_t)(frame_bp);
    acc = (uint16_t)(acc + slot_l);
    acc = (uint16_t)(acc - 0x005CU);
    acc = (uint16_t)sprintf_ret_buf(acc, data, seg_ss, 0x04ADU, seg_cs);
    dst = (uint16_t)(slot_r);
    seg_ds = seg_ds;
    slot_r = (uint16_t)(slot_r + 2U);
    acc = (uint16_t)(frame_bp);
    acc = (uint16_t)(acc + slot_l);
    acc = (uint16_t)(acc - 0x0090U);
    acc = (uint16_t)sprintf_ret_buf(acc, data, seg_ss, 0x04B2U, seg_cs);
    slot_n = (uint16_t)(slot_n + 1U);
    goto L_00E5;
L_0142:
    slot_n = (uint16_t)(0U);
L_0147:
    if ((int16_t)(slot_n) >= (int16_t)(0x0032U)) { goto L_0179; }
    dst = (uint16_t)(frame_bp);
    dst = (uint16_t)(dst + slot_n);
    if ((uint8_t)(mem_read8(seg_ds, (uint16_t)(dst - 0x5CU))) != (uint8_t)(0U)) { goto L_0174; }
    src = (uint16_t)(frame_bp);
    src = (uint16_t)(src + slot_n);
    dst = (uint16_t)(frame_bp);
    dst = (uint16_t)(dst + slot_n);
    acc = (uint16_t)(0x0020U);
    mem_write8(seg_ds, (uint16_t)(dst - 0x90U), (uint8_t)(lo8(acc)));
    mem_write8(seg_es, (uint16_t)(src - 0x5CU), (uint8_t)(lo8(acc)));
L_0174:
    slot_n = (uint16_t)(slot_n + 1U);
    goto L_0147;
L_0179:
    slot_d = (uint16_t)(3U);
    slot_c = (uint16_t)(0U);
    dst = (uint16_t)(mem_read16(0xE0B7U, 0x356U));
    seg_ds = mem_read16(0xE0B7U, (uint16_t)(0x356U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(1U);
    slot_g = (uint16_t)(2U);
    slot_f = (uint16_t)(0x0016U);
    slot_e = (uint16_t)(0x0032U);
    acc = (uint16_t)banked_svc_helper_ar(slot_g, seg_ss, slot_u, seg_ss);
    slot_f = (uint16_t)(0x0018U);
    acc = (uint16_t)banked_svc_helper_ar(slot_g, seg_ss, (uint16_t)(frame_bp - 0x90U), seg_ss);
    slot_f = (uint16_t)(0x0010U);
    acc = (uint16_t)str_len_far(mem_read16(0xE0B7U, 0x35CU), mem_read16(0xE0B7U, 0x35EU));
    slot_m = (uint16_t)(acc);
    slot_e = (uint16_t)(acc);
    acc = (uint16_t)banked_svc_helper_ar(slot_g, seg_ss, mem_read16(0xE0B7U, 0x35CU), mem_read16(0xE0B7U, 0x35EU));
    dst = (uint16_t)(arg_b);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)(mem_read16(0xE0B7U, (uint16_t)(dst + 0x380U)));
    data = (uint16_t)(mem_read16(0xE0B7U, (uint16_t)(dst + 0x382U)));
    slot_t = (uint16_t)(acc);
    slot_s = (uint16_t)(data);
    acc = (uint16_t)(slot_m);
    slot_g = (uint16_t)(slot_g + acc);
    acc = (uint16_t)str_len_far(slot_t, data);
    slot_m = (uint16_t)(acc);
    slot_e = (uint16_t)(acc);
    acc = (uint16_t)banked_svc_helper_ar(slot_g, seg_ss, slot_t, slot_s);
    acc = (uint16_t)(slot_m);
    slot_g = (uint16_t)(slot_g + acc);
    dst = (uint16_t)(arg_a);
    dst = (uint16_t)(dst - 1U);
    dst = (uint16_t)(dst - 1U);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)str_len_far(mem_read16(0xE0B7U, (uint16_t)(dst + 0x364U)), mem_read16(0xE0B7U, (uint16_t)(dst + 0x366U)));
    slot_e = (uint16_t)(acc);
    dst = (uint16_t)(arg_a);
    dst = (uint16_t)(dst - 1U);
    dst = (uint16_t)(dst - 1U);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)banked_svc_helper_ar(slot_g, seg_ss, mem_read16(0xE0B7U, (uint16_t)(dst + 0x364U)), mem_read16(0xE0B7U, (uint16_t)(dst + 0x366U)));
    acc = (uint16_t)str_len_far(arg_c, arg_d);
    slot_m = (uint16_t)(acc);
    slot_g = (uint16_t)(2U);
    slot_f = (uint16_t)(0x0012U);
    slot_e = (uint16_t)(acc);
    acc = (uint16_t)banked_svc_helper_ar(slot_g, seg_ss, arg_c, arg_d);
L_02B3:
    stk_sp = (uint16_t)(stk_sp + 8U);
    slot_f = (uint16_t)(0x001CU);
    acc = (uint16_t)str_len_far(mem_read16(0xE0B7U, 0x360U), mem_read16(0xE0B7U, 0x362U));
    slot_e = (uint16_t)(acc);
    acc = (uint16_t)banked_svc_helper_ar(slot_g, seg_ss, mem_read16(0xE0B7U, 0x360U), mem_read16(0xE0B7U, 0x362U));
L_02E7:
    acc = (uint16_t)post_signal_fault_alert(arg_b);
    return acc;
    carry_flag = false;
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xD8U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - mem_read8(seg_ds, dst)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) + lo8(cnt)));
    src = (uint16_t)(src + mem_read16(seg_ds, (uint16_t)(base - 0x2120U)));
    src = (uint16_t)(src + mem_read16(seg_ds, (uint16_t)(base + 0x6E0U)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xB7U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xB7U));
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_031F; }
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xB7U));
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_032B; }
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xB7U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xB7U));
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_0349; }
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xB7U));
L_031F:
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xB7U));
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_0367; }
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xB7U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xB7U));
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_0388; }
L_032B:
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xB7U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xB7U));
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_02B3; }
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xB7U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xB7U));
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_035B; }
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & hi8(acc)));
L_0349:
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & hi8(acc)));
L_035B:
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & hi8(acc)));
L_0367:
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst + 0x6EU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0x6EU)) + lo8(cnt)));
    if ((mem_read8(seg_ds, (uint16_t)(base + dst + 0x6EU))) == 0U) { goto L_03D7; }
    if (carry_flag) { goto L_03E2; }
    mem_write8(seg_ds, (uint16_t)(dst + 0x72U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 0x72U)) & lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(src + 0x52U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x52U)) + lo8(data)));
    mem_write8(seg_ds, (uint16_t)(base + src + 0x4FU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src + 0x4FU)) & lo8(data)));
    frame_bp = (uint16_t)(frame_bp + 1U);
L_0388:
    acc = (uint16_t)(acc - 0x4F44U);
    src = (uint16_t)(src - 1U);
    mem_write8(seg_ds, (uint16_t)(base + dst + 0x4EU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0x4EU)) & lo8(acc)));
    stk_sp = (uint16_t)(stk_sp + 1U);
    mem_write8(seg_ds, (uint16_t)(base + src + 0x4FU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src + 0x4FU)) & lo8(data)));
    frame_bp = (uint16_t)(frame_bp + 1U);
    acc = (uint16_t)(acc - 0x5055U);
    mem_write8(seg_ds, (uint16_t)(src + 0x4FU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x4FU)) & lo8(data)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x4FU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x4FU)) & lo8(acc)));
    src = (uint16_t)(src - 1U);
    cnt = (uint16_t)(cnt - 1U);
    src = (uint16_t)(src - 1U);
    frame_bp = (uint16_t)(frame_bp + 1U);
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + hi8(acc)));
    stk_sp = (uint16_t)(stk_sp + 1U);
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + hi8(acc)));
    data = (uint16_t)(data + 1U);
    base = (uint16_t)(base + 1U);
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + hi8(acc)));
    frame_bp = (uint16_t)(frame_bp - 1U);
    src = (uint16_t)(src + 1U);
    mem_write8(seg_ds, (uint16_t)(base + dst + 0x43U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0x43U)) & lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + hi8(acc)));
    frame_bp = (uint16_t)(frame_bp - 1U);
    mem_write8(seg_ds, (uint16_t)(base + dst + 0x20U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0x20U)) & lo8(acc)));
    cnt = (uint16_t)(cnt + 1U);
    base = (uint16_t)(base + 1U);
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + hi8(acc)));
    frame_bp = (uint16_t)(frame_bp - 1U);
    mem_write8(seg_ss, (uint16_t)(frame_bp + src + 0x20U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src + 0x20U)) & lo8(acc)));
    cnt = (uint16_t)(cnt + 1U);
    base = (uint16_t)(base + 1U);
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + hi8(acc)));
    frame_bp = (uint16_t)(frame_bp - 1U);
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x20U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x20U)) & lo8(acc)));
L_03D7:
    cnt = (uint16_t)(cnt + 1U);
    base = (uint16_t)(base + 1U);
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + hi8(acc)));
    frame_bp = (uint16_t)(frame_bp - 1U);
    mem_write8(seg_ds, (uint16_t)(src + 0x20U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x20U)) & lo8(acc)));
L_03E2:
    cnt = (uint16_t)(cnt + 1U);
    base = (uint16_t)(base + 1U);
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x6FU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x6FU)) + lo8(cnt)));
    mem_write8(seg_ds, (uint16_t)(dst + 0x73U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 0x73U)) & hi8(cnt)));
    mem_write8(seg_ds, (uint16_t)(0U + 0x72U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(0U + 0x72U)) & hi8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src + 0x61U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src + 0x61U)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(dst + 0x73U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 0x73U)) & hi8(cnt)));
    mem_write8(seg_ds, (uint16_t)(0U + 0x72U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(0U + 0x72U)) & hi8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src + 0x61U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src + 0x61U)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x6DU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x6DU)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + 0x72U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0x72U)) & hi8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x72U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x72U)) & hi8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src + 0x61U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src + 0x61U)) + lo8(acc)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0x6DU), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0x6DU)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + dst + 0x64U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0x64U)) & hi8(cnt)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x72U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x72U)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(dst + 0x73U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 0x73U)) + lo8(cnt)));
    mem_write8(seg_ds, (uint16_t)(0U + 0x6FU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(0U + 0x6FU)) & hi8(cnt)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src + 0x61U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src + 0x61U)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(src + 0x65U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x65U)) & hi8(acc)));
    frame_bp = (uint16_t)((int16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x69U))) * (int16_t)(0x6574U));
    mem_write8(seg_ds, dst, (uint8_t)(mem_read8(seg_ds, dst) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) ^ hi8(base)));
    mem_write8(seg_ds, dst, (uint8_t)(mem_read8(seg_ds, dst) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) ^ hi8(base)));
    mem_write8(seg_ds, dst, (uint8_t)(mem_read8(seg_ds, dst) + hi8(acc)));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) ^ hi8(data)));
    if ((int8_t)(mem_read8(seg_ds, src)) < 0) { goto L_0454; }
L_0454:
    acc = (uint16_t)(acc & 0x3430U);
    return acc;
}

/**
 * @brief post_checksum_diag_pkt @ E103:0000 (phys 0xE1030, 55 B, 21 insns)
 *        Compute checksum for diagnostic IPC packet
 */
uint16_t post_checksum_diag_pkt(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    src = (uint16_t)(arg_a);
    seg_es = seg_ds;
    dst = (uint16_t)(mem_read16(0xE103U, 0x1F4U));
    seg_ds = mem_read16(0xE103U, (uint16_t)(0x1F4U + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xE103U, 0x1F8U));
    seg_ds = mem_read16(0xE103U, (uint16_t)(0x1F8U + 2U));
    acc = (uint16_t)(mem_read16(seg_es, (uint16_t)(src + 2U)));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xE103U, 0x1FCU));
    seg_ds = mem_read16(0xE103U, (uint16_t)(0x1FCU + 2U));
    acc = (uint16_t)(mem_read16(seg_es, (uint16_t)(src + 4U)));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(mem_read16(0xE103U, 0x200U));
    seg_ds = mem_read16(0xE103U, (uint16_t)(0x200U + 2U));
    acc = (uint16_t)(mem_read16(seg_es, (uint16_t)(src + 6U)));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
}

/**
 * @brief post_dispatch_diag_cmd @ E103:0037 (phys 0xE1067, 489 B, 164 insns)
 *        Dispatch diagnostic command packet over IPC link
 */
uint16_t post_dispatch_diag_cmd(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    uint16_t slot_h = 0U;
    uint16_t slot_i = 0U;
    uint16_t slot_j = 0U;
    uint16_t slot_k = 0U;
    uint16_t slot_l = 0U;
    uint16_t slot_m = 0U;
    bool carry_flag = false;
    (void)slot_f;
    (void)slot_g;
    (void)slot_h;
    (void)slot_i;
    (void)slot_l;
    dst = (uint16_t)(mem_read16(0xE103U, 0x204U));
    seg_ds = mem_read16(0xE103U, (uint16_t)(0x204U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_f = (uint16_t)(acc);
    if ((uint16_t)(arg_c) == (uint16_t)(0U)) { goto L_001B; }
    goto L_0190;
L_001B:
    dst = (uint16_t)(mem_read16(0xE103U, 0x208U));
    seg_ds = mem_read16(0xE103U, (uint16_t)(0x208U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_009F; }
    acc = (uint16_t)(arg_a);
    { uint32_t prod = (uint32_t)acc * (uint32_t)(mem_read16(0xE103U, 0x20CU)); acc = (uint16_t)prod; data = (uint16_t)(prod >> 16); }
    slot_b = (uint16_t)(acc);
    acc = (uint16_t)(0x0015U);
    acc = (uint16_t)(acc - arg_b);
    cnt = set_lo8(cnt, (uint8_t)(5U));
    acc = (uint16_t)(acc << (lo8(cnt) & 0x1FU));
    slot_c = (uint16_t)(acc);
    acc = (uint16_t)(slot_b);
    acc = (uint16_t)(acc + 0x0032U);
    slot_d = (uint16_t)(acc);
    acc = (uint16_t)(slot_c);
    acc = (uint16_t)(acc + 0x001FU);
    slot_e = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xE103U, 0x1F4U));
    seg_ds = mem_read16(0xE103U, (uint16_t)(0x1F4U + 2U));
    acc = (uint16_t)(slot_b);
    if ((uint16_t)(acc) < (uint16_t)(mem_read16(seg_ds, dst))) { goto L_0084; }
    dst = (uint16_t)(mem_read16(0xE103U, 0x1F8U));
    seg_ds = mem_read16(0xE103U, (uint16_t)(0x1F8U + 2U));
    acc = (uint16_t)(slot_c);
    if ((uint16_t)(acc) < (uint16_t)(mem_read16(seg_ds, dst))) { goto L_0084; }
    dst = (uint16_t)(mem_read16(0xE103U, 0x1FCU));
    seg_ds = mem_read16(0xE103U, (uint16_t)(0x1FCU + 2U));
    acc = (uint16_t)(slot_d);
    if ((uint16_t)(acc) > (uint16_t)(mem_read16(seg_ds, dst))) { goto L_0084; }
    dst = (uint16_t)(mem_read16(0xE103U, 0x200U));
    seg_ds = mem_read16(0xE103U, (uint16_t)(0x200U + 2U));
    acc = (uint16_t)(slot_e);
    if ((uint16_t)(acc) > (uint16_t)(mem_read16(seg_ds, dst))) { goto L_0084; }
    goto L_01B7;
L_0084:
    slot_g = (uint16_t)(0U);
    acc = (uint16_t)post_ipc_exchange_diag(slot_k);
    dst = (uint16_t)(mem_read16(0xE103U, 0x208U));
    seg_ds = mem_read16(0xE103U, (uint16_t)(0x208U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_009F:
    slot_a = (uint16_t)(0U);
    dst = (uint16_t)(mem_read16(0xE103U, 0x20EU));
    seg_ds = mem_read16(0xE103U, (uint16_t)(0x20EU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_m = (uint16_t)(acc);
    slot_l = (uint16_t)(data);
L_00B4:
    dst = (uint16_t)(slot_m);
    seg_ds = seg_ds;
    if ((int16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U))) < (int16_t)(0U)) { goto L_00F5; }
    if ((uint16_t)(slot_a) != (uint16_t)(0U)) { goto L_00F5; }
    acc = (uint16_t)(arg_a);
    if ((uint16_t)(acc) < (uint16_t)(mem_read16(seg_ds, dst))) { goto L_00EF; }
    if ((uint16_t)(acc) > (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)))) { goto L_00EF; }
    acc = (uint16_t)(arg_b);
    if ((uint16_t)(acc) > (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)))) { goto L_00EF; }
    if ((uint16_t)(acc) < (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 6U)))) { goto L_00EF; }
    if ((uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 8U))) == (uint8_t)(0x33U)) { goto L_00E8; }
    if ((uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 8U))) != (uint8_t)(0x32U)) { goto L_00EF; }
L_00E8:
    slot_a = (uint16_t)(1U);
    goto L_00B4;
L_00EF:
    slot_m = (uint16_t)(slot_m + 0x000AU);
    goto L_00B4;
L_00F5:
    if ((uint16_t)(slot_a) == (uint16_t)(0U)) { goto L_013C; }
    slot_g = (uint16_t)(1U);
    dst = (uint16_t)(slot_m);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE103U, 0x20CU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    slot_k = (uint16_t)(acc);
    acc = (uint16_t)(0x0015U);
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    cnt = set_lo8(cnt, (uint8_t)(5U));
    acc = (uint16_t)(acc << (lo8(cnt) & 0x1FU));
    slot_j = (uint16_t)(acc);
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
    acc = (uint16_t)(acc + 1U);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE103U, 0x20CU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    slot_i = (uint16_t)(acc);
    acc = (uint16_t)(0x0015U);
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    acc = (uint16_t)(acc + 1U);
    cnt = set_lo8(cnt, (uint8_t)(5U));
    acc = (uint16_t)(acc << (lo8(cnt) & 0x1FU));
    acc = (uint16_t)(acc - 1U);
    slot_h = (uint16_t)(acc);
    acc = (uint16_t)ipc_hw_send_word_locked();
    goto L_016B;
L_013C:
    slot_g = (uint16_t)(2U);
    acc = (uint16_t)(arg_a);
    { uint32_t prod = (uint32_t)acc * (uint32_t)(mem_read16(0xE103U, 0x20CU)); acc = (uint16_t)prod; data = (uint16_t)(prod >> 16); }
    slot_k = (uint16_t)(acc);
    acc = (uint16_t)(0x0015U);
    acc = (uint16_t)(acc - arg_b);
    cnt = set_lo8(cnt, (uint8_t)(5U));
    acc = (uint16_t)(acc << (lo8(cnt) & 0x1FU));
    slot_j = (uint16_t)(acc);
    acc = (uint16_t)(slot_k);
    acc = (uint16_t)(acc + 0x0032U);
    slot_i = (uint16_t)(acc);
    acc = (uint16_t)(slot_j);
    acc = (uint16_t)(acc + 0x001FU);
    slot_h = (uint16_t)(acc);
L_016B:
    acc = (uint16_t)post_checksum_diag_pkt(slot_k);
    acc = (uint16_t)post_ipc_exchange_diag(slot_k);
    dst = (uint16_t)(mem_read16(0xE103U, 0x208U));
    seg_ds = mem_read16(0xE103U, (uint16_t)(0x208U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
    goto L_01B7;
L_0190:
    dst = (uint16_t)(mem_read16(0xE103U, 0x208U));
    seg_ds = mem_read16(0xE103U, (uint16_t)(0x208U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_01B7; }
    slot_g = (uint16_t)(0U);
    acc = (uint16_t)post_ipc_exchange_diag(slot_k);
    dst = (uint16_t)(mem_read16(0xE103U, 0x208U));
    seg_ds = mem_read16(0xE103U, (uint16_t)(0x208U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_01B7:
    return acc;
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + mem_read8(seg_ds, (uint16_t)(base + src))));
    { uint16_t swap_tmp = stk_sp; stk_sp = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) - lo8(acc) - (uint16_t)carry_flag));
    mem_write8(seg_ds, (uint16_t)(src + 0x618U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x618U)) + lo8(data)));
    mem_write8(seg_ds, (uint16_t)(src + 0x818U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x818U)) + lo8(data)));
    mem_write8(seg_ds, (uint16_t)(src - 0x7E8U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src - 0x7E8U)) + lo8(data)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xD8U));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - mem_read8(seg_ds, (uint16_t)(base + src))));
    mem_write8(seg_ds, (uint16_t)(src + 0x3218U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x3218U)) + lo8(data)));
    mem_write8(seg_ds, 0xD803U, (uint8_t)(mem_read8(seg_ds, 0xD803U) + lo8(data)));
    base = set_hi8(base, (uint8_t)(hi8(base) - hi8(base)));
    return acc;
}

/**
 * @brief post_dbg_read_nvram_byte @ E125:0000 (phys 0xE1250, 154 B, 54 insns)
 *        Switch RAM/ROM bank and invoke Bank 0 debugger NVRAM read
 */
uint16_t post_dbg_read_nvram_byte(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e, uint16_t arg_f)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    bool carry_flag = false;
    (void)slot_a;
L_0008:
    acc = (uint16_t)(arg_d);
    data = (uint16_t)(arg_e);
    arg_d = (uint16_t)(arg_d - 1U);
    arg_e = (uint16_t)(arg_e - 0U - (uint16_t)carry_flag);
    acc = (uint16_t)(acc | data);
    if ((acc) == 0U) { goto L_0094; }
    acc = (uint16_t)bank0_hw_debugger_mem_op(arg_a, arg_b);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    if ((uint16_t)(arg_b) < (uint16_t)(8U)) { goto L_003C; }
    if ((uint16_t)(arg_b) > (uint16_t)(8U)) { goto L_0062; }
    if (true) { goto L_0062; }
L_003C:
    acc = (uint16_t)switch_ram_bank(arg_c);
    slot_c = (uint16_t)(acc);
    dst = (uint16_t)(arg_f);
    seg_ds = seg_ds;
    arg_f = (uint16_t)(arg_f + 1U);
    src = (uint16_t)(slot_b);
    seg_es = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, src)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    acc = (uint16_t)switch_ram_bank(0U);
    goto L_0086;
L_0062:
    acc = (uint16_t)switch_rom_bank(arg_c);
    slot_c = (uint16_t)(acc);
    dst = (uint16_t)(arg_f);
    seg_ds = seg_ds;
    arg_f = (uint16_t)(arg_f + 1U);
    src = (uint16_t)(slot_b);
    seg_es = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_es, src)));
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    acc = (uint16_t)switch_rom_bank(slot_c);
L_0086:
    stk_sp = (uint16_t)(stk_sp + 2U);
    arg_a = (uint16_t)(arg_a + 1U);
    arg_b = (uint16_t)(arg_b + 0U + (uint16_t)carry_flag);
    goto L_0008;
L_0094:
    return acc;
}

/**
 * @brief post_dbg_write_nvram_byte @ E125:009A (phys 0xE12EA, 156 B, 54 insns)
 *        Switch RAM/ROM bank and invoke Bank 0 debugger NVRAM write
 */
uint16_t post_dbg_write_nvram_byte(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e, uint16_t arg_f)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    bool carry_flag = false;
    (void)slot_a;
L_0008:
    acc = (uint16_t)(arg_d);
    data = (uint16_t)(arg_e);
    arg_d = (uint16_t)(arg_d - 1U);
    arg_e = (uint16_t)(arg_e - 0U - (uint16_t)carry_flag);
    acc = (uint16_t)(acc | data);
    if ((acc) == 0U) { goto L_0096; }
    acc = (uint16_t)bank0_hw_debugger_mem_op(arg_a, arg_b);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    if ((uint16_t)(arg_b) < (uint16_t)(8U)) { goto L_003C; }
    if ((uint16_t)(arg_b) > (uint16_t)(8U)) { goto L_0063; }
    if (true) { goto L_0063; }
L_003C:
    acc = (uint16_t)switch_ram_bank(arg_c);
    slot_c = (uint16_t)(acc);
    dst = (uint16_t)(arg_f);
    seg_ds = seg_ds;
    arg_f = (uint16_t)(arg_f + 2U);
    src = (uint16_t)(slot_b);
    seg_es = seg_ds;
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)switch_ram_bank(0U);
    goto L_0088;
L_0063:
    acc = (uint16_t)switch_rom_bank(arg_c);
    slot_c = (uint16_t)(acc);
    dst = (uint16_t)(arg_f);
    seg_ds = seg_ds;
    arg_f = (uint16_t)(arg_f + 2U);
    src = (uint16_t)(slot_b);
    seg_es = seg_ds;
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)switch_rom_bank(slot_c);
L_0088:
    stk_sp = (uint16_t)(stk_sp + 2U);
    arg_a = (uint16_t)(arg_a + 2U);
    arg_b = (uint16_t)(arg_b + 0U + (uint16_t)carry_flag);
    goto L_0008;
L_0096:
    return acc;
}

/**
 * @brief post_dbg_read_bank_mem @ E125:0136 (phys 0xE1386, 141 B, 50 insns)
 *        Switch RAM/ROM bank and invoke Bank 0 debugger memory read
 */
uint16_t post_dbg_read_bank_mem(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e, uint16_t arg_f)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    bool carry_flag = false;
    (void)slot_a;
L_0008:
    acc = (uint16_t)(arg_d);
    data = (uint16_t)(arg_e);
    arg_d = (uint16_t)(arg_d - 1U);
    arg_e = (uint16_t)(arg_e - 0U - (uint16_t)carry_flag);
    acc = (uint16_t)(acc | data);
    if ((acc) == 0U) { goto L_0087; }
    acc = (uint16_t)bank0_hw_debugger_mem_op(arg_a, arg_b);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    if ((uint16_t)(arg_b) < (uint16_t)(8U)) { goto L_003C; }
    if ((uint16_t)(arg_b) > (uint16_t)(8U)) { goto L_005C; }
    if (true) { goto L_005C; }
L_003C:
    acc = (uint16_t)switch_ram_bank(arg_c);
    slot_c = (uint16_t)(acc);
    acc = (uint16_t)(arg_f);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    acc = (uint16_t)switch_ram_bank(0U);
    goto L_007A;
L_005C:
    acc = (uint16_t)switch_rom_bank(arg_c);
    slot_c = (uint16_t)(acc);
    acc = (uint16_t)(arg_f);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    mem_write8(seg_ds, dst, (uint8_t)(lo8(acc)));
    acc = (uint16_t)switch_rom_bank(slot_c);
L_007A:
    stk_sp = (uint16_t)(stk_sp + 2U);
    arg_a = (uint16_t)(arg_a + 1U);
    arg_b = (uint16_t)(arg_b + 0U + (uint16_t)carry_flag);
    goto L_0008;
L_0087:
    return acc;
}

/**
 * @brief post_dbg_write_bank_mem @ E125:01C3 (phys 0xE1413, 141 B, 50 insns)
 *        Switch RAM/ROM bank and invoke Bank 0 debugger memory write
 */
uint16_t post_dbg_write_bank_mem(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e, uint16_t arg_f)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    bool carry_flag = false;
    (void)slot_a;
L_0008:
    acc = (uint16_t)(arg_d);
    data = (uint16_t)(arg_e);
    arg_d = (uint16_t)(arg_d - 1U);
    arg_e = (uint16_t)(arg_e - 0U - (uint16_t)carry_flag);
    acc = (uint16_t)(acc | data);
    if ((acc) == 0U) { goto L_0087; }
    acc = (uint16_t)bank0_hw_debugger_mem_op(arg_a, arg_b);
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    if ((uint16_t)(arg_b) < (uint16_t)(8U)) { goto L_003C; }
    if ((uint16_t)(arg_b) > (uint16_t)(8U)) { goto L_005C; }
    if (true) { goto L_005C; }
L_003C:
    acc = (uint16_t)switch_ram_bank(arg_c);
    slot_c = (uint16_t)(acc);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    acc = (uint16_t)(arg_f);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)switch_ram_bank(0U);
    goto L_007A;
L_005C:
    acc = (uint16_t)switch_rom_bank(arg_c);
    slot_c = (uint16_t)(acc);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    acc = (uint16_t)(arg_f);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)switch_rom_bank(slot_c);
L_007A:
    stk_sp = (uint16_t)(stk_sp + 2U);
    arg_a = (uint16_t)(arg_a + 2U);
    arg_b = (uint16_t)(arg_b + 0U + (uint16_t)carry_flag);
    goto L_0008;
L_0087:
    return acc;
}

/**
 * @brief post_supervisor_diag_exec @ E14A:0000 (phys 0xE14A0, 144 B, 51 insns)
 *        Execute supervisor diagnostic test sequence and log faults
 */
uint16_t post_supervisor_diag_exec(void)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)post_run_diag_request_b(2U, acc, mem_read16(0xE14AU, 0x64U), mem_read16(0xE14AU, 0x66U));
    slot_b = (uint16_t)(acc);
    slot_a = (uint16_t)(data);
    dst = (uint16_t)(slot_b);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 4U))) != (uint8_t)(0xFEU)) { goto L_0036; }
    if ((uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 6U))) == (uint8_t)(3U)) { goto L_0050; }
L_0036:
    acc = (uint16_t)post_log_diagnostic_fault(2U, 1U, mem_read16(0xE14AU, 0x64U), mem_read16(0xE14AU, 0x66U));
L_0050:
    acc = (uint16_t)mem_pool_free_block(slot_b, slot_a);
    return acc;
    frame_bp = (uint16_t)(frame_bp - 1U);
    mem_write8(seg_ds, (uint16_t)(src + 0x73U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x73U)) & hi8(acc)));
    return acc;
}

/**
 * @brief post_ipc_exchange_diag @ E153:0000 (phys 0xE1530, 303 B, 111 insns)
 *        Send diagnostic IPC command and wait for response
 */
uint16_t post_ipc_exchange_diag(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    uint16_t slot_h = 0U;
    uint16_t slot_i = 0U;
    uint16_t slot_j = 0U;
    uint16_t slot_k = 0U;
    uint16_t slot_l = 0U;
    uint16_t slot_m = 0U;
    uint16_t slot_n = 0U;
    bool carry_flag = false;
    (void)slot_a;
    (void)slot_b;
    (void)slot_c;
    (void)slot_d;
    (void)slot_g;
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 10U)));
    if ((uint16_t)(acc) <= (uint16_t)(2U)) { goto L_0016; }
    goto L_0129;
L_0016:
    acc = (uint16_t)(acc << (1U & 0x1FU));
    base = (uint16_t)(acc);
    return acc;
    acc = (uint16_t)(acc & 0x2900U);
    mem_write16(seg_ds, (uint16_t)(base + dst), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + dst)) + frame_bp));
    dst = (uint16_t)(dst + acc);
    src = (uint16_t)(src + 1U);
    acc = (uint16_t)rt_common_helper_as();
    dst = (uint16_t)(mem_read16(0xE153U, 0x154U));
    seg_ds = mem_read16(0xE153U, (uint16_t)(0x154U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_g = (uint16_t)(acc);
    acc = set_lo8(acc, (uint8_t)(mem_read8(0xE153U, 0x158U)));
    slot_f = set_lo8(slot_f, (uint8_t)(lo8(acc)));
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U))) != (uint16_t)(0U)) { goto L_004C; }
    acc = set_lo8(acc, (uint8_t)(mem_read8(0xE153U, 0x159U)));
    goto L_0085;
L_004C:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_d = (uint16_t)(acc);
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_c = (uint16_t)(acc);
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 4U)));
    slot_b = (uint16_t)(acc);
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 6U)));
    slot_a = (uint16_t)(acc);
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U)));
    if ((uint16_t)(acc) != (uint16_t)(1U)) { goto L_0075; }
    acc = set_lo8(acc, (uint8_t)(mem_read8(0xE153U, 0x15AU)));
    goto L_0085;
L_0075:
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 8U)));
    if ((uint16_t)(acc) != (uint16_t)(2U)) { goto L_0088; }
    acc = set_lo8(acc, (uint8_t)(mem_read8(0xE153U, 0x15BU)));
L_0085:
    slot_e = set_lo8(slot_e, (uint8_t)(lo8(acc)));
L_0088:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)ipc_send_msg(0xF004U, slot_h, seg_ss, 0x0018U, acc);
    slot_n = (uint16_t)(0U);
    slot_m = (uint16_t)(0x0010U);
L_00AA:
    acc = (uint16_t)(acc - acc);
    dst = (uint16_t)(mem_read16(0xE153U, 0x154U));
    seg_ds = mem_read16(0xE153U, (uint16_t)(0x154U + 2U));
    acc = (uint16_t)ipc_recv_msg(mem_read16(seg_ds, dst), slot_k, seg_ss, 8U, acc);
    slot_l = (uint16_t)(acc);
    if ((acc) != 0U) { goto L_00E4; }
    acc = (uint16_t)(slot_n);
    data = (uint16_t)(slot_m);
    slot_n = (uint16_t)(slot_n - 1U);
    slot_m = (uint16_t)(slot_m - 0U - (uint16_t)carry_flag);
    if ((int16_t)(data) < 0) { goto L_00E4; }
    if ((data) != 0U) { goto L_00AA; }
    if ((acc) != 0U) { goto L_00AA; }
L_00E4:
    if ((uint16_t)(slot_l) != (uint16_t)(0U)) { goto L_0103; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)post_log_diagnostic_fault(2U, acc, mem_read16(0xE153U, 0x15CU), mem_read16(0xE153U, 0x15EU));
L_0103:
    if ((uint8_t)(lo8(slot_j)) != (uint8_t)(0xFEU)) { goto L_010F; }
    if ((uint8_t)(lo8(slot_i)) == (uint8_t)(3U)) { goto L_0129; }
L_010F:
    acc = (uint16_t)post_log_diagnostic_fault(2U, 1U, mem_read16(0xE153U, 0x15CU), mem_read16(0xE153U, 0x15EU));
L_0129:
    return acc;
}

/**
 * @brief post_init_diag_queue @ E153:012F (phys 0xE165F, 81 B, 38 insns)
 *        Create POST diagnostic IPC message queue
 */
uint16_t post_init_diag_queue(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    acc = (uint16_t)ipc_create_msg_queue(0x004EU, 1U, 0x001EU);
    dst = (uint16_t)(mem_read16(0xE153U, 0x154U));
    seg_ds = mem_read16(0xE153U, (uint16_t)(0x154U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + 1U));
    mem_write8(seg_ds, (uint16_t)(dst - 0x1E8U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst - 0x1E8U)) + lo8(data)));
    mem_write8(seg_ds, (uint16_t)(base + src + 1U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src + 1U)) | hi8(acc)));
    frame_bp = (uint16_t)(frame_bp - 1U);
    mem_write8(seg_ds, (uint16_t)(dst + 0x78U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 0x78U)) & hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(src + 0x73U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x73U)) & hi8(acc)));
    return acc;
}

/**
 * @brief post_rom_cksum_lo @ E16B:0000 (phys 0xE16B0, 71 B, 33 insns)
 *        POST[3]: Common/Lo ROM Fletcher-16 checksum test
 */
uint16_t post_rom_cksum_lo(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)post_verify_rom_tag_lo(arg_a, arg_b, 0U, 0xE000U, 1U);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, dst)) != (uint8_t)(0x30U)) { goto L_0043; }
    acc = (uint16_t)post_verify_rom_cksum_lo(dst, arg_b, 0x000CU, 0xE000U, 0x00FAU, 1U);
L_0043:
    return acc;
}

/**
 * @brief post_rom_loc_lo @ E16B:0047 (phys 0xE16F7, 71 B, 33 insns)
 *        POST[1]: Common/Lo ROM location tag test
 */
uint16_t post_rom_loc_lo(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)post_verify_rom_tag_lo(arg_a, arg_b, 1U, 0xE000U, 1U);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, dst)) != (uint8_t)(0x30U)) { goto L_0043; }
    acc = (uint16_t)post_verify_rom_cksum_lo(dst, arg_b, 0x000DU, 0xE000U, 0x00FBU, 1U);
L_0043:
    return acc;
}

/**
 * @brief post_bank_rom_loc_lo @ E16B:008E (phys 0xE173E, 69 B, 33 insns)
 *        POST[5]: Banked Lo ROM location tag test
 */
uint16_t post_bank_rom_loc_lo(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)post_verify_rom_tag_lo(arg_a, arg_b, 1U, 0x8000U, acc);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, dst)) != (uint8_t)(0x30U)) { goto L_0041; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)post_verify_rom_cksum_lo(dst, arg_b, 0x000DU, 0x8000U, 0x0099U, acc);
L_0041:
    return acc;
}

/**
 * @brief post_bank_rom_cksum_lo @ E16B:00D3 (phys 0xE1783, 77 B, 33 insns)
 *        POST[7]: Banked Lo ROM Fletcher-16 checksum test
 */
uint16_t post_bank_rom_cksum_lo(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)post_verify_rom_tag_lo(arg_a, arg_b, 0U, 0x8000U, acc);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, dst)) != (uint8_t)(0x30U)) { goto L_0041; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)post_verify_rom_cksum_lo(dst, arg_b, 0x000CU, 0x8000U, 0x0098U, acc);
L_0041:
    return acc;
}

/**
 * @brief post_rom_cksum_hi @ E17D:0000 (phys 0xE17D0, 67 B, 31 insns)
 *        POST[4]: Common/Hi ROM Fletcher-16 checksum test
 */
uint16_t post_rom_cksum_hi(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)post_verify_rom_tag_lo(arg_a, arg_b, 0U, 0xE000U, 1U);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, dst)) != (uint8_t)(0x30U)) { goto L_003F; }
    acc = (uint16_t)post_verify_rom_cksum_hi(dst, arg_b, 0U, 0xE000U, 1U);
L_003F:
    return acc;
}

/**
 * @brief post_rom_loc_hi @ E17D:0043 (phys 0xE1813, 67 B, 31 insns)
 *        POST[2]: Common/Hi ROM location tag test
 */
uint16_t post_rom_loc_hi(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)post_verify_rom_tag_lo(arg_a, arg_b, 1U, 0xE000U, 1U);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, dst)) != (uint8_t)(0x30U)) { goto L_003F; }
    acc = (uint16_t)post_verify_rom_cksum_hi(dst, arg_b, 1U, 0xE000U, 1U);
L_003F:
    return acc;
}

/**
 * @brief post_bank_rom_loc_hi @ E17D:0086 (phys 0xE1856, 65 B, 31 insns)
 *        POST[6]: Banked Hi ROM location tag test
 */
uint16_t post_bank_rom_loc_hi(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)post_verify_rom_tag_lo(arg_a, arg_b, 1U, 0x8000U, acc);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, dst)) != (uint8_t)(0x30U)) { goto L_003D; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)post_verify_rom_cksum_hi(dst, arg_b, 1U, 0x8000U, acc);
L_003D:
    return acc;
}

/**
 * @brief post_bank_rom_cksum_hi @ E17D:00C7 (phys 0xE1897, 73 B, 31 insns)
 *        POST[8]: Banked Hi ROM Fletcher-16 checksum test
 */
uint16_t post_bank_rom_cksum_hi(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)post_verify_rom_tag_lo(arg_a, arg_b, 0U, 0x8000U, acc);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, dst)) != (uint8_t)(0x30U)) { goto L_003D; }
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)post_verify_rom_cksum_hi(dst, arg_b, 0U, 0x8000U, acc);
L_003D:
    return acc;
}

/**
 * @brief post_call_hw_test_entry @ E18E:0000 (phys 0xE18E0, 33 B, 14 insns)
 *        Invoke Bank 0 hardware POST test suite entry
 */
uint16_t post_call_hw_test_entry(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    acc = (uint16_t)bank0_post_hw_test_entry(arg_a, arg_b, mem_read16(0xE18EU, 0x442U), mem_read16(0xE18EU, 0x444U));
    return acc;
}

/**
 * @brief post_test_mmu_bank_regs @ E18E:0021 (phys 0xE1901, 276 B, 108 insns)
 *        POST hardware test of MMU bank switching and I/O latches
 */
uint16_t post_test_mmu_bank_regs(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t cnt = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    outb(IO_PIT_IRQ_ACK, (uint8_t)(0x0040U));
    outb(IO_PIT_CTRL, (uint8_t)(0x00B0U));
    outb(IO_PIT_CH2, (uint8_t)(0x0064U));
    outb(IO_PIT_CH2, (uint8_t)(0x0064U));
    outb(IO_SYS_CTRL_8020, (uint8_t)(2U));
    outb(IO_PIT_IRQ_ACK, (uint8_t)(0x0080U));
    src = (uint16_t)(src - src);
L_006A:
    if ((uint16_t)(src) >= (uint16_t)(0x2E2CU)) { goto L_0073; }
    src = (uint16_t)(src + 1U);
    goto L_006A;
L_0073:
    outb(IO_PIT_IRQ_ACK, (uint8_t)(0x0040U));
    outb(IO_PIT_CTRL, (uint8_t)(0x00D8U));
    acc = (uint16_t)io_read8_to_u16_far(0x3104U, slot_b, seg_ss);
    acc = (uint16_t)io_read8_to_u16_far(0x3104U, slot_a, seg_ss);
    outb(IO_PIT_CTRL, (uint8_t)(0x00B0U));
    acc = (uint16_t)(acc - acc);
    outb(IO_SYS_CTRL_8020, (uint8_t)(acc));
    acc = (uint16_t)(slot_a);
    cnt = set_lo8(cnt, (uint8_t)(8U));
    acc = (uint16_t)(acc << (lo8(cnt) & 0x1FU));
    acc = (uint16_t)(acc + slot_b);
    slot_c = (uint16_t)(acc);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 1U), (uint16_t)(0x57C4U));
    mem_write16(seg_ds, (uint16_t)(dst + 5U), (uint16_t)(0x5804U));
    mem_write16(seg_ds, (uint16_t)(dst + 9U), (uint16_t)(acc));
    mem_write8(seg_ds, dst, (uint8_t)(0x30U));
    acc = (uint16_t)(slot_c);
    acc = (uint16_t)(acc - 0x57E4U);
    acc = (uint16_t)post_io_delay_tick(acc);
    if ((int16_t)(acc) <= (int16_t)(0x0020U)) { goto L_010E; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write8(seg_ds, dst, (uint8_t)(0x31U));
L_010E:
    return acc;
}

/**
 * @brief post_rom_wait_states @ E18E:0135 (phys 0xE1A15, 376 B, 129 insns)
 *        POST[0]: ROM wait-state / location verification
 */
uint16_t post_rom_wait_states(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    slot_a = (uint16_t)(0U);
    acc = (uint16_t)io_read8_to_u16_far(0x8040U, slot_b, seg_ss);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 1U), (uint16_t)(0x8040U));
    mem_write16(seg_ds, (uint16_t)(dst + 3U), (uint16_t)(0U));
    mem_write16(seg_ds, (uint16_t)(dst + 5U), (uint16_t)(0x0095U));
    mem_write16(seg_ds, (uint16_t)(dst + 9U), (uint16_t)(0x0095U));
    mem_write8(seg_ds, dst, (uint8_t)(0x30U));
    acc = (uint16_t)(slot_b);
    acc = (uint16_t)(acc & 0x0080U);
    if ((uint16_t)(acc) == (uint16_t)(0x0080U)) { goto L_0059; }
    slot_a = (uint16_t)(1U);
    mem_write8(seg_ds, dst, (uint8_t)(0x31U));
    mem_write16(seg_ds, (uint16_t)(dst + 5U), (uint16_t)(0x0080U));
    acc = (uint16_t)(slot_b);
    acc = (uint16_t)(acc & 0x0080U);
    mem_write16(seg_ds, (uint16_t)(dst + 9U), (uint16_t)(acc));
L_0059:
    acc = (uint16_t)(slot_b);
    acc = (uint16_t)(acc & 0x0040U);
    if ((uint16_t)(acc) != (uint16_t)(0x0040U)) { goto L_0083; }
    if ((uint16_t)(slot_a) != (uint16_t)(0U)) { goto L_0083; }
    slot_a = (uint16_t)(1U);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write8(seg_ds, dst, (uint8_t)(0x32U));
    mem_write16(seg_ds, (uint16_t)(dst + 5U), (uint16_t)(0U));
    acc = (uint16_t)(slot_b);
    acc = (uint16_t)(acc & 0x0040U);
    mem_write16(seg_ds, (uint16_t)(dst + 9U), (uint16_t)(acc));
L_0083:
    acc = (uint16_t)(slot_b);
    acc = (uint16_t)(acc & 0x0030U);
    if ((uint16_t)(acc) == (uint16_t)(0x0030U)) { goto L_0095; }
    if (((slot_b) & (0x0030U)) != 0U) { goto L_00B4; }
L_0095:
    if ((uint16_t)(slot_a) != (uint16_t)(0U)) { goto L_00B4; }
    slot_a = (uint16_t)(1U);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write8(seg_ds, dst, (uint8_t)(0x33U));
    mem_write16(seg_ds, (uint16_t)(dst + 5U), (uint16_t)(0x0010U));
    acc = (uint16_t)(slot_b);
    acc = (uint16_t)(acc & 0x0030U);
    mem_write16(seg_ds, (uint16_t)(dst + 9U), (uint16_t)(acc));
L_00B4:
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)io_read8_to_u8_far(acc, slot_e, seg_ss);
    slot_c = (uint16_t)(0U);
L_00C9:
    if ((int16_t)(slot_c) < (int16_t)(4U)) { goto L_00D2; }
    goto L_015E;
L_00D2:
    dst = (uint16_t)(slot_c);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)(acc - acc);
    outw(acc, mem_read16(0xE18EU, (uint16_t)(dst + 0x446U)));
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)io_read8_to_u8_far(acc, slot_d, seg_ss);
    slot_d = set_lo8(slot_d, (uint8_t)(lo8(slot_d) & 0x0FU));
    acc = (uint16_t)io_read8_to_u16_far(0x8040U, slot_b, seg_ss);
    slot_b = (uint16_t)(slot_b & 0x000FU);
    dst = (uint16_t)(slot_c);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)(slot_b);
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(0xE18EU, (uint16_t)(dst + 0x446U)))) { goto L_0131; }
    dst = (uint16_t)(slot_c);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = set_lo8(acc, (uint8_t)(lo8(slot_d)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    if ((uint16_t)(acc) == (uint16_t)(mem_read16(0xE18EU, (uint16_t)(dst + 0x446U)))) { goto L_0158; }
L_0131:
    if ((uint16_t)(slot_a) != (uint16_t)(0U)) { goto L_0158; }
    slot_a = (uint16_t)(1U);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write8(seg_ds, dst, (uint8_t)(0x34U));
    src = (uint16_t)(slot_c);
    src = (uint16_t)(src << (1U & 0x1FU));
    acc = (uint16_t)(mem_read16(0xE18EU, (uint16_t)(src + 0x446U)));
    mem_write16(seg_ds, (uint16_t)(dst + 5U), (uint16_t)(acc));
    acc = (uint16_t)(slot_b);
    acc = (uint16_t)(acc & 0x000FU);
    mem_write16(seg_ds, (uint16_t)(dst + 9U), (uint16_t)(acc));
L_0158:
    slot_c = (uint16_t)(slot_c + 1U);
    goto L_00C9;
L_015E:
    acc = set_lo8(acc, (uint8_t)(lo8(slot_e)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    acc = (uint16_t)(acc & 0x000FU);
    acc = (uint16_t)(acc - acc);
    outw(acc, acc);
    return acc;
}

/**
 * @brief post_verify_ram_banks @ E18E:02AD (phys 0xE1B8D, 31 B, 16 insns)
 *        POST entry wrapper for RAM bank verification
 */
uint16_t post_verify_ram_banks(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    acc = (uint16_t)post_march_test_ram_bank(arg_a, arg_b, 0xBFFEU, 0x3000U);
    return acc;
}

/**
 * @brief post_run_ext_hw_suite @ E18E:02CC (phys 0xE1BAC, 404 B, 145 insns)
 *        Run Bank 0 extended hardware POST test routines
 */
uint16_t post_run_ext_hw_suite(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    bool carry_flag = false;
    acc = (uint16_t)bank0_post_hw_test_a(0U, 0x2C00U, 0x8000U, arg_a, arg_b);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    if ((uint8_t)(mem_read8(seg_ds, dst)) == (uint8_t)(0x30U)) { goto L_002D; }
    goto L_016F;
L_002D:
    slot_a = (uint16_t)(0U);
L_0032:
    if ((uint16_t)(slot_a) < (uint16_t)(3U)) { goto L_003B; }
    goto L_016F;
L_003B:
    if ((uint16_t)(slot_a) == (uint16_t)(1U)) { goto L_0044; }
    goto L_00CC;
L_0044:
    dst = (uint16_t)(slot_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(slot_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)bank0_post_hw_test_b(mem_read16(0xE18EU, (uint16_t)(dst + 0x454U)), mem_read16(0xE18EU, (uint16_t)(dst + 0x456U)), 0U, 0x2C00U, mem_read16(0xE18EU, (uint16_t)(dst + 0x44EU)), 0x1C00U);
    dst = (uint16_t)(slot_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(slot_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)bank0_post_hw_test_a(mem_read16(0xE18EU, (uint16_t)(dst + 0x454U)), mem_read16(0xE18EU, (uint16_t)(dst + 0x456U)), mem_read16(0xE18EU, (uint16_t)(dst + 0x44EU)), slot_b, seg_ss);
    dst = (uint16_t)(slot_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(slot_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)bank0_post_hw_test_b(0U, 0x2C00U, mem_read16(0xE18EU, (uint16_t)(dst + 0x454U)), mem_read16(0xE18EU, (uint16_t)(dst + 0x456U)), mem_read16(0xE18EU, (uint16_t)(dst + 0x44EU)), 0xE400U);
    goto L_014A;
L_00CC:
    dst = (uint16_t)(slot_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(slot_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)bank0_post_hw_test_c(mem_read16(0xE18EU, (uint16_t)(dst + 0x454U)), mem_read16(0xE18EU, (uint16_t)(dst + 0x456U)), 0U, 0x2C00U, mem_read16(0xE18EU, (uint16_t)(dst + 0x44EU)));
    dst = (uint16_t)(slot_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(slot_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)bank0_post_hw_test_a(mem_read16(0xE18EU, (uint16_t)(dst + 0x454U)), mem_read16(0xE18EU, (uint16_t)(dst + 0x456U)), mem_read16(0xE18EU, (uint16_t)(dst + 0x44EU)), slot_b, seg_ss);
    dst = (uint16_t)(slot_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(slot_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)bank0_post_hw_test_c(0U, 0x2C00U, mem_read16(0xE18EU, (uint16_t)(dst + 0x454U)), mem_read16(0xE18EU, (uint16_t)(dst + 0x456U)), mem_read16(0xE18EU, (uint16_t)(dst + 0x44EU)));
L_014A:
    if ((uint8_t)(lo8(slot_b)) != (uint8_t)(0x31U)) { goto L_0169; }
    memcpy_far_ds(arg_a, arg_b, slot_b);
    goto L_016F;
L_0169:
    slot_a = (uint16_t)(slot_a + 1U);
    goto L_0032;
L_016F:
    return acc;
    return acc;
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0x1E1U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0x1E1U)) + lo8(cnt)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + lo8(acc)));
    mem_write8(seg_ds, src, (uint8_t)(mem_read8(seg_ds, src) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + 0x80U));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc) + (uint16_t)carry_flag));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    return acc;
}

/**
 * @brief post_verify_rom_tag_lo @ E1D4:0000 (phys 0xE1D40, 146 B, 53 insns)
 *        Switch ROM bank and verify low-byte ROM location tag
 */
uint16_t post_verify_rom_tag_lo(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    (void)arg_b;
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    (void)slot_f;
    slot_a = (uint16_t)(0U);
    slot_b = (uint16_t)(0U);
    acc = (uint16_t)switch_rom_bank(arg_e);
    slot_c = (uint16_t)(acc);
    acc = (uint16_t)(arg_c);
    data = (uint16_t)(arg_d);
    acc = (uint16_t)(acc + 8U);
    slot_e = (uint16_t)(acc);
    slot_d = (uint16_t)(data);
    acc = (uint16_t)(acc + 1U);
    acc = (uint16_t)(acc + 1U);
    slot_g = (uint16_t)(acc);
    slot_f = (uint16_t)(data);
    dst = (uint16_t)(slot_e);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    slot_a = (uint16_t)(acc);
    dst = (uint16_t)(slot_g);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    slot_b = (uint16_t)(acc);
    acc = (uint16_t)post_busy_delay_loop(slot_e, slot_d);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 1U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 3U), (uint16_t)(data));
    mem_write16(seg_ds, (uint16_t)(dst + 5U), (uint16_t)(0x00FFU));
    acc = (uint16_t)(slot_b);
    acc = (uint16_t)(acc ^ slot_a);
    mem_write16(seg_ds, (uint16_t)(dst + 9U), (uint16_t)(acc));
    mem_write8(seg_ds, dst, (uint8_t)(0x30U));
    acc = (uint16_t)switch_rom_bank(slot_c);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 9U)));
    if ((uint16_t)(acc) == (uint16_t)(0x00FFU)) { goto L_008C; }
    mem_write8(seg_ds, dst, (uint8_t)(0x31U));
L_008C:
    return acc;
}

/**
 * @brief post_verify_rom_cksum_hi @ E1D4:0092 (phys 0xE1DD2, 156 B, 59 insns)
 *        Switch ROM bank and verify high-byte ROM Fletcher-16 checksum
 */
uint16_t post_verify_rom_cksum_hi(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e)
{
    (void)arg_b;
    uint16_t acc = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    (void)slot_d;
    (void)slot_f;
    acc = (uint16_t)switch_rom_bank(arg_e);
    slot_c = (uint16_t)(acc);
    acc = (uint16_t)fletcher16_rom_seg(arg_c);
    slot_b = (uint16_t)(acc);
    acc = (uint16_t)(arg_c);
    data = (uint16_t)(arg_d);
    slot_e = (uint16_t)(acc);
    slot_d = (uint16_t)(data);
    acc = (uint16_t)(arg_c);
    data = (uint16_t)(arg_d);
    acc = (uint16_t)(acc + 1U);
    acc = (uint16_t)(acc + 1U);
    slot_g = (uint16_t)(acc);
    slot_f = (uint16_t)(data);
    dst = (uint16_t)(slot_g);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    src = (uint16_t)(acc);
    dst = (uint16_t)(slot_e);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    cnt = set_lo8(cnt, (uint8_t)(8U));
    acc = (uint16_t)(acc << (lo8(cnt) & 0x1FU));
    acc = (uint16_t)(acc + src);
    slot_a = (uint16_t)(acc);
    acc = (uint16_t)switch_rom_bank(slot_c);
    acc = (uint16_t)post_busy_delay_loop(arg_c, arg_d);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 1U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 3U), (uint16_t)(data));
    acc = (uint16_t)(slot_a);
    mem_write16(seg_ds, (uint16_t)(dst + 5U), (uint16_t)(acc));
    acc = (uint16_t)(slot_b);
    mem_write16(seg_ds, (uint16_t)(dst + 9U), (uint16_t)(acc));
    mem_write8(seg_ds, dst, (uint8_t)(0x30U));
    acc = (uint16_t)(slot_b);
    if ((uint16_t)(acc) == (uint16_t)(slot_a)) { goto L_0096; }
    mem_write8(seg_ds, dst, (uint8_t)(0x32U));
L_0096:
    return acc;
}

/**
 * @brief post_verify_rom_cksum_lo @ E1D4:012E (phys 0xE1E6E, 184 B, 72 insns)
 *        Switch ROM bank and verify low-byte ROM Fletcher-16 checksum
 */
uint16_t post_verify_rom_cksum_lo(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e, uint16_t arg_f)
{
    (void)arg_b;
    (void)arg_d;
    uint16_t acc = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    acc = (uint16_t)switch_rom_bank(arg_f);
    slot_a = (uint16_t)(acc);
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst - 8U))));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst - 6U))));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    slot_e = (uint16_t)(acc);
    slot_d = (uint16_t)(data);
    acc = (uint16_t)(slot_c);
    data = (uint16_t)(slot_b);
    cnt = (uint16_t)(8U);
L_003A:
    acc = (uint16_t)(acc << (1U & 0x1FU));
    data = (uint16_t)(rotl16(data, (uint8_t)(1U)));
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_003A; }
    acc = (uint16_t)(acc | slot_e);
    data = (uint16_t)(data | slot_d);
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst - 4U))));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    slot_e = (uint16_t)(acc);
    slot_d = (uint16_t)(data);
    acc = (uint16_t)(slot_c);
    data = (uint16_t)(slot_b);
    cnt = (uint16_t)(8U);
L_0064:
    acc = (uint16_t)(acc << (1U & 0x1FU));
    data = (uint16_t)(rotl16(data, (uint8_t)(1U)));
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_0064; }
    acc = (uint16_t)(acc | slot_e);
    data = (uint16_t)(data | slot_d);
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(data);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 1U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 3U), (uint16_t)(data));
    acc = (uint16_t)(arg_e);
    mem_write16(seg_ds, (uint16_t)(dst + 5U), (uint16_t)(acc));
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 9U), (uint16_t)(acc));
    mem_write8(seg_ds, dst, (uint8_t)(0x30U));
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, dst)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    if ((uint16_t)(acc) == (uint16_t)(arg_e)) { goto L_00A7; }
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write8(seg_ds, dst, (uint8_t)(0x32U));
L_00A7:
    acc = (uint16_t)switch_rom_bank(slot_a);
    return acc;
}

/**
 * @brief post_march_test_ram_bank @ E1D4:01E6 (phys 0xE1F26, 238 B, 82 insns)
 *        Execute walking-pattern march test on selected RAM bank
 */
uint16_t post_march_test_ram_bank(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d)
{
    (void)arg_b;
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    uint16_t slot_g = 0U;
    (void)slot_c;
    slot_a = (uint16_t)(0U);
    acc = (uint16_t)post_busy_delay_loop(arg_c, arg_d);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    mem_write16(seg_ds, (uint16_t)(dst + 1U), (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 3U), (uint16_t)(data));
    src = (uint16_t)(mem_read16(0xE1D4U, 0x2D0U));
    seg_es = mem_read16(0xE1D4U, (uint16_t)(0x2D0U + 2U));
    acc = (uint16_t)(mem_read16(seg_es, (uint16_t)(src + 0x1EU)));
    mem_write16(seg_ds, (uint16_t)(dst + 5U), (uint16_t)(acc));
    acc = (uint16_t)(mem_read16(seg_es, (uint16_t)(src + 0x1EU)));
    mem_write16(seg_ds, (uint16_t)(dst + 9U), (uint16_t)(acc));
    mem_write8(seg_ds, dst, (uint8_t)(0x30U));
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_b = (uint16_t)(acc);
    acc = (uint16_t)(arg_c);
    slot_d = (uint16_t)(acc);
    slot_c = (uint16_t)(data);
    slot_e = (uint16_t)(0U);
L_0052:
    if ((uint16_t)(slot_e) < (uint16_t)(0x0010U)) { goto L_005B; }
    goto L_00DB;
L_005B:
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    slot_g = (uint16_t)(acc);
    slot_f = (uint16_t)(data);
    dst = (uint16_t)(slot_g);
    seg_ds = seg_ds;
    src = (uint16_t)(slot_e);
    src = (uint16_t)(src << (1U & 0x1FU));
    src = (uint16_t)(src + mem_read16(0xE1D4U, 0x2D0U));
    seg_es = (uint16_t)(mem_read16(0xE1D4U, 0x2D2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    dst = (uint16_t)(slot_e);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xE1D4U, 0x2D0U));
    seg_ds = (uint16_t)(mem_read16(0xE1D4U, 0x2D2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_f = (uint16_t)(acc);
    src = (uint16_t)(slot_d);
    seg_es = seg_ds;
    dst = (uint16_t)(mem_read16(seg_es, src));
    seg_ds = mem_read16(seg_es, (uint16_t)(src + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) == (uint16_t)(slot_f)) { goto L_00D5; }
    if ((uint16_t)(slot_a) != (uint16_t)(0U)) { goto L_00D5; }
    src = (uint16_t)(slot_e);
    src = (uint16_t)(src << (1U & 0x1FU));
    src = (uint16_t)(src + mem_read16(0xE1D4U, 0x2D0U));
    seg_es = (uint16_t)(mem_read16(0xE1D4U, 0x2D2U));
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, (uint16_t)(dst + 5U), (uint16_t)(acc));
    dst = (uint16_t)(slot_d);
    seg_ds = seg_ds;
    src = (uint16_t)(mem_read16(seg_ds, dst));
    seg_es = mem_read16(seg_ds, (uint16_t)(dst + 2U));
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, (uint16_t)(dst + 9U), (uint16_t)(acc));
    mem_write8(seg_ds, dst, (uint8_t)(0x31U));
    slot_a = (uint16_t)(1U);
L_00D5:
    slot_e = (uint16_t)(slot_e + 1U);
    goto L_0052;
L_00DB:
    dst = (uint16_t)(arg_c);
    seg_ds = seg_ds;
    acc = (uint16_t)(slot_b);
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    return acc;
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + 1U));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + hi8(acc)));
    return acc;
}

/**
 * @brief post_io_test_pic_mask @ E206:0000 (phys 0xE2060, 103 B, 40 insns)
 *        POST I/O test: read/write 8259A PIC interrupt mask register
 */
uint16_t post_io_test_pic_mask(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t slot_a = 0U;
    dst = (uint16_t)(arg_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)io_read8_to_u16_far(mem_read16(0xE206U, (uint16_t)(dst + 0x862U)), slot_a, seg_ss);
    if ((uint16_t)(arg_b) != (uint16_t)(1U)) { goto L_0039; }
    dst = (uint16_t)(arg_c);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xE206U, 0x7FEU));
    seg_ds = (uint16_t)(mem_read16(0xE206U, 0x800U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc | slot_a);
    goto L_0046;
L_0039:
    dst = (uint16_t)(arg_c);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)(mem_read16(0xE206U, (uint16_t)(dst + 0x852U)));
    acc = (uint16_t)(acc & slot_a);
L_0046:
    slot_a = (uint16_t)(acc);
    acc = set_lo8(acc, (uint8_t)(lo8(slot_a)));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    dst = (uint16_t)(arg_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    outb(mem_read16(0xE206U, (uint16_t)(dst + 0x862U)), (uint8_t)(acc));
    return acc;
}

/**
 * @brief post_io_get_test_table @ E206:0067 (phys 0xE20C7, 55 B, 23 insns)
 *        Return pointer to POST hardware I/O test descriptor
 */
uint16_t post_io_get_test_table(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    src = (uint16_t)(0x0020U);
L_0008:
    if ((int16_t)(src) >= (int16_t)(0x0100U)) { goto L_0033; }
    base = (uint16_t)(src);
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + mem_read16(0xE206U, 0x802U));
    seg_es = (uint16_t)(mem_read16(0xE206U, 0x804U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    acc = (uint16_t)(mem_read16(0xE206U, 0x806U));
    data = (uint16_t)(mem_read16(0xE206U, 0x808U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    src = (uint16_t)(src + 1U);
    goto L_0008;
L_0033:
    return acc;
}

/**
 * @brief post_io_test_pit_counter @ E206:009E (phys 0xE20FE, 81 B, 32 insns)
 *        POST I/O test: verify 8253/8254 PIT counter latch
 */
uint16_t post_io_test_pit_counter(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t slot_a = 0U;
    dst = (uint16_t)(arg_a);
    acc = set_lo8(acc, (uint8_t)(mem_read8(0xE206U, (uint16_t)(dst + 0x868U))));
    acc = set_hi8(acc, (uint8_t)(hi8(acc) - hi8(acc)));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    outb(mem_read16(0xE206U, (uint16_t)(dst + 0x86CU)), (uint8_t)(acc));
    dst = (uint16_t)(arg_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    acc = (uint16_t)io_read8_to_u16_far(mem_read16(0xE206U, (uint16_t)(dst + 0x86CU)), slot_a, seg_ss);
    dst = (uint16_t)(arg_b);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xE206U, 0x7FEU));
    seg_ds = (uint16_t)(mem_read16(0xE206U, 0x800U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    acc = (uint16_t)(acc & slot_a);
    return acc;
}

/**
 * @brief post_io_run_register_suite @ E206:00EF (phys 0xE214F, 620 B, 52 insns)
 *        Run comprehensive POST I/O port register test suite
 */
uint16_t post_io_run_register_suite(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    src = (uint16_t)(arg_a);
    base = (uint16_t)(src);
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base << (1U & 0x1FU));
    base = (uint16_t)(base + mem_read16(0xE206U, 0x802U));
    seg_es = (uint16_t)(mem_read16(0xE206U, 0x804U));
    dst = (uint16_t)(mem_read16(seg_es, base));
    seg_ds = mem_read16(seg_es, (uint16_t)(base + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    dst = (uint16_t)(mem_read16(0xE206U, 0x80AU));
    seg_ds = mem_read16(0xE206U, (uint16_t)(0x80AU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    mem_write16(seg_ds, (uint16_t)(dst + 2U), (uint16_t)(data));
    dst = (uint16_t)(mem_read16(0xE206U, 0x80EU));
    seg_ds = mem_read16(0xE206U, (uint16_t)(0x80EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0x00FFU));
    dst = (uint16_t)(mem_read16(0xE206U, 0x812U));
    seg_ds = mem_read16(0xE206U, (uint16_t)(0x812U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(src));
    acc = (uint16_t)(src);
    acc = (uint16_t)(acc - 0x0022U);
    if ((uint16_t)(acc) <= (uint16_t)(0x001CU)) { goto L_0047; }
    return acc;
L_0047:
    acc = (uint16_t)(acc << (1U & 0x1FU));
    base = (uint16_t)(acc);
    return acc;
    acc = (uint16_t)(acc ^ 0xD903U);
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + src));
    base = (uint16_t)(base + mem_read16(seg_ds, (uint16_t)(base + dst + 2U)));
    acc = (uint16_t)(acc ^ 0x9903U);
    base = set_hi8(base, (uint8_t)(hi8(base) + mem_read8(seg_ds, (uint16_t)(base + dst - 0x27FEU))));
    data = set_hi8(data, (uint8_t)(hi8(data) + mem_read8(seg_ds, dst)));
    src = (uint16_t)(src + dst);
    data = set_hi8(data, (uint8_t)(hi8(data) + mem_read8(seg_ds, dst)));
    dst = (uint16_t)(dst + cnt);
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + src));
    src = (uint16_t)(src + mem_read16(seg_ds, dst));
    src = (uint16_t)(src + mem_read16(seg_ds, dst));
    src = (uint16_t)(src + mem_read16(seg_ds, dst));
    src = (uint16_t)(src + mem_read16(seg_ds, dst));
    src = (uint16_t)(src + mem_read16(seg_ds, dst));
    src = (uint16_t)(src + mem_read16(seg_ds, dst));
    src = (uint16_t)(src + mem_read16(seg_ds, dst));
    src = (uint16_t)(src + mem_read16(seg_ds, dst));
    base = (uint16_t)(base + mem_read16(seg_ds, (uint16_t)(base + dst - 0x46FFU)));
    mem_write16(seg_ds, (uint16_t)(base + dst + 2U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + dst + 2U)) + dst));
    acc = (uint16_t)(acc ^ 0x1903U);
    base = set_hi8(base, (uint8_t)(hi8(base) + mem_read8(seg_ds, (uint16_t)(base + dst))));
    data = set_lo8(data, (uint8_t)(lo8(data) + mem_read8(seg_ds, 0x8B03U)));
    return acc;
}

/**
 * @brief post_io_check_status_bits @ E206:035B (phys 0xE23BB, 45 B, 19 insns)
 *        Verify expected status register bitmask in POST
 */
uint16_t post_io_check_status_bits(uint16_t arg_a)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    dst = (uint16_t)(arg_a);
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst << (1U & 0x1FU));
    dst = (uint16_t)(dst + mem_read16(0xE206U, 0x802U));
    seg_ds = (uint16_t)(mem_read16(0xE206U, 0x804U));
    src = (uint16_t)(mem_read16(seg_ds, dst));
    seg_es = mem_read16(seg_ds, (uint16_t)(dst + 2U));
    dst = (uint16_t)(mem_read16(0xE206U, 0x80AU));
    seg_ds = mem_read16(0xE206U, (uint16_t)(0x80AU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    data = (uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 2U)));
    mem_write16(seg_es, src, (uint16_t)(acc));
    mem_write16(seg_es, (uint16_t)(src + 2U), (uint16_t)(data));
    return acc;
}

/**
 * @brief post_io_write_diag_latch_a @ E206:0388 (phys 0xE23E8, 57 B, 26 insns)
 *        Write diagnostic pattern A to hardware test latch
 */
uint16_t post_io_write_diag_latch_a(void)
{
    uint16_t acc = 0U;
    outb(IO_PIC_MASTER_CMD, (uint8_t)(0x0020U));
    outb(IO_PIC_SLAVE1_CMD, (uint8_t)(0x0020U));
    outb(IO_PIC_SLAVE2_CMD, (uint8_t)(0x0020U));
    return acc;
}

/**
 * @brief post_io_test_duart_regs @ E206:03C1 (phys 0xE2421, 76 B, 33 insns)
 *        POST I/O test: verify SCN2681 DUART scratch/mode registers
 */
uint16_t post_io_test_duart_regs(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    src = (uint16_t)(mem_read16(0xE206U, 0x812U));
    seg_es = mem_read16(0xE206U, (uint16_t)(0x812U + 2U));
    dst = (uint16_t)(mem_read16(0xE206U, 0x80EU));
    seg_ds = mem_read16(0xE206U, (uint16_t)(0x80EU + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    outb(IO_PIT_CTRL, (uint8_t)(0x0034U));
    acc = (uint16_t)io_read8_to_u16_far(0x3200U, slot_a, seg_ss);
    outb(IO_PIC_MASTER_CMD, (uint8_t)(0x0020U));
    return acc;
}

/**
 * @brief post_io_write_diag_latch_b @ E206:040D (phys 0xE246D, 72 B, 30 insns)
 *        Write diagnostic pattern B to hardware test latch
 */
uint16_t post_io_write_diag_latch_b(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    src = (uint16_t)(mem_read16(0xE206U, 0x812U));
    seg_es = mem_read16(0xE206U, (uint16_t)(0x812U + 2U));
    dst = (uint16_t)(mem_read16(0xE206U, 0x80EU));
    seg_ds = mem_read16(0xE206U, (uint16_t)(0x80EU + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    outb(IO_PIT_CTRL, (uint8_t)(0x0070U));
    outb(IO_PIC_MASTER_CMD, (uint8_t)(0x0020U));
    outb(IO_PIC_SLAVE2_CMD, (uint8_t)(0x0020U));
    return acc;
}

/**
 * @brief post_io_write_diag_latch_c @ E206:0455 (phys 0xE24B5, 72 B, 30 insns)
 *        Write diagnostic pattern C to hardware test latch
 */
uint16_t post_io_write_diag_latch_c(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    src = (uint16_t)(mem_read16(0xE206U, 0x812U));
    seg_es = mem_read16(0xE206U, (uint16_t)(0x812U + 2U));
    dst = (uint16_t)(mem_read16(0xE206U, 0x80EU));
    seg_ds = mem_read16(0xE206U, (uint16_t)(0x80EU + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    outb(IO_PIT_CTRL, (uint8_t)(0x00B0U));
    outb(IO_PIC_MASTER_CMD, (uint8_t)(0x0020U));
    outb(IO_PIC_SLAVE2_CMD, (uint8_t)(0x0020U));
    return acc;
}

/**
 * @brief post_io_write_aux_latch @ E206:049D (phys 0xE24FD, 56 B, 24 insns)
 *        Write auxiliary control latch during POST
 */
uint16_t post_io_write_aux_latch(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    src = (uint16_t)(mem_read16(0xE206U, 0x812U));
    seg_es = mem_read16(0xE206U, (uint16_t)(0x812U + 2U));
    dst = (uint16_t)(mem_read16(0xE206U, 0x80EU));
    seg_ds = mem_read16(0xE206U, (uint16_t)(0x80EU + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    outb(IO_8279_CMD_STAT, (uint8_t)(0x00E0U));
    outb(IO_PIC_MASTER_CMD, (uint8_t)(0x0020U));
    return acc;
}

/**
 * @brief post_io_write_gpib_mask @ E206:04D5 (phys 0xE2535, 72 B, 30 insns)
 *        Write TMS9914A GPIB mask register during POST
 */
uint16_t post_io_write_gpib_mask(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    src = (uint16_t)(mem_read16(0xE206U, 0x812U));
    seg_es = mem_read16(0xE206U, (uint16_t)(0x812U + 2U));
    dst = (uint16_t)(mem_read16(0xE206U, 0x80EU));
    seg_ds = mem_read16(0xE206U, (uint16_t)(0x80EU + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    outb(IO_DSY_IPC_CTRL, (uint8_t)(0x0018U));
    outb(IO_PIC_MASTER_CMD, (uint8_t)(0x0020U));
    outb(IO_PIC_SLAVE1_CMD, (uint8_t)(0x0020U));
    return acc;
}

/**
 * @brief post_io_test_centronics @ E206:051D (phys 0xE257D, 92 B, 39 insns)
 *        POST I/O test: verify Centronics parallel port loopback
 */
uint16_t post_io_test_centronics(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    outb(IO_PIT_IRQ_ACK, (uint8_t)(0x0040U));
    acc = (uint16_t)io_read8_to_u8_far(0x4206U, slot_a, seg_ss);
    src = (uint16_t)(mem_read16(0xE206U, 0x812U));
    seg_es = mem_read16(0xE206U, (uint16_t)(0x812U + 2U));
    dst = (uint16_t)(mem_read16(0xE206U, 0x80EU));
    seg_ds = mem_read16(0xE206U, (uint16_t)(0x80EU + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    outb(IO_PIC_MASTER_CMD, (uint8_t)(0x0020U));
    outb(IO_PIC_SLAVE2_CMD, (uint8_t)(0x0020U));
    return acc;
}

/**
 * @brief post_io_test_8279_kbd @ E206:0579 (phys 0xE25D9, 92 B, 39 insns)
 *        POST I/O test: verify Intel 8279 keyboard/display controller
 */
uint16_t post_io_test_8279_kbd(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    acc = (uint16_t)io_read8_to_u8_far(0x6106U, slot_a, seg_ss);
    outb(IO_PIT_IRQ_ACK, (uint8_t)(0x0040U));
    src = (uint16_t)(mem_read16(0xE206U, 0x812U));
    seg_es = mem_read16(0xE206U, (uint16_t)(0x812U + 2U));
    dst = (uint16_t)(mem_read16(0xE206U, 0x80EU));
    seg_ds = mem_read16(0xE206U, (uint16_t)(0x80EU + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    outb(IO_PIC_MASTER_CMD, (uint8_t)(0x0020U));
    outb(IO_PIC_SLAVE2_CMD, (uint8_t)(0x0020U));
    return acc;
}

/**
 * @brief post_io_write_fp_ctrl @ E206:05D5 (phys 0xE2635, 56 B, 24 insns)
 *        Write front-panel control port during POST
 */
uint16_t post_io_write_fp_ctrl(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    src = (uint16_t)(mem_read16(0xE206U, 0x812U));
    seg_es = mem_read16(0xE206U, (uint16_t)(0x812U + 2U));
    dst = (uint16_t)(mem_read16(0xE206U, 0x80EU));
    seg_ds = mem_read16(0xE206U, (uint16_t)(0x80EU + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    outb(IO_CENTRONICS_CTRL, (uint8_t)(0x000CU));
    outb(IO_PIC_MASTER_CMD, (uint8_t)(0x0020U));
    return acc;
}

/**
 * @brief post_io_test_dsy_ipc @ E206:060D (phys 0xE266D, 76 B, 33 insns)
 *        POST I/O test: verify Display Subsystem IPC register
 */
uint16_t post_io_test_dsy_ipc(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    src = (uint16_t)(mem_read16(0xE206U, 0x812U));
    seg_es = mem_read16(0xE206U, (uint16_t)(0x812U + 2U));
    dst = (uint16_t)(mem_read16(0xE206U, 0x80EU));
    seg_ds = mem_read16(0xE206U, (uint16_t)(0x80EU + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)io_read8_to_u16_far(0x4100U, slot_a, seg_ss);
    outb(IO_PIC_MASTER_CMD, (uint8_t)(0x0020U));
    outb(IO_PIC_SLAVE2_CMD, (uint8_t)(0x0020U));
    return acc;
}

/**
 * @brief post_io_test_wca_ctrl_a @ E206:0659 (phys 0xE26B9, 81 B, 32 insns)
 *        POST I/O test: WCA diagnostic control bit pattern A
 */
uint16_t post_io_test_wca_ctrl_a(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    dst = (uint16_t)(mem_read16(0xE206U, 0x84EU));
    seg_ds = mem_read16(0xE206U, (uint16_t)(0x84EU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    src = (uint16_t)(mem_read16(0xE206U, 0x812U));
    seg_es = mem_read16(0xE206U, (uint16_t)(0x812U + 2U));
    dst = (uint16_t)(mem_read16(0xE206U, 0x80EU));
    seg_ds = mem_read16(0xE206U, (uint16_t)(0x80EU + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)banked_svc_helper_at(3U, 1U);
    outb(IO_PIC_MASTER_CMD, (uint8_t)(0x0020U));
    outb(IO_PIC_SLAVE1_CMD, (uint8_t)(0x0020U));
    return acc;
}

/**
 * @brief post_io_test_wca_ctrl_b @ E206:06AA (phys 0xE270A, 72 B, 30 insns)
 *        POST I/O test: WCA diagnostic control bit pattern B
 */
uint16_t post_io_test_wca_ctrl_b(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    src = (uint16_t)(mem_read16(0xE206U, 0x812U));
    seg_es = mem_read16(0xE206U, (uint16_t)(0x812U + 2U));
    dst = (uint16_t)(mem_read16(0xE206U, 0x80EU));
    seg_ds = mem_read16(0xE206U, (uint16_t)(0x80EU + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)banked_svc_helper_at(4U, 1U);
    outb(IO_PIC_MASTER_CMD, (uint8_t)(0x0020U));
    outb(IO_PIC_SLAVE1_CMD, (uint8_t)(0x0020U));
    return acc;
}

/**
 * @brief post_io_test_wca_ctrl_c @ E206:06F2 (phys 0xE2752, 72 B, 30 insns)
 *        POST I/O test: WCA diagnostic control bit pattern C
 */
uint16_t post_io_test_wca_ctrl_c(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    src = (uint16_t)(mem_read16(0xE206U, 0x812U));
    seg_es = mem_read16(0xE206U, (uint16_t)(0x812U + 2U));
    dst = (uint16_t)(mem_read16(0xE206U, 0x80EU));
    seg_ds = mem_read16(0xE206U, (uint16_t)(0x80EU + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)banked_svc_helper_at(2U, 1U);
    outb(IO_PIC_MASTER_CMD, (uint8_t)(0x0020U));
    outb(IO_PIC_SLAVE1_CMD, (uint8_t)(0x0020U));
    return acc;
}

/**
 * @brief post_io_test_pic_cascade @ E206:073A (phys 0xE279A, 104 B, 44 insns)
 *        POST I/O test: verify cascaded 8259A PIC registers
 */
uint16_t post_io_test_pic_cascade(void)
{
    uint16_t acc = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t src = 0U;
    src = (uint16_t)(mem_read16(0xE206U, 0x812U));
    seg_es = mem_read16(0xE206U, (uint16_t)(0x812U + 2U));
    dst = (uint16_t)(mem_read16(0xE206U, 0x80EU));
    seg_ds = mem_read16(0xE206U, (uint16_t)(0x80EU + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)post_io_test_pic_mask(acc, acc, 1U);
    acc = (uint16_t)post_io_test_pic_mask(acc, 1U, 4U);
    acc = (uint16_t)(acc - acc);
    outb(IO_FP_LED_CTRL_2, (uint8_t)(acc));
    outb(IO_PIC_MASTER_CMD, (uint8_t)(0x0020U));
    outb(IO_PIC_SLAVE1_CMD, (uint8_t)(0x0020U));
    return acc;
}

/**
 * @brief post_io_test_all_peripherals @ E206:07A2 (phys 0xE2802, 462 B, 82 insns)
 *        POST I/O test: full peripheral port walking-bit verification
 */
uint16_t post_io_test_all_peripherals(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_es = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    bool carry_flag = false;
    src = (uint16_t)(mem_read16(0xE206U, 0x812U));
    seg_es = mem_read16(0xE206U, (uint16_t)(0x812U + 2U));
    dst = (uint16_t)(mem_read16(0xE206U, 0x80EU));
    seg_ds = mem_read16(0xE206U, (uint16_t)(0x80EU + 2U));
    acc = (uint16_t)(mem_read16(seg_es, src));
    mem_write16(seg_ds, dst, (uint16_t)(acc));
    acc = (uint16_t)(acc - acc);
    outb(IO_AUX_IRQ_STAT, (uint8_t)(acc));
    acc = (uint16_t)io_read8_to_u8_far(0x3720U, slot_a, seg_ss);
    outb(IO_PIC_MASTER_CMD, (uint8_t)(0x0020U));
    outb(IO_PIC_SLAVE2_CMD, (uint8_t)(0x0020U));
    return acc;
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) + 1U));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) & 0x22U));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + 0U));
    { uint16_t swap_tmp = cnt; cnt = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_0071; }
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - 2U - (uint16_t)carry_flag));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - 0U - (uint16_t)carry_flag));
L_0071:
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - 0U - (uint16_t)carry_flag));
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0xE2U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0xE2U)) + lo8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + 0xE2U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0xE2U)) + lo8(cnt)));
    mem_write8(seg_ds, (uint16_t)(base + src + 0xE2U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src + 0xE2U)) + lo8(data)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src + 0xE2U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src + 0xE2U)) + lo8(data)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0xE2U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0xE2U)) + lo8(data)));
    mem_write8(seg_ds, (uint16_t)(src + 0xE2U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0xE2U)) + lo8(data)));
    mem_write8(seg_ds, (uint16_t)(dst + 0xE2U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 0xE2U)) + lo8(data)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + 0xE2U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + 0xE2U)) + lo8(data)));
    mem_write8(seg_ds, (uint16_t)(base + 0xE2U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0xE2U)) + lo8(data)));
    mem_write8(seg_ds, (uint16_t)(base + src + 0xE2U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src + 0xE2U)) + lo8(base)));
    mem_write8(seg_ds, (uint16_t)(base + dst + 0xE2U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0xE2U)) + lo8(base)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src + 0xE2U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src + 0xE2U)) + lo8(base)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + dst + 0xE2U), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + dst + 0xE2U)) + lo8(base)));
    mem_write8(seg_ds, (uint16_t)(src + 0x6E2U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src + 0x6E2U)) + lo8(base)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) - 0xFEU - (uint16_t)carry_flag));
    cnt = set_hi8(cnt, (uint8_t)(hi8(cnt) + hi8(base)));
    base = set_lo8(base, (uint8_t)(lo8(base) + hi8(base)));
    base = set_hi8(base, (uint8_t)(hi8(base) + hi8(data)));
    base = set_hi8(base, (uint8_t)(hi8(base) + hi8(cnt)));
    base = set_hi8(base, (uint8_t)(hi8(base) + lo8(base)));
    mem_write8(seg_ds, (uint16_t)(base + 0x7F00U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0x7F00U)) + hi8(base)));
    mem_write8(seg_ss, (uint16_t)(frame_bp + src), (uint8_t)(mem_read8(seg_ss, (uint16_t)(frame_bp + src)) + lo8(acc)));
    mem_write16(seg_ss, (uint16_t)(frame_bp + src), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + src)) | acc));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + mem_read8(seg_ss, (uint16_t)(frame_bp + src))));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x0AU));
    cnt = set_lo8(cnt, (uint8_t)(lo8(cnt) | mem_read8(seg_ss, (uint16_t)(frame_bp + src))));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write16(seg_ds, (uint16_t)(base + src), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + src)) | acc));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + mem_read8(seg_ds, (uint16_t)(base + src))));
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0xFFU));
    return acc;
}

/**
 * @brief event_queue_record_error @ E29D:0000 (phys 0xE29D0, 138 B, 59 insns)
 *        Record normalized instrument error into event queue
 */
uint16_t event_queue_record_error(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c, uint16_t arg_d, uint16_t arg_e, uint16_t arg_f, uint16_t arg_g)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t cnt = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    uint16_t slot_d = 0U;
    uint16_t slot_e = 0U;
    uint16_t slot_f = 0U;
    (void)slot_c;
    (void)slot_d;
    (void)slot_e;
    acc = (uint16_t)(arg_a);
    slot_f = (uint16_t)(acc);
    acc = (uint16_t)(arg_b);
    slot_e = (uint16_t)(acc);
    acc = (uint16_t)(arg_c);
    slot_b = set_lo8(slot_b, (uint8_t)(lo8(acc)));
    acc = (uint16_t)(arg_d);
    slot_c = (uint16_t)(acc);
    acc = (uint16_t)(arg_e);
    slot_a = set_lo8(slot_a, (uint8_t)(lo8(acc)));
    acc = (uint16_t)(arg_f);
    slot_d = (uint16_t)(acc);
    acc = (uint16_t)(arg_a);
    base = (uint16_t)(0x0040U);
    cnt = (uint16_t)(6U);
L_0035:
    base = (uint16_t)(base + 1U);
    base = (uint16_t)(base + 1U);
    cnt = (uint16_t)(cnt - 1U);
    if ((cnt != 0U)) { goto L_0035; }
    if ((uint16_t)(acc) != (uint16_t)(mem_read16(0xE29DU, base))) { goto L_005A; }
    return acc;
    { uint16_t swap_tmp = base; base = (uint16_t)(acc); acc = (uint16_t)(swap_tmp); }
    data = (uint16_t)(data + acc);
    cnt = (uint16_t)(cnt + cnt);
    dst = (uint16_t)(dst + cnt);
    acc = (uint16_t)(acc + data);
    cnt = (uint16_t)(cnt + data);
    mem_write16(seg_ss, (uint16_t)(frame_bp + src), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + src)) + frame_bp));
L_005A:
    acc = (uint16_t)event_queue_dispatch_report(slot_f, seg_ss, arg_g);
    acc = (uint16_t)event_queue_push_and_notify(slot_f, seg_ss);
    acc = (uint16_t)event_queue_process_and_flush(slot_f, seg_ss);
    return acc;
}

/**
 * @brief event_queue_dispatch_report @ E29D:008A (phys 0xE2A5A, 102 B, 43 insns)
 *        Build event report and dispatch notification over IPC
 */
uint16_t event_queue_dispatch_report(uint16_t arg_a, uint16_t arg_b, uint16_t arg_c)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    uint16_t slot_c = 0U;
    bool carry_flag = false;
    (void)slot_b;
    acc = (uint16_t)(arg_c);
    slot_c = (uint16_t)(acc);
    slot_b = (uint16_t)(1U);
    acc = (uint16_t)(acc - acc);
    acc = (uint16_t)err_build_event_report(slot_a, seg_ss, 0x006EU, arg_a, arg_b, acc);
    acc = (uint16_t)(acc - acc);
    dst = (uint16_t)(mem_read16(0xE29DU, 0xEAU));
    seg_ds = mem_read16(0xE29DU, (uint16_t)(0xEAU + 2U));
    acc = (uint16_t)ipc_send_msg(mem_read16(seg_ds, dst), slot_c, seg_ss, 0x007AU, acc);
    if ((uint16_t)(arg_c) == (uint16_t)(0xF000U)) { goto L_005A; }
    vrtx_qwait(arg_c);
L_005A:
    return acc;
    acc = set_lo8(acc, (uint8_t)(lo8(acc) + 0x97U));
    base = set_hi8(base, (uint8_t)(hi8(base) - hi8(base) - (uint16_t)carry_flag));
    return acc;
}

/**
 * @brief event_queue_copy_entry_locked @ E2AC:0000 (phys 0xE2AC0, 162 B, 52 insns)
 *        Lock VRTX and copy event entry from shared queue
 */
uint16_t event_queue_copy_entry_locked(void)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    (void)data;
    vrtx_lock();
L_000A:
    dst = (uint16_t)(mem_read16(0xE2ACU, 0x13AU));
    seg_ds = mem_read16(0xE2ACU, (uint16_t)(0x13AU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_0031; }
    memcpy_far_ds(mem_read16(0xE2ACU, 0x13EU), mem_read16(0xE2ACU, 0x140U), 0x0164U);
    goto L_0099;
L_0031:
    dst = (uint16_t)(mem_read16(0xE2ACU, 0x142U));
    seg_ds = mem_read16(0xE2ACU, (uint16_t)(0x142U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_003F; }
    mem_write16(seg_ds, dst, (uint16_t)(0x0028U));
L_003F:
    dst = (uint16_t)(mem_read16(0xE2ACU, 0x142U));
    seg_ds = mem_read16(0xE2ACU, (uint16_t)(0x142U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) - 1U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE2ACU, 0x14AU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)(acc + mem_read16(0xE2ACU, 0x146U));
    memcpy_far_ds(mem_read16(0xE2ACU, 0x13EU), mem_read16(0xE2ACU, 0x140U), acc);
    dst = (uint16_t)(mem_read16(0xE2ACU, 0x13AU));
    seg_ds = mem_read16(0xE2ACU, (uint16_t)(0x13AU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) - 1U));
    acc = (uint16_t)err_lookup_event_entry(mem_read16(0xE2ACU, 0x13EU), mem_read16(0xE2ACU, 0x140U), mem_read16(0xE2ACU, 0x14CU), mem_read16(0xE2ACU, 0x14EU));
    if ((acc) != 0U) { goto L_0099; }
    goto L_000A;
L_0099:
    vrtx_unlock();
    return acc;
}

/**
 * @brief event_queue_append_entry @ E2AC:00A2 (phys 0xE2B62, 206 B, 69 insns)
 *        Append event descriptor entry to instrument event queue
 */
uint16_t event_queue_append_entry(void)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t frame_bp = 0U;
    uint16_t seg_ds = 0U;
    uint16_t seg_ss = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
L_0005:
    dst = (uint16_t)(mem_read16(0xE2ACU, 0x150U));
    seg_ds = mem_read16(0xE2ACU, (uint16_t)(0x150U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_002C; }
    memcpy_far_ds(mem_read16(0xE2ACU, 0x154U), mem_read16(0xE2ACU, 0x156U), 0x0164U);
    goto L_0094;
L_002C:
    dst = (uint16_t)(mem_read16(0xE2ACU, 0x158U));
    seg_ds = mem_read16(0xE2ACU, (uint16_t)(0x158U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) != (uint16_t)(0U)) { goto L_003A; }
    mem_write16(seg_ds, dst, (uint16_t)(0x0028U));
L_003A:
    dst = (uint16_t)(mem_read16(0xE2ACU, 0x158U));
    seg_ds = mem_read16(0xE2ACU, (uint16_t)(0x158U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) - 1U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE2ACU, 0x14AU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)(acc + mem_read16(0xE2ACU, 0x15CU));
    memcpy_far_ds(mem_read16(0xE2ACU, 0x154U), mem_read16(0xE2ACU, 0x156U), acc);
    dst = (uint16_t)(mem_read16(0xE2ACU, 0x150U));
    seg_ds = mem_read16(0xE2ACU, (uint16_t)(0x150U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) - 1U));
    acc = (uint16_t)err_lookup_event_entry(mem_read16(0xE2ACU, 0x154U), mem_read16(0xE2ACU, 0x156U), mem_read16(0xE2ACU, 0x160U), mem_read16(0xE2ACU, 0x162U));
    if ((acc) != 0U) { goto L_0094; }
    goto L_0005;
L_0094:
    return acc;
    mem_write16(seg_ds, (uint16_t)(base + 0x26U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + 0x26U)) + acc));
    mem_write8(seg_ds, (uint16_t)(base - 0x65DAU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base - 0x65DAU)) + lo8(acc)));
    mem_write16(seg_ds, (uint16_t)(base + 0xA26U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + 0xA26U)) + acc));
    mem_write8(seg_ds, (uint16_t)(base + 0xA26U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + 0xA26U)) + lo8(acc)));
    data = set_lo8(data, (uint8_t)(lo8(data) + lo8(base)));
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write16(seg_ds, (uint16_t)(base + dst + 0x26U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + dst + 0x26U)) + stk_sp));
    mem_write8(seg_ds, (uint16_t)(base + dst - 0x59DAU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst - 0x59DAU)) + hi8(acc)));
    mem_write16(seg_ds, (uint16_t)(base + dst + 0x1626U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + dst + 0x1626U)) + stk_sp));
    mem_write8(seg_ds, (uint16_t)(base + dst - 0x39DAU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst - 0x39DAU)) + hi8(acc)));
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write16(seg_ss, (uint16_t)(frame_bp + dst), (uint16_t)(mem_read16(seg_ss, (uint16_t)(frame_bp + dst)) + stk_sp));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    base = set_hi8(base, (uint8_t)(hi8(base) + hi8(base)));
    return acc;
}

/**
 * @brief event_queue_push_and_notify @ E2C3:0000 (phys 0xE2C30, 368 B, 107 insns)
 *        Lock, append instrument event, and notify waiting tasks
 */
uint16_t event_queue_push_and_notify(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t slot_a = 0U;
    (void)data;
    acc = (uint16_t)err_lookup_event_entry(arg_a, arg_b, mem_read16(0xE2C3U, 0x150U), mem_read16(0xE2C3U, 0x152U));
    if ((acc) != 0U) { goto L_0025; }
    goto L_0149;
L_0025:
    vrtx_lock();
    dst = (uint16_t)(mem_read16(0xE2C3U, 0x154U));
    seg_ds = mem_read16(0xE2C3U, (uint16_t)(0x154U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0x0190U)) { goto L_0051; }
    memcpy_far_ds(dst, mem_read16(0xE2C3U, 0x156U), arg_a);
    goto L_0144;
L_0051:
    dst = (uint16_t)(mem_read16(0xE2C3U, 0x158U));
    seg_ds = mem_read16(0xE2C3U, (uint16_t)(0x158U + 2U));
    if ((int16_t)(mem_read16(seg_ds, dst)) < (int16_t)(0U)) { goto L_0062; }
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) <= (int16_t)(0x0028U)) { goto L_006B; }
L_0062:
    dst = (uint16_t)(mem_read16(0xE2C3U, 0x158U));
    seg_ds = mem_read16(0xE2C3U, (uint16_t)(0x158U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_006B:
    dst = (uint16_t)(mem_read16(0xE2C3U, 0x15CU));
    seg_ds = mem_read16(0xE2C3U, (uint16_t)(0x15CU + 2U));
    if ((int16_t)(mem_read16(seg_ds, dst)) < (int16_t)(0U)) { goto L_007C; }
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) <= (int16_t)(0x0028U)) { goto L_0085; }
L_007C:
    dst = (uint16_t)(mem_read16(0xE2C3U, 0x15CU));
    seg_ds = mem_read16(0xE2C3U, (uint16_t)(0x15CU + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_0085:
    dst = (uint16_t)(mem_read16(0xE2C3U, 0x15CU));
    seg_ds = mem_read16(0xE2C3U, (uint16_t)(0x15CU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0x0028U)) { goto L_00FA; }
    dst = (uint16_t)(mem_read16(0xE2C3U, 0x158U));
    seg_ds = mem_read16(0xE2C3U, (uint16_t)(0x158U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0x0028U)) { goto L_00A4; }
    slot_a = (uint16_t)(0U);
    goto L_00AE;
L_00A4:
    dst = (uint16_t)(mem_read16(0xE2C3U, 0x158U));
    seg_ds = mem_read16(0xE2C3U, (uint16_t)(0x158U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    slot_a = (uint16_t)(acc);
L_00AE:
    acc = (uint16_t)(slot_a);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE2C3U, 0x164U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xE2C3U, 0x160U));
    seg_ds = (uint16_t)(mem_read16(0xE2C3U, 0x162U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0x0193U)) { goto L_00FA; }
    dst = (uint16_t)(mem_read16(0xE2C3U, 0x150U));
    seg_ds = mem_read16(0xE2C3U, (uint16_t)(0x150U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U))) != (uint16_t)(0U)) { goto L_00FA; }
    acc = (uint16_t)(slot_a);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE2C3U, 0x164U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xE2C3U, 0x160U));
    seg_ds = (uint16_t)(mem_read16(0xE2C3U, 0x162U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    acc = (uint16_t)gpib_event_notify_waiters();
    dst = (uint16_t)(mem_read16(0xE2C3U, 0x166U));
    seg_ds = mem_read16(0xE2C3U, (uint16_t)(0x166U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
L_00FA:
    dst = (uint16_t)(mem_read16(0xE2C3U, 0x158U));
    seg_ds = mem_read16(0xE2C3U, (uint16_t)(0x158U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0x0028U)) { goto L_010A; }
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_010A:
    dst = (uint16_t)(mem_read16(0xE2C3U, 0x158U));
    seg_ds = mem_read16(0xE2C3U, (uint16_t)(0x158U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE2C3U, 0x164U)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)(acc + mem_read16(0xE2C3U, 0x160U));
    memcpy_far_ds(acc, mem_read16(0xE2C3U, 0x162U), arg_a);
    dst = (uint16_t)(mem_read16(0xE2C3U, 0x15CU));
    seg_ds = mem_read16(0xE2C3U, (uint16_t)(0x15CU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) >= (int16_t)(0x0028U)) { goto L_0144; }
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
L_0144:
    vrtx_unlock();
L_0149:
    return acc;
}

/**
 * @brief event_queue_process_and_flush @ E2DA:0000 (phys 0xE2DA0, 4096 B, 152 insns)
 *        Process pending instrument events and flush to DSY/GPIB
 */
uint16_t event_queue_process_and_flush(uint16_t arg_a, uint16_t arg_b)
{
    uint16_t acc = 0U;
    uint16_t base = 0U;
    uint16_t data = 0U;
    uint16_t dst = 0U;
    uint16_t seg_ds = 0U;
    uint16_t src = 0U;
    uint16_t stk_sp = 0U;
    uint16_t slot_a = 0U;
    uint16_t slot_b = 0U;
    (void)data;
    acc = (uint16_t)err_lookup_event_entry(arg_a, arg_b, mem_read16(0xE2DAU, 0x1B2U), mem_read16(0xE2DAU, 0x1B4U));
    if ((acc) != 0U) { goto L_0027; }
    goto L_01AB;
L_0027:
    slot_a = (uint16_t)(0U);
    dst = (uint16_t)(mem_read16(0xE2DAU, 0x1B6U));
    seg_ds = mem_read16(0xE2DAU, (uint16_t)(0x1B6U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_003B; }
    acc = (uint16_t)dsy_ipc_rx_ring_drain();
L_003B:
    acc = (uint16_t)int_disable();
    slot_b = (uint16_t)(acc);
    dst = (uint16_t)(mem_read16(0xE2DAU, 0x1BAU));
    seg_ds = mem_read16(0xE2DAU, (uint16_t)(0x1BAU + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0x0190U)) { goto L_009B; }
    memcpy_far_ds(dst, mem_read16(0xE2DAU, 0x1BCU), arg_a);
    dst = (uint16_t)(arg_a);
    seg_ds = seg_ds;
    acc = set_lo8(acc, (uint8_t)(mem_read8(seg_ds, (uint16_t)(dst + 8U))));
    outb(IO_GPIB_SPMR, (uint8_t)(acc));
    dst = (uint16_t)(mem_read16(0xE2DAU, 0x1BEU));
    seg_ds = mem_read16(0xE2DAU, (uint16_t)(0x1BEU + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_0088; }
    goto L_017D;
L_0088:
    outb(IO_GPIB_AUXCR, (uint8_t)(0x0098U));
    goto L_017D;
L_009B:
    dst = (uint16_t)(mem_read16(0xE2DAU, 0x1C2U));
    seg_ds = mem_read16(0xE2DAU, (uint16_t)(0x1C2U + 2U));
    if ((int16_t)(mem_read16(seg_ds, dst)) < (int16_t)(0U)) { goto L_00AC; }
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) <= (int16_t)(0x0028U)) { goto L_00B5; }
L_00AC:
    dst = (uint16_t)(mem_read16(0xE2DAU, 0x1C2U));
    seg_ds = mem_read16(0xE2DAU, (uint16_t)(0x1C2U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_00B5:
    dst = (uint16_t)(mem_read16(0xE2DAU, 0x1C6U));
    seg_ds = mem_read16(0xE2DAU, (uint16_t)(0x1C6U + 2U));
    if ((int16_t)(mem_read16(seg_ds, dst)) < (int16_t)(0U)) { goto L_00C6; }
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) <= (int16_t)(0x0028U)) { goto L_00CF; }
L_00C6:
    dst = (uint16_t)(mem_read16(0xE2DAU, 0x1C6U));
    seg_ds = mem_read16(0xE2DAU, (uint16_t)(0x1C6U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_00CF:
    dst = (uint16_t)(mem_read16(0xE2DAU, 0x1C6U));
    seg_ds = mem_read16(0xE2DAU, (uint16_t)(0x1C6U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0x0028U)) { goto L_0133; }
    dst = (uint16_t)(mem_read16(0xE2DAU, 0x1C2U));
    seg_ds = mem_read16(0xE2DAU, (uint16_t)(0x1C2U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0x0028U)) { goto L_00EB; }
    src = (uint16_t)(src - src);
    goto L_00F2;
L_00EB:
    dst = (uint16_t)(mem_read16(0xE2DAU, 0x1C2U));
    seg_ds = mem_read16(0xE2DAU, (uint16_t)(0x1C2U + 2U));
    src = (uint16_t)(mem_read16(seg_ds, dst));
L_00F2:
    acc = (uint16_t)(src);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE2DAU, 0x1CEU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xE2DAU, 0x1CAU));
    seg_ds = (uint16_t)(mem_read16(0xE2DAU, 0x1CCU));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0x0193U)) { goto L_0133; }
    dst = (uint16_t)(mem_read16(0xE2DAU, 0x1B2U));
    seg_ds = mem_read16(0xE2DAU, (uint16_t)(0x1B2U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, (uint16_t)(dst + 0x10U))) != (uint16_t)(0U)) { goto L_0133; }
    acc = (uint16_t)(src);
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE2DAU, 0x1CEU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    dst = (uint16_t)(acc);
    dst = (uint16_t)(dst + mem_read16(0xE2DAU, 0x1CAU));
    seg_ds = (uint16_t)(mem_read16(0xE2DAU, 0x1CCU));
    mem_write16(seg_ds, dst, (uint16_t)(0U));
    slot_a = (uint16_t)(1U);
L_0133:
    dst = (uint16_t)(mem_read16(0xE2DAU, 0x1C2U));
    seg_ds = mem_read16(0xE2DAU, (uint16_t)(0x1C2U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((uint16_t)(acc) != (uint16_t)(0x0028U)) { goto L_0143; }
    mem_write16(seg_ds, dst, (uint16_t)(0U));
L_0143:
    dst = (uint16_t)(mem_read16(0xE2DAU, 0x1C2U));
    seg_ds = mem_read16(0xE2DAU, (uint16_t)(0x1C2U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
    { int32_t prod = (int32_t)(int16_t)acc * (int32_t)(int16_t)(mem_read16(0xE2DAU, 0x1CEU)); acc = (uint16_t)prod; data = (uint16_t)((uint32_t)prod >> 16); }
    acc = (uint16_t)(acc + mem_read16(0xE2DAU, 0x1CAU));
    memcpy_far_ds(acc, mem_read16(0xE2DAU, 0x1CCU), arg_a);
    dst = (uint16_t)(mem_read16(0xE2DAU, 0x1C6U));
    seg_ds = mem_read16(0xE2DAU, (uint16_t)(0x1C6U + 2U));
    acc = (uint16_t)(mem_read16(seg_ds, dst));
    if ((int16_t)(acc) >= (int16_t)(0x0028U)) { goto L_017D; }
    mem_write16(seg_ds, dst, (uint16_t)(mem_read16(seg_ds, dst) + 1U));
L_017D:
    dst = (uint16_t)(mem_read16(0xE2DAU, 0x1B6U));
    seg_ds = mem_read16(0xE2DAU, (uint16_t)(0x1B6U + 2U));
    if ((uint16_t)(mem_read16(seg_ds, dst)) == (uint16_t)(0U)) { goto L_018C; }
    acc = (uint16_t)dsy_ipc_tx_ring_flush();
L_018C:
    int_restore(slot_b);
    if ((uint16_t)(slot_a) == (uint16_t)(0U)) { goto L_01AB; }
    acc = (uint16_t)gpib_event_notify_waiters();
    dst = (uint16_t)(mem_read16(0xE2DAU, 0x1D0U));
    seg_ds = mem_read16(0xE2DAU, (uint16_t)(0x1D0U + 2U));
    mem_write16(seg_ds, dst, (uint16_t)(1U));
L_01AB:
    return acc;
    src = (uint16_t)(src + 1U);
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write8(seg_ds, (uint16_t)(base + src + 0x1BU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src + 0x1BU)) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    acc = (uint16_t)(mem_read16(seg_ds, 0xC426U));
    acc = (uint16_t)(acc - mem_read16(seg_ds, (uint16_t)(base + src)));
    mem_write16(seg_ds, (uint16_t)(base + dst - 0x57DAU), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + dst - 0x57DAU)) + stk_sp));
    mem_write16(seg_ds, (uint16_t)(base + dst + 0x1626U), (uint16_t)(mem_read16(seg_ds, (uint16_t)(base + dst + 0x1626U)) + stk_sp));
    mem_write8(seg_ds, (uint16_t)(base + dst + 0xA26U), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + dst + 0xA26U)) + hi8(acc)));
    mem_write8(seg_ds, (uint16_t)(base + src), (uint8_t)(mem_read8(seg_ds, (uint16_t)(base + src)) + lo8(acc)));
    mem_write8(seg_ds, (uint16_t)(src - 0xDAU), (uint8_t)(mem_read8(seg_ds, (uint16_t)(src - 0xDAU)) + hi8(base)));
    return acc;
}
