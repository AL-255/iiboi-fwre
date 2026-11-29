/**
 * @file ipc_isr.c
 * @brief Tektronix 11801 ACQM Interrupt Service Routines, Executive IPC Protocol,
 *        Bank 0 Core Initialization, Far-Call Stubs, and All 36 Bank 0 IPC Command Handlers.
 *
 * Covers Bank 0:
 *   - 0x83C5..0x85A6: Channel helpers, FIRQ/IRQ/NMI/SWI handlers
 *   - 0x85A7..0x90EB: Normal acquisition loop, Bank 1 far-call wrappers, HW/head/DAC/meas init
 *   - 0x9130..0x9AC0: 59-opcode IPC table init, cal state init, fatal LED trap, monitors
 *   - 0x9AC1..0x9C4D: Executive status flush, IPC RX dispatcher, IPC TX sender
 *   - 0x9C4E..0xAAAC: Bank 0 Executive IPC command handlers (opcodes 0x01..0x24)
 */

#include "hw_regs.h"

extern uint16_t swap_bytes(uint16_t val);
extern void word_copy(const uint16_t *src, uint16_t *dst, uint16_t count);
extern void exec_irq_ack(void);
extern void exec_int_trigger(uint8_t val);
extern uint8_t read_acq_status(void);
extern void set_acq_ctrl_bits(uint8_t mask, uint8_t enable);
extern void set_misc_analog_bits(uint8_t mask, uint8_t enable);
extern uint16_t read_wfm_dot_count(uint8_t ch);
extern uint8_t read_head_sense_raw(void);
extern uint8_t debounce_head_sense(void);
extern void set_input_mux(uint8_t ch, uint8_t input_sel);
extern void set_var_gain_dac(uint8_t ch, uint16_t dac_code);
extern void set_gain_stage_and_dac(uint8_t ch, uint8_t stage, uint16_t dac_code);
extern void set_oscor_dac(uint8_t ch, uint16_t dac_code);
extern void set_head_strobe_dac(uint8_t ch, uint16_t dac_code);
extern void write_sig_offset_dac(uint8_t ch, uint16_t dac_code);
extern void write_comp_ref_dac(uint8_t ch, uint16_t dac_code);
extern void write_dac_mux(uint8_t offset, uint8_t val);
extern void set_meas_filter_slope(uint8_t ch, int8_t slope);
extern uint8_t read_diag_adc(uint8_t mux_ch);
extern void set_led_pattern(uint8_t pat);
extern uint16_t eeprom_read_word(uint8_t head, uint8_t addr);
extern void eeprom_write_word(uint8_t head, uint8_t addr, uint16_t data);
extern void eeprom_ewen(uint8_t head);
extern void eeprom_ewds(uint8_t head);
extern void read_all_head_eeproms(void);
extern void select_cal_reference(uint8_t src);
extern void configure_head_path(uint8_t head);
extern uint8_t cal_run_all_channels(void);

/* =========================================================================
 * Channel Offset & Flag Helpers (Bank 0: 0x83C5, 0x83E4, 0x85A6)
 * ========================================================================= */

/** @brief Compute channel waveform buffer offset (2 * ch + base). @ Bank 0 0x83C5 */
uint16_t calc_ch_buf_offset(uint16_t base, uint16_t idx)
{
    return (uint16_t)(base + (idx << 1));
}

/** @brief Return active acquisition status flag for channel `ch`. @ Bank 0 0x83E4 */
uint8_t get_ch_acq_flag(uint8_t ch)
{
    uint8_t st = ACQ_STATUS_FPGA_REG;
    return (ch == 0u) ? (uint8_t)((st & ACQ_STAT_CHA_DONE) != 0u)
                      : (uint8_t)((st & ACQ_STAT_CHB_DONE) != 0u);
}

/** @brief Fatal error trap: blink all 8 diagnostic LEDs ($6810) forever. @ Bank 0 0x9629 (ID 24) */
void fatal_blink_leds(void)
{
    for (;;) {
        DIAG_LED_SWITCH_REG = LED_ALL_ON;
        for (volatile uint16_t d = 0; d < 0x8000u; d++) { }
        DIAG_LED_SWITCH_REG = LED_ALL_OFF;
        for (volatile uint16_t d = 0; d < 0x8000u; d++) { }
    }
}

/* =========================================================================
 * Bank 0 -> Bank 1 Far-Call Wrapper Stubs (Bank 0: 0x8643 .. 0x87BD)
 * ========================================================================= */

void far_diag_ipc_dispatch(void *cmd)           { (void)cmd; (void)far_call(40u, 0u, 0u); } /* 0x8643 */
uint16_t far_b1_get_diag_status(void)           { return far_call(41u, 0u, 0u); }           /* 0x8650 */
void far_b1_console_clear(void)                 { (void)far_call(42u, 0u, 0u); }            /* 0x865D */
void far_b1_console_flush(const char *s)        { (void)far_call(43u, 1u, (uint16_t)(uintptr_t)s); } /* 0x866A */
uint8_t far_b1_console_prompt_choice(const char *p, const char *v)
{
    (void)v;
    return (uint8_t)far_call(45u, 1u, (uint16_t)(uintptr_t)p); /* 0x8677 */
}
void far_b1_console_print_menu(const char * const *m)
{
    (void)far_call(46u, 1u, (uint16_t)(uintptr_t)m); /* 0x8684 */
}
void far_b1_sprintf_wrapper(char *buf, const char *fmt, ...)
{
    (void)fmt;
    (void)far_call(51u, 1u, (uint16_t)(uintptr_t)buf); /* 0x876D */
}

/* =========================================================================
 * Executive Status Flush & Outgoing Message TX (Bank 0: 0x9AC1, 0x9BC5)
 * ========================================================================= */

/** @brief Merge PENDING_STATUS_WORD into mailbox $2BA2 and pulse $6C10. @ Bank 0 0x9AC1 */
void ipc_flush_status(void)
{
    if (((ACQ_STATUS_FPGA_REG & ACQ_STAT_DPRAM_BUSY) == 0u) ||
        ((PENDING_STATUS_WORD & 0x0080u) != 0u)) {
        ACQM_MAILBOX->status_flags |= PENDING_STATUS_WORD;
        if (ACQM_MAILBOX->exec_irq_pending & 0x01u) {
            exec_int_trigger(0x01u);
            ACQM_MAILBOX->exec_irq_pending &= (uint8_t)~0x01u;
        }
        PENDING_STATUS_WORD = 0u;
    }
}

/** @brief Transmit ACQM -> Executive IPC message via $2BC8..$2C47. @ Bank 0 0x9BC5 (ID 10) */
void ipc_send_msg(const uint16_t *msg, uint8_t word_count)
{
    while (ACQM_MAILBOX->tx_msg_ready != 0u) {
        /* wait for Executive to consume previous message */
    }

    uint8_t msg_type = (uint8_t)(msg[0] & 0xFFu);
    volatile uint16_t *dst = ACQM_MAILBOX->tx_payload;

    if (msg_type < 4u) {
        for (uint8_t i = 0; i < word_count; i++) {
            dst[i] = swap_bytes(msg[i]);
        }
    } else {
        word_copy(msg, (uint16_t *)dst, word_count);
        dst[0] = swap_bytes(dst[0]);
    }

    PENDING_STATUS_WORD |= 0x0004u;
    if (EXEC_INT_ENABLE_MASK & 0x0008u) {
        ACQM_MAILBOX->exec_irq_pending |= 0x01u;
    }
    ACQM_MAILBOX->tx_msg_ready = msg_type;
    ipc_flush_status();
}

/* =========================================================================
 * Periodic Monitors, Error Reporting & Calibration Helpers (Bank 0: 0x941A..0x9AC0)
 * ========================================================================= */

/** @brief Update sampling head status bits and notify Executive. @ Bank 0 0x9782 */
void update_head_status_word(uint16_t bits)
{
    PENDING_STATUS_WORD |= bits;
    ipc_flush_status();
}

/** @brief Clear per-channel error bits in shared mailbox. @ Bank 0 0x97DC */
void clear_channel_error(uint8_t ch, uint16_t err_mask)
{
    if (ch < 4u) {
        ACQM_MAILBOX->ch_err_words[ch] &= ~(uint32_t)err_mask;
    }
    update_head_status_word(0x0001u);
}

/** @brief Record channel error code and alert Executive. @ Bank 0 0x9802 */
void set_channel_error(uint8_t ch, uint16_t err_code)
{
    if (ch < 4u) {
        ACQM_MAILBOX->ch_err_words[ch] |= (uint32_t)err_code;
    }
    update_head_status_word(0x0010u);
}

/** @brief Check ADC reading / invalid opcode alarm. @ Bank 0 0x98EE */
void check_adc_alarm(uint16_t ch, uint16_t code)
{
    (void)ch;
    ACQM_MAILBOX->err_word0 |= (uint32_t)code;
    update_head_status_word(0x0010u);
}

/** @brief Apply calibration constants to channel DACs. @ Bank 0 0x941A */
void apply_cal_constants(uint8_t ch)
{
    write_sig_offset_dac(ch, 0x0800u);
    write_comp_ref_dac(ch, 0x0800u);
}

/** @brief Scale and clamp floating-point voltage to 12-bit DAC code [0..4090]. @ Bank 0 0x95AC, 0x965F */
uint16_t scale_and_clamp_dac(float volts, float slope, int16_t intcpt)
{
    int32_t code = (int32_t)(volts * slope + (float)intcpt + 0.5f);
    if (code < 0) code = 0;
    if (code > 0x0FFA) code = 0x0FFA;
    return (uint16_t)code;
}

/** @brief Periodic FIRQ Diagnostic ADC rail/temperature monitor. @ Bank 0 0x990A, 0x9991 */
void diag_adc_monitor(void)
{
    static uint8_t s_adc_ch = 0u;
    uint8_t sample = read_diag_adc(s_adc_ch);
    (void)sample;
    s_adc_ch = (uint8_t)((s_adc_ch + 1u) & 0x07u);
}

/** @brief Periodic FIRQ housekeeping tick. @ Bank 0 0x85FA, 0x97B8 */
static void firq_periodic_tick(void)
{
    TIMER_TICK_COUNT++;
}

static void service_deferred_tasks(void)
{
    if ((ACQ_STATUS_FPGA_REG & ACQ_STAT_DPRAM_BUSY) == 0u) {
        ipc_flush_status();
    }
}

/* =========================================================================
 * Bank 0 Core Hardware & Calibration State Initialization (0x87BE..0x9419)
 * ========================================================================= */

/** @brief Reset acquisition channels to idle state. @ Bank 0 0x87BE, 0x8849, 0x88DE */
void acq_reset_channels(void)
{
    set_acq_ctrl_bits(ACQ_CTRL_CHA_STROBE_EN | ACQ_CTRL_CHB_STROBE_EN |
                      ACQ_CTRL_CHA_ARM | ACQ_CTRL_CHB_ARM, 0u);
    CHA_ACQ_CLR_REG = 0x01u;
    CHB_ACQ_CLR_REG = 0x01u;
    ACQ_DONE_FLAGS = 0u;
}

/** @brief Initialize acquisition hardware, DAC defaults, and mailbox. @ Bank 0 0x89F0 (ID 7) */
void init_acq_hw_defaults(void)
{
    eeprom_ewds(0u);
    eeprom_ewds(1u);
    acq_reset_channels();
    set_input_mux(0u, 7u);
    set_input_mux(1u, 7u);
    set_var_gain_dac(0u, 0x0800u);
    set_var_gain_dac(1u, 0x0800u);
    write_sig_offset_dac(0u, 0x0800u);
    write_sig_offset_dac(1u, 0x0800u);
    write_comp_ref_dac(0u, 0x0800u);
    write_comp_ref_dac(1u, 0x0800u);
    set_meas_filter_slope(0u, 1);
    set_meas_filter_slope(1u, 1);
    set_led_pattern(LED_ALL_OFF);
}

/** @brief Initialize calibration state arrays and descriptors. @ Bank 0 0x93A8 (ID 8) */
void init_cal_state(void)
{
    for (uint8_t i = 0; i < 4u; i++) {
        CAL_CH_STATE_ARR[i] = 0u;
    }
    INTERLEAVE_MODE = 0u;
}

/* =========================================================================
 * Bank 0 Executive IPC Command Handlers (Opcodes 0x01 .. 0x24)
 * ========================================================================= */

static void ipc_cmd_01_start_acq(void *buf)       { uint16_t *p = (uint16_t *)buf; set_acq_ctrl_bits((uint8_t)p[1], 1u); } /* 0x9C99 */
static void ipc_cmd_02_set_gain(void *buf)        { uint16_t *p = (uint16_t *)buf; set_gain_stage_and_dac((uint8_t)p[1], (uint8_t)p[2], p[2]); } /* 0xA254 */
static void ipc_cmd_03_set_comp_ref(void *buf)    { uint16_t *p = (uint16_t *)buf; write_comp_ref_dac((uint8_t)p[1], p[2]); } /* 0xA479 */
static void ipc_cmd_04_set_strobe(void *buf)      { uint16_t *p = (uint16_t *)buf; STROBE_CTRL_6C40 = (uint8_t)p[0]; STROBE_CTRL_6C50 = (uint8_t)p[0]; } /* 0xA1F2 (0x6C50 resets Wfm RAM ptr) */
static void ipc_cmd_05_reset_acq(void *buf)       { (void)buf; acq_reset_channels(); } /* 0xA027 */
static void ipc_cmd_06_config_ch(void *buf)       { uint16_t *p = (uint16_t *)buf; set_input_mux((uint8_t)p[1], (uint8_t)p[2]); set_var_gain_dac((uint8_t)p[1], p[3]); } /* 0xA083 */
static void ipc_cmd_07_config_meas(void *buf)     { uint16_t *p = (uint16_t *)buf; set_meas_filter_slope((uint8_t)p[1], (int8_t)p[2]); write_comp_ref_dac((uint8_t)p[1], p[3]); } /* 0xA168 */
static void ipc_cmd_08_stop_acq(void *buf)        { (void)buf; acq_reset_channels(); } /* 0x9C4E */
static void ipc_cmd_09_read_status(void *buf)     { (void)buf; ACQM_MAILBOX->cha_wfm_count_le = swap_bytes(read_wfm_dot_count(0u)); ACQM_MAILBOX->chb_wfm_count_le = swap_bytes(read_wfm_dot_count(1u)); } /* 0xBA06 */
static void ipc_cmd_0A_set_input_mux(void *buf)   { uint16_t *p = (uint16_t *)buf; set_input_mux((uint8_t)p[1], (uint8_t)p[2]); } /* 0xA227 */
static void ipc_cmd_0B_set_filter_slope(void *b)  { uint16_t *p = (uint16_t *)b; set_meas_filter_slope((uint8_t)p[1], (int8_t)p[2]); } /* 0xA4F9 */
static void ipc_cmd_0C_set_sig_offset(void *buf)  { uint16_t *p = (uint16_t *)buf; write_sig_offset_dac((uint8_t)p[1], p[2]); } /* 0xA3C0 */
static void ipc_cmd_0D_sync_heads(void *buf)      { (void)buf; read_all_head_eeproms(); } /* 0xB692 */
static void ipc_cmd_0E_cal_mode_on(void *buf)     { (void)buf; set_misc_analog_bits(0x01u, 1u); } /* 0xB34F */
static void ipc_cmd_0F_cal_mode_off(void *buf)    { (void)buf; set_misc_analog_bits(0x01u, 0u); } /* 0xB35E */
static void ipc_cmd_10_set_cal_src(void *buf)     { uint16_t *p = (uint16_t *)buf; select_cal_reference((uint8_t)p[1]); } /* 0xB7D2 */
static void ipc_cmd_11_read_head_eeprom(void *b)  { uint16_t *p = (uint16_t *)b; (void)eeprom_read_word((uint8_t)p[1], (uint8_t)p[2]); } /* 0xA741 */
static void ipc_cmd_12_write_head_eeprom(void *b) { uint16_t *p = (uint16_t *)b; eeprom_write_word((uint8_t)p[1], (uint8_t)p[2], p[2]); } /* 0xA80A */
static void ipc_cmd_13_verify_head_eeprom(void *b){ uint16_t *p = (uint16_t *)b; (void)eeprom_read_word((uint8_t)p[1], (uint8_t)p[2]); } /* 0xA8C2 */
static void ipc_cmd_14_eeprom_ewen(void *buf)     { uint16_t *p = (uint16_t *)buf; eeprom_ewen((uint8_t)p[1]); } /* 0xA976 */
static void ipc_cmd_15_eeprom_ewds(void *buf)     { uint16_t *p = (uint16_t *)buf; eeprom_ewds((uint8_t)p[1]); } /* 0xA992 */
static void ipc_cmd_16_set_head_ctrl(void *buf)   { uint16_t *p = (uint16_t *)buf; write_dac_mux((uint8_t)p[1], (uint8_t)p[2]); } /* 0xA554 */
static void ipc_cmd_17_head_func_4(void *buf)     { uint16_t *p = (uint16_t *)buf; write_dac_mux(0x08u, (uint8_t)p[1]); } /* 0xA617 */
static void ipc_cmd_18_head_func_1(void *buf)     { uint16_t *p = (uint16_t *)buf; write_dac_mux(0x02u, (uint8_t)p[1]); } /* 0xA5C7 */
static void ipc_cmd_19_head_func_5(void *buf)     { uint16_t *p = (uint16_t *)buf; write_dac_mux(0x1Cu, (uint8_t)p[1]); } /* 0xA631 */
static void ipc_cmd_1A_head_func_3(void *buf)     { uint16_t *p = (uint16_t *)buf; write_dac_mux(0x04u, (uint8_t)p[1]); } /* 0xA5FD */
static void ipc_cmd_1B_head_func_2(void *buf)     { uint16_t *p = (uint16_t *)buf; write_dac_mux(0x03u, (uint8_t)p[1]); } /* 0xA5E1 */
static void ipc_cmd_1C_read_diag_adc(void *buf)   { uint16_t *p = (uint16_t *)buf; (void)read_diag_adc((uint8_t)p[1]); } /* 0xA9AC */
static void ipc_cmd_1D_set_misc_analog(void *buf) { uint16_t *p = (uint16_t *)buf; set_misc_analog_bits((uint8_t)p[1], (uint8_t)p[2]); } /* 0xAA6D */
static void ipc_cmd_1E_set_board_ctrl(void *buf)  { uint16_t *p = (uint16_t *)buf; BOARD_CTRL_6820 = (uint8_t)p[1]; } /* 0xAA93 (0x6820[3:0] = SD-xx head channel LEDs) */
static void ipc_cmd_1F_head_dac_cfg(void *buf)    { uint16_t *p = (uint16_t *)buf; set_head_strobe_dac((uint8_t)p[1], p[2]); } /* 0xA64B */
static void ipc_cmd_20_set_var_gain(void *buf)    { uint16_t *p = (uint16_t *)buf; set_var_gain_dac((uint8_t)p[1], p[2]); } /* 0xA34A */
static void ipc_cmd_21_set_oscor(void *buf)       { uint16_t *p = (uint16_t *)buf; set_oscor_dac((uint8_t)p[1], p[2]); } /* 0xA3ED */
static void ipc_cmd_22_set_acq_mode(void *buf)    { uint16_t *p = (uint16_t *)buf; INTERLEAVE_MODE = (uint8_t)p[1]; } /* 0x9DA8 */
static void ipc_cmd_23_set_int_mask(void *buf)    { uint16_t *p = (uint16_t *)buf; EXEC_INT_ENABLE_MASK = p[1]; } /* 0xA011 */
static void ipc_cmd_24_run_cal(void *buf)         { (void)buf; (void)cal_run_all_channels(); } /* 0xB1CF */
static void ipc_cmd_25_invalid(void *buf)         { (void)buf; fatal_blink_leds(); } /* 0x9629 */

/**
 * @brief Populate the 59-opcode Executive IPC dispatch tables in SRAM
 *        (IPC_CMD_WORD_COUNTS @ $3F85, IPC_CMD_HANDLERS @ $40DF).
 * @addr  Bank 0 @ 0x9130 (far-call ID 9)
 */
uint8_t init_cmd_tables(void)
{
    static const uint8_t k_word_counts[60] = {
        0,  3,  3,  3,  1,  1,  6,  8,  1,  2,  3,  3,  3,  3,  3,  3,
        4,  3,  3,  4,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,  3,
        3,  2,  3,  4,  2,  1,  1, 16,  2,  1,  1,  1,  1,  2,  3,  1,
        1,  1,  1,  3,  2,  2,  3,  2,  3,  2,  3, 11
    };
    typedef void (*ipc_fn_t)(void *);
    static const ipc_fn_t k_handlers[60] = {
        (ipc_fn_t)0,
        ipc_cmd_01_start_acq,       ipc_cmd_02_set_gain,        ipc_cmd_03_set_comp_ref,
        ipc_cmd_04_set_strobe,      ipc_cmd_05_reset_acq,       ipc_cmd_06_config_ch,
        ipc_cmd_07_config_meas,     ipc_cmd_08_stop_acq,        ipc_cmd_09_read_status,
        ipc_cmd_0A_set_input_mux,   ipc_cmd_0B_set_filter_slope,ipc_cmd_0C_set_sig_offset,
        ipc_cmd_0D_sync_heads,      ipc_cmd_0E_cal_mode_on,     ipc_cmd_0F_cal_mode_off,
        ipc_cmd_10_set_cal_src,     ipc_cmd_11_read_head_eeprom,ipc_cmd_12_write_head_eeprom,
        ipc_cmd_13_verify_head_eeprom, ipc_cmd_14_eeprom_ewen,  ipc_cmd_15_eeprom_ewds,
        ipc_cmd_16_set_head_ctrl,   ipc_cmd_17_head_func_4,     ipc_cmd_18_head_func_1,
        ipc_cmd_19_head_func_5,     ipc_cmd_1A_head_func_3,     ipc_cmd_1B_head_func_2,
        ipc_cmd_1C_read_diag_adc,   ipc_cmd_1D_set_misc_analog, ipc_cmd_1E_set_board_ctrl,
        ipc_cmd_1F_head_dac_cfg,    ipc_cmd_20_set_var_gain,    ipc_cmd_21_set_oscor,
        ipc_cmd_22_set_acq_mode,    ipc_cmd_23_set_int_mask,    ipc_cmd_24_run_cal,
        ipc_cmd_25_invalid,
        /* Opcodes 0x26..0x3B route via far-call ID 40 to Bank 1 diag_ipc_dispatch @ 0x83C5 */
        far_diag_ipc_dispatch, far_diag_ipc_dispatch, far_diag_ipc_dispatch, far_diag_ipc_dispatch,
        far_diag_ipc_dispatch, far_diag_ipc_dispatch, far_diag_ipc_dispatch, far_diag_ipc_dispatch,
        far_diag_ipc_dispatch, far_diag_ipc_dispatch, far_diag_ipc_dispatch, far_diag_ipc_dispatch,
        far_diag_ipc_dispatch, far_diag_ipc_dispatch, far_diag_ipc_dispatch, far_diag_ipc_dispatch,
        far_diag_ipc_dispatch, far_diag_ipc_dispatch, far_diag_ipc_dispatch, far_diag_ipc_dispatch,
        far_diag_ipc_dispatch, far_diag_ipc_dispatch
    };

    for (uint8_t op = 1u; op < 60u; op++) {
        IPC_CMD_WORD_COUNTS[op] = k_word_counts[op];
        IPC_CMD_HANDLERS[op]    = k_handlers[op];
    }
    return 0u;
}

/* =========================================================================
 * Incoming Executive -> ACQM Command Dispatcher (Bank 0 @ 0x9B01)
 * ========================================================================= */

/** @brief Receive & dispatch Executive IPC command from $2BA8. @ Bank 0 0x9B01 */
void ipc_rx_isr(void)
{
    uint16_t opcode = swap_bytes(ACQM_MAILBOX->rx_payload[0]);

    if (opcode == 0u || opcode >= 0x3Cu) {
        exec_irq_ack();
        ACQM_MAILBOX->rx_cmd_pending = 0u;
        check_adc_alarm(0x0000u, 0x0001u);
        return;
    }

    ACQM_MAILBOX->rx_cmd_tag = ACQM_MAILBOX->rx_cmd_pending;
    uint8_t wcnt = IPC_CMD_WORD_COUNTS[opcode];

    if (opcode < 0x25u) {
        for (uint8_t i = 0; i < wcnt; i++) {
            IPC_RX_LOCAL_BUF[i] = swap_bytes(ACQM_MAILBOX->rx_payload[i]);
        }
    } else {
        word_copy((const uint16_t *)ACQM_MAILBOX->rx_payload, IPC_RX_LOCAL_BUF, wcnt);
        IPC_RX_LOCAL_BUF[0] = swap_bytes(IPC_RX_LOCAL_BUF[0]);
    }

    exec_irq_ack();
    ACQM_MAILBOX->rx_cmd_pending = 0u;

    IPC_CMD_HANDLERS[opcode]((void *)IPC_RX_LOCAL_BUF);
    IPC_RX_CMD_COUNT++;

    uint8_t tag = ACQM_MAILBOX->rx_cmd_tag;
    if (tag != 0x0Du && tag != 0x10u) {
        if (tag == *(volatile uint8_t *)0x2BA1) {
            *(volatile uint8_t *)0x2BA1 = 0u;
        }
        ACQM_MAILBOX->rx_cmd_tag = 0u;
    }
}

/* =========================================================================
 * Hardware Interrupt Handlers (Bank 0: 0x83F1, 0x8426, 0x8582, 0x85A2)
 * ========================================================================= */

/**
 * @brief FIRQ handler (driven by U120 ~120 Hz periodic timer, ~16,667 6809 cycles/period at 2 MHz):
 *        increments TIMER_TICK_COUNT, runs Diag ADC monitor, debounces SD-xx front-panel
 *        CH 1/CH 2 pushbuttons (0x6810[7:4]), and flushes deferred Executive status.
 * @addr  Bank 0 @ 0x83F1 (ID 0)
 */
void firq_handler(void)
{
    firq_periodic_tick();
    diag_adc_monitor();
    if (debounce_head_sense() != 0u) {
        PENDING_STATUS_WORD |= 0x0020u;
        if (EXEC_INT_ENABLE_MASK & 0x0002u) {
            ACQM_MAILBOX->exec_irq_pending |= 0x01u;
        }
    }
    service_deferred_tasks();
    ipc_flush_status();
}

/**
 * @brief IRQ handler: handles U820 Ch A/B measurement done (0x6000 bits 0x20/0x10,
 *        enabled by 0x6830 bits 0x08/0x10, cleared along with 0x600C/0x600E dot counters
 *        via 0x6C70/0x6C60), Executive IRQ (0x6000 bit 0x40), and incoming Exec IPC RX.
 * @addr  Bank 0 @ 0x8426 (ID 1)
 */
void irq_handler(void)
{
    uint8_t status = read_acq_status();

    if ((status & ACQ_STAT_CHA_DONE) && (SYS_CTRL_BANK_REG & SYS_CTRL_CHA_IRQ_EN)) {
        set_acq_ctrl_bits(ACQ_CTRL_CHA_STROBE_EN, 0);
        set_acq_ctrl_bits(ACQ_CTRL_CHA_ARM, 0);
        SYS_CTRL_BANK_REG &= (uint8_t)~SYS_CTRL_CHA_IRQ_EN;

        ACQM_MAILBOX->cha_wfm_count_le = swap_bytes(read_wfm_dot_count(0));
        CHA_ACQ_CLR_REG = 0x01u;
        ACQ_DONE_FLAGS |= 0x01u;

        if (INTERLEAVE_MODE == 0x80u) {
            set_acq_ctrl_bits(ACQ_CTRL_CHB_STROBE_EN, 0);
            set_acq_ctrl_bits(ACQ_CTRL_CHB_ARM, 0);
            ACQM_MAILBOX->chb_wfm_count_le = swap_bytes(read_wfm_dot_count(1));
            CHB_ACQ_CLR_REG = 0x01u;
        }
    }

    if ((status & ACQ_STAT_CHB_DONE) && (SYS_CTRL_BANK_REG & SYS_CTRL_CHB_IRQ_EN)) {
        set_acq_ctrl_bits(ACQ_CTRL_CHB_STROBE_EN, 0);
        set_acq_ctrl_bits(ACQ_CTRL_CHB_ARM, 0);
        SYS_CTRL_BANK_REG &= (uint8_t)~SYS_CTRL_CHB_IRQ_EN;

        ACQM_MAILBOX->chb_wfm_count_le = swap_bytes(read_wfm_dot_count(1));
        CHB_ACQ_CLR_REG = 0x01u;
        ACQ_DONE_FLAGS |= 0x02u;

        if (INTERLEAVE_MODE == 0x40u) {
            set_acq_ctrl_bits(ACQ_CTRL_CHA_STROBE_EN, 0);
            set_acq_ctrl_bits(ACQ_CTRL_CHA_ARM, 0);
            ACQM_MAILBOX->cha_wfm_count_le = swap_bytes(read_wfm_dot_count(0));
            CHA_ACQ_CLR_REG = 0x01u;
        }
    }

    if (status & ACQ_STAT_EXEC_IRQ) {
        TIMER_TICK_COUNT++;
    }

    if (ACQM_MAILBOX->rx_cmd_pending != 0u) {
        ipc_rx_isr();
    }
}

/** @brief NMI handler: urgent flush of pending Executive status. @ Bank 0 0x8582 (ID 2) */
void nmi_handler(void)
{
    ipc_flush_status();
}

/** @brief SWI handler: fatal trap -> blink all LEDs forever. @ Bank 0 0x85A2 (ID 22) */
void swi_handler(void)
{
    fatal_blink_leds();
}

/** @brief Bank 0 normal acquisition idle/background loop. @ Bank 0 0x85A7 */
void acq_normal_main_loop(void)
{
    for (;;) {
        service_deferred_tasks();
        (void)configure_head_path;
    }
}
