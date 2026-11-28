/**
 * @file hw_regs.h
 * @brief Hardware Register Definitions for the Tektronix 11801 Time Base Controller (TBC)
 *
 * Target CPU: Intel 80186 (16-bit data bus, 20-bit physical address space, Real Mode)
 * Firmware:   firmware/tbc_80186.bin (256 KiB: U300/U310 at 0xC0000..0xDFFFF,
 *                                     U400/U410 at 0xE0000..0xFFFFF)
 *
 * Chip-Select Configuration (programmed at reset in FFC0:0005..FFC0:0027):
 *   - UMCS (0xFFA0) = 0xC03C -> 256 KiB ROM  @ 0xC0000..0xFFFFF (0 WS, ignore READY)
 *   - LMCS (0xFFA2) = 0x1FFC -> 128 KiB SRAM @ 0x00000..0x1FFFF (0 WS, ignore READY)
 *   - PACS (0xFFA4) = 0x303E -> PCS0..PCS6   @ 0x30000..0x3037F (Memory space, 2 WS)
 *   - MMCS (0xFFA6) = 0x39F8 -> MCS0..MCS3   @ 0x38000..0x3FFFF (0 WS, external READY)
 *   - MPCS (0xFFA8) = 0x84F9 -> 32 KiB total MCS (4 x 8 KiB), PCS in Memory space,
 *                               PCS5/PCS6 enabled, 1 WS
 *   - RELREG (0xFFFE) = 0x337F -> 80186 Internal PCB relocated to Memory Space
 *                                 at 0x37F00..0x37FFF (segment 0x37F0:0000).
 */

#ifndef TBC_HW_REGS_H
#define TBC_HW_REGS_H

#include <stdint.h>

/* ============================================================================
 * Physical Memory Map Base Addresses (80186 Real Mode Segment:Offset)
 * ============================================================================ */

#define TBC_IVT_BASE            0x00000UL  /* 0000:0000 - Interrupt Vector Table & handoff */
#define TBC_POST_STATUS_BASE    0x00080UL  /* 0008:0000 - 34-byte POST/slot status block */
#define TBC_DATA_RAM_BASE       0x00100UL  /* 0010:0000 - C DGROUP (DS=0x0010) */
#define TBC_CAL_NVRAM_BASE      0x1EFB0UL  /* 1EFB:0000 - Calibration constants struct */
#define TBC_HANDOFF_MAGIC_BASE  0x1FFF0UL  /* 1FFF:0000 - Upper->Lower FW handoff magic */

#define TBC_SHM_BANK0_BASE      0x20000UL  /* 2000:0000 - Acquisition Shared Memory Bank 0 */
#define TBC_SHM_BANK1_BASE      0x24000UL  /* 2400:0000 - Acquisition Shared Memory Bank 1 */
#define TBC_CORCT_RAM_BASE      0x28000UL  /* 2800:0000 - Pipeline / Correction Table / Head RAM */

#define TBC_PCS_BASE            0x30000UL  /* 3000:0000 - PCS0..PCS6 Memory-Mapped I/O */
#define TBC_PCB_BASE            0x37F00UL  /* 37F0:0000 - Relocated 80186 Peripheral Control Block */
#define TBC_EXEC_FIFO_BASE      0x38000UL  /* 3800:0000 - MCS0/MCS1: Executive Processor Interface */
#define TBC_MCS2_BASE           0x3C000UL  /* 3C00:0000 - MCS2/MCS3: Auxiliary / Loopback / Test */

#define TBC_MCU_SHM_BASE        0x40000UL  /* 4000:0000 - MCU A..D Shared Waveform Memory (32 banks) */
#define TBC_ROM_OPER_BASE       0xC0000UL  /* C000:0000 - Lower 128 KiB ROM (U300/U310, Operational) */
#define TBC_ROM_DIAG_BASE       0xE0000UL  /* E000:0000 - Upper 128 KiB ROM (U400/U410, Boot/Diag) */

/* ============================================================================
 * 80186 Relocated Peripheral Control Block (PCB) at 37F0:0000 (0x37F00)
 * ============================================================================ */

typedef struct {
    volatile uint16_t reserved_00[0x11]; /* 0x00..0x21 */
    volatile uint16_t eoi;               /* 0x22: End-of-Interrupt (write 0x8000 for non-specific) */
    volatile uint16_t poll;              /* 0x24: Poll register */
    volatile uint16_t pollsts;           /* 0x26: Poll status */
    volatile uint16_t imask;             /* 0x28: Interrupt Mask (1=masked; bit 4=INT0, bit 5=INT1) */
    volatile uint16_t primsk;            /* 0x2A: Priority Mask (7 = accept all priorities 0..7) */
    volatile uint16_t insrv;             /* 0x2C: In-Service register */
    volatile uint16_t reqst;             /* 0x2E: Interrupt Request register (bit 0 = TMR, driven by intsts[2:0] != 0) */
    volatile uint16_t intsts;            /* 0x30: Interrupt Status (bits [2:0] = T0..T2; writing non-zero drives reqst bit 0) */
    volatile uint16_t tcucon;            /* 0x32: Timer Control Unit interrupt control */
    volatile uint16_t dma0con;           /* 0x34: DMA Channel 0 interrupt control */
    volatile uint16_t dma1con;           /* 0x36: DMA Channel 1 interrupt control */
    volatile uint16_t i0con;             /* 0x38: INT0 control */
    volatile uint16_t i1con;             /* 0x3A: INT1 control */
    volatile uint16_t i2con;             /* 0x3C: INT2 control (priority 4 in operational FW) */
    volatile uint16_t i3con;             /* 0x3E: INT3 control (priority 4 in operational FW) */
    volatile uint16_t reserved_40[0x08]; /* 0x40..0x4F */

    /* Timer 0 (0x50..0x56): External Strobe / VCO Pulse Counter */
    volatile uint16_t t0cnt;             /* 0x50: Timer 0 Count */
    volatile uint16_t t0cmpa;            /* 0x52: Timer 0 Max Count Compare A */
    volatile uint16_t t0cmpb;            /* 0x54: Timer 0 Max Count Compare B */
    volatile uint16_t t0con;             /* 0x56: Timer 0 Mode/Control (0x4004/0xC005/0xE006) */

    /* Timer 1 (0x58..0x5E): Strobe / Calibration Measurement Gate Timer */
    volatile uint16_t t1cnt;             /* 0x58: Timer 1 Count */
    volatile uint16_t t1cmpa;            /* 0x5A: Timer 1 Max Count Compare A */
    volatile uint16_t t1cmpb;            /* 0x5C: Timer 1 Max Count Compare B */
    volatile uint16_t t1con;             /* 0x5E: Timer 1 Mode/Control */

    /* Timer 2 (0x60..0x66): RTOS 10 ms (100 Hz) System Tick Timer */
    volatile uint16_t t2cnt;             /* 0x60: Timer 2 Count */
    volatile uint16_t t2cmpa;            /* 0x62: Timer 2 Max Count Compare A */
    volatile uint16_t reserved_64;       /* 0x64 */
    volatile uint16_t t2con;             /* 0x66: Timer 2 Mode/Control */

    volatile uint16_t reserved_68[0x1C]; /* 0x68..0x9F */

    /* Chip-Select Unit (0xA0..0xA8) */
    volatile uint16_t umcs;              /* 0xA0: Upper Memory Chip Select (0xC03C) */
    volatile uint16_t lmcs;              /* 0xA2: Lower Memory Chip Select (0x1FFC) */
    volatile uint16_t pacs;              /* 0xA4: Peripheral Chip Select (0x303E) */
    volatile uint16_t mmcs;              /* 0xA6: Midrange Memory Chip Select (0x39F8) */
    volatile uint16_t mpcs;              /* 0xA8: MCS/PCS Auxiliary Control (0x84F9) */

    volatile uint16_t reserved_AA[0x0B]; /* 0xAA..0xBF */

    /* DMA Channel 0 (0xC0..0xCA): Executive Interface RX (0x38000 -> TBC RAM ring) */
    volatile uint16_t d0srcl;            /* 0xC0: DMA0 Source Pointer Low (0x8000) */
    volatile uint16_t d0srch;            /* 0xC2: DMA0 Source Pointer High (0x0003 -> 0x38000) */
    volatile uint16_t d0dstl;            /* 0xC4: DMA0 Destination Pointer Low */
    volatile uint16_t d0dsth;            /* 0xC6: DMA0 Destination Pointer High */
    volatile uint16_t d0tc;              /* 0xC8: DMA0 Transfer Count (10 words/msg) */
    volatile uint16_t d0con;             /* 0xCA: DMA0 Control (0xB747 oper / 0xBF67 diag) */

    volatile uint16_t reserved_CC[0x02]; /* 0xCC..0xCF */

    /* DMA Channel 1 (0xD0..0xDA): Executive Interface TX (TBC RAM -> 0x38000/0x38002) */
    volatile uint16_t d1srcl;            /* 0xD0: DMA1 Source Pointer Low */
    volatile uint16_t d1srch;            /* 0xD2: DMA1 Source Pointer High */
    volatile uint16_t d1dstl;            /* 0xD4: DMA1 Destination Pointer Low */
    volatile uint16_t d1dsth;            /* 0xD6: DMA1 Destination Pointer High */
    volatile uint16_t d1tc;              /* 0xD8: DMA1 Transfer Count */
    volatile uint16_t d1con;             /* 0xDA: DMA1 Control (0xB787 oper / 0xB687 diag) */

    volatile uint16_t reserved_DC[0x11]; /* 0xDC..0xFD */
    volatile uint16_t relreg;            /* 0xFE: Relocation Register (0x337F) */
} i80186_pcb_t;

/* 80186 DMA Control Word Flags */
#define DMA_CON_EXEC_RX_OPER    0xB747U  /* Mem->Mem, dst inc, src fixed, TC, INT, src-sync, word, START */
#define DMA_CON_EXEC_RX_DIAG    0xBF67U  /* Same + high priority / continuous */
#define DMA_CON_EXEC_TX_OPER    0xB787U  /* Mem->Mem, src inc, dst fixed, TC, INT, dst-sync, word, START */
#define DMA_CON_EXEC_TX_DIAG    0xB687U  /* Mem->Mem, src inc, dst fixed, TC, no-INT, dst-sync, word, START */
#define PCB_EOI_NONSPECIFIC     0x8000U

/* Verified Intel 80186 PCB & Exception Semantics (proven by TBC POST #3 E733):
 *   - Writing non-zero bits [2:0] to INTSTS (0x30) drives REQST (0x2E) bit 0 (TMR).
 *   - DIV/IDIV INT 0 pushes next-instruction IP (trap semantics).
 *   - Undefined opcode 0x63 raises INT 6 (#UD).
 */
#define PCB_REQST_TMR           0x0001U  /* REQST (0x2E) bit 0: Timer interrupt request */
#define PCB_INTSTS_TMR_MASK     0x0007U  /* INTSTS (0x30) bits [2:0]: T0/T1/T2 pending */

/* ============================================================================
 * TBC Board Memory-Mapped I/O Registers at 3000:0000 (0x30000, PCS0..PCS6)
 * ============================================================================ */

typedef struct {
    volatile uint16_t strobe_latch_00;   /* 0x00: Strobe/Delay trigger latch / dummy read target */
    volatile uint16_t reg_02;            /* 0x02: Auxiliary hardware register */
    volatile uint16_t reg_04;            /* 0x04: Auxiliary hardware register */
    volatile uint16_t reg_06;            /* 0x06: Auxiliary hardware register */
    volatile uint16_t reserved_08[4];    /* 0x08..0x0F */

    /* 0x10: Executive Interface & ADC Status/Control Register
     *   Read:
     *     bit  9 (0x0200): RX_DRQ        — DMA0 request status (cleared by reading 0x38000)
     *     bit 10 (0x0400): EXEC_TX_READY — Executive TX FIFO ready / space available
     *     bit 11 (0x0800): TX_DRQ        — DMA1 request status (cleared by reading 0x3001E)
     *     bit 12 (0x1000): ADC_BUSY      — Calibration/Sense 10-bit ADC busy (0=done)
     *     bits [7:0]     : Loopback / control readback
     *   Write:
     *     bit  4 (0x0010): LOOPBACK_EN   — 1 = local POST loopback, 0 = live EXP<->TBC IBCS
     *     bits [6:5]     : Loopback FIFO/DRQ latch reset strobes (0x30/0x50 -> 0x10)
     *     0x000E         : TX_START — start live DMA1/word Executive TX to 0x38000..0x3BFFE
     *     0x000F         : TX_COMMIT — commit TX message, followed by dummy write 0 to 0x38000
     *                      (asserts TBC->EXP IRQ without pushing the dummy 0)
     */
    volatile uint16_t exec_ctrl_sts;     /* 0x10 */

    /* 0x12: Strobe/Trigger Arm Control (written with 0x0003 to arm) */
    volatile uint16_t strobe_arm;        /* 0x12 */

    /* 0x14: Strobe/Pipeline Gate & Reset (write 0 to fire/gate, read to clear) */
    volatile uint16_t strobe_gate;       /* 0x14 */

    /* 0x16: Strobe / Acquisition Status; in loopback mode (0x30010 bit 4 = 1),
     *       read selects latched 13-bit word address (A & 0x1FFF) from last write
     *       to 0x38000 + 2*A for 0x38000 readback and asserts DRQ0 (POST #5 & #7).
     */
    volatile uint16_t strobe_sts;        /* 0x16 */

    /* 0x18: Correction Table Address Register (0..255, 8-bit); in loopback mode,
     *       read selects latched 16-bit data for 0x38000 readback and asserts
     *       DRQ0 + DRQ1 (POST #5 & #6).
     */
    volatile uint16_t corct_addr;        /* 0x18 */

    /* 0x1A: Diagnostic LEDs (Write, active-low) / INT3 (GPSIG) Interrupt Ack (Read)
     *   Write: ~((test_id + 0x20)) while POST test running;
     *          ~((test_id + 0x60)) on POST failure;
     *          0x0000 on handoff to Operational FW;
     *          0x0043 in normal operation.
     *   Read:  Clears external INT3 (EXP GPSIG) latch (used in CA77:041B ISR_INT3).
     */
    volatile uint16_t diag_leds_int3ack; /* 0x1A */

    /* 0x1C: Strobe Generator & Pipeline Serial Control Register
     *   bits [1:0]: Pipeline shift/load mode (0=idle, 1=run, 2=serial shift, 3=parallel load)
     *   bit  2    : Pipeline clock / latch strobe (0x0004)
     *   bit  3    : Serial data / enable (0x0008)
     *   bits [9:8]: Pipeline counter select for 24-bit serial load (E595B):
     *                 0 = Dot Delay (0x003)
     *                 1 = Initial Dot Delay (0x103)
     *                 2 = Holdoff Upper Bits (0x203)
     *   bit 14    : Strobe run / internal clock enable (0x4000)
     *   bit 15    : Alternate / TDR / fast mode select (0x8000)
     */
    volatile uint16_t strobe_ctrl;       /* 0x1C */

    /* 0x1E: Write = Correction Table Data / 12-bit Ramp DAC (0x000..0xFFF)
     *       Read  = Clears DRQ1 / Executive TX Interrupt Acknowledge (POST #5 & ISR_DMA1 CA77:02B1)
     */
    volatile uint16_t corct_data_dma1ack;/* 0x1E */

    /* 0x20: Trigger / VCO Source Mux & Coarse Control (0x00, 0x4C, 0xFF) */
    volatile uint16_t trig_mux_ctrl;     /* 0x20 */

    /* 0x22: Timebase / Strobe Mode Control Register
     *   Common values: 0x600E (base mask), 0x6020, 0x6022, 0x6023, 0x6030, 0x60A2
     *   bit 0 (0x0001): External vs Internal source mode
     *   bit 4 (0x0010): Slope / Lead-Trail / Gate polarity
     *   bit 7 (0x0080): Holdoff arm / VCO mode bit
     */
    volatile uint16_t timebase_mode;     /* 0x22 */

    /* 0x24: VCO Fine Frequency 12-bit DAC (0x000..0xFFF, midscale 0x800) */
    volatile uint16_t vco_fine_dac;      /* 0x24 */

    /* 0x26: VCO Coarse Frequency / Temp-Comp 8-bit DAC (0x00..0xFF, midscale 0x80) */
    volatile uint16_t vco_coarse_dac;    /* 0x26 */

    /* 0x28: Holdoff Low 6 Bits (bits [7:2]) & Strobe/Delay Status Readback */
    volatile uint16_t holdoff_lo_sts;    /* 0x28 */

    volatile uint16_t reg_2a;            /* 0x2A: Reserved / Auxiliary */

    /* 0x2C: Write = Ramp / Trigger Level 12-bit DAC (0x400..0xC00, midscale 0x800)
     *       Read  = 10-bit Calibration/Sense ADC:
     *                 adc10 = ((val & 0xFF) << 2) | ((val >> 6) & 0x03)
     */
    volatile uint16_t ramp_dac_adc;      /* 0x2C */

    /* 0x2E: 16-bit Delay / Holdoff / Pipeline Test Register */
    volatile uint16_t delay_reg_2e;      /* 0x2E */

    volatile uint16_t reserved_30[3];    /* 0x30..0x35 */

    /* 0x36: Trigger Delay Adjust / Temperature Compensation DAC (default 0xB4) */
    volatile uint16_t trig_dly_adj_dac;  /* 0x36 */

    volatile uint16_t reserved_38[4];    /* 0x38..0x3F */

    /* 0x40: Correction Table / Pipeline Write Strobe Pulse (write 0) */
    volatile uint16_t corct_wr_strobe;   /* 0x40 */

    volatile uint16_t reserved_42[2];    /* 0x42..0x45 */

    /* 0x46: Strobe / Holdoff Reset Pulse (write 0) */
    volatile uint16_t holdoff_reset;     /* 0x46 */

    volatile uint16_t reserved_48;       /* 0x48 */

    /* 0x4A: Pipeline / Serial Shift Readback Status Register */
    volatile uint16_t pipeline_rd_sts;   /* 0x4A */
} tbc_pcs0_regs_t;

/* PCS0 Status & Control Bits (0x30010 EXEC_CTRL_STS) */
#define EXEC_CTRL_LOOPBACK_EN   0x0010U  /* Bit 4: 1=local POST loopback, 0=live EXP<->TBC IBCS */
#define EXEC_CTRL_LB_RST0       0x0020U  /* Bit 5: Loopback FIFO/DRQ latch reset strobe */
#define EXEC_CTRL_LB_RST1       0x0040U  /* Bit 6: Loopback FIFO/DRQ latch reset strobe */
#define EXEC_CTRL_RX_DRQ        0x0200U  /* Bit 9: DMA0 request status (cleared by reading 0x38000) */
#define EXEC_CTRL_TX_READY      0x0400U  /* Bit 10: TX FIFO space available */
#define EXEC_CTRL_TX_DRQ        0x0800U  /* Bit 11: DMA1 request status (cleared by reading 0x3001E) */
#define EXEC_CTRL_ADC_BUSY      0x1000U  /* Bit 12: 10-bit Cal ADC busy */
#define EXEC_CTRL_CMD_TX_START  0x000EU
#define EXEC_CTRL_CMD_TX_COMMIT 0x000FU

/* PCS4/PCS5 MCU Shared-Memory Arbiter Registers at 3000:0200..3000:02FF
 *   Bank 0 (0x20000..0x23FFF, 16 KiB) IS Main Acq (ACQM) dual-port RAM (mailbox 0x2BA2..0x2C47):
 *     - Write 0x30200: raises ACQM IRQ
 *     - ACQM write to 0x6C10: clears 0x30202 bit 0 and raises TBC INT2
 *     - Read  0x30200: clears the latch (sets 0x30202 bit 0 back to 1)
 *   Odd arbiter words (0x30202, 0x30206, 0x30242...) are active-low MCU->TBC IRQ status (0xFFFF = idle).
 *   Bank 0 (0x20000): 3000:0200
 *   Bank 1 (0x24000): 3000:0204
 *   Banks 2..33 (MCU A..D @ 0x40000+): 3000:0240 .. 3000:02BC (stride 4 bytes)
 *   MCU Group Status (active-low): 3000:0202, 3000:0242, 3000:0282 (stride 0x40 bytes)
 */
#define TBC_ARB_BANK0_OFF       0x0200U
#define TBC_ARB_BANK0_STS_OFF   0x0202U  /* Active-low MCU->TBC IRQ status (0xFFFF = idle; bit 0 = ACQM) */
#define TBC_ARB_BANK1_OFF       0x0204U
#define TBC_ARB_MCU_BASE_OFF    0x0240U  /* Bank i (2..33) -> 0x200 + (i + 14) * 4 */
#define TBC_ARB_IRQ_IDLE        0xFFFFU  /* Odd arbiter status word when no MCU IRQ pending */

/* Pipeline / Correction Table / Head Select Memory at 2800:0000 (0x28000) */
#define TBC_RAM28_PIPE_CTRL_OFF 0x7040U  /* Written with 0xFFEC during init (C6073) */
#define TBC_RAM28_MODE_OFF      0x7080U  /* Bit 0 set during strobe measurement (C2FFF) */
#define TBC_RAM28_HEAD_SEL_OFF  0x7700U  /* 8-bit Head / Channel select register */

/* Inter-Firmware Handoff Magic at 1FFF:0000 (0x1FFF0) */
typedef struct {
    uint16_t reserved_00;
    uint16_t reserved_02;
    uint16_t magic_lo;                   /* 0x1234 written by Upper ROM before lcall DFFF:0000 */
    uint16_t magic_hi;                   /* 0xBCDE written by Upper ROM before lcall DFFF:0000 */
} tbc_handoff_t;

#define TBC_HANDOFF_MAGIC_LO    0x1234U
#define TBC_HANDOFF_MAGIC_HI    0xBCDEU

/* Executive IPC Message Framing */
#define EXEC_IPC_SYNC_MAGIC     0xBEEFU  /* Word 2 of Upper ROM TX frame (E609:000C) */
#define EXEC_RX_RING_SLOTS      80       /* 0x50 slots of 32 bytes each at DS:0xA82A */
#define EXEC_RX_DMA_WORDS       10       /* 10 words (20 bytes) per DMA0 transfer */
#define EXEC_IPC_NUM_OPCODES    108      /* 0x6C opcodes in dispatch table DS:0x0894 */

/* MCU Shared Memory Sentinel */
#define MCU_SHM_SENTINEL_OFF    0x2804U
#define MCU_SHM_SENTINEL_VAL    0xFACEU

#endif /* TBC_HW_REGS_H */
