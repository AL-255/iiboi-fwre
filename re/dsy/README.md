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

## 2b. Peripheral Chips in Memory & I/O Space (Known & Unknown)

### Known Peripheral Chips

| IC / Family | Address Range (CS) | IRQ / DMA Wiring | Firmware Evidence & Observed Behavior |
|---|---|---|---|
| **Intel 80186 Integrated PCB** (Interrupt Controller, Timers 0–2, DMA 0–1, Chip-Select Unit) | I/O `0xFF00..0xFFFF` (`RELREG=0x20FF`) | Internal: `INT 8/18/19` (Timers 0–2), `INT 10/11` (DMA 0/1), `INT 12` (`INT0`) | Relocated to I/O space at `FFC0:0008` and `F3A3:001D`. `IMASK` (`0xFF28`), `EOI` (`0xFF22=0x8000`), Timers 0–2 (`0xFF50..0xFF66`, POST tested in `F192`), DMA0 (`0xFFC0..0xFFCA`, IBCS RX), DMA1 (`0xFFD0..0xFFDA`, IBCS TX, POST tested in `EF33:0040/0206`). |
| **MC6845 / HD6345 CRT Controller (CRTC)** | I/O `0x0080` (index W / status R), `0x0082` (data R/W) (`PCS1`) | Polled VSync (status bit 5 `0x20`) | Initialized at `FFC0:0069`, `F38E:0002`, and `E8E2:00B6` with `R0=0x37`, `R1=0x2C`, `R2=0x2A`, `R3=0x0A`, `R4=0x24`, `R5=0x08`, `R6=0x23`, `R7=0x23`, `R8=0x04`, `R9=0x0F`, `R12=0x00`, `R13=0x00` (704×560 portrait CRT). Polled for VSync in `wait_vsync` (`E6FC:00F6`) and `F0B1`/`F268` diagnostics. |
| **UV-EPROM Pair `U612` & `U602`** (2 × 64 KiB, 27512-class) | Mem `0xE0000..0xFFFFF` (`UMCS=0xC038`, 0 WS) | Read-only 16-bit bus (even/odd interleaved) | `U612` (`160-5503-02`, even LSB, tag `0xF8`, Fletcher-16 `0x1539`) and `U602` (`160-5502-02`, odd MSB, tag `0xF9`, Fletcher-16 `0x1FE6`), verified by Kernel POST (`F149:0000..0138` & `F3BF:000E`). |
| **64 KiB Static RAM** (Display CPU Work SRAM) | Mem `0x00000..0x0FFFF` (`LMCS=0x00F8`, 0 WS) | 16-bit CPU & DMA0/DMA1 target | Verified RAMless at `FFC0:020E..03B5` (walking-1 + 5-pass march) and extended march in `F149:0280`/`F384:0000`. Holds IVT, stacks (`00B0:0500`, `00C0:0370`), module globals, IBCS RX/TX rings (`0065`), and coalescing heap (`E521`). |
| **Bit Planes 1 & 2 Video RAM** (2 × 64 KiB VRAM) | Mem `0x60000..0x6FFFF` (`MCS2`), `0x50000..0x5FFFF` (`MCS1`) | Dual-ported / time-muxed with CRT video shifter | 53,760 active bytes (`0x6900` words = 560 cols × 96 bytes/col) per plane. Cleared in `F3A3:0063` & `E91D:0000`, blitted by `E715..E80F`, and march/address-tested in `ECD4:0000..0147`. |
| **Color Map / Palette LUT RAMDAC** (7-entry palette) | I/O `0x0192..0x019E` (even ports, 7 × 16-bit) (`PCS3`) | Updated during VSync blanking | Written on VSync by `dsy_set_color_map` (`E91D:0222`, SM opcode 4); walking-1 and checkerboard read/write tested by `F268:0BF0` and `F268:0D2D`. |

### Unknown / Custom / Unidentified Peripherals

| Functional Block (Unidentified IC) | Address Range (CS) | Observed R/W Bit Behavior | Functional Hypothesis & Firmware Evidence |
|---|---|---|---|
| **Video Timing, Priority & Plane-Mask Gate Array** (custom Tektronix ASIC/PAL) | I/O `0x0000, 0x0002, 0x0004, 0x0006, 0x0008, 0x000C, 0x001E` (`PCS0`) | Write-only init (`0x00=0x02`, `0x02=0x24`, `0x04=0x27` then `0xD1`, `0x06=0x03`, `0x08=0xDF`, `0x0C=0xFF`/`0xFFFF`, `0x1E=0x00`); `0x000C` & `0x0008` also probed in `F268:0E84/100B`. | Custom Tektronix Display Controller video combiner/priority/masking logic governing plane-to-CRT mixing, attribute muxing, and plane enable masks (`F03C:016B`, `F268:0E84`, FRU: *Display Controller Board*). |
| **Display Control Latches (`DSY_CTRL1`, `DSY_CTRL2`)** | I/O `0x0010`, `0x0012` (`PCS0`) | R/W byte/word (shadowed at `00AE:0000/0002`). `0x0010`: `[2:0]` = waveform/trace DMA channel select, bit 6 (`0x40`) = display mode. `0x0012`: bit 7 (`0x80`) = CRT unblank, bit 4 (`0x10`) = diag display enable, `[2:0]` = serial `SDATA`/`SCLK`/`STROBE`. | Board-level control register latch on the Display Controller Board (`E6FC:0104`, `E86D:03CD`, `E91D:0104/015C`, `F268:0325`). |
| **Serial VRS Generator & CRT Intensity DAC Chain** | Bit-banged via `DSY_CTRL2` (`0x0012`) bits `[2:0]` (`PCS0`) | `bit0=SDATA`, `bit1=SCLK` (rising edge shifts), `bit2=STROBE` (latches). 24-bit boot config `0x053977` shifted MSB-first (`FFC0`, `E91D:017D`); 8-bit inverted intensity `~val` shifted by `E91D:02D6` (default `0x9A`). | Custom Tektronix Variable Raster/Sweep (VRS) shift register + serial CRT intensity/brightness DAC on the *CRT Driver Board* / *Display Controller Board* (tested by `F20C:01FA/0273`, `F268:0000/018F/08BD`). |
| **Diagnostic Status / LED / Probe-Trigger Latch** | I/O `0x0100` (word) / `0x0101` (hi byte) (`PCS2`) | Write-only. `[15]` = oscilloscope trigger pulse (toggled in infinite failure loop for bench probing), `[9:8]` = `01` fail / `10` running / `11` passed, `[7:0]` = inverted POST test code (`0xFF..0xF5`). | Discrete TTL/PAL board diagnostic latch & service-probe trigger port (`FFC0:0000`, `F12C:0000`, `F3A3:0016`). |
| **Executive IBCS Parallel DMA Bridge** (EXP 80286 ↔ DSY 80186) | I/O `0x0200`, `0x0202` (`PCS4`), `0x0280` (`PCS5`), `0x0300` (`PCS6`) | `0x0200`/`0x0202`: 16-bit bidirectional command/waveform FIFO ports wired to 80186 `DRQ0`/`DRQ1` (DMA0 RX, DMA1 TX). `0x0280`: 16-bit waveform data port. `0x0300`: R/W handshake/status register (bit 0 = data ready). | Custom Tektronix Inter-Board Communication System (IBCS) parallel mailbox/FIFO gate array bridging the Executive (80286) and Display (80186) processors (`E86D`, `ECFA`, `F070`, `F0B1:0231..044A`, `F268:0BF0..100B`). |
| **Hardware Waveform Trace Plane Controller & Persistence RAM** | Mem `0x70000..0x7FFFF` (`MCS3`) | `0x70000..0x77FFF`: 16-bit `(Y_min, Y_max)` trace span pairs (`0x1000` = idle/empty sentinel, bits `[15:13]` = color/persistence, `[8:0]` = Y coord). `0x78000`: ctrl/clear words. `0x78A00`: DMA0 waveform staging. `0x79000`: trace metadata. | Custom Tektronix hardware waveform rasterizer/persistence plane (associated with *Display Controller* / *Compressor Board*) allowing real-time YT waveform updates without redrawing UI Bit Planes (`E43F`, `E558:0000/17FB`, `ECD4:007C/00B9`, `F268:100B`). |
| **Mid-Range Memory Bank 0 (`MCS0`)** | Mem `0x40000..0x4FFFF` (`MCS0`) | Decoded by `MMCS=0x41F8`, `MPCS=0xA0B8` (0 WS, 64 KiB window); no direct reads/writes observed in active runtime or POST code. | Reserved / unpopulated 64 KiB VRAM or expansion plane window in the `MCS0..MCS3` 256 KiB video memory decode block. |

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
| [symbols.json](symbols.json) | Complete JSON symbol map (292 functions across 73 CS segments, 292/292 = 100% named, memory map, I/O ports) |
| [coverage.json](coverage.json) | Exact byte-range accounting covering all 131,072 bytes (`0xE0000..0xFFFFF`, 0 unaccounted bytes) |
