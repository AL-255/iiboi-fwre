/**
 * @file bank0_calibration.c
 * @brief Tektronix 11801 ACQM 4-Part Internal Calibration Engine & Exerciser (Bank 0).
 *
 * Covers Bank 0 addresses:
 *   - 0xBD2A .. 0xDF51: 4-part internal calibration engine
 *       Part 1: Comparator Reference Cal (intcpt[POS/NEG], slope[POS/NEG])
 *       Part 2: Signal Offset Cal (x2_intcpt/slope, x20_intcpt/slope)
 *       Part 3: Offset Correction Cal (x2_oscor_zero[6], x20_oscor_zero[6])
 *       Part 4: Net Gain Cal (x2_net_gain[4], x20_net_gain[4])
 *   - 0xE188 .. 0xE820: Interactive Calibration exerciser menu & formatted printout
 */

#include "hw_regs.h"

extern uint16_t swap_bytes(uint16_t val);
extern void set_input_mux(uint8_t ch, uint8_t input_sel);
extern void set_acq_ctrl_bits(uint8_t mask, uint8_t enable);
extern void set_var_gain_dac(uint8_t ch, uint16_t dac_code);
extern void write_sig_offset_dac(uint8_t ch, uint16_t dac_code);
extern void write_comp_ref_dac(uint8_t ch, uint16_t dac_code);
extern uint8_t read_acq_status(void);
extern uint8_t get_ch_acq_flag(uint8_t ch);
extern void set_led_pattern(uint8_t pat);
extern void clear_channel_error(uint8_t ch, uint16_t err_mask);
extern void set_channel_error(uint8_t ch, uint16_t err_code);
extern void apply_cal_constants(uint8_t ch);
extern void acq_reset_channels(void);

/* Bank 1 console/sprintf far-call wrappers (Bank 0 @ 0x865D..0x87BD) */
extern void far_b1_console_clear(void);
extern void far_b1_console_flush(const char *s);
extern uint8_t far_b1_console_prompt_choice(const char *prompt, const char *valid);
extern void far_b1_console_print_menu(const char * const *menu);
extern void far_b1_sprintf_wrapper(char *buf, const char *fmt, ...);

/* Calibration state arrays in Private SRAM */
static acqm_cal_channel_t g_cal_ch[2];

/* Calibration menu string pointer table in Bank 0 ROM ($F40F..$F41E) */
static const char * const CAL_MENU_STRINGS[] = {
    "Calibration:",
    "1. Comparator reference",
    "2. Signal offset",
    "3. Offset correction",
    "4. Gain",
    "5. All parts for both channels",
    " ",
    (const char *)0
};

/* =========================================================================
 * Low-Level Calibration Measurement & Binary-Search Helpers
 * (Bank 0: 0xBD91, 0xBE40, 0xBF0F, 0xBF3A, 0xBF67, 0xDE69..0xDF51, 0xE804)
 * ========================================================================= */

/** @brief Short calibration settling delay. @ Bank 0 0xDF38 */
static void cal_settle_delay(uint16_t ticks)
{
    for (volatile uint16_t i = 0; i < ticks; i++) {
        /* busy wait for DAC / analog switch settling */
    }
}

/** @brief Micro-delay helper for comparator polling. @ Bank 0 0xE804 */
static void cal_poll_delay(void)
{
    for (volatile uint8_t i = 0; i < 32u; i++) {
        /* short delay */
    }
}

/**
 * @brief Acquire calibration comparator transition count for channel `ch`
 *        at current DAC settings by pulsing strobe registers ($6C40/$6C50, where
 *        $6C50 resets the Waveform RAM capture pointer; software strobes use $6C20).
 * @addr  Bank 0 @ 0xDE69
 */
static int16_t cal_sample_comparator(uint8_t ch, uint16_t n_strobes)
{
    int16_t hi_count = 0;
    for (uint16_t i = 0; i < n_strobes; i++) {
        STROBE_CTRL_6C40 = 0x01u;
        STROBE_CTRL_6C50 = 0x01u;
        if (get_ch_acq_flag(ch) != 0u) {
            hi_count++;
        }
    }
    return hi_count;
}

/**
 * @brief Fast single-shot comparator strobe check.
 * @addr  Bank 0 @ 0xDED5
 */
static uint8_t cal_strobe_once(uint8_t ch)
{
    STROBE_CTRL_6C40 = 0x01u;
    STROBE_CTRL_6C50 = 0x01u;
    return get_ch_acq_flag(ch);
}

/**
 * @brief Record a calibration error for channel `ch` and clear/update flags.
 * @addr  Bank 0 @ 0xBD91, 0xBF0F
 */
static void cal_record_error(uint8_t ch, uint16_t err_id)
{
    if (err_id == 0u) {
        clear_channel_error(ch, 0xFFFFu);
    } else {
        set_channel_error(ch, err_id);
    }
}

/**
 * @brief Compute linear regression (intercept & slope) from two measured
 *        calibration endpoints (x0, y0) and (x1, y1).
 * @addr  Bank 0 @ 0xBE40, 0xBF3A, 0xBF67
 */
static void cal_fit_line(int16_t x0, int16_t y0, int16_t x1, int16_t y1,
                         int16_t *out_intcpt, float *out_slope)
{
    if (x1 == x0) {
        *out_slope = 1.0f;
        *out_intcpt = y0;
        return;
    }
    float slope = (float)(y1 - y0) / (float)(x1 - x0);
    *out_slope = slope;
    *out_intcpt = (int16_t)((float)y0 - slope * (float)x0);
}

/* =========================================================================
 * Part 1: Comparator Reference Calibration (Bank 0 @ 0xBFB7 .. 0xC57D)
 * ========================================================================= */

/**
 * @brief Binary-search comparator threshold DAC code for channel `ch`
 *        at given signal offset and polarity (`pol`: 0=POS, 1=NEG).
 * @addr  Bank 0 @ 0xC3EE (teardown @ 0xC370)
 */
int16_t cal_part1_comp_ref(uint8_t ch, uint8_t pol, int16_t start_code, uint8_t *err_id)
{
    int16_t lo = 0;
    int16_t hi = 4095;
    int16_t mid = start_code;

    set_input_mux(ch, 7u); /* Route Ground (input 7) to channel */
    write_sig_offset_dac(ch, (uint16_t)start_code);
    cal_settle_delay(200u);

    for (uint8_t iter = 0; iter < 12u; iter++) {
        mid = (int16_t)((lo + hi) >> 1);
        write_comp_ref_dac(ch, (uint16_t)mid);
        cal_poll_delay();
        int16_t cnt = cal_sample_comparator(ch, 16u);
        uint8_t high = (cnt >= 8) ? 1u : 0u;
        if (pol != 0u) high ^= 1u;
        if (high) {
            hi = mid;
        } else {
            lo = mid;
        }
    }

    (void)read_acq_status();
    set_acq_ctrl_bits(ACQ_CTRL_CHA_ARM | ACQ_CTRL_CHB_ARM, 0u);
    *err_id = (mid <= 2 || mid >= 4093) ? 1u : 0u;
    return mid;
}

/**
 * @brief Run Part 1 (Comparator Reference Cal) for channel `ch`, measuring
 *        POS and NEG slope/intercept via 6-state switch ($BFD7 jump table).
 * @addr  Bank 0 @ 0xBFB7 (far-call ID 25)
 */
uint8_t cal_dispatch_part(uint8_t ch)
{
    uint8_t err = 0u;
    int16_t pos_lo = cal_part1_comp_ref(ch, 0u, 1024, &err);
    int16_t pos_hi = cal_part1_comp_ref(ch, 0u, 3072, &err);
    int16_t neg_lo = cal_part1_comp_ref(ch, 1u, 1024, &err);
    int16_t neg_hi = cal_part1_comp_ref(ch, 1u, 3072, &err);

    cal_fit_line(1024, pos_lo, 3072, pos_hi,
                 &g_cal_ch[ch].comp_intcpt[0], &g_cal_ch[ch].comp_slope[0]);
    cal_fit_line(1024, neg_lo, 3072, neg_hi,
                 &g_cal_ch[ch].comp_intcpt[1], &g_cal_ch[ch].comp_slope[1]);

    cal_record_error(ch, err);
    return err;
}

/* =========================================================================
 * Part 2: Signal Offset Calibration (Bank 0 @ 0xC57E .. 0xD1C6)
 * ========================================================================= */

/**
 * @brief Measure signal offset DAC null point for channel `ch` in x2 or x20
 *        attenuator range using +2V/-2V/+16mV/GND references.
 * @addr  Bank 0 @ 0xCA71 (dispatcher @ 0xC57E, helper @ 0xCA13, 0xCCD3, 0xCF5A)
 */
uint8_t cal_part2_sig_offset(uint8_t ch)
{
    uint8_t err = 0u;
    /* x2 attenuator range */
    INPUT_MUX_GAIN_REG &= (uint8_t)~0xC0u;
    set_input_mux(ch, 7u); /* Ground */
    cal_settle_delay(200u);

    int16_t x2_lo = cal_part1_comp_ref(ch, 0u, 512, &err);
    int16_t x2_hi = cal_part1_comp_ref(ch, 0u, 3584, &err);
    cal_fit_line(512, x2_lo, 3584, x2_hi,
                 &g_cal_ch[ch].x2_sig_intcpt, &g_cal_ch[ch].x2_sig_slope);

    /* x20 attenuator range */
    INPUT_MUX_GAIN_REG |= 0x40u;
    cal_settle_delay(200u);

    int16_t x20_lo = cal_part1_comp_ref(ch, 0u, 512, &err);
    int16_t x20_hi = cal_part1_comp_ref(ch, 0u, 3584, &err);
    cal_fit_line(512, x20_lo, 3584, x20_hi,
                 &g_cal_ch[ch].x20_sig_intcpt, &g_cal_ch[ch].x20_sig_slope);

    set_acq_ctrl_bits(ACQ_CTRL_CHA_ARM | ACQ_CTRL_CHB_ARM, 0u);
    cal_record_error(ch, err);
    return err;
}

/* =========================================================================
 * Part 3: Offset Correction Calibration (Bank 0 @ 0xD1C7 .. 0xD9F2)
 * ========================================================================= */

/**
 * @brief Calibrate the 6 offset-correction (oscor) zero codes for both x2
 *        and x20 ranges on channel `ch` (switch jump table @ $D1F3).
 * @addr  Bank 0 @ 0xD1C7 (helpers @ 0xD46D, 0xD6B9, 0xD7CE)
 */
uint8_t cal_part3_oscor_zero(uint8_t ch)
{
    uint8_t err = 0u;
    set_input_mux(ch, 7u); /* Ground */

    for (uint8_t stage = 0; stage < 6u; stage++) {
        /* x2 range */
        INPUT_MUX_GAIN_REG &= (uint8_t)~0xC0u;
        set_var_gain_dac(ch, (uint16_t)(stage * 512u));
        cal_settle_delay(150u);
        g_cal_ch[ch].x2_oscor_zero[stage] = cal_part1_comp_ref(ch, 0u, 2048, &err);

        /* x20 range */
        INPUT_MUX_GAIN_REG |= 0x40u;
        cal_settle_delay(150u);
        g_cal_ch[ch].x20_oscor_zero[stage] = cal_part1_comp_ref(ch, 0u, 2048, &err);
    }

    set_acq_ctrl_bits(ACQ_CTRL_CHA_ARM | ACQ_CTRL_CHB_ARM, 0u);
    cal_record_error(ch, err);
    return err;
}

/* =========================================================================
 * Part 4: Net Gain Calibration (Bank 0 @ 0xD4C8, 0xD9F3 .. 0xDE68)
 * ========================================================================= */

/**
 * @brief Calibrate net vertical gain across 4 gain stages in x2 (nominal
 *        [1.0, 2.0, 6.667, 10.0]) and x20 (nominal [10.0, 20.0, 66.67, 100.0])
 *        using internal +2V/-2V/+16mV calibration references.
 * @addr  Bank 0 @ 0xD4C8 (top-level @ 0xD9F3, helpers @ 0xDBE4, 0xDC4F, 0xDD5D)
 */
uint8_t cal_part4_net_gain(uint8_t ch)
{
    static const float nom_x2[4]  = { 1.0f, 2.0f, 6.667f, 10.0f };
    static const float nom_x20[4] = { 10.0f, 20.0f, 66.67f, 100.0f };
    uint8_t err = 0u;

    for (uint8_t stg = 0; stg < 4u; stg++) {
        /* Measure +ref vs -ref in x2 range */
        INPUT_MUX_GAIN_REG &= (uint8_t)~0xC0u;
        set_input_mux(ch, 4u); /* +2V cal ref */
        cal_settle_delay(150u);
        int16_t hi = cal_sample_comparator(ch, 32u);
        set_input_mux(ch, 5u); /* -2V cal ref */
        cal_settle_delay(150u);
        int16_t lo = cal_sample_comparator(ch, 32u);
        (void)cal_strobe_once(ch);

        float span = (float)(hi - lo);
        g_cal_ch[ch].x2_net_gain[stg] = (span > 1.0f) ? (nom_x2[stg] * (32.0f / span)) : nom_x2[stg];

        /* Measure +16mV vs GND in x20 range */
        INPUT_MUX_GAIN_REG |= 0x40u;
        set_input_mux(ch, 6u); /* +16mV cal ref */
        cal_settle_delay(150u);
        hi = cal_sample_comparator(ch, 32u);
        set_input_mux(ch, 7u); /* GND */
        cal_settle_delay(150u);
        lo = cal_sample_comparator(ch, 32u);
        span = (float)(hi - lo);
        g_cal_ch[ch].x20_net_gain[stg] = (span > 1.0f) ? (nom_x20[stg] * (32.0f / span)) : nom_x20[stg];
    }

    apply_cal_constants(ch);
    cal_record_error(ch, err);
    return err;
}

/**
 * @brief Run all 4 calibration parts sequentially on both Channel A and Channel B.
 * @addr  Bank 0 @ 0xBD2A (far-call ID 26)
 */
uint8_t cal_run_all_channels(void)
{
    uint8_t err = 0u;
    set_led_pattern(LED_DIAG_RUNNING);
    for (uint8_t ch = 0; ch < 2u; ch++) {
        err |= cal_dispatch_part(ch);
        err |= cal_part2_sig_offset(ch);
        err |= cal_part3_oscor_zero(ch);
        err |= cal_part4_net_gain(ch);
        cal_settle_delay(50u);
    }
    set_led_pattern(LED_ALL_OFF);
    return err;
}

/* =========================================================================
 * Interactive Calibration Exerciser Menu (Bank 0 @ 0xE188 .. 0xE820)
 * ========================================================================= */

/** @brief Format and print Part 1 Comparator Reference results. @ Bank 0 0xE2E9, 0xE301 */
static void cal_print_comp_ref(uint8_t ch)
{
    char line[64];
    char ch_c = (ch == 0u) ? 'A' : 'B';
    far_b1_sprintf_wrapper(line, "Comparator reference cal for ch %c", ch_c);
    far_b1_console_flush(line);
    far_b1_sprintf_wrapper(line, "intcpt[POS] = %d  slope[POS] = %.3f",
                           g_cal_ch[ch].comp_intcpt[0], (double)g_cal_ch[ch].comp_slope[0]);
    far_b1_console_flush(line);
    far_b1_sprintf_wrapper(line, "intcpt[NEG] = %d  slope[NEG] = %.3f",
                           g_cal_ch[ch].comp_intcpt[1], (double)g_cal_ch[ch].comp_slope[1]);
    far_b1_console_flush(line);
}

/** @brief Format and print Part 2 Signal Offset results. @ Bank 0 0xE3B0, 0xE40A */
static void cal_print_sig_offset(uint8_t ch)
{
    char line[64];
    char ch_c = (ch == 0u) ? 'A' : 'B';
    far_b1_sprintf_wrapper(line, "Signal offset cal for ch %c", ch_c);
    far_b1_console_flush(line);
    far_b1_sprintf_wrapper(line, "x2_intcpt = %d  x2_slope = %.3f",
                           g_cal_ch[ch].x2_sig_intcpt, (double)g_cal_ch[ch].x2_sig_slope);
    far_b1_console_flush(line);
    far_b1_sprintf_wrapper(line, "x20_intcpt = %d  x20_slope = %.3f",
                           g_cal_ch[ch].x20_sig_intcpt, (double)g_cal_ch[ch].x20_sig_slope);
    far_b1_console_flush(line);
}

/** @brief Format and print Part 3 Offset Correction results. @ Bank 0 0xE4E0, 0xE507 */
static void cal_print_oscor(uint8_t ch)
{
    char line[80];
    char ch_c = (ch == 0u) ? 'A' : 'B';
    far_b1_sprintf_wrapper(line, "Offset correction cal for ch %c", ch_c);
    far_b1_console_flush(line);
    far_b1_sprintf_wrapper(line, "x2_oscor_zero  = %d %d %d %d %d %d",
                           g_cal_ch[ch].x2_oscor_zero[0], g_cal_ch[ch].x2_oscor_zero[1],
                           g_cal_ch[ch].x2_oscor_zero[2], g_cal_ch[ch].x2_oscor_zero[3],
                           g_cal_ch[ch].x2_oscor_zero[4], g_cal_ch[ch].x2_oscor_zero[5]);
    far_b1_console_flush(line);
    far_b1_sprintf_wrapper(line, "x20_oscor_zero = %d %d %d %d %d %d",
                           g_cal_ch[ch].x20_oscor_zero[0], g_cal_ch[ch].x20_oscor_zero[1],
                           g_cal_ch[ch].x20_oscor_zero[2], g_cal_ch[ch].x20_oscor_zero[3],
                           g_cal_ch[ch].x20_oscor_zero[4], g_cal_ch[ch].x20_oscor_zero[5]);
    far_b1_console_flush(line);
}

/** @brief Format and print Part 4 Net Gain results. @ Bank 0 0xE630, 0xE693 */
static void cal_print_gain(uint8_t ch)
{
    char line[80];
    char ch_c = (ch == 0u) ? 'A' : 'B';
    far_b1_sprintf_wrapper(line, "Gain cal for ch %c", ch_c);
    far_b1_console_flush(line);
    far_b1_sprintf_wrapper(line, "x2_net_gain = %.3f %.3f %.3f %.3f",
                           (double)g_cal_ch[ch].x2_net_gain[0], (double)g_cal_ch[ch].x2_net_gain[1],
                           (double)g_cal_ch[ch].x2_net_gain[2], (double)g_cal_ch[ch].x2_net_gain[3]);
    far_b1_console_flush(line);
    far_b1_sprintf_wrapper(line, "x20_net_gain = %.3f %.3f %.3f %.3f",
                           (double)g_cal_ch[ch].x20_net_gain[0], (double)g_cal_ch[ch].x20_net_gain[1],
                           (double)g_cal_ch[ch].x20_net_gain[2], (double)g_cal_ch[ch].x20_net_gain[3]);
    far_b1_console_flush(line);
}

/**
 * @brief Interactive Calibration Exerciser (Test 21, invoked via Bank 1 0x8A68
 *        -> far-call ID 23). Dispatches choices '1'..'5' via 5-entry jump table
 *        at Bank 0 $E1E3..$E1EC.
 * @addr  Bank 0 @ 0xE188
 */
void cal_exerciser_menu(void)
{
    for (;;) {
        far_b1_console_clear();
        far_b1_console_print_menu(CAL_MENU_STRINGS);
        uint8_t sel = far_b1_console_prompt_choice("Select cal. function", "12345");
        if (sel == 0u || DIAG_ABORT_FLAG != 0u) {
            break;
        }
        switch (sel) {
        case '1':
            for (uint8_t ch = 0; ch < 2u; ch++) {
                cal_dispatch_part(ch);
                cal_print_comp_ref(ch);
            }
            break;
        case '2':
            for (uint8_t ch = 0; ch < 2u; ch++) {
                cal_part2_sig_offset(ch);
                cal_print_sig_offset(ch);
            }
            break;
        case '3':
            for (uint8_t ch = 0; ch < 2u; ch++) {
                cal_part3_oscor_zero(ch);
                cal_print_oscor(ch);
            }
            break;
        case '4':
            for (uint8_t ch = 0; ch < 2u; ch++) {
                cal_part4_net_gain(ch);
                cal_print_gain(ch);
            }
            break;
        case '5':
            cal_run_all_channels();
            for (uint8_t ch = 0; ch < 2u; ch++) {
                cal_print_comp_ref(ch);
                cal_print_sig_offset(ch);
                cal_print_oscor(ch);
                cal_print_gain(ch);
            }
            break;
        default:
            break;
        }
    }
    acq_reset_channels();
}
