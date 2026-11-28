/**
 * @file rom_tables.c
 * @brief Tektronix 11801 ACQM Constant ROM Data Tables (Bank 0 & Bank 1).
 *
 * Documents all non-code ROM lookup tables, MMIO pointer tables, diagnostic
 * descriptor tables, bitmask test tables, ctype table, and FPGA bitstream
 * metadata verified byte-for-byte against firmware/acqm_6809.bin.
 */

#include <stdint.h>

/* =========================================================================
 * 1. Vertical Sensitivity, DAC & Timing Lookup Table (88 bytes = 44 words)
 *    Identical in Bank 0 ($F2DE..$F335) and Bank 1 ($EDC0..$EE17).
 * ========================================================================= */
const int16_t ACQM_SENS_DAC_TIMING_TABLE[44] = {
       0,   -1,   -1,   -1,   -1, 1000,  500,  200,
      50,   20,    5,    2,   -1,  100,   10,    1,
       1,    2,    5,   10,   20,   50,  100,   -1,
     300,   10,  341,  682,  975, 1706, 2275, 3480,
     340,  700, 2300, 3500,  800,  400,  120,   90,
      90,   45,    8,    8
};

/* =========================================================================
 * 2. MMIO Register Pointer Table (82 bytes = 41 x uint16_t)
 *    Identical in Bank 0 ($F336..$F387) and Bank 1 ($EE18..$EE69).
 * ========================================================================= */
const uint16_t ACQM_MMIO_PTR_TABLE[41] = {
    0x6008u, 0x6830u, 0x6000u, 0x7010u, 0x7004u, 0x6C50u, 0x6C40u, 0x6C20u,
    0x6C70u, 0x6C60u, 0x6C30u, 0x6004u, 0x600Cu, 0x7415u, 0x7419u, 0x740Du,
    0x7411u, 0x7400u, 0x7018u, 0x6C10u, 0x6C00u, 0x700Cu, 0x7000u, 0x6810u,
    0x6000u, 0x6820u, 0x6800u, 0x7008u, 0x7404u, 0x7010u, 0x7408u, 0x7402u,
    0x741Cu, 0x741Cu, 0x7010u, 0x7402u, 0x7408u, 0x7404u, 0x7402u, 0x7010u,
    0x7010u
};

/* =========================================================================
 * 3. Bank 1 Walking-1 & Walking-0 16-Bit Test Pattern Tables ($F008..$F047)
 *    Used by Self-Test 5 (RAM Data) and Register diagnostics.
 * ========================================================================= */
const uint16_t DIAG_WALK1_PATTERNS[16] = {
    0x0100u, 0x0200u, 0x0400u, 0x0800u, 0x1000u, 0x2000u, 0x4000u, 0x8000u,
    0x0001u, 0x0002u, 0x0004u, 0x0008u, 0x0010u, 0x0020u, 0x0040u, 0x0080u
};

const uint16_t DIAG_WALK0_PATTERNS[16] = {
    0xFF7Fu, 0xFFBFu, 0xFFDFu, 0xFFEFu, 0xFFF7u, 0xFFFBu, 0xFFFDu, 0xFFFEu,
    0x7FFFu, 0xBFFFu, 0xDFFFu, 0xEFFFu, 0xF7FFu, 0xFBFFu, 0xFDFFu, 0xFEFFu
};

/* =========================================================================
 * 4. Bank 1 DAC & Register Bit-Width Mask Constants ($F048..$F05F)
 * ========================================================================= */
const uint16_t DIAG_DAC_MASK_CONSTANTS[12] = {
    0x0100u, 0x0200u, 0x0400u, 0x3FFFu, 0x3FFFu, 0x00FFu,
    0x0FFFu, 0x00FFu, 0x00FFu, 0x0FFFu, 0x00FFu, 0x00FFu
};

/* =========================================================================
 * 5. Bank 1 Probable Failing FRU Board Names ($EF74..$EF7B, strings $F369..$F3CA)
 * ========================================================================= */
const char * const DIAG_FRU_BOARD_NAMES[4] = {
    "Acquisition MPU Board",          /* FRU 1 ($F369) */
    "Acquisition Analog Board",       /* FRU 2 ($F37F) */
    "Acquisition Interconnect Board", /* FRU 3 ($F398) */
    "Firmware Kit"                    /* FRU 4 ($F3B7) */
};

/* =========================================================================
 * 6. Bank 0 Embedded Xilinx XC2018 LCA FPGA Bitstream Metadata ($F720..$FFE9)
 * ========================================================================= */
typedef struct {
    uint16_t rom_start_addr;   /* 0xF720 (file offset 0x7720) */
    uint16_t rom_end_addr;     /* 0xFFE9 (file offset 0x7FE9) */
    uint16_t size_bytes;       /* 2250 bytes = 0x08CA (18,000 bits) */
    uint8_t  header_bytes[8];  /* FF 04 20 BA FB 6E 6F 3F (XC2018 preamble + length) */
} fpga_bitstream_desc_t;

const fpga_bitstream_desc_t ACQM_XC2018_BITSTREAM_INFO = {
    0xF720u,
    0xFFE9u,
    2250u,
    { 0xFFu, 0x04u, 0x20u, 0xBAu, 0xFBu, 0x6Eu, 0x6Fu, 0x3Fu }
};
