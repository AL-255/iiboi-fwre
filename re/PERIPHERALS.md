# Tektronix 11801 Hardware Peripheral & IC Reference

Consolidated hardware architecture, board assembly part numbers, commercial and Tektronix IC part numbers, board U-designators, bring-up-verified register/bitfield/IRQ behavior, and remaining unidentified silicon across all four processor subsystems of the **Tektronix 11801 Digital Sampling Oscilloscope**.

All findings cross-reference static firmware reverse engineering (`re/{exp,dsy,tbc,acqm}/`) and full-system emulator bring-up (all 101 POST + Extended Diagnostic tests & live SD-xx waveform trace pipeline) against the downloaded Tektronix documentation cataloged in [raw/manuals_manifest.json](file:///home/yukidama/github/iiboi-fwre/raw/manuals_manifest.json):
- **11801 Service Reference Manual (`070-7041-00`)** — Theory of Operation (Sec. 4), Replaceable Parts (Sec. 5)
- **11801 / 11802 / SM-11 Diagnostics Manual (`Tek_11801_11802_SM11_diagnostics.pdf`)** — Kernel & Extended Diagnostic test descriptions with U-designators and schematic sheet numbers (`<N>`)
- **11801B Service Manual (`070-8781-00`)** & **11801C Service Manual (`070-9972-02`)** — Theory of Operation & Replaceable Parts (including `156-xxxx-xx` IC part numbers for shared mainframe assemblies)

---

## 1. Major Circuit Board Assemblies (`070-7041-00` Sec. 5)

| Board | Assembly Name | Tektronix P/N | Role / Subsystem |
|---|---|---|---|
| **A1** | M/F Strobe Driver | `670-9365-01` | Distributes strobe & deskew voltages between A5 TBC and sampling heads |
| **A3** | M/F Power Connect | `670-9640-00` | Mainframe power distribution |
| **A4** | Regulator Board | `670-9655-00` | Linear/switching regulation & sense lines |
| **A5** | Time Base / Controller (TBC) | `670-9362-00` | Intel 80186 (`U440`), trigger/VCO/PDG/LUT, MMU & Acq interfaces |
| **A6** | Calibrator Assembly | `657-0058-00` | Front-panel 250 mV / 100 kHz SRD step generator |
| **A7** | Display Controller (DSY) | `670-8848-50` | Intel 80186 (`U524`), 8256A MUART (`U523`), CRTC (`U515`), VRS Gate Array (`U125`) |
| **A8** | CRT Driver | `670-8846-03` | Sweep, HV flyback (11.5 kV), Z-axis amp (`U600`), serial intensity reg (`U601`) |
| **A9** | Touch Panel Subpanel | `614-0804-00` | IR LED / phototransistor touch matrix |
| **A10** | Front Panel Control | `670-8847-01` | Intel 8279 (`U103`) keyboard/touch/LED controller |
| **A11** | Front Panel Button | `670-9367-00` | Major-menu hard keys & LED light bars |
| **A12** | Rear Panel Subassembly | `614-0811-00` | GPIB (`U410`), RS-232 (`U311`/`U331`), Centronics Printer (`U430`) |
| **A13** | Mother Board | `670-8851-00` | Executive system bus backplane |
| **A14** | Input / Output (I/O) | `670-8854-01` | 8253/8254 PIT (`U822`), ICM7170 RTC (`U614`), SDI ASIC (`U330`), Temp/Tone DAC (`U212`) + 555 |
| **A15** | Memory Management Unit (MMU) | `670-8858-51` | MMU Gate Array (`U210`), 2 banks Waveform DRAM, EXP/TBC/DSY arbitration |
| **A16** | Compressor (WCA) | `670-8859-00` | Hardware min/max waveform compressor & vertical-offset adder |
| **A17** | Main Processor (EXP) | `671-0821-00` | Intel `R80286-10` (`U830`), 80287 (`U500`), 3× 8259A (`U350/360/370`), `SAB82258A-1N` (`U800`), NVRAM |
| **A18** | Memory Board | `671-0824-00` | DRAM Controller (`U410`), 64K×4 DRAM banks, 8× 27512 EPROMs, Address Decode PAL |
| **A19** | Strobe / TDR Buffer | `670-9879-00` | Strobe sense select, deskew, ECL TDR level shift |
| **A20–A23** | Head Interconnect | `670-9366-01` | Sampling head connectors (`J11–J14`) |
| **A24, A27** | Acquisition Analog | `670-9364-00` | Input muxes, PGAs, 8-bit Flash ADCs, Comparators, Diag ADC (`U1410`), 10× DAC ICs |
| **A25, A28** | Acquisition MPU (ACQM) | `670-9363-00` | MC6809 (`U401`), 27512 EPROM (`U611`), Xilinx XC2018 LCA (`U820`), 16 KiB Shared + 8 KiB Scratchpad RAM |
| **A26** | M/F Acquisition Interconnect | `670-9361-00` | Acq power/signal interconnect & ±5 V precision reference |
| **A29** | Memory Expansion | `671-0264-00` | Expansion 27512 EPROMs (`U210–U240`) & battery-backed 32K×8 CMOS RAM |
| **A30** | Trigger Select | `671-0326-00` | AC/DC, ×1/×10, EXT/INT CLK relays & diode-bridge protection |

Notable non-board active components (`070-7041-00` Sec. 5):
- **CRT**: Panasonic `M22JPT3GH/M-ITC` (`154-0898-00`) — 9" monochrome **P31 green phosphor** CRT mounted **vertically** (portrait **560×704** square pixels, Cartesian Y-up bottom-to-top scanline order `fb_y = 703 - row` per `070-7041-00` p. 4-18, 600 scanlines/frame at ~59.52 Hz, 4-level Z-axis intensity)
- **Rotary Encoders (2×)**: Alps `LA22661` (`311-2320-00`, incremental 50 PPR, 50 detent, quadrature)
- **Backup Batteries**: Panasonic `BR-2/3A-E2P` 3.0 V 1200 mAh Lithium (`146-0055-00`: 2× on A29, 1× on A17, 1× on A14); plus 2× battery-backed CMOS SRAM SmartSockets (`119-2746-00`) on A5 TBC (`U500`, `U511`).

---

## 2. Executive Processor (EXP) — Identified & Bring-Up Verified Hardware

See [re/exp/README.md](file:///home/yukidama/github/iiboi-fwre/re/exp/README.md) for full firmware analysis.

### Key Corrections & Bring-Up Verified Facts
1. **`0x0A00..0x0A22` (`INT 0x2E`)**: Confirmed to be the **Siemens `SAB82258A-1N` (Intel 82258 4-Channel Advanced DMA Controller, Tek `156-3821-00`, `U800` on A17)**. `0x0A08` is the R/W General Control Register (GCR) and `0x0A0A` is GMR; Ch0 executes 20-bit Command Block transfers (tested from `3000:0000`) and raises Slave 1 IR6 (`INT 0x2E`). EXP↔DSY IPC goes through the **A15 MMU Gate Array `U210` SAG/SMR (`0x1840..0x1860`)**, not `0x0A08`.
2. **`0x1800..0x1980` & `0x1000..0x1008` (`INT 0x28/29/2A`)**: Confirmed to be the **A15 MMU Gate Array (`U210`)** + **A16 Waveform Compressor / Adder (WCA)** + **A18 Memory Config & MMU Diag Mux (`U832` at `0x1980`)**:
   - **SAG/RAG/SMR (`0x181C`, `0x1840..0x1860`)**: `0x1800..0x181C` hold the 15 RAG channel 1 KiB block pointers in EXP Waveform RAM (`phys = 0x40000 + ((val & 0xFF) << 10)`, with `0x181C` = TBC→EXP IBCS message block, e.g. `0x00FF` → `0x7FC00`, asserting SMR bit 4 + Slave 1 IR1 `INT 0x29`). `0x1840` = SAG Address Counter (AC), `0x1842` = SAG Message Length Register (MLR, word count), `0x1846` = SAG Message Pointer Register (MPR, `phys = 0x40000 + (((MPR << 5) + (word_idx << 1)) & 0x3FFFE)` in `0x40000..0x7FFFF`). `0x1860` = Status/Mode Register (SMR): `0x007F` reset, `0x00E3` mode, `0x001C` W1C status/IRQ (`bit 2` = DTalk → Slave 1 IR2 `INT 0x2A`; `bit 3` = SAG Done → Slave 1 IR0 `INT 0x28`; `bit 4` = RAG Done → Slave 1 IR1 `INT 0x29`), write commands `0x0200` (handshaked SAG Write Display with IBCS backpressure), `0x0400` (SAG Read Display), `0x0800` (SAG Write TBC/Digitizer).
   - **WCA/MMU Isolation & 5-Level Priority Arbitrator**: `0x1000` (A16 `U724`) bit 2 = WCA test/isolation mode (bit 0 = compress, bit 1 = vectored; read high byte = X/Y 2-bit/byte magnitude comparators `0x55` = equal, low byte = ALLNULL/MMund/Null/Undr/Over/State); `0x1002` W = `WCARST`, R = saturating signed 16-bit adder (preserves `0x8000` NULL, clamps `[0x8001, 0x7FFF]`); `0x1004` = compression factor (CF); `0x1006` = vertical offset; `0x1008` = MIN-first mode. `0x1900` (A15 `U530`) bit 0 = external bus enable (`0` = isolated diagnostic mode: SAG stays local, `0x1980` reads alternate ROW `MA[7:0]` / COL `rol8(MA[15:8], 1)` from the 5-level arbitrator `0=Refr, 1=SAG_Wr, 2=RAG, 3=SAG_Rd/CPU, 4=SAG_Step`, and `0x1980` writes strobe diagnostic DTalk `0x1E→0x1A` → `INT 0x2A` and RAG `0x8A→0x9A` → `INT 0x29`).
3. **`0x0000` (`U520`/`U530A`/`U430C`) & Banked NVRAM**: `bits[1:0]` select 4×64 KiB banked NVRAM at `0x20000..0x2FFFF` (normal = Bank 1; Bank 0 `[0..3]` holds battery-backed confidence words `0xDEAD`/`0x2152` checked by `E1811`, matching non-banked NVRAM at `0x3C000..0x3C003` checked by `E1711`), `bits[3:2]` select ROM bank (`0x80000..0xDFFFF`), `bit 5` generates the rising-edge `GPSIG` pulse via `J83-48` → TBC `INT3` (`U760A-5`).
4. **`0x3100..0x3106` (8254 PIT `U822`), `0x3200` (`U720`/`U812B`/`U352B`), `0x8004`/`0x8020`**: PIT runs at 2/6 MHz; R/W `0x3200` clears Ch0 50 Hz IRQ, **bit 5 (`0x20`)** cascades 50 Hz Ch0→Ch1, **bit 6 (`0x40`, `U352B`)** gates wait-state pulses (`0x8004[0]`) onto Ch2 (`DIAGNSIG(L)`), **bit 7 (`0x80`)** gates DRAM refresh RAS (`0x8020[1]`) onto Ch2 (read via 8254 Read-Back `0xD8` in `E1511`, raises `INT 0x39`). `0x8040` reads `0x90 | (0x0000 & 0x0F)`.
5. **`0x3300`/`0x3302` (`U103` 8279, `INT 0x24`) & `0x3400` (`U700B` `IRDIS(L)`)**: The A9 Touch Panel 11×22 IR beam matrix and A11 front-panel keys/LEDs run through Intel 8279: sensor bits `0x20..0x2A` (11 beams, `0x2A - bit = 0..10`) are **Horizontal X** (560 px CRT width), sensor bits `0x0A..0x1F` (22 beams, `0x1F - bit = 0..21`, `slot_e >= 0x12` = menu split) are **Vertical Y** (704 px CRT height, decoded at `F5F3:06D1`/`078E`), and sensor bits `0x30..0x36`, `0x38..0x3B` are 11 active-low front-panel pushbuttons; Display RAM drives front-panel LEDs. `0x3400[0]` = `IRDIS(L)` (`0` disables IR LEDs → sensor `[0..5]=0xFF`; rising edge `0→1` asserts `INT 0x24`).
6. **`0x3800` (Tone DAC) & `0x3900` (Jumpers / SAR Temp ADC)**: `0x3800` drives the `555` + `U212` Tone DAC (`0x0100` enable, ~1.2–2.0 kHz beeper). `0x3900` reads active-low pulled-up jumpers on bits `[6:0]` (`0x7F` = normal; `[1:0]` = POST mode, bit 2 = POST bypass, bit 3 = ExtDiag bypass, `[5:4]` = baud) and Temp Comparator `U120C-8` on bit 7 (`1` when `DAC <= ambient`); writing `0x3900` loads the 8-bit SAR Temp DAC.
7. **Other Verified EXP Peripherals**: `0x2028..0x203C` (`VF4157RC` SDI ASIC, rotary encoders & `INT 0x2C`), `0x3700..0x3722` (`ICM7170` RTC, `INT 0x3E`), `0x4200..0x421E` (`SCN2681` DUART with 3-byte RX FIFO overrun & baud loopback, `INT 0x3C/3D`), `0x6200..0x6206` (`8255A` Centronics PPI with PC4 loopback, `INT 0x26`).

| Subsystem / Role | I/O / Mem Range | Board & U-Designator | Commercial P/N | Tektronix P/N | Status & Verification |
|---|---|---|---|---|---|
| **Main CPU** | 20/24-bit bus | A17 `U830` | Intel `R80286-10` | `156-3812-00` | **Confirmed** (`070-9972-02` Parts) |
| **Numeric Coprocessor** | I/O `0x00F8..0x00FF` | A17 `U500` `<27>` | Intel `80287` | — | **Confirmed** (`diag` pp. 102, 218) |
| **Interrupt Controllers (3×)** | `0x0900/02`, `0x0200/02`, `0x0400/02` | A17 `U350` (Master), `U360` (Slave 1), `U370` (Slave 3) `<28>` | 3× Intel `8259A` | — | **Confirmed** (`diag` pp. 203–205) |
| **Advanced DMA Controller** | `0x0A00..0x0A22` (Slave 1 IR6 / `INT 0x2E`) | A17 `U800` `<28>` | Siemens `SAB82258A-1N` (Intel `82258`) | `156-3821-00` | **Bring-up verified** (`070-9972-02` Parts; Ch0 Command Block + `INT 0x2E`) |
| **Bank Decode / Select & TBC `GPSIG`** | `0x0000` | A17 `U520` (4-bit latch), `U530A` (readback), `U430C` (`GPSIG`) `<27>` | Discrete TTL / PAL | — | **Bring-up verified** (`[1:0]`=4×64K NVRAM, `[3:2]`=ROM bank, `[5]`=`GPSIG`→TBC `INT3`) |
| **MMU Gate Array & Waveform DRAM** | `0x1800..0x187E` (`0x1860` SMR), `0x1900` (Slave 1 IR0/1/2) | A15 `U210` (Gate Array), `U524`/`U530` (Diag latches) `<33>` | Tektronix Custom Gate Array | — | **Custom ASIC / Bring-up verified** (SAG/RAG, backpressure, 5-level arbitrator) |
| **Waveform Compressor / Adder (WCA)** | `0x1000..0x1008` (`0x1002` `WCARST`/Adder) | A16 `U130D`, `U824` (CF), `U724` (Mode), `U624`/`U722` (Offset), `U622` (Status) `<35..37>` | Discrete TTL / MSI | — | **Bring-up verified** (min/max vector compressor, X/Y comparators, saturating adder) |
| **Memory Config & MMU Diag Mux** | `0x1980` | A18 `U832` `<29>` | Discrete buffer | — | **Bring-up verified** (`[8]`=exp RAM; isolated R=ROW/COL `MA`, W=DTalk/RAG strobes) |
| **DRAM Controller** | Mem `0x00000..0x3BFFF` | A18 `U410` `<30>` + Address Decode PAL | Dual-port DRAM controller IC | — | **U-ref confirmed** (`070-7041-00` p. 4-34; `diag` p. 187) |
| **Serial Data Interface (SDI)** | `0x2028..0x203C` (Slave 1 IR4 / `INT 0x2C`) | A14 `U330` `<25>` | VLSI `VF4157RC CC0001` | `156-2622-00` | **Bring-up verified** (`070-7041-00` p. 5-7; rotary encoders & `INT 0x2C`) |
| **Programmable Interval Timer** | `0x3100..0x3106` | A14 `U822` `<25>` | Intel `8253` / `8254` | — | **Bring-up verified** (2/6 MHz, Ch0 50 Hz, Ch1 cascade, Ch2 wait/RAS → `INT 0x39`) |
| **Timer Config Logic & IRQ Reset** | `0x3200` | A14 `U720` (latch), `U812B-13` (Ch0 reset), `U352B` (`DIAGNSIG`) `<25>` | Discrete TTL latch + 3× 2:1 muxes | — | **Bring-up verified** (R/W clr Ch0; `[5]`=Ch0→Ch1, `[6]`=wait→Ch2, `[7]`=RAS→Ch2) |
| **Front Panel / Touch Controller** | `0x3300`/`0x3302` (Master IR4 / `INT 0x24`) | A10 `U103` `<3>` | Intel `8279` | — | **Bring-up verified** (11×22 IR touch X/Y, 11 active-low keys, Display RAM LEDs) |
| **Misc Control / IR Disable Latch** | `0x3400` | A14 `U700B` (`IRDIS(L)` → A10 `U212C-11`) `<26>` | Discrete TTL latch | — | **Bring-up verified** (`[0]`=`IRDIS(L)`: `0`=IR dark, `0→1` raises `INT 0x24`) |
| **Real-Time Clock (RTC)** | `0x3700..0x3722` (Slave 3 IR6 / `INT 0x3E`) | A14 `U614` `<25>` | Intersil `ICM7170` | — | **Bring-up verified** (`070-7041-00` p. 4-26; `INT 0x3E`) |
| **Tone Generator & Temp Sensor DAC** | `0x3800` | A14 `U610` (Latch), `U212` (DAC), `U122` (Comp) + `555` timer `<26>` | `555` Timer + 8-bit current-out DAC | — | **Bring-up verified** (`0x0100` enable, ~1.2–2.0 kHz beeper) |
| **Temp / Diag Straps & SAR DAC** | `0x3900` | A14 `U612` (reads `S710` & `U120C-8`) / `U212` `<26>` | Discrete 8-bit buffer + DAC | — | **Bring-up verified** (R: `[6:0]` active-low jumpers `0x7F` normal, `[7]` Temp Comp; W: SAR DAC) |
| **GPIB IEEE-488 Controller** | `0x4100..0x410E` (Slave 3 IR2 / `INT 0x3A`) | A12 `U410` `<5>` | TI `TMS9914A` | — | **Confirmed** (`diag` pp. 109, 205) |
| **RS-232 DUART (Std & Opt)** | `0x4200..0x421E` (Slave 3 IR4/5 / `INT 0x3C/3D`) | A12 `U311` (Std), `U331` (Opt) `<5>` | Signetics `SCN2681` | — | **Bring-up verified** (3-byte RX FIFO overrun & baud loopback, `INT 0x3C/3D`) |
| **Centronics Printer Controller** | `0x6200..0x6206` (Master IR6 / `INT 0x26`) | A12 `U430` (PPI), `U540`/`U541` (buffers) `<6>` | Intel `8255A` PPI | — | **Bring-up verified** (PC4 loopback + `INT 0x26`) |
| **POST LED / Wait-State / System Latches** | `0x8002`, `0x8004`, `0x8020`, `0x8040` | A17 | Discrete TTL / PAL | — | **Functionally verified** (`0x8002` POST LEDs; `0x8004[0]` wait→PIT Ch2; `0x8020[1]` RAS→PIT Ch2; `0x8040=0x90\|(0x0000&0xF)`); exact U-refs not in manuals |
| **Expansion / Probe Port** | `0xA000` | Unknown | Unknown | — | **Unidentified** (not referenced in manuals) |

---

## 3. Display Subsystem (DSY) — Identified & Bring-Up Verified Hardware

See [re/dsy/README.md](file:///home/yukidama/github/iiboi-fwre/re/dsy/README.md) for full firmware analysis.

### Key Corrections & Bring-Up Verified Facts
1. **`0x0000..0x001E` (`PCS0`, `U523` Intel `8256A` MUART)**: Provides both the diagnostic UART and two 8-bit GPIO ports:
   - **`0x0010` (`DSY_CTRL1`, Port 1)**: `[2:0]` = waveform color/priority attr (`→` Trace Plane `[15:13]`); `[3]` = attr flag (`→` Trace Plane bit 9); **`[5]` (`0x20`, RO `DATA IN`)** = `U125` VRS 16-bit output shift register MSB; **`[6]` (`0x40`, `SCALE(L)`)** = half-scale (`>>8` vs `>>7`) on `0x0202` and `y=256` split in `U125`.
   - **`0x0012` (`DSY_CTRL2`, Port 2)**: `[0]=SDATA` (shared serial out); `[1]=BRITE CLK` (rising edge shifts MSB-first → 8-bit `A8 U601` CRT intensity DAC, default `224`); `[2]=COLOR CLK` (rising edge shifts LSB-first → 24-bit `U125` Color Map config, boot default `0x053977`); `[3]=VRS IN CLK` (shifts 12-bit `U125` capture cfg); **`[4]=LOOPBACKEN(L)`** (active-low: `0` enables local 64-word DMA loopback FIFO `D1622` driving `DRQ0`/`DRQ1` during `F327` self-test, `1` = live EXP IBCS); `[5]=VRS GATE` (rising edge captures 16-pixel vertical slice at col `512` into `U125` out reg); `[6]=VRS OUT CLK` (shifts `U125` out reg → `DSY_CTRL1[5]`); `[7]=UNBLANK`.
2. **`0x0100`/`0x0101` (`PCS2`, `U600` Diagnostic Latch / Timer Mux)**: Word write drives POST LEDs (`[15]` scope trigger, `[9:8]` status, `[7:0]` inverted code). High byte **`0x0101`** also acts as the **Diagnostic Timer Mux** (`TMR IN 0`: `0x8B` Trace CAS `CLK/16`, `0x9B` `BSRLOAD` H-active `CLK/16`, `0xAB` Bit1 CAS `CLK/32`, `0xBB` `ACCLK` `CLK/16`, `0xCB` Trace RAS `CLK/16`; `TMR IN 1`: `0x93` CRTC R/W, `0xA3` `B2HE` BP1, `0xB3` `B1LE` BP2, `0xC3` `V0LE` Trace, `0xD3` `Crastersync`, `0xE3` `Cfieldsync`, `0xF3` `Dispen`) and **DRAM Address Mux Readback select** (`0x83` CRTC `MA`, `0x87` MPU BP2, read back via `0x0280`/`0x0300` and cleared on `0x0200` read).
3. **`0x0202` (`U622` Waveform Data Buffer + `U533D`/`U632`/`U635` Attribute Encoder) & VRS Trace Plane (`0x70000`)**: Live EXP WCA `0x1F` YT packets stream via DMA0 from `0x0202` into the 8 Trace Plane slots (`slot * 0x1000 + col * 4`, `(wmin, wmax)` LE pairs; slot 8 `0x78000` = clip bounds). `0x0202` transforms signed 16-bit samples into Trace Plane words: `0x8000 → 0x1000` idle; `y = (w ^ 0x8000) >> (CTRL1&0x40 ? 8 : 7)` (`[8:0]`, mapped to `fb_y = 144 + y`); `0x7FFF → bit 11` (+FS); `0x8001 → bit 10` (-FS); `CTRL1[2:0] → [15:13]` color/priority; `CTRL1[3] → bit 9`.
4. **Monochrome P31 4-Level Z-Axis CRT (`M22JPT3GH/M-ITC`) & `U125`**: Color Map LUT (`0x0192..0x019E`, `cmap_lut[0..6]`) resides inside **VRS Gate Array `U125`** and is **zeroed in monochrome 11801 mode**. Pixel index `p1 | (p2 << 1) | (pt << 2)` drives 4 Z-axis levels scaled by `A8 U601`: `0`=OFF, `1` (`BP1` `0x60000`)=NORM, `2` (`BP2` `0x50000`)=DIM, `3` (`BP1|BP2`)=BRIGHT, `4..7` (Trace `0x70000`)=BRIGHT. `MCS0` (`0x40000..0x4FFFF`) is the unutilized 3rd Bit Plane (`070-7041-00` p. 4-17).

| Subsystem / Role | I/O / Mem Range | Board & U-Designator | Commercial P/N | Status & Verification |
|---|---|---|---|---|
| **Display CPU** | 20-bit bus, PCB `0xFF00..0xFFFF` | A7 `U524` `<39>` | Intel `80186` (8 MHz) | **Confirmed** (`070-7041-00` p. 4-16; `diag` pp. 125–131) |
| **Multifunction UART & Control Ports** | `0x0000..0x001E` (`PCS0`; `0x0010`=P1, `0x0012`=P2) | A7 `U523` `<39>` | Intel `8256A` MUART | **Bring-up verified** (`U125` VRS serial capture/shift, `A8 U601` DAC, `LOOPBACKEN(L)`) |
| **CRT Controller (CRTC)** | `0x0080`/`0x0082` (`PCS1`) | A7 `U515` `<40>` (select `U631A`) | Motorola `MC6845` / Hitachi `HD6345` | **Bring-up verified** (560×704 portrait, 600 scanlines/frame ~59.52 Hz, `0x0080[5]` VSync) |
| **Diagnostic Control / Timer Mux Latch** | `0x0100`/`0x0101` (`PCS2`) | A7 `U600` `<43>` | Discrete TTL latch | **Bring-up verified** (POST LEDs + `0x0101` `TMR IN 0/1` mux & `0x83`/`0x87` DRAM addr mux) |
| **VRS Generation, Color Map & Priority ASIC** | `0x0192..0x019E` (`PCS3`) & serial via `U523` | A7 `U125` (Custom Gate Array) + `U124`, `U230`, `U231` `<42>` | Tektronix Custom Gate Array | **Custom ASIC / Bring-up verified** (`cmap_lut[0..6]=0` mono, col `512` 16-px capture) |
| **Executive Parallel Interface & Wfm Encoder** | `0x0200`, `0x0202`, `0x0280`, `0x0300` (`PCS4..PCS6`) | A7 `U731`, `U733`, `U622` (Wfm Data Buf), `U533D`/`U632`/`U635` (Attr Enc), `U623A` (Loopback) `<43>` | Discrete TTL latches/buffers | **Bring-up verified** (`0x0202` signed→Trace transform, `0x0280`/`0x0300` addr mux readback, 64-word loopback FIFO `D1622`) |
| **CRT Intensity Register & Z-Axis Amp** | Serial via `U523-31` (`SDATA`) & `U523-30` (`BRITE CLK`) | A8 `U601` (Intensity reg/DAC), `U600` (Z-Axis amp) `<44>` | Serial shift reg + DAC | **Bring-up verified** (8-bit MSB-first intensity DAC default `224`, 4-level P31 Z-axis) |
| **EPROMs & Work SRAM** | `0xE0000..0xFFFFF`, `0x00000..0x0FFFF` | A7 `U612`/`U602` (`160-5503/5502-02`), `U601`/`U611` `<39>` | 2× `27512` EPROM + 64 KiB SRAM | **Confirmed** (`diag` pp. 121–124, 321) |
| **Bit Planes 1–2 & VRS Trace Plane DRAM** | `0x60000` (BP1), `0x50000` (BP2), `0x70000` (VRS Min/Max) | A7 `U210..U217` (BP1), `U310..U317` (BP2), `U110..U113`/`U120..U123` (VRS) `<41>/<42>` | DRAM array | **Bring-up verified** (stride `0x60` × 560 cols; 8 VRS slots × `0x1000` + clip slot 8) |

---

## 4. Time Base Controller (TBC) — Identified & Bring-Up Verified Hardware

See [re/tbc/README.md](file:///home/yukidama/github/iiboi-fwre/re/tbc/README.md) for full firmware analysis.

### Key Bring-Up Verified Facts
1. **Battery-Backed Cal NVRAM (`U500`/`U511`)**: `0x1FFF0..0x1FFF6` hold the 4 confidence words (`0x5555`, `0xAAAA`, `0x1234`, `0xBCDE`) checked on boot.
2. **Executive IPC & Waveform RAG DMA (`0x38000` MCS0/1, `0x3C000` MCS2/3, `0x30010` PCS0)**:
   - **Live IBCS TX & Pacing**: `0x30010` writes `0x000E` (`TX_START`) → DMA1 writes words to `0x38000` forwarding both 16-bit data and the **9-bit word offset** `((addr - 0x38000) >> 1) & 0x01FF` (`tbc_to_exp_addr`) to A15 MMU RAG (paced ~1 word/20 cycles so CPU header precedes `ISR_DMA1`), then one-shot commit `0x000F` → `0x30010` + dummy `0` → `0x38000` disarms commit and asserts EXP `INT 0x29` without pushing `0`.
   - **Live Waveform Transfer to EXP RAG**: When `0x30010` bit 4 = `0` and low nibble `rag_ch < 0x0E` (`0..13`), DMA1 writes target EXP Waveform RAM (`0x40000..0x7FFFF`) via `exp_wca_regs[rag_ch]`. Writes to **`MCS2/3` (`0x3C000..0x3FFFE`)** extract 8-bit ACQM Flash ADC Channel A (high byte if `0x30010[7]=1`) or Channel B (low byte if `0`) and convert unsigned `0x00..0xFF` to signed 16-bit `((b ^ 0x80) << 8) | lo` (`0x00→0x8001`, `0x80→0x0000`, `0xFF→0x7FFF`).
   - **Loopback & `INT3` (`GPSIG`)**: `0x30010[4]=1` selects loopback (`0x30016` R selects latched 13-bit addr + `DRQ0`, `0x30018` R selects latched data + `DRQ0`/`DRQ1`, `0x3001E` R clears `TX_DRQ` bit 11; `0x38000` R clears `RX_DRQ` bit 9; `0x3001A` R clears `INT3` `GPSIG`).
3. **Timers, Slow PDG `U1250` & Cal ADC `U750`**: EXT-mode 80186 Timer 0/1 driven via 8-bit prescalers at `0x30024`/`0x30026`; Slow PDG `U1250` serial/LUT pipeline on `0x30040..0x3004A` & `0x30018`/`1E`/`28`/`2E`; `U841` 8:1 analog mux (`0x3001C[6:4]`) + `U750` 10-bit Cal ADC (`0x3002E` conversion trigger, two-read `0x3002C`).
4. **Mainframe Acq 1–2 & Gated Strobe Sampling (`0x20000`, `0x24000`, `0x30200..0x302FF`)**: **Bank 0** (`0x20000..0x23FFF`, Acq 1 `ACQM` bays M1/M2 = CH 1–4, mailbox `0x2BA2..0x2C47`) and **Bank 1** (`0x24000..0x27FFF`, Acq 2 `ACQM2` bays M3/M4 = CH 5–8) use active-low odd arbiter IRQ status words (`0x30202`, `0x30206`… = `0xFFFF` idle); writing `0x30200`/`0x30204` raises ACQM1/2 IRQ, ACQM `0x6C10` clears bit 0/1 & raises TBC `INT2`, reading `0x30200`/`0x30204` clears the latch. Writing `0x0403` to `0x3001C` arms gated strobe mode (strobes 1..4 on `0x30040` sample `0x8080` into Bank 0/1 word offsets `0x02..0x08`; live EXT Timer 0 acquisition samples Flash ADCs at normalized dot position `T0CNT / T0CMPB`).

| Subsystem / Role | Physical Address(es) | Board & U-Designator | Commercial / Tek P/N | Status & Verification |
|---|---|---|---|---|
| **TBC CPU** | PCB `0x37F00..0x37FFF` | A5 `U440` `<17>` | Intel `80186` | **Bring-up verified** (`E733`: `INTSTS[2:0]`→`REQST[0]`, `DIV`/`IDIV` `INT 0` trap, `0x63` `INT 6`; EXT Timer 0/1) |
| **EPROMs (4× 64 KiB)** | `0xC0000..0xFFFFF` | A5 `U300`/`U310` (Lo), `U400`/`U410` (Hi) `<17>` | `27512` (`160-4394/4385/4384/4386-05`) | **Confirmed** (`diag` pp. 379–386) |
| **128 KiB SRAM & Cal NVRAM** | `0x00000..0x1FFFF` (NVRAM `0x10000..0x1FFFF`) | A5 `U501`/`U510` (Lo), `U500`/`U511` (Hi) `<17>` | CMOS SRAM in 2× Tek `119-2746-00` SmartSockets | **Bring-up verified** (`0x1FFF0..0x1FFF6` confidence `5555/AAAA/1234/BCDE`) |
| **MMU / Executive Parallel & Waveform RAG I/F** | `0x38000..0x3BFFF` (`MCS0/1`), `0x3C000..0x3FFFE` (`MCS2/3`), `0x30010`/`16`/`18`/`1A`/`1E` | A5 `U651`, `U583`/`U680`, `U561`/`U661`, `U851A`, `U480A`/`U491C`, `U760A` (`INT3`) `<19>` | Discrete TTL latches/buffers | **Bring-up verified** (9-bit `tbc_to_exp_addr`, 8→16b ADC→RAG DMA1, one-shot `0x000F` commit, loopback strobes, `0x3001A` `INT3` clr) |
| **Slow Programmable Delay Gen (PDG)** | `PCS0` (`0x3001C`, `0x30040..0x3004A`) | A5 `U1250` `<21>` | Tektronix Custom CMOS IC (48-bit strobe/dot + 24-bit holdoff) | **Custom ASIC / Bring-up verified** (serial/LUT pipeline & gated strobe sampling) |
| **Fast Programmable Delay Gen (PDG)** | `PCS0` (`0x30012..0x30016`) | A5 `U1450` `<23>` | Tektronix Custom TECL IC (3× 6-bit counters) | **Custom ASIC / U-ref confirmed** (`070-7041-00` p. 4-13; `diag` pp. 409, 429) |
| **PDG Control, Serial & Pipeline Regs** | `PCS0` (`0x3001C`, `0x30028`, `0x3002E`, `0x3004A`) | A5 `U1140`/`U1040`, `U930`/`U940`, `U1041`, `U941`, `U1161`, `U1160`, `U1061`/`U1060` `<21>/<23>` | Discrete / custom logic | **Bring-up verified** (`diag` pp. 414–429) |
| **256-Entry Correction LUT RAMs** | `0x30018`, `0x3001E`, `0x30040` | A5 `U1150`/`U1151` (Slope 256×8), `U950`/`U951`/`U1050` (Pos 256×12) `<21>` | Fast SRAM LUTs | **Bring-up verified** (`diag` pp. 422–426) |
| **VCO, Prescalers & Frequency DACs** | `0x30024`, `0x30026`, `0x30036` | A5 `U1330`/`U1430` (VCO), `U1220`, `U1121`, `U1120` `<23>` | Unspecified commercial DAC P/Ns | **Bring-up verified** (`0x30024`/`0x30026` 8-bit prescalers driving EXT Timer 0/1) |
| **Ramp / Trigger / Holdoff DACs & Cal ADC** | `0x3001C[6:4]`, `0x3002C`, `0x3002E`, `0x30010[12]` | A5 `U1480`, `U1280`, `U1380`, `U1570`, `U800`, `U1230`; `U750` (10-bit Diag ADC) + `U841` (8:1 Mux) `<18>/<21>/<22>/<23>` | Unspecified commercial DAC/ADC P/Ns | **Bring-up verified** (`U841` mux `0x3001C[6:4]`, `U750` `0x3002E` trig, two-read `0x3002C`) |
| **Trigger & Mode Control Registers** | `0x30020`, `0x30022` | A5 `U850`/`U751` (Amode `<18>`), `U920`/`U1021` (Tgmode `<23>`) + A30 Trigger Select | Discrete latches + A30 relays | **U-refs confirmed** (`070-7041-00` pp. 4-44..45; `diag` pp. 404, 429) |
| **34-Bank Acq 1–2 / MCU A–D Shared Mem I/F** | `0x30200..0x302FF`, `0x20000..0x2FFFF`, `0x40000..0xBFFFF` | A5 `<20>` (TBC-ACQ Transceivers, Addr Buffers, Gated Strobe Control) | Discrete TTL / PAL arbiters | **Bring-up verified** (Bank 0 `0x20000` Acq 1 & Bank 1 `0x24000` Acq 2 mailboxes, active-low odd IRQ status, gated strobe `0x3001C=0x0403`) |

---

## 5. Acquisition MPU (ACQM) — Identified & Bring-Up Verified Hardware

See [re/acqm/README.md](file:///home/yukidama/github/iiboi-fwre/re/acqm/README.md) for full firmware analysis.

### Key Corrections & Bring-Up Verified Facts
1. **Sampling Head Front-Panel Interface**: `0x6810[7:4]` reads active-low SD-xx `CH 1`/`CH 2` pushbuttons (and head presence); `0x6820[3:0]` drives active-high head channel LEDs; `0x6800..0x6807` bit-bangs Head 1/2 `NMC9306`/`NMC9346` Microwire EEPROMs with exact 10th-clock dummy-zero read timing.
2. **Periodic FIRQ Timer (`U120`)**: Drives MC6809 `FIRQ` (`0xFFF6`) at **~120 Hz** (~16,667 6809 cycles/period at 2 MHz).
3. **Diagnostic ADC, Swapped 14-bit DACs & Variable Gain Feedback**:
   - Complete 28-channel `DIAG_ADC_MUX` (`0x700C`) + `0x7000` 8-bit Diag ADC with `+Ref` (`0x30`, ~`0xB3`) and `-Ref` (`0x38`, ~`0x4D`).
   - 4× 12-bit Head Control Func 3 DACs written at `0x7010..0x7017`.
   - **Corrected 14-bit Latched DAC Mapping** (previously swapped): **Signal Offset DACs** (`U811`/`U810`) are at `0x740D`/`0x7411` (+2 latch trigger `0x740F`/`0x7413`), and **Comparator Ref DACs** (`U711`/`U710`) are at `0x7415`/`0x7419` (+2 latch trigger `0x7417`/`0x741B`).
   - **×1.2 Variable Gain Dual DAC** (`U1201`, `0x7018`/`0x701A`) feeds back through `DIAG_ADC_MUX` `0x90`/`0x91`; 8-bit quad DACs occupy `0x7400..0x741F`.
4. **Acquisition Capture Path**: `0x6C50` resets the Waveform RAM address pointer, `0x6C20` triggers a software strobe, `0x7004` selects Ch A/B input mux (`GND`/`+16mV`/`+2V`/`-2V`/heads) and ×2/×20 attenuator (`[7:6]`: `1`=×2, `0`=×20). Captured 8-bit Flash ADC samples interleave into Shared RAM with **Ch B at `0x0002 + 2i`** and **Ch A at `0x0003 + 2i`**.
5. **Hardware Measurement System (`U820` Xilinx `XC2018` LCA)**: `0x6000[3:0]` reads live raw comparators and N-dot debounce filter outputs (bit 0/1 = Ch A raw/filtered, bit 2/3 = Ch B raw/filtered); `0x6C30` programs 4-bit/ch filter & slope nibbles; `0x6004` loads inverted 4-bit transition target counts (`0x0F - n`) that latch `CHA_DONE`/`CHB_DONE` (`0x6000` bits `0x20`/`0x10`) and assert 6809 `IRQ` when enabled by `0x6830[3]/[4]`; `0x600C`/`0x600E` are 16-bit dot counters cleared by `0x6C70`/`0x6C60`; `0x6008[7:6]` controls A→B / B→A interleave gating.

| Subsystem / Role | Memory Address(es) | Board & U-Designator | Commercial / Tek P/N | Status & Verification |
|---|---|---|---|---|
| **Acquisition CPU** | `0x0000..0xFFFF` | A25/A28 `U401` `<12>` (`U410/500/510`, `U610`) | Motorola `MC6809` (2 MHz) | **Confirmed** (`diag` pp. 153–154) |
| **EPROM (64 KiB, 2×32 KiB)** | `0x8000..0xFFFF` | A25/A28 `U611` `<12>` | `27512` (`160-4288-05`) | **Confirmed** (`diag` p. 153) |
| **Shared RAM (16 KiB) & Scratchpad (8 KiB)** | `0x0000..0x5FFF` | A25/A28 `U620` (`0x0000`), `U720` (`0x0001`), `U710` (`0x4000`) `<12>` | Static RAM | **Bring-up verified** (Ch B at `0x0002+2i`, Ch A at `0x0003+2i`) |
| **Hardware Measurement System LCA** | `0x6000..0x600F`, `0x6830[2]`, `0x6C30` | A25/A28 `U820` `<13>` | **Xilinx `XC2018` LCA FPGA** (2,250 B bitstream) | **Bring-up verified** (`0x6000[3:0]` comp/filter, `0x6004` trans cnt, `0x6008[7:6]` interleave, `0x600C/E` dot ctrs) |
| **Measurement & A/D Strobe Generator** | `0x6008`, `0x6C20`, `0x6C40`, `0x6C50` | A25/A28 `U901` `<13>` | Discrete / PAL strobe generator | **Bring-up verified** (`0x6C50` Wfm ptr reset, `0x6C20` SW strobe) |
| **A/D Status & Interrupt Latches** | `0x6000`, `0x6C00`, `0x6C10`, `0x6C60`, `0x6C70` | A25/A28 `U800`, `U1100B`/`U1111`/`U931C`/`U931D` `<13>`, `U210` `<14>` | Discrete TTL flip-flops/buffers | **Bring-up verified** (`0x6C00` Exec IRQ ack, `0x6C10` TBC `INT2`, `0x6C60`/`0x6C70` Ch B/A dot clr) |
| **FIRQ Timer** | Internal `FIRQ` (`0xFFF6`) | A25/A28 `U120` `<12>` | Discrete / timer IC | **Bring-up verified** (~120 Hz / ~16,667 cycles at 2 MHz; exact commercial P/N not listed) |
| **Front-Panel LEDs, Pushbuttons & Jumpers** | `0x6810` | A25/A28 `U100` `<12>` | Discrete latch/buffer | **Bring-up verified** (`[7:4]` active-low SD-xx `CH 1`/`CH 2` pushbuttons, `[3:0]` jumpers, W=diag LEDs) |
| **Sampling Head EEPROM I/F** | `0x6800..0x6807` | A25/A28 `U301` + `U300B` `<12>` → Head `NMC9306`/`NMC9346` | National `NMC9306` / `NMC9346` | **Bring-up verified** (10th-clock dummy-zero Microwire read timing) |
| **Head LED Control & System Bank Latch** | `0x6820`, `0x6830` | A25/A28 `<12>` | Discrete latch / PAL | **Functionally verified** (`0x6820[3:0]` active-high head CH LEDs; `0x6830[7]` ROM bank, `[4:3]` Ch B/A IRQ en, `[2]` FPGA PROG); exact U-refs not in manuals |
| **Diagnostic ADC & 28-Ch Input Muxes** | `0x7000`, `0x700C`, `0x7010..0x7017` | A24/A27 `U1410` (8-bit ADC), `U1400`, `U1300`, `U1401`, `U1411`/`U1120`/`U1220`/`U1230`/`U1330` `<11>` | Unspecified commercial 8-bit ADC & analog muxes | **Bring-up verified** (28-ch mux, `+Ref` `0x30`~`0xB3`, `-Ref` `0x38`~`0x4D`, 4× 12-bit Func 3 DACs `0x7010..0x7017`) |
| **Analog Front-End, PGAs, Flash ADCs & Comparators** | `0x7004`, `0x7008` | A24/A27 `U301`/`U100`, `U1501`, `U430`/`U230`, `U400`/`U200`, Flash ADCs `<9>`, `U1500` `<11>` | Custom analog / 8-bit Flash ADCs | **Bring-up verified** (`0x7004` mux `GND/+16mV/+2V/-2V`/heads + `[7:6]` ×2/×20 atten) |
| **Variable Gain Dual DAC** | `0x7018`, `0x701A` | A24/A27 `U1201` (Parts A & B) `<10>` | Unspecified commercial dual DAC | **Bring-up verified** (×1.2 gain feedback via `DIAG_ADC_MUX` `0x90`/`0x91`) |
| **Signal Offset & Comparator Ref 14-bit DACs** | `0x740D..0x7413` (Offset), `0x7415..0x741B` (Comp Ref) | A24/A27 `U811`/`U810` (Signal Offset A/B), `U711`/`U710` (Comp Ref A/B) `<10>` | Unspecified commercial 14-bit DACs | **Bring-up verified** (swapped mapping fixed: Offset `0x740D/11` +2 trig, Comp Ref `0x7415/19` +2 trig) |
| **Oscor, TDR Delay & Head Control Quad DACs** | `0x7400..0x741F` | A24/A27 `U1200` (Oscor/TDR Delay), `U1101` (Blow By), `U1100` (Loop Gain), `U900` (Head Offset), `U1000` (TDR Level) `<10>` | Unspecified commercial 8-bit quad DACs | **Bring-up verified** (`diag` pp. 509, 549–557) |

---

## 6. Remaining Silicon Part-Number Unknowns

All functional register, bitfield, IRQ, and inter-CPU behaviors exercised by the 11801 POST, Extended Diagnostics (101/101 tests), and live SD-xx waveform acquisition/display pipeline are now documented in Sections 2–5 above. Because Tektronix 11801 service manuals (`070-7041-00`, `070-8781-00`, `070-9972-02`) are **module-replacement level** (no board-level schematics or component-level BOMs), only the following physical IC part numbers and one unreferenced port remain unidentified pending a component-level schematic set or board photo audit:
1. **Tektronix Custom ASICs (156-/165- P/Ns)**: A15 MMU Gate Array (`U210`), A7 VRS Generation & Control Custom Gate Array (`U125`), A5 TBC Slow 48-bit CMOS PDG (`U1250`), A5 TBC Fast 3×6-bit TECL PDG (`U1450`).
2. **Commercial DAC/ADC P/Ns**: A14 Temp/Tone DAC (`U212`), A8 CRT Intensity DAC (`U601`), A5 TBC DACs (`U800`, `U1120`, `U1121`, `U1220`, `U1230`, `U1280`, `U1380`, `U1480`) & 10-bit Diag ADC (`U750`), A24/A27 Acquisition Analog DACs (`U710/711`, `U810/811`, `U900`, `U1000`, `U1100/1101`, `U1200/1201`), 8-bit Diag ADC (`U1410`), and 8-bit Flash A/D Converters.
3. **Unreferenced U-Designators & Probe Port**: Exact board U-designators for EXP `0x8002..0x8040` (A17 latches) and ACQM `0x6820`/`0x6830` (A25/A28 latches), commercial P/N of ACQM `U120` (~120 Hz FIRQ timer), and EXP `0xA000` (unreferenced probe port).
