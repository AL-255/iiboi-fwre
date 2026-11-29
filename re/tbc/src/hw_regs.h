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
#define TBC_HANDOFF_MAGIC_BASE  0x1FFF0UL  /* 1FFF:0000 - Battery NVRAM confidence & FW handoff words */

#define TBC_SHM_BANK0_BASE      0x20000UL  /* 2000:0000 - Bank 0: Mainframe Acq 1 (ACQM, M1/M2) DPRAM */
#define TBC_SHM_BANK1_BASE      0x24000UL  /* 2400:0000 - Bank 1: Mainframe Acq 2 (ACQM2, M3/M4) DPRAM */
#define TBC_CORCT_RAM_BASE      0x28000UL  /* 2800:0000 - Pipeline / Correction Table / Head RAM */

#define TBC_PCS_BASE            0x30000UL  /* 3000:0000 - PCS0..PCS6 Memory-Mapped I/O */
#define TBC_PCB_BASE            0x37F00UL  /* 37F0:0000 - Relocated 80186 Peripheral Control Block */
#define TBC_EXEC_FIFO_BASE      0x38000UL  /* 3800:0000 - MCS0/MCS1: Executive Processor Interface */
#define TBC_MCS2_BASE           0x3C000UL  /* 3C00:0000 - MCS2/MCS3: Executive Waveform I/F (8->16b RAG) */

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
     *     bit  9 (0x0200): RX_DRQ        — DMA0 request status (loopback latch or EXP->TBC FIFO
     *                                      non-empty; cleared by reading 0x38000)
     *     bit 10 (0x0400): EXEC_TX_READY — Executive TX FIFO ready / space available
     *     bit 11 (0x0800): TX_DRQ        — DMA1 request status (cleared by reading 0x3001E)
     *     bit 12 (0x1000): ADC_BUSY      — U750 10-bit Calibration/Sense ADC busy (0=done)
     *     bits [7:0]     : Control register readback
     *   Write:
     *     bits [3:0]     : In live mode (bit 4=0):
     *                        0x0..0xD = A15 MMU RAG waveform channel index (EXP 0x1800+2*ch)
     *                        0x000E   = TX_START: live IBCS TX via 0x38000..0x3BFFE (forwards
     *                                   data + 9-bit word offset ((a-0x38000)>>1)&0x1FF to RAG)
     *                        0x000F   = TX_COMMIT: arms one-shot commit; next dummy write 0 to
     *                                   0x38000 disarms & asserts TBC->EXP IRQ without pushing 0
     *     bit  4 (0x0010): LOOPBACK_EN   — 1 = local POST loopback, 0 = live EXP<->TBC IBCS
     *     bits [6:5]     : Loopback FIFO/DRQ latch reset strobes (0x30/0x50 -> 0x10; clear
     *                      DRQ0/DRQ1 and address-select latch)
     *     bit  7 (0x0080): WFM_CH_SEL    — MCS2/3 (0x3C000) 8-bit ADC byte select:
     *                                      1 = Ch A (high byte), 0 = Ch B (low byte)
     */
    volatile uint16_t exec_ctrl_sts;     /* 0x10 */

    /* 0x12: Strobe/Trigger Arm Control (written with 0x0003 to arm) */
    volatile uint16_t strobe_arm;        /* 0x12 */

    /* 0x14: Strobe/Pipeline Gate & Reset (write 0 to fire/gate, read to clear) */
    volatile uint16_t strobe_gate;       /* 0x14 */

    /* 0x16: Strobe / Acquisition Status; in loopback mode (0x30010 bit 4 = 1),
     *       read selects latched 13-bit word address (((addr - 0x38000/0x3C000) >> 1) & 0x1FFF)
     *       for 0x38000 readback and asserts DRQ0 (POST #5 & #7).
     */
    volatile uint16_t strobe_sts;        /* 0x16 */

    /* 0x18: Write = 8-bit Ramp Slope LUT data (U1150/U1151, written at Slow PDG LUT address
     *               (pdg_cnt40 >> 10) & 0xFF) & U1280 8-bit Slope DAC (U841 mux ch 2 ANSLOP).
     *       Read  = In loopback mode (0x30010 bit 4 = 1), selects latched 16-bit data for
     *               0x38000 readback and asserts DRQ0 + DRQ1 (POST #5 & #6).
     */
    volatile uint16_t corct_addr;        /* 0x18 */

    /* 0x1A: Diagnostic LEDs (Write, active-low) / INT3 (GPSIG) Interrupt Ack (Read)
     *   Write: ~((test_id + 0x20)) while POST test running;
     *          ~((test_id + 0x60)) on POST failure;
     *          0x0000 on handoff to Operational FW;
     *          0x0043 in normal operation.
     *   Read:  Clears external INT3 (EXP port 0x0000 bit 5 GPSIG) latch (U760A-5; CA77:041B).
     */
    volatile uint16_t diag_leds_int3ack; /* 0x1A */

    /* 0x1C: Strobe Generator, U841 Cal ADC Mux & Slow PDG Pipeline Control Register
     *   bits [1:0]: Pipeline shift/load mode (0=idle, 1=serial shift-in, 2=4ch pipe shift-in,
     *               3=LUT latch / EXT Timer 0 clock / pipe shift-out)
     *   bit  2    : Pipeline adder/clock strobe (0x0004; ctrl[2:0]==7 adds Dot Delay shadow
     *               to 48-bit pdg_cnt40 and increments 24-bit pdg_cnt42/pdg_cnt44)
     *   bit  3    : Pipeline latch/parallel-load enable (0x0008; ctrl&0x0B==0x0B latches
     *               pipe_in->pipe_latch on 0x40 write, pipe_latch->pipe_out on 0x4A write)
     *   bits [6:4]: U841 8:1 Calibration ADC analog mux channel select (0=VCO Temp,
     *               1=DADJ, 2=ANSLOP, 3=ANDLY, 4=TRIG_LVL, 5=MVCO, 6=VCO_FINE)
     *   bits [9:8]: Slow PDG shadow register select (0x3002E parallel / 0x30048 serial):
     *                 0 = Dot Delay (48-bit, 0x003)
     *                 1 = Initial Dot Delay (48-bit, 0x103)
     *                 2 = Holdoff Upper Bits (24-bit, 0x203)
     *   0x0403    : Mainframe Acq 1/2 gated strobe mode (resets acq_strobe_idx=0; strobes 1..4
     *               on 0x30040 write sample midscale 0x8080 into Bank 0/1 word offsets 0x02..0x08)
     *   bit 14    : Strobe run / internal clock enable (0x4000)
     *   bit 15    : Alternate / TDR / fast mode select (0x8000)
     */
    volatile uint16_t strobe_ctrl;       /* 0x1C */

    /* 0x1E: Write = 12-bit Ramp Position LUT data (U950/U951/U1050 at (pdg_cnt40 >> 10) & 0xFF)
     *               & U1480 12-bit Fine Ramp Position DAC (U841 mux ch 3 ANDLY, 10000 ps FS).
     *       Read  = Clears DRQ1 / Executive TX Interrupt Acknowledge (POST #5 & ISR_DMA1 CA77:02B1)
     *               and returns Position LUT entry at corct_addr & 0xFF.
     */
    volatile uint16_t corct_data_dma1ack;/* 0x1E */

    /* 0x20: Trigger / VCO Source Mux & 8-bit Trigger Level DAC (U800, U841 mux ch 4 TRIG_LVL) */
    volatile uint16_t trig_mux_ctrl;     /* 0x20 */

    /* 0x22: Timebase / Strobe Mode Control Register
     *   Common values: 0x600E (base mask), 0x6020, 0x6022, 0x6023, 0x6030, 0x60A2, 0x60C2
     *   bit 0 (0x0001): External vs Internal source mode
     *   bit 1 (0x0002): 0 = Mode 1 (1 MHz Ref -> EXT Timer 1, VCO -> EXT Timer 0 + prescaler)
     *                   1 = Mode 2 (Strobe / Ref Clocks -> EXT Timer 0, VCO -> EXT Timer 1)
     *   bit 4 (0x0010): Slope / Lead-Trail / Gate polarity
     *   bits [7:6,1]==0xC2: Reference Clocks mode (T2341; 0x2F040 selects 1 MHz vs 100 kHz)
     *   bit 7 (0x0080): Variable Holdoff DAC enable (0x30028 high byte) / VCO mode bit
     */
    volatile uint16_t timebase_mode;     /* 0x22 */

    /* 0x24: Write = 12-bit VCO Fine Frequency DAC (U1121, 0x000..0xFFF, midscale 0x800,
     *               U841 mux ch 6 VCO_FINE).
     *       Read  = 8-bit hardware prescaler feeding EXT-mode Timer 0 (cleared on T0CNT write).
     */
    volatile uint16_t vco_fine_dac;      /* 0x24 */

    /* 0x26: Write = 8-bit VCO Coarse Frequency DAC (U1220, 0x00..0xFF, midscale 0x80,
     *               U841 mux ch 5 MVCO).
     *       Read  = 8-bit hardware prescaler feeding EXT-mode Timer 1 (cleared on T1CNT write).
     */
    volatile uint16_t vco_coarse_dac;    /* 0x26 */

    /* 0x28: Holdoff Low 6 Bits (bits [7:2]), Variable Holdoff DAC (bits [15:8], inverted:
     *       0x00 adds +1024 ps vs 0xFF when 0x30022 bit 7=1) & Strobe/Delay Status Readback.
     *       Write also loads 48-bit active Slow PDG counter (pdg_cnt40) from Initial Dot Delay
     *       shadow (pdg_shadow[1]).
     */
    volatile uint16_t holdoff_lo_sts;    /* 0x28 */

    volatile uint16_t reg_2a;            /* 0x2A: Reserved / Auxiliary */

    /* 0x2C: Write = 12-bit Trigger Delay Adjust / Ramp DAC (U1120, 0x400..0xC00, midscale 0x800,
     *               U841 mux ch 1 DADJ, inverted +-2400 ps).
     *       Read  = U750 10-bit Calibration/Sense ADC two-read protocol (triggered by reading
     *               0x3002E): 1st read bits [7:0] = adc[9:2]; 2nd read bits [7:6] = adc[1:0].
     *               Combined: adc10 = ((r1 & 0xFF) << 2) | ((r2 >> 6) & 0x03).
     */
    volatile uint16_t ramp_dac_adc;      /* 0x2C */

    /* 0x2E: Write = Parallel load into Slow PDG shadow selected by STROBE_CTRL[9:8].
     *       Read  = Triggers U750 10-bit Calibration ADC conversion on U841 mux channel
     *               STROBE_CTRL[6:4] and resets two-read phase to 0.
     */
    volatile uint16_t delay_reg_2e;      /* 0x2E */

    volatile uint16_t reserved_30[3];    /* 0x30..0x35 */

    /* 0x36: 8-bit VCO Temperature Compensation DAC (U1220, default 0xB4, U841 mux ch 5 MVCO) */
    volatile uint16_t trig_dly_adj_dac;  /* 0x36 */

    volatile uint16_t reserved_38[4];    /* 0x38..0x3F */

    /* 0x40: Slow PDG (U1250) 48-bit Active Strobe Delay Counter / LUT & Pipeline Strobe
     *   Read : Serial MSB-first shift-out of bit 47 of pdg_cnt40.
     *   Write: Mode selected by STROBE_CTRL (0x3001C):
     *            ctrl[1:0]==1  : serial shift-in bit 0 into 48-bit pdg_cnt40
     *            ctrl&0x0B==0xB: latch 4x8-bit pipe_in[0..3] -> pipe_latch[0..3]
     *            ctrl[2:0]==7  : 48-bit adder pdg_cnt40 += pdg_shadow[0] (advances LUT addr)
     *            ctrl[1:0]==3  : latch Slope & Position LUT outputs at (pdg_cnt40>>10)&0xFF
     *                            into pipe_latch[1..3]; also clocks EXT-mode Timer 0 by 1
     *            ctrl==0x0403  : Mainframe Acq 1/2 gated strobe sample (strobes 1..4 -> 0x8080)
     */
    volatile uint16_t corct_wr_strobe;   /* 0x40 */

    /* 0x42: Slow PDG (U1250) 24-bit Active Coarse Slow Counter (pdg_cnt42)
     *   Read : Serial MSB-first shift-out of bit 23.
     *   Write: ctrl[1:0]==1 serial shift-in; ctrl[2:0]==7 increment (+1).
     */
    volatile uint16_t pdg_cnt42;         /* 0x42 */

    /* 0x44: Slow PDG (U1250) 24-bit Active Holdoff Counter (pdg_cnt44)
     *   Read : Serial MSB-first shift-out of bit 23.
     *   Write: ctrl[1:0]==1 serial shift-in; ctrl[2:0]==7 increment (+1).
     */
    volatile uint16_t pdg_cnt44;         /* 0x44 */

    /* 0x46: Strobe / Holdoff Reset Pulse (write loads active Slow PDG counters from shadows:
     *       pdg_cnt40 = pdg_shadow[1], pdg_cnt42 = pdg_shadow[1]>>24, pdg_cnt44 = pdg_shadow[2])
     */
    volatile uint16_t holdoff_reset;     /* 0x46 */

    /* 0x48: Slow PDG (U1250) Shadow Register Serial Port (selected by STROBE_CTRL[9:8]:
     *       0=Dot Delay 48b, 1=Initial Dot Delay 48b, 2=Holdoff 24b; MSB-first R/W)
     */
    volatile uint16_t pdg_shadow_ser;    /* 0x48 */

    /* 0x4A: Pipeline 4x8-bit Serial Shift & Counter Terminal-Count Status Register
     *   Write: (ctrl&0x0B)==0x0B parallel-loads pipe_latch[0..3] -> pipe_out[0..3];
     *          (ctrl&0x03)==0x02 shifts bits [4:1] into 4x8-bit pipe_in[0..3].
     *   Read : bits [4:1] = MSB of pipe_out[0..3] (shifts left when (ctrl&0x0B)==0x03);
     *          bit 5 (0x20) = active-low TC for pdg_cnt42 (1 while != 0xFFFFFF);
     *          bit 6 (0x40) = active-low TC for pdg_cnt44 (1 while != 0xFFFFFF).
     */
    volatile uint16_t pipeline_rd_sts;   /* 0x4A */
} tbc_pcs0_regs_t;

/* PCS0 Status & Control Bits (0x30010 EXEC_CTRL_STS) */
#define EXEC_CTRL_RAG_CH_MASK   0x000FU  /* Bits [3:0]: Live A15 MMU RAG channel (0..13) or cmd (0xE/0xF) */
#define EXEC_CTRL_LOOPBACK_EN   0x0010U  /* Bit 4: 1=local POST loopback, 0=live EXP<->TBC IBCS */
#define EXEC_CTRL_LB_RST0       0x0020U  /* Bit 5: Loopback FIFO/DRQ latch reset strobe */
#define EXEC_CTRL_LB_RST1       0x0040U  /* Bit 6: Loopback FIFO/DRQ latch reset strobe */
#define EXEC_CTRL_WFM_CH_A      0x0080U  /* Bit 7: MCS2/3 (0x3C000) byte select (1=Ch A hi, 0=Ch B lo) */
#define EXEC_CTRL_RX_DRQ        0x0200U  /* Bit 9: DMA0 request status (cleared by reading 0x38000) */
#define EXEC_CTRL_TX_READY      0x0400U  /* Bit 10: TX FIFO space available */
#define EXEC_CTRL_TX_DRQ        0x0800U  /* Bit 11: DMA1 request status (cleared by reading 0x3001E) */
#define EXEC_CTRL_ADC_BUSY      0x1000U  /* Bit 12: U750 10-bit Cal ADC busy (0=ready) */
#define EXEC_CTRL_CMD_TX_START  0x000EU  /* Start live IBCS IPC TX (0x38000 + 9-bit word offset) */
#define EXEC_CTRL_CMD_TX_COMMIT 0x000FU  /* Arm one-shot TX commit (next dummy write 0 -> EXP IRQ) */

/* PCS0 STROBE_CTRL (0x3001C) & PIPELINE_RD_STS (0x3004A) Bitfields */
#define STROBE_CTRL_MODE_MASK   0x0003U  /* Bits [1:0]: 1=shift-in, 2=4ch pipe shift, 3=LUT/T0/out */
#define STROBE_CTRL_ADDER_EN    0x0004U  /* Bit 2: 48-bit Dot Delay adder / 24-bit cnt increment */
#define STROBE_CTRL_LATCH_EN    0x0008U  /* Bit 3: Pipeline latch / parallel-load enable */
#define STROBE_CTRL_ADC_MUX_SH  4U       /* Bits [6:4]: U841 8:1 Cal ADC analog mux select */
#define STROBE_CTRL_ADC_MUX_MSK 0x0070U
#define STROBE_CTRL_SHADOW_SH   8U       /* Bits [9:8]: Slow PDG shadow select (0=Dot, 1=Init, 2=HO) */
#define STROBE_CTRL_GATED_ACQ   0x0403U  /* Mainframe Acq 1/2 gated strobe sample mode */
#define STROBE_CTRL_RUN_EN      0x4000U  /* Bit 14: Strobe run / internal clock enable */
#define STROBE_CTRL_FAST_MODE   0x8000U  /* Bit 15: Fast / TDR mode select */

/* U841 8:1 Calibration ADC Analog Mux Channels (0x3001C bits [6:4]) */
#define CAL_ADC_MUX_VCO_TEMP    0U       /* VCO temperature sensor (T = 3342 - 7*adc) */
#define CAL_ADC_MUX_DADJ        1U       /* Trigger Delay Adjust 12-bit DAC (0x3002C) */
#define CAL_ADC_MUX_ANSLOP      2U       /* Ramp Slope 8-bit DAC (0x30018) */
#define CAL_ADC_MUX_ANDLY       3U       /* Ramp Position 12-bit DAC (0x3001E) */
#define CAL_ADC_MUX_TRIG_LVL    4U       /* Trigger Level 8-bit DAC (0x30020) */
#define CAL_ADC_MUX_MVCO        5U       /* VCO Coarse (0x30026) + Temp-Comp (0x30036) DAC */
#define CAL_ADC_MUX_VCO_FINE    6U       /* VCO Fine 12-bit DAC (0x30024) */

#define PIPE_RD_DATA_MASK       0x001EU  /* 0x3004A bits [4:1]: 4x8-bit serial shift-out MSB */
#define PIPE_RD_CNT42_NTC       0x0020U  /* 0x3004A bit 5: active-low TC for pdg_cnt42 (1=not TC) */
#define PIPE_RD_CNT44_NTC       0x0040U  /* 0x3004A bit 6: active-low TC for pdg_cnt44 (1=not TC) */

/* PCS4/PCS5 MCU Shared-Memory Arbiter Registers at 3000:0200..3000:02FF
 *   Bank 0 (0x20000..0x23FFF, 16 KiB) = Mainframe Acq 1 (ACQM 6809, bays M1/M2 = CH 1/2, 3/4)
 *     dual-port RAM (mailbox 0x2BA2..0x2C47):
 *     - Write 0x30200: raises ACQM1 IRQ
 *     - ACQM1 write to 0x6C10: clears 0x30202 bit 0 (active-low) and raises TBC INT2
 *     - Read  0x30200: clears Bank 0 latch (sets 0x30202 bit 0 back to 1; re-raises INT2 if
 *                      Bank 1 bit 1 is still low and INT2 is unmasked)
 *   Bank 1 (0x24000..0x27FFF, 16 KiB) = Mainframe Acq 2 (ACQM2 6809, bays M3/M4 = CH 5/6, 7/8)
 *     dual-port RAM (same mailbox layout):
 *     - Write 0x30204: raises ACQM2 IRQ
 *     - ACQM2 IRQ: clears 0x30202 bit 1 and 0x30206 bit 1 (active-low) and raises TBC INT2
 *     - Read  0x30204: clears Bank 1 latch (sets 0x30202/0x30206 bit 1 back to 1)
 *   Odd arbiter words (0x30202, 0x30206, 0x30242...) are read-only active-low MCU->TBC IRQ
 *   status registers (0xFFFF = idle).
 *   Bank 0 (0x20000): 3000:0200 (ctrl/IRQ), 3000:0202 (Group 0 active-low status)
 *   Bank 1 (0x24000): 3000:0204 (ctrl/IRQ), 3000:0206 (Bank 1 active-low status)
 *   Banks 2..33 (MCU A..D @ 0x40000+): 3000:0240 .. 3000:02BC (stride 4 bytes)
 *   MCU Group Status (active-low): 3000:0202, 3000:0242, 3000:0282 (stride 0x40 bytes)
 */
#define TBC_ARB_BANK0_OFF       0x0200U
#define TBC_ARB_BANK0_STS_OFF   0x0202U  /* Group 0 active-low IRQ status (bit 0=Acq 1, bit 1=Acq 2) */
#define TBC_ARB_BANK1_OFF       0x0204U
#define TBC_ARB_BANK1_STS_OFF   0x0206U  /* Bank 1 active-low IRQ status (bit 1=Acq 2) */
#define TBC_ARB_MCU_BASE_OFF    0x0240U  /* Bank i (2..33) -> 0x200 + (i + 14) * 4 */
#define TBC_ARB_IRQ_IDLE        0xFFFFU  /* Odd arbiter status word when no MCU IRQ pending */
#define TBC_ARB_IRQ_BANK0_BIT   0x0001U  /* Active-low bit 0 in 0x30202: Main Acq 1 (M1/M2) IRQ */
#define TBC_ARB_IRQ_BANK1_BIT   0x0002U  /* Active-low bit 1 in 0x30202/0x30206: Acq 2 (M3/M4) IRQ */

/* Pipeline / Correction Table / Head Select Memory at 2800:0000 (0x28000) */
#define TBC_RAM28_PIPE_CTRL_OFF 0x7040U  /* 0x2F040: 0xFFEC (100 kHz / init) vs 0xFFFE (1 MHz Ref Clk) */
#define TBC_RAM28_MODE_OFF      0x7080U  /* 0x2F080: Bit 0 set during strobe measurement (C2FFF) */
#define TBC_RAM28_HEAD_SEL_OFF  0x7700U  /* 0x2F700: 8-bit Head / Channel select register */

/* Battery-Backed NVRAM Confidence Words & Inter-Firmware Handoff Magic at 1FFF:0000 (0x1FFF0)
 * Stored in A5 U500/U511 battery-backed CMOS SRAM SmartSockets (Tek 119-2746-00); persist across
 * power cycles and verified by T133X Battery diagnostic. Upper ROM also writes 0x1234 / 0xBCDE
 * to magic_lo / magic_hi (+4..+6) before lcall DFFF:0000 handoff to Lower Operational FW.
 */
typedef struct {
    uint16_t conf_word0;                 /* 0x1FFF0: 0x5555 battery-backed NVRAM confidence word 0 */
    uint16_t conf_word1;                 /* 0x1FFF2: 0xAAAA battery-backed NVRAM confidence word 1 */
    uint16_t magic_lo;                   /* 0x1FFF4: 0x1234 confidence word 2 / Upper->Lower handoff */
    uint16_t magic_hi;                   /* 0x1FFF6: 0xBCDE confidence word 3 / Upper->Lower handoff */
} tbc_handoff_t;

#define TBC_NVRAM_CONF_0        0x5555U
#define TBC_NVRAM_CONF_1        0xAAAAU
#define TBC_NVRAM_CONF_2        0x1234U
#define TBC_NVRAM_CONF_3        0xBCDEU
#define TBC_HANDOFF_MAGIC_LO    0x1234U
#define TBC_HANDOFF_MAGIC_HI    0xBCDEU

/* Executive IPC Message Framing & Waveform Interface */
#define EXEC_IPC_SYNC_MAGIC     0xBEEFU  /* Word 2 of Upper ROM TX frame (E609:000C) */
#define EXEC_RX_RING_SLOTS      80       /* 0x50 slots of 32 bytes each at DS:0xA82A */
#define EXEC_RX_DMA_WORDS       10       /* 10 words (20 bytes) per DMA0 transfer */
#define EXEC_IPC_NUM_OPCODES    108      /* 0x6C opcodes in dispatch table DS:0x0894 */
#define EXEC_TX_ADDR_OFF_MASK   0x01FFU  /* 9-bit word offset ((a-0x38000)>>1)&0x1FF -> EXP RAG */
#define EXEC_LOOP_ADDR_MASK     0x1FFFU  /* 13-bit loopback word address latched on MCS0/MCS2 write */

/* MCU Shared Memory Sentinel */
#define MCU_SHM_SENTINEL_OFF    0x2804U
#define MCU_SHM_SENTINEL_VAL    0xFACEU

#endif /* TBC_HW_REGS_H */
