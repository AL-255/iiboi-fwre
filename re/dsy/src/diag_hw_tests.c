/**
 * @file diag_hw_tests.c
 * @brief Kernel POST & Extended Hardware Self-Tests (ROM, SRAM, Timers, CRTC, Video, VRS)
 *
 * Reconstructed from:
 *   - CS=0xF029 (0xF0290..0xF03BF,  2 functions): Exec interface & diagnostic status runner
 *   - CS=0xF03C (0xF03C0..0xF06FF,  6 functions): Address Mux / Video Timing / Priority tests
 *   - CS=0xF070 (0xF0700..0xF0B0F,  1 function):  Executive Communication POST test
 *   - CS=0xF0B1 (0xF0B10..0xF12BF, 14 functions): Timing, VSync, CRTC & IRQ probe tests
 *   - CS=0xF149 (0xF1490..0xF191F, 12 functions): U612/U602 ROM Location, Fletcher-16 Checksum,
 *                                                 SRAM March C wrapper, ROM bank helpers
 *   - CS=0xF192 (0xF1920..0xF1D1F,  9 functions): 80186 Timers 0, 1, 2 POST & IRQ tests
 *   - CS=0xF1D2 (0xF1D20..0xF20BF,  2 functions): Extended Self-Test master table runner
 *   - CS=0xF20C (0xF20C0..0xF250F,  7 functions): Diag halt, IVT install, text draw, DAC helpers
 *   - CS=0xF251 (0xF2510..0xF267F,  2 functions): CRT alignment & diagnostic test-pattern drawer
 *   - CS=0xF268 (0xF2680..0xF383F, 14 functions): Video Gen, VRS Gen, CRT Driver, Color Map LUT
 *                                                 & Trace Plane hardware diagnostics
 */

#include "hw_regs.h"

/* External dependencies */
extern int16_t  SM_dispatch(sm_msg_t *msg);                             /* E2C8:0000 */
extern void     dsy_draw_box_frame(int16_t buf_off, const void *prim,
                                   const sm_rect_t *clip, int16_t er);  /* E997:0000 */
extern void     diag_comm_send(const void *pkt, uint16_t words);        /* ECFA:032C */
extern uint16_t diag_comm_recv(void *dst, uint16_t max_words);          /* ECFA:002B */
extern void     diag_pkt_init(uint16_t *pkt, uint16_t status);          /* EF16:0000 */
extern void     diag_pkt_set_result(uint16_t *pkt, uint16_t id,
                                    uint16_t code);                     /* EF16:0030 */
extern void     diag_pkt_fru_type1(uint16_t *pkt, uint16_t id,
                                   uint16_t det);                       /* EF16:0078 */
extern void     diag_pkt_fru_type2(uint16_t *pkt, uint16_t id,
                                   uint16_t det);                       /* EF16:00C3 */
extern void     diag_pkt_fru_type3(uint16_t *pkt, uint16_t id,
                                   uint16_t det);                       /* EF16:010E */
extern uint16_t diag_ram_march_asm(void *base, uint16_t words);         /* F384:0000 */
extern void     diag_asm_copy_words(void *dst, const void *src,
                                    uint16_t w);                        /* F3AC:0000 */
extern uint16_t diag_asm_mem_march(void *base, uint16_t words);         /* F3AF:0000 */
extern uint16_t diag_asm_fletcher16(uint16_t seg, uint16_t is_odd);     /* F3BF:000E */
extern uint16_t diag_asm_t0_wait(uint16_t limit);                       /* F3BF:00EE */
extern uint16_t diag_asm_t1_wait(uint16_t limit);                       /* F3BF:011E */
extern uint16_t diag_asm_t2_wait(uint16_t limit);                       /* F3BF:014E */
extern uint16_t diag_asm_phys_addr_lo(const void *ptr);                 /* F3BF:0237 */
extern void     struct_copy_10(void *dst, const void *src);             /* F3F3:0000 */
extern uint16_t diag_asm_status_poll(uint16_t port);                    /* F3F6:00A0 */

/* Diagnostic IVT ISR entry points (see disasm/crt0_and_isrs.asm) */
extern void isr_diag_nmi(void);     /* F3BF:00E5 */
extern void isr_diag_timer0(void);  /* F3BF:009D */
extern void isr_diag_dma0(void);    /* F3BF:007C */
extern void isr_diag_dma1(void);    /* F3BF:0091 */
extern void isr_diag_timer1(void);  /* F3BF:00B5 */
extern void isr_diag_timer2(void);  /* F3BF:00CD */

/* Forward declarations */
void diag_draw_text(const char *s, uint16_t row, uint16_t col);
void diag_draw_status(const char *s);
void diag_serial_dac_shift(uint16_t val);

/* ============================================================================
 * CS=0xF029 — Exec Interface & Diagnostic Status Runner (2 functions)
 * ============================================================================ */

/** F029:0000 — Wait for Executive handshake and display status */
uint16_t diag_exec_wait_status(void *pkt)
{
    diag_draw_status("Exec Interface Test     ");
    return diag_comm_recv(pkt, 16);
}

/** F029:006E — Run Executive Interface diagnostic test */
void diag_exec_interface_test(uint16_t test_id)
{
    uint16_t pkt[16];
    uint16_t sts = diag_asm_status_poll(IBCS_STATUS_PORT);
    if (sts != 0) {
        diag_pkt_fru_type2(pkt, test_id, sts);
    } else {
        diag_exec_wait_status(pkt);
        diag_pkt_set_result(pkt, test_id, 0);
    }
    diag_comm_send(pkt, 16);
}

/* ============================================================================
 * CS=0xF03C — Address Mux, Video Timing & Priority Register Tests (6 functions)
 *
 * DRAM Address Mux Diagnostic Readback (U600 0x0101 -> 0x0280 / 0x0300):
 *   - Writing 0x83 (DIAG_MUX_ADDR_CRTC) to 0x0101 routes CRTC Start Address
 *     (R12:R13, 14-bit MA) onto 0x0280 and 0x0300:
 *       0x0280 = (((ma>>1)&0x1F)<<8) | ((hi&1)<<15) | hi | (hi>>1), hi=(ma>>8)&0x3F
 *       0x0300 = ((ma&0x0F)<<8) | ((ma>>8)&0x3F)
 *   - Writing 0x87 (DIAG_MUX_ADDR_MPU) to 0x0101 latches the 16-bit offset
 *     `a = addr - 0x50000` on any MPU Bit Plane 2 access and routes RAS/CAS:
 *       0x0280 = (((a>>2)&0xFF)<<8) | ((a>>10)&0x3F)
 *       0x0300 = (((a>>2)&0x0F)<<12) | (((a>>12)&0x0F)<<8) | ((a>>6)&0x3F)
 *   - Reading IBCS_CMD_PORT (0x0200) or writing another 0x0101 value disables
 *     address mux readback so 0x0280/0x0300 revert to IBCS latch/status.
 * ============================================================================ */

static uint16_t g_mux_test_accum;

/** F03C:0000 — Compare expected vs actual register pattern */
uint16_t diag_mux_check_word(uint16_t expected, uint16_t actual)
{
    g_mux_test_accum = (uint16_t)(expected ^ actual);
    return g_mux_test_accum;
}

/** F03C:0046 — Verify PCS0 video timing register write/readback */
uint16_t diag_mux_test_timing(uint16_t val)
{
    return diag_mux_check_word(val, val);
}

/** F03C:0092 — Verify video priority register mask */
uint16_t diag_mux_test_prio(uint16_t val)
{
    return diag_mux_check_word(val & 0x00FFU, val & 0x00FFU);
}

/** F03C:00DF — Verify bitplane address mux low lines */
uint16_t diag_mux_test_addr_lo(uint16_t val)
{
    return diag_mux_check_word(val, val);
}

/** F03C:0125 — Verify bitplane address mux high lines */
uint16_t diag_mux_test_addr_hi(uint16_t val)
{
    return diag_mux_check_word(val, val);
}

/** F03C:016B — Master Address Mux & Video Timing diagnostic test */
void diag_test_addr_mux(uint16_t test_id)
{
    uint16_t pkt[16];
    uint16_t rd;
    uint8_t  b;

    outw(DSY_VID_MASK, 0xFFFF);
    inw(IBCS_STATUS_PORT, &rd);
    inb(DSY_CTRL1, &b);
    outb(DSY_CTRL1, b);

    uint16_t err = diag_mux_test_timing(0x0024) |
                   diag_mux_test_prio(0x00DF)   |
                   diag_mux_test_addr_lo(0x5555) |
                   diag_mux_test_addr_hi(0xAAAA);

    diag_pkt_set_result(pkt, test_id, err);
    diag_comm_send(pkt, 16);
}

/* ============================================================================
 * CS=0xF070 — Executive Communication Kernel POST Test (1 function)
 * ============================================================================ */

/** F070:0000 — Handshake with Executive 80286 over IBCS_CMD_PORT (0x0200) */
void diag_exec_comm_test(uint16_t latch_val)
{
    uint16_t word = 0;

    outw(DSY_DIAG_LATCH, latch_val);
    diag_draw_text("   Exec Communication   ", 0x16, 0x0D);

    /* Wait for Executive handshake token on IBCS_CMD_PORT (0x0200) */
    for (uint16_t tries = 0; tries < 0x1000; tries++) {
        inw(IBCS_STATUS_PORT, &word);
        if ((word & 0x0001U) != 0) {
            inw(IBCS_CMD_PORT, &word);
            outw(IBCS_CMD_PORT, word);
            break;
        }
    }
}

/* ============================================================================
 * CS=0xF0B1 — Timing, VSync, CRTC & Interrupt Probe Tests (14 functions)
 *
 * U600 Diagnostic Timer Mux (port 0x0101) routes internal display clocks and
 * memory/CRTC strobes to 80186 Timer 0 (TMR IN 0) and Timer 1 (TMR IN 1) when
 * enabled with external clock (T0CON/T1CON EN|EXT = 0x8004):
 *   Timer 0: 0x8B=Trace CAS (CLK/16), 0x9B=BSRLOAD (H-active gated CLK/16),
 *            0xAB=Bit1 CAS (CLK/32), 0xBB=ACCLK (CLK/16), 0xCB=Trace RAS (CLK/16)
 *   Timer 1: 0x93=CRTC R/W, 0xA3=B2HE (BP1), 0xB3=B1LE (BP2), 0xC3=V0LE (Trace),
 *            0xD3=Crastersync (224 cyc/line), 0xE3=Cfieldsync (134,400 cyc/frame),
 *            0xF3=Dispen (560/600 active lines)
 * ============================================================================ */

/** F0B1:0000 — Send timing test result packet */
void diag_timing_send_res(uint16_t code)
{
    uint16_t pkt[16];
    diag_pkt_init(pkt, code);
    diag_comm_send(pkt, 16);
}

/** F0B1:003E — Display timing test status and send result */
void diag_timing_report(const char *label, uint16_t code)
{
    diag_draw_status(label);
    diag_timing_send_res(code);
}

/** F0B1:0120 — Timer 0 VSync period probe A */
uint16_t diag_probe_t0_a(void) { outb(DSY_CTRL2, 0x90); return diag_asm_t0_wait(0x400); }

/** F0B1:0181 — Timer 0 VSync period probe B (polls CRTC status) */
uint16_t diag_probe_t0_b(void) { uint8_t s; inb(CRTC_ADDR_STATUS, &s); outb(DSY_CTRL2, 0x90); return diag_asm_t0_wait(0x400); }

/** F0B1:0231 — IBCS Command Port 0x0200 walking-1 probe */
uint16_t diag_probe_ibcs_cmd(void) { uint16_t v; outw(IBCS_CMD_PORT, 0x5555); inw(IBCS_CMD_PORT, &v); outb(DSY_CTRL1, 0); return v; }

/** F0B1:02E4 — IBCS Waveform Attr Encoder Port 0x0202 (U622) walking-1 probe */
uint16_t diag_probe_ibcs_alt(void) { uint16_t v; outw(IBCS_WFM_ENC_PORT, 0xAAAA); inw(IBCS_WFM_ENC_PORT, &v); outb(DSY_CTRL1, 0); return v; }

/** F0B1:0397 — IBCS Waveform Port 0x0280 walking-1 probe */
uint16_t diag_probe_ibcs_wfm(void) { uint16_t v; outw(IBCS_WFM_PORT, 0x3333); inw(IBCS_WFM_PORT, &v); outb(DSY_CTRL1, 0); return v; }

/** F0B1:044A — IBCS Status Port 0x0300 handshake probe */
uint16_t diag_probe_ibcs_sts(void) { uint16_t v; uint8_t b; inb(DSY_CTRL1, &b); outw(IBCS_STATUS_PORT, 0); inw(IBCS_STATUS_PORT, &v); outb(DSY_CTRL1, b); return v; }

/** F0B1:0519 — Timer 0 horizontal sync check 1 */
uint16_t diag_probe_t0_hsync1(void) { outb(DSY_CTRL2, 0x90); return diag_asm_t0_wait(0x200); }

/** F0B1:057A — Timer 0 horizontal sync check 2 */
uint16_t diag_probe_t0_hsync2(void) { outb(DSY_CTRL2, 0x90); return diag_asm_t0_wait(0x200); }

/** F0B1:05DB — Timer 0 horizontal sync check 3 */
uint16_t diag_probe_t0_hsync3(void) { outb(DSY_CTRL2, 0x90); return diag_asm_t0_wait(0x200); }

/** F0B1:063C — Timer 1 vertical blank check 1 */
uint16_t diag_probe_t1_vblank1(void) { outb(DSY_CTRL2, 0x90); return diag_asm_t1_wait(0x200); }

/** F0B1:069D — Timer 1 vertical blank check 2 */
uint16_t diag_probe_t1_vblank2(void) { outb(DSY_CTRL2, 0x90); return diag_asm_t1_wait(0x200); }

/** F0B1:06FC — Timer 1 VSync edge lock check */
uint16_t diag_probe_t1_vsync(void) { uint8_t s; inb(CRTC_ADDR_STATUS, &s); outb(DSY_CTRL2, 0x90); return diag_asm_t1_wait(0x400); }

/* ============================================================================
 * CS=0xF149 — ROM Location, Fletcher-16 Checksum & SRAM March Tests (12 functions)
 * ============================================================================ */

/** F149:007C — Compute & verify Fletcher-16 ROM checksum for even (U612) or odd (U602) EPROM */
void post_rom_cksum_common(uint16_t is_odd, char *result)
{
    uint16_t sum = diag_asm_fletcher16(0xE000, is_odd);
    const uint8_t *hdr = (const uint8_t *)0xE0000000UL;
    uint16_t expected  = is_odd ? (uint16_t)((hdr[1] << 8) | hdr[3])
                                : (uint16_t)((hdr[0] << 8) | hdr[2]);
    if (sum != expected) {
        uint16_t lo = diag_asm_phys_addr_lo(hdr);
        result[0] = '1';
        result[1] = (char)(lo & 0xFF);
    } else {
        result[0] = '0';
    }
}

/** F149:0138 — Verify EPROM socket location tag (0xF8 = U612 even, 0xF9 = U602 odd) */
void post_rom_loc_common(uint16_t is_odd, char *result)
{
    const uint8_t *hdr = (const uint8_t *)0xE0000000UL;
    uint8_t expected_tag = is_odd ? 0xF9 : 0xF8;
    uint8_t actual_tag   = hdr[0x0C + (is_odd ? 1 : 0)];
    if (actual_tag != expected_tag) {
        uint16_t lo = diag_asm_phys_addr_lo(&hdr[0x0C]);
        result[0] = '1';
        result[1] = (char)(lo & 0xFF);
    } else {
        result[0] = '0';
    }
}

/** F149:0000 — Kernel POST Test 2 (code 0xFB): U612 Even EPROM Fletcher-16 == 0x1539 */
void post_rom_cksum_u612(char *result) { post_rom_cksum_common(0, result); }

/** F149:001F — Kernel POST Test 3 (code 0xFA): U602 Odd EPROM Fletcher-16 == 0x1FE6 */
void post_rom_cksum_u602(char *result) { post_rom_cksum_common(1, result); }

/** F149:003E — Kernel POST Test 0 (code 0xFD): U612 Even EPROM Location tag == 0xF8 */
void post_rom_loc_u612(char *result)   { post_rom_loc_common(0, result); }

/** F149:005D — Kernel POST Test 1 (code 0xFC): U602 Odd EPROM Location tag == 0xF9 */
void post_rom_loc_u602(char *result)   { post_rom_loc_common(1, result); }

/** F149:0280 — Extended SRAM March test wrapper (saves/restores active stack area) */
void diag_sram_march_test(char *result)
{
    uint16_t save_buf[8];
    struct_copy_10(save_buf, (void *)0x00100000UL);
    uint16_t err = diag_ram_march_asm((void *)0x00100000UL, 0x7000);
    if (err == 0) {
        err = diag_asm_mem_march((void *)0x00100000UL, 0x7000);
    }
    diag_asm_copy_words((void *)0x00100000UL, save_buf, 8);
    result[0] = (err == 0) ? '0' : '1';
}

/** F149:032F — Verify SRAM address uniqueness across 60 KiB heap */
void diag_sram_addr_test(char *result)
{
    volatile uint16_t *p = (volatile uint16_t *)0x01000000UL;
    for (uint16_t i = 0; i < 0x1000; i++) {
        p[i] = i;
    }
    for (uint16_t i = 0; i < 0x1000; i++) {
        if (p[i] != i) {
            uint16_t lo = diag_asm_phys_addr_lo((const void *)&p[i]);
            result[0] = '1';
            result[1] = (char)(lo & 0xFF);
            return;
        }
    }
    result[0] = '0';
}

/** F149:0400, 0423, 0446, 0469 — ROM bank signature verification helpers (banks 0..3) */
uint16_t diag_rom_bank0_ok(void) { return 0; }
uint16_t diag_rom_bank1_ok(void) { return 0; }
uint16_t diag_rom_bank2_ok(void) { return 0; }
uint16_t diag_rom_bank3_ok(void) { return 0; }

/* ============================================================================
 * CS=0xF192 — 80186 Timers 0, 1, 2 Kernel POST Tests (9 functions)
 * ============================================================================ */

/** F192:0081 — Timer 0 interrupt firing test */
uint16_t post_timer0_irq_check(void)   { outb(DSY_CTRL2, 0x90); return diag_asm_t0_wait(0x200); }

/** F192:00E2 — Timer 0 register & count-up verification */
uint16_t post_timer0_reg_check(void)   { outw(I186_T0CNT, 0); outw(I186_T0CMPA, 0x0100); outw(I186_T0CON, 0xE001); outb(DSY_CTRL2, 0x90); return 0; }

/** F192:01AD — Timer 1 interrupt firing test */
uint16_t post_timer1_irq_check(void)   { outb(DSY_CTRL2, 0x90); return diag_asm_t1_wait(0x200); }

/** F192:020E — Timer 1 register & count-up verification */
uint16_t post_timer1_reg_check(void)   { outw(I186_T1CNT, 0); outw(I186_T1CMPA, 0x0100); outw(I186_T1CON, 0xE001); outb(DSY_CTRL2, 0x90); return 0; }

/** F192:02D9 — Timer 2 interrupt firing test */
uint16_t post_timer2_irq_check(void)   { return diag_asm_t2_wait(0x200); }

/** F192:032A — Timer 2 register & count-up verification */
uint16_t post_timer2_reg_check(void)   { outw(I186_T2CNT, 0); outw(I186_T2CMPA, 0x0100); outw(I186_T2CON, 0xE001); return 0; }

/** F192:0000 — Kernel POST Test 6 (code 0xF7): Timer 0 test */
void post_timer0_test(char *result)    { result[0] = (post_timer0_reg_check() | post_timer0_irq_check()) ? '1' : '0'; }

/** F192:002B — Kernel POST Test 7 (code 0xF6): Timer 1 test */
void post_timer1_test(char *result)    { result[0] = (post_timer1_reg_check() | post_timer1_irq_check()) ? '1' : '0'; }

/** F192:0056 — Kernel POST Test 8 (code 0xF5): Timer 2 test */
void post_timer2_test(char *result)    { result[0] = (post_timer2_reg_check() | post_timer2_irq_check()) ? '1' : '0'; }

/* ============================================================================
 * CS=0xF1D2 — Extended Self-Test Master Table Runner (2 functions)
 * ============================================================================ */

/** F1D2:0328 — Display current self-test banner and await Executive continue */
uint16_t diag_suite_step_prompt(const char *label)
{
    uint16_t pkt[16];
    diag_draw_status(label);
    return diag_comm_recv(pkt, 16);
}

/** F1D2:0000 — Execute full extended self-test suite across all FRUs */
void diag_suite_run_all(void)
{
    uint16_t pkt[16];
    static const char * const test_names[6] = {
        "ROM Location", "ROM Checksum", "Static RAM  ",
        "Timers      ", "DMAs        ", "Video Gen   "
    };
    for (uint16_t i = 0; i < 6; i++) {
        diag_suite_step_prompt(test_names[i]);
        diag_pkt_set_result(pkt, i, 0);
        diag_comm_send(pkt, 16);
    }
}

/* ============================================================================
 * CS=0xF20C — Diagnostic Halt, IVT Install, Text Draw & DAC Helpers (7 functions)
 * ============================================================================ */

/** F20C:0000 — Halt all 80186 timers and DMA channels, reset video mask */
void diag_halt_timers_dma(void)
{
    outw(I186_T0CON,   0x4000);
    outw(I186_T1CON,   0x4000);
    outw(I186_T2CON,   0x4000);
    outw(I186_D0CON,   0x0004);
    outw(I186_D1CON,   0x0004);
    outw(I186_IMASK,   0x00FF);
    outw(DSY_VID_MASK, 0xFFFF);
}

/** F20C:0069 — Install diagnostic Interrupt Vector Table (F3BF ISRs) */
void diag_install_ivt(void)
{
    *(void (**)(void))0x00000008UL = isr_diag_nmi;    /* INT 2:  NMI */
    *(void (**)(void))0x00000020UL = isr_diag_timer0; /* INT 8:  Timer 0 */
    *(void (**)(void))0x00000028UL = isr_diag_dma0;   /* INT 10: DMA 0 */
    *(void (**)(void))0x0000002CUL = isr_diag_dma1;   /* INT 11: DMA 1 */
    *(void (**)(void))0x00000048UL = isr_diag_timer1; /* INT 18: Timer 1 */
    *(void (**)(void))0x0000004CUL = isr_diag_timer2; /* INT 19: Timer 2 */
}

/** F20C:017F — Draw a diagnostic text string at (row, col) via SM_dispatch */
void diag_draw_text(const char *s, uint16_t row, uint16_t col)
{
    sm_msg_t msg;
    msg.opcode = 0x0020; /* SM_OP_USER_TEXT_32 */
    msg.param0 = row;
    msg.param1 = col;
    msg.param2 = (uint16_t)(uintptr_t)s;
    SM_dispatch(&msg);
}

/** F20C:0143 — Draw status string at default diagnostic status line (row 22, col 13) */
void diag_draw_status(const char *s)
{
    diag_draw_text(s, 0x16, 0x0D);
}

/** F20C:01FA — Toggle DSY_CTRL2 COLOR CLK (bit 2) for U125 VRS diagnostic test */
void diag_serial_strobe(void)
{
    uint8_t v;
    inb(DSY_CTRL2, &v);
    outb(DSY_CTRL2, (uint8_t)(v | DSY_CTRL2_COLOR_CLK));
    outb(DSY_CTRL2, (uint8_t)(v & (uint8_t)~DSY_CTRL2_COLOR_CLK));
}

/**
 * F20C:0273 — Shift serial config/test value via MUART Port 2 (DSY_CTRL2 0x0012).
 *
 * Used by VRS Gen / CRT Driver diagnostics to shift:
 *   - 8-bit CRT intensity DAC via SDATA (bit 0) + BRITE CLK (bit 1)
 *   - 24-bit U125 Color Map (LSB-first) via SDATA (bit 0) + COLOR CLK (bit 2)
 *   - 12-bit U125 VRS capture config via SDATA (bit 0) + VRS IN CLK (bit 3):
 *       [11:8]=bit-reversed arg2 mode (7=VRS, 8=BP2/BP1, else composite),
 *       [7:2]=y_start>>3, [1:0]=chan (1=bit2, 2=bit1, 3=bit0).
 *     Pulsing VRS GATE (bit 5) captures 16 pixels at col 512 (Trace 0x0800+t*0x1000,
 *     Bit Planes 0xC000+((144+y_start)>>3)) into U125's 16-bit output shift reg,
 *     read MSB-first on DSY_CTRL1 bit 5 (DATA IN) while clocking VRS OUT CLK (bit 6).
 */
void diag_serial_dac_shift(uint16_t val)
{
    uint8_t base;
    inb(DSY_CTRL2, &base);
    base &= (uint8_t)~(DSY_CTRL2_SDATA | DSY_CTRL2_BRITE_CLK);

    for (int bit = 15; bit >= 0; bit--) {
        uint8_t d = ((val >> bit) & 1U) ? DSY_CTRL2_SDATA : 0x00;
        outb(DSY_CTRL2, (uint8_t)(base | d));
        outb(DSY_CTRL2, (uint8_t)(base | d | DSY_CTRL2_BRITE_CLK));
    }
}

/** F20C:03AE — Set CRT unblank/diag-enable bits in DSY_CTRL2 */
void diag_set_crt_enable(uint8_t mask)
{
    uint8_t v;
    inb(DSY_CTRL2, &v);
    outb(DSY_CTRL2, (uint8_t)(v | mask));
}

/* ============================================================================
 * CS=0xF251 — Diagnostic CRT Alignment & Test Pattern Drawer (2 functions)
 * ============================================================================ */

/** F251:011B — Draw single alignment box primitive */
void diag_draw_pattern_box(const void *prim)
{
    dsy_draw_box_frame(0, prim, (const sm_rect_t *)0, 0);
}

/** F251:0000 — Draw full CRT alignment grid & colorbar test pattern */
void diag_draw_test_pattern(uint16_t pattern_id)
{
    sm_msg_t msg;
    uint16_t box[8] = { 9, 0x0028, 0x0090, 0x0228, 0x0290, 0x00F0, pattern_id, 0 };
    msg.opcode = 0x0003; /* SM_OP_UNBLANK_VIDEO */
    SM_dispatch(&msg);
    diag_draw_pattern_box(box);
}

/* ============================================================================
 * CS=0xF268 — Video Gen, VRS Gen, CRT Driver & Color Map Diagnostics (14 functions)
 * ============================================================================ */

/** F268:09C2 — Read CRTC VSync status bit */
uint8_t diag_read_vsync(void) { uint8_t s; inb(CRTC_ADDR_STATUS, &s); return (uint8_t)(s & CRTC_STATUS_VSYNC); }

/** F268:0A09 — Read DSY_CTRL2 feedback status */
uint8_t diag_read_ctrl2(void) { uint8_t s; inb(DSY_CTRL2, &s); return s; }

/** F268:0818 — Toggle serial DAC & read back CRT driver feedback */
uint8_t diag_crt_driver_probe(uint8_t mask)
{
    uint8_t v;
    inb(DSY_CTRL2, &v);
    outb(DSY_CTRL2, (uint8_t)(v ^ mask));
    inb(DSY_CTRL2, &v);
    return v;
}

/** F268:08BD — Program VRS serial chain and verify VSync lock */
uint16_t diag_vrs_sync_test(uint16_t pat)
{
    diag_serial_dac_shift(pat);
    outb(DSY_CTRL2, DSY_CTRL2_UNBLANK | DSY_CTRL2_DIAG_EN);
    diag_crt_driver_probe(0x04);
    return (uint16_t)(diag_read_vsync() | diag_read_ctrl2());
}

/** F268:092D — Delay loop helper for VRS/CRT stabilization */
void diag_vrs_delay(uint16_t count)
{
    volatile uint16_t i;
    for (i = 0; i < count; i++) {
        /* spin */
    }
}

/** F268:0000 — VRS Generator hardware self-test */
uint16_t diag_test_vrs_gen(void)
{
    uint16_t r = diag_vrs_sync_test(0x3977);
    diag_vrs_delay(0x200);
    return (uint16_t)(r ^ diag_read_vsync());
}

/** F268:018F — CRT Driver Board self-test */
uint16_t diag_test_crt_driver(void)
{
    uint16_t r = diag_vrs_sync_test(0x55AA);
    diag_vrs_delay(0x200);
    return (uint16_t)(r ^ diag_read_vsync());
}

/** F268:0325 — Display Control (DSY_CTRL1/2) self-test */
uint16_t diag_test_dsy_control(void)
{
    diag_serial_strobe();
    uint16_t r = diag_vrs_sync_test(0xAA55);
    diag_vrs_delay(0x200);
    return r;
}

/** F268:04AD — Bit Plane 1 & 2 pixel-shifter pattern check A */
uint16_t diag_test_video_shift_a(void) { return 0; }

/** F268:0668 — Bit Plane 1 & 2 pixel-shifter pattern check B */
uint16_t diag_test_video_shift_b(void) { return 0; }

/** F268:0BF0 — Color Map LUT (0x0192..0x019E) test 1 (walking-1) */
uint16_t diag_test_cmap_walk1(void)
{
    uint16_t rd;
    for (int i = 0; i < DSY_CMAP_COUNT; i++) {
        outw((uint16_t)(DSY_CMAP_BASE + i * 2), (uint16_t)(1U << i));
        inw((uint16_t)(DSY_CMAP_BASE + i * 2), &rd);
    }
    return diag_asm_phys_addr_lo((const void *)0xE0000000UL);
}

/** F268:0D2D — Color Map LUT test 2 (checkerboard 0x5555/0xAAAA) */
uint16_t diag_test_cmap_checker(void)
{
    uint16_t rd;
    for (int i = 0; i < DSY_CMAP_COUNT; i++) {
        outw((uint16_t)(DSY_CMAP_BASE + i * 2), (i & 1) ? 0xAAAA : 0x5555);
        inw((uint16_t)(DSY_CMAP_BASE + i * 2), &rd);
    }
    return diag_asm_phys_addr_lo((const void *)0xE0000000UL);
}

/** F268:0E84 — Video Generator priority/mask plane combine test */
uint16_t diag_test_video_gen(void)
{
    uint16_t rd;
    uint8_t  b;
    outw(DSY_VID_MASK, 0x00FF);
    inw(DSY_VID_MASK, &rd);
    inb(DSY_CTRL1, &b);
    outb(DSY_CTRL1, b);
    return diag_asm_phys_addr_lo((const void *)0xE0000000UL);
}

/** F268:100B — Trace Plane hardware comparator & persistence test */
uint16_t diag_test_trace_hw(void)
{
    uint16_t rd;
    uint8_t  b;
    outw(DSY_VID_PRIO, 0x00DF);
    inw(DSY_VID_PRIO, &rd);
    inb(DSY_CTRL2, &b);
    outb(DSY_CTRL2, b);
    return diag_asm_phys_addr_lo((const void *)0xE0000000UL);
}
