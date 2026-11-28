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
 * 0x00000 .. 0x2FFFF : Low Static RAM (192 KiB, verified by E006 POST 0x1D)
 *   seg 0x1130       : VRTX Task Stack Pool (0x7624 bytes, poisoned 0xABCD)
 *   seg 0x1897       : System/POST/Diagnostic Global Status Flags
 *   seg 0x18E1       : VRTX/86 System RAM (0x00ED paragraphs = 3,792 bytes)
 *   seg 0x19CE       : Executive Kernel Control Block (TID, FPU save areas,
 *                      per-task mailboxes, uptime_ms, heap bounds)
 * 0x30000 .. 0x3BFFF : Additional Low RAM (48 KiB, poisoned 0xF4F4 at boot)
 * 0x40000 .. 0x5EFFF : Dynamic Heap (standard RAM; extends to 0x7EFFF if
 *                      port 0x1980 bit 8 is set for expanded RAM)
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
 * ============================================================================ */
#define IO_MMU_BANK_CTRL        0x0000U
#define MMU_RAM_BANK_MASK       0x03U   /* Bits [1:0]: RAM / NVRAM bank (normal = 1) */
#define MMU_ROM_BANK_MASK       0x0CU   /* Bits [3:2]: ROM bank (0 = Bank0, 1 = Bank1) */
#define MMU_ROM_BANK_SHIFT      2U
#define MMU_BANK_BITS_MASK      0x0FU
#define MMU_STROBE_BIT          0x20U   /* Bit 5: hardware strobe / watchdog pulse */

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
#define INT_SYS_TICK_50HZ       0x22U   /* Master IR2: 8253 PIT Ch0 (20 ms) */
#define INT_IPC_COMM            0x24U   /* Master IR4: Intel 8279 Front Panel / IR Touch (A10 U103) */
#define INT_8279_FP_TOUCH       0x24U   /* Alias: A10 U103 8279 keyboard/touch IRQ */
#define INT_CENTRONICS          0x26U   /* Master IR6: Hardcopy / Centronics (8255A U430) */
#define INT_SPURIOUS_IR7        0x27U   /* Master IR7: Spurious */
#define INT_WCA_IRQ0            0x28U   /* Slave1 IR0: A15 MMU SAG Done (SMR 0x1860 bit 3) */
#define INT_MMU_SAG_DONE        0x28U   /* Alias: A15 MMU U210 SAG transfer complete */
#define INT_WCA_IRQ1            0x29U   /* Slave1 IR1: A15 MMU RAG Done (SMR 0x1860 bit 4) */
#define INT_MMU_RAG_DONE        0x29U   /* Alias: A15 MMU U210 RAG / Digitizer complete */
#define INT_WCA_IRQ2            0x2AU   /* Slave1 IR2: A15 MMU Display Talk Req (DTalk, SMR bit 2) */
#define INT_MMU_DTALK           0x2AU   /* Alias: A15 MMU U210 DTalk (DSY->EXP request) */
#define INT_DSY_IPC             0x2EU   /* Slave1 IR6: SAB82258A ADMA (A17 U800, 0x0A00..0x0A22) */
#define INT_ADMA_82258          0x2EU   /* Alias: Siemens SAB82258A-1N ADMA IRQ */
#define INT_FRONT_PANEL         0x38U   /* Slave2 IR0: Front Panel / Knobs / PIT Ch1 */
#define INT_GPIB                0x3AU   /* Slave2 IR2: GPIB IEEE-488 (TMS9914A) */
#define INT_RS232_DUART         0x3CU   /* Slave2 IR4: RS-232 SCN2681 DUART (Std) */
#define INT_AUX_DIAG            0x3DU   /* Slave2 IR5: RS-232 SCN2681 DUART (Opt) / Aux Diag */
#define INT_AUX_STATUS          0x3EU   /* Slave2 IR6: Intersil ICM7170 RTC (A14 U614, 0x3700..0x3722) */
#define INT_RTC_ICM7170         0x3EU   /* Alias: A14 U614 ICM7170 RTC IRQ */
#define INT_VRTX_SYSCALL        0x79U   /* Software: VRTX/86 Rev. 3.04 trap */
#define INT_VRTX_CONFIG_PTR     0x80U   /* Pointer:  VRTX Config Table @ EFDB:00C8 */

/* ============================================================================
 * 4. Siemens SAB82258A-1N (Intel 82258) 4-Ch ADMA Controller (A17 U800, 0x0A00..0x0A22)
 *    Confirmed via self-tests & manuals: 0x0A08 is the R/W General Control
 *    Register (GCR), NOT a DSY FIFO data port. EXP<->DSY IPC flows through
 *    the A15 MMU Gate Array U210 SAG/SMR registers (0x1840..0x1860).
 * ============================================================================ */
#define IO_ADMA_GMR             0x0A00U /* 8-bit General Mode Register (GMR) */
#define IO_ADMA_GCR             0x0A08U /* 16-bit R/W General Control Register (GCR) */
#define IO_ADMA_GBR             0x0A0AU /* 8-bit General Burst Register (GBR) */
#define IO_ADMA_GDR             0x0A0CU /* 8-bit General Delay Register (GDR) */
#define IO_ADMA_CPR0L           0x0A20U /* 16-bit Ch0 Command Pointer Low */
#define IO_ADMA_CPR0H           0x0A22U /* 16-bit Ch0 Command Pointer High */

/* Legacy macro aliases retained for reconstructed C source compatibility */
#define IO_DSY_IPC_CTRL         IO_ADMA_GMR
#define IO_DSY_IPC_DATA         IO_ADMA_GCR
#define IO_DSY_IPC_REG_A        IO_ADMA_GBR
#define IO_DSY_IPC_REG_C        IO_ADMA_GDR
#define IO_DSY_IPC_EXT0         IO_ADMA_CPR0L
#define IO_DSY_IPC_EXT1         IO_ADMA_CPR0H

/* ============================================================================
 * 5. A16 Waveform Compressor/Adder (WCA) & A15 MMU Gate Array U210 (0x1000..0x1980)
 * ============================================================================ */
#define IO_WCA_FIFO_BASE        0x1000U /* A16 U724 WCA Mode Latch (ports 0x1000..0x1008) */
#define IO_WCA_MODE_LATCH       0x1000U /* Alias: A16 U724 WCA Mode Latch */
#define WCA_MODE_TEST_ISOLATE   0x0004U /* Bit 2: 1 = WCA test/isolation mode (SAG stays local, isolated from DSY) */
#define IO_WCA_FIFO_CTRL        0x1002U /* A16 U130D WCARST / control */
#define IO_WCA_FIFO_ADDR        0x1004U
#define IO_WCA_FIFO_LEN         0x1006U
#define IO_WCA_FIFO_RESET       0x1008U /* Cleared to 0 during kernel init */

#define IO_WCA_REG_BASE         0x1800U /* 16-bit A15 MMU / WCA channel regs 0x1800..0x181C */
#define IO_WCA_CMD_REG          0x181CU /* A15 MMU RAG 1 KiB block index in Waveform RAM */
#define IO_MMU_RAG_BLK          0x181CU /* Alias: phys = 0x40000 + ((val & 0xFF) << 10) (e.g. 0x00FF -> 0x7FC00) for TBC->EXP RAG msg before SMR bit 4 + INT 0x29 */

/* A15 MMU Gate Array U210 SAG (Send Address Generator) & SMR (0x1840..0x1860)
 * Waveform RAM physical address for SAG word_idx:
 *   phys = 0x40000 + (((MPR << 5) + (word_idx << 1)) & 0x3FFFE)
 * within EXP Waveform RAM window 0x40000..0x7FFFF.
 */
#define IO_MMU_SAG_AC           0x1840U /* SAG Address Counter (AC) */
#define IO_MMU_SAG_MLR          0x1842U /* SAG Message Length Register (MLR, word count) */
#define IO_MMU_SAG_MPR          0x1846U /* SAG Message Pointer Register (MPR, 32-byte granule) */
#define IO_MMU_SMR              0x1860U /* A15 U210 Status/Mode Register (SMR) */

#define MMU_SMR_MODE_MASK       0x00E3U /* Mode configuration bits */
#define MMU_SMR_STS_MASK        0x001CU /* W1C status / IRQ bits [4:2] */
#define MMU_SMR_IRQ_DTALK       0x0004U /* Bit 2 (W1C): DTalk -> Slave1 IR2 (INT 0x2A) */
#define MMU_SMR_IRQ_SAG_DONE    0x0008U /* Bit 3 (W1C): SAG Done -> Slave1 IR0 (INT 0x28) */
#define MMU_SMR_IRQ_RAG_DONE    0x0010U /* Bit 4 (W1C): RAG Done -> Slave1 IR1 (INT 0x29) */
#define MMU_SMR_CMD_SAG_WR_DSY  0x0200U /* Bit 9 (W): SAG Write Display command */
#define MMU_SMR_CMD_SAG_RD_DSY  0x0400U /* Bit 10 (W): SAG Read Display command */
#define MMU_SMR_CMD_SAG_WR_TBC  0x0800U /* Bit 11 (W): SAG Write TBC / Digitizer command */

#define IO_WCA_COMP_A           IO_MMU_SAG_AC
#define IO_WCA_COMP_B           IO_MMU_SAG_MLR
#define IO_WCA_COMP_C           IO_MMU_SAG_MPR
#define IO_WCA_IRQ_CTRL         IO_MMU_SMR
#define IO_WCA_TIMING_0         0x1870U
#define IO_WCA_TIMING_1         0x1874U
#define IO_WCA_STATUS_HI        0x187EU
#define IO_WCA_MODE_REG         0x1900U /* A15 U530 Diag/Bus Control Latch (init 0x0005 at boot) */
#define IO_MMU_DIAG_CTRL        0x1900U /* Alias: A15 U530 External Bus / Diag Latch */
#define MMU_DIAG_EXT_BUS_EN     0x0001U /* Bit 0: 1 = external bus enabled; 0 = isolated diag mode (SAG not forwarded to DSY) */
#define IO_SYS_MEM_CONFIG       0x1980U /* A18 U832; Bit 8 (0x0100): 1 = Expanded RAM (heap to 0x7F00) */

/* ============================================================================
 * 6. Front Panel / Rotary Encoders / Knobs Interface (0x2028..0x203C)
 * ============================================================================ */
#define IO_FP_CTRL_0            0x2028U
#define IO_FP_ENC_LO            0x202CU /* Read in INT 0x38 ISR (F736:0000) */
#define IO_FP_ENC_HI            0x202EU /* Read in INT 0x38 ISR (F736:0000) */
#define IO_FP_STATUS            0x2030U
#define IO_FP_LED_CTRL_0        0x2038U
#define IO_FP_LED_CTRL_1        0x203AU
#define IO_FP_LED_CTRL_2        0x203CU

/* ============================================================================
 * 7. Intel 8253/8254 PIT, Intel 8279 Display/Kbd, Beep & Jumpers (0x3100..0x3900)
 * ============================================================================ */
#define IO_PIT_CH0              0x3100U /* Ch0: 50 Hz system tick (2 MHz / 40000) */
#define IO_PIT_CH1              0x3102U /* Ch1: Front-panel / periodic timer */
#define IO_PIT_CH2              0x3104U /* Ch2: Diagnostics / general timer */
#define IO_PIT_CTRL             0x3106U /* 8253/8254 Mode/Command register (Read-Back 0xD8 @ E1511) */
#define IO_PIT_IRQ_ACK          0x3200U /* Read/write to ack PIT tick latch; bit 6 (U352B) gates DRAM refresh RAS (DIAGNSIG(L)) onto PIT Ch2 (0x3104) */
#define PIT_CFG_DIAGNSIG_L      0x0040U /* Bit 6 of 0x3200 (U352B): gates DRAM refresh RAS onto 8254 PIT Ch2 */

#define IO_8279_DATA            0x3300U /* Intel 8279 Keyboard/Display/IR Touch Data port (A10 U103) */
#define IO_8279_CMD_STAT        0x3302U /* Intel 8279 Command/Status port (A10 U103) */

/* A9 IR Touchscreen 11x22 Beam Axis Mapping (decoded in F5F3:06D1 / 078E):
 *   Horizontal X (560 px CRT width) : sensor bits 0x20..0x2A -> x = 0x2A - bit (0..10)
 *   Vertical Y   (704 px CRT height): sensor bits 0x0A..0x1F -> y = 0x1F - bit (0..21)
 *                                     (slot_e >= 0x12 = menu split)
 */
#define TOUCH_X_BIT_MIN         0x20U
#define TOUCH_X_BIT_MAX         0x2AU
#define TOUCH_X_BEAMS           11U
#define TOUCH_Y_BIT_MIN         0x0AU
#define TOUCH_Y_BIT_MAX         0x1FU
#define TOUCH_Y_BEAMS           22U
#define TOUCH_Y_MENU_SPLIT      0x12U

#define IO_AUX_LATCH_3400       0x3400U /* 8-bit auxiliary output latch (A14 U700B IRDIS(L)) */
#define IO_AUX_STAT_3700        0x3700U /* Intersil ICM7170 RTC (A14 U614): 1/100s */
#define IO_AUX_STAT_3706        0x3706U /* Intersil ICM7170 RTC: seconds */
#define IO_AUX_IRQ_STAT         0x3720U /* Intersil ICM7170 RTC ISR/Mask (read in INT 0x3E F74C:00AD) */
#define IO_AUX_IRQ_CTRL         0x3722U /* Intersil ICM7170 RTC Command */
#define IO_BEEPER_TONE          0x3800U /* 16-bit audible alarm / tone generator */
#define IO_DIAG_JUMPERS         0x3900U /* Bits [1:0]: POST mode (0=bypass,1=loop,2=cont,3=norm) */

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
 * ============================================================================ */
#define IO_DUART_MRA            0x4200U /* Mode Register A (MR1A / MR2A) */
#define IO_DUART_SRA_CSRA       0x4202U /* R: Status Reg A / W: Clock Select A */
#define IO_DUART_CRA            0x4204U /* W: Command Register A */
#define IO_DUART_RHRA_THRA      0x4206U /* R: Rx Holding A / W: Tx Holding A */
#define IO_DUART_IPCR_ACR       0x4208U /* R: Input Port Change / W: Aux Control */
#define IO_DUART_ISR_IMR        0x420AU /* R: Interrupt Status / W: Interrupt Mask */
#define IO_DUART_CTU            0x420CU /* Counter/Timer Upper */
#define IO_DUART_CTL            0x420EU /* Counter/Timer Lower */
#define IO_DUART_OPCR           0x421AU /* Output Port Configuration */
#define IO_DUART_OPR_SET        0x421CU /* Set Output Port Bits (assert RTS/DTR) */
#define IO_DUART_OPR_RST        0x421EU /* Reset Output Port Bits (deassert RTS) */

/* ============================================================================
 * 10. Centronics / Hardcopy Parallel Interface & Diagnostic LEDs (0x6200, 0x8000)
 * ============================================================================ */
#define IO_CENTRONICS_DATA      0x6200U /* Parallel printer / plotter data */
#define IO_CENTRONICS_STAT      0x6202U /* Parallel printer status (BUSY/ACK/PE) */
#define IO_CENTRONICS_IN2       0x6204U
#define IO_CENTRONICS_CTRL      0x6206U /* Parallel strobe / IRQ enable */

#define IO_DIAG_LED_PORT        0x8002U /* Diagnostic POST LED latch (bit 6=run, bit 7=fail) */
#define IO_DIAG_CTRL_8004       0x8004U /* Diagnostic control / wait-state test */
#define IO_SYS_CTRL_8020        0x8020U /* System control latch */
#define IO_SYS_STAT_8040        0x8040U /* System status input */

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
