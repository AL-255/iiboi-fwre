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
| `0x0000..0x000C`, `0x001E` | `PCS0` | `U523` 8256A MUART Regs | Init sequence at `FFC0:0111` & `F38E:00DD`: `0x00=0x02`, `0x02=0x24`, `0x04=0x27,0xD1`, `0x08=0xDF`, `0x06=0x03`, `0x0C=0xFF`, `0x1E=0x00` |
| `0x0010` | `PCS0` | `DSY_CTRL1` (MUART Port 1) | Shadowed at `00AE:0000`. `[2:0]` = waveform color attr (`->` Trace Plane `[15:13]`); `[3]` = attr flag (`->` Trace Plane bit 9); **`[5]` (`0x20`, RO `DATA IN`)** = `U125` VRS 16-bit output shift reg MSB; **`[6]` (`0x40`, `SCALE(L)`/dual-axis)** = half-scale (`>>8` vs `>>7`) on `0x0202` and `y=256` split in `U125` |
| `0x0012` | `PCS0` | `DSY_CTRL2` (MUART Port 2) | Shadowed at `00AE:0002`. `[0]=SDATA` (shared serial out); `[1]=BRITE CLK` (rising edge shifts MSB-first -> 8-bit `A8 U601` CRT intensity DAC, default `224`); `[2]=COLOR CLK` (rising edge shifts LSB-first -> 24-bit `U125` Color Map, boot default `0x053977`); `[3]=VRS IN CLK` (shifts 12-bit `U125` capture cfg); **`[4]=LOOPBACKEN(L)`** (active-low: `0` = local 64-word DMA loopback FIFO `D1622` driving `DRQ0`/`DRQ1`, `1` = live EXP IBCS); `[5]=VRS GATE` (rising edge captures 16-px col `512` slice into `U125` out reg); `[6]=VRS OUT CLK` (shifts `U125` out reg -> `DSY_CTRL1[5]`); `[7]=UNBLANK` |
| `0x0080` | `PCS1` | `CRTC_ADDR_STATUS` | MC6845/HD6345 CRTC index (write) / status (read: **bit 5 `0x20` = VSync**, polled by `wait_vsync` at `E6FC:00F6`) |
| `0x0082` | `PCS1` | `CRTC_DATA` | MC6845/HD6345 CRTC data register |
| `0x0100` / `0x0101` | `PCS2` | `DSY_DIAG_LATCH` (`U600`) | Word: `[15]` = scope probe trigger, `[9:8]` = `0x01` fail / `0x02` running / `0x03` passed, `[7:0]` = inverted POST code. **High byte `0x0101`** also acts as **Diagnostic Timer Mux** (`TMR IN 0`: `0x8B` Trace CAS `CLK/16`, `0x9B` `BSRLOAD` H-active `CLK/16`, `0xAB` Bit1 CAS `CLK/32`, `0xBB` `ACCLK` `CLK/16`, `0xCB` Trace RAS `CLK/16`; `TMR IN 1`: `0x93` CRTC R/W, `0xA3` `B2HE` BP1, `0xB3` `B1LE` BP2, `0xC3` `V0LE` Trace, `0xD3` `Crastersync`, `0xE3` `Cfieldsync`, `0xF3` `Dispen`) and **DRAM Addr Mux Readback select** (`0x83` CRTC `MA`, `0x87` MPU BP2) |
| `0x0192..0x019E` | `PCS3` | `DSY_CMAP_LUT` | 7 × 16-bit Color Map / Palette LUT entries (even addresses), updated on VSync by `E91D:0222`; **zeroed (`cmap_lut[0..6] == 0`) in monochrome 11801 mode** |
| `0x0200` | `PCS4` | `IBCS_CMD_PORT` (`A1=0`) | Raw 16-bit Executive IBCS Command Port (DMA0 RX / DMA1 TX); reading `0x0200` also clears diagnostic DRAM addr mux readback |
| `0x0202` | `PCS4` | `IBCS_WFM_ENC_PORT` (`A1=1`) | **Waveform Data Buffer (`U622`) + Attribute Encoder (`U533D`/`U632`/`U635`)**: reads convert signed 16-bit samples to VRS Trace Plane words (`0x8000 -> 0x1000` idle; `y = (w ^ 0x8000) >> (CTRL1&0x40 ? 8 : 7)`; `0x7FFF -> bit11`, `0x8001 -> bit10`; `CTRL1[2:0] -> [15:13]`, `CTRL1[3] -> bit9`) |
| `0x0280` | `PCS5` | `IBCS_WFM_PORT` / Addr Mux A | Normal: IBCS last-command latch (non-destructive read). When `0x0101` = `0x83`/`0x87`: **DRAM Address Mux Readback A** (CRTC `R12:R13` `MA` or latched MPU BP2 RAS/CAS) |
| `0x0300` | `PCS6` | `IBCS_STATUS_PORT` / Addr Mux B | Normal: IBCS status (`bit 0` = EXP→DSY FIFO non-empty). When `0x0101` = `0x83`/`0x87`: **DRAM Address Mux Readback B** |
| `0xFF00..0xFFFF` | `PCB` | `I186_PCB` | Intel 80186 Interrupt Controller, Timers 0–2, DMA 0–1, Chip-Select Unit |

## 2b. Peripheral Chips in Memory & I/O Space (Known & Unknown)

Cross-referenced against `070-7041-00` (Sec. 4, pp. 4-16..4-19; Sec. 5, p. 5-7) and `Tek_11801_11802_SM11_diagnostics.pdf` (pp. 119–134, 317–378) — see also [re/PERIPHERALS.md](file:///home/yukidama/github/iiboi-fwre/re/PERIPHERALS.md).

### Known Peripheral Chips

| IC / Family | Board & U-Ref | Address Range (CS) | IRQ / DMA Wiring | Firmware & Manual Evidence |
|---|---|---|---|---|
| **Intel `80186` CPU & Integrated PCB** (8 MHz, PIC, Timers 0–2, DMA 0–1, CSU) | A7 `U524` `<39>` (`670-8848-50`) | I/O `0xFF00..0xFFFF` (`RELREG=0x20FF`) | Internal: `INT 8/18/19` (T0–2), `INT 10/11` (DMA0/1), `INT 12` (`INT0`) | Relocated to I/O space at `FFC0:0008`; DMA0/1 service Executive Parallel Interface (`070-7041-00` p. 4-16; `diag` pp. 125–131, 325). |
| **Intel `8256A` MUART** (Multifunction UART + 2× 8-bit GPIO Ports) | A7 `U523` `<39>` | I/O `0x0000..0x001E` (`PCS0`: `0x0000..0x000E, 0x001E` ctrl/UART; `0x0010`=Port 1 `DSY_CTRL1`; `0x0012`=Port 2 `DSY_CTRL2`) | Diagnostic UART + GPIO bit-bang | Previously hypothesized as custom video timing gate array; confirmed **MUART `U523`**. Port 1 (`P10..P17`) drives waveform attributes (`U622`, `U533D`, `U635`, `U632`); Port 2 (`P20..P27`) bit-bangs `DATA OUT` (`U523-31`), `BRITE CLK` (`U523-30`), `COLOR CLK` (`U523-29`), `VRS IN CLK` (`U523-28`), `LOOPBACKEN(L)` (`U523-27`), `VRS GATE` (`U523-26`), `VRS OUT CLK` (`U523-25`), `SCALE(L)` (`U523-33`), `DATA IN` (`U523-34`) (`diag` pp. 333, 336, 338, 371–377). |
| **Motorola `MC6845` / Hitachi `HD6345` CRTC** | A7 `U515` `<40>` (select `U631A`) | I/O `0x0080` (index W / status R), `0x0082` (data R/W) (`PCS1`) | Polled VSync (status bit 5 `0x20`) | Initialized for 704×560 vertical-scan portrait CRT; polled in `wait_vsync` (`E6FC:00F6`) (`070-7041-00` p. 4-17; `diag` pp. 342, 372, 375). |
| **UV-EPROM Pair `U612` & `U602`** (2 × 64 KiB `27512`) | A7 `U612` (`160-5503-02`, even) & `U602` (`160-5502-02`, odd) `<39>` | Mem `0xE0000..0xFFFFF` (`UMCS=0xC038`, 0 WS) | Read-only 16-bit bus | Tags `0xF8`/`0xF9`, Fletcher-16 `0x1539`/`0x1FE6`, verified by Kernel POST (`F149:0000`; `diag` pp. 121–124). |
| **64 KiB Static RAM** (General Purpose SRAM) | A7 `U601`, `U611` `<39>` | Mem `0x00000..0x0FFFF` (`LMCS=0x00F8`, 0 WS) | 16-bit CPU & DMA0/DMA1 target | Verified RAMless at `FFC0:020E..03B5`; holds IVT, stacks, IBCS rings, heap (`diag` pp. 119–120, 321). |
| **Bit Planes 1 & 2 Video DRAM** (+ unused Bit Plane 3) | A7 `U210..U217` (BP1), `U310..U317` (BP2) `<41>` | Mem `0x60000..0x6FFFF` (`MCS2` BP1), `0x50000..0x5FFFF` (`MCS1` BP2), `0x40000..0x4FFFF` (`MCS0` unused 3rd plane) | Dual-ported / time-muxed with Plane 1 & 2 Video Shifters | `070-7041-00` p. 4-17 confirms 196,608 B = 3× 64 KiB bit planes (only 2 used in monochrome 11801), explaining why `MCS0` is unaccessed (`diag` pp. 361–364). |

### Custom ASICs & Remaining Unidentified Peripherals

| Functional Block | Board & U-Ref | Address Range (CS) | Observed Behavior & Manual / Firmware Evidence | Status |
|---|---|---|---|---|
| **VRS Generation & Control Custom Gate Array** (incl. Color Map LUT & Priority Encoder) | A7 `U125` (Custom Gate Array) + `U124`, `U230`, `U231` `<42>` | I/O `0x0192..0x019E` (`PCS3`) + serial via MUART `U523` (`COLOR CLK`, `VRS IN/OUT CLK`, `VRS GATE`) | Combines Bit Planes 1 & 2 Video Shifters with VRS Min/Max Plane DRAM, performs priority encoding, clipping boundary suppression, and Color Map lookup (`070-7041-00` p. 4-17; `diag` pp. 367–376). | Custom Tektronix ASIC (exact `156-`/`165-` P/N not in manuals). |
| **VRS Min & Max Plane DRAM (Trace Plane)** | A7 `U110..U113`, `U120..U123` `<42>` (ctrl `U223C`/`U334D`/`U222B`) | Mem `0x70000..0x7FFFF` (`MCS3`) | 64 KiB holding `(Y_min, Y_max)` pairs, color index, over/underrange, and 9th clipping-boundary structure (`070-7041-00` p. 4-17; `diag` pp. 365–366). | U-refs confirmed; commercial DRAM P/N not listed. |
| **Diagnostic Control / Status / Probe-Trigger Latch** | A7 `U600` `<43>` | I/O `0x0100`/`0x0101` (`PCS2`) | Write-only: `[15]` scope trigger, `[9:8]` status, `[7:0]` inverted POST code; also drives `TMR IN 0`/`TMR IN 1` gates during Timer 0/1 POST (`diag` pp. 127, 129). | U-ref confirmed; discrete TTL latch. |
| **Executive Processor Parallel Interface Port** | A7 `U731`, `U733` (port latches), `U622` (Wfm Data Buf), `U533D`/`U632`/`U635` (Attr Enc), `U623A` (Loopback) `<43>` | I/O `0x0200`, `0x0202` (`PCS4`), `0x0280` (`PCS5`), `0x0300` (`PCS6`) | 16-bit bidirectional command/waveform interface to A16 Compressor / A15 MMU via 80186 DMA0/DMA1 (`diag` pp. 133, 333–338). | U-refs confirmed; discrete TTL latches/buffers. |
| **CRT Intensity Shift Register / DAC & Z-Axis Amp** | A8 `U601` (Intensity reg/DAC), `U600` (Z-Axis amp) `<44>` (`670-8846-03`) | Serial via MUART `U523-31` (`MON DATA`) & `U523-30` (`MON CLK` / `BRITE CLK`) | 8-bit serial intensity DAC driving 50 MHz common-base Z-axis amplifier (4 levels: off/dim/norm/bright) for Panasonic `M22JPT3GH/M-ITC` (`154-0898-00`) CRT (`070-7041-00` pp. 4-18, 5-5; `diag` p. 377). | U-refs confirmed; commercial DAC P/N not listed. |

## 3. Video Hardware, 4-Level Monochrome P31 CRT & VRS Trace Pipeline

The Tektronix 11801 mounts its 9" Panasonic `M22JPT3GH/M-ITC` monochrome **P31 green phosphor** CRT **vertically** (**portrait 560×704 square pixels**, vertical-scan raster rotated 90° relative to standard horizontal monitors) with **Cartesian Y-up bottom-to-top deflection** (`fb_y = 703 - row` per `070-7041-00` p. 4-18) so that each scanline corresponds to a single horizontal time column of an oscilloscope waveform:

- **CRTC Timing** (`FFC0:0069..0110`, 8 MHz 80186): `R0=0x37` (56 chars/line = 224 CPU cycles/scanline), `R1=0x2C` (44 displayed × 16 px = **704 pixels**, 176 active cycles/line), `R4=0x24` (37 rows) × `R9=0x0F` (16 lines/row) + `R5=0x08` (8 adjust) = **600 scanlines/frame (134,400 cycles, ~59.52 Hz)**, `R6=0x23` (35 displayed rows × 16 scanlines = **560 active columns**; VBlank/VSync = scanlines `560..599`).
- **4-Level Z-Axis Monochrome P31 Palette (`A8 U600`)**: On monochrome 11801 hardware, `cmap_lut[0..6]` (`0x0192..0x019E`) are zeroed; pixel index `p1 | (p2 << 1) | (pt << 2)` maps to 4 Z-axis intensity levels scaled by the 8-bit `A8 U601` serial intensity DAC (`DSY_CTRL2` `BRITE CLK`, default `224`):
  - `0` (`BP2=0, BP1=0, PT=0`): **OFF** — dark P31 phosphor background
  - `1` (`BP2=0, BP1=1, PT=0`): **NORM** — `Bit Plane 1` (`0x60000`: normal text, borders, active readouts, text inside DIM boxes, selected box fill)
  - `2` (`BP2=1, BP1=0, PT=0`): **DIM** — `Bit Plane 2` (`0x50000`: graticule dots, unselected menu/banner box fills, secondary labels)
  - `3` (`BP2=1, BP1=1, PT=0`): **BRIGHT** — `BP1 | BP2` (peak-intensity P31 green-white text inside selected NORM highlight boxes, bright markers)
  - `4..7` (`PT=1`): **BRIGHT** — `Trace Plane` (`0x70000`: vivid P31 phosphor green live waveform trace)
- **Bit Planes 1 & 2** (`0x60000`, `0x50000`): Stride = `0x60` (96 bytes = 768 bits) per column × 560 columns = **53,760 bytes (`0x6900` words)** per plane; within each 16-bit LE word, bit 15 is highest Y and bit 0 is lowest Y.
- **Boot Font** (`EAAF:0E40` = `0xEB930`): 10 × 16-bit words (20 bytes) per ASCII glyph, written directly to Bit Plane 1 with column stride `0x60` during RAMless POST.
- **VRS Trace Plane (`0x70000..0x7FFFF`) Live Min/Max Vector Pipeline**:
  - **EXP WCA `0x1F` YT Fast-Path**: EXP sends `SM_OP_YT_WFM_UPDATE` (`0x1F`) on `0x0200` → `ibcs_rx_isr` (`E86D:0073`) invokes `yt_wfm_update` (`E43F:0000`) directly → `ibcs_start_wfm_dma` (`E86D:03CD`) writes `DSY_CTRL1[2:0]` and starts DMA0 from **`0x0202` (`U622` Waveform Data Buffer + `U533D`/`U632`/`U635` Attribute Encoder)** into the target Trace Plane slot.
  - **Slot Layout**: 8 waveform slots (`t = 0..7`) at `slot * 0x1000 + col * 4` (`col = 0..559`), each holding a 4-byte LE `(wmin, wmax)` pair; slot 8 (`0x78000 + col * 4`) holds optional hardware clipping bounds `(clip_min, clip_max)`.
  - **Word Format**: `[8:0]` = 9-bit Y (`0..511`, mapped to `fb_y = 144 + y` in the 512-px graticule), `[9]` = `DSY_CTRL1[3]` attr, `[10]` = `-FS` underrange (`0x8001`), `[11]` = `+FS` overrange (`0x7FFF`), `[12]` = blanking/idle sentinel (`0x1000`, written on clear; `U125` VRS capture suppresses any trace with `[12:9]` non-zero), `[15:13]` = 3-bit color/priority (`0` = blank, `1..7` = active, highest wins).
  - **`U125` VRS Serial Capture/Shift Self-Test Interface**: `DSY_CTRL2` shifts a 12-bit capture config (`VRS IN CLK` bit 3: `[11:8]` bit-reversed mode `7`=VRS / `8`=BP / else composite, `[7:2]`=`y_start>>3`, `[1:0]`=channel `1..3`) and pulses `VRS GATE` (bit 5) to latch a 16-pixel vertical slice at column `512` (Trace `0x0800 + t*0x1000`, Bit Planes `0xC000 + ((144 + y_start)>>3)`), then clocks `VRS OUT CLK` (bit 6) to read the 16-bit signature MSB-first from `DSY_CTRL1` bit 5 (`DATA IN`).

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
