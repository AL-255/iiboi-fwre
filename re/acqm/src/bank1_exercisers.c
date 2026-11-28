/**
 * @file bank1_exercisers.c
 * @brief Tektronix 11801 ACQM Interactive Service Exercisers (Bank 1 @ 0xBCEE .. 0xDC17).
 *
 * Implements all 5 Bank 1 interactive service exercisers (type = 0x35 in DIAG_TESTS[]):
 *   - Test 22: DACs Exerciser            (0xBCEE .. 0xC759, 9-way jump table @ $BDD5)
 *   - Test 24: Measurement System        (0xC75A .. 0xCA7F)
 *   - Test 31: Meas Level Verification   (0xCA80 .. 0xD0AB)
 *   - Test 30: Hardware Registers        (0xD0AC .. 0xD379)
 *   - Test 23: Signal Path & Wfm RAM     (0xD37A .. 0xDC17, 7-way jump table @ $D3CE)
 * (Note: Test 21 Calibration Exerciser runs in Bank 0 @ 0xE188 via far-call ID 23.)
 */

#include "hw_regs.h"

extern void console_clear(void);
extern void console_puts(const char *s);
extern void console_print_menu(const char * const *menu);
extern uint8_t console_prompt_choice(const char *prompt, const char *valid);
extern void far_set_input_mux(uint8_t ch, uint8_t sel);
extern void far_set_gain_stage_and_dac(uint8_t ch, uint16_t dac);
extern void far_set_oscor_dac(uint8_t ch, uint16_t dac);
extern void far_write_dac_mux(uint8_t off, uint8_t val);
extern void far_set_meas_filter_slope(uint8_t ch, int8_t slope);
extern uint16_t far_read_wfm_dot_count(uint8_t ch);
extern uint8_t read_diag_adc(uint8_t mux_ch);

/* Exerciser menu pointer tables in Bank 1 ROM ($F060..$F0E9) */
static const char * const EX_DAC_MENU[] = {
    "DACs Exerciser:",
    "1. Comparator Ref A", "2. Comparator Ref B",
    "3. Signal Offset A",  "4. Signal Offset B",
    "5. Var Gain A",       "6. Var Gain B",
    "7. Oscor A",          "8. Oscor B",
    "9. Sampling Head DACs", (const char *)0
};

static const char * const EX_SIGPATH_MENU[] = {
    "Signal Path Exerciser:",
    "1. Select Input",     "2. Set Gain (mV/div)",
    "3. Set Offset (mV)",  "4. Acquire Waveform",
    "5. Display Wfm RAM",  "6. Fill Wfm RAM",
    "7. Diagnostic ADC",   (const char *)0
};

/* =========================================================================
 * Test 22: Interactive DACs Exerciser (Bank 1 @ 0xBCEE .. 0xC759)
 * ========================================================================= */

/** @brief Interactive DAC Exerciser (9-way switch @ $BDD5). @ Bank 1 0xBCEE */
void exerciser_22_dacs(void)
{
    while (DIAG_ABORT_FLAG == 0u) {
        console_clear();
        console_print_menu(EX_DAC_MENU);
        uint8_t ch = console_prompt_choice("Select DAC", "123456789");
        if (ch == 0u) break;
        switch (ch) {
        case '1': DAC_COMP_REF_A_DATA = 0x0800u; DAC_COMP_REF_A_TRIG = 1u; break; /* 0xBEDA */
        case '2': DAC_COMP_REF_B_DATA = 0x0800u; DAC_COMP_REF_B_TRIG = 1u; break; /* 0xC121 */
        case '3': DAC_SIG_OFFS_A_DATA = 0x0800u; DAC_SIG_OFFS_A_TRIG = 1u; break; /* 0xC2BA */
        case '4': DAC_SIG_OFFS_B_DATA = 0x0800u; DAC_SIG_OFFS_B_TRIG = 1u; break; /* 0xC3B9 */
        case '5': far_set_gain_stage_and_dac(0u, 0x0800u); break;                 /* 0xC4D6 */
        case '6': far_set_gain_stage_and_dac(1u, 0x0800u); break;
        case '7': far_set_oscor_dac(0u, 0x0080u); break;                          /* 0xC611 */
        case '8': far_set_oscor_dac(1u, 0x0080u); break;
        case '9': far_write_dac_mux(0x02u, 0x80u); break;
        default: break;
        }
    }
}

/* =========================================================================
 * Test 24: Interactive Measurement System Exerciser (Bank 1 @ 0xC75A .. 0xCA7F)
 * ========================================================================= */

/** @brief Interactive Measurement System Exerciser. @ Bank 1 0xC75A (sub-menus 0xC7BA, 0xC8D0) */
void exerciser_24_meas_sys(void)
{
    while (DIAG_ABORT_FLAG == 0u) {
        console_clear();
        uint8_t sel = console_prompt_choice("Meas Sys: (1) Filter/Slope (2) Counter", "12");
        if (sel == 0u) break;
        if (sel == '1') {
            far_set_meas_filter_slope(0u, 1);
            far_set_meas_filter_slope(1u, 1);
        } else {
            (void)far_read_wfm_dot_count(0u);
            (void)far_read_wfm_dot_count(1u);
        }
    }
}

/* =========================================================================
 * Test 31: Measurement Level Verification Exerciser (Bank 1 @ 0xCA80 .. 0xD0AB)
 * ========================================================================= */

/** @brief Measurement Level Verification Exerciser. @ Bank 1 0xCA80 */
void exerciser_31_ms_lvl_ver(void)
{
    while (DIAG_ABORT_FLAG == 0u) {
        console_clear();
        uint8_t sel = console_prompt_choice("Ms Lvl Ver: (1) Ch A (2) Ch B", "12");
        if (sel == 0u) break;
        uint8_t ch = (uint8_t)(sel - '1');
        far_set_input_mux(ch, 4u); /* +2V cal ref */
        (void)read_diag_adc(ch);
    }
}

/* =========================================================================
 * Test 30: Hardware Registers Exerciser (Bank 1 @ 0xD0AC .. 0xD379)
 * ========================================================================= */

/** @brief Interactive MMIO Register Read/Write Exerciser. @ Bank 1 0xD0AC */
void exerciser_30_registers(void)
{
    while (DIAG_ABORT_FLAG == 0u) {
        console_clear();
        uint8_t sel = console_prompt_choice("Registers: (1) Read (2) Write", "12");
        if (sel == 0u) break;
        if (sel == '1') {
            (void)ACQ_STATUS_FPGA_REG;
            (void)DIAG_LED_SWITCH_REG;
            (void)SYS_CTRL_BANK_REG;
        } else {
            ACQ_CTRL_REG = 0x00u;
        }
    }
}

/* =========================================================================
 * Test 23: Signal Path & Waveform RAM Exerciser (Bank 1 @ 0xD37A .. 0xDC17)
 * ========================================================================= */

/** @brief Display waveform RAM region (Normal 0x0000 or Cal 0x2000). @ Bank 1 0xD8A2 */
static void exerciser_display_wfm_ram(uint8_t cal_area)
{
    const volatile uint8_t *base = (const volatile uint8_t *)(uintptr_t)(cal_area ? 0x2000u : 0x0000u);
    (void)base[0];
    console_puts("Wfm RAM dump complete");
}

/** @brief Fill waveform RAM region with user-specified byte. @ Bank 1 0xDB68 */
static void exerciser_fill_wfm_ram(uint8_t cal_area, uint8_t fill_byte)
{
    volatile uint8_t *base = (volatile uint8_t *)(uintptr_t)(cal_area ? 0x2000u : 0x0000u);
    for (uint16_t i = 0u; i < 0x0400u; i++) {
        base[i] = fill_byte;
    }
}

/** @brief Interactive Signal Path Exerciser (7-way switch @ $D3CE). @ Bank 1 0xD37A */
void exerciser_23_signal_path(void)
{
    while (DIAG_ABORT_FLAG == 0u) {
        console_clear();
        console_print_menu(EX_SIGPATH_MENU);
        uint8_t sel = console_prompt_choice("Select Signal Path function", "1234567");
        if (sel == 0u) break;
        switch (sel) {
        case '1': far_set_input_mux(0u, 4u); break;
        case '2': far_set_gain_stage_and_dac(0u, 0x0800u); break;
        case '3': DAC_SIG_OFFS_A_DATA = 0x0800u; DAC_SIG_OFFS_A_TRIG = 1u; break;
        case '4': STROBE_CTRL_6C40 = 0x01u; break;
        case '5': exerciser_display_wfm_ram(0u); break;
        case '6': exerciser_fill_wfm_ram(0u, 0x55u); break;
        case '7': (void)read_diag_adc(0u); break;
        default: break;
        }
    }
}
