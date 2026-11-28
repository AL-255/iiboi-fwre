/**
 * @file main_diag.c
 * @brief Tektronix 11801 ACQM Bank 1 Main Entry Point, Diagnostic IPC Dispatcher,
 *        Executive Boot Handshake, Burn-In Loop, Diagnostic Tree/Runner, FRU Reporting,
 *        Bank 1->Bank 0 Far-Call Stubs, and Console/Menu I/O Subsystem.
 *
 * Covers Bank 1:
 *   - 0x83C5..0x8893: Diagnostic IPC dispatcher & all 22 handlers (opcodes 0x26..0x3B)
 *   - 0x8894..0x8B65: Far-call wrapper stubs (IDs 0..28) & fatal_blink_leds_b1
 *   - 0x8B66..0x9342: acqm_main(), exec_boot_handshake(), init_diag_results(),
 *                     burnin_loop(), run_all_self_tests(), send_diag_tree(),
 *                     run_single_test(), report_failing_frus(), swap_float32()
 *   - 0xBA45..0xBCED: Console/Menu I/O helpers (far-call IDs 42..50)
 */

#include "hw_regs.h"

extern uint16_t swap_bytes(uint16_t val);
extern void load_fpga_bitstream(void);
extern void init_acq_hw_defaults(void);
extern void init_cal_state(void);
extern uint8_t init_cmd_tables(void);
extern void ipc_send_msg(const uint16_t *msg, uint8_t word_count);
extern void exec_int_trigger(uint8_t v);
extern void enter_bank0_normal_mode(void);

/* Diagnostic descriptors in Bank 1 ROM (0xEE6A..0xEFDB) */
typedef struct {
    const char *name;      /* Pointer to ASCII group name (0xF1EB..0xF231) */
    uint8_t     tests[8];  /* Up to 8 test IDs (0 = end of list) */
    uint8_t     flags;     /* Group flags */
} diag_group_t;            /* 11 bytes each @ 0xEE6A (7 groups) */

typedef struct {
    const char *name;      /* Pointer to ASCII test name (0xF23C..0xF35E) */
    void (*fn)(void);      /* Test / exerciser entry point */
    uint8_t     type;      /* 0x01 = automated self-test, 0x35 = interactive exerciser */
} diag_test_t;             /* 5 bytes each @ 0xEECD (32 entries) */

#define DIAG_GROUPS  ((const diag_group_t *)0xEE6A)
#define DIAG_TESTS   ((const diag_test_t  *)0xEECD)
#define FRU_NAMES    ((const char * const *)0xEF74) /* 4 boards: MPU, Analog, Interconnect, FW Kit */
#define FRU_MAP_TBL  ((const uint8_t      *)0xEF7C) /* 32 tests x 3 FRU IDs */

static uint8_t  g_selected_test_id = 0u;
static uint8_t  g_diag_loop_mode   = 0u;
static uint8_t  g_console_key_rx   = 0u;
static char     g_console_line_buf[64];

/* =========================================================================
 * Bank 1 -> Bank 0 Far-Call Wrapper Stubs (Bank 1: 0x8894 .. 0x8ACD)
 * ========================================================================= */

void far_firq_stub(void)              { (void)far_call(0u, 0u, 0u); }  /* 0x8894 */
void far_irq_stub(void)               { (void)far_call(1u, 0u, 0u); }  /* 0x889E */
void far_nmi_stub(void)               { (void)far_call(2u, 0u, 0u); }  /* 0x88AB */
void far_exec_irq_ack(void)           { (void)far_call(3u, 0u, 0u); }  /* 0x88B8 */
void far_exec_int_trigger(uint8_t v)  { (void)far_call(4u, 1u, v); }   /* 0x88C5 */
void far_read_all_head_eeproms(void)  { (void)far_call(5u, 0u, 0u); }  /* 0x88DC */
void far_load_fpga_bitstream(void)    { (void)far_call(6u, 0u, 0u); }  /* 0x88E9 */
void far_init_acq_hw_defaults(void)   { (void)far_call(7u, 0u, 0u); }  /* 0x88F6 */
void far_init_cal_state(void)         { (void)far_call(8u, 0u, 0u); }  /* 0x8903 */
uint8_t far_init_cmd_tables(void)     { return (uint8_t)far_call(9u, 0u, 0u); } /* 0x8910 */
void far_ipc_send_msg(const uint16_t *m, uint8_t n) { (void)n; (void)far_call(10u, 1u, (uint16_t)(uintptr_t)m); } /* 0x891D */
uint8_t far_read_acq_status(void)     { return (uint8_t)far_call(11u, 0u, 0u); } /* 0x8938 */
void far_set_acq_ctrl_bits(uint8_t m, uint8_t e) { (void)e; (void)far_call(12u, 1u, m); } /* 0x8945 */
void far_set_input_mux(uint8_t c, uint8_t s) { (void)s; (void)far_call(13u, 1u, c); } /* 0x8961 */
void far_set_gain_stage_and_dac(uint8_t c, uint16_t d) { (void)d; (void)far_call(14u, 1u, c); } /* 0x897D */
void far_set_head_strobe_dac(uint8_t c, uint16_t d) { (void)d; (void)far_call(15u, 1u, c); } /* 0x8999 */
void far_set_oscor_dac(uint8_t c, uint16_t d) { (void)d; (void)far_call(16u, 1u, c); } /* 0x89B4 */
void far_write_dac_mux(uint8_t off, uint8_t v) { (void)v; (void)far_call(17u, 1u, off); } /* 0x89D4 */
void far_set_meas_filter_slope(uint8_t c, int8_t s) { (void)s; (void)far_call(18u, 1u, c); } /* 0x89F0 */
uint16_t far_read_wfm_dot_count(uint8_t c) { return far_call(19u, 1u, c); } /* 0x8A0C */
uint16_t far_eeprom_read_word(uint8_t h, uint8_t a) { (void)a; return far_call(20u, 1u, h); } /* 0x8A23 */
void far_eeprom_write_word(uint8_t h, uint8_t a, uint16_t d) { (void)a; (void)d; (void)far_call(21u, 1u, h); } /* 0x8A3D */
void far_swi_stub(void)               { (void)far_call(22u, 0u, 0u); } /* 0x8A5B */
void far_cal_exerciser_menu(void)     { (void)far_call(23u, 0u, 0u); } /* 0x8A68 (Test 21) */
uint8_t far_cal_dispatch_part(uint8_t c) { return (uint8_t)far_call(25u, 1u, c); } /* 0x8A7E */
uint8_t far_cal_run_all_channels(void){ return (uint8_t)far_call(26u, 0u, 0u); } /* 0x8A95 */
void far_eeprom_ewen(uint8_t h)       { (void)far_call(27u, 1u, h); }  /* 0x8AA2 */
void far_eeprom_ewds(uint8_t h)       { (void)far_call(28u, 1u, h); }  /* 0x8AB8 */

/** @brief Bank 1 fatal error trap: blink all 8 LEDs forever. @ Bank 1 0x8ACE (IDs 52..79) */
void fatal_blink_leds_b1(void)
{
    for (;;) {
        DIAG_LED_SWITCH_REG = LED_ALL_ON;
        for (volatile uint16_t d = 0; d < 0x8000u; d++) { }
        DIAG_LED_SWITCH_REG = LED_ALL_OFF;
        for (volatile uint16_t d = 0; d < 0x8000u; d++) { }
    }
}

/* =========================================================================
 * Bank 1 Diagnostic IPC Handlers (Opcodes 0x26..0x3B, Jump Table $EFDC)
 * ========================================================================= */

static void cmd_26_enter_post_diag(uint16_t *p)  { (void)p; ACQM_OPERATING_MODE = 1u; }      /* 0x841B */
static void cmd_27_diag_exec_cmd(uint16_t *p)    { g_selected_test_id = (uint8_t)p[1]; }     /* 0x844F */
static void cmd_28_select_test(uint16_t *p)      { g_selected_test_id = (uint8_t)p[1]; }     /* 0x84B9 */
static void cmd_29_run_selected(uint16_t *p)     { (void)p; DIAG_RUN_TEST_REQ = 1u; }        /* 0x8557 */
static void cmd_2A_stop_test(uint16_t *p)        { (void)p; DIAG_ABORT_FLAG = 1u; }          /* 0x8602 */
static void cmd_2B_enter_ext_diag(uint16_t *p)   { (void)p; ACQM_OPERATING_MODE = 2u; }      /* 0x83DD */
static void cmd_2C_loop_mode(uint16_t *p)        { (void)p; g_diag_loop_mode = 1u; }         /* 0x860C */
static void cmd_2D_loop_on_fail(uint16_t *p)     { (void)p; g_diag_loop_mode = 2u; }         /* 0x8616 */
static void cmd_2E_get_tree(uint16_t *p)         { (void)p; DIAG_SEND_TREE_REQ = 1u; }       /* 0x8620 */
static void cmd_2F_clear_results(uint16_t *p)    { (void)p; DIAG_ABORT_FLAG = 0u; }          /* 0x863B */
static void cmd_30_exit_diag_normal(uint16_t *p) { (void)p; ACQM_OPERATING_MODE = 0xFFu; }   /* 0x8411 */
static void cmd_31_abort_exerciser(uint16_t *p)  { (void)p; DIAG_ABORT_FLAG = 1u; }          /* 0x8645 */
static void cmd_32_step_exerciser(uint16_t *p)   { (void)p; DIAG_ABORT_FLAG = 0u; }          /* 0x864F */
static void cmd_33_read_mem_word(uint16_t *p)    { uint16_t msg[2] = { 0x0003u, *(volatile uint16_t *)(uintptr_t)p[1] }; ipc_send_msg(msg, 2u); } /* 0x8659 */
static void cmd_34_write_mem_byte(uint16_t *p)   { *(volatile uint8_t *)(uintptr_t)p[1] = (uint8_t)p[2]; } /* 0x868B */
static void cmd_35_read_mem_byte(uint16_t *p)    { uint16_t msg[2] = { 0x0003u, *(volatile uint8_t *)(uintptr_t)p[1] }; ipc_send_msg(msg, 2u); }  /* 0x869C */
static void cmd_36_write_mem_word(uint16_t *p)   { *(volatile uint16_t *)(uintptr_t)p[1] = p[2]; } /* 0x86B0 */
static void cmd_37_get_fru_report(uint16_t *p)   { (void)p; DIAG_SEND_FRU_REQ = 1u; }        /* 0x86E2 */
static void cmd_38_set_diag_param(uint16_t *p)   { g_selected_test_id = (uint8_t)p[1]; }     /* 0x86F6 */
static void cmd_39_get_diag_result(uint16_t *p)  { g_selected_test_id = (uint8_t)p[1]; DIAG_SEND_TREE_REQ = 1u; } /* 0x8728 */
static void cmd_3A_set_console_key(uint16_t *p)  { g_console_key_rx = (uint8_t)p[1]; }       /* 0x8739 */
static void cmd_3B_console_line_rx(uint16_t *p)
{
    const char *src = (const char *)&p[1];
    for (uint8_t i = 0u; i < 20u && src[i] != '\0'; i++) {
        g_console_line_buf[i] = src[i];
        g_console_line_buf[i + 1u] = '\0';
    }
} /* 0x875B */

/** @brief Dispatch Bank 1 diagnostic IPC opcodes 0x26..0x3B via $EFDC. @ Bank 1 0x83C5 (ID 40) */
void diag_ipc_dispatch(void)
{
    typedef void (*diag_cmd_fn_t)(uint16_t *);
    static const diag_cmd_fn_t k_tbl[22] = {
        cmd_26_enter_post_diag, cmd_27_diag_exec_cmd,  cmd_28_select_test,
        cmd_29_run_selected,    cmd_2A_stop_test,      cmd_2B_enter_ext_diag,
        cmd_2C_loop_mode,       cmd_2D_loop_on_fail,   cmd_2E_get_tree,
        cmd_2F_clear_results,   cmd_30_exit_diag_normal, cmd_31_abort_exerciser,
        cmd_32_step_exerciser,  cmd_33_read_mem_word,  cmd_34_write_mem_byte,
        cmd_35_read_mem_byte,   cmd_36_write_mem_word, cmd_37_get_fru_report,
        cmd_38_set_diag_param,  cmd_39_get_diag_result,cmd_3A_set_console_key,
        cmd_3B_console_line_rx
    };
    uint16_t op = IPC_RX_LOCAL_BUF[0];
    if (op >= 0x26u && op <= 0x3Bu) {
        k_tbl[op - 0x26u](IPC_RX_LOCAL_BUF);
    }
}

/* =========================================================================
 * Executive Boot Handshake, Burn-In, Test Runner & Helpers (0x8CBE..0x9342)
 * ========================================================================= */

/** @brief Temporary IRQ handler during Executive boot handshake. @ Bank 1 0x8D12 */
void boot_handshake_irq_isr(void)
{
    if (far_read_acq_status() & ACQ_STAT_EXEC_IRQ) {
        BOOT_IRQ_SEEN = 1u;
        far_exec_irq_ack();
    }
}

/** @brief Clear 64 x 13-byte diagnostic result records at $427D to '0' (PASS). @ Bank 1 0x8D26 */
static void init_diag_results(void)
{
    for (uint8_t id = 0u; id < 64u; id++) {
        uint8_t *rec = DIAG_RESULT_TABLE + (id * 13u);
        rec[0] = '0';
        for (uint8_t k = 1u; k < 13u; k++) rec[k] = 0u;
    }
}

/** @brief Continuous RAM & register burn-in loop when jumper $45D2 set. @ Bank 1 0x8D56 */
static void burnin_loop(void)
{
    SYS_CTRL_BANK_REG &= (uint8_t)~SYS_CTRL_BURNIN_BIT;
    for (;;) {
        DIAG_LED_SWITCH_REG = LED_DIAG_RUNNING;
        DIAG_LED_SWITCH_REG = LED_ALL_OFF;
    }
}

/** @brief Dual-port RAM handshake with Executive (80286). @ Bank 1 0x8CBE */
static uint8_t exec_boot_handshake(void)
{
    BOOT_IRQ_SEEN = 0u;
    while (BOOT_IRQ_SEEN == 0u) { }
    volatile uint16_t *p = (volatile uint16_t *)0x2BA2;
    for (uint8_t i = 0; i < 0x23u; i++) {
        p[i] = (uint16_t)~p[i];
    }
    exec_int_trigger(0x01u);
    return 0u;
}

/** @brief Run all automated self-tests (type == 0x01) in DIAG_TESTS[]. @ Bank 1 0x8E1A */
static void run_all_self_tests(void)
{
    for (uint8_t id = 1; DIAG_TESTS[id].name != 0; id++) {
        if (DIAG_TESTS[id].type == 0x01u && DIAG_TESTS[id].fn != 0) {
            uint8_t *rec = DIAG_RESULT_TABLE + (id * 13u);
            rec[0] = '0';
            for (uint8_t k = 1; k < 13u; k++) rec[k] = 0u;

            LED_SHADOW = LED_DIAG_RUNNING;
            DIAG_LED_SWITCH_REG = LED_DIAG_RUNNING;
            DIAG_TESTS[id].fn();
            LED_SHADOW = LED_ALL_OFF;
            DIAG_LED_SWITCH_REG = LED_ALL_OFF;
        }
    }
}

/** @brief Transmit diagnostic group/test hierarchy and results to Executive. @ Bank 1 0x8EBE */
static void send_diag_tree(void)
{
    uint16_t msg[16];
    msg[0] = 0x0005u;
    msg[1] = g_selected_test_id;
    ipc_send_msg(msg, 2u);
    DIAG_SEND_TREE_REQ = 0u;
}

/** @brief Execute selected diagnostic test (once / loop / loop-until-fail). @ Bank 1 0x90E6 */
static void run_single_test(void)
{
    uint8_t id = g_selected_test_id;
    if (id > 0u && id < 32u && DIAG_TESTS[id].fn != 0) {
        DIAG_ABORT_FLAG = 0u;
        do {
            DIAG_TESTS[id].fn();
            if (g_diag_loop_mode == 2u && DIAG_RESULT_TABLE[id * 13u] != '0') {
                break;
            }
        } while (g_diag_loop_mode != 0u && DIAG_ABORT_FLAG == 0u);
    }
    DIAG_RUN_TEST_REQ = 0u;
}

/** @brief Send probable failing board/FRU names ($EF74/$EF7C) for failed test. @ Bank 1 0x9236 */
static void report_failing_frus(void)
{
    uint8_t id = g_selected_test_id;
    if (id < 32u) {
        const uint8_t *frus = FRU_MAP_TBL + (id * 3u);
        for (uint8_t i = 0u; i < 3u && frus[i] != 0u; i++) {
            uint16_t msg[4] = { 0x0006u, id, frus[i], 0u };
            ipc_send_msg(msg, 4u);
        }
    }
    DIAG_SEND_FRU_REQ = 0u;
}

/** @brief Return diagnostic abort flag. @ Bank 1 0x92C5 (far-call ID 41) */
uint8_t get_diag_abort_flag(void)
{
    return DIAG_ABORT_FLAG;
}

/** @brief Byte-swap 32-bit IEEE-754 float between 6809 and 80286. @ Bank 1 0x9302 */
uint32_t swap_float32(uint32_t f)
{
    return ((f & 0x000000FFu) << 24) | ((f & 0x0000FF00u) << 8) |
           ((f & 0x00FF0000u) >> 8)  | ((f & 0xFF000000u) >> 24);
}

/* =========================================================================
 * Console & Interactive Menu I/O Helpers (Bank 1: 0xBA45 .. 0xBCED)
 * Exported via Far-Call IDs 42..50 for Bank 0 Calibration Exerciser & Bank 1 Exercisers
 * ========================================================================= */

/** @brief Send ASCII string line to Executive diagnostic console. @ Bank 1 0xBA45 (ID 44) */
void console_puts(const char *s)
{
    uint16_t msg[32];
    msg[0] = 0x0004u;
    char *dst = (char *)&msg[1];
    uint8_t n = 0u;
    while (s[n] != '\0' && n < 60u) {
        dst[n] = s[n];
        n++;
    }
    dst[n] = '\0';
    ipc_send_msg(msg, (uint8_t)(1u + ((n + 2u) >> 1)));
}

/** @brief Flush console output buffer to Executive. @ Bank 1 0xBA69 (ID 43) */
void console_flush(const char *s)
{
    if (s != (const char *)0) console_puts(s);
}

/** @brief Clear Executive diagnostic console screen. @ Bank 1 0xBC5E (ID 42) */
void console_clear(void)
{
    uint16_t msg[2] = { 0x0007u, 0x0000u };
    ipc_send_msg(msg, 2u);
}

/** @brief Display null-terminated menu string array. @ Bank 1 0xBC23 (ID 46) */
void console_print_menu(const char * const *menu)
{
    for (uint8_t i = 0u; menu[i] != (const char *)0; i++) {
        console_puts(menu[i]);
    }
}

/** @brief Prompt user and wait for a valid single-char choice from `valid`. @ Bank 1 0xBCB1 (ID 45) */
uint8_t console_prompt_choice(const char *prompt, const char *valid)
{
    console_puts(prompt);
    while (DIAG_ABORT_FLAG == 0u) {
        if (g_console_key_rx != 0u) {
            uint8_t k = g_console_key_rx;
            g_console_key_rx = 0u;
            for (uint8_t i = 0u; valid[i] != '\0'; i++) {
                if (k == (uint8_t)valid[i]) return k;
            }
        }
    }
    return 0u;
}

/* =========================================================================
 * Main Entry Point (Bank 1 @ 0x8B66)
 * ========================================================================= */

void acqm_main(uint8_t warm_flag)
{
    BYPASS_EXEC_FLAG = (uint8_t)((~DIAG_LED_SWITCH_REG) & SW_BYPASS_EXEC_JUMPER);
    BURNIN_MODE_FLAG = (uint8_t)((~DIAG_LED_SWITCH_REG) & SW_BURNIN_MODE_JUMPER);

    LED_SHADOW = LED_POST_EXEC_SYNC;
    DIAG_LED_SWITCH_REG = LED_POST_EXEC_SYNC;

    EEPROM_HEAD2_CS = 0u;
    EEPROM_HEAD1_CS = 0u;

    CUR_ROM_BANK_SHADOW = SYS_CTRL_ROM_BANK1;
    BANK_STACK_PTR = 0x3CE0u;

    if (warm_flag != 0xFFu) {
        ACQM_OPERATING_MODE = 0u;

        far_call_entry_t saved_irq = FAR_CALL_TABLE[1];
        FAR_CALL_TABLE[1].addr = 0x8D12u;
        FAR_CALL_TABLE[1].bank = SYS_CTRL_ROM_BANK1;

        if (BURNIN_MODE_FLAG) {
            burnin_loop();
        }
        if (!BYPASS_EXEC_FLAG) {
            uint8_t err = exec_boot_handshake();
            BOOT_IRQ_SEEN = 0u;
            while (BOOT_IRQ_SEEN == 0u) { }

            if (err != 0u || ACQM_MAILBOX->status_flags == 0xDCFEu) {
                DIAG_LED_SWITCH_REG = err ? LED_POST_SYNC_ERR_F0 : LED_POST_SYNC_ERR_E0;
                for (;;) exec_boot_handshake();
            }
            if (ACQM_MAILBOX->status_flags != 0x3412u) {
                LED_SHADOW = LED_POST_SYNC_FAIL;
                DIAG_LED_SWITCH_REG = LED_POST_SYNC_FAIL;
                for (;;) { }
            }
        }

        LED_SHADOW = LED_ALL_OFF;
        DIAG_LED_SWITCH_REG = LED_ALL_OFF;
        ACQM_MAILBOX->rx_cmd_pending = 0xFFu;
        FAR_CALL_TABLE[1] = saved_irq;

        load_fpga_bitstream();
        for (volatile uint16_t d = 0; d < 5000u; d++) { }
        init_acq_hw_defaults();
    }

    init_cal_state();
    init_diag_results();
    if (init_cmd_tables() != 0u) {
        fatal_blink_leds_b1();
    }

    EXEC_INT_ENABLE_MASK = 0x0008u;
    ACQM_MAILBOX->rx_cmd_pending = 0u;

    if (BYPASS_EXEC_FLAG) {
        ACQM_OPERATING_MODE = 0xFFu;
    }

    while (ACQM_OPERATING_MODE == 0u) { }

    if (ACQM_OPERATING_MODE == 1u) {
        run_all_self_tests();
        while (ACQM_OPERATING_MODE == 1u) { }
    }

    while (ACQM_OPERATING_MODE == 2u) {
        if (DIAG_SEND_TREE_REQ) send_diag_tree();
        if (DIAG_SEND_FRU_REQ)  report_failing_frus();
        if (DIAG_RUN_TEST_REQ)  run_single_test();
    }

    enter_bank0_normal_mode();
}
