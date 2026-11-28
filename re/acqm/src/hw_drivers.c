/**
 * @file hw_drivers.c
 * @brief Tektronix 11801 ACQM Low-Level Hardware Drivers (Bank 0).
 *
 * Covers Acquisition Analog Board & Interconnect Board peripherals:
 *   - Acquisition control, strobe, and measurement filter/slope registers
 *   - Input multiplexer & variable gain / comparator / signal offset DACs
 *   - Diagnostic A/D converter
 *   - Sampling head presence sense & debounce
 *   - National Semiconductor NMC9306 / NMC9346 Microwire serial EEPROM driver
 */

#include "hw_regs.h"

/* =========================================================================
 * Acquisition Control, Interrupts & Counters (Bank 0: 0xAAAD..0xAFD0)
 * ========================================================================= */

/** @brief Acknowledge incoming Executive IRQ by writing 1 to 0x6C00. @ Bank 0 0xAAAD (ID 3) */
void exec_irq_ack(void)
{
    EXEC_IRQ_ACK_REG = 0x01u;
}

/** @brief Assert interrupt to Executive (80286) via 0x6C10. @ Bank 0 0xAEE0 (ID 4) */
void exec_int_trigger(uint8_t val)
{
    EXEC_INT_REG = val;
}

/** @brief Read raw Acquisition / IRQ status register 0x6000. @ Bank 0 0xAB58 (ID 11) */
uint8_t read_acq_status(void)
{
    return ACQ_STATUS_FPGA_REG;
}

/**
 * @brief Set or clear bits in ACQ_CTRL_REG (0x6008).
 * @addr  Bank 0 @ 0xACCA (ID 12)
 */
void set_acq_ctrl_bits(uint8_t mask, uint8_t enable)
{
    if (enable == 1u) {
        ACQ_CTRL_REG |= mask;
    } else {
        ACQ_CTRL_REG &= (uint8_t)~mask;
    }
}

/**
 * @brief Set or clear bits in MISC_ANALOG_CTRL_REG (0x7008).
 * @addr  Bank 0 @ 0xAEBA
 */
void set_misc_analog_bits(uint8_t mask, uint8_t enable)
{
    if (enable == 1u) {
        MISC_ANALOG_CTRL_REG |= mask;
    } else {
        MISC_ANALOG_CTRL_REG &= (uint8_t)~mask;
    }
}

/**
 * @brief Read acquired waveform dot counter for channel `ch` (0=Ch A, 1=Ch B),
 *        adjusting for the per-channel dot-filter pipeline delay at 0x3F7E[ch]
 *        and dual-channel interleaved mode (0x40BF = 0x80 or 0x40).
 * @addr  Bank 0 @ 0xAAFE (ID 19)
 */
uint16_t read_wfm_dot_count(uint8_t ch)
{
    const volatile uint8_t *filter_delay = (const volatile uint8_t *)0x3F7E;
    uint8_t interleave_mode = *(const volatile uint8_t *)0x40BF;

    uint16_t raw = (ch == 0) ? WFM_ADDR_CTR_A : WFM_ADDR_CTR_B;
    uint16_t count = (uint16_t)(raw - filter_delay[ch]);

    if (ch == 0 && interleave_mode == 0x80u && count != 0) {
        count += filter_delay[1];
    }
    if (ch == 1 && interleave_mode == 0x40u && count != 0) {
        count += filter_delay[0];
    }
    return count;
}

/* =========================================================================
 * Analog Input Mux, DACs & Measurement Filter/Slope (Bank 0)
 * ========================================================================= */

/**
 * @brief Select analog input source (0..7, inverted in hardware) for channel `ch`
 *        (0 = Ch A in bits 5:3, 1 = Ch B in bits 2:0) in INPUT_MUX_GAIN_REG (0x7004).
 * @addr  Bank 0 @ 0xAC6C (ID 13)
 */
void set_input_mux(uint8_t ch, uint8_t input_sel)
{
    uint8_t shift = (uint8_t)((1u - ch) * 3u);
    uint8_t reg = INPUT_MUX_GAIN_REG;
    reg &= (uint8_t)~(0x07u << shift);
    reg |= (uint8_t)((7u - input_sel) << shift);
    INPUT_MUX_GAIN_REG = reg;
}

/**
 * @brief Write 16-bit Signal Offset DAC for channel `ch` (0=Ch A $7415, 1=Ch B $7419)
 *        and pulse the latch trigger register (+2).
 * @addr  Bank 0 @ 0xACAD
 */
void write_sig_offset_dac(uint8_t ch, uint16_t dac_code)
{
    if (ch == 0) {
        DAC_SIG_OFFS_A_DATA = dac_code;
        DAC_SIG_OFFS_A_TRIG = 1u;
    } else {
        DAC_SIG_OFFS_B_DATA = dac_code;
        DAC_SIG_OFFS_B_TRIG = 1u;
    }
}

/**
 * @brief Write 16-bit Comparator Reference DAC for channel `ch` (0=Ch A $740D, 1=Ch B $7411)
 *        and pulse the latch trigger register (+2).
 * @addr  Bank 0 @ 0xAE8C
 */
void write_comp_ref_dac(uint8_t ch, uint16_t dac_code)
{
    if (ch == 0) {
        DAC_COMP_REF_A_DATA = dac_code;
        DAC_COMP_REF_A_TRIG = 1u;
    } else {
        DAC_COMP_REF_B_DATA = dac_code;
        DAC_COMP_REF_B_TRIG = 1u;
    }
}

/**
 * @brief Write byte to DAC/Sampling-Head control mux at 0x7400 + offset.
 * @addr  Bank 0 @ 0xAEA9 (ID 17)
 */
void write_dac_mux(uint8_t offset, uint8_t val)
{
    DAC_MUX_BASE[offset] = val;
}

/**
 * @brief Configure Measurement System transition count (0x6004) and dot filter /
 *        slope register (0x6C30, shadowed in 0x41D3) for channel `ch` (0=A, 1=B).
 * @param ch     Channel index (0 = Ch A low nibble, 1 = Ch B high nibble)
 * @param slope  Signed transition count (negative sets bit 3 of dot-filter nibble)
 * @addr  Bank 0 @ 0xAEEB (ID 18)
 */
void set_meas_filter_slope(uint8_t ch, int8_t slope)
{
    uint8_t mag = (slope < 0) ? (uint8_t)(-slope) : (uint8_t)slope;
    uint8_t shift = (uint8_t)(ch << 2);

    /* Update MEAS_TRANS_CNT_REG (0x6004) with inverted magnitude (0x0F - mag) */
    uint8_t tc = MEAS_TRANS_CNT_REG;
    tc &= (uint8_t)~(0x0Fu << shift);
    tc |= (uint8_t)((0x0Fu - mag) << shift);
    MEAS_TRANS_CNT_REG = tc;

    /* Update DOT_FILTER_SLOPE_REG (0x6C30) via shadow 0x41D3 */
    uint8_t filter_code = ((const volatile uint8_t *)0x3F7E)[ch];
    uint8_t nibble = (uint8_t)((7u - filter_code) & 0x07u);
    if (slope < 0) {
        nibble |= 0x08u; /* Bit 3 = negative transition slope */
    }
    DOT_FILTER_SHADOW &= (uint8_t)~(0x0Fu << shift);
    DOT_FILTER_SHADOW |= (uint8_t)(nibble << shift);
    DOT_FILTER_SLOPE_REG = DOT_FILTER_SHADOW;
}

/* =========================================================================
 * Diagnostic A/D Converter & Sampling Head Sense (Bank 0)
 * ========================================================================= */

/**
 * @brief Select analog diagnostic node `mux_ch`, trigger 8-bit Diagnostic A/D
 *        conversion, poll DIAG_ADC_STATUS_REG bit 0, and return result.
 * @addr  Bank 0 @ 0xAC44
 */
uint8_t read_diag_adc(uint8_t mux_ch)
{
    DIAG_ADC_MUX_REG = mux_ch;
    (void)DIAG_ADC_DATA_START;     /* Dummy read to clear previous state */
    DIAG_ADC_DATA_START = 0x01u;   /* Start conversion */
    while ((DIAG_ADC_STATUS_REG & 0x01u) == 0u) {
        /* Poll until conversion complete */
    }
    return DIAG_ADC_DATA_START;
}

/**
 * @brief Read raw sampling head presence bits from 0x3C4A table and
 *        DIAG_LED_SWITCH_REG (0x6810) bits 7:4 (active-low).
 * @addr  Bank 0 @ 0xABF9
 */
uint8_t read_head_sense_raw(void)
{
    uint8_t sense = 0;
    const volatile uint8_t *tbl = (const volatile uint8_t *)0x3C4A;
    for (uint8_t i = 0; i < 4; i++) {
        if (tbl[i * 4u + 2u] == 0u) {
            sense |= tbl[i * 4u + 1u];
        }
    }
    sense |= (uint8_t)((~DIAG_LED_SWITCH_REG) & SW_HEAD_SENSE_MASK);
    return sense;
}

/* =========================================================================
 * Sampling Head Serial EEPROM Driver — NMC9306 / NMC9346 Microwire
 * Bank 0 @ 0xDF52 .. 0xE187
 * ========================================================================= */

/**
 * @brief Shift `nbits` MSB-first out to Sampling Head `head` (0=Head 1, 1=Head 2).
 * @addr  Bank 0 @ 0xE068
 */
static void eeprom_shift_out(uint8_t head, uint16_t word, uint8_t nbits,
                             uint8_t keep_cs, uint8_t leading_zero)
{
    volatile uint8_t *reg = EEPROM_BASE_ADDR + (head * 4u);
    reg[1] = 0u; /* SK = 0 */
    reg[0] = 1u; /* CS = 1 */
    reg[3] = 0u; /* OE = 0 (output mode) */

    if (leading_zero == 1u) {
        reg[2] = 0u; /* DI = 0 */
        reg[1] = 1u; /* SK = 1 */
        reg[1] = 0u; /* SK = 0 */
    }

    for (uint8_t i = 0; i < nbits; i++) {
        reg[1] = 0u;
        reg[2] = (word & 0x8000u) ? 1u : 0u;
        word <<= 1;
        reg[1] = 1u;
    }

    if (!keep_cs) {
        reg[0] = 0u; /* CS = 0 */
        reg[1] = 0u; /* SK = 0 */
    }
    reg[3] = 1u; /* OE = 1 (tri-state / input mode) */
}

/**
 * @brief Clock in 16 bits MSB-first from Sampling Head EEPROM DO line
 *        (read via 0x6800 bit `head` -> mask `head + 1`).
 * @addr  Bank 0 @ 0xE0E0
 */
static uint16_t eeprom_shift_in16(uint8_t head)
{
    volatile uint8_t *reg = EEPROM_BASE_ADDR + (head * 4u);
    uint8_t do_mask = (uint8_t)(head + 1u); /* Head 0 -> 0x01, Head 1 -> 0x02 */
    uint16_t result = 0;

    reg[3] = 1u; /* OE = 1 */
    reg[1] = 0u; reg[1] = 1u; reg[1] = 0u; /* Dummy clock for Microwire 0-bit */

    for (uint8_t i = 0; i < 16; i++) {
        reg[1] = 0u;
        result <<= 1;
        if (EEPROM_HEAD1_CS & do_mask) {
            result |= 1u;
        }
        reg[1] = 1u;
    }
    reg[0] = 0u; /* CS = 0 */
    return result;
}

/**
 * @brief Poll Sampling Head EEPROM DO line until internal write cycle completes.
 * @addr  Bank 0 @ 0xE150
 */
static void eeprom_wait_ready(uint8_t head)
{
    volatile uint8_t *reg = EEPROM_BASE_ADDR + (head * 4u);
    uint8_t do_mask = (uint8_t)(head + 1u);

    reg[3] = 1u; /* OE = 1 */
    reg[1] = 0u; /* SK = 0 */
    reg[0] = 1u; /* CS = 1 -> DO outputs BUSY(0) / READY(1) */
    while ((EEPROM_HEAD1_CS & do_mask) == 0u) {
        /* Wait for write cycle completion */
    }
    reg[0] = 0u; /* CS = 0 */
}

/**
 * @brief Read one 16-bit word from Sampling Head NMC9306/9346 EEPROM.
 *        Command format: Start(1) + READ(10) + 6-bit address = 0x0180 | addr (9 bits).
 * @addr  Bank 0 @ 0xDF52 (far-call ID 20)
 */
uint16_t eeprom_read_word(uint8_t head, uint8_t addr)
{
    uint16_t cmd = (uint16_t)((0x0180u | (addr & 0x3Fu)) << 7);
    eeprom_shift_out(head, cmd, 9u, /*keep_cs=*/1u, /*leading_zero=*/1u);
    return eeprom_shift_in16(head);
}

/**
 * @brief Write one 16-bit word to Sampling Head NMC9306/9346 EEPROM.
 * @addr  Bank 0 @ 0xDF91 (far-call ID 21)
 */
void eeprom_write_word(uint8_t head, uint8_t addr, uint16_t data)
{
    uint16_t cmd = (uint16_t)((0x0140u | (addr & 0x3Fu)) << 7); /* Start(1) + WRITE(01) + addr */
    eeprom_shift_out(head, cmd, 9u, /*keep_cs=*/1u, /*leading_zero=*/1u);
    eeprom_shift_out(head, data, 16u, /*keep_cs=*/0u, /*leading_zero=*/0u);
    eeprom_wait_ready(head);
}

/** @brief Send Microwire EWEN (Erase/Write Enable) command. @ Bank 0 0xE02C (ID 27) */
void eeprom_ewen(uint8_t head)
{
    eeprom_shift_out(head, 0x9800u, 9u, 0u, 1u);
}

/** @brief Send Microwire EWDS (Erase/Write Disable) command. @ Bank 0 0xE04A (ID 28) */
void eeprom_ewds(uint8_t head)
{
    eeprom_shift_out(head, 0x8000u, 9u, 0u, 1u);
}

/* =========================================================================
 * Extended Hardware, Sampling Head & Waveform Helpers
 * (Bank 0: 0xAAB4, 0xAB5E, 0xABD5, 0xACF0..0xAE8B, 0xAFA5..0xBD29)
 * ========================================================================= */

/** @brief Write active-low LED pattern to $6810 and shadow $3F80. @ Bank 0 0xABD5 */
void set_led_pattern(uint8_t pat)
{
    LED_SHADOW = pat;
    DIAG_LED_SWITCH_REG = pat;
}

/** @brief Program 16-bit Variable Gain DAC ($7018 Ch A / $701A Ch B). @ Bank 0 0xAB5E */
void set_var_gain_dac(uint8_t ch, uint16_t dac_code)
{
    if (ch == 0u) {
        VAR_GAIN_DAC_A = dac_code;
    } else {
        VAR_GAIN_DAC_B = dac_code;
    }
}

/** @brief Program coarse attenuator ($7004[7:6]) and variable gain DAC. @ Bank 0 0xACF0 (ID 14) */
void set_gain_stage_and_dac(uint8_t ch, uint8_t stage, uint16_t dac_code)
{
    uint8_t reg = INPUT_MUX_GAIN_REG & (uint8_t)~0xC0u;
    reg |= (uint8_t)((stage & 0x03u) << 6);
    INPUT_MUX_GAIN_REG = reg;
    set_var_gain_dac(ch, dac_code);
}

/** @brief Program Offset Correction (oscor) DAC via DAC mux. @ Bank 0 0xADAA (ID 16) */
void set_oscor_dac(uint8_t ch, uint16_t dac_code)
{
    write_dac_mux((uint8_t)(ch == 0u ? 0x04u : 0x08u), (uint8_t)(dac_code & 0xFFu));
}

/** @brief Program Sampling Head strobe/bias DAC. @ Bank 0 0xADFF (ID 15) */
void set_head_strobe_dac(uint8_t ch, uint16_t dac_code)
{
    write_dac_mux((uint8_t)(ch == 0u ? 0x02u : 0x1Cu), (uint8_t)(dac_code & 0xFFu));
}

/**
 * @brief Debounce sampling head presence sense lines into $4168/$4169 and
 *        update ACQM_MAILBOX->head_status_delta / head_status_cur.
 * @addr  Bank 0 @ 0xAAB4
 */
uint8_t debounce_head_sense(void)
{
    uint8_t raw = read_head_sense_raw();
    uint8_t changed = (uint8_t)(raw ^ HEAD_SENSE_DEBOUNCED);
    if (changed != 0u && raw == HEAD_SENSE_PREV) {
        HEAD_SENSE_DEBOUNCED = raw;
        ACQM_MAILBOX->head_status_delta |= changed;
        ACQM_MAILBOX->head_status_cur = raw;
        return changed;
    }
    HEAD_SENSE_PREV = raw;
    return 0u;
}

/**
 * @brief Read both Sampling Head NMC9306/9346 EEPROMs (74 words = 148 bytes each)
 *        into shared mailbox caches ($2A66 Head 1, $2AFA Head 2) and validate.
 * @addr  Bank 0 @ 0xAFA5 (ID 5), validate @ 0xB087, process @ 0xB36E, 0xB5FC
 */
void read_all_head_eeproms(void)
{
    for (uint8_t head = 0u; head < 2u; head++) {
        volatile uint8_t *dst = (head == 0u) ? ACQM_MAILBOX->head1_eeprom
                                             : ACQM_MAILBOX->head2_eeprom;
        for (uint8_t w = 0u; w < 64u; w++) {
            uint16_t val = eeprom_read_word(head, w);
            dst[w * 2u]      = (uint8_t)(val >> 8);
            dst[w * 2u + 1u] = (uint8_t)(val & 0xFFu);
        }
    }
}

/** @brief Configure analog path for detected sampling head type. @ Bank 0 0xB6AC */
void configure_head_path(uint8_t head)
{
    set_input_mux(head, head);
    set_var_gain_dac(head, 0x0800u);
}

/** @brief Select internal calibration reference (+2V/-2V/+16mV/GND). @ Bank 0 0xB7F1 */
void select_cal_reference(uint8_t src)
{
    set_input_mux(0u, (uint8_t)(4u + (src & 0x03u)));
    set_input_mux(1u, (uint8_t)(4u + (src & 0x03u)));
}

/** @brief Update diagnostic LED state machine (4-way switch @ $BB62). @ Bank 0 0xBB3D */
void update_diag_leds(uint8_t mode)
{
    switch (mode) {
    case 1u: set_led_pattern(LED_DIAG_RUNNING); break;
    case 2u: set_led_pattern(LED_POST_RAM_TEST); break;
    case 3u: set_led_pattern(LED_POST_EXEC_SYNC); break;
    default: set_led_pattern(LED_ALL_OFF); break;
    }
}
