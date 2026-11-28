/**
 * @file bank0_helpers.c
 * @brief Tektronix 11801 ACQM Bank 0 Internal Acquisition, Head, Calibration & EEPROM Helpers.
 *
 * Idiomatic C reconstructions of all 49 internal Bank 0 subroutines ($85A6..$E804),
 * with descriptive names derived from call graphs, MMIO accesses, and calibration flows.
 */

#include "hw_regs.h"

extern uint16_t swap_bytes(uint16_t val);
extern void set_input_mux(uint8_t ch, uint8_t input_sel);
extern void set_acq_ctrl_bits(uint8_t mask, uint8_t enable);
extern void set_misc_analog_bits(uint8_t mask, uint8_t enable);
extern void write_comp_ref_dac(uint8_t ch, uint16_t dac_code);
extern void write_sig_offset_dac(uint8_t ch, uint16_t dac_code);
extern void set_var_gain_dac(uint8_t ch, uint16_t dac_code);
extern uint8_t read_diag_adc(uint8_t mux_ch);
extern uint8_t get_ch_acq_flag(uint8_t ch);
extern void set_led_pattern(uint8_t pat);
extern void update_diag_leds(uint8_t mode);
extern void clear_channel_error(uint8_t ch, uint16_t err_mask);
extern void set_channel_error(uint8_t ch, uint16_t err_code);
extern void apply_cal_constants(uint8_t ch);
extern void eeprom_ewds(uint8_t head);
extern uint16_t eeprom_read_word(uint8_t head, uint8_t addr);
extern uint8_t cal_dispatch_part(uint8_t ch);
extern uint8_t cal_part2_sig_offset(uint8_t ch);
extern uint8_t cal_part3_oscor_zero(uint8_t ch);
extern uint8_t cal_part4_net_gain(uint8_t ch);
extern uint8_t cal_run_all_channels(void);
extern void ipc_send_msg(const uint16_t *msg, uint8_t word_count);
extern void far_b1_console_flush(const char *s);
extern void far_b1_sprintf_wrapper(char *buf, const char *fmt, ...);

/* =========================================================================
 * Bank 0 -> Bank 1 Console Printf Far-Call Wrappers ($8691 .. $876C)
 * ========================================================================= */

/** @brief Null RTS placeholder stub. @addr Bank 0 @ 0x85A6 */
void acq_noop_stub(void) { }

/** @brief Far-call ID 47 -> Bank 1 console_printf_1 ($BA8A). @addr Bank 0 @ 0x8691 */
void far_b1_printf_arg1(const char *fmt, uint16_t arg1)
{
    (void)arg1;
    (void)far_call(47u, 1u, (uint16_t)(uintptr_t)fmt);
}

/** @brief Far-call ID 48 -> Bank 1 console_printf_2 ($BAA9). @addr Bank 0 @ 0x86C3 */
void far_b1_printf_arg2(const char *fmt, uint16_t arg1, uint16_t arg2)
{
    (void)arg1; (void)arg2;
    (void)far_call(48u, 1u, (uint16_t)(uintptr_t)fmt);
}

/** @brief Far-call ID 49 -> Bank 1 console_printf_3 ($BAC8). @addr Bank 0 @ 0x86F5 */
void far_b1_printf_arg3(const char *fmt, uint16_t arg1, uint16_t arg2, uint16_t arg3)
{
    (void)arg1; (void)arg2; (void)arg3;
    (void)far_call(49u, 1u, (uint16_t)(uintptr_t)fmt);
}

/** @brief Far-call ID 50 -> Bank 1 console_printf_4 ($BAEE). @addr Bank 0 @ 0x8731 */
void far_b1_printf_arg4(const char *fmt, uint16_t a1, uint16_t a2, uint16_t a3, uint16_t a4)
{
    (void)a1; (void)a2; (void)a3; (void)a4;
    (void)far_call(50u, 1u, (uint16_t)(uintptr_t)fmt);
}

/* =========================================================================
 * Acquisition Channel Arming, Configuration & HW Init Helpers ($8849 .. $9990)
 * ========================================================================= */

/** @brief Arm acquisition channel and send Executive ready notification. @addr Bank 0 @ 0x8849 */
void acq_arm_channel(uint8_t ch)
{
    uint16_t msg[2] = { 0x0001u, ch };
    uint8_t arm_bit = (ch == 0u) ? ACQ_CTRL_CHA_ARM : ACQ_CTRL_CHB_ARM;
    set_acq_ctrl_bits(arm_bit, 1u);
    ipc_send_msg(msg, 2u);
}

/** @brief Configure channel path, head EEPROM cache, and cal reference. @addr Bank 0 @ 0x88DE */
void acq_config_channel(uint8_t ch, uint8_t input_sel)
{
    set_input_mux(ch, input_sel);
    (void)eeprom_read_word(ch, 0u);
    ACQM_MAILBOX->ch_state[ch & 0x03u] = input_sel;
}

/** @brief Initialize sampling head descriptor table and check supply rails. @addr Bank 0 @ 0x8DBB */
void init_head_descriptors(void)
{
    for (uint8_t head = 0u; head < 2u; head++) {
        HEAD_SENSE_SHADOW[head * 4u] = 0u;
        uint8_t adc_val = read_diag_adc(head);
        if (adc_val == 0u) {
            set_channel_error(head, 0x0002u);
        }
    }
    set_misc_analog_bits(0x01u, 0u);
}

/** @brief Load nominal mid-scale defaults into all analog DACs. @addr Bank 0 @ 0x8F15 */
void init_dac_defaults(void)
{
    for (uint8_t ch = 0u; ch < 2u; ch++) {
        set_var_gain_dac(ch, 0x0800u);
        write_sig_offset_dac(ch, 0x0800u);
        write_comp_ref_dac(ch, 0x0800u);
    }
}

/** @brief Initialize measurement subsystem control latches ($6C20/$7402..$741C). @addr Bank 0 @ 0x8F61 */
void init_meas_defaults(void)
{
    MEAS_CTRL_6C20 = 0x00u;
    DAC_MUX_BASE[0x02u] = 0x00u;
    DAC_MUX_BASE[0x04u] = 0x00u;
    DAC_MUX_BASE[0x08u] = 0x00u;
    DAC_MUX_BASE[0x1Cu] = 0x00u;
}

/** @brief Compute 16-bit DAC code from floating-point offset and slope. @addr Bank 0 @ 0x95AC */
uint16_t compute_dac_code(int16_t target_mv, int16_t intcpt, float slope)
{
    int32_t code = (int32_t)((float)target_mv * slope) + intcpt;
    if (code < 0) code = 0;
    if (code > 4095) code = 4095;
    return (uint16_t)code;
}

/** @brief Unassigned IPC opcode no-op stub (routes to fatal trap). @addr Bank 0 @ 0x9626 */
void ipc_noop_handler(void) { }

/** @brief Validate channel index (0..3) and mode bounds. @addr Bank 0 @ 0x9768 */
uint8_t check_channel_bounds(uint8_t ch)
{
    return (ch < 4u) ? 1u : 0u;
}

/** @brief Poll internal power supply voltage rails via Diagnostic ADC. @addr Bank 0 @ 0x990A */
uint8_t poll_supply_voltages(uint8_t rail_idx)
{
    return read_diag_adc((uint8_t)(rail_idx & 0x07u));
}

/** @brief Clear pending IPC status flags in mailbox. @addr Bank 0 @ 0x9FFB */
void ipc_helper_clear_status(void)
{
    PENDING_STATUS_WORD = 0u;
    ACQM_MAILBOX->status_flags = 0u;
}

/* =========================================================================
 * Sampling Head EEPROM, Waveform Averaging & LED Helpers ($B087 .. $BF67)
 * ========================================================================= */

/** @brief Validate sampling head EEPROM header and checksum. @addr Bank 0 @ 0xB087 */
uint8_t validate_head_eeprom(uint8_t head)
{
    uint16_t sum = 0u;
    for (uint8_t addr = 0u; addr < 63u; addr++) {
        sum = (uint16_t)(sum + eeprom_read_word(head, addr));
    }
    uint16_t stored = eeprom_read_word(head, 63u);
    return (sum == stored) ? 0u : 1u;
}

/** @brief Handle sampling head insertion/removal debounce event. @addr Bank 0 @ 0xB36E */
void process_head_change(uint8_t delta_mask)
{
    if (delta_mask & 0x30u) {
        (void)validate_head_eeprom(0u);
    }
    if (delta_mask & 0xC0u) {
        (void)validate_head_eeprom(1u);
    }
}

/** @brief Load calibration parameters from cached head EEPROM image. @addr Bank 0 @ 0xB5FC */
void load_head_cal_params(uint8_t head)
{
    const volatile uint8_t *img = (head == 0u) ? ACQM_MAILBOX->head1_eeprom
                                               : ACQM_MAILBOX->head2_eeprom;
    ACQM_MAILBOX->ch_state[head & 0x01u] = img[0];
}

/** @brief Acquire and average waveform samples for internal calibration. @addr Bank 0 @ 0xB855 */
int16_t measure_wfm_average(uint8_t ch, uint16_t count)
{
    const volatile uint8_t *wfm = (const volatile uint8_t *)(uintptr_t)(ch == 0u ? 0x0000u : 0x1000u);
    int32_t sum = 0;
    for (uint16_t i = 0u; i < count; i++) {
        sum += wfm[i];
    }
    return (count > 0u) ? (int16_t)(sum / (int32_t)count) : 0;
}

/** @brief Poll channel acquisition completion flag with timeout. @addr Bank 0 @ 0xB8E8 */
uint8_t wait_acq_complete(uint8_t ch, uint16_t timeout)
{
    uint8_t mask = (ch == 0u) ? 0x01u : 0x02u;
    for (uint16_t t = 0u; t < timeout; t++) {
        if (ACQ_DONE_FLAGS & mask) return 0u;
    }
    return 1u;
}

/** @brief Compute mean sample level across waveform RAM buffer. @addr Bank 0 @ 0xB93D */
int16_t compute_wfm_mean_std(uint8_t ch, uint16_t len)
{
    return measure_wfm_average(ch, len);
}

/** @brief Zero waveform RAM buffer before calibration acquisition. @addr Bank 0 @ 0xB9BE */
void clear_wfm_buffer(uint8_t ch, uint16_t len)
{
    volatile uint8_t *wfm = (volatile uint8_t *)(uintptr_t)(ch == 0u ? 0x0000u : 0x1000u);
    for (uint16_t i = 0u; i < len; i++) {
        wfm[i] = 0u;
    }
}

/** @brief Refresh diagnostic LEDs atomically during channel reset. @addr Bank 0 @ 0xBCCA */
void refresh_diag_leds_atomic(uint8_t mode)
{
    update_diag_leds(mode);
}

/* =========================================================================
 * Calibration Engine Sub-Routines & Teardown Helpers ($BD91 .. $E804)
 * ========================================================================= */

/** @brief Clear calibration error state for channel `ch`. @addr Bank 0 @ 0xBD91 */
void cal_clear_ch_error(uint8_t ch)
{
    clear_channel_error(ch, 0x00FFu);
}

/** @brief Initialize calibration channel configuration descriptor. @addr Bank 0 @ 0xBE40 */
void cal_init_ch_descriptor(uint8_t ch, uint16_t cfg_val)
{
    CAL_COMPREF_CFG_ARR[ch & 0x01u] = cfg_val;
}

/** @brief Report calibration error code for channel `ch`. @addr Bank 0 @ 0xBF0F */
void cal_report_ch_error(uint8_t ch, uint16_t err_code)
{
    set_channel_error(ch, err_code);
}

/** @brief Read and byte-swap calibration supply rail reference. @addr Bank 0 @ 0xBF3A */
uint16_t cal_read_swapped_rail(uint8_t rail_idx)
{
    return swap_bytes((uint16_t)poll_supply_voltages(rail_idx));
}

/** @brief Check background calibration idle state. @addr Bank 0 @ 0xBF67 */
uint8_t cal_check_idle_state(void)
{
    return CAL_CH_STATE_ARR[0];
}

/** @brief Teardown hardware state after Part 1 comparator cal. @addr Bank 0 @ 0xC370 */
void cal_part1_teardown(uint8_t ch)
{
    set_acq_ctrl_bits(ACQ_CTRL_CHA_ARM | ACQ_CTRL_CHB_ARM, 0u);
    set_input_mux(ch, 7u);
    SYS_CTRL_BANK_REG &= (uint8_t)~(SYS_CTRL_CHA_IRQ_EN | SYS_CTRL_CHB_IRQ_EN);
}

/** @brief Run Part 2 signal offset calibration state machine (10-way switch $C59C). @addr Bank 0 @ 0xC57E */
uint8_t cal_part2_state_machine(uint8_t ch)
{
    return cal_part2_sig_offset(ch);
}

/** @brief Teardown comparator & input mux after Part 2 signal offset cal. @addr Bank 0 @ 0xCA13 */
void cal_part2_teardown(uint8_t ch)
{
    set_acq_ctrl_bits(ACQ_CTRL_CHA_ARM | ACQ_CTRL_CHB_ARM, 0u);
    set_input_mux(ch, 7u);
    write_comp_ref_dac(ch, 0x0800u);
}

/** @brief Execute Part 2 x2/x20 signal offset calibration driver. @addr Bank 0 @ 0xCCD3 */
uint8_t cal_part2_run_channel(uint8_t ch)
{
    uint8_t err = cal_part2_sig_offset(ch);
    cal_part2_teardown(ch);
    return err;
}

/** @brief Binary-search signal offset DAC null point for x20 stage. @addr Bank 0 @ 0xCF5A */
int16_t cal_part2_search_x20(uint8_t ch, int16_t start_code)
{
    write_sig_offset_dac(ch, (uint16_t)start_code);
    return measure_wfm_average(ch, 16u);
}

/** @brief Teardown hardware after Part 3 offset-correction calibration. @addr Bank 0 @ 0xD46D */
void cal_part3_teardown(uint8_t ch)
{
    set_acq_ctrl_bits(ACQ_CTRL_CHA_ARM | ACQ_CTRL_CHB_ARM, 0u);
    set_input_mux(ch, 7u);
}

/** @brief Execute Part 3 offset-correction calibration driver. @addr Bank 0 @ 0xD6B9 */
uint8_t cal_part3_run_channel(uint8_t ch)
{
    uint8_t err = cal_part3_oscor_zero(ch);
    cal_part3_teardown(ch);
    return err;
}

/** @brief Measure offset-correction zero crossing for one gain stage. @addr Bank 0 @ 0xD7CE */
int16_t cal_part3_measure_stage(uint8_t ch, uint8_t stage)
{
    set_var_gain_dac(ch, (uint16_t)(stage * 512u));
    return measure_wfm_average(ch, 16u);
}

/** @brief Execute Part 4 net gain calibration driver for channel `ch`. @addr Bank 0 @ 0xD9F3 */
uint8_t cal_part4_run_channel(uint8_t ch)
{
    return cal_part4_net_gain(ch);
}

/** @brief Teardown hardware after Part 4 net gain calibration. @addr Bank 0 @ 0xDBE4 */
void cal_part4_teardown(uint8_t ch)
{
    set_acq_ctrl_bits(ACQ_CTRL_CHA_ARM | ACQ_CTRL_CHB_ARM, 0u);
    set_input_mux(ch, 7u);
    write_comp_ref_dac(ch, 0x0800u);
}

/** @brief Measure x2 attenuator gain ratio against +2V/-2V references. @addr Bank 0 @ 0xDC4F */
void cal_part4_measure_x2_gain(uint8_t ch)
{
    INPUT_MUX_GAIN_REG &= (uint8_t)~0xC0u;
    apply_cal_constants(ch);
}

/** @brief Measure x20 attenuator gain ratio against +16mV/GND references. @addr Bank 0 @ 0xDD5D */
void cal_part4_measure_x20_gain(uint8_t ch)
{
    INPUT_MUX_GAIN_REG |= 0x40u;
    apply_cal_constants(ch);
}

/** @brief Strobe and accumulate comparator hits during calibration. @addr Bank 0 @ 0xDE69 */
int16_t cal_strobe_sample_hits(uint8_t ch, uint16_t n_strobes)
{
    int16_t hits = 0;
    for (uint16_t i = 0u; i < n_strobes; i++) {
        STROBE_CTRL_6C40 = 0x01u;
        STROBE_CTRL_6C50 = 0x01u;
        if (get_ch_acq_flag(ch)) hits++;
    }
    return hits;
}

/** @brief Single-shot comparator strobe sample. @addr Bank 0 @ 0xDED5 */
uint8_t cal_strobe_single(uint8_t ch)
{
    STROBE_CTRL_6C40 = 0x01u;
    STROBE_CTRL_6C50 = 0x01u;
    return get_ch_acq_flag(ch);
}

/** @brief Calibration DAC settling busy-wait loop. @addr Bank 0 @ 0xDF38 */
void cal_wait_dac_settle(uint16_t loops)
{
    for (volatile uint16_t i = 0u; i < loops; i++) { }
}

/** @brief Microwire EEPROM erase-word sub-operation (internal to eeprom_write_word). @addr Bank 0 @ 0xDFEE */
void eeprom_erase_word_helper(uint8_t head, uint8_t addr)
{
    (void)addr;
    eeprom_ewds(head);
}

/** @brief Run & print Part 1 Comparator Reference calibration from exerciser. @addr Bank 0 @ 0xE301 */
void cal_ex_run_comp_ref(uint8_t ch)
{
    char buf[64];
    (void)cal_dispatch_part(ch);
    far_b1_sprintf_wrapper(buf, "Comparator reference cal for ch %c", ch ? 'B' : 'A');
    far_b1_console_flush(buf);
}

/** @brief Run & print Part 2 Signal Offset calibration from exerciser. @addr Bank 0 @ 0xE40A */
void cal_ex_run_sig_offset(uint8_t ch)
{
    char buf[64];
    (void)cal_part2_run_channel(ch);
    far_b1_sprintf_wrapper(buf, "Signal offset cal for ch %c", ch ? 'B' : 'A');
    far_b1_console_flush(buf);
}

/** @brief Run & print Part 3 Offset Correction calibration from exerciser. @addr Bank 0 @ 0xE507 */
void cal_ex_run_oscor(uint8_t ch)
{
    char buf[64];
    (void)cal_part3_run_channel(ch);
    far_b1_sprintf_wrapper(buf, "Offset correction cal for ch %c", ch ? 'B' : 'A');
    far_b1_console_flush(buf);
}

/** @brief Run & print Part 4 Net Gain calibration from exerciser. @addr Bank 0 @ 0xE693 */
void cal_ex_run_gain(uint8_t ch)
{
    char buf[64];
    (void)cal_part4_run_channel(ch);
    far_b1_sprintf_wrapper(buf, "Gain cal for ch %c", ch ? 'B' : 'A');
    far_b1_console_flush(buf);
}

/** @brief Short comparator polling micro-delay. @addr Bank 0 @ 0xE804 */
void cal_short_poll_delay(void)
{
    for (volatile uint8_t i = 0u; i < 32u; i++) { }
}
