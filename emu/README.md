# Tektronix 11801 Multi-Processor Emulator (`emu/`)

A fast, standalone C11 multi-processor emulator for the **Tektronix 11801 Digital Sampling Oscilloscope**, built directly from the reverse-engineered hardware documentation in `re/` and designed to boot the real glued EPROM images in `firmware/`.

## Architecture

The emulator models all **four processors** and their board-level peripherals running in lockstep:

| Board | CPU | Firmware Image(s) | Emulated Subsystems |
|---|---|---|---|
| **EXP** (Executive Processor) | Intel 80286 (real mode) + Intel 80287 FPU | `exp_bank0_80286.bin` (512 KiB)<br>`exp_bank1_80286.bin` (512 KiB) | External MMU bank latch (`I/O 0x00`), 512 KiB RAM, 3× cascaded 8259A PICs (`0x0900`/`0x0200`/`0x0400`), 8253 PIT (`0x3100..0x3106`, 50 Hz VRTX tick), 8279 KBD/DISP (`0x3300`/`0x3302`), SCN2681 RS-232 DUART (`0x4200..0x421E`), TMS9914A GPIB (`0x4100..0x410E`), A15 MMU SAG/RAG & A16 WCA min/max vector pipeline (`0x1000..0x1980`), audible 555-timer beeper (`0x3800` + SDL2 audio), diag LEDs/jumpers (`0x3900`/`0x8002`), IBCS IPC |
| **DSY** (Display Subsystem) | Intel 80186 + Internal PCB | `dsy_80186.bin` (128 KiB) | 80186 PCB in I/O space (`0xFF00..0xFFFF`), 64 KiB SRAM, Bit Plane 1 (`0x60000`), Bit Plane 2 (`0x50000`), VRS Trace Plane (`0x70000`, 8 hardware min/max waveform slots), MC6845 CRTC (560×704 vertical-scan CRT with VSync), Color Map LUT (`0x0192..0x019E`), serial shift DAC (`0x0012`), IBCS DMA0/DMA1 IPC & Attribute Encoder (`0x0200..0x0300`) |
| **TBC** (Time Base Controller) | Intel 80186 + Internal PCB | `tbc_80186.bin` (256 KiB) | Dual ROM (Lower Operational + Upper Boot/Diag), `RELREG=0x337F` PCB relocation to memory `0x37F00..0x37FFF`, 128 KiB SRAM, PCS0 strobe/trigger/ramp/cal/LED registers (`0x30000`), PCS4/5 34-bank MCU arbiter (`0x30200`, Bank 0 Acq 1 + Bank 1 Acq 2), MCS0..3 Executive IPC & Waveform Interface (`0x38000`/`0x3C000` -> A15 MMU RAG), 512 KiB MCU A–D shared memory (`0x40000..0xBFFFF`) |
| **ACQM ×2** (Acquisition MPU, A25 & A28) | 2× Motorola MC6809 (Bank 0 M1/M2 + Bank 1 M3/M4) | `acqm_6809.bin` (64 KiB) | 2×32 KiB banked ROM (`0x6830` bit 7), 24 KiB RAM (`0x0000..0x5FFF`), Xilinx XC2018 FPGA serial bitstream loader (`0x6000`), Diag ADC/DACs & 8-bit Flash ADCs (`0x7000..0x741F`), 4× real NMC9346 Microwire sampling-head EEPROMs (`0x6800..0x6807`, `SD-20`/`SD-22`/`SD-24`/`SD-26`/`SD-32` from `raw/heads/`), simulated fast rising-edge + thermal noise front-end, head pushbuttons & LEDs (`0x6810`/`0x6820`), dual-port Executive mailbox (`0x2BA2..0x2C47`) |

## Directory Layout

```
emu/
├── Makefile
├── README.md
├── include/
│   ├── emu_common.h       # Logging & binary loader helpers
│   ├── cpu_x86.h          # Intel 80186/80286 + 80287 FPU + 80186 PCB interfaces
│   ├── cpu_6809.h         # Motorola MC6809 CPU interface
│   ├── ipc_bus.h          # Inter-processor FIFO & dual-port IPC bus
│   ├── board_exp.h        # Executive Processor board
│   ├── board_dsy.h        # Display Subsystem board
│   ├── board_tbc.h        # Time Base Controller board
│   ├── board_acqm.h       # Acquisition MPU board
│   ├── video_out.h        # 560x704 upright CRT + 448x564 portrait CRT renderer
│   ├── front_panel.h      # Interactive 1160x720 Tektronix 11801 front-panel GUI
│   └── machine.h          # Multi-processor machine glue
├── src/
│   ├── cpu_x86.c          # 80186/80286 real-mode + 80287 FPU core
│   ├── i186_pcb.c         # 80186 integrated PCB (CS, Timers 0-2, DMA 0-1, PIC)
│   ├── cpu_6809.c         # Motorola MC6809 core
│   ├── ipc_bus.c          # IPC FIFOs
│   ├── board_exp.c        # EXP board & front-panel/8279/encoder/touch peripherals
│   ├── board_dsy.c        # DSY board & video/CRTC/LUT/DAC/IBCS peripherals
│   ├── board_tbc.c        # TBC board & timebase/arbiter peripherals
│   ├── board_acqm.c       # ACQM board & FPGA/ADC/EEPROM peripherals
│   ├── video_out.c        # Upright & landscape CRT compositor + PPM export
│   ├── front_panel.c      # Software RGB24 + SDL2 interactive Tektronix 11801 front panel
│   ├── machine.c          # Lockstep multi-CPU scheduler
│   └── main.c             # CLI frontend
└── tests/
    └── test_boot.c        # Automated boot, POST, CRT & front-panel GUI test suite
```

## Building

Requires `gcc` (or `clang`), `make`, and optionally `libsdl2-dev` (auto-detected via `pkg-config`):

```bash
cd emu
make              # Builds tek11801_emu and test_boot (with SDL2 if available)
make USE_SDL2=0   # Force headless-only build without SDL2
make test         # Run automated boot & POST verification suite
make clean
```

## Usage

### Headless Multi-CPU Boot + Framebuffer Dump
```bash
./tek11801_emu --fw-dir ../firmware --boards all --cycles 30000000 \
               --acqm-bypass --dump-ppm dsy_screen.ppm
```

### Single-Board Boot & Trace
```bash
./tek11801_emu --fw-dir ../firmware --boards dsy --cycles 20000000 --dump-ppm dsy.ppm
./tek11801_emu --fw-dir ../firmware --boards acqm --acqm-bypass --cycles 10000000
./tek11801_emu --fw-dir ../firmware --boards tbc --cycles 20000000
./tek11801_emu --fw-dir ../firmware --boards exp --cycles 50000000 --rs232-cmd "ID?"
```

### Interactive SDL2 Front-Panel GUI
```bash
./tek11801_emu --fw-dir ../firmware --boards all --gui
```
Opens the fixed-size (non-resizable) **1360×860 Tektronix 11801 Front-Panel GUI** modeled on the real hardware front panel, featuring a recessed **560×704 portrait CRT at exact 1:1 integer scale** (zero fractional resampling, Cartesian Y-up scanline order), working **11×22 infrared touchscreen** (calibrated to real hardware IR matrix), **11 tactile pushbuttons with backlit yellow-green indicators** (hardware-verified 8279 Sensor Matrix & Display RAM bit mapping), **2 stacked primary rotary knobs + CRT intensity knob**, **4 vertical sampling-head plug-in bays (`CH 1/2`..`CH 7/8`)**, BNC/SMA jacks, and a compact bottom telemetry bar with clickable **`RESET`** (`F5` / `Ctrl+R`) and **`FAST MODE`** (`F` / `Tab` / `--fast`) controls. In `--gui` mode, EXP boots past board-level POST through VRTX/86, completes the 32-word `E561X` Display Comm Test over the emulated A15 MMU Gate Array (`0x1840/1842/1846/1860`), and renders the live interactive Tektronix 11801 UI.

### Headless Front-Panel Snapshot (No X11/Wayland Required)
```bash
./tek11801_emu --fw-dir ../firmware --boards all --cycles 20000000 \
               --acqm-bypass --exp-bypass --panel-dump tek11801_panel.ppm
```

### Interactive GUI Controls & Hardware Port Mapping

| Control | Mouse / Keyboard | Exact Tektronix 11801 Hardware Wiring (verified against `re/exp/` & `re/dsy/`) |
|---|---|---|
| **CRT Touchscreen** | Click / drag directly on CRT | Maps pixel `(x,y)` -> 11×22 IR grid `(row 0..10, col 0..21)` -> Intel 8279 Sensor RAM (`0x3300`/`0x3302` cmd `0x50`: row bits `0x20..0x2A`, col bits `0x0A..0x1F`, active-high) + Master PIC IR4 (`INT 0x24`) + aux status mirror (`0x3700`/`0x3706`/`0x3720`) |
| **Major Menu & Acq Buttons** | Click button or press `1`..`6`, `T`, `Space`, `A`, `H`, `S` | 11 front-panel pushbuttons (`0x30` `WAVEFORM`, `0x31` `TRIGGER`, `0x32` `MEASURE`, `0x33` `STORE/RECALL`, `0x34` `ENHANCED ACCURACY`, `0x35` `TOUCH PANEL ON/OFF`, `0x36` `UTILITY`, `0x38` `RUN/STOP`, `0x39` `AUTOSET`, `0x3A` `HARDCOPY`, `0x3B` `SEQUENCE SETTING`) -> Intel 8279 Sensor RAM (active-low) + Master PIC IR4 (`INT 0x24`) |
| **Front-Panel LEDs** | Live backlit yellow-green indicators | Driven by EXP 8279 Display RAM (`0x3300` cmd `0x90`, raw bits `{0..5, 7}` = `WAVEFORM`, `TRIGGER`, `MEASURE`, `STORE/RECALL`, `ENHANCED`, `TOUCH PANEL ON`, `UTILITY`), `0x2038..0x203C` (`IO_FP_LED_CTRL_0..2`), and `0x8002` (`IO_DIAG_LED_PORT`) |
| **Knob 1 / Knob 2** | Mouse wheel, click-drag, `[-]`/`[+]` buttons, or `[` / `]` and `;` / `'` | 6-bit wrap-around shaft encoders (`0..63`) at `0x202C` (`IO_FP_ENC_LO`) and `0x202E` (`IO_FP_ENC_HI`) + Slave2 PIC IR0 (`INT 0x38` -> `front_panel_knob_isr @ F736:0000`) |
| **CRT Intensity / Graticule** | Intensity knob or `-` / `=`, `G` to toggle graticule | Scales DSY CRT phosphor brightness alongside `DSY_CTRL2` (`0x0012`) serial shift DAC & Color Map LUT (`0x0192..0x019E`); `Esc` dismisses open popup or quits |
| **Sampling-Head Module Bays (`M1`–`M4`)** | Left-click bay (outside CH buttons) or right-click bay to open selector popup; click option to insert/eject (`Empty`, `SD-20`, `SD-22`, `SD-24`, `SD-26`, `SD-32`) | Loads real 128-byte NMC9346 Microwire EEPROMs from `raw/heads/` into ACQM1 (`M1`/`M2`) or ACQM2 (`M3`/`M4`) (`0x6800..0x6807`); simulated fast rising-edge + thermal noise flows through ACQM Flash ADCs → TBC strobes/DMA1 (`0x3C000`) → EXP A15 MMU RAG + A16 WCA → DSY VRS Trace Plane (`0x70000`) |
| **Module Front-Panel CH Buttons** | Click `CH 1`..`CH 8` button directly on any installed SD-xx faceplate | Wired to ACQM `0x6810` active-low head pushbutton sense bits `[7:4]` and `0x6820` channel LEDs; pressing a channel button signals ACQM → TBC → EXP to define/toggle that channel's live waveform trace on the CRT |
| **Audible Beeper** | Automatic in `--gui` mode; press `M` or pass `--mute` to silence | Driven directly by EXP port `0x3800` (A14 555 timer + `U212` Tone DAC: bit 8 = enable, bits `[7:0]` = pitch); synthesized via optional SDL2 audio (gracefully silent if no host audio device) |
| **Fast Mode Toggle** | Click `FAST MODE` button in bottom bar, press `F` / `Tab`, or pass `--fast` | Normal mode paces execution to ~8 MHz real-time (~60 Hz `SDL_Delay`); Fast Mode disables throttling and runs all CPUs at full host speed |
| **Integer Window Scale (`1x`–`5x`)** | Click / drag `SCALE 1x..5x` slider in bottom-right bar, or pass `--scale <1..5>` | Dynamically resizes the non-resizable SDL2 window to `(1360×S, 860×S)` with nearest-neighbor (`"0"`) filtering and exact `(mx/S, my/S)` input scaling |
| **System Reset** | Click `RESET` button in bottom bar, or press `F5` / `Ctrl+R` | Full hardware reset of EXP, DSY, TBC, ACQM1/2, IPC bus, and CRT framebuffer (preserves loaded ROMs, installed sampling heads, hardware jumpers, `SCALE`, and `FAST MODE` toggle) to cleanly re-run all Power-On Self-Tests |

### CLI Options
| Flag | Description |
|---|---|
| `--fw-dir <dir>` | Path to glued firmware binaries (default: `../firmware`) |
| `--heads-dir <dir>` | Path to real NMC9346 sampling-head EEPROM `.bin` dumps (default: `../raw/heads`) |
| `--head <bay>:<model>` | Pre-insert a sampling head in bay `1`..`4` (e.g. `--head 1:SD-24`, repeatable) |
| `--boards <list>` | Comma-separated subset of `all,exp,dsy,tbc,acqm` (default: `all`) |
| `--cycles <N>` | Total x86 cycles to run in headless mode (default: `50000000`) |
| `--dump-ppm <file>` | Write the native 560×704 DSY CRT framebuffer to a binary P6 PPM image |
| `--panel-dump <file>` | Software-render the full 1360×860 front panel + 1:1 560×704 live CRT to a P6 PPM (works headlessly) |
| `--gui`, `--sdl` | Open the interactive SDL2 Tektronix 11801 front-panel GUI (when built with SDL2) |
| `--scale <N>` | Integer scaling factor for SDL2 window (default: `1`) |
| `--fast` | Start the interactive GUI in unthrottled Fast Mode (full host CPU speed) |
| `--mute` | Mute EXP `0x3800` audible beeper synthesis in `--gui` mode |
| `--rs232-cmd <str>` | Queue an ASCII command (e.g. `ID?`) into EXP SCN2681 RS-232 RX |
| `--acqm-bypass` | Assert ACQM jumper bit 0 to bypass the Executive boot handshake |
| `--exp-bypass` | Set EXP POST bypass jumper (`0x3900 = 0x00`, enabled by default in `--gui`) |
| `--full-post` | Keep EXP hardware POST jumpers (`0x3900 = 0x03`) even in `--gui` mode |
| `--trace` | Enable verbose per-instruction CPU trace output |
| `--quiet` | Reduce log verbosity to warnings/errors only |

## Verified Boot Milestones & Acceptance Tests

All 5 real glued ROMs in `firmware/` boot and execute under `make test` (**102/102 passing**, verified under `USE_SDL2=0`, `USE_SDL2=1`, and ASan/UBSan):

- **EXP (80286 + 80287)**:
  - Normal POST mode: Passes 14 consecutive POST stages (`0x1F`..`0x12`: 16-bit walking-1 RAM, BHE#/A0 byte-enable isolation, 192 KiB RAM march, system status `0x8040` / MMU bank mirror, Common + Bank 0 + Bank 1 ROM location & interleaved Fletcher-16 checksums, 8253 PIT Ch0 `INT 0x22` & Ch1 `INT 0x38`). Stops at POST `0x11` (board-level hardware expansion RAM/peripheral check).
  - POST-bypass mode (`--exp-bypass`): Boots directly into **Hunter & Ready VRTX/86 Rev. 3.04** (`VRTX_INIT` + `VRTX_GO`), switches tasks across Bank 0 (`MMU=0x01`) and Bank 1 (`MMU=0x05`), executes 80287 FPU instructions, and services 50 Hz 8253 PIT ticks via cascaded 8259A PICs with 0 undefined opcodes.
- **DSY (80186)**:
  - Configures MC6845 CRTC (`R1=0x2C`, `R6=0x23`), passes RAMless SRAM walking-1 & 5-pass march, renders the upright `"Diagnostics in Progress"` banner to Bit Plane 1, passes **all 9 C Kernel POST tests `0xFD..0xF5`** (U612/U602 ROM location & Fletcher-16 checksums, DMA0, DMA1, Timer 0, Timer 1, Timer 2), and enters Executive Communication (`0xF4`).
- **TBC (80186)**:
  - Passes CPU register walking patterns, 80186 Chip-Select readback, relocates PCB via `RELREG=0x337F` to memory `0x37F00`, passes stackless U400/U410 ROM Fletcher-16 checksums and Static RAM tests, enters C POST (`EEE5`), passes Timer 0/1/2 tests (124k+ IRQs), and reaches the Interrupt Controller / PCB test (`E733`).
- **ACQM (MC6809)**:
  - Passes ROM header & Fletcher-16 checksum (`0xFA -> 0xF9`), 24 KiB RAM walking-1 & march (`0xF9 -> 0xF8`), jumps to Bank 1 `main()` (`0x8B66`), and shifts all **18,000 bits** (2,250 bytes) of the embedded Xilinx XC2018 FPGA bitstream via `0x6000` (with `--acqm-bypass`).

