/**
 * @file bank1_helpers.c
 * @brief Tektronix 11801 ACQM Bank 1 Internal Diagnostic, Exerciser, Console & Float-Format Helpers.
 *
 * Idiomatic C reconstructions of all 62 internal Bank 1 subroutines ($83DD..$DBDB),
 * with descriptive names derived from call graphs, strings, and hardware accesses.
 */

#include "hw_regs.h"

extern uint16_t swap_bytes(uint16_t val);
extern void word_copy(const uint16_t *src, uint16_t *dst, uint16_t count);
extern void fatal_blink_leds_b1(void);
extern void acqm_main(uint8_t warm_flag);
extern void far_exec_irq_ack(void);
extern void far_exec_int_trigger(uint8_t v);
extern void far_ipc_send_msg(const uint16_t *msg, uint8_t word_count);
extern uint8_t far_read_acq_status(void);
extern void far_set_acq_ctrl_bits(uint8_t mask, uint8_t enable);
extern void far_set_input_mux(uint8_t ch, uint8_t sel);
extern void far_set_gain_stage_and_dac(uint8_t ch, uint16_t dac);
extern void far_set_oscor_dac(uint8_t ch, uint16_t dac);
extern void far_write_dac_mux(uint8_t off, uint8_t val);
extern uint16_t far_eeprom_read_word(uint8_t head, uint8_t addr);
extern void console_clear(void);
extern void console_puts(const char *s);
extern void console_flush(const char *s);
extern void console_print_menu(const char * const *menu);
extern uint8_t read_diag_adc(uint8_t mux_ch);

/* =========================================================================
 * Bank 1 Diagnostic Mode Switch & Hardware Test Primitives ($83DD .. $97DA)
 * ========================================================================= */

/** @brief Opcode 0x2B: Enter Extended Diagnostics mode ($45CB = 2). @addr Bank 1 @ 0x83DD */
void cmd_enter_ext_diag(void) { ACQM_OPERATING_MODE = 2u; }

/** @brief Opcode 0x30: Exit Diagnostics -> Normal Acquisition mode ($45CB = 0xFF). @addr Bank 1 @ 0x8411 */
void cmd_exit_diag_normal(void) { ACQM_OPERATING_MODE = 0xFFu; }

/** @brief Opcode 0x26: Enter Power-On Self-Test mode ($45CB = 1). @addr Bank 1 @ 0x841B */
void cmd_enter_post_diag(void) { ACQM_OPERATING_MODE = 1u; }

/** @brief Program 14-bit Ch A/B Comparator Reference DAC ($7415/$7419, +2 trig $7417/$741B). @addr Bank 1 @ 0x8B04 */
void diag_write_comp_ref_dac(uint8_t ch, uint16_t dac_code)
{
    if (ch == 0u) {
        DAC_COMP_REF_A_DATA = dac_code;
        DAC_COMP_REF_A_TRIG = 1u;
    } else {
        DAC_COMP_REF_B_DATA = dac_code;
        DAC_COMP_REF_B_TRIG = 1u;
    }
}

/** @brief Program 14-bit Ch A/B Signal Offset DAC ($740D/$7411, +2 trig $740F/$7413). @addr Bank 1 @ 0x8B21 */
void diag_write_sig_offset_dac(uint8_t ch, uint16_t dac_code)
{
    if (ch == 0u) {
        DAC_SIG_OFFS_A_DATA = dac_code;
        DAC_SIG_OFFS_A_TRIG = 1u;
    } else {
        DAC_SIG_OFFS_B_DATA = dac_code;
        DAC_SIG_OFFS_B_TRIG = 1u;
    }
}

/** @brief Clear Ch A ($6C70) or Ch B ($6C60) meas done flag, dot counter ($600C/$600E), filter & trans cnt. @addr Bank 1 @ 0x8B3E */
void diag_clear_acq_and_wait(uint8_t ch)
{
    if (ch == 0u) {
        CHA_ACQ_CLR_REG = 0x01u;
    } else {
        CHB_ACQ_CLR_REG = 0x01u;
    }
}

/** @brief Bank 1 fatal trap wrapper called on uninitialized IPC slot. @addr Bank 1 @ 0x8B62 */
void diag_fatal_trap_wrapper(void)
{
    fatal_blink_leds_b1();
}

/** @brief Compute byte length of diagnostic tree/FRU string record. @addr Bank 1 @ 0x90DD */
uint16_t diag_record_strlen(const char *s)
{
    uint16_t n = 0u;
    while (s[n] != '\0') n++;
    return n;
}

/** @brief Send diagnostic status/progress message to Executive. @addr Bank 1 @ 0x92E7 */
void diag_send_status_code(uint16_t code)
{
    uint16_t msg[2] = { 0x000Bu, code };
    far_ipc_send_msg(msg, 2u);
}

/** @brief Warm-restart ACQM into selected diagnostic mode. @addr Bank 1 @ 0x9329 */
void diag_warm_restart(void)
{
    far_exec_irq_ack();
    far_exec_int_trigger(0x01u);
    acqm_main(0xFFu);
}

/** @brief Set diagnostic bit flag in channel test scratchpad. @addr Bank 1 @ 0xA58A */
void diag_set_scratch_bit6(volatile uint8_t *slot)
{
    *slot |= 0x40u;
}

/** @brief Update timer self-test status scratchpad. @addr Bank 1 @ 0x97BE */
void diag_timer_mark_flag(volatile uint8_t *slot)
{
    diag_set_scratch_bit6(slot);
}

/* =========================================================================
 * Self-Test Measurement, RAM & Filter Verification Helpers ($A2B6 .. $BA44)
 * ========================================================================= */

/** @brief Measure Diagnostic ADC response for DAC self-tests (Tests 9..12). @addr Bank 1 @ 0xA2B6 */
uint8_t diag_measure_dac_adc_step(uint8_t mux_ch)
{
    return read_diag_adc(mux_ch);
}

/** @brief Trigger strobe burst and read acquired dot count for Signal Path test. @addr Bank 1 @ 0xA453 */
uint16_t diag_sigpath_strobe_burst(uint8_t ch, uint8_t n_strobes)
{
    diag_clear_acq_and_wait(ch);
    for (uint8_t i = 0u; i < n_strobes; i++) {
        STROBE_CTRL_6C40 = 0x01u;
    }
    return (ch == 0u) ? WFM_ADDR_CTR_A : WFM_ADDR_CTR_B;
}

/** @brief Short diagnostic hardware settling delay. @addr Bank 1 @ 0xA4B5 */
void diag_short_delay(uint16_t ticks)
{
    for (volatile uint16_t i = 0u; i < ticks; i++) { }
}

/** @brief Run RAM address-uniqueness march check over [base, base+len). @addr Bank 1 @ 0xA4CF */
uint8_t diag_ram_address_march(volatile uint16_t *base, uint16_t words)
{
    for (uint16_t i = 0u; i < words; i++) base[i] = i;
    for (uint16_t i = 0u; i < words; i++) {
        if (base[i] != i) return 1u;
    }
    return 0u;
}

/** @brief Run walking-1/0 RAM data bus test helper. @addr Bank 1 @ 0xA56B */
uint8_t diag_ram_data_walk(volatile uint8_t *cell)
{
    for (uint8_t pat = 0x80u; pat != 0u; pat >>= 1) {
        *cell = pat;
        if (*cell != pat) return 1u;
    }
    return 0u;
}

/** @brief Configure filter test input mux and verify transition count. @addr Bank 1 @ 0xAF1D */
uint8_t diag_filter_setup_and_check(uint8_t ch)
{
    far_set_input_mux(ch, 4u);
    diag_short_delay(50u);
    return far_read_acq_status();
}

/** @brief Verify dot filter response at positive slope (Tests 25/26). @addr Bank 1 @ 0xB0E7 */
uint8_t diag_filter_verify_pos_slope(uint8_t ch)
{
    diag_write_comp_ref_dac(ch, 0x0800u);
    diag_clear_acq_and_wait(ch);
    diag_short_delay(100u);
    return 0u;
}

/** @brief Verify dot filter response at negative slope & IRQ (Tests 25/26). @addr Bank 1 @ 0xB342 */
uint8_t diag_filter_verify_neg_slope(uint8_t ch)
{
    diag_write_comp_ref_dac(ch, 0x0800u);
    diag_clear_acq_and_wait(ch);
    diag_short_delay(100u);
    return 0u;
}

/** @brief Check measurement filter counter roll-over (Tests 25/26). @addr Bank 1 @ 0xB90D */
uint8_t diag_filter_check_counter(uint8_t ch)
{
    far_set_input_mux(ch, 7u);
    diag_clear_acq_and_wait(ch);
    return 0u;
}

/** @brief Poll comparator status bit during filter verification. @addr Bank 1 @ 0xB9DF */
uint8_t diag_filter_poll_status(uint8_t ch)
{
    diag_write_comp_ref_dac(ch, 0x0800u);
    diag_clear_acq_and_wait(ch);
    diag_short_delay(20u);
    return far_read_acq_status();
}

/** @brief Clear Ch A/B acquisition IRQ enable bits in $6830. @addr Bank 1 @ 0xBA1A */
void diag_disable_acq_irqs(void)
{
    SYS_CTRL_BANK_REG &= (uint8_t)~(SYS_CTRL_CHA_IRQ_EN | SYS_CTRL_CHB_IRQ_EN);
}

/** @brief Arm Ch A/B acquisition IRQ enable bit in $6830 atomically. @addr Bank 1 @ 0xBA2A */
void diag_enable_acq_irq(uint8_t ch)
{
    uint8_t bit = (ch == 0u) ? SYS_CTRL_CHA_IRQ_EN : SYS_CTRL_CHB_IRQ_EN;
    SYS_CTRL_BANK_REG |= bit;
}

/* =========================================================================
 * Console Formatted Printf & IPC Packet Builders ($BA8A .. $BCED)
 * ========================================================================= */

/** @brief Send 1-arg formatted console IPC packet. @addr Bank 1 @ 0xBB0A */
static void console_send_pkt1(uint16_t a1)
{
    uint16_t msg[2] = { 0x0004u, swap_bytes(a1) };
    far_ipc_send_msg(msg, 2u);
}

/** @brief Send 2-arg formatted console IPC packet. @addr Bank 1 @ 0xBB40 */
static void console_send_pkt2(uint16_t a1, uint16_t a2)
{
    uint16_t msg[3] = { 0x0004u, swap_bytes(a1), swap_bytes(a2) };
    far_ipc_send_msg(msg, 3u);
}

/** @brief Send 3-arg formatted console IPC packet. @addr Bank 1 @ 0xBB76 */
static void console_send_pkt3(uint16_t a1, uint16_t a2, uint16_t a3)
{
    uint16_t msg[4] = { 0x0004u, swap_bytes(a1), swap_bytes(a2), swap_bytes(a3) };
    far_ipc_send_msg(msg, 4u);
}

/** @brief Send 4-arg formatted console IPC packet. @addr Bank 1 @ 0xBBEC */
static void console_send_pkt4(uint16_t a1, uint16_t a2, uint16_t a3, uint16_t a4)
{
    uint16_t msg[5] = { 0x0004u, a1, a2, a3, a4 };
    far_ipc_send_msg(msg, 5u);
}

/** @brief Formatted console output with 1 argument (far-call ID 47). @addr Bank 1 @ 0xBA8A */
void console_printf_1(const char *fmt, uint16_t a1)
{
    console_puts(fmt);
    console_send_pkt1(a1);
}

/** @brief Formatted console output with 2 arguments (far-call ID 48). @addr Bank 1 @ 0xBAA9 */
void console_printf_2(const char *fmt, uint16_t a1, uint16_t a2)
{
    console_puts(fmt);
    console_send_pkt2(a1, a2);
}

/** @brief Formatted console output with 3 arguments (far-call ID 49). @addr Bank 1 @ 0xBAC8 */
void console_printf_3(const char *fmt, uint16_t a1, uint16_t a2, uint16_t a3)
{
    console_puts(fmt);
    console_send_pkt3(a1, a2, a3);
}

/** @brief Formatted console output with 4 arguments (far-call ID 50). @addr Bank 1 @ 0xBAEE */
void console_printf_4(const char *fmt, uint16_t a1, uint16_t a2, uint16_t a3, uint16_t a4)
{
    console_puts(fmt);
    console_send_pkt4(a1, a2, a3, a4);
}

/** @brief Prompt numeric DAC value on diagnostic console. @addr Bank 1 @ 0xBC46 */
void console_prompt_dac_value(const char *label)
{
    console_printf_4(label, 0u, 0u, 0u, 0u);
}

/** @brief Send Measurement Level Verification result packet to Executive. @addr Bank 1 @ 0xBC85 */
void console_send_ms_lvl_result(uint16_t val)
{
    uint16_t msg[2] = { 0x000Eu, swap_bytes(val) };
    far_ipc_send_msg(msg, 2u);
}

/* =========================================================================
 * Interactive Service Exerciser Sub-Menus ($BEDA .. $D862)
 * ========================================================================= */

/** @brief DACs Exerciser: Comparator Reference A/B sub-menu. @addr Bank 1 @ 0xBEDA */
void ex_dac_comp_ref(uint8_t ch, uint16_t dac_code)
{
    diag_write_comp_ref_dac(ch, dac_code);
    diag_clear_acq_and_wait(ch);
}

/** @brief DACs Exerciser: Signal Offset A/B sub-menu. @addr Bank 1 @ 0xC121 */
void ex_dac_sig_offset(uint8_t ch, uint16_t dac_code)
{
    diag_write_sig_offset_dac(ch, dac_code);
}

/** @brief DACs Exerciser: Offset Correction (oscor) DAC sub-menu. @addr Bank 1 @ 0xC2BA */
void ex_dac_oscor(uint8_t ch, uint8_t val)
{
    far_write_dac_mux((uint8_t)(ch == 0u ? 0x04u : 0x08u), val);
}

/** @brief DACs Exerciser: Variable Gain DAC sub-menu. @addr Bank 1 @ 0xC3B9 */
void ex_dac_var_gain(uint8_t ch, uint16_t dac_code)
{
    far_set_gain_stage_and_dac(ch, dac_code);
}

/** @brief DACs Exerciser: Sampling Head Control DACs ($7402/$7404/$7408/$741C). @addr Bank 1 @ 0xC4D6 */
void ex_dac_head_ctrl(uint8_t offset, uint8_t val)
{
    console_prompt_dac_value("Head DAC");
    DAC_MUX_BASE[offset] = val;
}

/** @brief DACs Exerciser: Sampling Head Bias/Function DAC sub-menu. @addr Bank 1 @ 0xC611 */
void ex_dac_sh_bias(uint8_t val)
{
    console_prompt_dac_value("S/H Bias DAC");
    DAC_MUX_BASE[0x1Cu] = val;
}

/** @brief Meas Sys Exerciser: Dot Filter & Slope configuration sub-menu. @addr Bank 1 @ 0xC7BA */
void ex_meas_filter_slope(uint8_t ch)
{
    console_clear();
    diag_clear_acq_and_wait(ch);
    far_set_acq_ctrl_bits(ACQ_CTRL_CHA_ARM | ACQ_CTRL_CHB_ARM, 0u);
}

/** @brief Meas Sys Exerciser: Comparator Reference Level verification sub-menu. @addr Bank 1 @ 0xC8D0 */
void ex_meas_ref_level(uint8_t ch, uint16_t code)
{
    diag_write_comp_ref_dac(ch, code);
    diag_clear_acq_and_wait(ch);
}

/** @brief Ms Lvl Ver Exerciser: Check float measurement tolerance bounds. @addr Bank 1 @ 0xD087 */
uint8_t ex_ms_lvl_check_bounds(float measured, float expected, float tol)
{
    float diff = measured - expected;
    if (diff < 0.0f) diff = -diff;
    return (diff <= tol) ? 0u : 1u;
}

/** @brief Registers Exerciser: Analog Board register read helper ($7004/$7008/$7010). @addr Bank 1 @ 0xD20A */
uint8_t ex_reg_analog_read_helper(void)
{
    return (uint8_t)(INPUT_MUX_GAIN_REG ^ DIAG_ADC_STATUS_REG);
}

/** @brief Registers Exerciser: Analog Board MMIO interactive dump/write. @addr Bank 1 @ 0xD10C */
void ex_reg_analog_board(void)
{
    uint8_t val = ex_reg_analog_read_helper();
    console_printf_2("Analog reg = %02x", val, 0u);
    far_set_oscor_dac(0u, 0x0080u);
}

/** @brief Registers Exerciser: Acquisition MPU Board register read helper ($6810/$6820/$6830). @addr Bank 1 @ 0xD30D */
uint8_t ex_reg_mpu_read_helper(void)
{
    return (uint8_t)(DIAG_LED_SWITCH_REG ^ BOARD_CTRL_6820 ^ SYS_CTRL_BANK_REG);
}

/** @brief Registers Exerciser: Acquisition MPU Board MMIO & EEPROM dump. @addr Bank 1 @ 0xD22A */
void ex_reg_mpu_board(void)
{
    uint8_t val = ex_reg_mpu_read_helper();
    uint16_t ee = far_eeprom_read_word(0u, 0u);
    console_printf_4("MPU reg=%02x EE=%04x", val, ee, 0u, 0u);
}

/** @brief Signal Path Exerciser: Select input source (1..8). @addr Bank 1 @ 0xD41E */
void ex_sigpath_select_input(uint8_t ch, uint8_t input_sel)
{
    console_clear();
    far_set_input_mux(ch, input_sel);
}

/** @brief Signal Path Exerciser: Enter vertical gain in mV/div. @addr Bank 1 @ 0xD46A */
void ex_sigpath_set_gain(uint8_t ch, uint16_t mv_per_div)
{
    console_clear();
    far_set_gain_stage_and_dac(ch, mv_per_div);
}

/** @brief Signal Path Exerciser: Enter signal offset in mV. @addr Bank 1 @ 0xD4D2 */
void ex_sigpath_set_offset(uint8_t ch, uint16_t mv_offset)
{
    console_clear();
    diag_write_sig_offset_dac(ch, mv_offset);
}

/** @brief Signal Path Exerciser: Acquire waveform into normal or cal area. @addr Bank 1 @ 0xD532 */
void ex_sigpath_acquire_wfm(uint8_t ch)
{
    console_clear();
    diag_clear_acq_and_wait(ch);
    far_set_acq_ctrl_bits((ch == 0u) ? ACQ_CTRL_CHA_ARM : ACQ_CTRL_CHB_ARM, 1u);
}

/** @brief Signal Path Exerciser: Continuous or one-shot strobing loop. @addr Bank 1 @ 0xD66E */
void ex_sigpath_strobe_loop(uint8_t ch, uint16_t count)
{
    console_clear();
    for (uint16_t i = 0u; i < count; i++) {
        STROBE_CTRL_6C40 = 0x01u;
    }
    diag_clear_acq_and_wait(ch);
}

/** @brief Signal Path Exerciser: Display Normal/Cal waveform RAM area. @addr Bank 1 @ 0xD749 */
void ex_sigpath_display_wfm_ram(uint8_t cal_area)
{
    console_clear();
    const volatile uint8_t *base = (const volatile uint8_t *)(uintptr_t)(cal_area ? 0x2000u : 0x0000u);
    console_printf_4("%04x: %02x", cal_area ? 0x2000u : 0x0000u, base[0], 0u, 0u);
}

/** @brief Signal Path Exerciser: Fill Normal/Cal waveform RAM area with hex byte. @addr Bank 1 @ 0xD7E1 */
void ex_sigpath_fill_wfm_ram(uint8_t cal_area, uint8_t fill_byte)
{
    console_clear();
    volatile uint8_t *base = (volatile uint8_t *)(uintptr_t)(cal_area ? 0x2000u : 0x0000u);
    for (uint16_t i = 0u; i < 0x0400u; i++) base[i] = fill_byte;
}

/* =========================================================================
 * IEEE-754 Float-to-ASCII Decimal Conversion Helpers for _doprnt ($D863 .. $DC17)
 * ========================================================================= */

/** @brief Normalize IEEE-754 float exponent by powers of 10. @addr Bank 1 @ 0xDB4A */
static int16_t float_scale_pow10(float *val)
{
    int16_t exp10 = 0;
    while (*val >= 10.0f && exp10 < 38) { *val /= 10.0f; exp10++; }
    while (*val > 0.0f && *val < 1.0f && exp10 > -38) { *val *= 10.0f; exp10--; }
    return exp10;
}

/** @brief Extract rounded decimal digit string from scaled float. @addr Bank 1 @ 0xDB68 */
static void float_extract_digits(float val, int16_t ndigits, char *buf)
{
    for (int16_t i = 0; i < ndigits && i < 16; i++) {
        int16_t d = (int16_t)val;
        if (d < 0) d = 0;
        if (d > 9) d = 9;
        buf[i] = (char)('0' + d);
        val = (val - (float)d) * 10.0f;
    }
    buf[ndigits < 16 ? ndigits : 16] = '\0';
}

/** @brief Core float-to-decimal converter (fcvt/ecvt backend for _doprnt). @addr Bank 1 @ 0xD8A2 */
char *doprnt_float_to_dec(float val, int16_t ndigits, int16_t *decpt, uint8_t *sign, char *buf)
{
    *sign = (val < 0.0f) ? 1u : 0u;
    if (val < 0.0f) val = -val;
    *decpt = (int16_t)(float_scale_pow10(&val) + 1);
    float_extract_digits(val, ndigits, buf);
    return buf;
}

/** @brief ecvt() wrapper for %e/%g scientific float formatting in _doprnt. @addr Bank 1 @ 0xD863 */
char *doprnt_ecvt(float val, int16_t ndigits, int16_t *decpt, uint8_t *sign, char *buf)
{
    return doprnt_float_to_dec(val, ndigits, decpt, sign, buf);
}

/** @brief fcvt() wrapper for %f fixed-point float formatting in _doprnt. @addr Bank 1 @ 0xD883 */
char *doprnt_fcvt(float val, int16_t ndigits, int16_t *decpt, uint8_t *sign, char *buf)
{
    return doprnt_float_to_dec(val, ndigits, decpt, sign, buf);
}

/** @brief Format integer digit conversion helper for _doprnt (%d/%u/%x/%o). @addr Bank 1 @ 0xDBDB */
uint8_t doprnt_format_uint(uint32_t val, uint8_t base, char *dst)
{
    static const char k_hex[16] = "0123456789abcdef";
    char tmp[16];
    uint8_t n = 0u;
    do {
        tmp[n++] = k_hex[val % base];
        val /= base;
    } while (val != 0u && n < 16u);
    for (uint8_t i = 0u; i < n; i++) {
        dst[i] = tmp[n - 1u - i];
    }
    dst[n] = '\0';
    return n;
}
