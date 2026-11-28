# Tektronix 11801 Multi-Processor Emulator (`emu/`)

A fast, standalone C11 multi-processor emulator for the **Tektronix 11801 Digital Sampling Oscilloscope**, built directly from the reverse-engineered hardware documentation in `re/` and designed to boot the real glued EPROM images in `firmware/`.

## Architecture

The emulator models all **four processors** and their board-level peripherals running in lockstep:

| Board | CPU | Firmware Image(s) | Emulated Subsystems |
|---|---|---|---|
| **EXP** (Executive Processor) | Intel 80286 (real mode) + Intel 80287 FPU | `exp_bank0_80286.bin` (512 KiB)<br>`exp_bank1_80286.bin` (512 KiB) | External MMU bank latch (`I/O 0x00`), 512 KiB RAM, 3× cascaded 8259A PICs (`0x0900`/`0x0200`/`0x0400`), 8253 PIT (`0x3100..0x3106`, 50 Hz VRTX tick), 8279 KBD/DISP (`0x3300`/`0x3302`), SCN2681 RS-232 DUART (`0x4200..0x421E`), TMS9914A GPIB (`0x4100..0x410E`), WCA regs (`0x1000..0x1980`), Centronics, diag LEDs/jumpers (`0x3800`/`0x3900`/`0x8002`), IBCS IPC |
| **DSY** (Display Subsystem) | Intel 80186 + Internal PCB | `dsy_80186.bin` (128 KiB) | 80186 PCB in I/O space (`0xFF00..0xFFFF`), 64 KiB SRAM, Bit Plane 1 (`0x60000`), Bit Plane 2 (`0x50000`), Trace Plane (`0x70000`), MC6845 CRTC (560×704 vertical-scan CRT with VSync), Color Map LUT (`0x0192..0x019E`), serial shift DAC (`0x0012`), IBCS DMA0/DMA1 IPC (`0x0200..0x0300`) |
| **TBC** (Time Base Controller) | Intel 80186 + Internal PCB | `tbc_80186.bin` (256 KiB) | Dual ROM (Lower Operational + Upper Boot/Diag), `RELREG=0x337F` PCB relocation to memory `0x37F00..0x37FFF`, 128 KiB SRAM, PCS0 strobe/trigger/ramp/cal/LED registers (`0x30000`), PCS4/5 34-bank MCU arbiter (`0x30200`), MCS0..3 Executive FIFO (`0x38000`), 512 KiB MCU A–D shared memory (`0x40000..0xBFFFF`) |
| **ACQM** (Acquisition MPU, A25) | Motorola MC6809 | `acqm_6809.bin` (64 KiB) | 2×32 KiB banked ROM (`0x6830` bit 7), 24 KiB RAM (`0x0000..0x5FFF`), Xilinx XC2018 FPGA serial bitstream loader (`0x6000`), Diag ADC/DACs (`0x7000..0x741F`), 2× NMC9306/9346 Microwire EEPROMs (`0x6800..0x6807`), jumpers/LEDs (`0x6810`), dual-port Executive mailbox (`0x2BA2..0x2C47`) |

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
│   ├── video_out.h        # 560x704 CRT renderer (PPM + optional SDL2)
│   └── machine.h          # Multi-processor machine glue
├── src/
│   ├── cpu_x86.c          # 80186/80286 real-mode + 80287 FPU core
│   ├── i186_pcb.c         # 80186 integrated PCB (CS, Timers 0-2, DMA 0-1, PIC)
│   ├── cpu_6809.c         # Motorola MC6809 core
│   ├── ipc_bus.c          # IPC FIFOs
│   ├── board_exp.c        # EXP board & peripherals
│   ├── board_dsy.c        # DSY board & video/CRTC/IBCS peripherals
│   ├── board_tbc.c        # TBC board & timebase/arbiter peripherals
│   ├── board_acqm.c       # ACQM board & FPGA/ADC/EEPROM peripherals
│   ├── video_out.c        # PPM export & optional SDL2 display
│   ├── machine.c          # Lockstep multi-CPU scheduler
│   └── main.c             # CLI frontend
└── tests/
    └── test_boot.c        # Automated standalone & integrated boot test suite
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

### Interactive SDL2 Display
```bash
./tek11801_emu --fw-dir ../firmware --boards all --acqm-bypass --sdl --scale 1
```
Press `Esc` or close the window to exit.

### CLI Options
| Flag | Description |
|---|---|
| `--fw-dir <dir>` | Path to glued firmware binaries (default: `../firmware`) |
| `--boards <list>` | Comma-separated subset of `all,exp,dsy,tbc,acqm` (default: `all`) |
| `--cycles <N>` | Total x86 cycles to run in headless mode (default: `50000000`) |
| `--dump-ppm <file>` | Write the 560×704 DSY CRT framebuffer to a binary P6 PPM image |
| `--sdl` | Open an interactive SDL2 display window (when built with SDL2) |
| `--scale <N>` | Integer scaling factor for SDL2 window (default: `1`) |
| `--rs232-cmd <str>` | Queue an ASCII command (e.g. `ID?`) into EXP SCN2681 RS-232 RX |
| `--acqm-bypass` | Assert ACQM jumper bit 0 to bypass the Executive boot handshake |
| `--exp-bypass` | Set EXP POST bypass jumper (`0x3900 = 0x00`) to boot directly into VRTX/86 |
| `--trace` | Enable verbose per-instruction CPU trace output |
| `--quiet` | Reduce log verbosity to warnings/errors only |

## Verified Boot Milestones & Known Limits

All 5 real glued ROMs in `firmware/` boot and execute under `make test` (**26/26 passing in <2s**):

- **EXP (80286 + 80287)**:
  - Normal POST mode: Passes 14 consecutive POST stages (`0x1F`..`0x12`: 16-bit walking-1 RAM, BHE#/A0 byte-enable isolation, 192 KiB RAM march, system status `0x8040` / MMU bank mirror, Common + Bank 0 + Bank 1 ROM location & interleaved Fletcher-16 checksums, 8253 PIT Ch0 `INT 0x22` & Ch1 `INT 0x38`). Stops at POST `0x11` (board-level hardware expansion RAM/peripheral check).
  - POST-bypass mode (`--exp-bypass`): Boots directly into **Hunter & Ready VRTX/86 Rev. 3.04** (`VRTX_INIT` + `VRTX_GO`), switches tasks across Bank 0 (`MMU=0x01`) and Bank 1 (`MMU=0x05`), executes 80287 FPU instructions, and services 50 Hz 8253 PIT ticks via cascaded 8259A PICs with 0 undefined opcodes.
- **DSY (80186)**:
  - Configures MC6845 CRTC (`R1=0x2C`, `R6=0x23`), passes RAMless SRAM walking-1 & 5-pass march, renders the `"Diagnostics in Progress"` banner to Bit Plane 1 (775 active pixels, exportable via `--dump-ppm` to a 560×704 P6 PPM), passes C Kernel POST tests `0xFD..0xF8` (U612/U602 ROM location & Fletcher-16 checksums, DMA0, DMA1), and enters Timer 0 (`0xF7`, subtest 1 passes; subtest 2's tight 9–14 iteration cycle-calibration window is sensitive to exact per-instruction 80186 bus-cycle timing).
- **TBC (80186)**:
  - Passes CPU register walking patterns, 80186 Chip-Select readback, relocates PCB via `RELREG=0x337F` to memory `0x37F00`, passes stackless U400/U410 ROM Fletcher-16 checksums and Static RAM tests, enters C POST (`EEE5`), passes Timer 0/1/2 tests (124k+ IRQs), and reaches the Interrupt Controller / PCB test (`E733`).
- **ACQM (MC6809)**:
  - Passes ROM header & Fletcher-16 checksum (`0xFA -> 0xF9`), 24 KiB RAM walking-1 & march (`0xF9 -> 0xF8`), jumps to Bank 1 `main()` (`0x8B66`), and shifts all **18,000 bits** (2,250 bytes) of the embedded Xilinx XC2018 FPGA bitstream via `0x6000` (with `--acqm-bypass`).

