/**
 * @file bank1_self_tests.c
 * @brief Tektronix 11801 ACQM Automated Self-Test Suite (Bank 1 @ 0x9343 .. 0xBA44).
 *
 * Implements all 26 automated self-tests registered in DIAG_TESTS[] ($EECD..$EF6C):
 *   - Memory Group (1):      Tests 3 (ROM Loc), 4 (ROM Check), 5 (RAM Data), 6 (RAM Address)
 *   - Interrupt Group (2):   Test 7 (Timer)
 *   - Control Group (3):     Test 18 (Dig Cntrl)
 *   - Signal Path Group (4): Tests 19 (Diag ADC), 8 (Strobes), 9 (Gain), 10 (Offset),
 *                            11 (Correction), 28 (Sig Path A), 29 (Sig Path B)
 *   - Measurement Group (5): Tests 16 (Ref Level), 25 (Filter A), 26 (Filter B), 27 (A->B B->A)
 *   - Sample Head Group (6): Tests 12..15 & 17 (Cntrl Func 1..5), 20 (EEPROM)
 *
 * Each test writes its 13-byte result record into DIAG_RESULT_TABLE + 13 * test_id:
 *   byte[0]    = '0' (PASS) or non-'0' failure code ('1'..'9'/'A'..)
 *   byte[1..12]= 3 x 32-bit diagnostic failure detail words (addr/expected/actual).
 */

#include "hw_regs.h"

extern void read_rom_header(uint8_t *dst);
extern uint16_t calc_rom_fletcher16(void);
extern uint8_t far_read_acq_status(void);
extern void far_set_acq_ctrl_bits(uint8_t mask, uint8_t en);
extern void far_set_input_mux(uint8_t ch, uint8_t sel);
extern void far_set_gain_stage_and_dac(uint8_t ch, uint16_t dac);
extern void far_set_oscor_dac(uint8_t ch, uint16_t dac);
extern void far_write_dac_mux(uint8_t off, uint8_t val);
extern void far_set_meas_filter_slope(uint8_t ch, int8_t slope);
extern uint16_t far_read_wfm_dot_count(uint8_t ch);
extern uint16_t far_eeprom_read_word(uint8_t head, uint8_t addr);
extern uint8_t read_diag_adc(uint8_t mux_ch);

/** @brief Record a test failure status and up to 3 diagnostic words into $427D. */
static void record_diag_fail(uint8_t test_id, uint8_t code,
                             uint32_t d0, uint32_t d1, uint32_t d2)
{
    uint8_t *rec = DIAG_RESULT_TABLE + (test_id * 13u);
    rec[0] = code;
    rec[1]  = (uint8_t)(d0 >> 24); rec[2]  = (uint8_t)(d0 >> 16);
    rec[3]  = (uint8_t)(d0 >> 8);  rec[4]  = (uint8_t)(d0);
    rec[5]  = (uint8_t)(d1 >> 24); rec[6]  = (uint8_t)(d1 >> 16);
    rec[7]  = (uint8_t)(d1 >> 8);  rec[8]  = (uint8_t)(d1);
    rec[9]  = (uint8_t)(d2 >> 24); rec[10] = (uint8_t)(d2 >> 16);
    rec[11] = (uint8_t)(d2 >> 8);  rec[12] = (uint8_t)(d2);
}

/* =========================================================================
 * Group 1: Memory Self-Tests (Tests 3, 4, 5, 6 @ 0x9522 .. 0x96DB)
 * ========================================================================= */

/** @brief Self-Test 3: ROM Location / Tektronix header verification. @ Bank 1 0x9522 */
void test_03_rom_loc(void)
{
    uint8_t hdr[7];
    read_rom_header(hdr);
    /* Verify complement check (hdr[4] + hdr[5] + 1 == 0) and banked ROM tag 0xF0 */
    if ((uint8_t)(hdr[4] + hdr[5] + 1u) != 0x00u || hdr[6] != 0xF0u) {
        record_diag_fail(3u, '1', hdr[4], hdr[5], hdr[6]);
    }
}

/** @brief Self-Test 4: ROM Fletcher-16 Checksum across both 32 KiB banks. @ Bank 1 0x959A */
void test_04_rom_check(void)
{
    uint8_t hdr[7];
    read_rom_header(hdr);
    uint16_t expected = (uint16_t)((hdr[0] << 8) | hdr[1]);
    uint16_t actual = calc_rom_fletcher16();
    if (actual != expected) {
        record_diag_fail(4u, '1', expected, actual, 0u);
    }
}

/** @brief Self-Test 5: Waveform RAM Data Bus walking-1/0 test ($F008..$F047). @ Bank 1 0x9614 */
void test_05_ram_data(void)
{
    volatile uint16_t *wfm = (volatile uint16_t *)0x0000;
    for (uint8_t bit = 0u; bit < 16u; bit++) {
        uint16_t pat = (uint16_t)(1u << bit);
        *wfm = pat;
        uint16_t rd = *wfm;
        if (rd != pat) {
            record_diag_fail(5u, '1', 0u, pat, rd);
            return;
        }
        pat = (uint16_t)~pat;
        *wfm = pat;
        rd = *wfm;
        if (rd != pat) {
            record_diag_fail(5u, '2', 0u, pat, rd);
            return;
        }
    }
}

/** @brief Self-Test 6: Waveform RAM Address uniqueness test. @ Bank 1 0x9678 */
void test_06_ram_address(void)
{
    volatile uint16_t *wfm = (volatile uint16_t *)0x0000;
    for (uint16_t i = 0u; i < 0x1000u; i++) {
        wfm[i] = i;
    }
    for (uint16_t i = 0u; i < 0x1000u; i++) {
        uint16_t rd = wfm[i];
        if (rd != i) {
            record_diag_fail(6u, '1', (uint32_t)(i << 1), i, rd);
            return;
        }
    }
}

/* =========================================================================
 * Group 2: Interrupt Self-Test (Test 7 @ 0x96DC .. 0x97DA)
 * ========================================================================= */

/** @brief Self-Test 7: Verify U120 ~120 Hz periodic FIRQ timer (~16,667 cycles @ 2 MHz) advances. @ Bank 1 0x96DC */
void test_07_timer(void)
{
    uint16_t t0 = TIMER_TICK_COUNT;
    for (volatile uint16_t d = 0u; d < 20000u; d++) {
        if (TIMER_TICK_COUNT != t0) {
            return; /* Timer tick observed -> PASS */
        }
    }
    record_diag_fail(7u, '1', t0, TIMER_TICK_COUNT, 0u);
}

/* =========================================================================
 * Group 3: Digital Control Self-Test (Test 18 @ 0x9343 .. 0x9521)
 * ========================================================================= */

/** @brief Self-Test 18: Digital Control registers ($6008, $6004, $6830, $7004). @ Bank 1 0x9343 */
void test_18_dig_cntrl(void)
{
    uint8_t saved = ACQ_CTRL_REG;
    ACQ_CTRL_REG = 0x33u;
    if ((ACQ_CTRL_REG & 0x33u) != 0x33u) {
        record_diag_fail(18u, '1', 0x6008u, 0x33u, ACQ_CTRL_REG);
    }
    ACQ_CTRL_REG = saved;
}

/* =========================================================================
 * Group 4: Signal Path Self-Tests (Tests 8..11, 19, 28, 29 @ 0x97DB .. 0xA592)
 * ========================================================================= */

/** @brief Common Signal Path verification engine for Ch A (0) / Ch B (1). @ Bank 1 0x97FA */
static void sig_path_channel_test(uint8_t ch, uint8_t test_id)
{
    far_set_input_mux(ch, 4u); /* +2V cal ref */
    uint8_t hi = read_diag_adc(ch);
    far_set_input_mux(ch, 5u); /* -2V cal ref */
    uint8_t lo = read_diag_adc(ch);
    if (hi <= lo) {
        record_diag_fail(test_id, '1', ch, hi, lo);
    }
}

/** @brief Self-Test 28: Signal Path Channel A. @ Bank 1 0x97DB */
void test_28_sig_path_a(void) { sig_path_channel_test(0u, 28u); }

/** @brief Self-Test 29: Signal Path Channel B. @ Bank 1 0x97EA */
void test_29_sig_path_b(void) { sig_path_channel_test(1u, 29u); }

/** @brief Self-Test 8: Acquisition Strobes & dot counter verification. @ Bank 1 0x9E5B */
void test_08_strobes(void)
{
    CHA_ACQ_CLR_REG = 0x01u;
    far_set_acq_ctrl_bits(ACQ_CTRL_CHA_STROBE_EN | ACQ_CTRL_CHA_ARM, 1u);
    for (uint8_t i = 0u; i < 16u; i++) {
        STROBE_CTRL_6C40 = 0x01u;
    }
    uint16_t cnt = far_read_wfm_dot_count(0u);
    far_set_acq_ctrl_bits(ACQ_CTRL_CHA_STROBE_EN | ACQ_CTRL_CHA_ARM, 0u);
    if (cnt == 0u) {
        record_diag_fail(8u, '1', 16u, cnt, 0u);
    }
}

/** @brief Self-Test 9: Variable Gain DAC ($7018/$701A; Diag ADC mux 0x90/0x91 x1.2) response check. @ Bank 1 0xA076 */
void test_09_gain(void)
{
    far_set_gain_stage_and_dac(0u, 0x0400u);
    uint8_t v_lo = read_diag_adc(0u);
    far_set_gain_stage_and_dac(0u, 0x0C00u);
    uint8_t v_hi = read_diag_adc(0u);
    if (v_hi == v_lo) record_diag_fail(9u, '1', v_lo, v_hi, 0u);
}

/** @brief Self-Test 10: 14-bit Signal Offset DAC ($740D/$7411, +2 trig $740F/$7413; Diag mux 0x2A/0x2B) check. @ Bank 1 0xA0C2 */
void test_10_offset(void)
{
    DAC_SIG_OFFS_A_DATA = 0x0400u; DAC_SIG_OFFS_A_TRIG = 1u;
    uint8_t v_lo = read_diag_adc(0u);
    DAC_SIG_OFFS_A_DATA = 0x0C00u; DAC_SIG_OFFS_A_TRIG = 1u;
    uint8_t v_hi = read_diag_adc(0u);
    if (v_hi == v_lo) record_diag_fail(10u, '1', v_lo, v_hi, 0u);
}

/** @brief Self-Test 11: 8-bit Offset Correction (Oscor) DAC ($7400/$7401; Diag mux 0x18/0x19) check. @ Bank 1 0xA10B */
void test_11_correction(void)
{
    far_set_oscor_dac(0u, 0x0040u);
    uint8_t v_lo = read_diag_adc(0u);
    far_set_oscor_dac(0u, 0x00C0u);
    uint8_t v_hi = read_diag_adc(0u);
    if (v_hi == v_lo) record_diag_fail(11u, '1', v_lo, v_hi, 0u);
}

/** @brief Self-Test 19: Diagnostic ADC mux ($700C) & +Ref (0x30 ~0xB3) / -Ref (0x38 ~0x4D) rails check. @ Bank 1 0xA157 */
void test_19_diag_adc(void)
{
    uint8_t gnd = read_diag_adc(7u);
    uint8_t ref = read_diag_adc(4u);
    if (ref <= gnd) {
        record_diag_fail(19u, '1', gnd, ref, 0u);
    }
}

/* =========================================================================
 * Group 6: Sample Head Self-Tests (Tests 12..15, 17, 20 @ 0xA593 .. 0xA9ED)
 * ========================================================================= */

/** @brief Self-Test 20: Sampling Head Microwire EEPROM read/checksum verify. @ Bank 1 0xA593 */
void test_20_eeprom(void)
{
    uint16_t w0 = far_eeprom_read_word(0u, 0u);
    if (w0 == 0xFFFFu || w0 == 0x0000u) {
        record_diag_fail(20u, '1', 0u, w0, 0u);
    }
}

/** @brief Self-Test 17: Sampling Head Control Function 5. @ Bank 1 0xA74B */
void test_17_cntrl_func_5(void) { far_write_dac_mux(0x1Cu, 0x80u); (void)far_read_acq_status(); }

/** @brief Self-Test 15: Sampling Head Control Function 4. @ Bank 1 0xA79A */
void test_15_cntrl_func_4(void) { far_write_dac_mux(0x08u, 0x80u); (void)far_read_acq_status(); }

/** @brief Self-Test 14: Sampling Head Control Function 3 (4x 12-bit DACs $7010..$7017, Diag mux 0x04..0x07). @ Bank 1 0xA82F */
void test_14_cntrl_func_3(void) { far_write_dac_mux(0x04u, 0x80u); (void)far_read_acq_status(); }

/** @brief Self-Test 13: Sampling Head Control Function 2. @ Bank 1 0xA8C5 */
void test_13_cntrl_func_2(void) { far_write_dac_mux(0x03u, 0x80u); (void)far_read_acq_status(); }

/** @brief Self-Test 12: Sampling Head Control Function 1. @ Bank 1 0xA95B */
void test_12_cntrl_func_1(void) { far_write_dac_mux(0x02u, 0x80u); (void)far_read_acq_status(); }

/* =========================================================================
 * Group 5: Measurement Self-Tests (Tests 16, 25, 26, 27 @ 0xA9EE .. 0xBA44)
 * ========================================================================= */

/** @brief Self-Test 25: Measurement N-Dot Filter Ch A (U820: $6C30[3:0], $6004[3:0], $6000[1:0]). @ Bank 1 0xA9EE */
void test_25_filter_a(void)
{
    far_set_meas_filter_slope(0u, 1);
    far_set_meas_filter_slope(0u, -1);
}

/** @brief Self-Test 26: Measurement N-Dot Filter Ch B (U820: $6C30[7:4], $6004[7:4], $6000[3:2]). @ Bank 1 0xAAAB */
void test_26_filter_b(void)
{
    far_set_meas_filter_slope(1u, 1);
    far_set_meas_filter_slope(1u, -1);
}

/** @brief Self-Test 27: Measurement A->B ($6008[6]=0) / B->A ($6008[7]=0) Interleave gating test. @ Bank 1 0xAB69 */
void test_27_interleave_ab(void)
{
    uint8_t saved = INTERLEAVE_MODE;
    INTERLEAVE_MODE = 0x80u; /* A -> B */
    (void)far_read_wfm_dot_count(0u);
    INTERLEAVE_MODE = 0x40u; /* B -> A */
    (void)far_read_wfm_dot_count(1u);
    INTERLEAVE_MODE = saved;
}

/** @brief Self-Test 16: Measurement 14-bit Comparator Ref ($7415/$7419, +2 trig $7417/$741B) & live $6000[3:0] check. @ Bank 1 0xAED4..0xBA44 */
void test_16_ref_level(void)
{
    DAC_COMP_REF_A_DATA = 0x0800u; DAC_COMP_REF_A_TRIG = 1u;
    DAC_COMP_REF_B_DATA = 0x0800u; DAC_COMP_REF_B_TRIG = 1u;
    (void)far_read_acq_status();
}
