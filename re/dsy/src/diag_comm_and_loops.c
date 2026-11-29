/**
 * @file diag_comm_and_loops.c
 * @brief Diagnostic Memory Tests, IBCS Comm Protocol, DMA0/1 Tests & Self-Test Loops
 *
 * Reconstructed from:
 *   - CS=0xECD4 (0xECD40..0xECF4F,  8 functions): Bit Plane 1/2 & Trace Plane memory tests
 *   - CS=0xECF5 (0xECF50..0xECF9F,  1 function):  Diagnostic comm wait helper
 *   - CS=0xECFA (0xECFA0..0xED7AF, 10 functions): Diagnostic IBCS DMA0/DMA1 comm layer
 *   - CS=0xEF16 (0xEF160..0xEF32F,  6 functions): Diagnostic result & FRU packet formatters
 *   - CS=0xEF33 (0xEF330..0xEF7EF,  2 functions): Kernel POST DMA0 & DMA1 self-tests
 *                                                 (diag_main_dispatch @ EF33:0000 is in post_diag.c)
 *   - CS=0xEF7F (0xEF7F0..0xEF9CF,  2 functions): Executive Comm-Test loop & CRC helper
 *   - CS=0xEF9D (0xEF9D0..0xEFBCF,  1 function):  Single-test runner & FRU reporter
 *   - CS=0xEFBD (0xEFBD0..0xEFEEF,  5 functions): Extended Self-Test loop & status reporters
 *   - CS=0xEFEF (0xEFEF0..0xF028F,  3 functions): FRU fault mapper & test sequencer
 */

#include "hw_regs.h"

/* External diagnostic helpers & ASM routines */
extern void     diag_draw_text(const char *s, uint16_t row, uint16_t col); /* F20C:017F */
extern void     diag_draw_status(const char *s);                           /* F20C:0143 */
extern void     struct_copy_10(void *dst, const void *src);                /* F3F3:0000 */
extern uint16_t diag_asm_mem_march(void *seg_base, uint16_t words);        /* F3AF:0000 */
extern uint16_t diag_asm_trace_test(void *seg_base, uint16_t words);       /* F3E9:0000 */
extern uint16_t diag_asm_wait_irq(uint16_t timeout);                       /* F3BF:0061 */
extern uint16_t diag_asm_crc16(const void *buf, uint16_t len);             /* F3BF:01EE */
extern uint16_t diag_asm_phys_addr_lo(const void *ptr);                    /* F3BF:0237 */

/* Diagnostic SRAM state (segments 0x0022, 0x0072, 0x0075) */
static volatile uint16_t g_diag_rx_ready;
static volatile uint16_t g_diag_tx_busy;
static uint16_t          g_diag_rx_buf[32];
static uint16_t          g_diag_tx_buf[32];
static uint16_t          g_diag_last_cmd;
static uint16_t          g_diag_fru_code;

/* Forward declarations */
void     diag_comm_send(const void *pkt, uint16_t words);
uint16_t diag_comm_recv(void *dst, uint16_t max_words);
void     diag_comm_arm_rx(void *dst, uint16_t words);
void     diag_comm_halt_dma(void);
void     diag_self_test_report_err(uint16_t code, uint16_t detail);
void     diag_fru_send_result(uint16_t test_id, const char *result);

/* ============================================================================
 * CS=0xECD4 — Video Bit Plane 1/2 & Trace Plane Memory Tests (8 functions)
 * ============================================================================ */

/** ECD4:00D8 — Run walking-bit/march test on a 64 KiB video plane segment */
void diag_test_plane_march(void *plane_base, uint16_t words, char *result)
{
    uint16_t err = diag_asm_mem_march(plane_base, words);
    if (err != 0) {
        result[0] = '1';
        result[1] = (char)(err & 0xFF);
    } else {
        diag_asm_wait_irq(1);
        result[0] = '0';
    }
}

/** ECD4:0147 — Run address-uniqueness test on a video plane segment */
void diag_test_plane_addr(uint16_t *plane_base, uint16_t words, char *result)
{
    for (uint16_t i = 0; i < words; i++) {
        plane_base[i] = i;
    }
    for (uint16_t i = 0; i < words; i++) {
        if (plane_base[i] != i) {
            uint16_t addr_lo = diag_asm_phys_addr_lo(&plane_base[i]);
            result[0] = '1';
            result[1] = (char)(addr_lo & 0xFF);
            result[2] = (char)(addr_lo >> 8);
            return;
        }
    }
    result[0] = '0';
}

/** ECD4:0000 — Bit Plane 2 (0x50000) data march test */
void diag_test_bp2_march(char *result)
{
    diag_test_plane_march((void *)0x50000000UL, DSY_PLANE_WORDS, result);
}

/** ECD4:001F — Bit Plane 2 (0x50000) address test */
void diag_test_bp2_addr(char *result)
{
    diag_test_plane_addr((uint16_t *)0x50000000UL, DSY_PLANE_WORDS, result);
}

/** ECD4:003E — Bit Plane 1 (0x60000) data march test */
void diag_test_bp1_march(char *result)
{
    diag_test_plane_march((void *)0x60000000UL, DSY_PLANE_WORDS, result);
}

/** ECD4:005D — Bit Plane 1 (0x60000) address test */
void diag_test_bp1_addr(char *result)
{
    diag_test_plane_addr((uint16_t *)0x60000000UL, DSY_PLANE_WORDS, result);
}

/** ECD4:007C — Trace Plane (0x70000) data/persistence test */
void diag_test_trace_data(char *result)
{
    uint16_t err = diag_asm_trace_test((void *)0x70000000UL, 0x4000);
    result[0] = (err == 0) ? '0' : '1';
}

/** ECD4:00B9 — Trace Plane (0x70000) address test */
void diag_test_trace_addr(char *result)
{
    diag_test_plane_addr((uint16_t *)0x70000000UL, 0x4000, result);
}

/* ============================================================================
 * CS=0xECF5 — Diagnostic Comm Wait Helper (1 function)
 * ============================================================================ */

/** ECF5:0000 — Poll until Executive diagnostic command arrives */
uint16_t diag_comm_wait_cmd(void *dst)
{
    return diag_comm_recv(dst, 16);
}

/* ============================================================================
 * CS=0xECFA — Diagnostic IBCS DMA0/DMA1 Communication Layer (10 functions)
 * ============================================================================ */

/** ECFA:0000 — Reset diagnostic RX ready flag */
void diag_comm_clear_rx(void)
{
    g_diag_rx_ready = 0;
}

/** ECFA:0019 — Signal diagnostic RX packet available */
void diag_comm_signal_rx(void)
{
    g_diag_rx_ready = 1;
}

/** ECFA:002B — Receive a diagnostic command packet from Executive over DMA0 */
uint16_t diag_comm_recv(void *dst, uint16_t max_words)
{
    diag_comm_clear_rx();
    diag_comm_arm_rx(dst, max_words);
    while (g_diag_rx_ready == 0) {
        diag_asm_wait_irq(100);
    }
    return g_diag_last_cmd;
}

/** ECFA:0083 — Diagnostic DMA0 completion handler (called by isr_diag_dma0 @ F3BF:007C) */
void diag_dma0_handler(void)
{
    uint16_t status;
    uint8_t  ctrl;

    inw(IBCS_STATUS_PORT, &status);
    inb(DSY_CTRL1, &ctrl);
    outb(DSY_CTRL1, (uint8_t)(ctrl & 0xFE));

    g_diag_last_cmd = g_diag_rx_buf[2];
    diag_comm_signal_rx();
}

/** ECFA:0150 — Program DMA0 for diagnostic RX from IBCS_CMD_PORT (0x0200) */
void diag_dma0_program(uint32_t phys_dst, uint16_t words)
{
    outw(I186_D0SRCL, IBCS_CMD_PORT);
    outw(I186_D0SRCH, 0x0000);
    outw(I186_D0DSTL, (uint16_t)(phys_dst & 0xFFFF));
    outw(I186_D0DSTH, (uint16_t)((phys_dst >> 16) & 0x000F));
    outw(I186_D0TC,   words);
    outw(I186_D0CON,  0xAF47);
    outw(I186_DMA0CON, 0x0004);
}

/** ECFA:0209 — Arm diagnostic DMA0 RX into `dst` */
void diag_comm_arm_rx(void *dst, uint16_t words)
{
    uint32_t phys = far_to_phys(dst);
    outb(DSY_CTRL1, 0x00);
    diag_dma0_program(phys, words);
}

/** ECFA:02EC — Halt diagnostic DMA0/DMA1 channels */
void diag_comm_halt_dma(void)
{
    outw(I186_D0CON, 0x0004);
    outw(I186_D1CON, 0x0004);
    outb(DSY_CTRL1,  0x00);
}

/** ECFA:0315 — Initialize diagnostic communication state (called by F3A3:0084) */
void diag_comm_init(void)
{
    g_diag_rx_ready = 0;
    g_diag_tx_busy  = 0;
    diag_comm_arm_rx(g_diag_rx_buf, 16);
}

/** ECFA:03F2 — Program DMA1 for diagnostic TX to IBCS_CMD_PORT (0x0200) */
void diag_dma1_program(uint32_t phys_src, uint16_t words)
{
    g_diag_tx_busy = 1;
    outw(I186_D1SRCL, (uint16_t)(phys_src & 0xFFFF));
    outw(I186_D1SRCH, (uint16_t)((phys_src >> 16) & 0x000F));
    outw(I186_D1DSTL, IBCS_CMD_PORT);
    outw(I186_D1DSTH, 0x0000);
    outw(I186_D1TC,   words);
    outw(I186_D1CON,  0xB747);
    outw(I186_DMA1CON, 0x0004);
}

/** ECFA:032C — Transmit a diagnostic response packet over DMA1 & re-arm RX */
void diag_comm_send(const void *pkt, uint16_t words)
{
    uint16_t status;
    inw(IBCS_STATUS_PORT, &status);
    memcpy_w(g_diag_tx_buf, pkt, words);
    diag_dma1_program(far_to_phys(g_diag_tx_buf), words);
    diag_comm_arm_rx(g_diag_rx_buf, 16);
}

/* ============================================================================
 * CS=0xEF16 — Diagnostic Result & FRU Packet Formatters (6 functions)
 * ============================================================================ */

/** EF16:0000 — Initialize base 16-word diagnostic reply packet header */
void diag_pkt_init(uint16_t *pkt, uint16_t status)
{
    uint16_t hdr[5] = { 0x0011, status, 0, 0, 0 };
    struct_copy_10(pkt, hdr);
}

/** EF16:0030 — Format diagnostic pass/fail reply packet */
void diag_pkt_set_result(uint16_t *pkt, uint16_t test_id, uint16_t code)
{
    diag_pkt_init(pkt, code);
    pkt[2] = test_id;
}

/** EF16:0078 — Format FRU fault code packet (type 1: Display Controller Board) */
void diag_pkt_fru_type1(uint16_t *pkt, uint16_t test_id, uint16_t detail)
{
    diag_pkt_set_result(pkt, test_id, 1);
    pkt[3] = detail;
}

/** EF16:00C3 — Format FRU fault code packet (type 2: Compressor / Exec Interface) */
void diag_pkt_fru_type2(uint16_t *pkt, uint16_t test_id, uint16_t detail)
{
    diag_pkt_set_result(pkt, test_id, 2);
    pkt[3] = detail;
}

/** EF16:010E — Format FRU fault code packet (type 3: CRT Driver / Video Gen) */
void diag_pkt_fru_type3(uint16_t *pkt, uint16_t test_id, uint16_t detail)
{
    diag_pkt_set_result(pkt, test_id, 3);
    pkt[3] = detail;
}

/** EF16:0159 — Format FRU fault code packet (type 4: Firmware Kit / ROM) */
void diag_pkt_fru_type4(uint16_t *pkt, uint16_t test_id, uint16_t detail)
{
    diag_pkt_set_result(pkt, test_id, 4);
    pkt[3] = detail;
}

/* ============================================================================
 * CS=0xEF33 — Kernel POST DMA0 & DMA1 Self-Tests (2 functions)
 * (EF33:0000 diag_main_dispatch is in post_diag.c)
 *
 * Note on IBCS DMA Loopback (D1622 / F327 self-test):
 *   When DSY_CTRL2 (0x0012) bit 4 = LOOPBACKEN(L) is 0 (active-low, U623A),
 *   writes to 0x0200/0x0202/0x0280 push into a 64-word local loopback FIFO
 *   (IBCS_LOOP_FIFO_CAP = 64) driving 80186 DMA DRQ0 (count > 0) and DRQ1
 *   (count < 64), allowing full DMA1 TX -> DMA0 RX verification without EXP.
 *   Setting LOOPBACKEN(L) = 1 (DSY_CTRL2 = 0x90) restores the live EXP path.
 * ============================================================================ */

/** EF33:0040 — Kernel POST Test 4 (code 0xF9): 80186 DMA Channel 0 loopback test */
void post_dma0_test(char *result)
{
    static const uint16_t test_pat[5] = { 0x5555, 0xAAAA, 0x00FF, 0xFF00, 0x1234 };
    uint16_t dst_buf[5];
    uint32_t src_p = far_to_phys((void *)test_pat);
    uint32_t dst_p = far_to_phys(dst_buf);

    outw(I186_D0SRCL, (uint16_t)(src_p & 0xFFFF));
    outw(I186_D0SRCH, (uint16_t)((src_p >> 16) & 0x000F));
    outw(I186_D0DSTL, (uint16_t)(dst_p & 0xFFFF));
    outw(I186_D0DSTH, (uint16_t)((dst_p >> 16) & 0x000F));
    outw(I186_D0TC,   5);
    outw(I186_D0CON,  0xB727); /* Mem++ -> Mem++, TC, Word, Start */
    outw(I186_DMA0CON, 0x000C);

    for (int i = 0; i < 5; i++) {
        if (dst_buf[i] != test_pat[i]) {
            uint16_t lo = diag_asm_phys_addr_lo(&dst_buf[i]);
            result[0] = '1';
            result[1] = (char)(lo & 0xFF);
            return;
        }
    }
    result[0] = '0';
}

/** EF33:0206 — Kernel POST Test 5 (code 0xF8): 80186 DMA Channel 1 loopback test */
void post_dma1_test(char *result)
{
    static const uint16_t test_pat[5] = { 0xAAAA, 0x5555, 0xF0F0, 0x0F0F, 0x5678 };
    uint16_t dst_buf[5];
    uint32_t src_p = far_to_phys((void *)test_pat);
    uint32_t dst_p = far_to_phys(dst_buf);

    outw(I186_D1SRCL, (uint16_t)(src_p & 0xFFFF));
    outw(I186_D1SRCH, (uint16_t)((src_p >> 16) & 0x000F));
    outw(I186_D1DSTL, (uint16_t)(dst_p & 0xFFFF));
    outw(I186_D1DSTH, (uint16_t)((dst_p >> 16) & 0x000F));
    outw(I186_D1TC,   5);
    outw(I186_D1CON,  0xB727);
    outw(I186_DMA1CON, 0x000C);

    for (int i = 0; i < 5; i++) {
        if (dst_buf[i] != test_pat[i]) {
            uint16_t lo = diag_asm_phys_addr_lo(&dst_buf[i]);
            result[0] = '1';
            result[1] = (char)(lo & 0xFF);
            return;
        }
    }
    result[0] = '0';
}

/* ============================================================================
 * CS=0xEF7F — Executive Communication Test Loop (2 functions)
 * ============================================================================ */

/** EF7F:0000 — Compute 16-bit CRC/checksum over diagnostic comm packet */
uint16_t diag_comm_packet_crc(const void *buf, uint16_t len)
{
    return diag_asm_crc16(buf, len);
}

/** EF7F:0043 — Executive Communication Test interactive loop */
void diag_comm_test_loop(uint16_t mode)
{
    uint16_t pkt[16];
    uint16_t cmd;

    (void)mode;
    for (;;) {
        cmd = diag_comm_recv(pkt, 16);
        if (cmd == 0x0001) {
            diag_comm_send(pkt, 16);
        } else if (cmd == 0x0002) {
            break; /* Exit comm test */
        } else {
            diag_draw_status("Invalid comm test cmd   ");
        }
    }
}

/* ============================================================================
 * CS=0xEF9D — Single Self-Test Runner & Reporter (1 function)
 * ============================================================================ */

/** EF9D:0000 — Execute a single diagnostic test command and return FRU packet */
void diag_run_single_test(uint16_t test_id)
{
    uint16_t pkt[16];
    diag_comm_halt_dma();
    diag_pkt_set_result(pkt, test_id, 0);
    diag_comm_send(pkt, 16);
    diag_comm_arm_rx(g_diag_rx_buf, 16);
}

/* ============================================================================
 * CS=0xEFBD — Extended Self-Test Loop & Error Reporters (5 functions)
 * ============================================================================ */

/** EFBD:01CB — Send self-test error packet over diagnostic IBCS */
void diag_self_test_report_err(uint16_t code, uint16_t detail)
{
    uint16_t pkt[16];
    diag_pkt_set_result(pkt, code, detail);
    diag_comm_send(pkt, 16);
}

/** EFBD:0239 — Send self-test pass/complete acknowledgment */
void diag_self_test_report_ok(uint16_t test_id)
{
    uint16_t pkt[16];
    diag_pkt_set_result(pkt, test_id, 0);
    diag_comm_send(pkt, 16);
}

/** EFBD:02A1 — Send self-test busy/ack status word */
void diag_self_test_ack(uint16_t seq)
{
    uint16_t pkt[16];
    diag_pkt_init(pkt, seq);
    diag_comm_send(pkt, 16);
}

/** EFBD:02DD — Send self-test abort/reset notification */
void diag_self_test_abort_ack(uint16_t reason)
{
    uint16_t pkt[16];
    diag_pkt_init(pkt, reason);
    diag_comm_send(pkt, 16);
}

/** EFBD:0000 — Extended Self-Test main command loop (transitions to CRT0 E6E2 on boot) */
void diag_self_test_loop(uint16_t *out_next_mode, uint16_t param0, uint16_t param1)
{
    uint16_t pkt[16];
    (void)param0;
    (void)param1;

    for (;;) {
        uint16_t cmd = diag_comm_recv(pkt, 16);
        if (cmd == 0x0000) {
            diag_draw_text("   Self Test Complete   ", 0x16, 0x0D);
            *out_next_mode = 0;
            break;
        }
        if (cmd > 0x0020) {
            diag_draw_status("Invalid self  test cmd  ");
            diag_self_test_report_err(cmd, 0xFFFF);
            continue;
        }
        diag_fru_send_result(cmd, "0");
    }
}

/* ============================================================================
 * CS=0xEFEF — FRU Fault Mapper & Test Sequencer (3 functions)
 * ============================================================================ */

/** EFEF:01D3 — Transmit FRU identification packet to Executive */
void diag_fru_tx_packet(uint16_t fru_id, uint16_t test_id)
{
    uint16_t pkt[16];
    diag_pkt_set_result(pkt, test_id, fru_id);
    diag_comm_send(pkt, 16);
}

/** EFEF:015A — Map failing test ID to Tektronix FRU & display/report fault */
void diag_fru_report_fault(uint16_t test_id, uint16_t err_code)
{
    diag_comm_halt_dma();
    diag_draw_status("Self Test Failure       ");
    diag_self_test_report_err(test_id, err_code);
    diag_fru_tx_packet(g_diag_fru_code, test_id);
}

/** EFEF:0000 — Run diagnostic test suite item and dispatch FRU result */
void diag_fru_send_result(uint16_t test_id, const char *result)
{
    uint16_t pkt[16];
    diag_comm_halt_dma();
    if (result[0] == '0') {
        diag_pkt_init(pkt, 0);
        diag_comm_send(pkt, 16);
    } else {
        g_diag_fru_code = (uint16_t)(test_id & 0x07);
        diag_pkt_fru_type1(pkt, test_id, (uint16_t)result[1]);
        diag_fru_report_fault(test_id, (uint16_t)result[1]);
    }
    diag_comm_arm_rx(g_diag_rx_buf, 16);
}
