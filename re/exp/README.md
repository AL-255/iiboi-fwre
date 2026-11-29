# Tektronix 11801 Executive Processor (EXP) — Firmware Reverse Engineering

## 1. Executive Overview & Toolchain Fingerprint

| Property | Value |
|---|---|
| **Instrument** | Tektronix 11801 Digital Sampling Oscilloscope (`TEK/11801,V81.1`) |
| **Processor** | Intel 80286 (16-bit Real Mode, 16-bit data bus) + Intel 80287 Hardware FPU |
| **Firmware Images** | [exp_bank0_80286.bin](file:///home/yukidama/github/iiboi-fwre/firmware/exp_bank0_80286.bin) (512 KiB) & [exp_bank1_80286.bin](file:///home/yukidama/github/iiboi-fwre/firmware/exp_bank1_80286.bin) (512 KiB) — **896 KiB unique ROM** |
| **Reset Vector** | `FFFF:0000` (`EA 00 00 06 E0` → `ljmp E006:0000`); Fatal panic vector at `FFFF:0005` (`ljmp EFEB:0000`) |
| **RTOS** | **Hunter & Ready VRTX/86,88 Rev. 3.04 (1985)** at `0xF37B0..0xF475F`, syscall trap `INT 0x79`, config table `EFDB:00C8` (`INT 0x80`), 50 Hz (20 ms) tick, 20 static tasks (4 in diag mode) |
| **Compiler / ABI** | **Intel iC-86** (Large Memory Model, 80186/80286 codegen: `push imm16`, `imul r,r,imm`, `shr r,imm`): cdecl far calls (`lcall`/`retf`), `push si; push di; push bp; mov bp, sp` prologues, 32-bit far pointers in `DX:AX`, 80287 FPU runtime in `F9CA` (1,221+ call sites) |
| **Cataloged Functions** | **3,381 functions covered (100.0%) across 453+ code segments** (Common: 590; Bank 0: 1,326; Bank 1: 1,465) |
| **Byte Coverage** | **917,504 / 917,504 unique bytes (100.0%, 0 unaccounted)** — see [coverage.json](file:///home/yukidama/github/iiboi-fwre/re/exp/coverage.json) |

---

## 2. Memory & ROM Bank Architecture

The Executive uses an external MMU latch at **I/O Port `0x0000`** (`A17 U520`/`U530A`/`U430C-6`: `bits[1:0]` = 4×64 KiB banked NVRAM/RAM at `0x20000..0x2FFFF`, `bits[3:2]` = ROM bank at `0x80000..0xDFFFF`, `bit 5` = `GPSIG` rising-edge interrupt pulse via `J83-48` → TBC `INT3` `U760A-5`) to map two 384 KiB ROM banks beneath a fixed 128 KiB Common kernel/RTOS window at `0xE0000..0xFFFFF`.

| Physical Range | Size | Mapping / Sockets | Tags (b6) | Purpose |
|---|---:|---|---|---|
| `0x00000..0x003FF` | 1 KiB | Low SRAM | — | 80286 Real-Mode IVT (13 HW ISRs, `INT 0x79` VRTX, `INT 0x80` config ptr) |
| `0x00000..0x1FFFF` | 128 KiB | Low Static RAM | — | Tested by `E006` POST `0x1D`; holds POST stack (`0030:0400`), VRTX task stack pool (`seg 0x1130`, `0x7624` B, poisoned `0xABCD`), POST/diag flags (`seg 0x1897`), VRTX sys RAM (`seg 0x18E1`, `0xED` paras), Kernel Control Block (`seg 0x19CE`) |
| `0x20000..0x2FFFF` | 4×64 KiB | Banked NVRAM / CMOS SRAM | — | Selected by `0x0000[1:0]` (normal = Bank 1); Bank 0 `[0..3]` holds battery-backed confidence words `0xDEAD` / `0x2152` (checked by `E1811`) |
| `0x30000..0x3BFFF` | 48 KiB | Low RAM | — | Poisoned `0xF4F4` (`HLT`) at boot; 82258A ADMA Ch0 test descriptors (`3000:0000`) |
| `0x3C000..0x3FFFF` | 16 KiB | Non-Banked CMOS NVRAM | — | Battery-backed confidence words `0xDEAD` / `0x2152` at `0x3C000..0x3C003` (checked by `E1711`); boot count at `3C00:0028` |
| `0x40000..0x5EFFF` (`0x7FFFF`) | 124 / 256 KiB | Dynamic Heap & Waveform DRAM | — | Probed via port `0x1980` bit 8 (`0x5F00` standard, `0x7F00` expanded RAM); shared with A15 MMU SAG/RAG |
| `0x80000..0x9FFFF` (Bank 0) | 128 KiB | U240 / U230 Mem Xpn (`160-6518/6517-02`) | `0x98/0x99` | Extended Diagnostics (`DSS_*`, `EXPTEST_*`, `DTEX_*`, `DMM_*`), POST [9..23], Hardware Debugger, Tasks T03/T12/T14 (`0x9E4CF..0x9FFFF` unused `0xFF`) |
| `0xA0000..0xBFFFF` (Bank 0) | 128 KiB | U210 / U220 Mem Xpn (`160-5414/5415-04`) | `0xB8/0xB9` | GPIB/RS-232 Command Parser & ID (`TEK/11801,V81.1`), Hardcopy Spooler & HPGL/PCL/4692 Plotter, Measurement UI, Tasks T09/T18 |
| `0xC0000..0xDFFFF` (Bank 0) | 128 KiB | U630 / U730 (`160-5481/5482-04`) | `0xD8/0xD9` | Touchscreen Menu System, 16-byte Touch Grid, Storage/Recall, Calibration & GPIB/Delay Menus (`0xD57AA..0xDFFFF` = 42 KiB unused `0xFF`) |
| `0x80000..0x9FFFF` (Bank 1) | 128 KiB | U620 / U720 (`160-5483/5484-04`) | `0x9A/0x9B` | Fatal Panic Reporter (`847E:0347`), Waveform Math & Boxcar Smoothing (`951B:08C1`), Units/Scaling, Task T20 |
| `0xA0000..0xBFFFF` (Bank 1) | 128 KiB | U612 / U712 (`160-5485/5486-04`) | `0xBA/0xBB` | **47-class Parameter Database** (`AAE8:0009`/`0040`), 365-opcode Executive Dispatcher (`A4AB:0000`), Measurement Engine, Tasks T07/T16/T17 |
| `0xC0000..0xDFFFF` (Bank 1) | 128 KiB | U600 / U700 (`160-5487/5620-04`) | `0xDA/0xDB` | LL(1) Math Expression Parser (`C190:0000`), Trigger/TBC Sync (`C38A`, `D035`), 34-slot Calibration/Rev Query (`D1F6`), Task T19 (`0xD28FC..0xDFFFF` = 53 KiB unused `0xFF`) |
| `0xE0000..0xFFFFF` (Common) | 128 KiB | U250 / U240 (`160-5494/5495-04`) | `0xFA/0xFB` | Boot/POST (`E006`, `E035`), Fletcher-16 (`E201:0004`), GPIB Keywords (`0xEC000`), 107 Cross-Bank Trampolines (`EEB5..EEF0`), Kernel/VRTX Hooks (`EFEB`), ISRs (`F069`), Drivers (`F1D1..F78E`), VRTX/86 (`F37B`), C/80287 Lib (`F7DE..F9CA`) |

### Cross-Bank Calling & Interrupt Bank Safety
- **Atomic Bank Switchers**: `EFEB:0618` (`switch_ram_bank`) and `EFEB:0638` (`switch_rom_bank`) execute `pushf; cli; in al, 0; ...; out 0, al; push cs; push ret; iret` to update port `0x00` atomically and restore `IF`.
- **107 Cross-Bank Trampolines** in Common (42 targeting Bank 0, 65 targeting Bank 1) wrap banked calls — e.g. `EEB5:0000` switches to Bank 1, invokes `AAE8:0009` (`param_db_get`), and restores the caller's ROM bank (called 569 times from Bank 0).
- **Per-Task Bank & Lazy 80287 FPU Switching**: VRTX `tcreate` (`EFEB:036A`) and `tswitch` (`EFEB:0413`) hooks save/restore port `0x00` per task (so Bank 0 tasks run with `0x01` and Bank 1 tasks run with `0x05`) and perform lazy `fnsave`/`frstor` into 94-byte (`0x5E`) slots in segment `0x19CE`.
- **ISR Bank Safety**: All 13 hardware ISRs in `F069` save port `0x00`, switch to `0x05` (Bank 1) before invoking drivers, and restore port `0x00` prior to `iret` / VRTX `UI_EXIT`.

---

## 3. Hardware I/O Port & Interrupt Architecture

### Three Cascaded Intel 8259A PICs & All 13 Hardware ISRs

| Vector | IVT Off | PIC Line | ISR (`F069`) | Handler | Peripheral & I/O Ports |
|---:|---:|---|---|---|---|
| `0x22` | `0x0088` | Master IR2 | `F069:03E6` | `VRTX UI_TIMER` + `F1D1:07E2` | **50 Hz System Tick** — 8253 PIT Ch0 (`0x3100`/`0x3106`, 2 MHz / 40,000), ack `0x3200`; `uptime_ms += 20` |
| `0x24` | `0x0090` | Master IR4 | `F069:0259` | `F5F3:0C1B` | **Intel 8279 Front Panel / IR Touch** (`0x3300`/`0x3302`, A10 `U103`) — masks IR4, wakes Task T02 (`F5F3:00C0`) |
| `0x26` | `0x0098` | Master IR6 | `F069:02D4` | `F5CD:0039` | **Centronics Hardcopy TX** (`0x6200..0x6206`) |
| `0x27` | `0x009C` | Master IR7 | `F069:0430` | immediate EOI | Spurious IRQ7 |
| `0x28` | `0x00A0` | Slave1 IR0 | `F069:0326` | `F1D1:00F8` | **A15 MMU SAG Done** (`0x1860` bit 3 W1C) — SAG waveform/IPC transfer complete |
| `0x29` | `0x00A4` | Slave1 IR1 | `F069:03A5` | `F1D1:06D8` | **A15 MMU RAG Done** (`0x1860` bit 4 W1C) — RAG / digitizer event |
| `0x2A` | `0x00A8` | Slave1 IR2 | `F069:036E` | `F1D1:0674` | **A15 MMU Display Talk Req (`DTalk`)** (`0x1860` bit 2 W1C; diag strobe `0x1980` `0x1E→0x1A`) — DSY→EXP request |
| `0x2C` | `0x00B0` | Slave1 IR4 | diag vector | POST/diag | **VLSI `VF4157RC` SDI ASIC** (`0x203C` bit 0) — Front-panel rotary encoder / SDI diagnostic IRQ |
| `0x2E` | `0x00B8` | Slave1 IR6 | `F069:02EC` | `F78E:01A7` | **Siemens `SAB82258A` ADMA** (`0x0A00..0x0A22`, A17 `U800`; `0x0A00` bit 1 starts Ch0 Command Block at `CPR0` `0x0A20/22`; `0x0A08` = R/W GCR) |
| `0x38` | `0x00E0` | Slave2 IR0 | `F069:027B` | `F736:0000` | **Front-Panel Rotary Encoders** (`0x202C`/`0x202E` 6-bit counters, PIT Ch1 `0x3102` via `0x3200` bit 5 50 Hz cascade) |
| `0x39` | `0x00E4` | Slave2 IR1 | diag vector | POST/diag | **Intel `8254` PIT Ch2** (`0x3104`, 6 MHz or gated Wait/`DIAGNSIG(L)`/RAS via `0x3200[7:6]`, `0x8004[0]`, `0x8020[1]`) |
| `0x3A` | `0x00E8` | Slave2 IR2 | `F069:029D` | `F523:0157` | **GPIB IEEE-488 (TI TMS9914A)** (`0x4100..0x410E` even ports) |
| `0x3C` | `0x00F0` | Slave2 IR4 | `F069:00C9` | inline asm | **RS-232 (Signetics SCN2681 DUART)** (`0x4200..0x421E`; 1024 B ring, XON/XOFF + RTS; 3-byte RX FIFO OE + baud loopback) |
| `0x3D` | `0x00F4` | Slave2 IR5 | `F069:0237` | `F7C9:0000` | Aux / Diagnostic IRQ (Opt RS-232 DUART `U331`) |
| `0x3E` | `0x00F8` | Slave2 IR6 | `F069:0304` | `F74C:00AD` | **Intersil `ICM7170` RTC** (`0x3700..0x3722`, `0x3720` ISR → Bank 1 `AAE8:0040` event posts) |

Key additional I/O ranges (all documented in [hw_regs.h](file:///home/yukidama/github/iiboi-fwre/re/exp/src/include/hw_regs.h)):
- `0x0000`: MMU Bank Control Latch (`bits[1:0]` = 4×64 KiB banked NVRAM at `0x20000`, Bank 0 & `0x3C000` hold `0xDEAD`/`0x2152` battery confidence words; `bits[3:2]` = ROM bank `0x01`=Bank 0 / `0x05`=Bank 1; `bit 5` = `GPSIG` → TBC `INT3`).
- `0x1000..0x1008` (A16 WCA): Hardware min/max vector compressor (`0x1000` W `U724`: bit 0 = compress, bit 1 = vectored, bit 2 = test/isolate; `0x1000` R = X/Y 2-bit/byte magnitude comparators in high byte + ALLNULL/MMund/Null/Undr/Over/State in low byte; `0x1002` W = `WCARST` / R = saturating signed 16-bit adder `sat16(last + offset)` preserving `0x8000` NULL; `0x1004` = compression factor; `0x1006` = 16-bit signed offset; `0x1008` W = MIN-first comparator readback select).
- `0x1800..0x1980` (A15 MMU Gate Array `U210` & `U530`/`U832`): SAG (`0x1840` AC, `0x1842` MLR, `0x1846` MPR, `phys = 0x40000 + (((MPR << 5) + (word_idx << 1)) & 0x3FFFE)`), RAG `0x181C` 1 KiB block index (`phys = 0x40000 + ((val & 0xFF) << 10)`), SMR `0x1860` (`0x007F` full reset, `0x00E3` mode, `0x001C` W1C IRQs, `0x0200` handshaked SAG Write Display with IBCS backpressure → `INT 0x28`, `0x0400` SAG Read Display, `0x0800` SAG Write TBC), `0x1870` Refresh Addr, `0x187E` diag active master (`0x0001`=SAG, `0x0040`=RAG), `0x1900` (`U530`: bit 0 = ext bus enable, bit 1 = diag step clock, bit 2 = normal SAG), `0x1980` (R normal: bit 8 = expanded RAM; R isolated diag: `MA[7:0]` ROW/COL mux across 5-level priority arbitrator `0=Refr, 1=SAG_Wr, 2=RAG, 3=SAG_Rd/CPU, 4=SAG_Step`; W diag strobes: `0x1E→0x1A` DTalk → `INT 0x2A`, `0x8A→0x9A` RAG → `INT 0x29`).
- `0x3200`/`0x8004`/`0x8020`: 8254 PIT (`0x3100..0x3106`, CH0=2 MHz, CH1/CH2=6 MHz) control & wait-state/`DIAGNSIG(L)`/RAS gating (`0x3200` bit 5 = 50 Hz CH0→CH1 cascade, bit 6 = wait-state gate with `0x8004[0]` [PIT=1, 8279=2, 8255=4 pulses], bit 7 = DRAM refresh RAS gate with `0x8020[1]` → CH2 `INT 0x39`).
- `0x3300`/`0x3302` & `0x3400` (Intel 8279 `A10 U103` & `IRDIS(L)`): 11×22 IR touchscreen (bytes `0..5` active-high: X left..right = `0x2A..0x20` → `0x2A - bit`, Y top..bottom = `0x1F..0x0A` → `0x1F - bit`, `slot_e >= 0x12` = menu split; `0x3400` bit 0 `IRDIS(L)` `0`=all dark `0xFF`, `1`=enabled), 11 active-low front-panel buttons (bytes `6..7`: `0x30`=WAVEFORM, `0x31`=TRIGGER, `0x32`=MEASURE, `0x33`=STORE/RECALL, `0x34`=ENHANCED ACCURACY, `0x35`=TOUCH PANEL ON/OFF, `0x36`=UTILITY, `0x38`=RUN/STOP, `0x39`=AUTOSET, `0x3A`=HARDCOPY, `0x3B`=SEQUENCE SETTING), Display RAM `k8279_disp[0]` LEDs (`bit 0`=WAVEFORM, `1`=TRIGGER, `2`=MEASURE, `3`=STORE/RECALL, `4`=ENHANCED ACCURACY, `5`=TOUCH PANEL ON, `7`=UTILITY; `0x2038` bit 2 = RUN/STOP).
- `0x3800`: 555 timer + `U212` Tone DAC audible beeper (`0x0100` enable, `[7:0]` pitch divider `f ≈ 192000 / (96 + dac)` Hz, ~1.2–2.0 kHz: `0x0100` ≈ 2000 Hz, `0x013F` ≈ 1207 Hz); `0x3900`: active-low pulled-up jumpers `[6:0]` (`0x7F` = normal, `[1:0]` = POST mode, bit 2 = POST bypass, bit 3 = ExtDiag bypass, `[5:4]` = baud), bit 7 = Temp Sensor comparator (R), writes = 8-bit SAR Temp DAC; `0x8002`: Diagnostic POST LED & Scope-Trigger Latch.

---

## 4. Peripheral Chips in Memory & I/O Space (Known & Unknown)

Exhaustive static scanning of every direct `IN`/`OUT` instruction and I/O wrapper call (`F7DE:0000/000C/0015/0021`, `E07C..E080`) across all 896 KiB of EXP ROM (Common, Bank 0, and Bank 1) accounts for every hardware peripheral accessed by the Executive Processor. Cross-referencing with the Tektronix 11801 Service Manual (`070-7041-00`), 11801C Service Manual (`070-9972-02`), and 11801/11802/SM-11 Diagnostics Manual (`Tek_11801_11802_SM11_diagnostics.pdf`) identifies the exact board, U-designator, and commercial/Tektronix IC part number for almost every peripheral (see also [re/PERIPHERALS.md](file:///home/yukidama/github/iiboi-fwre/re/PERIPHERALS.md)).

### 4.1 Known Peripheral Chips

| IC / Chip Family | Board & U-Ref (Tek / Mfr P/N) | Address / I/O Range | IRQ / Bus Wiring | Firmware & Manual Evidence |
|---|---|---|---|---|
| **Intel `R80286-10` Main CPU** | A17 `U830` (`156-3812-00`) | 20/24-bit bus | System bus master | `070-9972-02` Replaceable Parts; runs VRTX/86 Rev. 3.04 in Real Mode. |
| **Intel `80287` Numeric Coprocessor (FPU)** | A17 `U500` `<27>` | Implicit ports `0x00F8..0x00FF` | `PEREQ`/`BUSY#`/`ERROR#`, `NPS1` | Initialized at `EFEB:01B7`; lazy `fnsave`/`frstor` in `tswitch`; `diag` pp. 102, 218. |
| **3× Intel `8259A` PIC** (Master, Slave 1, Slave 3) | A17 `U350` (Master), `U360` (Slave 1), `U370` (Slave 3) `<28>` | Master: `0x0900/02`<br>Slave 1: `0x0200/02`<br>Slave 3: `0x0400/02` | Master `0x20..0x27`; Slave 1 (`0x28..0x2F`) → Master IR1; Slave 3 (`0x38..0x3F`) → Master IR3 | Configured in `E006:01D2` & `EFEB:01B7`; tested in POST [12] (`84DC:0000`); `diag` pp. 203–205. |
| **Siemens `SAB82258A-1N` (Intel `82258`) 4-Ch Advanced DMA Controller** | A17 `U800` `<28>` (`156-3821-00`) | `0x0A00` (GMR), `0x0A08` (R/W GCR), `0x0A0A` (GBR), `0x0A0C` (GDR), `0x0A20/22` (CPR0L/H) | Slave 1 `U360` IR6 (`INT 0x2E`) | Confirmed ADMA (`070-9972-02` Parts; `diag` pp. 103, 116, 204): `0x0A00` bit 1 executes Ch0 Command Block at 24-bit `CPR0` (`[+0]` cmd, `[+2..+4]` src, `[+6..+8]` dst, `[+10]` cnt) → `INT 0x2E`; `0x0A08` = R/W GCR (DSY IPC uses A15 MMU SAG `0x1840..0x1860`). |
| **VLSI `VF4157RC CC0001` Serial Data Interface (SDI) ASIC** | A14 `U330` `<25>` (`156-2622-00`, HMOS Semi-Custom Std Cell) | `0x2028`, `0x202C`, `0x202E`, `0x2030`, `0x2038/3A/3C` | Slave 1 `U360` IR4 (`INT 0x2C`) | Interfaces EXP with both Alps `LA22661` (`311-2320-00`) 50-PPR rotary encoders (`0x2028` bit 1 presets 6-bit counters `0x202C/2E` to `0x3F`; `0x203A[7:5]` diag quadrature test clock `0xC0→0x80` dec / `0xA0→0x80` inc; `0x203C` bit 0 raises `INT 0x2C`; `070-7041-00` pp. 4-26, 5-7; `diag` pp. 106–107, 314). |
| **Intel `8253` / `8254` PIT** | A14 `U822` `<25>` | `0x3100` (Ch0), `0x3102` (Ch1), `0x3104` (Ch2), `0x3106` (Ctrl) | Ch0 → Master IR2 (`INT 0x22`, 50 Hz); Ch1 → Slave 3 IR0 (`INT 0x38`); Ch2 → Slave 3 IR1 (`INT 0x39`) | Ch0 = 2 MHz ÷ 40,000 = 20 ms tick; Ch1/Ch2 = 6 MHz un-gated; `0x3200` bit 5 = 50 Hz CH0→CH1 cascade; bits `[7:6]` + `0x8004[0]` + `0x8020[1]` gate wait-state/`DIAGNSIG(L)`/RAS pulses into Ch2 → `INT 0x39` (`diag` pp. 99–101, 205). |
| **Intel `8279` Keyboard / Display Controller** | A10 `U103` `<3>` | `0x3300` (Data), `0x3302` (Cmd/Status) | Master `U350` IR4 (`INT 0x24`) | Drives **A9 Touch Panel** 11×22 IR matrix (`0x2A..0x20`=X left..right, `0x1F..0x0A`=Y top..bottom), **A11 Front Panel** 11 active-low hard keys (`0x30..0x36`, `0x38..0x3B`), and Display RAM `k8279_disp[0]` menu LEDs; Clear cmd asserts status bit 7 `DU` briefly (`070-7041-00` p. 4-20; `diag` pp. 105, 203). |
| **Intersil `ICM7170` Real-Time Clock (RTC)** | A14 `U614` `<25>` (backed by `146-0055-00` `BR-2/3A-E2P` 3V Li) | `0x3700..0x3722` (`0x3700`=1/100s, `0x3706`=sec, `0x3720`=ISR/Mask, `0x3722`=Cmd) | Slave 3 `U370` IR6 (`INT 0x3E`) | Confirmed RTC (`0x3720`: `0x02`=1/100s, `0x08`=1s mask; `0x3722` bit 4 `0x10` IRQ enable → `INT 0x3E`; `070-7041-00` p. 4-26; `diag` pp. 108, 205, 243–245). |
| **`555` Timer Tone Generator & Temp/Tone DAC** | A14 `U610` (DAC Latch), `U212` (Temp/Tone DAC), `U122`/`U120C-8` (Temp Comp) + `555` `<26>` | `0x3800` (16-bit W: `0x0100` en + `[7:0]` pitch), `0x3900` (W: 8-bit SAR Temp DAC; R bit 7: Temp Comp) | Polled via `0x3900` (`U612` / `U120C-8`) | 555 square-wave frequency `f ≈ 192000 / (96 + dac)` Hz (~1.2–2.0 kHz: `0x0100`≈2000 Hz, `0x013F`≈1207 Hz, `0x0000`=off); `U212` shared with 8-bit SAR 0–100 °C temperature sensor (`F76E:0000`; `070-7041-00` p. 4-26; `diag` pp. 242, 246). |
| **TI `TMS9914A` GPIB (IEEE-488) Controller** | A12 `U410` `<5>` | `0x4100..0x410E` (even ports) | Slave 3 `U370` IR2 (`INT 0x3A`) | Driven by `F069:029D` → `F523:0157` & Task T11; `diag` pp. 109, 205. |
| **Signetics `SCN2681` DUART (RS-232)** | A12 `U311` (Std), `U331` (Opt) `<5>` | `0x4200..0x421E` (even ports) | Slave 3 `U370` IR4 (`INT 0x3C`, Std) & IR5 (`INT 0x3D`, Opt) | Inline ASM ISR at `F069:00C9` (1,024 B ring, XON/XOFF + RTS); `MR2A[7:6]=10b` local loopback into 3-byte RX FIFO (`SRA` bit 4 `OE` overrun, `CSRA=0xBB` baud-rate loopback self-test → `INT 0x3C`; `diag` pp. 111, 205). |
| **Intel `8255A` PPI (Centronics Printer Controller)** | A12 `U430` (PPI), `U540`/`U541` (buffers) `<6>` | `0x6200` (Port A Data), `0x6202` (Port B), `0x6204` (Port C), `0x6206` (Ctrl/BSR) | Master `U350` IR6 (`INT 0x26`) | Mode 1 strobed output; BSR `PC4` (`0x08`/`0x09`) = active-low Port A→Port B loopback, `PC6` (`0x0C`/`0x0D`) = `INTEA` (`INT 0x26`); `0x6206` = 4 wait states into PIT Ch2 (`diag` pp. 110, 203, 247). |
| **DRAM Controller, Expansion RAM & Battery-Backed NVRAM** | A18 `U410` `<30>` (DRAM Ctrl + 64K×4 DRAMs); A17 & A29 32K×8 CMOS SRAMs (`146-0055-00` Li) | Mem `0x00000..0x3FFFF`, `0x40000..0x5EFFF`/`0x7FFFF` | 4×64 KiB NVRAM @ `0x20000` via `0x0000[1:0]`; config straps via `0x1980` (`U832`) | Battery confidence words `0xDEAD`/`0x2152` at `0x3C000` (`E1711`) and Bank 0 `ram_banks[0][0..3]` (`E1811`); `070-7041-00` pp. 4-34..35, 4-43; `diag` pp. 90, 187. |
| **EPROM Array (14× 64 KiB `27512`)** | A17 `U250/U240`, A18 `U600..U730`, A29 `U210..U240` | Mem `0x80000..0xFFFFF` | ROM bank via `0x0000[3:2]` (`U520`) | Interleaved Fletcher-16 (`E201:0004`) & socket tags `0x98..0xFB`; `070-7041-00` p. 4-34. |

### 4.2 Custom ASICs & Remaining Unidentified Peripherals

| Peripheral / Subsystem | Board & U-Ref | I/O Port Range | Observed Bit Behavior & Manual / Firmware Evidence | Status |
|---|---|---|---|---|
| **Bank Decode / Select Latch & TBC `GPSIG`** | A17 `U520` (4-bit W), `U530A` (R), `U430C-6` (`GPSIG`) `<27>` | `0x0000` (8-bit R/W) | Bits `[1:0]` = RAM/NVRAM bank; bits `[3:2]` = ROM bank; bit 5 (`U520-15`) toggles `GPSIG` via `J83-48` to interrupt TBC `INT3` (`U760A-5`) (`diag` pp. 90, 313). | U-refs confirmed; discrete TTL/PAL. |
| **A15 MMU Gate Array & Diag Latches** | A15 `U210` (Gate Array), `U524`/`U530` (Diag latches) `<33>` | `0x1800..0x187E` (`0x181C`=RAG blk, `0x1840`=AC, `0x1842`=MLR, `0x1846`=MPR, `0x1860`=SMR, `0x1870`=Refr, `0x187E`=diag sts), `0x1900` (`U530`), `0x1980` | Arbitrates EXP, TBC, and DSY access to Waveform DRAM (`0x40000..0x7FFFF`: SAG `phys = 0x40000 + (((MPR << 5) + (word_idx << 1)) & 0x3FFFE)`; RAG `0x181C` 1 KiB block `phys = 0x40000 + ((val & 0xFF) << 10)` → SMR bit 4 + `INT 0x29`). SMR (`0x1860`): `0x007F` reset, `0x00E3` mode, `0x001C` W1C IRQ (`bit 2`=DTalk `INT 0x2A`, `bit 3`=SAG `INT 0x28`, `bit 4`=RAG `INT 0x29`), `0x0200` handshaked SAG Wr DSY (with IBCS backpressure), `0x0400` SAG Rd DSY, `0x0800` SAG Wr TBC. Isolated diag (`0x1900[0]=0`): 5-level priority arbitrator (`0=Refr,1=SAG_Wr,2=RAG,3=SAG_Rd/CPU,4=SAG_Step`) muxed on `0x1980` ROW/COL reads; `0x1980` writes `0x1E→0x1A` (DTalk) & `0x8A→0x9A` (RAG) (`070-7041-00` pp. 4-26..28; `diag` pp. 113–115, 263). | Custom Tektronix ASIC (exact `156-`/`165-` P/N not in manuals). |
| **A16 Waveform Compressor / Adder (WCA)** | A16 `U130D` (`WCARST`), `U824` (CF), `U724` (Mode), `U624`/`U722` (Offset), `U622` (Status) `<35..37>` | `0x1000..0x1008` (`0x1000`=`U724`/Comp+Sts, `0x1002`=`WCARST`/Adder, `0x1004`=CF, `0x1006`=Offset, `0x1008`=MIN-first) | Hardware min/max vector compressor (`0x1000` W: bit 0=compress, bit 1=vectored, bit 2=test/isolate; R: high byte = X/Y 2-bit/byte magnitude comparators `0x55`=eq, low byte = ALLNULL/MMund/Null/Undr/Over/State), saturating signed 16-bit adder (`0x1002` R, preserves `0x8000` NULL, clamps `[0x8001, 0x7FFF]`), vertical offset (`0x1006`) (`070-7041-00` pp. 4-28..30; `diag` pp. 278, 292, 300). | U-refs confirmed; discrete TTL/MSI. |
| **A18 Memory Config & MMU Diag Mux** | A18 `U832` `<29>` | `0x1980` (16-bit R/W) | Normal R: bit 8 = expanded RAM (`0x7F00`), lower bits echo `U520`; isolated diag R (`0x1900[0]=0`): alternates ROW `MA[7:0]` / COL `rol8(MA[15:8],1)` from 5-level arbitrator; W: diagnostic DTalk (`0x1E→0x1A`) & RAG (`0x8A→0x9A`) strobes (`diag` p. 90). | U-ref confirmed; discrete buffer. |
| **Timer Configuration Logic & Ch0 IRQ Reset** | A14 `U720` (latch), `U812B-13` (Ch0 reset), `U352B` (`DIAGNSIG(L)`) `<25>` | `0x3200` (8/16-bit R/W) | Latch + muxes routing clocks/gates to PIT `U822`: R/W clears Ch0 50 Hz IRQ; **bit 5 (`0x20`)** cascades 50 Hz Ch0→Ch1; **bit 6 (`0x40`, `U352B`)** gates wait-state pulses (`0x8004[0]`) onto Ch2; **bit 7 (`0x80`)** gates DRAM refresh RAS (`0x8020[1]`) onto Ch2 → `INT 0x39` (`070-7041-00` p. 4-26; `diag` pp. 99–101). | U-refs confirmed; discrete TTL. |
| **Misc Control / Front-Panel IR Disable Latch** | A14 `U700B` (`IRDIS(L)` → A10 `U212C-11`) `<26>` | `0x3400` (8-bit W) | Bit 0 `IRDIS(L)`: `0` disables A9 Touch Panel IR LEDs (all beams dark → sensor `[0..5]=0xFF`), `1` enables IR LEDs (rising edge `0→1` raises 8279 `INT 0x24`; `diag` pp. 105–106, 225). | U-ref confirmed; discrete TTL. |
| **Temp / Diag Straps Readback Buffer & SAR DAC** | A14 `U612` `<26>` / `U212` | `0x3900` (8-bit R/W) | Read bits `[6:0]` = active-low pulled-up jumpers (`0x7F`=normal, `[1:0]`=POST mode, bit 2=POST bypass, bit 3=ExtDiag bypass, `[5:4]`=baud); Read bit 7 = Temp Sensor comparator `U120C-8` (`1` when `DAC <= ambient`); Write = 8-bit SAR Temp DAC (`diag` pp. 117, 242). | U-ref confirmed; discrete buffer. |
| **Diagnostic POST LED, Wait-State & System Latches** | A17 | `0x8002`, `0x8004`, `0x8020`, `0x8040` | `0x8002`: bit 6=run, bit 7=fail, `[5:0]`=POST code `0x1F..0x05`; `0x8004` bit 0 = wait-state/`DIAGNSIG` pulse gate into PIT Ch2; `0x8020` bit 0 = ROM wait gate, bit 1 = DRAM refresh RAS → PIT Ch2; `0x8040` = `0x90 | (0x0000 & 0x0F)`. | Exact U-refs not listed in manuals. |
| **Unidentified Expansion / Probe Port** | Unknown | `0xA000` (16-bit R, 2 sites in Bank 0) | Read in Bank 0 diagnostic routines. | Unidentified (not referenced in manuals). |

---

## 5. VRTX/86 Rev. 3.04 Multi-Tasking Architecture (20 Tasks)

Configured via `EFDB:00C8` (`sys_ram=0x18E1`, `tcreate=EFEB:036A`, `tswitch=EFEB:0413`, timeslice = 3 ticks = 60 ms). Normal operation creates all 20 tasks (`EFDB:0000`); Extended Diagnostics mode (`1897:0004 & 1`) creates only Tasks 1–4.

| TID | Prio | Entry (`CS:IP`) | Bank | FPU | Stack | Subsystem Role |
|---:|---:|---|---:|---:|---:|---|
| 1 | 5 | `E04D:0000` | 0 | No | `0x204` | System / IPC Supervisor |
| 2 | 80 | `F5F3:00C0` | 1 | No | `0x3F8` | Inter-Processor Communication (IPC) Handler |
| 3 | 80 | `8061:0000` | 0 | Yes | `0x7E0` | Extended Diagnostics Executive (`DSS`/`DMM`/`DTEX`) |
| 4 | 254 | `EFEB:07C9` | 1 | No | `0x204` | Idle / Background Task |
| 5 | 2 | `E64C:0047` | 1 | Yes | `0x3F8` | Highest-Priority Real-Time Acquisition Handler |
| 6 | 60 | `F778:0000` | 1 | Yes | `0x3F8` | WCA Waveform Buffer Manager |
| 7 | 70 | `A4AB:00EF` | 1 | Yes | `0xBC8` | Main Executive Dispatcher (365-opcode vtable @ `A4AB:0574`) |
| 8 | 70 | `FBB0:008C` | 1 | Yes | `0xBC8` | Display Subsystem (DSY) Manager |
| 9 | 70 | `AF03:0000` | 0 | Yes | `0x204` | Front-Panel / Touch / Hardcopy Dispatcher |
| 10 | 80 | `ECD2:0000` | 1 | No | `0x204` | Remote I/O Queue Router A |
| 11 | 80 | `F576:036C` | 1 | No | `0x204` | GPIB IEEE-488 Protocol Handler |
| 12 | 80 | `9B8B:0044` | 0 | Yes | `0xFB0` | GPIB Remote Command Parser |
| 13 | 80 | `ECC0:0000` | 1 | No | `0x204` | Remote I/O Queue Router B |
| 14 | 80 | `9B20:0044` | 0 | Yes | `0xFB0` | RS-232 Remote Command Parser |
| 15 | 80 | `F706:0040` | 1 | No | `0x3F8` | RS-232 Serial I/O Driver Task |
| 16 | 90 | `B592:0112` | 1 | Yes | `0x3F8` | Dual-Trace Cursor & Periodic Status Monitor |
| 17 | 90 | `B4CD:0044` | 1 | Yes | `0x650` | Measurement Calculation Engine (80287 FPU) |
| 18 | 90 | `AF43:137E` | 0 | Yes | `0x3F8` | Hardcopy / HPGL / PCL / Tek 4692 Plotter Engine |
| 19 | 100 | `CAD3:00A8` | 1 | Yes | `0x3F8` | 8-Slot Round-Robin Waveform Display/Math Scheduler |
| 20 | 100 | `901B:0121` | 1 | Yes | `0x524` | Background Math & Auto-Measurement Readout Visibility |

---

## 6. Inter-Processor Interfaces (EXP ↔ DSY / TBC / ACQM)

The Executive coordinates up to 6 peer processors (`MF ACQ`, `MUX A..D`, `TBC`, `DSY`):
- **EXP ↔ DSY (`0xF004`, A15 MMU SAG `0x1840..0x1860`, `INT 0x28`/`0x2A`)**: Waveform-RAM SAG-framed IBCS display command transport (`0x0200` SAG Write Display / `0x0400` SAG Read Display) plus synchronous panic banner delivery (`847E:0347` → 4×55-char `INTERNAL SOFTWARE ERROR` frame). (`0x0A00..0x0A22` / `INT 0x2E` is the A17 `SAB82258A` ADMA controller.)
- **EXP ↔ TBC (`0xF00D`, `INT 0x24`)**: Acquisition stop/sync (`D035:0000`, opcode `0x53`), trigger reconfiguration (`C38A:092B`), and 34-slot sampling-head/MCU revision & calibration queries (`D1F6:0000`/`029D`, opcodes `0x62`/`0x63` — matching TBC's 34-bank MCU A–D shared memory).
- **EXP ↔ Diagnostics (8 Subsystems)**: `DSS_sendall` (`8150:0000`) queries `Executive`, `Display`, `Time Base`, `Main Acq`, and `MCU A..D` across 14 Field-Replaceable Units (FRUs).

---

## 7. Coverage Summary (100% Byte & Function Accounting)

Full byte-range accounting is recorded in [coverage.json](file:///home/yukidama/github/iiboi-fwre/re/exp/coverage.json) (3,942 sorted, contiguous, non-overlapping entries across all three ROM regions, 0 gaps, 0 overlaps, 0 unaccounted bytes).

| Region | Physical Range | Total Bytes | Code | Tables | Data | Strings | Headers / Vectors | Padding (`0xFF`) | Unaccounted | Functions Covered |
|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| **Common** | `0xE0000..0xFFFFF` | 131,072 | 99,412 | 5,400 | 64 | 11,349 | 78 | 14,769 | 0 | 590 / 590 (100%) |
| **Bank 0** | `0x80000..0xDFFFF` | 393,216 | 233,150 | 81,396 | 14,185 | 11,635 | 288 | 52,562 | 0 | 1,326 / 1,326 (100%) |
| **Bank 1** | `0x80000..0xDFFFF` | 393,216 | 303,450 | 13,022 | 15,735 | 2,093 | 288 | 58,628 | 0 | 1,465 / 1,465 (100%) |
| **Total Unique** | **896 KiB** | **917,504** | **636,012** | **99,818** | **29,984** | **25,077** | **654** | **125,959** | **0** | **3,381 / 3,381 (100%)** |

Verification results:
- **C Syntax (`gcc -fsyntax-only -Wall -Wextra -std=c99 -Ire/exp/src/include`)**: 37 / 37 `.c` files pass with **0 errors, 0 warnings**.
- **Assembly Byte Verification (`re/exp/disasm/*.asm`)**: 12,400 / 12,400 bytes verified against `firmware/exp_bank0_80286.bin` with **0 mismatches**.
- **Binary Integrity**: `exp_bank0_80286.bin[0x60000:0x80000] == exp_bank1_80286.bin[0x60000:0x80000]` (identical 128 KiB Common window).

---

## 8. Deliverables & Module Index (`re/exp/`)

- **Coverage & Symbol Maps**:
  - [coverage.json](file:///home/yukidama/github/iiboi-fwre/re/exp/coverage.json) — Exact 917,504-byte region accounting (Common: 54 entries, Bank 0: 1,588 entries, Bank 1: 2,300 entries; 0 unaccounted bytes; 3,381 / 3,381 functions)
  - [symbols.json](file:///home/yukidama/github/iiboi-fwre/re/exp/symbols.json) — Full segment map, 48 I/O ports, named symbols, and all 3,381 discovered functions across Common, Bank 0, and Bank 1
- **Commented 80286 Assembly (`re/exp/disasm/` — 6 files, 170 routines, 12,400 bytes verified)**:
  - [boot_and_post.asm](file:///home/yukidama/github/iiboi-fwre/re/exp/disasm/boot_and_post.asm) — Reset vector (`FFFF:0000`), panic trap (`FFFF:0005`), `E006:0000` RAM/byte-enable/PIC boot, `E035` POST sequencer & 24-entry table
  - [checksum_fletcher16.asm](file:///home/yukidama/github/iiboi-fwre/re/exp/disasm/checksum_fletcher16.asm) — `E201:0004` interleaved Fletcher-16 & `E07C..E080`/`F7DE` I/O wrappers
  - [kernel_bank_vrtx.asm](file:///home/yukidama/github/iiboi-fwre/re/exp/disasm/kernel_bank_vrtx.asm) — `EFEB` panic, 80287/PIC/PIT/8279 init, VRTX hooks, MMU bank switchers (`EFEB:0618`/`0638`/`065F`), syscalls
  - [isrs_and_ivt.asm](file:///home/yukidama/github/iiboi-fwre/re/exp/disasm/isrs_and_ivt.asm) — `F069:0439` IVT setup, all 13 hardware ISRs, and `F47E` hi-res PIT timer
  - [vrtx_core.asm](file:///home/yukidama/github/iiboi-fwre/re/exp/disasm/vrtx_core.asm) — Complete VRTX/86 Rev. 3.04 kernel (`F37B..F475F`) & 64-entry syscall dispatch table (`F37B:0FA8`)
  - [crt_fpu_asm.asm](file:///home/yukidama/github/iiboi-fwre/re/exp/disasm/crt_fpu_asm.asm) — iC-86 CRT, string/ctype, and 80287 FPU runtime assembly routines
- **Header (`re/exp/src/include/`)**:
  - [hw_regs.h](file:///home/yukidama/github/iiboi-fwre/re/exp/src/include/hw_regs.h) — Complete memory map, I/O registers, PIC vectors, VRTX syscalls, and kernel structs
- **Common ROM C (`re/exp/src/common/` — 8 C files + `common_internal.h`, 420 functions + tables)**:
  - [post_and_rom_verify.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/common/post_and_rom_verify.c), [error_and_param_tables.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/common/error_and_param_tables.c), [vrtx_kernel.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/common/vrtx_kernel.c), [hw_drivers.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/common/hw_drivers.c), [gpib_parser_ipc.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/common/gpib_parser_ipc.c), [gpib_tables.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/common/gpib_tables.c), [cross_bank_trampolines.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/common/cross_bank_trampolines.c), [crt_fpu_lib.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/common/crt_fpu_lib.c)
- **Bank 0 C (`re/exp/src/bank0/` — 14 C files + `bank0_internal.h`, 1,326 functions)**:
  - [post_hw_tests.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank0/post_hw_tests.c), [post_hw_tests_ext.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank0/post_hw_tests_ext.c), [ext_diagnostics.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank0/ext_diagnostics.c), [ext_diagnostics_dss_dtex.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank0/ext_diagnostics_dss_dtex.c), [hw_debugger.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank0/hw_debugger.c), [hw_debugger_ext.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank0/hw_debugger_ext.c), [gpib_rs232_ui.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank0/gpib_rs232_ui.c), [gpib_rs232_parser.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank0/gpib_rs232_parser.c), [hardcopy_plotter.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank0/hardcopy_plotter.c), [hardcopy_plotter_ext.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank0/hardcopy_plotter_ext.c), [menus_storage_cal.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank0/menus_storage_cal.c), [menus_meas_expr.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank0/menus_meas_expr.c), [menus_tdr_storage.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank0/menus_tdr_storage.c), [menus_gpib_touch.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank0/menus_gpib_touch.c)
- **Bank 1 C (`re/exp/src/bank1/` — 15 C files + `bank1_internal.h`, 1,465 functions)**:
  - [panic_reporter.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank1/panic_reporter.c), [exec_tasks.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank1/exec_tasks.c), [exec_cmd_handlers.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank1/exec_cmd_handlers.c), [waveform_math.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank1/waveform_math.c), [wfm_fpu_math_core.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank1/wfm_fpu_math_core.c), [measurement_engine.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank1/measurement_engine.c), [acq_trigger_tbc.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank1/acq_trigger_tbc.c), [calibration_display.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank1/calibration_display.c), [cal_dsp_boxcar.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank1/cal_dsp_boxcar.c), [cursor_readout_acq.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank1/cursor_readout_acq.c), [ui_panel_display.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank1/ui_panel_display.c), [param_channel_trig.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank1/param_channel_trig.c), [param_meas_classes.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank1/param_meas_classes.c), [param_scale_vertical.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank1/param_scale_vertical.c), [trace_param_classes.c](file:///home/yukidama/github/iiboi-fwre/re/exp/src/bank1/trace_param_classes.c)
