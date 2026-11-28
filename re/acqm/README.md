# Tektronix 11801 Acquisition MPU (ACQM, Board A25) Firmware Reverse Engineering

## 1. Overview & ROM Metadata

| Field | Value |
|---|---|
| **Instrument** | Tektronix 11801 Digital Sampling Oscilloscope |
| **Subsystem** | Acquisition MPU (**ACQM**), Board **A25** |
| **CPU** | Motorola **MC6809** (big-endian, 8-bit data bus, 16-bit address bus) |
| **EPROM** | `160-4288-05.bin` (64 KiB, 27512, socket `A25U611`) |
| **Firmware Image** | [acqm_6809.bin](file:///home/yukidama/github/iiboi-fwre/firmware/acqm_6809.bin) (`65,536` bytes) |
| **ROM Header (`0x0000..0x002F`)** | Fletcher-16 `0xF622`, BCD P/N `4288`, complement pair `0x00 0xFF`, tag `0xF0`, ASCII `"Copr. (c)Tek, Inc., 1987,1988"` |
| **Reset Vector (`0xFFFE..0xFFFF`)** | `0x82EF` (mirrored in both banks) |
| **Implementation Language** | **C** (compiled with a 6809 C compiler using 1st-arg-in-`D`, `S`-relative stack frames, IEEE 754 single-precision float with `"NaN(0):0000"` formatting — consistent with Tektronix LANDS / Introl-style 6809 C) + hand-written 6809 assembly startup, POST, banking trampoline, and ISR veneers (`0x80A8..0x83C4`) |

### Key Architectural Discoveries
1. **Two 32 KiB ROM Banks Mapped at `0x8000..0xFFFF`**:
   - **Bank 0** (file `0x0000..0x7FFF`, bank byte `0x00`): Core real-time acquisition engine, hardware drivers, sampling head Microwire EEPROM driver, 4-stage internal calibration engine, ISRs, and **embedded Xilinx XC2018 FPGA bitstream** (`0xF720..0xFFE9`, `0x08CA` = 2,250 bytes).
   - **Bank 1** (file `0x8000..0xFFFF`, bank byte `0x80`): Boot/main loop, Executive boot handshake, power-on & extended self-test suite (7 groups, 32 tests/exercisers), interactive service exercisers, printf/console formatting, and diagnostic IPC handlers.
   - Controlled by **bit 7 of MMIO `0x6830`** (`SYS_CTRL_BANK_REG`). Both banks share identical entry/trampoline/POST/ISR-veneer code at `0x80A8..0x83C4` and identical vector tables at `0xFFF0..0xFFFF`.
2. **Embedded Xilinx XC2018 FPGA Bitstream**:
   - Bank 0 `0xF720..0xFFE9` (`2,250` bytes = `18,000` bits) is serially shifted LSB-first into MMIO `0x6000` by `load_fpga_bitstream()` (`Bank 0 0x90EC`) at boot while `0x6830` bit 2 is asserted, then bit 2 is cleared to release the Acquisition FPGA/LCA into run mode.
3. **Dual-Port Shared RAM IPC with Executive (80286) & Endian Swapping**:
   - Because the Executive processor is a little-endian Intel 80286 and ACQM is a big-endian Motorola 6809, ACQM byte-swaps 16-bit words (`swap_bytes()` at `0x8173`: `EXG A,B; RTS`) and 32-bit floats (`swap_float()` at Bank 1 `0x9302`) across the shared mailbox at `0x2BA2..0x2C47`.

---

## 2. 6809 Memory Map

| Address Range | Size | Region | Notes |
|---|---|---|---|
| `0x0000..0x2A07` | ~10.5 KiB | **Waveform & Dual-Port RAM** | Acquired waveform buffers (normal & cal areas), Channel A/B dot data, `$2802` / `$2A06` markers. |
| `0x2A08..0x2BA1` | 410 B | **Shared Status & Sampling Head EEPROM Cache** | Tested by POST march test (`0x8352`). Includes Ch A/B dot counters (`$2A62`, `$2A64`), Head 1 EEPROM cache (`$2A66..$2AF9`, 148 B), Head 2 EEPROM cache (`$2AFA..$2B8D`, 148 B), and error status words (`$2B8E..$2BA1`). |
| `0x2BA2..0x2C47` | 166 B | **Executive ↔ ACQM IPC Mailbox** | Skipped by POST RAM march test so Executive boot handshake words survive reset! Contains status flags (`$2BA2`), RX opcode flag (`$2BA4`), TX ready flag (`$2BA6`), IRQ pending (`$2BA7`), RX payload (`$2BA8..$2BC7`, 32 B), TX payload (`$2BC8..$2C47`, 128 B). |
| `0x2C48..0x5FFF` | ~13.0 KiB | **ACQM Private SRAM & Stack** | Tested by POST march test (`0x836A`). Holds IPC command buffer (`$3C5A`), bank-call stack (`$3CE0` growing down, SP at `$3F7C`), far-call tables (`$3FCF..$40BE`), IPC dispatch tables (`$3F85`, `$40DF`), calibration tables, diagnostic results (`$427D`, 13 B/test), and main hardware stack (`S` initialized to `$5FDF`). |
| `0x6000..0x7FFF` | 8 KiB | **Memory-Mapped I/O (MMIO)** | Decoded into 5 peripheral blocks: `$6000`, `$6800`, `$6C00`, `$7000`, `$7400`. Accessed via constant pointer tables in ROM (`Bank 0 $F336..$F386`, `Bank 1 $EE18..$EE68`). |
| `0x8000..0xFFFF` | 32 KiB | **Banked EPROM Window** | Bank 0 (`$6830` bit 7 = 0) or Bank 1 (`$6830` bit 7 = 1). |

---

## 3. Bank Switching & Cross-Bank Call Trampoline

Both ROM banks contain a 40-entry (`0x3C` words = 120 bytes) export table at `0x8030..0x80A7`, where each entry is 3 bytes: `[target_hi, target_lo, bank_byte]` (`0x00` for Bank 0, `0x80` for Bank 1).

At boot (`0x8386..0x83AF`):
1. Bank 0's table (`0x8030..0x80A7`) is copied to RAM `$3FCF..$4046` (**far-call IDs `0..39`**).
2. Bank 1's table (`0x8030..0x80A7`) is copied to RAM `$4047..$40BE` (**far-call IDs `40..79`**).

Cross-bank calls invoke `far_call()` at **`0x80A8`** (identical in both banks):
- **Inputs**: `D` = `func_id` (`0..79`), stack `5,S` = `has_arg` flag, `6,S` = optional 1st argument (loaded into `D` before `JSR [,X]`).
- **Operation**:
  1. Masks IRQ & FIRQ (`LDB #$50; EXG B,CC`).
  2. Pushes `{prev_bank ($41EF), return_addr}` onto the dedicated bank-call stack (`$3F7C`, initialized to `$3CE0`, growing downward by 4 bytes per frame).
  3. Computes `X = $3FCF + 3 * func_id`, reads `target_bank = 2,X`.
  4. Updates `$41EF = target_bank` and writes bit 7 of `[$6830]` atomically.
  5. Restores `CC`, calls `JSR [,X]`.
  6. On return, preserves return value `D` in `Y`, pops `{prev_bank, return_addr}` from `$3F7C`, restores `$41EF` and `[$6830]` bit 7 atomically, restores `D` and `U`, and returns (`RTS`).

---

## 4. Hardware / MMIO Register Map

All MMIO accesses in C go through an identical 41-slot ROM pointer table (`Bank 0 $F336..$F386`, `Bank 1 $EE18..$EE68`):

| Address | Symbolic Name | R/W | Function & Bit Definitions |
|---|---|---|---|
| `0x6000` | `ACQ_STATUS_FPGA_REG` | R/W | **Read**: Acquisition & IRQ status (bit 7 = Dual-port/Exec semaphore busy, bit 6 = Exec/TBC IRQ pending, bit 5 = Ch A acq complete, bit 4 = Ch B acq complete). **Write**: Serial bitstream data port for Xilinx XC2018 FPGA configuration (LSB-first, `Bank 0 0x90EC`). |
| `0x6004` | `MEAS_TRANS_CNT_REG` | R/W | Measurement transition count: 4-bit inverted count (`0x0F - n`) per channel (bits 3:0 = Ch A, bits 7:4 = Ch B; `Bank 0 0xAEEB`). |
| `0x6008` | `ACQ_CTRL_REG` | R/W | Acquisition control bitfield (`Bank 0 0xACCA`): bit 5 = Ch A strobe/acq enable, bit 4 = Ch B strobe/acq enable, bit 1 = Ch A arm, bit 0 = Ch B arm, bits 7:6 = measurement config. |
| `0x600C` | `WFM_ADDR_CTR_A` | R | 16-bit waveform address/dot counter for Channel A (`Bank 0 0xAAFE`). |
| `0x600E` | `WFM_ADDR_CTR_B` | R | 16-bit waveform address/dot counter for Channel B (`Bank 0 0xAAFE`). |
| `0x6800..0x6803` | `EEPROM_HEAD1_*` | R/W | Sampling Head 1 (Ch 1/2) NMC9306/9346 Microwire EEPROM: `+0` CS (read bit 0 = DO), `+1` SK (clock), `+2` DI (data in), `+3` OE/dir (`Bank 0 0xDF52..0xE187`). |
| `0x6804..0x6807` | `EEPROM_HEAD2_*` | R/W | Sampling Head 2 (Ch 3/4) NMC9306/9346 Microwire EEPROM: `+0` CS (read `$6800` bit 1 = DO), `+1` SK, `+2` DI, `+3` OE/dir. |
| `0x6810` | `DIAG_LED_SWITCH_REG` | R/W | **Write**: 8 active-low diagnostic LEDs (`0xFA` ROM test, `0xF9` RAM test, `0xF8` Exec handshake, `0xF6` ROM fail halt, `0xF5` RAM fail scope-loop, `0xF3` handshake fail, `0xFB` test running, `0xFF` all off/pass). **Read**: Active-low board jumpers & head sense (bit 0 = bypass/normal jumper `$4213`, bit 1 = burn-in flag, bit 3 = burn-in loop jumper `$45D2`, bits 7:4 = sampling head presence sense). |
| `0x6820` | `BOARD_CTRL_6820` | R/W | Auxiliary board/head control register. |
| `0x6830` | `SYS_CTRL_BANK_REG` | R/W | System control & ROM banking: **bit 7** = ROM Bank Select (`0`=Bank 0, `1`=Bank 1), bit 5 = sys enable (set at reset), bit 4 = Ch B acq IRQ active, bit 3 = Ch A acq IRQ active, bit 2 = FPGA PROG/config mode (set at reset, cleared after bitstream load), bit 1 = cleared in burn-in mode. |
| `0x6C00` | `EXEC_IRQ_ACK_REG` | W | Write `0x01` to acknowledge/clear incoming TBC/Executive IRQ (raised by TBC write to `0x30200`, `Bank 0 0xAAAD`). |
| `0x6C10` | `EXEC_INT_REG` | W | Write value to clear TBC arbiter `0x30202` bit 0 (active-low) and assert TBC `INT2` (`Bank 0 0xAEE0`). |
| `0x6C20` | `MEAS_CTRL_6C20` | W | Measurement system control register. |
| `0x6C30` | `DOT_FILTER_SLOPE_REG` | W | Dot filter & transition slope register (shadowed in `$41D3`; 4 bits/ch: bit 3 = negative slope flag, bits 2:0 = `7 - filter_code`, `Bank 0 0xAEEB`). |
| `0x6C40`, `0x6C50` | `STROBE_CTRL_*` | W | Acquisition strobe / timing control registers (`Bank 0 0xA1F2`). |
| `0x6C60` | `CHB_ACQ_CLR_REG` | W | Write `0x01` to clear/re-arm Channel B acquisition counter (`Bank 0 0x84A3`). |
| `0x6C70` | `CHA_ACQ_CLR_REG` | W | Write `0x01` to clear/re-arm Channel A acquisition counter (`Bank 0 0x846A`). |
| `0x7000` | `DIAG_ADC_DATA_START` | R/W | **Write `1`**: Start Diagnostic ADC conversion. **Read**: 8-bit ADC conversion result (`Bank 0 0xAC44`). |
| `0x7004` | `INPUT_MUX_GAIN_REG` | R/W | Analog input multiplexer & coarse gain: bits 5:3 = Ch A input (`7 - sel`), bits 2:0 = Ch B input (`7 - sel`), bits 7:6 = x2/x20 attenuator/gain stage (`Bank 0 0xAC6C`, `0xACF0`). |
| `0x7008` | `MISC_ANALOG_CTRL_REG` | R/W | Miscellaneous analog switches & cal source enables (`Bank 0 0xAEBA`). |
| `0x700C` | `DIAG_ADC_MUX_REG` | W | Selects analog test node routed to Diagnostic ADC (`Bank 0 0xAC44`). |
| `0x7010` | `DIAG_ADC_STATUS_REG` | R | Bit 0 = Diagnostic ADC conversion complete (`1` = ready, `Bank 0 0xAC44`). |
| `0x7018`, `0x701A` | `VAR_GAIN_DAC_A/B` | W | 16-bit Variable Gain / Offset DAC latches for Ch A (`$7018`) and Ch B (`$701A`) (`Bank 0 0xAB5E`, `0xACF0`). |
| `0x7400..0x741C` | `DAC_MUX_AND_LATCHES` | W | Analog Board DAC subsystem: `$7400+n` = DAC mux/control bytes (`0xAEA9`), `$740D`/`$7411` (+2 trigger) = Comparator Ref / Offset DACs (`0xAE8C`), `$7415`/`$7419` (+2 trigger) = Signal Offset / S/H DACs (`0xACAD`), `$7402/$7404/$7408/$741C` = S/H function DAC strobes. |

---

## 4.1 Peripheral Chips in Memory Space (Known & Unknown)

All ACQM peripherals are memory-mapped into the 6809's 64 KiB address space (no separate I/O space on MC6809). Every MMIO register is accessed through the 41-entry ROM pointer table (`Bank 0 $F336..$F387`, `Bank 1 $EE18..$EE69`), covering 31 unique base addresses across 5 chip-select blocks (`0x6000`, `0x6800`, `0x6C00`, `0x7000`, `0x7400`). Cross-referenced against `070-7041-00` (Sec. 4, pp. 4-38..4-41; Sec. 5, p. 5-9) and `Tek_11801_11802_SM11_diagnostics.pdf` (pp. 153–158, 493–578) — see also [re/PERIPHERALS.md](file:///home/yukidama/github/iiboi-fwre/re/PERIPHERALS.md).

### Known Peripheral Chips & Memories

| Chip / Family | Board & U-Ref | Address Range | IRQ / Bus Wiring | Firmware & Manual Evidence |
|---|---|---|---|---|
| **Motorola `MC6809`** (8-bit MPU) | A25/A28 `U401` `<12>` (`670-9363-00`; Bus buffers `U410/U500/U510`, Addr Dec `U610`) | `0x0000..0xFFFF`, vectors `0xFFF0..0xFFFF` | `RESET`, `NMI`, `IRQ`, `FIRQ`, `SWI` | Native 6809 code, `DP=0`, `S=$5FDF` (`diag` pp. 153–154). |
| **`27512` EPROM** (`160-4288-05`, 64 KiB) | A25/A28 `U611` `<12>` | `0x8000..0xFFFF` (2 × 32 KiB via `0x6830[7]` `BANKSEL`) | `U611-1` driven by bank latch | Fletcher-16 `0xF622`, P/N `4288`, tag `0xF0` (`diag` p. 153). |
| **Xilinx `XC2018` LCA FPGA** (Hardware Measurement System LCA) | A25/A28 **`U820`** `<13>` | Config W: `0x6000` (LSB-first); `PROG`: `0x6830[2]`; Counters/Filter: `0x6004`, `0x600C/0E`, `0x6C30` | `DFCLKA` (`U820-31`), `DFCLKB` (`U820-37`), Transition/Dot Found | Embedded 2,250 B XC2018 bitstream at Bank 0 `$F720..$FFE9`; confirmed as **Hardware Measurement System LCA `U820`** (`diag` pp. 504, 527, 536). |
| **2× National `NMC9306` / `NMC9346`** (Microwire EEPROMs in Sampling Heads 1 & 2) | A25/A28 `U301` + `U300B` `<12>` → Head EEPROMs | `0x6800..0x6803` (Head 1), `0x6804..0x6807` (Head 2) | Bit-banged 4-wire Microwire (`CS/CLK/DI-O`) | 9-bit Microwire frames (`0x0180|addr`, `0x0140|addr`; `diag` p. 559). |
| **16 KiB Shared RAM & 8 KiB Scratchpad SRAM** | A25/A28 `U620` (`0x0000`), `U720` (`0x0001`), `U710` (`0x4000`) `<12>` | `0x0000..0x2C47` (Shared/Triple-Port), `0x2C48..0x5FFF` (Scratchpad) | Triple-port arbitrated between MC6809, TBC, and Flash ADCs (`070-7041-00` p. 4-40) | POST skips IPC mailbox `0x2BA2..0x2C47`; `diag` p. 496. |

### Board-Level & Analog Peripherals (`0x6000..0x7FFF`, U-Designators Confirmed, Commercial P/Ns Not Listed)

| Functional Block | Board & U-Ref | Address Range | Observed Behavior & Manual / Firmware Evidence | Status |
|---|---|---|---|---|
| **Measurement & A/D Strobe Generator** | A25/A28 `U901` `<13>` | `0x6008`, `0x6C40`, `0x6C50` | Enables Chan A/D A/B (pins 16–17), Meas Comparator A/B (pins 18–19), and LCA `U820` Dot Filters (pins 14–15) (`diag` pp. 500, 504, 527, 545). | U-ref confirmed; discrete/PAL. |
| **A/D Status & Interrupt Latches** | A25/A28 `U800` (A/D Status), `U1100B`/`U1111`/`U931C`/`U931D` (IRQ latches `<13>`), `U210` (TBC IRQ Latch `<14>`) | `0x6000` (R), `0x6C00`, `0x6C10`, `0x6C60`, `0x6C70` | Dual-port busy, Ch A/B done, TBC/Exec IRQ handshake (`diag` pp. 156, 490, 505, 531, 546). | U-refs confirmed; discrete TTL. |
| **FIRQ Timer** | A25/A28 `U120` `<12>` | Drives `FIRQ` (`0xFFF6`) | Periodic timer for head-presence debounce & Diag ADC monitor (`diag` p. 499). | U-ref confirmed; commercial P/N not listed. |
| **Front-Panel LEDs / Switches & Aux/Bank Latches** | A25/A28 `U100` (`0x6810` `<12>`); `0x6820`/`0x6830` `<12>` | `0x6810`, `0x6820`, `0x6830` | Active-low diag LEDs, jumpers, head sense, ROM bank bit 7, XC2018 `PROG` bit 2 (`diag` pp. 489, 500). | `U100` confirmed; `0x6820`/`0x6830` U-refs not listed. |
| **Diagnostic 8-Bit ADC & Input Muxes** | A24/A27 `U1410` (Diag A/D), `U1400` (Read Buf), `U1300` (Status), `U1401` (Mux Latch), `U1411`/`U1120`/`U1220`/`U1230`/`U1330` (Diag Input Muxes) `<11>` (`670-9364-00`) | `0x7000`, `0x700C`, `0x7010` | Converts ±1 V refs and all analog DAC test nodes (`VCREF`, `VOS`, `VGAIN`, `OSCOR`, `SHTDR`, `TDRDEL`) (`diag` pp. 500–509, 549–557). | U-refs confirmed; commercial ADC/mux P/Ns not listed. |
| **Analog Front-End, PGAs, 8-Bit Flash ADCs & Comparators** | A24/A27 `U301`/`U100` (Chan Input Mux A/B), `U1501` (Chan Mux Latch), `U430`/`U230` (PGA A/B), `U400`/`U200` (Meas Comp A/B), Chan A/D A/B (8-bit Flash) `<9>`; `U1500` (Head Dig Ctrl `<11>`) | `0x7004`, `0x7008` | Multiplexes 4 head inputs + cal refs (`+2V`, `-2V`, `+16mV`, `GND`) into ×2/×20 PGAs, 8-bit Flash ADCs (±1 V ref), and strobed timing comparators (`070-7041-00` pp. 4-38..39; `diag` pp. 500–537). | U-refs confirmed; commercial P/Ns not listed. |
| **Variable Gain Dual DAC** | A24/A27 `U1201` (Parts A & B) `<10>` | `0x7018` (Ch A), `0x701A` (Ch B) | Controls PGA A/B continuous gain (`×0.5..×5`) (`diag` pp. 504, 506). | U-ref confirmed; commercial DAC P/N not listed. |
| **Comparator Ref & Signal Offset 14-Bit DACs** | A24/A27 `U711`/`U710` (Comp Ref A/B), `U811`/`U810` (Signal Offset A/B) `<10>` | `0x740D..0x741B` | 14-bit (`-2.5 V..+2.5 V`) dual-byte loaded DACs (`070-7041-00` p. 4-39; `diag` pp. 508, 525). | U-refs confirmed; commercial DAC P/Ns not listed. |
| **Oscor, TDR Delay & Sampling Head Control Quad DACs** | A24/A27 `U1200` (a/b=Oscor, c/d=TDR Delay), `U1101` (Blow By), `U1100` (Loop Gain), `U900` (Head Offset), `U1000` (TDR Level) `<10>` | `0x7400..0x741C` | 8-bit quad DACs generating sampling head analog calibration/control voltages (`diag` pp. 509, 549–557). | U-refs confirmed; commercial DAC P/Ns not listed. |

---

## 5. Interrupt & Vector Table (`0xFFF0..0xFFFF`, Mirrored in Both Banks)

| Vector | Address | Handler Veneer | Bank 0 Target | Bank 1 Behavior | Purpose |
|---|---|---|---|---|---|
| `RSVD` | `0xFFF0` | `0x3F3F` | — | — | Unused (`0x3F` fill) |
| `SWI3` | `0xFFF2` | `0x8145` (`RTI`) | — | — | Unused (immediate return) |
| `SWI2` | `0xFFF4` | `0x8145` (`RTI`) | — | — | Unused (immediate return) |
| `FIRQ` | `0xFFF6` | `0x814A` (`PSHS A,B,DP,X,Y,U; JSR; PULS; RTI`) | `0x83F1` (`firq_handler`) | Far-call ID 0 -> Bank 0 `0x83F1` | Periodic timer / sampling head presence debounce (`0xAAB4`), diagnostic ADC monitor (`0x9991`), status flush (`0x9AC1`). |
| `IRQ` | `0xFFF8` | `0x8152` (`JSR; RTI`) | `0x8426` (`irq_handler`) | Far-call ID 1 -> Bank 0 `0x8426` (hooked to `0x8D12` during boot handshake) | Handles Ch A acq done (`$6000` bit 5), Ch B acq done (`$6000` bit 4), TBC/timer tick (`$6000` bit 6), and incoming Executive IPC commands (`$2BA4 != 0` -> `0x9B01`). |
| `SWI` | `0xFFFA` | `0x8146` (`JSR; RTI`) | `0x85A2` -> `0x9629` | Far-call ID 22 -> Bank 0 `0x85A2` | Fatal trap: blinks all 8 LEDs on `$6810` forever (`fatal_blink_leds`). |
| `NMI` | `0xFFFC` | `0x8156` (`JSR; RTI`) | `0x8582` (`nmi_handler`) | Far-call ID 2 -> Bank 0 `0x8582` | Urgent status flush (`0x9AC1`) / emergency stop. |
| `RESET` | `0xFFFE` | `0x82EF` | `0x82EF` -> POST -> Bank 1 `0x8B66` | `0x82EF` -> POST -> Bank 1 `0x8B66` | Hardware reset, ROM Fletcher-16 check, RAM walking-1 & march tests, far-call table copy, jump to `main()` in Bank 1. |

---

## 6. Compiler & ABI Analysis

- **Calling Convention**:
  - 1st scalar argument (`char`/`int`/pointer) passed in **`D`** (`B` for 8-bit).
  - Additional arguments pushed right-to-left on the hardware stack **`S`**.
  - Return value returned in **`D`** (`B` for 8-bit).
  - Caller cleans stack arguments (`LEAS N,S`).
  - Stack frames use **`S`-relative addressing** (`LEAS -N,S`); `U` is not used as a frame pointer (used freely as a scratch/pointer register and for the bank-call stack in `0x80A8`).
  - Callee saves incoming register argument onto stack (`PSHS A,B` or `PSHS B`) when needed.
- **Floating-Point & Runtime Library**:
  - IEEE 754 32-bit single-precision big-endian floats (`0x3F800000 = 1.0`, `0x40D55810 = 6.667`, `0x3F79A954 = 0.97524`).
  - Linked independently into **both** Bank 0 (`0xE821..0xF320`) and Bank 1 (`0xDC18..0xEE00`), including `printf`/`sprintf` formatting with `"NaN(0):0000"` (`Bank 1 0xFC71`).

---

## 7. Executive ↔ ACQM IPC Protocol

### Boot Handshake (`Bank 1 0x8BA7..0x8C2E`)
1. ACQM sets LEDs to `0xF8` and temporarily redirects IRQ (far-call slot 1 at `$3FD2`) to `Bank 1 0x8D12`.
2. Unless board jumper `$4213` or `$45D2` is installed, ACQM runs `exec_boot_handshake()` (`0x8CBE`): waits for Executive IRQ, bitwise-inverts 35 words (`0x23`) starting at `$2BA2` to verify shared-RAM bus integrity, pulses `$6C10`, and waits for Executive reply IRQ.
3. Checks `$2BA2`:
   - `0x3412` (little-endian `0x1234`): **Handshake passed** -> LEDs `0xFF`, `$2BA4 = 0xFF`, proceed to init.
   - `0xDCFE` (little-endian `0xFEDC`): **Diagnostic error** -> LEDs `0xE0`/`0xF0`, loop handshake.
   - Any other value: **Fatal mismatch** -> LEDs `0xF3`, halt.

### Runtime Command & Message Protocol
- **Executive → ACQM (`Bank 0 0x9B01`, `ipc_rx_isr`)**:
  - Executive writes little-endian payload to `$2BA8..$2BC7`, sets `$2BA4` non-zero, and triggers ACQM IRQ.
  - ACQM swaps opcode (`$2BA8`), checks `1 <= opcode <= 59` (`0x01..0x3B`), looks up word count in `$3F85[opcode]`, copies into `$3C5A` (byte-swapping all words for `opcode < 0x25`, raw copy + opcode swap for `opcode >= 0x25`), acknowledges IRQ (`$6C00 = 1`), clears `$2BA4 = 0`, and dispatches via `$40DF[opcode]`.
  - **Opcodes `0x01..0x24`**: Acquisition, signal path, DAC, sampling head, EEPROM, and calibration commands in **Bank 0**.
  - **Opcodes `0x26..0x3B`**: Diagnostic, self-test, exerciser, and console I/O commands routed via far-call ID 40 to **Bank 1 `0x83C5`** (jump table `0xEFDC..0xF007`).
- **ACQM → Executive (`Bank 0 0x9BC5`, `ipc_send_msg`)**:
  - Waits for `$2BA6 == 0`, writes payload to `$2BC8..$2C47` (byte-swapping words for message types `< 4`), sets bit 2 (`0x04`) in `$40DC`, sets `$2BA6 = msg_type`, and flushes status to `$2BA2` + pulses `$6C10` (`EXEC_INT_REG`) once `$6000` bit 7 (dual-port busy) is clear.

---

## 8. Diagnostics, Self-Tests & Calibration

### Diagnostic Tree (`Bank 1 0xEE6A..0xEF7B`)
- **7 Groups**: `Memory` (tests 3–6), `Interrupt` (test 7), `Control` (test 18), `Signal Path` (tests 19, 8–11, 28–29), `Measurement` (tests 16, 25–27), `Sample Head` (tests 12–15, 17, 20), `Exercisers` (tests 21–24, 30–31).
- **32 Entries** (`flag = 0x01` automated self-test; `flag = 0x35` interactive service exerciser):
  - Automated tests store 13-byte result records at `$427D + 13 * test_id` (`status_char` `'0'`=pass, plus 3×32-bit diagnostic data words) and map failures to probable FRUs (`0xEF74..0xEF7B`: *Acquisition MPU Board*, *Acquisition Analog Board*, *Acquisition Interconnect Board*, *Firmware Kit*).
  - Interactive exercisers: `Calibration` (Bank 0 `0xE188`), `DACs` (`0xBCEE`), `Signal Path` (`0xD37A`), `Meas Sys` (`0xC75A`), `Registers` (`0xD0AC`), `Ms Lvl Ver` (`0xCA80`).

### 4-Part Internal Calibration Engine (`Bank 0 0xBD2A..0xDF51`, `0xE188..0xE820`)
1. **Comparator Reference Cal** (`intcpt[POS/NEG]`, `slope[POS/NEG]`)
2. **Signal Offset Cal** (`x2_intcpt/slope`, `x20_intcpt/slope`)
3. **Offset Correction Cal** (`x2_oscor_zero[6]`, `x20_oscor_zero[6]`)
4. **Gain Cal** (`x2_net_gain[4]` nominal `[1.0, 2.0, 6.667, 10.0]`, `x20_net_gain[4]` nominal `[10.0, 20.0, 66.67, 100.0]`)

---

## 9. Coverage Summary

Full-binary byte-exact accounting of [acqm_6809.bin](file:///home/yukidama/github/iiboi-fwre/firmware/acqm_6809.bin) (`65,536` bytes across Bank 0 `0x0000..0x7FFF` and Bank 1 `0x8000..0xFFFF`), recorded in [coverage.json](file:///home/yukidama/github/iiboi-fwre/re/acqm/coverage.json):

| Category | Bytes | % of 64 KiB | Details |
|---|---:|---:|---|
| **Code** | `57,150` | `87.20%` | 488 functions (248 Bank 0 + 240 Bank 1), including shared boot/POST/trampoline, ISRs, 59 IPC handlers, MMIO & Microwire EEPROM drivers, 4-part calibration engine, 26 automated self-tests, 6 interactive exercisers, and C/IEEE-754 float/`_doprnt` runtimes (with 88 inline 4-byte float literals & 9 switch jump tables). |
| **Data & Tables** | `7,314` | `11.16%` | Embedded Xilinx XC2018 FPGA bitstream (`2,250` B), Bank 0 & Bank 1 ASCII string pools (`3,420` B), far-call export tables (`240` B), diagnostic group/test/FRU/IPC tables (`616` B), `_ctype_[]` (`257` B), vertical sensitivity/DAC/timing tables (`176` B), MMIO pointer tables (`164` B), calibration & exerciser menu tables (`377` B), POST jump tables (`16` B). |
| **ROM Headers** | `96` | `0.15%` | Bank 0 Tektronix header (`48` B: Fletcher-16 `0xF622`, P/N `4288`, tag `0xF0`, copyright) + Bank 1 reserved zero header (`48` B). |
| **Vector Tables** | `32` | `0.05%` | MC6809 hardware vectors `0xFFF0..0xFFFF` mirrored in Bank 0 (`16` B) and Bank 1 (`16` B). |
| **EPROM Padding** | `944` | `1.44%` | `0x3F` (SWI) unused fill: Bank 0 `0xF6E9..0xF71F` (`55` B), Bank 0 `0xFFEA..0xFFEF` (`6` B), Bank 1 `0xFC7D..0xFFEF` (`883` B). |
| **Unaccounted** | **`0`** | **`0.00%`** | **100.0% byte-verified** across all 35 non-overlapping regions (`0x0000..0xFFFF`). |
| **Total** | **`65,536`** | **`100.00%`** | **488 / 488 functions covered (100%).** |

---

## 10. Deliverable Index

- **Disassembly (`re/acqm/disasm/`)** — 100% byte-exact coverage of all `65,536` bytes:
  - [boot_vectors_banking.asm](file:///home/yukidama/github/iiboi-fwre/re/acqm/disasm/boot_vectors_banking.asm) — Bank 0 & Bank 1 ROM headers, far-call export tables (`$8030..$80A7`), shared boot/POST/trampoline/ISR veneers (`$80A8..$83C4`), and vector tables (`$FFF0..$FFFF`).
  - [bank0_drivers_isr_ipc.asm](file:///home/yukidama/github/iiboi-fwre/re/acqm/disasm/bank0_drivers_isr_ipc.asm) — Bank 0 `$83C5..$AFA4`: ISRs, acquisition core, far-call stubs, FPGA loader, 59-opcode IPC table init, IPC RX/TX, all 36 Bank 0 IPC handlers, and all MMIO drivers.
  - [bank0_cal_eeprom_crt_data.asm](file:///home/yukidama/github/iiboi-fwre/re/acqm/disasm/bank0_cal_eeprom_crt_data.asm) — Bank 0 `$AFA5..$FFEF`: sampling head EEPROM management, 4-part calibration engine, NMC9306/9346 Microwire driver, calibration exerciser, C/float runtime, Bank 0 data tables & strings, padding, and 2,250-byte Xilinx XC2018 FPGA bitstream.
  - [bank1_main_diag_ipc.asm](file:///home/yukidama/github/iiboi-fwre/re/acqm/disasm/bank1_main_diag_ipc.asm) — Bank 1 `$83C5..$BA44`: diagnostic IPC dispatcher & 22 handlers, Bank 0 far-call stubs, `acqm_main()`, Executive boot handshake, burn-in loop, test runner, FRU reporting, and all 26 automated self-tests.
  - [bank1_exercisers_crt_data.asm](file:///home/yukidama/github/iiboi-fwre/re/acqm/disasm/bank1_exercisers_crt_data.asm) — Bank 1 `$BA45..$FFEF`: console/menu I/O helpers, all 5 Bank 1 interactive service exercisers, C/float/`sprintf`/`_doprnt` runtime, Bank 1 data tables, `_ctype_[]`, 174-string pool, and tail padding.
- **Reconstructed C Source (`re/acqm/src/`)**:
  - [hw_regs.h](file:///home/yukidama/github/iiboi-fwre/re/acqm/src/hw_regs.h) — Complete MMIO registers, bitfields, POST LED codes, shared-RAM IPC structures, calibration structs, and RAM globals.
  - [boot_banking.c](file:///home/yukidama/github/iiboi-fwre/re/acqm/src/boot_banking.c) — POST, Fletcher-16, RAM walking-1/march tests, far-call banking, and Xilinx XC2018 FPGA loader.
  - [hw_drivers.c](file:///home/yukidama/github/iiboi-fwre/re/acqm/src/hw_drivers.c) — Analog/digital hardware drivers, DACs, Diagnostic ADC, sampling head management, and Microwire serial EEPROM driver.
  - [ipc_isr.c](file:///home/yukidama/github/iiboi-fwre/re/acqm/src/ipc_isr.c) — Interrupt handlers, Executive IPC receive/transmit, 59-opcode command table, Bank 0 far-call stubs, and all 36 Bank 0 IPC command handlers.
  - [bank0_calibration.c](file:///home/yukidama/github/iiboi-fwre/re/acqm/src/bank0_calibration.c) — Complete 4-part internal calibration engine (Comp Ref, Signal Offset, Offset Correction, Net Gain) and interactive calibration exerciser.
  - [bank0_helpers.c](file:///home/yukidama/github/iiboi-fwre/re/acqm/src/bank0_helpers.c) — Lifted C reconstructions of all 49 remaining Bank 0 internal subroutines (`$83C5..$E820`).
  - [main_diag.c](file:///home/yukidama/github/iiboi-fwre/re/acqm/src/main_diag.c) — `acqm_main()`, diagnostic IPC dispatcher & 22 handlers, Bank 1 far-call stubs, Executive handshake, burn-in mode, diagnostic runner, FRU reporting, and console/menu I/O.
  - [bank1_self_tests.c](file:///home/yukidama/github/iiboi-fwre/re/acqm/src/bank1_self_tests.c) — All 26 automated self-tests (Memory, Interrupt, Control, Signal Path, Measurement, Sample Head).
  - [bank1_exercisers.c](file:///home/yukidama/github/iiboi-fwre/re/acqm/src/bank1_exercisers.c) — All 5 Bank 1 interactive service exercisers (DACs, Meas Sys, Ms Lvl Ver, Registers, Signal Path & Wfm RAM).
  - [bank1_helpers.c](file:///home/yukidama/github/iiboi-fwre/re/acqm/src/bank1_helpers.c) — Lifted C reconstructions of all 62 remaining Bank 1 internal subroutines (`$83C5..$DC17`).
  - [crt_float_runtime.c](file:///home/yukidama/github/iiboi-fwre/re/acqm/src/crt_float_runtime.c) — MC6809 C compiler runtime, IEEE-754 single-precision float & 32-bit integer arithmetic, and `sprintf`/`_doprnt` formatter.
  - [rom_tables.c](file:///home/yukidama/github/iiboi-fwre/re/acqm/src/rom_tables.c) — Constant ROM data tables (vertical sensitivity/DAC/timing, MMIO pointers, walking-1/0 test patterns, FRU names, XC2018 bitstream metadata).
- **Machine-Readable Maps**:
  - [symbols.json](file:///home/yukidama/github/iiboi-fwre/re/acqm/symbols.json) — Complete symbol map of vectors, far-call table, MMIO registers, RAM globals, all 488 Bank 0/1 functions, 23 ROM data tables, and diagnostic groups/tests.
  - [coverage.json](file:///home/yukidama/github/iiboi-fwre/re/acqm/coverage.json) — Exact 65,536-byte region-by-region coverage accounting (`unaccounted_bytes = 0`).
