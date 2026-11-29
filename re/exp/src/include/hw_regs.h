/**
 * @file hw_regs.h
 * @brief Tektronix 11801 Executive Processor (EXP — Intel 80286 + 80287)
 *        Complete Hardware I/O Port, Memory Map, PIC, and VRTX Definitions.
 *
 * Derived directly from reverse engineering exp_bank0_80286.bin and
 * exp_bank1_80286.bin (512 KiB each, 896 KiB unique ROM).
 */

#ifndef TEK11801_EXP_HW_REGS_H
#define TEK11801_EXP_HW_REGS_H

#include <stdint.h>

/* ============================================================================
 * 1. Physical Memory Map (1 MiB Intel 80286 Real Mode + External Banked MMU)
 * ============================================================================
 * 0x00000 .. 0x003FF : Real-Mode Interrupt Vector Table (IVT, 256 x 4 bytes)
 * 0x00300 .. 0x006FF : Temporary POST Stack (0030:0400)
 * 0x00000 .. 0x1FFFF : Low Static RAM (128 KiB, verified by E006 POST 0x1D)
 *   seg 0x1130       : VRTX Task Stack Pool (0x7624 bytes, poisoned 0xABCD)
 *   seg 0x1897       : System/POST/Diagnostic Global Status Flags
 *   seg 0x18E1       : VRTX/86 System RAM (0x00ED paragraphs = 3,792 bytes)
 *   seg 0x19CE       : Executive Kernel Control Block (TID, FPU save areas,
 *                      per-task mailboxes, uptime_ms, heap bounds)
 * 0x20000 .. 0x2FFFF : 4 x 64 KiB Banked NVRAM / CMOS SRAM Window
 *                      Selected by IO_MMU_BANK_CTRL (0x0000) bits [1:0]
 *                      (normal = Bank 1; Bank 0 [0..3] holds battery-backed
 *                      confidence words 0xDEAD / 0x2152 checked by E1811)
 * 0x30000 .. 0x3BFFF : Additional Low RAM (48 KiB, poisoned 0xF4F4 at boot)
 * 0x3C000 .. 0x3FFFF : Non-Banked CMOS NVRAM (0x3C000..0x3C003 holds battery
 *                      confidence words 0xDEAD / 0x2152 checked by E1711;
 *                      0x3C028 = boot count)
 * 0x40000 .. 0x5EFFF : Dynamic Heap & Waveform DRAM (standard RAM; extends to
 *                      0x7EFFF/0x7FFFF if port 0x1980 bit 8 is set)
 * 0x80000 .. 0xDFFFF : Bank-Switched ROM Window (384 KiB per bank; port 0x00[3:2])
 *   Bank 0 (0x00<<2) : U240/U230 (0x80000), U210/U220 (0xA0000), U630/U730 (0xC0000)
 *                      Extended Diagnostics, Debugger, Plotter/Hardcopy, Menus/UI
 *   Bank 1 (0x01<<2) : U620/U720 (0x80000), U612/U712 (0xA0000), U600/U700 (0xC0000)
 *                      Core Executive Application, Waveform Math, Acq/Trig/Cal/Disp
 * 0xE0000 .. 0xFFFFF : Common Fixed ROM Window (128 KiB, U250 even / U240 odd)
 *                      Boot, POST, VRTX/86 Rev. 3.04, ISRs, Drivers, C/80287 Lib
 * ============================================================================ */

/* ============================================================================
 * 2. External MMU & Bank Control Register (I/O Port 0x0000, 8-bit R/W)
 *    A17 U520 (W) / U530A (R) / U430C-6 (GPSIG)
 * ============================================================================ */
#define IO_MMU_BANK_CTRL        0x0000U
#define MMU_RAM_BANK_MASK       0x03U   /* Bits [1:0]: 4x64 KiB NVRAM/RAM bank @ 0x20000 (normal = 1) */
#define MMU_ROM_BANK_MASK       0x0CU   /* Bits [3:2]: ROM bank @ 0x80000..0xDFFFF (0=Bank0, 1=Bank1) */
#define MMU_ROM_BANK_SHIFT      2U
#define MMU_BANK_BITS_MASK      0x0FU
#define MMU_STROBE_BIT          0x20U   /* Bit 5: GPSIG rising-edge pulse via J83-48 -> TBC INT3 */
#define MMU_GPSIG_BIT           0x20U   /* Alias: TBC INT3 (U760A-5) hardware interrupt pulse */

#define MMU_NVRAM_MAGIC_0       0xDEADU /* Battery-backed NVRAM confidence word 0 (0x3C000 / Bank0+0) */
#define MMU_NVRAM_MAGIC_1       0x2152U /* Battery-backed NVRAM confidence word 1 (0x3C002 / Bank0+2) */

#define MMU_VAL_BANK0_NORMAL    0x01U   /* RAM bank 1, ROM bank 0 (Diagnostics / UI) */
#define MMU_VAL_BANK1_NORMAL    0x05U   /* RAM bank 1, ROM bank 1 (Core Executive) */

/* ============================================================================
 * 3. Three Cascaded Intel 8259A Programmable Interrupt Controllers (PICs)
 * ============================================================================ */
#define IO_PIC_MASTER_CMD       0x0900U /* Vectors 0x20..0x27; slaves on IR1 & IR3 */
#define IO_PIC_MASTER_DATA      0x0902U
#define IO_PIC_SLAVE1_CMD       0x0200U /* Vectors 0x28..0x2F; cascade ID 1 -> Master IR1 */
#define IO_PIC_SLAVE1_DATA      0x0202U
#define IO_PIC_SLAVE2_CMD       0x0400U /* Vectors 0x38..0x3F; cascade ID 3 -> Master IR3 */
#define IO_PIC_SLAVE2_DATA      0x0402U

#define PIC_EOI_NONSPECIFIC     0x20U
#define PIC_EOI_SPECIFIC_BASE   0x60U   /* OR with IRQ line 0..7 */

/* Interrupt Vector Numbers */
#define INT_SYS_TICK_50HZ       0x22U   /* Master IR2: 8254 PIT Ch0 (2 MHz / 40000 = 20 ms) */
#define INT_IPC_COMM            0x24U   /* Master IR4: Intel 8279 Front Panel / IR Touch (A10 U103) */
#define INT_8279_FP_TOUCH       0x24U   /* Alias: A10 U103 8279 keyboard/touch IRQ */
#define INT_CENTRONICS          0x26U   /* Master IR6: Hardcopy / Centronics (8255A U430, PC6 INTEA) */
#define INT_SPURIOUS_IR7        0x27U   /* Master IR7: Spurious */
#define INT_WCA_IRQ0            0x28U   /* Slave1 IR0: A15 MMU SAG Done (SMR 0x1860 bit 3) */
#define INT_MMU_SAG_DONE        0x28U   /* Alias: A15 MMU U210 SAG transfer complete */
#define INT_WCA_IRQ1            0x29U   /* Slave1 IR1: A15 MMU RAG Done (SMR 0x1860 bit 4) */
#define INT_MMU_RAG_DONE        0x29U   /* Alias: A15 MMU U210 RAG / Digitizer complete */
#define INT_WCA_IRQ2            0x2AU   /* Slave1 IR2: A15 MMU Display Talk Req (DTalk, SMR bit 2) */
#define INT_MMU_DTALK           0x2AU   /* Alias: A15 MMU U210 DTalk (DSY->EXP request) */
#define INT_FP_SDI              0x2CU   /* Slave1 IR4: VF4157RC SDI ASIC (A14 U330, 0x203C bit 0) */
#define INT_DSY_IPC             0x2EU   /* Slave1 IR6: SAB82258A ADMA (A17 U800, 0x0A00..0x0A22) */
#define INT_ADMA_82258          0x2EU   /* Alias: Siemens SAB82258A-1N ADMA Ch0 complete IRQ */
#define INT_FRONT_PANEL         0x38U   /* Slave2 IR0: Front Panel / Knobs / PIT Ch1 (50 Hz cascade) */
#define INT_PIT_CH2             0x39U   /* Slave2 IR1: 8254 PIT Ch2 terminal count (Wait/DIAGNSIG/RAS) */
#define INT_GPIB                0x3AU   /* Slave2 IR2: GPIB IEEE-488 (TMS9914A) */
#define INT_RS232_DUART         0x3CU   /* Slave2 IR4: RS-232 SCN2681 DUART (Std, A12 U311) */
#define INT_AUX_DIAG            0x3DU   /* Slave2 IR5: RS-232 SCN2681 DUART (Opt, A12 U331) / Aux Diag */
#define INT_AUX_STATUS          0x3EU   /* Slave2 IR6: Intersil ICM7170 RTC (A14 U614, 0x3700..0x3722) */
#define INT_RTC_ICM7170         0x3EU   /* Alias: A14 U614 ICM7170 RTC IRQ */
#define INT_VRTX_SYSCALL        0x79U   /* Software: VRTX/86 Rev. 3.04 trap */
#define INT_VRTX_CONFIG_PTR     0x80U   /* Pointer:  VRTX Config Table @ EFDB:00C8 */

/* ============================================================================
 * 4. Siemens SAB82258A-1N (Intel 82258) 4-Ch ADMA Controller (A17 U800, 0x0A00..0x0A22)
 *    Confirmed via self-tests & manuals: 0x0A08 is the R/W General Control
 *    Register (GCR), NOT a DSY FIFO data port. EXP<->DSY IPC flows through
 *    the A15 MMU Gate Array U210 SAG/SMR registers (0x1840..0x1860).
 *
 *    Ch0 Command Block in EXP RAM pointed to by 24-bit CPR0 (0x0A22[3:0]:0x0A20):
 *      [+0]     Command word (e.g. 0xC8DD)
 *      [+2..+4] 24-bit Source address (lo16, hi4)
 *      [+6..+8] 24-bit Destination address (lo16, hi4)
 *      [+10]    16-bit Byte count
 *    Writing GMR (0x0A00) with bit 1 (0x02) executes Ch0 and raises Slave1 IR6
 *    (INT 0x2E); clearing GMR bit 1 or writing GCR (0x0A08) deasserts IR6.
 * ============================================================================ */
#define IO_ADMA_GMR             0x0A00U /* 8/16-bit General Mode Register (bit 1 = start Ch0) */
#define ADMA_GMR_START_CH0      0x0002U /* Bit 1: trigger Ch0 Command Block transfer -> INT 0x2E */
#define IO_ADMA_GCR             0x0A08U /* 16-bit R/W General Control Register (GCR) */
#define IO_ADMA_GBR             0x0A0AU /* 8-bit General Burst Register (GBR) */
#define IO_ADMA_GDR             0x0A0CU /* 8-bit General Delay Register (GDR) */
#define IO_ADMA_CPR0L           0x0A20U /* 16-bit Ch0 Command Pointer Low (A[15:0]) */
#define IO_ADMA_CPR0H           0x0A22U /* 16-bit Ch0 Command Pointer High (A[19:16] in [3:0]) */

/* Legacy macro aliases retained for reconstructed C source compatibility */
#define IO_DSY_IPC_CTRL         IO_ADMA_GMR
#define IO_DSY_IPC_DATA         IO_ADMA_GCR
#define IO_DSY_IPC_REG_A        IO_ADMA_GBR
#define IO_DSY_IPC_REG_C        IO_ADMA_GDR
#define IO_DSY_IPC_EXT0         IO_ADMA_CPR0L
#define IO_DSY_IPC_EXT1         IO_ADMA_CPR0H

/* ============================================================================
 * 5. A16 Waveform Compressor/Adder (WCA) & A15 MMU Gate Array U210 (0x1000..0x1980)
 * ============================================================================
 * A16 WCA (0x1000..0x1008):
 *   - 0x1000 W (U724 Mode Latch):
 *       bit 0 (0x0001) = Compress mode (emit (min, max) 2-word pairs per group)
 *       bit 1 (0x0002) = Vectored mode (connect adjacent groups via last sample)
 *       bit 2 (0x0004) = Test/isolation mode (SAG feeds WCA locally, isolated from DSY)
 *   - 0x1000 R (Comparator + Status):
 *       bits [15:8] = X (Max) & Y (Min) 2-bit/byte magnitude comparators
 *                     (per-byte code: 1=eq, 2=gt, 3=lt in sign-flipped u16; 0x55=eq)
 *       bits [7:0]  = Status: bit 6=ALLNULL, bit 5=M/Mund (non-vectored boundary),
 *                     bit 4=Null(0x8000), bit 3=Undr(0x8001), bit 2=Over(0x7FFF),
 *                     bits[1:0]=state (0=idle)
 *   - 0x1002 W (U130D WCARST): reset WCA latches (ALLNULL=1, comp=0x55)
 *   - 0x1002 R (Adder): saturating signed 16-bit (last_sample + offset),
 *                       preserving NULL (0x8000) and clamping to [0x8001, 0x7FFF]
 *   - 0x1004 R/W (U824): compression group factor (samples per min/max pair)
 *   - 0x1006 R/W (U624/U622): 16-bit signed vertical offset added to samples
 *   - 0x1008 W: select MIN-first nibble order in 0x1000 comparator readback
 * ============================================================================ */
#define IO_WCA_FIFO_BASE        0x1000U /* A16 U724 WCA Mode Latch (W) / Comparator+Status (R) */
#define IO_WCA_MODE_LATCH       0x1000U /* Alias: A16 U724 WCA Mode Latch */
#define WCA_MODE_COMPRESS       0x0001U /* Bit 0: 1 = min/max pair compression enabled */
#define WCA_MODE_VECTORED       0x0002U /* Bit 1: 1 = vectored mode (connect consecutive groups) */
#define WCA_MODE_TEST_ISOLATE   0x0004U /* Bit 2: 1 = WCA test/isolation mode (SAG stays local) */
#define WCA_STAT_STATE_MASK     0x0003U /* R bits [1:0]: WCA state (0 = idle) */
#define WCA_STAT_OVER           0x0004U /* R bit 2: Comprss Over (+32767 = 0x7FFF seen) */
#define WCA_STAT_UNDR           0x0008U /* R bit 3: Comprss Undr (-32767 = 0x8001 seen) */
#define WCA_STAT_NULL           0x0010U /* R bit 4: Comprss Null (0x8000 seen) */
#define WCA_STAT_MMUND          0x0020U /* R bit 5: M/Mund non-vectored group boundary */
#define WCA_STAT_ALLNULL        0x0040U /* R bit 6: All samples since reset were NULL (0x8000) */
#define IO_WCA_FIFO_CTRL        0x1002U /* W: A16 U130D WCARST / R: Saturating Adder output */
#define IO_WCA_ADDER            0x1002U /* Alias: Saturating 16-bit adder read / WCARST write */
#define IO_WCA_FIFO_ADDR        0x1004U /* A16 U824 Compression Factor (samples per group) */
#define IO_WCA_COMP_FACTOR      0x1004U /* Alias: WCA compression group size */
#define IO_WCA_FIFO_LEN         0x1006U /* A16 U624/U622 Signed 16-bit Vertical Offset */
#define IO_WCA_OFFSET           0x1006U /* Alias: WCA 16-bit signed adder offset */
#define IO_WCA_FIFO_RESET       0x1008U /* W: select MIN-first comparator readback (cleared on WCARST) */
#define IO_WCA_COMP_MIN_SEL     0x1008U /* Alias: WCA MIN-first comparator mux select */

#define IO_WCA_REG_BASE         0x1800U /* 16-bit A15 MMU / WCA channel regs 0x1800..0x181C */
#define IO_WCA_CMD_REG          0x181CU /* A15 MMU RAG 1 KiB block index in Waveform RAM */
#define IO_MMU_RAG_BLK          0x181CU /* Alias: phys = 0x40000 + ((val & 0xFF) << 10) (e.g. 0x00FF -> 0x7FC00) for TBC->EXP RAG msg before SMR bit 4 + INT 0x29 */

/* A15 MMU Gate Array U210 SAG (Send Address Generator), RAG & SMR (0x1840..0x1980)
 * Waveform RAM physical address for SAG word_idx:
 *   phys = 0x40000 + (((MPR << 5) + (word_idx << 1)) & 0x3FFFE)
 * within EXP Waveform RAM window 0x40000..0x7FFFF.
 *
 * Handshaked SAG Write Display (SMR bit 9 = 0x0200):
 *   Streams words (or WCA min/max pairs when 0x1000 bit 0 = 1) to DSY IBCS FIFO
 *   with hardware backpressure (only pushes while DSY FIFO has room), raising
 *   SMR bit 3 + Slave1 IR0 (INT 0x28) when all (MLR - AC) words are accepted.
 *
 * Isolated Diagnostic Mode (0x1900 bit 0 = 0):
 *   - 5-level priority arbitrator queues pending masters:
 *       0=Refresh (0x1870), 1=SAG_Wr/Rd (0x1860), 2=RAG (0x1800..0x181C),
 *       3=CPU Waveform RAM write (0x40000..0x7FFFF), 4=SAG single-step (0x1900 bit 2=0).
 *   - Reading 0x1980 alternates ROW MA[7:0] then COL rol8(MA[15:8], 1) for the
 *     highest-priority pending master; COL read advances to the next master.
 *   - Writing 0x1980 diagnostic strobes:
 *       0x1E -> 0x1A pulses DTalk (SMR bit 2 + Slave1 IR2 INT 0x2A)
 *       0x8A -> 0x9A pulses RAG   (SMR bit 4 + Slave1 IR1 INT 0x29)
 */
#define IO_MMU_SAG_AC           0x1840U /* SAG Address Counter (AC) */
#define IO_MMU_SAG_MLR          0x1842U /* SAG Message Length Register (MLR, word count) */
#define IO_MMU_SAG_MPR          0x1846U /* SAG Message Pointer Register (MPR, 32-byte granule) */
#define IO_MMU_SMR              0x1860U /* A15 U210 Status/Mode Register (SMR; 0x007F = full reset) */

#define MMU_SMR_DIAG_RESET      0x007FU /* Full A15 MMU diagnostic reset (clears SMR/SAG/arb/IRQs) */
#define MMU_SMR_MODE_MASK       0x00E3U /* Mode configuration bits */
#define MMU_SMR_STS_MASK        0x001CU /* W1C status / IRQ bits [4:2] */
#define MMU_SMR_IRQ_DTALK       0x0004U /* Bit 2 (W1C): DTalk -> Slave1 IR2 (INT 0x2A) */
#define MMU_SMR_IRQ_SAG_DONE    0x0008U /* Bit 3 (W1C): SAG Done -> Slave1 IR0 (INT 0x28) */
#define MMU_SMR_IRQ_RAG_DONE    0x0010U /* Bit 4 (W1C): RAG Done -> Slave1 IR1 (INT 0x29) */
#define MMU_SMR_CMD_SAG_WR_DSY  0x0200U /* Bit 9 (W): Handshaked SAG Write Display (with backpressure) */
#define MMU_SMR_CMD_SAG_RD_DSY  0x0400U /* Bit 10 (W): SAG Read Display (DSY->EXP Waveform RAM) */
#define MMU_SMR_CMD_SAG_WR_TBC  0x0800U /* Bit 11 (W): SAG Write TBC / Digitizer command */

#define IO_WCA_COMP_A           IO_MMU_SAG_AC
#define IO_WCA_COMP_B           IO_MMU_SAG_MLR
#define IO_WCA_COMP_C           IO_MMU_SAG_MPR
#define IO_WCA_IRQ_CTRL         IO_MMU_SMR
#define IO_WCA_TIMING_0         0x1870U /* A15 MMU Refresh Address Register (diag prio 0 -> MA[7:0]) */
#define IO_MMU_REFRESH_ADDR     0x1870U /* Alias: A15 MMU Refresh Address Register */
#define IO_WCA_TIMING_1         0x1874U
#define IO_WCA_STATUS_HI        0x187EU /* A15 MMU Diag Master Status (0x0001=SAG, 0x0040=RAG) */
#define MMU_DIAG_STS_SAG_ACTIVE 0x0001U /* 0x187E bit 0: SAG active in isolated diag mode */
#define MMU_DIAG_STS_RAG_ACTIVE 0x0040U /* 0x187E bit 6: RAG active in isolated diag mode */
#define IO_WCA_MODE_REG         0x1900U /* A15 U530 Diag/Bus Control Latch (init 0x0005 at boot) */
#define IO_MMU_DIAG_CTRL        0x1900U /* Alias: A15 U530 External Bus / Diag Latch */
#define MMU_DIAG_EXT_BUS_EN     0x0001U /* Bit 0: 1 = external bus enabled; 0 = isolated diag mode */
#define MMU_DIAG_STEP_CLK       0x0002U /* Bit 1: rising-edge diagnostic step clock */
#define MMU_DIAG_NORMAL_SAG     0x0004U /* Bit 2: 1 = normal SAG run; 0 = single-step diag SAG */
#define IO_SYS_MEM_CONFIG       0x1980U /* A18 U832; R: bit 8=Expanded RAM, diag MA[7:0] mux; W: DTalk(1E->1A)/RAG(8A->9A) strobes */
#define SYS_MEM_CFG_EXPANDED    0x0100U /* Bit 8: 1 = Expanded RAM (heap to 0x7F00) */

/* ============================================================================
 * 6. Front Panel / Rotary Encoders / Knobs Interface (VLSI VF4157RC SDI ASIC)
 *    A14 U330 (0x2028..0x203C): Alps LA22661 dual 50-PPR encoders + LED latches
 * ============================================================================ */
#define IO_FP_CTRL_0            0x2028U /* Bit 1 (0x02): quadrature reset strobe (presets 0x202C/2E=0x3F) */
#define FP_CTRL0_QUAD_RESET     0x02U   /* Bit 1: preset 6-bit quadrature counters to 0x3F, clear 0x2030 bit 0 */
#define IO_FP_ENC_LO            0x202CU /* Knob 1: 6-bit counter [0..63], read in INT 0x38 ISR (F736:0000) */
#define IO_FP_ENC_HI            0x202EU /* Knob 2: 6-bit counter [0..63], read in INT 0x38 ISR (F736:0000) */
#define IO_FP_STATUS            0x2030U /* SDI status register */
#define IO_FP_LED_CTRL_0        0x2038U /* Front-panel LED latch 0 (bit 2 = RUN/STOP indicator) */
#define IO_FP_LED_CTRL_1        0x203AU /* Bits [7:5]: diag quadrature test clock (0xC0->0x80 dec, 0xA0->0x80 inc) */
#define IO_FP_LED_CTRL_2        0x203CU /* Bit 0 (0x01): raises Slave1 IR4 (INT 0x2C) SDI diag IRQ */
#define FP_LED_CTRL2_IRQ_TRIG   0x01U   /* Bit 0: assert Slave1 IR4 (INT 0x2C) */

/* ============================================================================
 * 7. Intel 8254 PIT, Intel 8279 Display/Kbd, RTC, Beeper & Jumpers (0x3100..0x3900)
 * ============================================================================ */
#define IO_PIT_CH0              0x3100U /* Ch0: 2 MHz / 40000 = 50 Hz system tick -> Master IR2 (INT 0x22) */
#define IO_PIT_CH1              0x3102U /* Ch1: 6 MHz (or 50 Hz CH0 cascade via 0x3200 bit 5) -> Slave2 IR0 (INT 0x38) */
#define IO_PIT_CH2              0x3104U /* Ch2: 6 MHz (or Wait/DIAGNSIG/RAS gated via 0x3200[7:6]) -> Slave2 IR1 (INT 0x39) */
#define IO_PIT_CTRL             0x3106U /* 8254 Mode/Command reg (Read-Back 0xD8 @ E1511; 1 wait pulse when gated) */
#define IO_PIT_IRQ_ACK          0x3200U /* A14 U720/U812B-13/U352B: R/W acks Ch0 IRQ; [7:5] gate PIT Ch1/Ch2 */
#define PIT_CFG_CH1_CASCADE     0x0020U /* Bit 5 (0x20): cascade PIT Ch1 from Ch0 50 Hz output (knob poll) */
#define PIT_CFG_WAIT_GATE       0x0040U /* Bit 6 (0x40): U352B gates wait-state pulses (0x8004) onto PIT Ch2 */
#define PIT_CFG_DIAGNSIG_L      0x0040U /* Legacy alias for bit 6 (U352B DIAGNSIG(L) gate) */
#define PIT_CFG_RAS_GATE        0x0080U /* Bit 7 (0x80): gates DRAM refresh RAS (with 0x8020 bit 1) onto PIT Ch2 */

#define IO_8279_DATA            0x3300U /* Intel 8279 Keyboard/Display/IR Touch Data port (A10 U103) */
#define IO_8279_CMD_STAT        0x3302U /* Intel 8279 Command/Status port (bit 7 = DU Clear-in-progress; 2 wait pulses) */
#define K8279_CMD_READ_SENSOR   0x50U   /* Read Sensor Matrix RAM (8 bytes, auto-increment from 0) */
#define K8279_CMD_WRITE_DISP    0x90U   /* Write Display RAM (auto-increment from 0) */
#define K8279_CMD_CLEAR_MASK    0xC0U   /* Clear command (bit 4=CD2, bits[3:2]=fill 00/01=0, 10=0x20, 11=0xFF) */
#define K8279_CMD_END_IRQ       0xE0U   /* End Interrupt / Error Mode Set (clears status & Master IR4) */
#define K8279_STAT_DU           0x80U   /* Status bit 7: Display Unavailable (clearing RAM, ~160 us) */

/* A9 IR Touchscreen 11x22 Beam Axis Mapping (Sensor RAM bytes 0..5, active-high = broken):
 *   Decoded in F5F3:06D1 / 078E (verified against live Extended Diagnostics & main UI):
 *   Horizontal X (560 px CRT width, left..right): sensor bits 0x2A..0x20 -> x = 0x2A - bit (0..10)
 *   Vertical Y   (704 px CRT height, top..bottom): sensor bits 0x1F..0x0A -> y = 0x1F - bit (0..21)
 *                                                  (slot_e >= 0x12 = menu split)
 */
#define TOUCH_X_BIT_MIN         0x20U
#define TOUCH_X_BIT_MAX         0x2AU
#define TOUCH_X_BEAMS           11U
#define TOUCH_Y_BIT_MIN         0x0AU
#define TOUCH_Y_BIT_MAX         0x1FU
#define TOUCH_Y_BEAMS           22U
#define TOUCH_Y_MENU_SPLIT      0x12U

/* A11 Front-Panel 11 Pushbuttons (8279 Sensor Matrix RAM bytes 6..7, active-low = pressed):
 *   Empirically verified against live EXP firmware & front_panel.c */
#define FP_BTN_BIT_WAVEFORM     0x30U   /* Byte 6 bit 0: WAVEFORM */
#define FP_BTN_BIT_TRIGGER      0x31U   /* Byte 6 bit 1: TRIGGER */
#define FP_BTN_BIT_MEASURE      0x32U   /* Byte 6 bit 2: MEASURE */
#define FP_BTN_BIT_STORE_RECALL 0x33U   /* Byte 6 bit 3: STORE/RECALL */
#define FP_BTN_BIT_ENH_ACC      0x34U   /* Byte 6 bit 4: ENHANCED ACCURACY */
#define FP_BTN_BIT_TOUCH_ONOFF  0x35U   /* Byte 6 bit 5: TOUCH PANEL ON/OFF */
#define FP_BTN_BIT_UTILITY      0x36U   /* Byte 6 bit 6: UTILITY */
#define FP_BTN_BIT_RUN_STOP     0x38U   /* Byte 7 bit 0: RUN/STOP */
#define FP_BTN_BIT_AUTOSET      0x39U   /* Byte 7 bit 1: AUTOSET */
#define FP_BTN_BIT_HARDCOPY     0x3AU   /* Byte 7 bit 2: HARDCOPY */
#define FP_BTN_BIT_SEQ_SETTING  0x3BU   /* Byte 7 bit 3: SEQUENCE SETTING */

/* 8279 Display RAM Byte 0 Front-Panel LED Bit Mapping (via F5F3:10FA lookup): */
#define FP_LED_BIT_WAVEFORM     0x01U   /* k8279_disp[0] bit 0: WAVEFORM */
#define FP_LED_BIT_TRIGGER      0x02U   /* k8279_disp[0] bit 1: TRIGGER */
#define FP_LED_BIT_MEASURE      0x04U   /* k8279_disp[0] bit 2: MEASURE */
#define FP_LED_BIT_STORE_RECALL 0x08U   /* k8279_disp[0] bit 3: STORE/RECALL */
#define FP_LED_BIT_ENH_ACC      0x10U   /* k8279_disp[0] bit 4: ENHANCED ACCURACY */
#define FP_LED_BIT_TOUCH_ON     0x20U   /* k8279_disp[0] bit 5: TOUCH PANEL ON */
#define FP_LED_BIT_UTILITY      0x80U   /* k8279_disp[0] bit 7: UTILITY */

#define IO_AUX_LATCH_3400       0x3400U /* A14 U700B: bit 0 = IRDIS(L) (0=IR LEDs off/sensor[0..5]=0xFF, 1=IR on; 0->1 raises INT 0x24) */
#define AUX_LATCH_IRDIS_L       0x01U   /* Bit 0: 1 = IR touchscreen LEDs enabled; 0 = disabled (all beams dark) */
#define IO_AUX_STAT_3700        0x3700U /* Intersil ICM7170 RTC (A14 U614): 1/100s counter (0..99) */
#define IO_AUX_STAT_3706        0x3706U /* Intersil ICM7170 RTC: seconds counter (0..59) */
#define IO_AUX_IRQ_STAT         0x3720U /* Intersil ICM7170 RTC ISR/Mask (bit 1=1/100s, bit 3=1s -> Slave2 IR6 INT 0x3E) */
#define IO_AUX_IRQ_CTRL         0x3722U /* Intersil ICM7170 RTC Command (bit 4 = 0x10 global IRQ enable) */
#define RTC_IRQ_100TH_BIT       0x02U   /* 0x3720 bit 1: 1/100s periodic interrupt */
#define RTC_IRQ_1SEC_BIT        0x08U   /* 0x3720 bit 3: 1-second periodic interrupt */
#define RTC_CTRL_IRQ_EN         0x10U   /* 0x3722 bit 4: enable RTC interrupts to Slave2 IR6 (INT 0x3E) */
#define IO_BEEPER_TONE          0x3800U /* 16-bit W: A14 555 timer + U212 Tone DAC (0x0100=en, [7:0]=pitch ~1.2-2.0 kHz) */
#define BEEPER_ENABLE_BIT       0x0100U /* Bit 8: 1 = beeper active; f ~= 192000 / (96 + dac) Hz (0x0100=~2.0 kHz, 0x013F=~1.2 kHz) */
#define IO_DIAG_JUMPERS         0x3900U /* R: [6:0]=active-low jumpers (0x7F=norm), [7]=Temp Comp; W: 8-bit SAR Temp DAC */
#define DIAG_JMP_POST_MODE_MASK 0x03U   /* Bits [1:0]: POST mode (0=bypass, 1=loop, 2=cont, 3=norm) */
#define DIAG_JMP_POST_BYPASS_L  0x04U   /* Bit 2 (active-low): 0 = Power-On Self-Test bypass */
#define DIAG_JMP_EXTDIAG_BYP_L  0x08U   /* Bit 3 (active-low): 0 = Extended Diagnostics bypass */
#define DIAG_JMP_BAUD_MASK      0x30U   /* Bits [5:4]: RS-232 default baud rate straps */
#define DIAG_JMP_NORMAL_DEFAULT 0x7FU   /* All pulled-up jumpers open (normal POST + Self-Test + ExtDiag) */
#define DIAG_TEMP_COMP_BIT      0x80U   /* R Bit 7: Temperature sensor comparator U120C-8 (1 when DAC <= ambient) */

/* ============================================================================
 * 8. GPIB IEEE-488 Controller (TI TMS9914A @ 0x4100..0x410E, even addresses)
 * ============================================================================ */
#define IO_GPIB_ISR0            0x4100U /* R: Interrupt Status 0 / W: Interrupt Mask 0 */
#define IO_GPIB_ISR1            0x4102U /* R: Interrupt Status 1 / W: Interrupt Mask 1 */
#define IO_GPIB_ADSR            0x4104U /* R: Address Status Register */
#define IO_GPIB_AUXCR           0x4106U /* R: Bus Status / W: Auxiliary Command Reg */
#define IO_GPIB_ADR             0x4108U /* W: Address Register */
#define IO_GPIB_SPMR            0x410AU /* R: Command Pass-Through / W: Serial Poll Mode */
#define IO_GPIB_PPR             0x410CU /* R: Parallel Poll Register */
#define IO_GPIB_DATA            0x410EU /* R: Data In (DIR) / W: Data Out (CDOR) */

/* ============================================================================
 * 9. RS-232 DUART (Signetics SCN2681 / Motorola MC68681 @ 0x4200..0x421E)
 *    A12 U311 (Std, Slave2 IR4 INT 0x3C) / U331 (Opt, Slave2 IR5 INT 0x3D)
 *    Local loopback (MR2A[7:6] = 10b = 0x80) feeds 3-byte RX FIFO (4th unread
 *    byte sets SRA bit 4 OE=0x10, cleared by CRA 0x40/0x20) and supports
 *    timed baud-rate loopback self-test (CSRA=0xBB, IMR bit 1 -> INT 0x3C).
 * ============================================================================ */
#define IO_DUART_MRA            0x4200U /* Mode Register A (MR1A / MR2A; MR2A[7:6]=10b local loopback) */
#define IO_DUART_SRA_CSRA       0x4202U /* R: Status Reg A (bit 0=RxRDY, 2=TxRDY, 3=TxEMT, 4=OE) / W: Clock Select A */
#define DUART_SRA_RXRDY         0x01U
#define DUART_SRA_TXRDY         0x04U
#define DUART_SRA_TXEMT         0x08U
#define DUART_SRA_OE            0x10U   /* 3-byte RX FIFO Overrun Error (sticky until CRA reset) */
#define DUART_MR2_LOOPBACK      0x80U   /* MR2A[7:6]=10b: internal local loopback */
#define IO_DUART_CRA            0x4204U /* W: Command Register A (0x10=rst MR, 0x20=rst Rx, 0x40=rst err) */
#define IO_DUART_RHRA_THRA      0x4206U /* R: Rx Holding A (3-byte FIFO) / W: Tx Holding A */
#define IO_DUART_IPCR_ACR       0x4208U /* R: Input Port Change / W: Aux Control */
#define IO_DUART_ISR_IMR        0x420AU /* R: Interrupt Status / W: Interrupt Mask (bit 1=RxRDYA -> INT 0x3C) */
#define IO_DUART_CTU            0x420CU /* Counter/Timer Upper */
#define IO_DUART_CTL            0x420EU /* Counter/Timer Lower */
#define IO_DUART_OPCR           0x421AU /* Output Port Configuration */
#define IO_DUART_OPR_SET        0x421CU /* Set Output Port Bits (assert RTS/DTR) */
#define IO_DUART_OPR_RST        0x421EU /* Reset Output Port Bits (deassert RTS) */

/* ============================================================================
 * 10. Centronics / Hardcopy Parallel Interface (Intel 8255A PPI) & System Latches
 * ============================================================================ */
#define IO_CENTRONICS_DATA      0x6200U /* 8255A Port A: latched output byte (raises Master IR6 INT 0x26 if INTEA=1) */
#define IO_CENTRONICS_STAT      0x6202U /* 8255A Port B: printer status (0xD8 idle; echoes Port A in PC4 loopback) */
#define IO_CENTRONICS_IN2       0x6204U /* 8255A Port C */
#define IO_CENTRONICS_CTRL      0x6206U /* 8255A Mode/BSR Ctrl (PC4 0x08/09=active-low loopback, PC6 0x0C/0D=INTEA; 4 wait pulses) */
#define PPI_BSR_LOOPBACK_ON     0x08U   /* BSR PC4=0: enable active-low internal Port A->Port B loopback */
#define PPI_BSR_LOOPBACK_OFF    0x09U   /* BSR PC4=1: disable internal loopback */
#define PPI_BSR_INTEA_OFF       0x0CU   /* BSR PC6=0: disable Master IR6 (INT 0x26) */
#define PPI_BSR_INTEA_ON        0x0DU   /* BSR PC6=1: enable Master IR6 (INT 0x26) */

#define IO_DIAG_LED_PORT        0x8002U /* Diagnostic POST LED latch (bit 6=run, bit 7=fail, [5:0]=code) */
#define IO_DIAG_CTRL_8004       0x8004U /* Bit 0 (0x01): Wait-state / DIAGNSIG pulse gate into PIT Ch2 (with 0x3200[7:6]) */
#define DIAG_CTRL_8004_WAIT_EN  0x01U   /* Bit 0: gate peripheral wait-state pulses (PIT=1, 8279=2, 8255=4) to PIT Ch2 */
#define IO_SYS_CTRL_8020        0x8020U /* Bit 0 (0x01): ROM wait gate; Bit 1 (0x02): DRAM refresh RAS -> PIT Ch2 */
#define SYS_CTRL_8020_ROM_WAIT  0x01U   /* Bit 0: ROM wait-state gate */
#define SYS_CTRL_8020_RAS_EN    0x02U   /* Bit 1: DRAM refresh RAS pulse enable into PIT Ch2 (with 0x3200 bit 7) */
#define IO_SYS_STAT_8040        0x8040U /* System status input (0x90 | (mmu_ctrl & 0x0F)) */

/* ============================================================================
 * 11. VRTX/86 Rev. 3.04 System Call Numbers (INT 0x79, AX = syscall_id)
 * ============================================================================ */
#define VRTX_SC_TCREATE         0x0000U
#define VRTX_SC_TDELETE         0x0001U
#define VRTX_SC_TSUSPEND        0x0002U
#define VRTX_SC_TRESUME         0x0003U
#define VRTX_SC_TPRIORITY       0x0004U
#define VRTX_SC_TINQUIRY        0x0005U
#define VRTX_SC_POST            0x0008U
#define VRTX_SC_PEND            0x0009U
#define VRTX_SC_GTIME           0x000AU
#define VRTX_UI_EXIT            0x0011U
#define VRTX_UI_TIMER           0x0012U
#define VRTX_SC_TSLICE          0x0015U
#define VRTX_UI_ENTER           0x0016U
#define VRTX_SC_LOCK            0x0020U
#define VRTX_SC_UNLOCK          0x0021U
#define VRTX_SC_QPOST           0x0026U
#define VRTX_SC_QPEND           0x0027U
#define VRTX_SC_QACCEPT         0x0028U
#define VRTX_SC_QCREATE         0x0029U
#define VRTX_INIT               0x0030U
#define VRTX_GO                 0x0031U

/* ============================================================================
 * 12. Kernel Data Structures (Segment 0x19CE & EFDB Task Table)
 * ============================================================================ */
typedef struct {
    uint8_t  priority;      /* VRTX task priority (lower = higher, 2..254) */
    uint8_t  tid;           /* VRTX task ID (1..20) */
    uint16_t entry_ip;      /* Entry point IP */
    uint16_t entry_cs;      /* Entry point CS */
    uint16_t stack_size;    /* Private stack size in bytes (allocated from seg 0x1130) */
    uint8_t  uses_fpu;      /* 1 = allocate 94-byte 80287 FPU save slot in seg 0x19CE */
    uint8_t  mmu_bank;      /* Initial port 0x00 value (0x01=Bank0, 0x05=Bank1) */
} vrtx_task_desc_t;

typedef struct {
    uint16_t active_task_count; /* +0x0000: 20 (normal) or 4 (diag mode) */
    uint16_t current_tid;       /* +0x0002: currently running VRTX task ID */
    uint32_t task_mbox[20];     /* +0x0004: per-task VRTX mailbox (sleep/wake) */
    uint16_t next_stack_off;    /* +0x0054: stack allocator cursor in seg 0x1130 */
    uint16_t init_creating;     /* +0x0056: 1 during boot task creation, 0 after */
    uint16_t next_queue_id;     /* +0x0058: VRTX queue ID allocator (starts at 1) */
    uint8_t  fpu_save_pool[0x524]; /* +0x005A..0x057D: 94-byte 80287 FNSAVE slots */
    uint16_t next_fpu_off;      /* +0x057E: next free 80287 slot offset */
    uint16_t cur_fpu_owner;     /* +0x0580: offset of task currently loaded in 80287 */
    uint16_t restart_fpu_off;   /* +0x0582: preserved FPU slot during task restart */
    uint32_t uptime_ms;         /* +0x0584: monotonic ms counter (+20 ms @ 50 Hz) */
    uint16_t heap_start_seg;    /* +0x0588: 0x4000 */
    uint16_t heap_cur_seg;      /* +0x058A: 0x4000 */
    uint16_t heap_end_seg;      /* +0x058C: 0x5F00 (std) or 0x7F00 (expanded RAM) */
} exp_kernel_cb_t;

/* Low-level I/O & Bank Switching Prototypes (Common ROM) */
uint16_t switch_ram_bank(uint16_t new_ram_bank);   /* EFEB:0618 */
uint16_t switch_rom_bank(uint16_t new_rom_bank);   /* EFEB:0638 */
void     mmu_pulse_strobe(void);                   /* EFEB:065F */
uint16_t fletcher16_rom_chip(const uint8_t *base); /* E201:0004 */

void     outw(uint16_t port, uint16_t val);        /* F7DE:0000 */
uint16_t inw(uint16_t port);                       /* F7DE:000C */
void     outb(uint16_t port, uint8_t val);         /* F7DE:0015 */
int16_t  inb(uint16_t port);                       /* F7DE:0021 */
uint16_t int_disable(void);                        /* F7DE:002B */
void     int_restore(uint16_t flags);              /* F7DE:002F */
void     int_enable(void);                         /* F7DE:0035 */

#endif /* TEK11801_EXP_HW_REGS_H */
