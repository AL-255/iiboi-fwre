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

The Executive uses an external MMU latch at **I/O Port `0x0000`** (`bits[1:0]` = RAM/NVRAM bank, `bits[3:2]` = ROM bank, `bit 5` = hardware strobe) to map two 384 KiB ROM banks into `0x80000..0xDFFFF` beneath a fixed 128 KiB Common kernel/RTOS window at `0xE0000..0xFFFFF`.

| Physical Range | Size | Mapping / Sockets | Tags (b6) | Purpose |
|---|---:|---|---|---|
| `0x00000..0x003FF` | 1 KiB | Low SRAM | — | 80286 Real-Mode IVT (13 HW ISRs, `INT 0x79` VRTX, `INT 0x80` config ptr) |
| `0x00000..0x2FFFF` | 192 KiB | Low Static RAM | — | Tested by `E006` POST `0x1D`; holds POST stack (`0030:0400`), VRTX task stack pool (`seg 0x1130`, `0x7624` B, poisoned `0xABCD`), POST/diag flags (`seg 0x1897`), VRTX sys RAM (`seg 0x18E1`, `0xED` paras), Kernel Control Block (`seg 0x19CE`) |
| `0x30000..0x3BFFF` | 48 KiB | Low RAM | — | Poisoned `0xF4F4` (`HLT`) at boot; DMA test descriptors (`3000:0000`), boot count (`3C00:0028`) |
| `0x40000..0x5EFFF` (`0x7EFFF`) | 124 / 252 KiB | Dynamic Heap | — | Probed via port `0x1980` bit 8 (`0x5F00` standard, `0x7F00` expanded RAM) |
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
| `0x24` | `0x0090` | Master IR4 | `F069:0259` | `F5F3:0C1B` | **Inter-Processor Comm (IPC)** — masks IR4, wakes Task T02 (`F5F3:00C0`) |
| `0x26` | `0x0098` | Master IR6 | `F069:02D4` | `F5CD:0039` | **Centronics Hardcopy TX** (`0x6200..0x6206`) |
| `0x27` | `0x009C` | Master IR7 | `F069:0430` | immediate EOI | Spurious IRQ7 |
| `0x28` | `0x00A0` | Slave1 IR0 | `F069:0326` | `F1D1:00F8` | **WCA IRQ0** (`0x1860` bit 3) — DMA / waveform transfer complete |
| `0x29` | `0x00A4` | Slave1 IR1 | `F069:03A5` | `F1D1:06D8` | **WCA IRQ1** (`0x1860` bit 4) — acquisition event |
| `0x2A` | `0x00A8` | Slave1 IR2 | `F069:036E` | `F1D1:0674` | **WCA IRQ2** (`0x1860` bit 2) — fast WCA status |
| `0x2E` | `0x00B8` | Slave1 IR6 | `F069:02EC` | `F78E:01A7` | **Display Subsystem (DSY) IPC Ring** (`0x0A00..0x0A22`) |
| `0x38` | `0x00E0` | Slave2 IR0 | `F069:027B` | `F736:0000` | **Front-Panel Rotary Encoders** (`0x202C`/`0x202E` 6-bit counters, PIT Ch1 `0x3102`) |
| `0x3A` | `0x00E8` | Slave2 IR2 | `F069:029D` | `F523:0157` | **GPIB IEEE-488 (TI TMS9914A)** (`0x4100..0x410E` even ports) |
| `0x3C` | `0x00F0` | Slave2 IR4 | `F069:00C9` | inline asm | **RS-232 (Signetics SCN2681 DUART)** (`0x4200..0x421E`; 1024 B ring, XON/XOFF + RTS) |
| `0x3D` | `0x00F4` | Slave2 IR5 | `F069:0237` | `F7C9:0000` | Aux / Diagnostic IRQ |
| `0x3E` | `0x00F8` | Slave2 IR6 | `F069:0304` | `F74C:00AD` | **Aux Hardware Status** (`0x3720` → Bank 1 `AAE8:0040` event posts) |

Key additional I/O ranges (all documented in [hw_regs.h](file:///home/yukidama/github/iiboi-fwre/re/exp/src/include/hw_regs.h)):
- `0x0000`: MMU Bank Control Latch (`0x01` = Bank 0, `0x05` = Bank 1, `0x20` = strobe)
- `0x1000..0x1008`, `0x1800..0x187E`, `0x1900`, `0x1980`: Waveform Capture/Acquisition (WCA) FIFO, Adder, Compressor, IRQ Ctrl, RAM size strap
- `0x3300/0x3302`: Intel 8279 Keyboard/Display Controller (POST countdown & front panel)
- `0x3800`: 16-bit Audible Beeper/Tone Generator; `0x3900`: Diagnostic/POST Mode Jumpers (`bits[1:0]`); `0x8002`: Diagnostic POST LED & Scope-Trigger Latch

---

## 4. VRTX/86 Rev. 3.04 Multi-Tasking Architecture (20 Tasks)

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

## 5. Inter-Processor Interfaces (EXP ↔ DSY / TBC / ACQM)

The Executive coordinates up to 6 peer processors (`MF ACQ`, `MUX A..D`, `TBC`, `DSY`):
- **EXP ↔ DSY (`0xF004`, `0x0A00..0x0A22`, `INT 0x2E`)**: Ring-buffered IBCS display command transport (`F78E:01A7`) plus synchronous panic banner delivery (`847E:0347` → 4×55-char `INTERNAL SOFTWARE ERROR` frame).
- **EXP ↔ TBC (`0xF00D`, `INT 0x24`)**: Acquisition stop/sync (`D035:0000`, opcode `0x53`), trigger reconfiguration (`C38A:092B`), and 34-slot sampling-head/MCU revision & calibration queries (`D1F6:0000`/`029D`, opcodes `0x62`/`0x63` — matching TBC's 34-bank MCU A–D shared memory).
- **EXP ↔ Diagnostics (8 Subsystems)**: `DSS_sendall` (`8150:0000`) queries `Executive`, `Display`, `Time Base`, `Main Acq`, and `MCU A..D` across 14 Field-Replaceable Units (FRUs).

---

## 6. Coverage Summary (100% Byte & Function Accounting)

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

## 7. Deliverables & Module Index (`re/exp/`)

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
