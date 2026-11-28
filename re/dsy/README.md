# Tektronix 11801 Display Subsystem (DSY) Firmware — Reverse Engineering

Reverse engineering of `firmware/dsy_80186.bin` (128 KiB, Intel 80186, mapped at `0xE0000..0xFFFFF`), the Display Subsystem processor of the Tektronix 11801 Digital Sampling Oscilloscope.

## 1. ROM Image & Header Metadata

| Property | Value |
|---|---|
| Image | `firmware/dsy_80186.bin` (131,072 bytes / 128 KiB) |
| CPU | Intel 80186 (16-bit data bus, real mode) |
| Address Range | `0xE0000..0xFFFFF` (active code/data: `0xE0000..0xF40E3`, boot: `0xFFC00..0xFFFFF`; `0xF40E4..0xFFBFF` is `0xFF` padding) |
| Reset Vector | `FFFF:0000` (`0xFFFF0`) → `jmp far FFC0:0000` (`0xFFC00`) |
| Even EPROM (LSB) | `160-5503-02.bin` (Socket `U612`, tag `0xF8`, Fletcher-16 `0x1539`) |
| Odd EPROM (MSB) | `160-5502-02.bin` (Socket `U602`, tag `0xF9`, Fletcher-16 `0x1FE6`) |
| Interleaved Copyright | `0xE000E..0xE0041`: `"Copr.(c)Tek, Inc., 1988,89"` (duplicated in both even & odd ROMs) |

## 2. 80186 Chip-Select Memory & I/O Map

Configured immediately on reset at `FFC0:0008..0031` (see [boot_ffc0.asm](disasm/boot_ffc0.asm)) and re-asserted at `F3A3:001D..0046`:

| Register | Port | Value | Decoded Mapping |
|---|---|---|---|
| `RELREG` | `0xFFFE` | `0x20FF` | Internal PCB mapped in **I/O space** at `0xFF00..0xFFFF` |
| `UMCS` | `0xFFA0` | `0xC038` | Upper Memory: `0xC0000..0xFFFFF` (256 KiB window, 0 WS) — covers 128 KiB EPROM at `0xE0000..0xFFFFF` |
| `LMCS` | `0xFFA2` | `0x00F8` | Lower Memory: `0x00000..0x0FFFF` (64 KiB Static RAM, 0 WS) |
| `MMCS` | `0xFFA6` | `0x41F8` | Mid-Range Memory base `0x40000`, 0 WS |
| `MPCS` | `0xFFA8` | `0xA0B8` | 256 KiB total MCS (`4 × 64 KiB` blocks `MCS0..MCS3`), **7 PCS pins in I/O space** |
| `PACS` | `0xFFA4` | `0x003B` | Peripheral base `0x0000` in I/O space, 3 wait states, external `READY` |

### Physical Memory Map

| Range | CS | Size | Function |
|---|---|---|---|
| `0x00000..0x003FF` | `LMCS` | 1 KiB | 80186 Interrupt Vector Table (IVT) |
| `0x00100..0x00AFF` | `LMCS` | ~2.5 KiB | Module globals & state segments (`0010`, `0012`, `0022`, `0065` IBCS, `0072`, `0075` diag timers, `009E..00AF` SM/hardcopy/shadows) |
| `0x00B00..0x00FFF` | `LMCS` | 1.25 KiB | Stacks: App stack `00B0:0500` (`0x01000`), POST stack `00C0:0370` (`0x00F70`) |
| `0x01000..0x0FFFF` | `LMCS` | 60 KiB | Dynamic SRAM heap managed by `alloc.getmem` (`CS=0xE521`) |
| `0x40000..0x4FFFF` | `MCS0` | 64 KiB | Mid-range memory bank 0 |
| `0x50000..0x5FFFF` | `MCS1` | 64 KiB | **Bit Plane 2** (`53,760` active bytes = `0x6900` words) |
| `0x60000..0x6FFFF` | `MCS2` | 64 KiB | **Bit Plane 1** (`53,760` active bytes = `0x6900` words) |
| `0x70000..0x7FFFF` | `MCS3` | 64 KiB | **Trace Plane** (`0x70000` trace data, `0x78000` ctrl/clear, `0x78A00` DMA staging, `0x79000` metadata) |
| `0xE0000..0xFFFFF` | `UMCS` | 128 KiB | Display Subsystem EPROM (`U612` even + `U602` odd) |

### I/O Port Map (PCS0..PCS6 & PCB)

| Port(s) | CS | Name | Details |
|---|---|---|---|
| `0x0000..0x000C`, `0x001E` | `PCS0` | Video Timing / Priority / Mask | Init sequence at `FFC0:0111` & `F38E:00DD`: `0x00=0x02`, `0x02=0x24`, `0x04=0x27,0xD1`, `0x08=0xDF`, `0x06=0x03`, `0x0C=0xFF`, `0x1E=0x00` |
| `0x0010` | `PCS0` | `DSY_CTRL1` | Shadowed at `00AE:0000`. Bits `[2:0]` = waveform/trace DMA channel; bit `6` (`0x40`) = display mode (`SM_OP_SET_DISPLAY_MODE`) |
| `0x0012` | `PCS0` | `DSY_CTRL2` | Shadowed at `00AE:0002`. Bit `7` (`0x80`) = CRT unblank; bit `4` (`0x10`) = diag display enable; bits `[2:0]` = serial shift interface (`bit0=SDATA`, `bit1=SCLK`, `bit2=STROBE`) for 24-bit boot config `0x053977` and 8-bit intensity DAC (`E91D:02D6`) |
| `0x0080` | `PCS1` | `CRTC_ADDR_STATUS` | MC6845/HD6345 CRTC index (write) / status (read: **bit 5 `0x20` = VSync**, polled by `wait_vsync` at `E6FC:00F6`) |
| `0x0082` | `PCS1` | `CRTC_DATA` | MC6845/HD6345 CRTC data register |
| `0x0100` / `0x0101` | `PCS2` | `DSY_DIAG_LATCH` | Diagnostic status/LED latch: `[15]` = scope probe trigger pulse, `[9:8]` = `0x01` fail / `0x02` running / `0x03` passed, `[7:0]` = inverted POST test code (`0xFF`, `0xFE`, ..., `0x00`) |
| `0x0192..0x019E` | `PCS3` | `DSY_CMAP_LUT` | 7 × 16-bit Color Map / Palette LUT entries (even addresses), updated on VSync by `E91D:0222` |
| `0x0200` | `PCS4` | `IBCS_CMD_PORT` | Executive IBCS Command Port (16-bit DMA0 RX / DMA1 TX) |
| `0x0202` | `PCS4` | `IBCS_CMD_ALT_PORT` | Executive IBCS Alternate/Waveform DMA0 Port |
| `0x0280` | `PCS5` | `IBCS_WFM_PORT` | Executive IBCS Waveform Data Port |
| `0x0300` | `PCS6` | `IBCS_STATUS_PORT` | Executive IBCS DMA / Handshake Status Port |
| `0xFF00..0xFFFF` | `PCB` | `I186_PCB` | Intel 80186 Interrupt Controller, Timers 0–2, DMA 0–1, Chip-Select Unit |

## 3. Video Hardware & Vertical-Scan CRT Geometry

The Tektronix 11801 uses a **vertical-scan CRT** (portrait raster orientation rotated 90° relative to standard horizontal monitors) so that each scanline corresponds to a single horizontal time column of an oscilloscope waveform:

- **CRTC Timing** (`FFC0:0069..0110`): `R0=0x37` (56 total), `R1=0x2C` (44 displayed × 16 px = **704 pixels**), `R4=0x24`, `R6=0x23` (35 displayed rows × 16 scanlines = **560 columns**), `R9=0x0F` (16 lines/row).
- **Bit Planes 1 & 2** (`0x60000`, `0x50000`): Stride = `0x60` (96 bytes = 768 bits) per column × 560 columns = **53,760 bytes (`0x6900` words)** per plane.
- **Boot Font** (`EAAF:0E40` = `0xEB930`): 10 × 16-bit words (20 bytes) per ASCII glyph, written directly to Bit Plane 1 with column stride `0x60` during RAMless POST.
- **Trace Plane** (`0x70000`): Dedicated hardware waveform plane cleared to idle sentinel `0x1000`. Supports real-time YT waveform persistence/envelope display independently of UI text/menus on Bit Planes 1 & 2.

## 4. Executive IBCS IPC Protocol & Screen Manager (`SM_dispatch`)

The Executive Processor (80286) and Display Subsystem (80186) communicate over `IBCS_CMD_PORT` (`0x0200`/`0x0202`) using 80186 **DMA Channel 0** (RX) and **DMA Channel 1** (TX) (see [ibcs_ipc.c](src/ibcs_ipc.c)):

- **Packet Framing**: 16-word (32-byte) base transfer into a 2-slot RX ring (`0065:0008`, stride `0x0120`):
  - `word[0]`: Tag (`0xF004` = normal IBCS command, `0xF00A` = `DSY_LOCK` synchronized command)
  - `word[1]`: Extension length in words (`0..0x88` / 136 words max; if `> 0`, `ibcs_rx_isr` immediately chains a continuation DMA0 transfer with `dst=NULL`)
  - `word[2..15]`: 14-word `sm_msg_t` (`opcode` at byte offset `+4`)
- **ISR Fast-Path**: If `msg->opcode == 0x1F` (`SM_OP_YT_WFM_UPDATE`) and `tag != 0xF00A`, `ibcs_rx_isr` (`E86D:0073`) invokes `yt_wfm_update` (`E43F:0000`) directly inside the ISR for minimum waveform latency.
- **Command Dispatch**: All other messages wake `ibcs_get_msg()` (`E86D:0168`) in `dsymain()` (`E841:0000`), which calls `SM_dispatch()` (`E2C8:0000`, 39-opcode jump table at `E2C8:002A` — see [sm_dispatch.c](src/sm_dispatch.c)):
  - `1..5`: Display mode, CRT blank/unblank, Color Map LUT, Serial Intensity DAC (`E91D`)
  - `6..19, 23..24, 27..28, 32, 36..39`: Screen Manager objects, raster cmds, envelopes, icons, labels, menus, scrolling text, snapshots, bracketed commands (`E164`, `E2FE`, `E3C8`)
  - `20..21`: Graticule/cursor helpers (`E269`)
  - `22, 25..26`: Hardcopy/plotter output (`E558`)
  - `29..31`: YT waveform erase / define / live update (`E43F`)
  - `33..34`: Re-enter Self-Test / Comm-Test diagnostics (`F3A3:000A`)
  - `35`: `dsyureset` (`E91D:00A7`)

## 5. Interrupts, Timers, DMA & POST Diagnostics

- **Diagnostic IVT** (installed by `F20C:0069` using `F3BF` ISRs): `INT 2` NMI (`F3BF:00E5`), `INT 8` Timer 0 (`F3BF:009D`), `INT 10` DMA0 (`F3BF:007C` → `ECFA:0083`), `INT 11` DMA1 (`F3BF:0091`), `INT 18` Timer 1 (`F3BF:00B5`), `INT 19` Timer 2 (`F3BF:00CD`).
- **Runtime IVT** (initialized by `E6E2:0000` CRT0 + `E8E2:0000` + `E86D` dynamic vectoring): `INT 10` switches dynamically between `E6F0:001C` (Command RX) and `E6F0:002F` (Waveform RX); `INT 11` uses `E6F0:00A3` (DMA1 TX completion).
- **POST Sequence**:
  1. **RAMless Assembly Kernel POST** (`FFC0:020E..03B5`): Walking-1 SRAM Data Lines (`0xFF`) and 5-pass SRAM March test (`0xFE`). Failures draw `"Dsy Kernel Failure"` directly to Bit Plane 1 without RAM and enter an infinite oscilloscope trigger loop pulsing port `0x0100` bit 15.
  2. **9-Step C Kernel POST** (`F12C:0000`): U612/U602 ROM Location (`0xFD`/`0xFC`), U612/U602 Fletcher-16 Checksum (`0xFB`/`0xFA`), DMA0/DMA1 (`0xF9`/`0xF8`), Timers 0/1/2 (`0xF7`/`0xF6`/`0xF5`), followed by Executive Communication (`F070:0000`) and transition via `F3A3:000A` → `EF33:0000`.
  3. **Extended Self-Test** (`ECFA..F268`): Covers ROM, SRAM, Timers, DMAs, Exec Interface, Timing, Address Mux, Bit Planes 1 & 2, Trace Plane, VRS Gen, CRT Driver, Dsy Control, and Video Gen, mapping failures to FRUs (`Display Controller Board`, `Compressor Board`, `CRT Driver Board`, `Cathode Ray Tube (CRT)`, `Firmware Kit`).
  4. **Easter Egg Credits** (`ED7B:0000`): Hidden scroller containing 77 lines of Tektronix 11801 contributors (`Agoston Agoston` through `Harold Vandecoevering`, `0xED88E`) and a 25-line Display Subsystem team list (`selector == 0x35`, `0xEE74C`), rendered via `SM_dispatch` opcode `0x11` (`SM_OP_SCROLL_TEXT`).

## 6. Compiler & ABI Notes

The firmware is written primarily in **16-bit C (Large memory model)** with hand-written 80186 assembly for boot, CRT0, ISRs, I/O wrappers, and fast blitting:
- **Per-module `CS` segments**: Each `.c` compilation unit is linked on a 16-byte paragraph boundary (67 distinct `CS` segments) with a `CS`-relative constant pool (`cs:[off]`) holding 16:16 far pointers to SRAM globals and jump tables.
- **Calling Convention**: Standard `cdecl` far calls (`lcall` / `retf`), caller cleans stack (`add sp, N`), return values in `AX` (16-bit) or `DX:AX` (32-bit / far pointer).
- **Distinctive Prologue**: `push si; push di; push bp; mov bp, sp` (callee-saved `SI`/`DI` pushed *before* `BP`, placing the first argument at `[bp+0x0A]` for far calls; zeroing uses `sub ax, ax` / `sub ah, ah`).

## 7. Coverage Summary

Every byte of `firmware/dsy_80186.bin` (131,072 bytes, `0xE0000..0xFFFFF`) is accounted for in [coverage.json](coverage.json) with **0 unaccounted bytes** and **100% function coverage** across all 73 CS segments:

| Category | Bytes | % of ROM | Coverage & Notes |
|---|---:|---:|---|
| **Code** | 65,937 | 50.31% | 292 / 292 functions (100%) across 73 CS segments (`src/*.c` + `disasm/*.asm`) |
| **Data** | 16,965 | 12.94% | `CS=0xEAAF` graphics/icons/10×16 font (8,784 B) + diag/FRU/POST/credits string pools (8,181 B) |
| **Header** | 68 | 0.05% | `0xE0000..0xE0043`: U612/U602 Fletcher-16 checksums, socket tags (`0xF8`/`0xF9`), interleaved copyright |
| **Reset Vector** | 5 | 0.00% | `0xFFFF0..0xFFFF4`: `jmp far FFC0:0000` (`EA 00 00 C0 FF`) |
| **Padding** | 48,097 | 36.69% | 100% pure `0xFF` alignment/unused EPROM space (`0xF40E4..0xFFBFF` = 47,900 B + alignment gaps) |
| **Unaccounted** | **0** | **0.00%** | **100.00% total binary coverage** |
| **Total** | **131,072** | **100.00%** | `0xE0000..0xFFFFF` (128 KiB) |

## 8. Deliverables & Module Index

| File | Description |
|---|---|
| [disasm/boot_ffc0.asm](disasm/boot_ffc0.asm) | Byte-verified 80186 assembly: Reset vector (`FFFF:0000`), PCB/CRTC init, RAMless POST (`FFC0:0000..03C6`) |
| [disasm/crt0_and_isrs.asm](disasm/crt0_and_isrs.asm) | Byte-verified 80186 assembly: Post-POST transition (`F3A3`), CRT0 (`E6E2`), Runtime & Diag ISRs (`E6F0`, `F3BF`), low-level runtime (`E6FC`, `E710..E715:000D`) |
| [disasm/asm_blitters.asm](disasm/asm_blitters.asm) | Byte-verified 80186 assembly: Fast vector/line/trace-span, bitplane copy, glyph, rect-fill, font-row & icon blitters (`E715:000E..E840F`) |
| [disasm/diag_asm.asm](disasm/diag_asm.asm) | Byte-verified 80186 assembly: Diagnostic RAM/video march, CRTC init, frame delay, Fletcher-16, timer waits, CRC16, Trace ASM & `struct_copy_10` (`F384..F40E3`) |
| [src/hw_regs.h](src/hw_regs.h) | 80186 PCB, CRTC, Video/Display Control, Color Map, IBCS ports, memory segments, structs |
| [src/clip_engine.c](src/clip_engine.c) | Z-order compositor, clip exception table & DnScan/UpScan engine (`E006`, 15 functions) |
| [src/sm_objects.c](src/sm_objects.c) | Screen Manager object CRUD, raster/envelope/icon/label/menu/scroll cmds, graticule, user text & snapshots (`E164`, `E269`, `E2FE`, `E3C8`, 24 functions) |
| [src/sm_dispatch.c](src/sm_dispatch.c) | 39-opcode `SM_dispatch()` (`E2C8`) & `SMUrectXrect()` (`E398`) |
| [src/yt_waveform.c](src/yt_waveform.c) | YT waveform rendering (`E43F`, 6 functions) & coalescing heap allocator (`E521`, 4 functions) |
| [src/hardcopy.c](src/hardcopy.c) | Hardcopy / plotter raster & vector export engine (`E558`, 17 functions) |
| [src/dsymain.c](src/dsymain.c) | `dsymain()` (`E841`), `dsy_warning()` (`E84A`), runtime IVT/HW init (`E8E2`), `dsyureset()` & display control (`E91D`) |
| [src/ibcs_ipc.c](src/ibcs_ipc.c) | Executive IBCS DMA0/DMA1 protocol (`E86D`, 8 functions) |
| [src/draw_primitives.c](src/draw_primitives.c) | Display drawing primitives: `dsyuassert`/`dsyuremove`, boxes, rasters, `dsyuline`, text, glyphs, icons, rect fills (`E966..EA8C`, 11 functions) |
| [src/post_diag.c](src/post_diag.c) | Kernel POST (`F12C`), diagnostic dispatcher (`EF33:0000`), Easter egg credits (`ED7B`) |
| [src/diag_comm_and_loops.c](src/diag_comm_and_loops.c) | Video plane memory tests, diagnostic IBCS DMA layer, POST DMA0/1 tests, FRU formatters & self-test/comm-test loops (`ECD4..EFEF`, 39 functions) |
| [src/diag_hw_tests.c](src/diag_hw_tests.c) | ROM Location/Fletcher-16, SRAM, Timers 0–2, Exec Interface, Address Mux, CRTC, Video Gen, VRS Gen, CRT Driver & Color Map diagnostics (`F029..F268`, 69 functions) |
| [src/rom_data_tables.c](src/rom_data_tables.c) | Documented ROM header, `EAAF` graphics/icons/10×16 font tables, diagnostic/FRU/POST string pools & Easter egg credits |
| [symbols.json](symbols.json) | Complete JSON symbol map (292 functions across 73 CS segments, 255 named, memory map, I/O ports) |
| [coverage.json](coverage.json) | Exact byte-range accounting covering all 131,072 bytes (`0xE0000..0xFFFFF`, 0 unaccounted bytes) |
