#ifndef TEK11801_BOARD_ACQM_H
#define TEK11801_BOARD_ACQM_H

#include <stdint.h>
#include <stdbool.h>
#include "cpu_6809.h"
#include "ipc_bus.h"

/* ============================================================================
 * Acquisition MPU (ACQM, Board A25) — Motorola MC6809
 * 64 KiB EPROM (2 x 32 KiB banks at 0x8000..0xFFFF via 0x6830 bit 7)
 * 24 KiB RAM (0x0000..0x5FFF), MMIO (0x6000..0x7FFF)
 * ============================================================================ */

#define ACQM_RAM_SIZE   (24 * 1024)   /* 0x0000..0x5FFF */
#define ACQM_ROM_SIZE   (64 * 1024)   /* 2 x 32 KiB banks */
#define ACQM_EEPROM_LEN 64            /* 64 x 16-bit words (NMC9346) */

typedef struct {
    uint16_t words[ACQM_EEPROM_LEN];
    uint8_t  cs, sk, di, oe;
    uint8_t  prev_sk;
    uint32_t shift_in;
    int      bits_in;
    uint16_t shift_out;
    int      bits_out;
    bool     reading;
} nmc9346_t;

typedef struct {
    m6809_cpu_t cpu;
    uint8_t     ram[ACQM_RAM_SIZE];
    uint8_t     rom[ACQM_ROM_SIZE];
    bool        rom_loaded;

    /* Key MMIO state */
    uint8_t     sys_ctrl_bank;    /* 0x6830: bit 7 = ROM bank, bit 2 = FPGA PROG */
    uint8_t     diag_led;         /* 0x6810 write (active-low LEDs) */
    uint8_t     jumpers;          /* 0x6810 read (active-low jumpers; 0xFF = none) */
    uint8_t     board_ctrl_6820;  /* 0x6820 */
    uint8_t     acq_status;       /* 0x6000 read */
    uint8_t     acq_ctrl;         /* 0x6008 */
    uint8_t     meas_trans_cnt;   /* 0x6004 */
    uint16_t    wfm_addr_a;       /* 0x600C */
    uint16_t    wfm_addr_b;       /* 0x600E */
    uint8_t     dot_filter_slope; /* 0x6C30 */
    uint8_t     input_mux_gain;   /* 0x7004 */
    uint8_t     misc_analog_ctrl; /* 0x7008 */
    uint8_t     diag_adc_mux;     /* 0x700C */
    uint8_t     diag_adc_val;     /* 0x7000 read */
    bool        diag_adc_ready;   /* 0x7010 bit 0 */
    uint16_t    head_ctrl3_dac[4];/* 0x7010..0x7017 write: 4x 12-bit Head Cntrl Func 3 DACs */
    uint16_t    var_gain_dac[2];  /* 0x7018, 0x701A */
    uint8_t     dac_regs[32];     /* 0x7400..0x741F */
    uint16_t    sig_offs_dac[2];  /* Latched 14-bit Signal Offset DACs (0x740D/0x7411) */
    uint16_t    comp_ref_dac[2];  /* Latched 14-bit Comparator Ref DACs (0x7415/0x7419) */

    /* Acquisition & Measurement Engine state (Ch A = 0, Ch B = 1) */
    uint16_t    wfm_ram_idx;      /* Waveform RAM write index (reset by 0x6C50) */
    uint8_t     meas_comp_raw[2]; /* Raw comparator output per channel */
    uint8_t     meas_filter_out[2];/* Dot-filter output per channel */
    uint8_t     meas_filter_streak[2];
    bool        meas_filter_init[2];
    uint8_t     meas_trans_seen[2];

    /* Periodic FIRQ timer (~120 Hz at 2 MHz E-clock) */
    uint32_t    firq_cycle_acc;
    uint64_t    firq_last_count;

    /* Xilinx XC2018 FPGA bitstream loader stats */
    uint32_t    fpga_bits_loaded;
    bool        fpga_configured;

    /* 2x Sampling Head Microwire EEPROMs (NMC9306/9346) */
    nmc9346_t   eeprom[2];

    /* Diagnostic LED history & milestones */
    uint8_t     led_history[64];
    uint32_t    led_history_len;
    bool        passed_rom_post;
    bool        passed_ram_post;
    bool        reached_main;

    ipc_bus_t  *ipc;
} board_acqm_t;

void board_acqm_init(board_acqm_t *acqm, ipc_bus_t *ipc);
int  board_acqm_load_rom(board_acqm_t *acqm, const char *rom_path);
void board_acqm_reset(board_acqm_t *acqm);
int  board_acqm_step(board_acqm_t *acqm, int max_cycles);
void board_acqm_trigger_exec_irq(board_acqm_t *acqm);

#endif /* TEK11801_BOARD_ACQM_H */
