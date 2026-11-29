/**
 * @file post_diag.c
 * @brief Power-On Self-Test (POST), Extended Diagnostics & Easter Egg Credits
 *
 * Reconstructed from:
 *   - CS=0xF12C (0xF12C0): post_kernel_run() — 9-step C Kernel POST runner
 *   - CS=0xEF33 (0xEF330): diag_main_dispatch() — self-test / comm-test entry
 *   - CS=0xECFA (0xECFA0): Diagnostic test menu & Executive comm handler
 *   - CS=0xED7B (0xED7B0): Easter egg credits scroller (Tektronix 11801 team!)
 *
 * Kernel POST Sequence (F12C:0000, called from boot_ffc0.asm @ FFC0:03C2):
 *   After the RAMless assembly tests (RAM Data Lines = 0xFF, RAM Data Bit = 0xFE)
 *   pass, F12C:0000 executes 9 kernel tests via its CS function pointer table
 *   (F12C:01AC..01CF), decrementing the diagnostic latch code at port 0x0100:
 *     0 (code 0xFD): F149:003E — U612 ROM Location
 *     1 (code 0xFC): F149:005D — U602 ROM Location
 *     2 (code 0xFB): F149:0000 — U612 ROM Checksum (Fletcher-16 == 0x1539)
 *     3 (code 0xFA): F149:001F — U602 ROM Checksum (Fletcher-16 == 0x1FE6)
 *     4 (code 0xF9): EF37:0000 — DMA 0 test
 *     5 (code 0xF8): EF37:01C6 — DMA 1 test
 *     6 (code 0xF7): F192:0000 — Timer 0 test
 *     7 (code 0xF6): F192:002B — Timer 1 test
 *     8 (code 0xF5): F192:0056 — Timer 2 test
 *   On any failure (result[0] != '0'), prints "Dsy Kernel Failure" + failing
 *   test name on Bit Plane 1 via F20C:017F and loops pulsing port 0x0100 bit 15
 *   while re-running the failing test for hardware oscilloscope troubleshooting!
 *   After all 9 pass, runs Exec Communication test (F070:0000), writes 0x0300
 *   to port 0x0100, and calls F3A3:000A -> EF33:0000.
 */

#include "hw_regs.h"

extern void    diag_halt_timers_dma(void);                              /* F20C:0000 */
extern void    diag_install_ivt(void);                                  /* F20C:0069 */
extern void    diag_draw_text(const char *s, uint16_t row, uint16_t col);/* F20C:017F */
extern void    diag_exec_comm_test(uint16_t latch_val);                 /* F070:0000 */
extern void    post_reenter_diag(uint16_t mode, uint16_t a, uint16_t b);/* F3A3:000A */
extern void    diag_self_test_loop(uint16_t *out_mode, uint16_t p0,
                                   uint16_t p1);                        /* EFBD:0000 */
extern void    diag_comm_test_loop(uint16_t mode);                      /* EF7F:0043 */
extern int16_t SM_dispatch(sm_msg_t *msg);                              /* E2C8:0000 */
extern void    diag_delay_frame(void);                                  /* F3B8:0006 */

typedef void (*kernel_test_fn_t)(char *result_buf);

/* Kernel test table at F12C:01AC (9 far function pointers) */
extern const kernel_test_fn_t g_kernel_tests[9];
/* Test name strings at F093:00B0 (25 bytes each: U612/U602 ROM, DMA0/1, Timer0/1/2) */
extern const char g_kernel_test_names[9][25];

/* ============================================================================
 * CS=0xF12C — C Kernel POST Runner (F12C:0000)
 * ============================================================================ */
void post_kernel_run(void)
{
    char     result[16];
    uint16_t test_code = 0x00FE; /* Next code after RAM tests 0xFF, 0xFE */
    uint16_t latch_val;
    uint8_t  ctrl2;

    diag_install_ivt();      /* F20C:0069 */
    diag_halt_timers_dma();  /* F20C:0000 */

    for (int idx = 0; idx < 9; idx++) {
        test_code--;
        latch_val = DIAG_STATE_RUNNING | test_code;
        outw(DSY_DIAG_LATCH, latch_val);

        /* Execute kernel test; result[0] == '0' (0x30) indicates PASS */
        g_kernel_tests[idx](result);
        if (result[0] != '0') {
            diag_draw_text("   Dsy Kernel Failure   ", 0x16, 0x0D);
            diag_draw_text(g_kernel_test_names[idx],   0x17, 0x0D);

            /* Infinite scope-probe loop: pulse bit 15 of port 0x0100 & re-run test */
            for (;;) {
                outw(DSY_DIAG_LATCH, 0x8100 | test_code);
                g_kernel_tests[idx](result);
                outw(DSY_DIAG_LATCH, (0x0100 | test_code) & 0xEFFF);
            }
        }
    }

    /* All 9 kernel tests passed -> run Executive Communication test */
    diag_draw_text("   Exec Communication   ", 0x16, 0x0D);
    test_code--;
    latch_val = DIAG_STATE_RUNNING | test_code;
    outw(DSY_DIAG_LATCH, latch_val);

    /* Unblank CRT (bit 7) and release LOOPBACKEN(L) (bit 4 = 1 -> live EXP path) */
    inb(DSY_CTRL2, &ctrl2);
    outb(DSY_CTRL2, (uint8_t)(ctrl2 | DSY_CTRL2_UNBLANK | DSY_CTRL2_LOOPBACKEN_L));

    diag_exec_comm_test(latch_val); /* F070:0000 */

    /* Signal POST passed (0x0300) and transition to EF33:0000 */
    outw(DSY_DIAG_LATCH, DIAG_STATE_PASSED);
    post_reenter_diag(0, 0, 1); /* F3A3:000A */
}

/* ============================================================================
 * CS=0xEF33 — Diagnostic / Self-Test / Comm-Test Dispatcher (EF33:0000)
 * ============================================================================ */
void diag_main_dispatch(uint16_t mode, uint16_t param0, uint16_t param1)
{
    uint16_t next_mode;

    if (mode == 0) {
        /* Extended Self-Test mode (or handoff to E6E2:0000 CRT0 -> dsymain) */
        diag_self_test_loop(&next_mode, param0, param1);
        diag_comm_test_loop(next_mode);
    } else if (mode == 1) {
        /* Executive Communication Test mode */
        diag_comm_test_loop(param0);
    }
}

/* ============================================================================
 * CS=0xED7B — Easter Egg Credits Scroller (ED7B:0000)
 * ============================================================================
 * Hidden contributor credits stored in ROM at 0xED88E..0xEEFFF!
 *   - If selector == 0x35 ('5'): scrolls 25 lines (0x19) from ED7B:0F9C
 *     (the Display Subsystem engineering team).
 *   - Otherwise: scrolls 77 lines (0x4D) from ED7B:00DE
 *     ("The following is a list of many of the individuals who contributed
 *      to the success of this product." — Agoston Agoston through Harold
 *      Vandecoevering).
 *
 * Renders each 48-character line by synthesizing an SM_OP_SCROLL_TEXT (0x11)
 * Screen Manager packet on the stack and calling SM_dispatch() (E2C8:0000),
 * pausing 16 frames (F3B8:0006) between lines.
 */
extern const char g_credits_full[77][49]; /* ED7B:00DE (0xED88E) */
extern const char g_credits_dsy[25][49];  /* ED7B:0F9C (0xEE74C) */

void dsy_show_credits(uint16_t selector)
{
    struct {
        uint16_t hdr[2];
        uint16_t opcode;     /* 0x0011 = SM_OP_SCROLL_TEXT */
        uint16_t p0, p1;     /* 0xFFFF, 0xFFFF */
        uint16_t x, y, w, h; /* 0xFE, 1, 3, 0x26 */
        uint16_t attr, zero; /* 8, 0 */
        uint16_t len;        /* 48 (0x30) */
        char     text[48];
    } pkt;

    pkt.opcode = 0x0011;
    pkt.p0 = 0xFFFF; pkt.p1 = 0xFFFF;
    pkt.x = 0x00FE;  pkt.y = 0x0001;
    pkt.w = 0x0003;  pkt.h = 0x0026;
    pkt.attr = 0x0008; pkt.zero = 0x0000;
    pkt.len = 48;

    uint16_t line_count = (selector == 0x35) ? 25 : 77;
    for (uint16_t line = 0; line < line_count; line++) {
        const char *src = (selector == 0x35) ? g_credits_dsy[line] : g_credits_full[line];
        for (int col = 0; col < 48; col++) {
            pkt.text[col] = src[col];
        }
        SM_dispatch((sm_msg_t *)&pkt);
        for (int d = 0; d < 16; d++) {
            diag_delay_frame(); /* F3B8:0006 */
        }
    }
}
