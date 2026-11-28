# Tektronix 11801 Time Base Controller (TBC) Firmware Reverse Engineering

Reverse-engineering documentation, annotated 80186 disassembly, reconstructed C source code, and symbol map for the **Tektronix 11801 Digital Sampling Oscilloscope Time Base Controller (TBC)** firmware (`firmware/tbc_80186.bin`, 256 KiB).

---

## 1. Executive Summary & Dual-Image Architecture

The TBC board is driven by an **Intel 80186** microprocessor (16-bit data bus, 20-bit real-mode address space) executing from 256 KiB of interleaved EPROM (`0xC0000..0xFFFFF`) backed by 128 KiB of static RAM (`0x00000..0x1FFFF`).

A key finding of this analysis is that `tbc_80186.bin` contains **two independently compiled and linked Intel iC-86 firmware executables**, one in each 128 KiB EPROM pair:

| EPROM Pair | Physical Range | Tektronix Tags | Role | C Runtime Lib | Entry Point |
|---|---|---|---|---|---|
| **U400 / U410** (`160-4384-05` / `160-4386-05`) | `0xE0000..0xFFFFF` | `0xF8` / `0xF9` | **Boot, Early Hardware POST, Extended Diagnostics, Interactive Exerciser & Executive Monitor** | `CS=0xEADE` (23 funcs) | `FFFF:0000 -> FFC0:0000 -> EEE5:0004` |
| **U300 / U310** (`160-4394-05` / `160-4385-05`) | `0xC0000..0xDFFFF` | `0xD8` / `0xD9` | **Operational Time Base Controller Firmware** (Custom 28-syscall RTOS, DMA IPC, Strobe/Trigger/Calibration, MCU A–D control) | `CS=0xC0CB` (13 funcs) | `DFFF:0000 -> C5C1:0009 -> C0F7:0048` |

Both ROM halves begin with interleaved Tektronix ROM headers (`Copr. (c)Tek, Inc., 1988,89` duplicated across even/odd byte lanes) carrying per-chip Fletcher-16 checksums and socket/location tags (`0xD8/0xD9` and `0xF8/0xF9`). Unused ROM space is padded with `0xCC` (`INT 3`).

After Power-On Self-Test (POST) succeeds, the Upper ROM enters an Executive IPC monitor loop. When the Executive Processor (80286) commands normal operation, the Upper ROM writes handoff magic (`0x1234`, `0xBCDE`) to top-of-RAM (`1FFF:0004..0006`), clears the diagnostic LEDs (`3000:001A = 0`), and executes `lcall DFFF:0000` (`EEE5:091A`) to transfer control to the Lower ROM Operational Firmware.

---

## 2. 80186 Chip Selects & Physical Memory Map

At hardware reset (`FFC0:0005..0027`, `FFC0:00D8`), the boot code configures the 80186 integrated Chip-Select Unit and relocates the 256-byte Peripheral Control Block (PCB) from I/O space (`0xFF00..0xFFFF`) into **memory space at `0x37F00..0x37FFF`**:

| 80186 Register | Port | Value | Decoded Configuration |
|---|---|---|---|
| **UMCS** | `0xFFA0` | `0xC03C` | 256 KiB ROM at `0xC0000..0xFFFFF`, 0 wait states, ignore READY (`R2=1`) |
| **LMCS** | `0xFFA2` | `0x1FFC` | 128 KiB Static RAM at `0x00000..0x1FFFF`, 0 wait states, ignore READY (`R2=1`) |
| **PACS** | `0xFFA4` | `0x303E` | `PCS0..PCS6` base at `0x30000..0x3037F` (128 B each), 2 wait states, ignore READY (`R2=1`) |
| **MMCS** | `0xFFA6` | `0x39F8` | `MCS0..MCS3` base at `0x38000..0x3FFFF`, 0 wait states, external READY (`R2=0`) |
| **MPCS** | `0xFFA8` | `0x84F9` | 32 KiB total MCS (4 × 8 KiB), `PCS` in **Memory space** (`MS=1`), `PCS5/6` active (`EX=1`), 1 WS |
| **RELREG** | `0xFFFE` | `0x337F` | Relocate 80186 internal PCB to **Memory space** `0x37F00..0x37FFF` (`37F0:0000`, `M/IO=1`) |

### Complete 20-Bit Physical Memory Map

| Physical Address | Segment:Offset | Size | Region / Function |
|---|---|---|---|
| `0x00000..0x0007F` | `0000:0000` | 128 B | 80186 Interrupt Vector Table (vectors `0x00..0x1F`) & boot handoff words |
| `0x00080..0x000A1` | `0008:0000` | 34 B | Inter-firmware POST / 34-bank slot presence status block |
| `0x00100..0x100FF` | `0010:0000` | 64 KiB | C Data Segment (`DS=0x0010`): globals, DMA rings, dispatch tables, shadows |
| `0x0CE50..0x0CF6B` | `0CE5:0000` | 284 B | RTOS Kernel private data segment (`C0F7` TCBs, timers, queues) |
| `0x10100..0x1EE1F` | `1010:0000` | ~59 KiB | Operational FW RTOS heap & task stacks (pre-filled with `0xFACE` guard) |
| `0x1EE30..0x1EFAF` | `1EE3:0000` | 384 B | RTOS kernel cold-start stack (`SS=1EE3, SP=0180`) |
| `0x1EFB0..0x1EFEF` | `1EFB:0000` | ~256 B | Calibration constants struct (`DS:0x013A`, offsets `+0xD2..+0xEA`) |
| `0x1FFF0..0x1FFFF` | `1FFF:0000` | 16 B | Upper->Lower FW handoff magic (`+4 = 0x1234`, `+6 = 0xBCDE`) |
| `0x20000..0x27FFF` | `2000:0000` | 32 KiB | Acquisition Shared Memory Banks 0 (`0x20000`) & 1 (`0x24000`) |
| `0x28000..0x2FFFF` | `2800:0000` | 32 KiB | Pipeline / Correction Table / Sampling Head Select RAM (`+0x7040`, `+0x7080`, `+0x7700`) |
| `0x30000..0x3007F` | `3000:0000` | 128 B | **PCS0**: TBC Control, Exec I/F Ctrl, Strobe Gen, Trigger, VCO/Ramp DACs, Cal ADC, Diag LEDs |
| `0x30200..0x302FF` | `3000:0200` | 256 B | **PCS4/PCS5**: 34-bank MCU Shared-Memory Arbiter & Group Status registers |
| `0x37F00..0x37FFF` | `37F0:0000` | 256 B | **Relocated 80186 Internal PCB** (PIC, Timers 0/1/2, Chip Selects, DMA0/DMA1) |
| `0x38000..0x3BFFF` | `3800:0000` | 16 KiB | **MCS0/MCS1**: Executive Processor Interface FIFO (`0x38000`/`0x38002`, loopback `0x3BFFE`) |
| `0x3C000..0x3FFFF` | `3C00:0000` | 16 KiB | **MCS2/MCS3**: Auxiliary Executive / Test memory window |
| `0x40000..0xBFFFF` | `4000:0000` | 512 KiB | **MCU A–D Shared Waveform Memory** (32 banks × 16 KiB, sentinel `0xFACE` at `+0x2804`) |
| `0xC0000..0xDFFFF` | `C000:0000` | 128 KiB | Lower ROM (U300/U310) — Operational TBC Firmware (`0xC0000..0xD43FF` + `0xDFFF0` stubs) |
| `0xE0000..0xFFFFF` | `E000:0000` | 128 KiB | Upper ROM (U400/U410) — Boot/POST/Diag/Exerciser (`0xE0000..0xF08FF` + `0xFFC00` boot) |

---

## 3. TBC Hardware Register Map (`PCS0` at `0x30000`, `RAM28` at `0x28000`)

All TBC board peripherals are memory-mapped through `PCS0` (`3000:0000`) and `PCS4/5` (`3000:0200`):

| Offset | Address | Access | Register Name | Description & Bitfields |
|---|---|---|---|---|
| `+0x00` | `0x30000` | R/W | `STROBE_LATCH_00` | Strobe/delay latch & dummy read target during gate trigger (`C2FFF`) |
| `+0x10` | `0x30010` | R/W | `EXEC_CTRL_STS` | **Read**: bit 10 (`0x0400`) = Exec TX FIFO Ready; bit 12 (`0x1000`) = 10-bit Cal ADC Busy; bits `[7:0]` = loopback. **Write**: `0x000E` = start DMA1 TX, `0x000F` = commit TX message, `0x10/30/50/90` = POST loopback/reset. |
| `+0x12` | `0x30012` | W | `STROBE_ARM` | Written with `0x0003` to arm strobe/trigger hardware (`C2FFF`, `E4722`) |
| `+0x14` | `0x30014` | R/W | `STROBE_GATE` | Write `0` to fire strobe gate; read to acknowledge/clear (`C2FFF`, `E4722`) |
| `+0x16` | `0x30016` | R | `STROBE_STS` | Strobe / acquisition hardware status |
| `+0x18` | `0x30018` | R/W | `CORCT_ADDR` | 8-bit Ramp Correction Table address (`0..255`, `EA352`) |
| `+0x1A` | `0x3001A` | R/W | `DIAG_LEDS_INT3ACK` | **Write**: Active-low diagnostic LEDs (`~(id+0x20)` running, `~(id+0x60)` fail, `0x0043` operational). **Read**: Clears external `INT3` latch (`CA77:0439`). |
| `+0x1C` | `0x3001C` | R/W | `STROBE_CTRL` | Strobe Gen & 24-bit Serial Pipeline Control: bits `[1:0]` mode (`1`=run, `2`=shift, `3`=load), bit 2 = clock/latch, bit 3 = serial data, bits `[9:8]` pipeline select (`0`=Dot Delay, `1`=Initial Dot Delay, `2`=Holdoff High), bit 14 (`0x4000`) = run enable, bit 15 (`0x8000`) = TDR/fast mode. |
| `+0x1E` | `0x3001E` | R/W | `CORCT_DATA_DMA1ACK` | **Write**: 12-bit Ramp Correction Table data (`0x000..0xFFF`, `EA352`, `C2FFF`). **Read**: Acknowledges DMA1 / Exec TX interrupt (`CA77:02B1`). |
| `+0x20` | `0x30020` | W | `TRIG_MUX_CTRL` | Trigger / VCO source multiplexer (`0x00`, `0x4C`, `0xFF`) |
| `+0x22` | `0x30022` | R/W | `TIMEBASE_MODE` | Timebase & Strobe Mode Control (`0x600E` base mask, `0x6020..0x60A2`; bit 0 = ext/int source, bit 4 = slope/lead-trail, bit 7 = holdoff arm) |
| `+0x24` | `0x30024` | W | `VCO_FINE_DAC` | 12-bit VCO Fine Frequency DAC (`0x000..0xFFF`, midscale `0x800`) |
| `+0x26` | `0x30026` | R/W | `VCO_COARSE_DAC` | 8-bit VCO Coarse Frequency DAC (`0x00..0xFF`, midscale `0x80`) |
| `+0x28` | `0x30028` | R/W | `HOLDOFF_LO_STS` | Holdoff lower 6 bits in bits `[7:2]` (`(holdoff & 0x3F) << 2`, `E595B`) & status readback |
| `+0x2C` | `0x3002C` | R/W | `RAMP_DAC_ADC` | **Write**: 12-bit Ramp / Trigger Level DAC (`0x400..0xC00`, midscale `0x800`). **Read**: 10-bit Calibration/Sense ADC (`((raw & 0xFF) << 2) \| ((raw >> 6) & 3)`, `E5A48`). |
| `+0x2E` | `0x3002E` | R/W | `DELAY_REG_2E` | 16-bit Delay / Pipeline test register (tested with `0x5555`/`0x55AA`/`0xAAAA`) |
| `+0x36` | `0x30036` | W | `TRIG_DLY_ADJ_DAC` | Trigger Delay Adjust / Temperature Compensation DAC (default `0xB4`) |
| `+0x40` | `0x30040` | W | `CORCT_WR_STROBE` | Write `0` to latch Correction Table / Pipeline entry |
| `+0x46` | `0x30046` | W | `HOLDOFF_RESET` | Write `0` to reset strobe/holdoff counter |
| `+0x4A` | `0x3004A` | R/W | `PIPELINE_RD_STS` | Pipeline serial shift readback / diagnostic status (`ED44B`, `E57BF`) |
| `+0x200..+0x2BC` | `0x30200..` | R/W | `MCU_ARB[0..33]` | Shared-memory arbiter control registers (Bank 0=`+0x200`, Bank 1=`+0x204`, MCU banks 2..33=`+0x240..+0x2BC` stride 4; group status at `+0x202`, `+0x242`, `+0x282`) |

Additional pipeline/head registers reside in `RAM28` (`0x28000`):
- `0x2F040` (`2800:7040`): Pipeline control (initialized to `0xFFEC` in `C6073`)
- `0x2F080` (`2800:7080`): Pipeline mode register (bit 0 set during strobe gating in `C2FFF`)
- `0x2F700` (`2800:7700`): 8-bit Sampling Head / Channel selector (`C2FFF`, `E4722`)

---

## 3a. Peripheral Chips in Memory & I/O Space (Known & Unknown)

All TBC peripherals except the initial reset-time 80186 Chip-Select configuration ports (`0xFFA0..0xFFFE`) are **memory-mapped** into the 80186's 20-bit physical address space after `boot_ffc0.asm` sets `MPCS = 0x84F9` (`PCS` in memory space) and `RELREG = 0x337F` (PCB relocated to memory space `0x37F00..0x37FFF`). Zero direct `IN`/`OUT` instructions execute in C code after boot.

### Known Peripheral Chips (Identified IC / Standard Family)

| Peripheral / IC Family | Address / Port Range | Bus / Chip Select | IRQ / DMA Wiring | Firmware Evidence |
|---|---|---|---|---|
| **Intel 80186 Integrated Peripheral Control Block (PCB)** — Programmable Interrupt Controller (PIC), 3× 16-bit Timers (T0/T1/T2), 2× DMA Channels (DMA0/DMA1), Chip-Select Unit (CSU) | Reset I/O `0xFFA0..0xFFFE` → relocated to MMIO `0x37F00..0x37FFF` (`37F0:0000`) | Internal PCB (`RELREG = 0x337F`, `M/IO=1`) | Vectors `0x08` (Timer 0), `0x0A` (DMA0), `0x0B` (DMA1), `0x0C..0x0F` (`INT0..INT3`), `0x12` (Timer 1), `0x13` (Timer 2) | Reset CSU programming (`boot_ffc0.asm`), IVT/PIC init (`isrs_ca77.asm`), POST #0..#3 (`E83E0`, `E8478`, `E861D`, `E7330`), DMA0/1 Executive IPC (`exec_ipc.c`) |
| **EPROMs U300 / U310 (Lower) & U400 / U410 (Upper)** — 4 × 64 KiB (27512 / 27C512-class interleaved even/odd byte-lane EPROMs, Tek P/N `160-4394-05`, `160-4385-05`, `160-4384-05`, `160-4386-05`) | `0xC0000..0xDFFFF` (U300/U310), `0xE0000..0xFFFFF` (U400/U410) | `UMCS = 0xC03C` (256 KiB, 0 WS, ignore READY) | None (read-only) | Interleaved headers (`0xC0000`, `0xE0000`), tags `0xD8/0xD9` & `0xF8/0xF9`, stackless Fletcher-16 byte-lane check (`E42E:011F`), Extended Diag strings `"U300"`, `"U310"`, `"U400"`, `"U410"` |
| **128 KiB Static RAM (Board Main SRAM)** — standard 16-bit interleaved SRAM array (e.g., 4 × 32 KiB 62256-class SRAMs) | `0x00000..0x1FFFF` | `LMCS = 0x1FFC` (128 KiB, 0 WS, ignore READY) | DMA0 target (`DS:0xA82A` 80-slot RX ring), DMA1 source (`DS:0xA7CA`) | Pre-RAM bus & march tests (`E42E:014C`, `E42E:01C4`), C DGROUP (`0010:0000`), RTOS heap (`1010:0000..1EE1:FFFF` filled with `0xFACE`), handoff magic (`1FFF:0004..0006`) |
| **Calibration / Battery-Backed NVRAM Window** (top-of-SRAM / NVRAM-backed calibration struct) | `0x1EFB0..0x1EFEF` (`1EFB:0000`, offsets `+0xD2..+0xEA`) | `LMCS` (`0x00000..0x1FFFF`) | None | `timebase_bg_calibration_step` (`C397D`) persists `vco_dly_adj`, `vco_fine_dac`, `vco_coarse_cal`, `ramp_gain_cal`, and slope/offset coefficients; Upper ROM string `"Battery"` (`0xE0330`) |

### Unknown / Custom / Unidentified Peripherals (Tektronix Custom ASICs, Gate Arrays, DACs/ADCs & Glue Logic)

Exact IC part numbers for the following board-specific Tektronix 11801 TBC subsystems are not identified in the ROM; all addresses, R/W bitfields, and functional roles below are derived directly from firmware disassembly and decompilation:

| Unidentified Peripheral / Subsystem | Physical Address(es) | Bus / CS | Observed R/W Behavior & Bitfields | Functional Hypothesis & Firmware Evidence |
|---|---|---|---|---|
| **Executive Processor 16-Bit IPC FIFO & Loopback Interface** | `0x38000..0x3BFFF` (`3800:0000` FIFO, `3800:0002` DMA1 TX port, `3800:3FFE` loopback) + `0x30010` (`PCS0+0x10`) + `0x3001E` (`PCS0+0x1E` read) | `MCS0`/`MCS1` (`MMCS = 0x39F8`, external READY) + `PCS0` | `0x30010` R: bit 10 (`0x0400`) = TX FIFO Ready, bits `[7:0]` = POST loopback (`0x10/30/50/90`); W: `0x000E` = start DMA1 TX, `0x000F` = commit EOM. `0x3001E` R: acks DMA1 TX IRQ. `0x38000` R/W: 16-bit bidirectional FIFO words (`0xBEEF` sync in diag). | Custom Tektronix dual-port / hardware FIFO bridge between 80286 Executive Processor (IBCS) and 80186 TBC; drives DMA0 RX (`0xB747`) and DMA1 TX (`0xB787`). Verified by POST #4–#7 & #9 (`EBAC2`, `EBB6A`, `EC1DE`, `EC640`, `E1A16`). |
| **MCS2/MCS3 Auxiliary Executive / Test Window** | `0x3C000..0x3FFFF` (`3C00:0000`) | `MCS2`/`MCS3` (`MPCS = 0x84F9`, 2 × 8 KiB) | Mapped by reset CSU alongside `MCS0/1` (total 32 KiB MCS). | Auxiliary Executive / diagnostic test memory window on the IBCS interface. |
| **Strobe Generator & 24-Bit Serial Delay Pipeline ASIC** | `0x30000` (`+0x00`), `0x30012` (`+0x12`), `0x30014` (`+0x14`), `0x30016` (`+0x16`), `0x3001C` (`+0x1C`), `0x30028` (`+0x28`), `0x3002E` (`+0x2E`), `0x30046` (`+0x46`), `0x30048` (`+0x48`), `0x3004A` (`+0x4A`) | `PCS0` (`PACS = 0x303E`, 2 WS) | `+0x1C` W/R: bits `[1:0]` mode (`1`=run, `2`=shift, `3`=load), bit 2 = serial clock, bit 3 = serial data, bits `[9:8]` target counter (`0`=Dot Delay, `1`=Initial Dot Delay, `2`=Holdoff Hi), bit 14 = run enable, bit 15 = TDR/fast mode. `+0x12` W: `0x0003` arm. `+0x14` W: `0` fire gate / R: clear. `+0x28` W: `(holdoff & 0x3F) << 2`. `+0x46` W: `0` reset holdoff. `+0x4A` R: serial shift readback. `+0x2E` R/W: 16-bit pipeline test reg (`0x5555`/`0xAAAA`). | Custom Tektronix Strobe Generator & 3-channel 24-bit digital delay pipeline gate array (`strobe_load_pipeline` `E595B`, `ic86_pipeline_shift_24bit` `F079D`, `timebase_program_and_gate` `C2FFF`, `diag_pipeline_shift_test` `ED44B`). |
| **Dual-DAC VCO / PLL Frequency Synthesizer** | `0x30024` (`+0x24` Fine), `0x30026` (`+0x26` Coarse), `0x30036` (`+0x36` Temp-Comp / Trigger Delay Adj) | `PCS0` | `+0x24` W: 12-bit Fine DAC (`0x000..0xFFF`, midscale `0x800`). `+0x26` R/W: 8-bit Coarse DAC (`0x00..0xFF`, midscale `0x80`). `+0x36` W: 8-bit Delay Adj / Temp-Comp DAC (default `0xB4`). Output pulse train feeds 80186 Timer 0 external clock (`T0CON = 0xE006`). | Unidentified 12-bit + 8-bit DACs driving the precision equivalent-time sampling VCO/PLL; calibrated in closed loop via Timer 0/Timer 1 (`cal_vco_fine_converge` `C1D93`, `cal_vco_frequency_step` `C33FD`). |
| **12-Bit Ramp / Trigger Level DAC & 10-Bit Calibration/Sense ADC** | `0x3002C` (`+0x2C`) + `0x30010` bit 12 (`ADC_BUSY`) | `PCS0` | `+0x2C` W: 12-bit Ramp/Trigger Level DAC (`0x400..0xC00`, midscale `0x800`). `+0x2C` R: 10-bit ADC unpacked as `((raw & 0xFF) << 2) \| ((raw >> 6) & 3)` after polling `+0x10 & 0x1000 == 0`. | Unidentified 12-bit DAC + 10-bit SAR/integrating sense ADC used for ramp linearity calibration (`C20BA`, `C49F7`), trigger level, and SDS Plot exerciser (`E5A48`, `E87C0`). |
| **256-Entry 12-Bit Ramp Linearization / Correction Table RAM** | `0x30018` (`+0x18` addr), `0x3001E` (`+0x1E` data W), `0x30040` (`+0x40` write strobe) | `PCS0` | `+0x18` W: 8-bit table index (`0..255`). `+0x1E` W: 12-bit DAC correction word (`0x000..0xFFF`). `+0x1C` W: `0x0007` write enable. `+0x40` W: `0` latch strobe. | Dedicated 256 × 12-bit fast SRAM LUT linearizing the equivalent-time strobe ramp (`corct_table_load_linear` `EA352`, `C2FFF`). |
| **Trigger Source Mux & Timebase Mode Controller** | `0x30020` (`+0x20`), `0x30022` (`+0x22`) | `PCS0` | `+0x20` W: Trigger/VCO source mux (`0x00`, `0x4C`, `0xFF`; selects Internal TDR, External, Delay Line 1/2, Mainframe, Freerun, Trigger Head). `+0x22` R/W: Timebase mode (`0x600E` mask, `0x6020..0x60A2`; bit 0 ext/int, bit 4 slope/lead-trail, bit 7 holdoff arm). | Custom trigger routing & timebase mode control latch (`CD00` IPC handlers, `E6EB` exerciser, `C2FFF`). |
| **Diagnostic LED Latch & External `INT3` Acknowledge** | `0x3001A` (`+0x1A`) | `PCS0` | W: active-low 8-bit diagnostic LED register (`~(id+0x20)` running, `~(id+0x60)` fail, `0x00FF` POST pass, `0x0000` handoff, `0x0043` operational). R: clears external `INT3` hardware interrupt latch (`CA77:0439`). | Board-level diagnostic status LED latch & `INT3` clear decode logic (`boot_ffc0.asm`, `EFDAC`, `isrs_ca77.asm`). |
| **Pipeline / Correction / Sampling Head Select Memory (`RAM28`)** | `0x28000..0x2FFFF` (`2800:0000`; key offsets `+0x7040`, `+0x7080`, `+0x7700`) | Board decode (32 KiB) | `0x2F040` W: `0xFFEC` pipeline control init (`C6073`). `0x2F080` R/W: pipeline mode (bit 0 set during strobe gate `C2FFF`). `0x2F700` W: 8-bit Sampling Head / Channel selector (`C2FFF`, `E4722`). | Custom memory-mapped pipeline control & sampling-head interconnect interface (`Head Interconnect Board` / `Strobe Drive Board` in FRU table `0xE11E6`). |
| **34-Bank MCU A–D Shared-Memory Arbiters & Waveform RAM** | Arbiters: `0x30200` (Bank 0), `0x30204` (Bank 1), `0x30240..0x302BC` (Banks 2–33, stride 4), Group Status `0x30202`/`0x30242`/`0x30282`; RAM: `0x20000..0x27FFF` (Banks 0–1) & `0x40000..0xBFFFF` (Banks 2–33, 32 × 16 KiB) | `PCS4`/`PCS5` (`3000:0200`) + direct bus decode (`0x20000`, `0x40000`) | Arbiter bit 0 probed during POST (`E1EDE`) to detect installed banks; `0xFACE` sentinel written to `+0x2804` of each active bank (`CB8BF`); `+0x2BA0 = 0xFF` & group status written in `D3889`; `INT2` (`CA77:0400 -> D388:05D2`) signals RTOS semaphore on MCU bank completion. | Custom Tektronix multi-port bus arbiter & 512 KiB + 32 KiB shared waveform acquisition memory connecting TBC to up to 4 Acquisition MCUs (MCU A–D). |

---

## 4. Interrupt, Timer, DMA & Custom RTOS Architecture

### Operational Firmware IVT (`CA77:001C`) & 80186 PIC (`37F0:0028..003E`)

| Vector | IVT Addr | Source | Handler (`CS:IP`) | Role |
|---|---|---|---|---|
| `0x00..0x07` | `0x0000..0x001C` | CPU Exceptions / NMI | `CA77:0237..0273` | Divide, Step, NMI, Breakpoint, Overflow, Bounds, Invalid Op, ESC |
| `0x08` | `0x0020` | **80186 Timer 0** | `CA77:0391` | External strobe/VCO pulse counter; increments `[0xB22A]` or signals RTOS |
| `0x0A` | `0x0028` | **80186 DMA0** | `CA77:0315` | **Executive IPC RX**: increments ring count `[0xA828]`, re-arms DMA0 (`0xB747`) into next 32-byte slot of 80-slot ring at `DS:0xA82A` |
| `0x0B` | `0x002C` | **80186 DMA1** | `CA77:02A4` | **Executive IPC TX**: acks `3000:001E`, polls `3000:0010 & 0x400`, commits `0x0F` -> `3000:0010` and `3800:0000` |
| `0x0C..0x0D` | `0x0030..0x0034` | `INT0` / `INT1` | `CA77:027C/0285` | Masked in operational FW (`IMASK = 0x0030`) |
| `0x0E` | `0x0038` | **`INT2`** | `CA77:0400` | Calls `D388:05D2` (signals RTOS semaphore 1) + EOI |
| `0x0F` | `0x003C` | **`INT3`** | `CA77:041B` | Sets `[0xA7C2] = 1`, acknowledges latch by reading `3000:001A` + EOI |
| `0x12` | `0x0048` | **80186 Timer 1** | `CA77:03B8` | Strobe/calibration measurement gate; signals RTOS event via `INT 1Fh (AL=7)` |
| `0x13` | `0x004C` | **80186 Timer 2** | `C0F7:00C8` | **RTOS 10 ms (100 Hz) System Tick**: calls `CA77:03E7` (`inc [0xB242]`, EOI) and advances RTOS timers (`C0F7:00E7`) |
| `0x1F` | `0x007C` | **Software `INT 1Fh`** | `C0F7:0099` | **Custom RTOS Syscall Dispatcher** (28 syscalls `AL=0x00..0x1B`, kernel `DS=0x0CE5`) |

### Custom 80186 RTOS (`CS=0xC0F7`)
The Operational Firmware runs on a compact custom multitasking kernel at `C0F7:0000` using `DS=0x0CE5` (12 TCB/queue nodes of 16 bytes each) and a dynamic heap at `1010:0000..1EE1:FFFF`:
- **`INT 1Fh` Syscalls (`0x00..0x1B`)**: Task creation (`AL=0x01`), sleep/delay, semaphore create/wait/signal (`AL=0x04/0x07/0x0E/0x10`), memory pool init (`AL=0x17`), scheduler control.
- **Primary Task**: `CA06:00EC` (`0xCA14C`, priority `0x80`, stack `0x2F0`), spawned by `C5C1:0098`.

---

## 5. Executive Processor IPC & MCU A–D Shared Memory Protocols

### Executive IPC (`0x38000` MCS0 + `0x30010` PCS0 + DMA0/DMA1)
- **Upper ROM (`E609`)**: Framed with `word[0]=peer_id`, `word[1]=words+1`, `word[2]=0xBEEF`, followed by payload. Uses polled DMA1 (`0xB687`) for TX and interrupt-driven DMA0 (`0xBF67`, 10 words) for RX. Extended Diagnostics announces via message `0x0313`; Exerciser announces via `0x0316`.
- **Operational FW (`CB70` / `D087F` / `D090C`)**:
  - **RX**: DMA0 (`0xB747`) continuously fills an **80-slot (`0x50`) × 32-byte ring buffer** at `DS:0xA82A` (10 words transferred per message). `D087F` pops messages and dispatches opcodes `0x00..0x6B` through a **108-entry function pointer table** at `DS:0x0894` (105 custom handlers installed by `D090C` across modules `CD00`, `CD5A`, `CD77`, `CD94`, `CDF4`, `CE59`, `CE82`, `CEAA`, `CEE1`, `CCC0`, `CCFC`, `D059`, `D0E5`, `D0FC`, `D10D`, `D10F`, `D19F`, `D363`, `C2A0`).
  - **TX**: `CB75E` looks up message word count in `DS:0xBC70[msg[0]]`, arms DMA1 (`0xB787`) to `0x38002`, writes `0x000E` to `3000:0010`, and writes the destination header to `3800:0000`; `ISR_DMA1` completes the handshake (`0x000F` -> `3000:0010`).

### MCU A–D 34-Bank Shared Memory (`CB8BF` / `EEE5:169C`)
- Supports 34 banks: Bank 0 (`0x20000`), Bank 1 (`0x24000`), and 32 MCU A–D banks starting at `0x40000`.
- Each bank is paired with an arbiter control register at `0x30200` (Bank 0), `0x30204` (Bank 1), and `0x30240..0x302BC` (Banks 2..33, stride 4).
- Active banks detected during POST are marked with the `0xFACE` sentinel at offset `+0x2804` and mapped into compact acquisition tables (`DS:0xB8F8`, `DS:0xB980`, `DS:0xBB6E`).

---

## 6. POST Diagnostics & Interactive Exerciser (Upper ROM)

1. **Pre-RAM Hardware POST (`FFC0:0000`)**: CPU register walking patterns (`0x5AA5`/`0xA55A`), `UMCS` readback, `RELREG=0x337F`, stackless ROM Fletcher-16 checksum verification (`E42E:011F`) of both byte lanes (U400/U410) using ROM return-address table `FFC0:0214..0223`, and two Static RAM tests (`E42E:014C`, `E42E:01C4`).
2. **C-Level POST Suite (`EEE5:0F5C`)**: Executes 10 tests from `E142:0004` covering Timers 0/1/2 (`E83E0`, `E8478`, `E861D`), Interrupts/PCB (`E7330`, `E1EDE`), and Executive Interface Control/DMA/Data/Handshake/Messages (`EBAC2`, `EBB6A`, `EC1DE`, `EC640`, `E1A16`). Faults display `~(id + 0x60)` on `3000:001A` and loop the failing test for oscilloscope probing.
3. **Interactive Exerciser (`mode == 2`, `E081A..E11DE`)**: Provides menus for VCO Coarse/Fine/Temp-Comp DACs & VCO Power, Strobe Pipeline (Initial Dot Delay, Dot Delay, Holdoff, Strobes/Dummy Strobes, Holdoff Arm, Lead/Trail), Trigger (Source: Internal TDR / External / Delay Line 1–2 / Mainframe / Freerun / Head; Slope, Coupling, Attenuation, Level, Delay Adj), Internal Clock (TDR) Rate & Drive, Between-Head Adjust, SDS Plot, Ramp DACs, Pipeline, Correction Table, Slow/Fast Count, Arbitor Test, and Shared Memory.

---

## 7. Compiler & ABI Notes

- **Compiler**: **Intel iC-86** (16-bit x86 Large Memory Model, 80186 instruction set).
- **Code Generation**: Uses 80186 instructions (`enter N, 0`, `leave`, `push imm8`, `imul reg, rm, imm8`, `pusha`/`popa`). Each translation unit is linked into its own paragraph-aligned `CS` segment.
- **Calling Convention**: Far calls (`lcall CS:IP`) with callee-cleanup (`retf N`) for fixed-argument functions; `AX` (16-bit) or `DX:AX` (32-bit) return values; `DS=0x0010` preserved as global data segment.
- **ROM-to-RAM `.data` Loader**: `F064:0004` (Upper ROM, from `E006:0000`) and `C5BA:0009` (Lower ROM, from `C006:0000`) copy `(uint16_t size, far void *dst, uint8_t data[])` records into RAM before `main`.

---

## 8. Coverage Summary (100% Byte Accounting)

All **262,144 bytes** (`0xC0000..0xFFFFF`) across both Lower ROM (U300/U310) and Upper ROM (U400/U410) are accounted for in [coverage.json](file:///home/yukidama/github/iiboi-fwre/re/tbc/coverage.json) with **0 unaccounted bytes** and **769 / 769 functions covered** (538 Ghidra Lower ROM + 217 Ghidra Upper ROM + 14 ASM/trampoline routines):

| Category | Bytes | % of 256 KiB | Key Regions / Notes |
|---|---:|---:|---|
| **Code** | 141,163 | 53.85% | Lower Operational FW (`0xC0C00..0xD4381`), Upper Boot/POST/Diag/Exerciser (`0xE1A16..0xF0843`, `0xFFC00..0xFFE13`, `0xFFFA0..0xFFFBA`) |
| **Data & Tables** | 7,508 | 2.86% | Lower `.data` (49 records), RTOS 28-syscall & priority tables, `CA77` ptrs; Upper `.data`, 4.2 KiB string pool, FRU/POST/Diag/Exerciser tables, stackless ROM return table |
| **ROM Headers** | 136 | 0.05% | Interleaved Tektronix copyright & Fletcher-16 checksum headers (`0xC0000..0xC0043`, `0xE0000..0xE0043`) |
| **Entry Vectors** | 20 | 0.01% | Lower cold/trap (`0xDFFF0..0xDFFF9`), Upper warm re-entry (`0xFFFE0..0xFFFE4`), CPU reset (`0xFFFF0..0xFFFF4`) |
| **Padding (`0xCC`)** | 113,317 | 43.23% | Unused `INT 3` (`0xCC`) EPROM fill and paragraph alignment gaps |
| **Unaccounted** | **0** | **0.00%** | **100.0% full-binary coverage** |
| **Total** | **262,144** | **100.00%** | **57 contiguous non-overlapping regions (`0xC0000..0xFFFFF`)** |

---

## 9. Deliverable Index

- **[README.md](file:///home/yukidama/github/iiboi-fwre/re/tbc/README.md)** — Architecture, hardware register map, and full-coverage reverse-engineering reference.
- **[coverage.json](file:///home/yukidama/github/iiboi-fwre/re/tbc/coverage.json)** — Exact 262,144-byte non-overlapping region accounting (`unaccounted_bytes = 0`, 769/769 functions).
- **[symbols.json](file:///home/yukidama/github/iiboi-fwre/re/tbc/symbols.json)** — Machine-readable map of segments, hardware/PCB registers, IVT vectors, all 28 RTOS syscalls, all 108 Executive IPC opcodes, 10 POST tests, and key functions.
- **Disassembly (`re/tbc/disasm/`)** — Byte-exact annotated 80186 assembly verified against `firmware/tbc_80186.bin`:
  - [boot_ffc0.asm](file:///home/yukidama/github/iiboi-fwre/re/tbc/disasm/boot_ffc0.asm) — Hardware reset (`FFFF:0000`), warm re-entry (`FFFE:0000 -> FFFA:0000`), `FFC0:0000` chip-select/POST boot, ROM return table, complete `E42E` stackless Fletcher-16 & SRAM tests, and `F06B` Upper ROM ISR trampolines.
  - [isrs_ca77.asm](file:///home/yukidama/github/iiboi-fwre/re/tbc/disasm/isrs_ca77.asm) — Complete `CA77` segment: far-pointer table, IVT/PIC init (`CA77:001C`), `cli`/`sti`, debug trap (`CA77:014E`), CPU exceptions `0x00..0x07`, and all hardware ISRs (DMA0, DMA1, Timer 0/1/2, INT2, INT3).
  - [rtos_c0f7.asm](file:///home/yukidama/github/iiboi-fwre/re/tbc/disasm/rtos_c0f7.asm) — Lower ROM entry (`DFFF:0000`, `C5C1:0009`, `C5C1:0048`), complete custom 28-syscall `INT 1Fh` RTOS (`C0F7:0000..085A`), and C-callable `INT 1Fh` wrappers (`C17CB..C1A4F`).
- **Reconstructed C Source (`re/tbc/src/`)** — Clean human-readable C covering all 652 C functions (with complete Ghidra 11.4.2 + 80186 decompilations), verified with `gcc -fsyntax-only -Wall -Wextra -Werror`:
  - [hw_regs.h](file:///home/yukidama/github/iiboi-fwre/re/tbc/src/hw_regs.h) — Complete 80186 PCB, TBC `PCS0`/`PCS4`, `RAM28`, Executive FIFO, and MCU shared-memory register definitions.
  - [tbc_internal.h](file:///home/yukidama/github/iiboi-fwre/re/tbc/src/tbc_internal.h) — Shared 80186 Real-Mode helper macros and forward declarations for all 755 Ghidra-discovered functions.
  - [crt_runtime.c](file:///home/yukidama/github/iiboi-fwre/re/tbc/src/crt_runtime.c) — Intel iC-86 C runtime library helpers (Lower `C0C0`/`C0CB`/`C5BA`/`C682` & Upper `EADE`/`EA3D`/`F064`/`F075`), `seg_to_phys20`, and 24-bit serial pipeline shifter.
  - [exec_ipc.c](file:///home/yukidama/github/iiboi-fwre/re/tbc/src/exec_ipc.c) — Executive Processor DMA0/DMA1 IPC protocols (Upper ROM `E609` and Operational FW `CB70`/`D087F`/`D090C`).
  - [ipc_handlers.c](file:///home/yukidama/github/iiboi-fwre/re/tbc/src/ipc_handlers.c) — Complete 108-opcode Executive IPC dispatch table (`0x00..0x6B`) and command handlers across all 18 Lower ROM modules (`CCC0..D10D`).
  - [timebase_strobe.c](file:///home/yukidama/github/iiboi-fwre/re/tbc/src/timebase_strobe.c) — Strobe pipeline loader, 256-entry correction table, 10-bit Cal ADC, master strobe/timer programmer, and 3-state background self-calibration.
  - [mcu_acq_main.c](file:///home/yukidama/github/iiboi-fwre/re/tbc/src/mcu_acq_main.c) — Main RTOS operational task (`CA14C`), 34-bank MCU A–D shared memory discovery (`CB8BF`), acquisition engine, and hardware shadow init.
  - [boot_post_diag.c](file:///home/yukidama/github/iiboi-fwre/re/tbc/src/boot_post_diag.c) — Upper ROM `diag_main`, `.data` copier, 10-test POST runner, and Operational FW handoff.
  - [diag_post_tests.c](file:///home/yukidama/github/iiboi-fwre/re/tbc/src/diag_post_tests.c) — Upper ROM hardware POST & Extended Diagnostic test suites (Timers 0/1/2, PIC/Interrupts, Exec I/F Ctrl/DMA/Data/Handshake, 34-bank probe, Pipeline shift).
  - [diag_exerciser.c](file:///home/yukidama/github/iiboi-fwre/re/tbc/src/diag_exerciser.c) — Upper ROM Interactive Hardware Exerciser (VCO/Strobe/Trigger/TDR/SDS Plot/Correction Table/Shared Memory).
