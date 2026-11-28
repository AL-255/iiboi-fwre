/**
 * @file head_eeprom.h
 * @brief Tektronix 11801 / CSA803 Sampling Head NMC9346 EEPROM Data Structure.
 *
 * Every Tektronix SD-series sampling head (SD-14, SD-20, SD-22, SD-24, SD-26,
 * SD-30, SD-32, etc.) contains a 1024-bit National Semiconductor NMC9346
 * Microwire serial EEPROM organized as 64 x 16-bit words (128 bytes).
 *
 * Wire & Endianness Notes:
 *   - On the Microwire bus (ACQM 6809 bit-banged at $6800..$6807), words are
 *     shifted MSB-first (bit 15 down to bit 0).
 *   - In raw `.bin` programmer dumps (in raw/heads/), each 16-bit word is
 *     stored in little-endian byte order (low byte first, high byte second).
 *     Consequently, 2-char-per-word ASCII strings appear byte-swapped in a
 *     raw byte dump (e.g. "SD-20   " -> 44 53 32 2D 20 30 20 20).
 *   - In ACQM shared mailbox RAM ($2A66 for Head 1, $2AFA for Head 2), the
 *     MC6809 stores each word in big-endian byte order and expands the 64-word
 *     packed EEPROM into a 74-word (148-byte) normalized structure by inserting
 *     two zero words after each 5-word record so all 9 records have a uniform
 *     7-word (14-byte, 0x0E) stride.
 *
 * Checksum Algorithm (ACQM Bank 0 validate_head_eeprom @ $B087..$B1CB):
 *   - 16-bit modular two's-complement sum over all 64 words:
 *       (uint16_t)(sum_{w=0..63} word[w]) == 0x0000
 *     Equivalently:
 *       word[63] = (uint16_t)(-(uint16_t)(sum_{w=0..62} word[w]))
 *   - Because the 10 padding words in the 74-word ACQM cache are zero, summing
 *     all 74 words in ACQM RAM yields the same 0x0000 invariant.
 */

#ifndef TEK_11801_HEAD_EEPROM_H
#define TEK_11801_HEAD_EEPROM_H

#include <stdint.h>

/* =========================================================================
 * Constants
 * ========================================================================= */

#define TEK_HEAD_EEPROM_WORDS       64u   /**< Packed NMC9346 size in 16-bit words */
#define TEK_HEAD_EEPROM_BYTES       128u  /**< Packed NMC9346 size in bytes */
#define TEK_HEAD_ACQM_CACHE_WORDS   74u   /**< Expanded ACQM mailbox cache words */
#define TEK_HEAD_ACQM_CACHE_BYTES   148u  /**< Expanded ACQM mailbox cache bytes (0x94) */
#define TEK_HEAD_RECORD_COUNT       9u    /**< Number of calibration/control records */

/* =========================================================================
 * Channel Capability Word Bitfields (EEPROM Words 0 & 1)
 *
 * Word 0 describes Subchannel 0 (Head Ch 1 / Mainframe Ch 1 or 3).
 * Word 1 describes Subchannel 1 (Head Ch 2 / Mainframe Ch 2 or 4); 0x0000 on
 * single-channel heads (SD-20, SD-32).
 *
 * Cross-referenced against ACQM Bank 0 ROM tables $F3D0..$F3FC, $F2FE, and
 * TBC capability checks at 0x1F6 (where TBC stores big-endian word0/1).
 * ========================================================================= */

/** Bit 0 (0x0001): Standard electrical sampling channel present.
 *  Enables param_id 1 (Loop Gain, Rec 0/4) and param_id 2 (Blowby, Rec 6/5). */
#define TEK_HEAD_CAP_CH_PRESENT     0x0001u

/** Bit 1 (0x0002): Head Offset / Offset Null DAC present ($7408, U900).
 *  Enables param_id 3 (Offset Null, Rec 7/8). */
#define TEK_HEAD_CAP_OFFSET_NULL    0x0002u

/** Bit 2 (0x0004): TDR step generator capability bit (set on SD-24).
 *  Combined with bit 3 (0x000C) to enable param_id 4 (TDR Amplitude, Rec 1/2). */
#define TEK_HEAD_CAP_TDR_GEN        0x0004u

/** Bit 3 (0x0008): Set on SD-20 (0x0009, loop-through) and SD-24 (0x001D, TDR).
 *  ACQM $F3DA requires (cap & 0x000C) == 0x000C for TDR Amplitude (param_id 4);
 *  ACQM $B4DC/$B78C test (cap & 0x000C) != 0 when loading/saving Rec 1/2 ($741C). */
#define TEK_HEAD_CAP_TDR_OR_LOOP    0x0008u

/** Combined mask required by ACQM $F3DA for TDR Amplitude (param_id 4). */
#define TEK_HEAD_CAP_TDR_AMP_MASK   (TEK_HEAD_CAP_TDR_GEN | TEK_HEAD_CAP_TDR_OR_LOOP)

/** Bit 4 (0x0010): TDR Delay DAC present ($7402, U1200 c/d).
 *  Enables param_id 5 (TDR Delay, Rec 3, shared by both subchannels). */
#define TEK_HEAD_CAP_TDR_DELAY      0x0010u

/** Bit 5 (0x0020): Alternate Rec 1/2 control capability (param_id 6, ACQM $F3E4). */
#define TEK_HEAD_CAP_ALT_REC12      0x0020u

/** Bits 6..8 (0x01C0): 3-bit Head Attenuation Index -> ACQM ROM table $F2FE:
 *    0 = 1x, 1 = 2x, 2 = 5x, 3 = 10x, 4 = 20x, 5 = 50x, 6 = 100x, 7 = invalid. */
#define TEK_HEAD_CAP_ATTEN_MASK     0x01C0u
#define TEK_HEAD_CAP_ATTEN_SHIFT    6u

/** Bit 9 (0x0200): Alternate Rec 0/4 + Rec 1/2 group (param_id 7 & 8, ACQM $F3E9). */
#define TEK_HEAD_CAP_ALT_GROUP_0200 0x0200u

/** Bit 10 (0x0400): Alternate Rec 7/8 + Rec 5/6 group (param_id 9 & 10, ACQM $F3EE). */
#define TEK_HEAD_CAP_ALT_GROUP_0400 0x0400u

/** Bit 11 (0x0800): Special head flag tested in TBC acq_mcu_sync_d42e0 (BE 0x0008). */
#define TEK_HEAD_CAP_TBC_BIT11      0x0800u

/** Bit 12 (0x1000): Alternate Rec 0/4 param (param_id 11, ACQM $F3F3; TBC BE 0x0010). */
#define TEK_HEAD_CAP_ALT_PARAM11    0x1000u

/** Bit 13 (0x2000): Alternate Rec 0/4 param (param_id 12, ACQM $F3F8; TBC BE 0x0020). */
#define TEK_HEAD_CAP_ALT_PARAM12    0x2000u

/** Bits 14..15 (0xC000): Reserved / unused (0 in all known dumps). */
#define TEK_HEAD_CAP_RESERVED_MASK  0xC000u

/* =========================================================================
 * ACQM Parameter IDs ($F388..$F3CF Tuple Tables)
 * ========================================================================= */

typedef enum {
    TEK_HEAD_PARAM_LOOP_GAIN       = 1,  /**< Rec 0 (ch0), Rec 4 (ch1) -> 12-bit DAC $7010 */
    TEK_HEAD_PARAM_BLOWBY          = 2,  /**< Rec 6 (ch0), Rec 5 (ch1) -> 8-bit DAC $7404 (U1101) */
    TEK_HEAD_PARAM_OFFSET_NULL     = 3,  /**< Rec 7 (ch0), Rec 8 (ch1) -> 8-bit DAC $7408 (U900) */
    TEK_HEAD_PARAM_TDR_AMPLITUDE   = 4,  /**< Rec 1 (ch0), Rec 2 (ch1) -> 8-bit DAC $741C (U1000) */
    TEK_HEAD_PARAM_TDR_DELAY       = 5,  /**< Rec 3 (shared ch0/ch1)   -> 8-bit DAC $7402 (U1200 c/d) */
    TEK_HEAD_PARAM_ALT_6           = 6,  /**< Rec 1 (ch0), Rec 2 (ch1), cap 0x0020 */
    TEK_HEAD_PARAM_ALT_7           = 7,  /**< Rec 0 (ch0), Rec 4 (ch1), cap 0x0200 */
    TEK_HEAD_PARAM_ALT_8           = 8,  /**< Rec 1 (ch0), Rec 2 (ch1), cap 0x0200 */
    TEK_HEAD_PARAM_ALT_9           = 9,  /**< Rec 7 (ch0), Rec 8 (ch1), cap 0x0400 */
    TEK_HEAD_PARAM_ALT_10          = 10, /**< Rec 6 (ch0), Rec 5 (ch1), cap 0x0400 */
    TEK_HEAD_PARAM_ALT_11          = 11, /**< Rec 0 (ch0), Rec 4 (ch1), cap 0x1000 */
    TEK_HEAD_PARAM_ALT_12          = 12  /**< Rec 0 (ch0), Rec 4 (ch1), cap 0x2000 */
} tek_head_param_id_t;

/* =========================================================================
 * Calibration / Control Record Structures
 *
 * Each record starts with a 3-word UI/scaling descriptor:
 *   - min_limit : signed 16-bit display range minimum (e.g. -100 = 0xFF9C, or 0)
 *   - max_limit : signed 16-bit display range maximum (e.g. +100 = 0x0064)
 *   - scale_unit: packed 16-bit word:
 *       high byte (bits 15..8) = signed int8 decimal scale exponent (0 for integer,
 *                                -1..-6 for scaled/optical heads in TBC c9c2b)
 *       low byte  (bits  7..0) = ASCII unit character (0x25 = '%')
 *
 * Followed by either:
 *   - 4 words (7-word record, ACQM $F3FD[rec] == 1): two (factory, cal) pairs
 *     for dual-mode DACs (Loop Gain: norm & smoothing; TDR Level: + & - polarity).
 *   - 2 words (5-word record, ACQM $F3FD[rec] == 0): one (factory, cal) pair
 *     for single-mode DACs (TDR Delay, Blowby, Offset Null).
 * ========================================================================= */

#define TEK_HEAD_UNIT_CHAR(scale_unit_word)  ((char)((scale_unit_word) & 0x00FFu))
#define TEK_HEAD_SCALE_EXP(scale_unit_word)  ((int8_t)(((scale_unit_word) >> 8) & 0x00FFu))

/** 7-word (14-byte) dual-mode calibration record (Records 0, 1, 2, 4). */
typedef struct {
    int16_t  min_limit;    /**< +0x00 (w+0): Display/UI range min (e.g. -100 or 0) */
    int16_t  max_limit;    /**< +0x02 (w+1): Display/UI range max (e.g. +100) */
    uint16_t scale_unit;   /**< +0x04 (w+2): High byte = int8 scale exp, low byte = ASCII unit ('%') */
    uint16_t factory_0;    /**< +0x06 (w+3): Factory default DAC value 0 (norm / +polarity) */
    uint16_t cal_0;        /**< +0x08 (w+4): Current/calibrated DAC value 0 (norm / +polarity) */
    uint16_t factory_1;    /**< +0x0A (w+5): Factory default DAC value 1 (smoothing / -polarity) */
    uint16_t cal_1;        /**< +0x0C (w+6): Current/calibrated DAC value 1 (smoothing / -polarity) */
} tek_head_rec7_t;

/** 5-word (10-byte) single-mode calibration record (Records 3, 5, 6, 7, 8). */
typedef struct {
    int16_t  min_limit;    /**< +0x00 (w+0): Display/UI range min (e.g. -100) */
    int16_t  max_limit;    /**< +0x02 (w+1): Display/UI range max (e.g. +100) */
    uint16_t scale_unit;   /**< +0x04 (w+2): High byte = int8 scale exp, low byte = ASCII unit ('%') */
    uint16_t factory_0;    /**< +0x06 (w+3): Factory default DAC value */
    uint16_t cal_0;        /**< +0x08 (w+4): Current/calibrated DAC value */
} tek_head_rec5_t;

/* =========================================================================
 * Packed 64-Word (128-Byte) NMC9346 Sampling Head EEPROM Layout
 *
 * All fields are 16-bit host-endian words after unpacking from the wire
 * (MSB-first) or from a little-endian `.bin` programmer dump (`<64H`).
 * ========================================================================= */

typedef struct {
    /* Words 0..1 (bytes 0x00..0x03): Channel capability bitfields */
    uint16_t        ch0_cap;            /**< Word  0 (0x00): Subch 0 (Ch 1/3) capabilities */
    uint16_t        ch1_cap;            /**< Word  1 (0x02): Subch 1 (Ch 2/4) capabilities (0 on 1-ch heads) */

    /* Words 2..54 (bytes 0x04..0x6D): 9 calibration/control records */
    tek_head_rec7_t rec0_loop_gain_ch0; /**< Words  2.. 8 (0x04..0x11): Subch 0 Loop Gain (12-bit $7010, norm/smooth) */
    tek_head_rec7_t rec1_tdr_amp_ch0;   /**< Words  9..15 (0x12..0x1F): Subch 0 TDR Amplitude (8-bit $741C, +/-) */
    tek_head_rec7_t rec2_tdr_amp_ch1;   /**< Words 16..22 (0x20..0x2D): Subch 1 TDR Amplitude (8-bit $741C, +/-) */
    tek_head_rec5_t rec3_tdr_delay;     /**< Words 23..27 (0x2E..0x37): Shared TDR Delay (8-bit $7402, U1200 c/d) */
    tek_head_rec7_t rec4_loop_gain_ch1; /**< Words 28..34 (0x38..0x45): Subch 1 Loop Gain (12-bit $7010, norm/smooth) */
    tek_head_rec5_t rec5_blowby_ch1;    /**< Words 35..39 (0x46..0x4F): Subch 1 Blowby (8-bit $7404, U1101) [swapped!] */
    tek_head_rec5_t rec6_blowby_ch0;    /**< Words 40..44 (0x50..0x59): Subch 0 Blowby (8-bit $7404, U1101) [swapped!] */
    tek_head_rec5_t rec7_offset_ch0;    /**< Words 45..49 (0x5A..0x63): Subch 0 Offset Null (8-bit $7408, U900) */
    tek_head_rec5_t rec8_offset_ch1;    /**< Words 50..54 (0x64..0x6D): Subch 1 Offset Null (8-bit $7408, U900) */

    /* Words 55..62 (bytes 0x6E..0x7D): ASCII identification strings (2 chars/word, MSB=char0, LSB=char1) */
    uint16_t        model_words[4];     /**< Words 55..58 (0x6E..0x75): 8-char space-padded model (e.g. "SD-24   ") */
    uint16_t        serial_words[4];    /**< Words 59..62 (0x76..0x7D): 8-char space-padded serial (e.g. "B022902 ") */

    /* Word 63 (bytes 0x7E..0x7F): 16-bit two's-complement word checksum */
    uint16_t        checksum;           /**< Word 63 (0x7E): (-sum(words[0..62])) & 0xFFFF */
} tek_head_eeprom_raw_t;

/* =========================================================================
 * Expanded 74-Word (148-Byte) ACQM Mailbox Cache Layout ($2A66 / $2AFA)
 *
 * Created by ACQM Bank 0 validate_head_eeprom ($B087): every record occupies
 * a uniform 7 words (14 bytes, 0x0E) with 2 zero-pad words after each 5-word
 * record. TBC maps packed EEPROM word indices to this layout via
 * ipc_head_cal_cde81 (0xCDE81).
 * ========================================================================= */

typedef struct {
    uint16_t        ch0_cap;            /**< +0x00: Subch 0 capabilities */
    uint16_t        ch1_cap;            /**< +0x02: Subch 1 capabilities */
    tek_head_rec7_t records[9];         /**< +0x04..0x81: 9 uniform 14-byte records (Rec 3,5,6,7,8 zero-padded) */
    uint16_t        model_words[4];     /**< +0x82..0x89: 8-char model string ("SHS-" checked at $B044) */
    uint16_t        serial_words[4];    /**< +0x8A..0x91: 8-char serial string (hot-plug polled at $8967) */
    uint16_t        checksum;           /**< +0x92..0x93: Two's-complement checksum */
} tek_head_eeprom_acqm_t;

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Static_assert(sizeof(tek_head_rec7_t) == 14u, "tek_head_rec7_t must be 14 bytes");
_Static_assert(sizeof(tek_head_rec5_t) == 10u, "tek_head_rec5_t must be 10 bytes");
_Static_assert(sizeof(tek_head_eeprom_raw_t) == TEK_HEAD_EEPROM_BYTES,
               "tek_head_eeprom_raw_t must be 128 bytes");
_Static_assert(sizeof(tek_head_eeprom_acqm_t) == TEK_HEAD_ACQM_CACHE_BYTES,
               "tek_head_eeprom_acqm_t must be 148 bytes");
#endif

/**
 * @brief Verify the 16-bit two's-complement word checksum of a 64-word head EEPROM.
 * @param words Pointer to 64 host-endian 16-bit EEPROM words.
 * @return 1 if checksum is valid (sum of all 64 words mod 65536 == 0), 0 otherwise.
 */
static inline int tek_head_eeprom_verify_checksum(const uint16_t words[TEK_HEAD_EEPROM_WORDS])
{
    uint16_t sum = 0u;
    for (unsigned i = 0u; i < TEK_HEAD_EEPROM_WORDS; i++) {
        sum = (uint16_t)(sum + words[i]);
    }
    return (sum == 0u) ? 1 : 0;
}

#endif /* TEK_11801_HEAD_EEPROM_H */
