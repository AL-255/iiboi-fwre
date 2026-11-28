/**
 * @file hw_regs.h
 * @brief Tektronix 11801 Acquisition MPU (ACQM, Board A25) Hardware & Memory Map
 *
 * CPU: Motorola MC6809 (big-endian, 8-bit bus)
 * ROM: 64 KiB EPROM (160-4288-05, A25U611), banked as 2 x 32 KiB at 0x8000..0xFFFF
 * RAM: 24 KiB contiguous (0x0000..0x5FFF): Waveform/Dual-Port + Mailbox + Private SRAM
 * MMIO: 0x6000..0x7FFF (accessed via ROM pointer tables at Bank 0 $F336 / Bank 1 $EE18)
 */

#ifndef ACQM_HW_REGS_H
#define ACQM_HW_REGS_H

#include <stdint.h>

/* =========================================================================
 * MMIO Peripheral Registers (0x6000 .. 0x7FFF)
 * ========================================================================= */

/* --- Acquisition Status, Control & Waveform Counters (0x6000..0x600F) --- */
#define ACQ_STATUS_FPGA_REG     (*(volatile uint8_t  *)0x6000) /* R: IRQ/Acq/Sem status; W: Xilinx XC2018 serial bitstream */
#define MEAS_TRANS_CNT_REG      (*(volatile uint8_t  *)0x6004) /* R/W: Transition count (inverted 4-bit nibbles, ChA[3:0], ChB[7:4]) */
#define ACQ_CTRL_REG            (*(volatile uint8_t  *)0x6008) /* R/W: Acquisition & strobe enable bitfield */
#define WFM_ADDR_CTR_A          (*(volatile uint16_t *)0x600C) /* R: Channel A 16-bit waveform address/dot counter */
#define WFM_ADDR_CTR_B          (*(volatile uint16_t *)0x600E) /* R: Channel B 16-bit waveform address/dot counter */

/* ACQ_STATUS_FPGA_REG (0x6000) read bits */
#define ACQ_STAT_DPRAM_BUSY     0x80u /* Executive dual-port semaphore busy */
#define ACQ_STAT_EXEC_IRQ       0x40u /* Executive/TBC interrupt pending */
#define ACQ_STAT_CHA_DONE       0x20u /* Channel A acquisition complete */
#define ACQ_STAT_CHB_DONE       0x10u /* Channel B acquisition complete */

/* ACQ_CTRL_REG (0x6008) bits */
#define ACQ_CTRL_MEAS_CFG_MASK  0xC0u /* Measurement system config bits [7:6] */
#define ACQ_CTRL_CHA_STROBE_EN  0x20u /* Channel A strobe/acquisition enable */
#define ACQ_CTRL_CHB_STROBE_EN  0x10u /* Channel B strobe/acquisition enable */
#define ACQ_CTRL_CHA_ARM        0x02u /* Channel A arm */
#define ACQ_CTRL_CHB_ARM        0x01u /* Channel B arm */

/* --- Board Control, LEDs, Jumpers & Sampling Head EEPROM (0x6800..0x683F) --- */
#define EEPROM_BASE_ADDR        ((volatile uint8_t   *)0x6800) /* Head 0 = $6800..$6803, Head 1 = $6804..$6807 */
#define EEPROM_HEAD1_CS         (*(volatile uint8_t  *)0x6800) /* W: CS; R bit 0 = Head 1 DO, bit 1 = Head 2 DO */
#define EEPROM_HEAD1_SK         (*(volatile uint8_t  *)0x6801) /* W: Serial Clock (SK) */
#define EEPROM_HEAD1_DI         (*(volatile uint8_t  *)0x6802) /* W: Serial Data In (DI) */
#define EEPROM_HEAD1_OE         (*(volatile uint8_t  *)0x6803) /* W: Direction / Output Enable */
#define EEPROM_HEAD2_CS         (*(volatile uint8_t  *)0x6804) /* W: Head 2 CS */
#define EEPROM_HEAD2_SK         (*(volatile uint8_t  *)0x6805) /* W: Head 2 SK */
#define EEPROM_HEAD2_DI         (*(volatile uint8_t  *)0x6806) /* W: Head 2 DI */
#define EEPROM_HEAD2_OE         (*(volatile uint8_t  *)0x6807) /* W: Head 2 OE */

#define DIAG_LED_SWITCH_REG     (*(volatile uint8_t  *)0x6810) /* W: 8 active-low LEDs; R: active-low jumpers & head sense */
#define BOARD_CTRL_6820         (*(volatile uint8_t  *)0x6820) /* R/W: Auxiliary board control */
#define SYS_CTRL_BANK_REG       (*(volatile uint8_t  *)0x6830) /* R/W: System control & ROM bank select */

/* DIAG_LED_SWITCH_REG (0x6810) active-low POST / status LED codes (write) */
#define LED_POST_ROM_TEST       0xFAu /* Starting ROM header & Fletcher-16 checksum */
#define LED_POST_RAM_TEST       0xF9u /* Starting RAM walking-1 & march tests */
#define LED_POST_EXEC_SYNC      0xF8u /* Waiting for Executive boot handshake */
#define LED_POST_ROM_FAIL       0xF6u /* Halted: ROM header or Fletcher-16 failure */
#define LED_POST_RAM_FAIL       0xF5u /* Halted: RAM test failure (enters scope loop) */
#define LED_POST_SYNC_FAIL      0xF3u /* Halted: Executive handshake magic mismatch */
#define LED_POST_SYNC_ERR_F0    0xF0u /* Handshake bus error */
#define LED_POST_SYNC_ERR_E0    0xE0u /* Handshake Executive 0xDCFE error */
#define LED_DIAG_RUNNING        0xFBu /* Diagnostic test currently executing */
#define LED_ALL_OFF             0xFFu /* All LEDs off (POST passed / idle) */
#define LED_ALL_ON              0x00u /* All LEDs on (fatal blink trap) */

/* DIAG_LED_SWITCH_REG (0x6810) read bits (active-low -> invert before masking) */
#define SW_BYPASS_EXEC_JUMPER   0x01u /* Bit 0: Bypass Executive handshake / standalone */
#define SW_BURNIN_ACK_JUMPER    0x02u /* Bit 1: Burn-in mode interrupt ack */
#define SW_BURNIN_MODE_JUMPER   0x08u /* Bit 3: Enter continuous RAM/board burn-in loop */
#define SW_HEAD_SENSE_MASK      0xF0u /* Bits 7:4: Sampling head presence sense lines */

/* SYS_CTRL_BANK_REG (0x6830) bits */
#define SYS_CTRL_ROM_BANK1      0x80u /* 0 = Bank 0 (0x0000..0x7FFF), 1 = Bank 1 (0x8000..0xFFFF) */
#define SYS_CTRL_ENABLE         0x20u /* System enable (set at reset) */
#define SYS_CTRL_CHB_IRQ_EN     0x10u /* Channel B acquisition IRQ active/enable */
#define SYS_CTRL_CHA_IRQ_EN     0x08u /* Channel A acquisition IRQ active/enable */
#define SYS_CTRL_FPGA_PROG      0x04u /* Xilinx XC2018 FPGA config mode (1=load, 0=run) */
#define SYS_CTRL_BURNIN_BIT     0x02u /* Cleared in burn-in mode */

/* --- Interrupts, Measurement Filter & Strobe Control (0x6C00..0x6C7F) --- */
#define EXEC_IRQ_ACK_REG        (*(volatile uint8_t  *)0x6C00) /* W: Write 1 to clear incoming TBC/Executive IRQ (raised by TBC write to 0x30200) */
#define EXEC_INT_REG            (*(volatile uint8_t  *)0x6C10) /* W: Clears TBC arbiter 0x30202 bit 0 (active-low) & asserts TBC INT2 */
#define MEAS_CTRL_6C20          (*(volatile uint8_t  *)0x6C20) /* W: Measurement control */
#define DOT_FILTER_SLOPE_REG    (*(volatile uint8_t  *)0x6C30) /* W: Dot filter & slope (shadowed in $41D3) */
#define STROBE_CTRL_6C40        (*(volatile uint8_t  *)0x6C40) /* W: Strobe control 0 */
#define STROBE_CTRL_6C50        (*(volatile uint8_t  *)0x6C50) /* W: Strobe control 1 */
#define CHB_ACQ_CLR_REG         (*(volatile uint8_t  *)0x6C60) /* W: Write 1 to clear Ch B acquisition done */
#define CHA_ACQ_CLR_REG         (*(volatile uint8_t  *)0x6C70) /* W: Write 1 to clear Ch A acquisition done */

/* --- Analog Signal Path, Diagnostic ADC & Gain DACs (0x7000..0x701F) --- */
#define DIAG_ADC_DATA_START     (*(volatile uint8_t  *)0x7000) /* W 1: start conversion; R: 8-bit ADC result */
#define INPUT_MUX_GAIN_REG      (*(volatile uint8_t  *)0x7004) /* R/W: Ch A[5:3]/Ch B[2:0] input mux + attenuator[7:6] */
#define MISC_ANALOG_CTRL_REG    (*(volatile uint8_t  *)0x7008) /* R/W: Misc analog / cal reference switches */
#define DIAG_ADC_MUX_REG        (*(volatile uint8_t  *)0x700C) /* W: Diagnostic ADC input channel select */
#define DIAG_ADC_STATUS_REG     (*(volatile uint8_t  *)0x7010) /* R: Bit 0 = Diagnostic ADC conversion ready */
#define VAR_GAIN_DAC_A          (*(volatile uint16_t *)0x7018) /* W: Ch A 16-bit Variable Gain DAC */
#define VAR_GAIN_DAC_B          (*(volatile uint16_t *)0x701A) /* W: Ch B 16-bit Variable Gain DAC */

/* --- Sampling Head & Comparator/Offset DACs (0x7400..0x741F) --- */
#define DAC_MUX_BASE            ((volatile uint8_t   *)0x7400) /* W: $7400 + offset DAC mux/control */
#define DAC_COMP_REF_A_DATA     (*(volatile uint16_t *)0x740D) /* W: Ch A 16-bit DAC data (+2 = $740F trigger) */
#define DAC_COMP_REF_A_TRIG     (*(volatile uint8_t  *)0x740F)
#define DAC_COMP_REF_B_DATA     (*(volatile uint16_t *)0x7411) /* W: Ch B 16-bit DAC data (+2 = $7413 trigger) */
#define DAC_COMP_REF_B_TRIG     (*(volatile uint8_t  *)0x7413)
#define DAC_SIG_OFFS_A_DATA     (*(volatile uint16_t *)0x7415) /* W: Ch A Signal Offset DAC (+2 = $7417 trigger) */
#define DAC_SIG_OFFS_A_TRIG     (*(volatile uint8_t  *)0x7417)
#define DAC_SIG_OFFS_B_DATA     (*(volatile uint16_t *)0x7419) /* W: Ch B Signal Offset DAC (+2 = $741B trigger) */
#define DAC_SIG_OFFS_B_TRIG     (*(volatile uint8_t  *)0x741B)

/* =========================================================================
 * Dual-Port Shared RAM & Executive/TBC IPC Mailbox (0x2A5C .. 0x2C47)
 * Mapped into TBC Bank 0 physical window 0x20000..0x23FFF (16 KiB).
 * ========================================================================= */

typedef struct {
    uint8_t  ch_state[4];       /* 0x2A5C..0x2A5F: Acquisition channel state */
    uint8_t  head_status_delta; /* 0x2A60: Changed sampling head sense bits (XOR) */
    uint8_t  head_status_cur;   /* 0x2A61: Debounced sampling head sense bits */
    uint16_t cha_wfm_count_le;  /* 0x2A62: Channel A acquired dot count (little-endian for 80286) */
    uint16_t chb_wfm_count_le;  /* 0x2A64: Channel B acquired dot count (little-endian for 80286) */
    uint8_t  head1_eeprom[148]; /* 0x2A66..0x2AF9: Sampling Head 1 (Ch 1/2) EEPROM image */
    uint8_t  head2_eeprom[148]; /* 0x2AFA..0x2B8D: Sampling Head 2 (Ch 3/4) EEPROM image */
    uint32_t err_word0;         /* 0x2B8E..0x2B91: Global error/status word */
    uint32_t ch_err_words[4];   /* 0x2B92..0x2BA1: Per-channel error/status words */
    uint16_t status_flags;      /* 0x2BA2..0x2BA3: ACQM->Exec status flags / boot magic (0x3412/0xDCFE) */
    uint8_t  rx_cmd_pending;    /* 0x2BA4: Exec->ACQM command pending flag (cleared by ACQM) */
    uint8_t  rx_cmd_tag;        /* 0x2BA5: Active command tag copy */
    uint8_t  tx_msg_ready;      /* 0x2BA6: ACQM->Exec outgoing message type (0 = buffer free) */
    uint8_t  exec_irq_pending;  /* 0x2BA7: Bit 0 = pulse EXEC_INT_REG when DPRAM free */
    uint16_t rx_payload[16];    /* 0x2BA8..0x2BC7: Exec->ACQM incoming command buffer (32 B) */
    uint16_t tx_payload[64];    /* 0x2BC8..0x2C47: ACQM->Exec outgoing message buffer (128 B) */
} acqm_shared_mailbox_t;

#define ACQM_MAILBOX            ((volatile acqm_shared_mailbox_t *)0x2A5C)

/* =========================================================================
 * Cross-Bank Far-Call Table & Banking Globals (Private SRAM)
 * ========================================================================= */

typedef struct {
    uint16_t addr;              /* Target address in 0x8000..0xFFFF */
    uint8_t  bank;              /* 0x00 = Bank 0, 0x80 = Bank 1 */
} far_call_entry_t;

#define FAR_CALL_TABLE          ((far_call_entry_t *)0x3FCF) /* 80 entries: 0..39 Bank 0, 40..79 Bank 1 */
#define BANK_STACK_PTR          (*(volatile uint16_t *)0x3F7C) /* Dedicated bank-call stack (init 0x3CE0) */
#define CUR_ROM_BANK_SHADOW     (*(volatile uint8_t  *)0x41EF) /* Shadow of SYS_CTRL_BANK_REG bit 7 */
#define LED_SHADOW              (*(volatile uint8_t  *)0x3F80) /* Shadow of DIAG_LED_SWITCH_REG */
#define DOT_FILTER_SHADOW       (*(volatile uint8_t  *)0x41D3) /* Shadow of DOT_FILTER_SLOPE_REG */

/* Executive IPC command dispatch tables (initialized by Bank 0 0x9130) */
#define IPC_CMD_WORD_COUNTS     ((uint8_t  *)0x3F85) /* Word count per opcode [1..59] */
#define IPC_CMD_HANDLERS        ((void (**) (void *))0x40DF) /* Function pointer per opcode [1..59] */
#define IPC_RX_LOCAL_BUF        ((uint16_t *)0x3C5A) /* Byte-swapped local copy of incoming command */

/* Bank 1 mode & diagnostic control globals */
#define ACQM_OPERATING_MODE     (*(volatile uint8_t  *)0x45CB) /* 0=wait, 1=POST, 2=ExtDiag, 0xFF=Normal */
#define DIAG_RESULT_TABLE       ((uint8_t  *)0x427D) /* 64 x 13-byte diagnostic result records */

/* =========================================================================
 * Additional Private SRAM Globals & Calibration State (Bank 0 / Bank 1)
 * ========================================================================= */

#define HEAD_SENSE_SHADOW       ((volatile uint8_t  *)0x3C4A) /* 4 x 4-byte head sense descriptor table */
#define CAL_CH_STATE_ARR        ((volatile uint8_t  *)0x3C7A) /* Per-channel calibration state machine */
#define IPC_RX_CMD_COUNT        (*(volatile uint16_t *)0x3CF2) /* Received Executive command counter */
#define EXEC_INT_ENABLE_MASK    (*(volatile uint16_t *)0x3D75) /* Executive interrupt enable bitmask */
#define DOT_FILTER_DELAY_TBL    ((volatile uint8_t  *)0x3F7E) /* Per-channel dot-filter pipeline delay [2] */
#define CAL_CH_PTR_ARR          ((volatile uint16_t *)0x3FCB) /* Calibration channel descriptor pointers */
#define INTERLEAVE_MODE         (*(volatile uint8_t  *)0x40BF) /* 0x80=A->B, 0x40=B->A interleave */
#define PENDING_STATUS_WORD     (*(volatile uint16_t *)0x40DC) /* Pending status bits merged into $2BA2 */
#define HEAD_SENSE_DEBOUNCED    (*(volatile uint8_t  *)0x4168) /* Debounced sampling head sense */
#define HEAD_SENSE_PREV         (*(volatile uint8_t  *)0x4169) /* Previous head sense for edge detect */
#define DIAG_ABORT_FLAG         (*(volatile uint8_t  *)0x4198) /* Diagnostic abort/stop flag */
#define CAL_GAIN_CFG_ARR        ((volatile uint16_t *)0x41CC) /* Gain calibration config array */
#define TIMER_TICK_COUNT        (*(volatile uint16_t *)0x41D0) /* 16-bit IRQ timer tick counter */
#define ACQ_DONE_FLAGS          (*(volatile uint8_t  *)0x41D4) /* Bit 0=Ch A done, Bit 1=Ch B done */
#define BYPASS_EXEC_FLAG        (*(volatile uint8_t  *)0x4213) /* Active-low jumper bit 0 of $6810 */
#define CAL_OSCOR_CFG_ARR       ((volatile uint16_t *)0x4222) /* Offset correction cal config */
#define CAL_COMPREF_CFG_ARR     ((volatile uint16_t *)0x4226) /* Comparator reference cal config */
#define DIAG_SEND_TREE_REQ      (*(volatile uint8_t  *)0x427C) /* Request to transmit diag tree */
#define DIAG_RUN_TEST_REQ       (*(volatile uint8_t  *)0x45CD) /* Request to run selected diag test */
#define BURNIN_MODE_FLAG        (*(volatile uint8_t  *)0x45D2) /* Active-low jumper bit 3 of $6810 */
#define BOOT_IRQ_SEEN           (*(volatile uint8_t  *)0x45D3) /* Set by boot_handshake_irq_isr ($8D12) */
#define DIAG_SEND_FRU_REQ       (*(volatile uint8_t  *)0x45D4) /* Request to transmit failing FRUs */

/* Calibration data structure per acquisition channel (Ch A = 0, Ch B = 1) */
typedef struct {
    int16_t  comp_intcpt[2];    /* Comparator reference intercept [POS, NEG] */
    float    comp_slope[2];     /* Comparator reference slope [POS, NEG] */
    int16_t  x2_sig_intcpt;     /* Signal offset x2 intercept */
    float    x2_sig_slope;      /* Signal offset x2 slope */
    int16_t  x20_sig_intcpt;    /* Signal offset x20 intercept */
    float    x20_sig_slope;     /* Signal offset x20 slope */
    int16_t  x2_oscor_zero[6];  /* Offset correction zero codes (x2, 6 stages) */
    int16_t  x20_oscor_zero[6]; /* Offset correction zero codes (x20, 6 stages) */
    float    x2_net_gain[4];    /* Net gain factors (x2: nominal 1, 2, 6.667, 10) */
    float    x20_net_gain[4];   /* Net gain factors (x20: nominal 10, 20, 66.67, 100) */
} acqm_cal_channel_t;

/* Cross-bank far-call trampoline (0x80A8, identical in both banks) */
extern uint16_t far_call(uint16_t func_id, uint8_t has_arg, uint16_t arg1);

#endif /* ACQM_HW_REGS_H */
