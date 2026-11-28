/**
 * @file boot_banking.c
 * @brief Tektronix 11801 ACQM Boot/POST, Fletcher-16 Checksum, RAM Tests,
 *        Cross-Bank Call Trampoline, and Xilinx XC2018 FPGA Bitstream Loader.
 *
 * Addresses:
 *   0x80A8..0x83C4 (mirrored in both Bank 0 and Bank 1)
 *   0x90EC..0x912F (Bank 0: Xilinx XC2018 FPGA bitstream loader)
 */

#include "hw_regs.h"

/* Forward declaration of Bank 1 main() */
extern void acqm_main(uint8_t warm_flag); /* Bank 1 @ 0x8B66 */

/* Bank 0 ROM contains a 2,250-byte (0x08CA) Xilinx XC2018 LCA bitstream */
#define FPGA_BITSTREAM_ROM_ADDR  ((const uint8_t *)0xF720)
#define FPGA_BITSTREAM_SIZE      0x08CAu /* 2,250 bytes = 18,000 bits */

/* =========================================================================
 * Low-level 6809 CPU / Endian Helpers (0x8126 .. 0x8175)
 * ========================================================================= */

/** @brief Swap bytes of a 16-bit word (6809 big-endian <-> 80286 little-endian). @ 0x8173 */
uint16_t swap_bytes(uint16_t val)
{
    return (uint16_t)((val >> 8) | (val << 8));
}

/** @brief Copy `count` 16-bit words from `src` to `dst`. @ 0x8129 */
void word_copy(const uint16_t *src, uint16_t *dst, uint16_t count)
{
    for (uint16_t i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

/* =========================================================================
 * ROM Header & Fletcher-16 Verification (0x8176 .. 0x81F1)
 * ========================================================================= */

/**
 * @brief Read the 7-byte Tektronix ROM header from Bank 0 (0x8000..0x8006).
 *        Preserves and restores the caller's active ROM bank bit.
 * @addr  0x8176 (mirrored in both banks)
 */
void read_rom_header(uint8_t *dst)
{
    uint8_t saved_ctrl = SYS_CTRL_BANK_REG;
    SYS_CTRL_BANK_REG = saved_ctrl & (uint8_t)~SYS_CTRL_ROM_BANK1; /* Select Bank 0 */

    const volatile uint8_t *rom = (const volatile uint8_t *)0x8000;
    for (uint8_t i = 0; i < 7; i++) {
        dst[i] = rom[i];
    }

    SYS_CTRL_BANK_REG = saved_ctrl;
}

/**
 * @brief Compute Tektronix 16-bit Fletcher checksum across BOTH 32 KiB ROM banks:
 *        Bank 0 [0x8002..0xFFFF] followed by Bank 1 [0x8000..0xFFFF].
 *        (Skips the stored checksum bytes at Bank 0 0x8000..0x8001.)
 * @addr  0x8198 (mirrored in both banks)
 * @return 16-bit Fletcher checksum (matches 0xF622 in 160-4288-05.bin).
 */
uint16_t calc_rom_fletcher16(void)
{
    uint8_t saved_ctrl = SYS_CTRL_BANK_REG;
    uint16_t sum1 = 0; /* 6809 B accumulator (ones'-complement mod 255) */
    uint16_t sum2 = 0; /* 6809 X accumulator (mod 255) */

    /* Pass 1: Bank 0, 0x8002..0xFFFF */
    SYS_CTRL_BANK_REG = saved_ctrl & (uint8_t)~SYS_CTRL_ROM_BANK1;
    for (uintptr_t addr = 0x8002u; addr <= 0xFFFFu; addr++) {
        sum1 += *(const volatile uint8_t *)addr;
        if (sum1 >= 0x100u) sum1 = (sum1 & 0xFFu) + 1u; /* ADDB + ADCB #0 */
        sum2 += sum1;
        if (sum2 >= 0x100u) sum2 -= 255u;
    }

    /* Pass 2: Bank 1, 0x8000..0xFFFF */
    SYS_CTRL_BANK_REG = saved_ctrl | SYS_CTRL_ROM_BANK1;
    for (uintptr_t addr = 0x8000u; addr <= 0xFFFFu; addr++) {
        sum1 += *(const volatile uint8_t *)addr;
        if (sum1 >= 0x100u) sum1 = (sum1 & 0xFFu) + 1u;
        sum2 += sum1;
        if (sum2 >= 0x100u) sum2 -= 255u;
    }

    SYS_CTRL_BANK_REG = saved_ctrl;
    return (uint16_t)((sum2 << 8) | (sum1 & 0xFFu));
}

/* =========================================================================
 * POST Failure Halts & RAM Tests (0x81F2 .. 0x82E6)
 * ========================================================================= */

/** @brief POST ROM checksum/header failure: display 0xF6 on LEDs and halt. @ 0x81F2 */
static void post_rom_fail_halt(void)
{
    DIAG_LED_SWITCH_REG = LED_POST_ROM_FAIL;
    for (;;) { /* spin forever */ }
}

/**
 * @brief POST RAM failure: display 0xF5 on LEDs and enter tight write/read
 *        scope-trigger loop on the failing address for board-level servicing.
 * @addr  0x81FA
 */
static void post_ram_fail_scope_loop(volatile uint8_t *fail_addr, uint8_t pattern)
{
    DIAG_LED_SWITCH_REG = LED_POST_RAM_FAIL;
    for (;;) {
        *fail_addr = pattern;
        (void)*fail_addr;
    }
}

/**
 * @brief Walking-1 bit test on RAM probe addresses 0x0000, 0x0001, and 0x4000.
 * @addr  0x8206
 * @return 0 on pass, non-zero XOR mismatch on failure.
 */
static uint8_t post_ram_walking_ones(void)
{
    volatile uint8_t *addrs[3] = {
        (volatile uint8_t *)0x0000,
        (volatile uint8_t *)0x0001,
        (volatile uint8_t *)0x4000
    };

    for (int i = 0; i < 3; i++) *addrs[i] = 0xFFu;

    for (int i = 0; i < 3; i++) {
        uint8_t diff = (uint8_t)(0xFFu ^ *addrs[i]);
        if (diff != 0) return diff;

        for (uint8_t pat = 0x80u; pat != 0; pat >>= 1) {
            *addrs[i] = pat;
            diff = (uint8_t)(pat ^ *addrs[i]);
            if (diff != 0) return diff;
        }
        *addrs[i] = 0x00u;
    }

    /* Verify none of the 3 locations were disturbed */
    for (int i = 0; i < 3; i++) {
        if (*addrs[i] != 0x00u) return *addrs[i];
    }
    return 0;
}

/**
 * @brief 5-pass RAM march test (0xAA -> 0xCC -> 0xF0 -> 0x55 -> 0xAA) over [base, base+len).
 * @addr  0x825A
 * @return 0 on pass, non-zero XOR mismatch on failure.
 */
static uint8_t post_ram_march_test(volatile uint8_t *base, uint16_t len)
{
    static const uint8_t patterns[5] = { 0xAAu, 0xCCu, 0xF0u, 0x55u, 0xAAu };

    for (uint16_t i = 0; i < len; i++) base[i] = patterns[0];

    for (int p = 0; p < 4; p++) {
        for (uint16_t i = 0; i < len; i++) {
            uint8_t diff = (uint8_t)(patterns[p] ^ base[i]);
            if (diff != 0) return diff;
            base[i] = patterns[p + 1];
        }
    }
    for (uint16_t i = 0; i < len; i++) {
        uint8_t diff = (uint8_t)(patterns[4] ^ base[i]);
        if (diff != 0) return diff;
    }
    return 0;
}

/* =========================================================================
 * Reset Entry Point & POST Sequence (0x82EF .. 0x83C4)
 * ========================================================================= */

/**
 * @brief Hardware RESET entry point (vector 0xFFFE = 0x82EF, both banks).
 *
 * Uses a 4-entry ROM return-address table at 0x82E7..0x82EE as a fake stack
 * pointer so POST can call calc_rom_fletcher16(), post_ram_walking_ones(),
 * and post_ram_march_test() before SRAM is verified.
 */
void reset_entry(void)
{
    /* Select Bank 0, assert FPGA PROG (bit 2), then assert system enable (bit 5) */
    SYS_CTRL_BANK_REG = SYS_CTRL_FPGA_PROG;
    SYS_CTRL_BANK_REG = SYS_CTRL_FPGA_PROG | SYS_CTRL_ENABLE;

    EXEC_IRQ_ACK_REG = 0x00u;
    EXEC_INT_REG     = 0x00u;
    /* Direct Page register DP = 0x00 */

    /* --- Step 1: ROM Header & Fletcher-16 Check --- */
    DIAG_LED_SWITCH_REG = LED_POST_ROM_TEST;
    const volatile uint8_t *hdr = (const volatile uint8_t *)0x8000;
    if ((uint8_t)(hdr[4] + hdr[5] + 1u) != 0x00u || hdr[6] != 0xF0u) {
        post_rom_fail_halt();
    }
    uint16_t expected_cksum = *(const volatile uint16_t *)0x8000;
    if (calc_rom_fletcher16() != expected_cksum) {
        post_rom_fail_halt();
    }

    /* --- Step 2: RAM Tests (skipping 0x2BA2..0x2C47 Executive mailbox!) --- */
    DIAG_LED_SWITCH_REG = LED_POST_RAM_TEST;
    if (post_ram_walking_ones() != 0) {
        post_ram_fail_scope_loop((volatile uint8_t *)0x0000, 0xFFu);
    }
    if (post_ram_march_test((volatile uint8_t *)0x2A08, 0x2BA2u - 0x2A08u) != 0) {
        post_ram_fail_scope_loop((volatile uint8_t *)0x2A08, 0xAAu);
    }
    if (post_ram_march_test((volatile uint8_t *)0x2C48, 0x5FFFu - 0x2C48u) != 0) {
        post_ram_fail_scope_loop((volatile uint8_t *)0x2C48, 0xAAu);
    }

    /* --- Step 3: Initialize Stack (S = 0x5FDF) & Copy Cross-Bank Tables --- */
    /* Copy Bank 0 far-call table (40 entries = 0x3C words) -> 0x3FCF */
    SYS_CTRL_BANK_REG &= (uint8_t)~SYS_CTRL_ROM_BANK1;
    word_copy((const uint16_t *)0x8030, (uint16_t *)0x3FCF, 0x003Cu);

    /* Switch to Bank 1 and copy Bank 1 far-call table -> 0x4047 */
    SYS_CTRL_BANK_REG |= SYS_CTRL_ROM_BANK1;
    word_copy((const uint16_t *)0x8030, (uint16_t *)0x4047, 0x003Cu);

    /* Jump into Bank 1 C entry point acqm_main(0) */
    acqm_main(0);
}

/* =========================================================================
 * Xilinx XC2018 FPGA Bitstream Loader (Bank 0 @ 0x90EC)
 * ========================================================================= */

/**
 * @brief Serially shifts the 2,250-byte (18,000-bit) Xilinx XC2018 LCA
 *        configuration bitstream from Bank 0 ROM (0xF720..0xFFE9) LSB-first
 *        into ACQ_STATUS_FPGA_REG (0x6000), then clears SYS_CTRL_FPGA_PROG
 *        (bit 2 of 0x6830) to start the FPGA.
 * @addr  Bank 0 @ 0x90EC (far-call ID 6)
 */
void load_fpga_bitstream(void)
{
    const uint8_t *p = FPGA_BITSTREAM_ROM_ADDR;
    for (uint16_t i = 0; i < FPGA_BITSTREAM_SIZE; i++) {
        uint8_t byte = *p++;
        for (uint8_t bit = 0; bit < 8; bit++) {
            ACQ_STATUS_FPGA_REG = byte; /* Hardware latches bit 0 on write strobe */
            byte >>= 1;
        }
    }
    /* Release FPGA configuration mode -> enter normal run mode */
    SYS_CTRL_BANK_REG &= (uint8_t)~SYS_CTRL_FPGA_PROG;
}
