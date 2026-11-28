# Tektronix 11801 Hardware Peripheral & IC Reference

Consolidated hardware architecture, board assembly part numbers, commercial and Tektronix IC part numbers, board U-designators, and remaining unidentified silicon across all four processor subsystems of the **Tektronix 11801 Digital Sampling Oscilloscope**.

All findings cross-reference static firmware reverse engineering (`re/{exp,dsy,tbc,acqm}/`) against the downloaded Tektronix documentation cataloged in [raw/manuals_manifest.json](file:///home/yukidama/github/iiboi-fwre/raw/manuals_manifest.json):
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
- **CRT**: Panasonic `M22JPT3GH/M-ITC` (`154-0898-00`) — 9" monochrome CRT mounted **vertically** (portrait **560×704** square pixels, Cartesian Y-up bottom-to-top scanline order `fb_y = 703 - row` per `070-7041-00` p. 4-18)
- **Rotary Encoders (2×)**: Alps `LA22661` (`311-2320-00`, incremental 50 PPR, 50 detent, quadrature)
- **Backup Batteries**: Panasonic `BR-2/3A-E2P` 3.0 V 1200 mAh Lithium (`146-0055-00`: 2× on A29, 1× on A17, 1× on A14); plus 2× battery-backed CMOS SRAM SmartSockets (`119-2746-00`) on A5 TBC (`U500`, `U511`).

---

## 2. Executive Processor (EXP) — Identified & Unknown ICs

See [re/exp/README.md](file:///home/yukidama/github/iiboi-fwre/re/exp/README.md) for full firmware analysis.

### Key Corrections & Self-Test Verified Facts
1. **`0x0A00..0x0A22` (`INT 0x2E`)**: Previously hypothesized as a custom "IBCS bridge"; confirmed to be the **Siemens `SAB82258A-1N` (Intel 82258 4-Channel Advanced DMA Controller, Tek `156-3821-00`, `U800` on A17)**. `0x0A08` is the R/W General Control Register (GCR), **not** a DSY FIFO data port — EXP↔DSY IPC goes through the **A15 MMU Gate Array `U210` SAG/SMR (`0x1840..0x1860`)**.
2. **`0x181C`, `0x1840..0x1860`, `0x1000`, `0x1900` (`INT 0x28/29/2A`)**: Confirmed to be the **A15 MMU Gate Array (`U210`)** + **A16 Waveform Compressor / Adder (WCA)** + **A18 Memory Config Readback (`U832` at `0x1980`)**:
   - **SAG/RAG/SMR (`0x181C`, `0x1840..0x1860`)**: `0x181C` (`IO_WCA_CMD_REG`) holds the 1 KiB block index in EXP Waveform RAM (`phys = 0x40000 + ((val & 0xFF) << 10)`, e.g. `0x00FF` → `0x7FC00`) where incoming TBC→EXP RAG messages are written before asserting SMR bit 4 + Slave1 IR1 (`INT 0x29`). `0x1840` = SAG Address Counter (AC), `0x1842` = SAG Message Length Register (MLR, word count), `0x1846` = SAG Message Pointer Register (MPR, `phys = 0x40000 + (((MPR << 5) + (word_idx << 1)) & 0x3FFFE)` in EXP Waveform RAM `0x40000..0x7FFFF`). `0x1860` = Status/Mode Register (SMR): bits `0x00E3` mode, bits `0x001C` W1C status/IRQ (`bit 2` = DTalk → Slave1 IR2 `INT 0x2A`; `bit 3` = SAG Done → Slave1 IR0 `INT 0x28`; `bit 4` = RAG Done → Slave1 IR1 `INT 0x29`), write commands `0x0200` (SAG Write Display), `0x0400` (SAG Read Display), `0x0800` (SAG Write TBC/Digitizer).
   - **WCA/MMU Diagnostic Isolation Gates**: `0x1000` (A16 `U724`) bit 2 = WCA test/isolation mode (when 1, SAG transfers stay local and are isolated from DSY); `0x1900` (A15 `U530`) bit 0 = external bus enable (when 0, isolated diagnostic mode — SAG transfers do not forward to DSY).
3. **`0x3200` (`U352B`) & 8254 PIT Ch2 (`0x3104`)**: Bit 6 (`0x40`, `U352B`) of `0x3200` gates DRAM refresh RAS (`DIAGNSIG(L)`) onto Intel 8254 PIT Channel 2 (`0x3104`), read via 8254 Read-Back command `0xD8` (`E1511`).
4. **`0x3700..0x3722` (`INT 0x3E`) & `0x3300`/`0x3302` (`INT 0x24`)**: `0x3700..0x3722` is the **Intersil `ICM7170` Real-Time Clock (`U614` on A14 I/O)**. The **A9 Touch Panel** 11×22 IR beam matrix interfaces through the **Intel 8279 (`U103` on A10)** at `0x3300`/`0x3302` (`INT 0x24`, Master IR4): sensor bits `0x20..0x2A` (11 beams, `0x2A - bit = 0..10`) are **Horizontal X** (560 px CRT width), and sensor bits `0x0A..0x1F` (22 beams, `0x1F - bit = 0..21`, `slot_e >= 0x12` = menu split) are **Vertical Y** (704 px CRT height, decoded at `F5F3:06D1`/`078E`).

| Subsystem / Role | I/O / Mem Range | Board & U-Designator | Commercial P/N | Tektronix P/N | Status & Manual Citation |
|---|---|---|---|---|---|
| **Main CPU** | 20/24-bit bus | A17 `U830` | Intel `R80286-10` | `156-3812-00` | **Confirmed** (`070-9972-02` Parts) |
| **Numeric Coprocessor** | I/O `0x00F8..0x00FF` | A17 `U500` `<27>` | Intel `80287` | — | **Confirmed** (`diag` pp. 102, 218) |
| **Interrupt Controllers (3×)** | `0x0900/02`, `0x0200/02`, `0x0400/02` | A17 `U350` (Master), `U360` (Slave 1), `U370` (Slave 3) `<28>` | 3× Intel `8259A` | — | **Confirmed** (`diag` pp. 203–205) |
| **Advanced DMA Controller** | `0x0A00..0x0A22` (Slave 1 IR6 / `INT 0x2E`) | A17 `U800` `<28>` | Siemens `SAB82258A-1N` (Intel `82258`) | `156-3821-00` | **Confirmed** (`070-9972-02` Parts; `diag` pp. 103, 116, 204) |
| **Bank Decode / Select & TBC `GPSIG`** | `0x0000` | A17 `U520` (4-bit latch), `U530A` (readback), `U430C` (`GPSIG`) `<27>` | Discrete TTL / PAL | — | **U-ref confirmed** (`diag` pp. 90, 313) |
| **MMU Gate Array & Waveform DRAM** | `0x1860` (SMR), `0x1800..0x187E`, `0x1900` (Slave 1 IR0/1/2) | A15 `U210` (Gate Array), `U524`/`U530` (Diag latches) `<33>` | Tektronix Custom Gate Array | — | **Custom ASIC / U-ref confirmed** (`070-7041-00` pp. 4-26..28; `diag` pp. 113–115, 263) |
| **Waveform Compressor / Adder (WCA)** | `0x1000..0x1008` (`0x1002` `WCARST`), `0x1840..0x1846` | A16 `U130D` (Reset), `U824` (CF Counter), `U724` (Mode Latch), `U624`/`U722` (Adder Offset), `U622` (Status) `<35..37>` | Discrete TTL / MSI | — | **U-refs confirmed** (`070-7041-00` pp. 4-28..30; `diag` pp. 278, 292, 300) |
| **Memory Config Readback** | `0x1980` | A18 `U832` `<29>` | Discrete buffer | — | **U-ref confirmed** (`diag` p. 90) |
| **DRAM Controller** | Mem `0x00000..0x3BFFF` | A18 `U410` `<30>` + Address Decode PAL | Dual-port DRAM controller IC | — | **U-ref confirmed** (`070-7041-00` p. 4-34; `diag` p. 187) |
| **Serial Data Interface (SDI)** | `0x2028..0x203C` (Slave 1 IR4) | A14 `U330` `<25>` | VLSI `VF4157RC CC0001` | `156-2622-00` | **Confirmed** (`070-7041-00` p. 5-7; `070-9972-02` Parts; `diag` pp. 106–107, 314) |
| **Programmable Interval Timer** | `0x3100..0x3106` | A14 `U822` `<25>` | Intel `8253` / `8254` | — | **Confirmed** (`diag` pp. 99–101) |
| **Timer Config Logic & IRQ Reset** | `0x3200` | A14 `U720` (latch), `U812B-13` (Ch0 reset) `<25>` | Discrete TTL latch + 3× 2:1 muxes | — | **U-refs confirmed** (`070-7041-00` p. 4-26; `diag` pp. 99–101) |
| **Front Panel / Touch Controller** | `0x3300`/`0x3302` (Master IR4 / `INT 0x24`) | A10 `U103` `<3>` | Intel `8279` | — | **Confirmed** (`070-7041-00` p. 4-20; `diag` pp. 105, 203) |
| **Misc Control / IR Disable Latch** | `0x3400` | A14 `U700B` (`IRDIS(L)` → A10 `U212C-11`) `<26>` | Discrete TTL latch | — | **U-ref confirmed** (`diag` pp. 105–106, 225) |
| **Real-Time Clock (RTC)** | `0x3700..0x3722` (Slave 3 IR6 / `INT 0x3E`) | A14 `U614` `<25>` | Intersil `ICM7170` | — | **Confirmed** (`070-7041-00` p. 4-26; `diag` pp. 108, 205, 243–245) |
| **Tone Generator & Temp Sensor DAC** | `0x3800` | A14 `U610` (DAC Latch), `U212` (Temp/Tone DAC), `U122` (Temp Comp) + `555` timer `<26>` | `555` Timer + 8-bit current-out DAC | — | **U-refs & 555 confirmed** (`070-7041-00` p. 4-26; `diag` pp. 242, 246) |
| **Temp / Diag Straps Readback** | `0x3900` | A14 `U612` (reads `S710` & `U120C-8`) `<26>` | Discrete 8-bit buffer | — | **U-ref confirmed** (`diag` pp. 117, 242) |
| **GPIB IEEE-488 Controller** | `0x4100..0x410E` (Slave 3 IR2 / `INT 0x3A`) | A12 `U410` `<5>` | TI `TMS9914A` | — | **Confirmed** (`diag` pp. 109, 205) |
| **RS-232 DUART (Std & Opt)** | `0x4200..0x421E` (Slave 3 IR4/5 / `INT 0x3C/3D`) | A12 `U311` (Std), `U331` (Opt) `<5>` | Signetics `SCN2681` | — | **Confirmed** (`diag` pp. 111, 205) |
| **Centronics Printer Controller** | `0x6200..0x6206` (Master IR6 / `INT 0x26`) | A12 `U430` (PPI), `U540`/`U541` (buffers) `<6>` | Intel `8255A` PPI | — | **Confirmed** (`diag` pp. 110, 203, 247) |
| **POST LED / Wait-State / System Latches** | `0x8002`, `0x8004`, `0x8020`, `0x8040` | A17 | Discrete TTL / PAL | — | **Unidentified exact IC** (board-level status/wait-state latches; `diag` pp. 14–15) |
| **Expansion / Probe Port** | `0xA000` | Unknown | Unknown | — | **Unidentified** (not referenced in manuals) |

---

## 3. Display Subsystem (DSY) — Identified & Unknown ICs

See [re/dsy/README.md](file:///home/yukidama/github/iiboi-fwre/re/dsy/README.md) for full firmware analysis.

### Key Corrections & Self-Test Verified Facts
1. **`0x0000..0x001E` (`PCS0`)**: Previously thought to be a custom "Video Timing Gate Array" + `DSY_CTRL1/2`; confirmed to be an **Intel `8256A` MUART (`U523` on A7 `<39>`)** providing both the diagnostic UART and two 8-bit GPIO ports (`P10..P17` at `0x0010` for waveform attributes; `P20..P27` at `0x0012` for serial bit-banging VRS Gate Array `U125` and CRT Intensity Register `U601`, with **bit 4 `0x10` = `LOOPBACKEN(L)`** active-low local TX→RX loopback during `F327` self-test when `(val & 0x0010) == 0`).
2. **Color Map LUT / Priority / Video Shifter Overlay**: Resides inside **VRS Generation & Control Custom Gate Array `U125`** (A7 `<42>`), not a separate commercial RAMDAC!
3. **`MCS0` (`0x40000..0x4FFFF`)**: Confirmed by `070-7041-00` p. 4-17 to be the **3rd 64 KiB Bit Plane** (unutilized in the 2-plane monochrome 11801).
4. **CRT Orientation & Scanline Order**: The 9" Panasonic `M22JPT3GH` CRT is mounted **vertically** (portrait **560×704** square pixels) with Cartesian Y-up bottom-to-top scanline order (`fb_y = 703 - row` per `070-7041-00` p. 4-18).

| Subsystem / Role | I/O / Mem Range | Board & U-Designator | Commercial P/N | Status & Manual Citation |
|---|---|---|---|---|
| **Display CPU** | 20-bit bus, PCB `0xFF00..0xFFFF` | A7 `U524` `<39>` | Intel `80186` (8 MHz) | **Confirmed** (`070-7041-00` p. 4-16; `diag` pp. 125–131) |
| **Multifunction UART & Control Ports** | `0x0000..0x001E` (`PCS0`; `0x0010`=Port 1, `0x0012`=Port 2) | A7 `U523` `<39>` | Intel `8256A` MUART | **Confirmed** (`diag` pp. 333, 336, 338, 371–377) |
| **CRT Controller (CRTC)** | `0x0080`/`0x0082` (`PCS1`) | A7 `U515` `<40>` (select `U631A`) | Motorola `MC6845` / Hitachi `HD6345` | **Confirmed** (`070-7041-00` p. 4-17; `diag` pp. 342, 372, 375) |
| **Diagnostic Control / Status Latch** | `0x0100`/`0x0101` (`PCS2`) | A7 `U600` `<43>` | Discrete TTL latch | **U-ref confirmed** (`diag` pp. 127, 129) |
| **VRS Generation, Color Map & Priority ASIC** | `0x0192..0x019E` (`PCS3`) & serial via `U523` | A7 `U125` (Custom Gate Array) + `U124`, `U230`, `U231` `<42>` | Tektronix Custom Gate Array | **Custom ASIC / U-ref confirmed** (`070-7041-00` p. 4-17; `diag` pp. 367–376) |
| **Executive Parallel Interface Port** | `0x0200..0x0300` (`PCS4..PCS6`) | A7 `U731`, `U733` (port latches), `U622` (Wfm Data Buf), `U533D`/`U632`/`U635` (Attr Enc), `U623A` (Loopback) `<43>` | Discrete TTL latches/buffers | **U-refs confirmed** (`diag` pp. 133, 333–338) |
| **CRT Intensity Register & Z-Axis Amp** | Serial via `U523-31` (`DATA OUT`) & `U523-30` (`BRITE CLK`) | A8 `U601` (Intensity reg/DAC), `U600` (Z-Axis amp) `<44>` | Serial shift reg + DAC | **U-refs confirmed** (`070-7041-00` p. 4-18; `diag` p. 377) |
| **EPROMs & Work SRAM** | `0xE0000..0xFFFFF`, `0x00000..0x0FFFF` | A7 `U612`/`U602` (27512: `160-5503/5502-02`), `U601`/`U611` (SRAM) `<39>` | 2× `27512` EPROM + 64 KiB SRAM | **Confirmed** (`diag` pp. 121–124, 321) |
| **Bit Planes 1–2 & VRS Trace Plane DRAM** | `0x60000` (BP1), `0x50000` (BP2), `0x70000` (VRS Min/Max) | A7 `U210..U217` (BP1 `<41>`), `U310..U317` (BP2 `<41>`), `U110..U113`/`U120..U123` (VRS `<42>`) | DRAM array (exact commercial P/N not listed) | **U-refs confirmed** (`070-7041-00` p. 4-17; `diag` pp. 361–366) |

---

## 4. Time Base Controller (TBC) — Identified & Unknown ICs

See [re/tbc/README.md](file:///home/yukidama/github/iiboi-fwre/re/tbc/README.md) for full firmware analysis.

| Subsystem / Role | Physical Address(es) | Board & U-Designator | Commercial / Tek P/N | Status & Manual Citation |
|---|---|---|---|---|
| **TBC CPU** | PCB `0x37F00..0x37FFF` | A5 `U440` `<17>` | Intel `80186` | **Confirmed** (`diag` pp. 135, 140); POST #3 `E733` verifies `INTSTS` (`0x30`) bits `[2:0]` != 0 drives `REQST` (`0x2E`) bit 0 (`TMR`), `DIV`/`IDIV` `INT 0` pushes next-instruction `IP` (trap), and opcode `0x63` raises `INT 6` (`#UD`) |
| **EPROMs (4× 64 KiB)** | `0xC0000..0xFFFFF` | A5 `U300`/`U310` (Lo), `U400`/`U410` (Hi) `<17>` | `27512` (`160-4394/4385/4384/4386-05`) | **Confirmed** (`diag` pp. 379–386) |
| **128 KiB SRAM & Cal NVRAM** | `0x00000..0x1FFFF` (NVRAM `0x10000..0x1FFFF`) | A5 `U501`/`U510` (Lo), `U500`/`U511` (Hi, battery-backed) `<17>` | CMOS SRAM in 2× Tek `119-2746-00` battery SmartSockets | **Confirmed** (`070-7041-00` p. 5-7; `diag` pp. 388, 391) |
| **MMU / Executive Parallel Interface** | `0x38000..0x3BFFF`, `0x30010`, `0x30016`/`18`/`1A`/`1E` | A5 `U651` (Mode Reg), `U583`/`U680` (Data Port Latches), `U561`/`U661` (Transceivers), `U851A` (Status), `U480A`/`U491C` (DMA FF), `U760A` (`INT3`) `<19>` | Discrete TTL latches/buffers | **Self-test verified** (`diag` pp. 143–147, 313): `0x30010` bit 4=loopback, bits 5..6=loopback reset strobes, bit 9=`RX_DRQ` (clr on `0x38000` R), bit 10=`EXEC_TX_READY`, bit 11=`TX_DRQ` (clr on `0x3001E` R); live TX `0x000E`→words→`0x000F`+dummy `0` to `0x38000`; loopback `0x30016` R selects latched 13-bit addr+`DRQ0`, `0x30018` R selects latched data+`DRQ0`/`DRQ1`, `0x3001A` R clears `INT3` (`GPSIG`) |
| **Slow Programmable Delay Gen (PDG)** | `PCS0` (`0x3001C`, `0x30040`, `0x3004A`) | A5 `U1250` `<21>` | Tektronix Custom CMOS IC (48-bit strobe/dot delay + 24-bit holdoff) | **Custom ASIC / U-ref confirmed** (`070-7041-00` p. 4-13; `diag` pp. 416, 429) |
| **Fast Programmable Delay Gen (PDG)** | `PCS0` (`0x30012..0x30016`) | A5 `U1450` `<23>` | Tektronix Custom TECL IC (3× 6-bit high-speed counters) | **Custom ASIC / U-ref confirmed** (`070-7041-00` p. 4-13; `diag` pp. 409, 429) |
| **PDG Control, Serial & Pipeline Regs** | `PCS0` (`0x3001C`, `0x30028`, `0x3002E`, `0x3004A`) | A5 `U1140`/`U1040` (PDG Ctrl), `U930`/`U940` (P→S), `U1041` (Serial Rd), `U941` (Holdoff), `U1161` (FINE), `U1160` (SLOPE), `U1061`/`U1060` (POS) `<21>/<23>` | Discrete / custom logic | **U-refs confirmed** (`diag` pp. 414–429) |
| **256-Entry Correction LUT RAMs** | `0x30018`, `0x3001E`, `0x30040` | A5 `U1150`/`U1151` (Slope LUT, 256×8), `U950`/`U951`/`U1050` (Position LUT, 256×12) `<21>` | Fast SRAM LUTs (exact P/N not listed) | **U-refs confirmed** (`diag` pp. 422–426) |
| **VCO & Frequency Control DACs** | `0x30024`, `0x30026`, `0x30036` | A5 `U1330`/`U1430` (VCO), `U1220` (Dual 8-bit Coarse/TComp DAC), `U1121` (12-bit Fine DAC), `U1120` (12-bit Delay Adj DAC) `<23>` | Unspecified commercial DAC P/Ns | **U-refs confirmed** (`diag` pp. 408–409, 451) |
| **Ramp / Trigger / Holdoff DACs & Cal ADC** | `0x3002C`, `0x30010[12]` | A5 `U1480` (12-bit Pos DAC), `U1280` (8-bit Slope DAC), `U1380` (8-bit Fine Interp MDAC) `<21>`; `U1570` (Main Delay Adj `<23>`); `U800` (Trig Level DAC), `U1230` (Var Holdoff DAC) `<22>`; `U750` (10-bit Diag ADC) + `U841` (Mux) `<18>` | Unspecified commercial DAC/ADC P/Ns | **U-refs confirmed** (`diag` pp. 408–409, 426–451) |
| **Trigger & Mode Control Registers** | `0x30020`, `0x30022` | A5 `U850`/`U751` (Amode `<18>`), `U920`/`U1021` (Tgmode `<23>`) + A30 Trigger Select (`671-0326-00`) | Discrete latches + A30 relays/diodes | **U-refs confirmed** (`070-7041-00` pp. 4-44..45; `diag` pp. 404, 429) |
| **34-Bank MCU A–D Shared Mem I/F** | `0x30200..0x302BC`, `0x20000..0x2FFFF`, `0x40000..0xBFFFF` | A5 `<20>` (TBC-ACQ Data Transceivers, Addr Buffers, Gated Strobe Control) | Discrete TTL / PAL arbiters | **Self-test verified** (`diag` pp. 472–490): Bank 0 (`0x20000..0x23FFF`, 16 KiB) IS Main Acq (ACQM) dual-port RAM (mailbox `0x2BA2..0x2C47`); odd arbiter words (`0x30202`, `0x30206`…) are active-low MCU→TBC IRQ status (`0xFFFF`=idle); W `0x30200` raises ACQM IRQ, ACQM `0x6C10` clears `0x30202` bit 0 & raises TBC `INT2`, R `0x30200` clears latch |

---

## 5. Acquisition MPU (ACQM) — Identified & Unknown ICs

See [re/acqm/README.md](file:///home/yukidama/github/iiboi-fwre/re/acqm/README.md) for full firmware analysis.

| Subsystem / Role | Memory Address(es) | Board & U-Designator | Commercial / Tek P/N | Status & Manual Citation |
|---|---|---|---|---|
| **Acquisition CPU** | `0x0000..0xFFFF` | A25/A28 `U401` `<12>` (Bus buffers `U410/U500/U510`, Addr Dec `U610`) | Motorola `MC6809` | **Confirmed** (`diag` pp. 153–154) |
| **EPROM (64 KiB, 2×32 KiB)** | `0x8000..0xFFFF` | A25/A28 `U611` `<12>` | `27512` (`160-4288-05`) | **Confirmed** (`diag` p. 153) |
| **Shared RAM (16 KiB) & Scratchpad (8 KiB)** | `0x0000..0x5FFF` | A25/A28 `U620` (`0x0000`), `U720` (`0x0001`), `U710` (`0x4000`) `<12>` | Static RAM (exact P/N not listed) | **U-refs confirmed** (`diag` p. 496) |
| **Hardware Measurement System LCA** | `0x6000..0x600F`, `0x6830[2]`, `0x6C30` | A25/A28 `U820` `<13>` | **Xilinx `XC2018` LCA FPGA** (2,250 B bitstream in ROM) | **Confirmed** (`diag` pp. 504, 527, 536) |
| **Measurement & A/D Strobe Generator** | `0x6008`, `0x6C40`, `0x6C50` | A25/A28 `U901` `<13>` | Discrete / PAL strobe generator | **U-ref confirmed** (`diag` pp. 500, 504, 527, 545) |
| **A/D Status & Interrupt Latches** | `0x6000`, `0x6C00`, `0x6C10`, `0x6C60`, `0x6C70` | A25/A28 `U800` (A/D Status), `U1100B`/`U1111`/`U931C`/`U931D` (IRQ latches `<13>`), `U210` (TBC IRQ Latch `<14>`) | Discrete TTL flip-flops/buffers | **U-refs confirmed** (`diag` pp. 156, 490, 505, 531, 546) |
| **FIRQ Timer** | Internal `FIRQ` (`0xFFF6`) | A25/A28 `U120` `<12>` | Discrete / timer IC (exact P/N not listed) | **U-ref confirmed** (`diag` p. 499) |
| **Front-Panel LEDs & Jumpers** | `0x6810` | A25/A28 `U100` `<12>` | Discrete latch/buffer | **U-ref confirmed** (`diag` pp. 489, 500) |
| **Sampling Head EEPROM I/F** | `0x6800..0x6807` | A25/A28 `U301` + `U300B` `<12>` → Head `NMC9306`/`NMC9346` | National `NMC9306` / `NMC9346` | **Confirmed** (`diag` p. 559) |
| **System Control & Bank Latch** | `0x6820`, `0x6830` | A25/A28 `<12>` | Discrete latch / PAL (exact U-ref not listed) | **Unidentified exact U-ref** |
| **Diagnostic ADC & Input Muxes** | `0x7000`, `0x700C`, `0x7010` | A24/A27 `U1410` (8-bit Diag ADC), `U1400` (Buffer), `U1300` (Status), `U1401` (Mux Latch), `U1411`/`U1120`/`U1220`/`U1230`/`U1330` (Diag Muxes) `<11>` | Unspecified commercial 8-bit ADC & analog muxes | **U-refs confirmed** (`diag` pp. 500–509, 549–557) |
| **Analog Front-End, PGAs, Flash ADCs & Comparators** | `0x7004`, `0x7008` | A24/A27 `U301`/`U100` (Input Mux A/B), `U1501` (Chan Mux Latch), `U430`/`U230` (PGA A/B), `U400`/`U200` (Meas Comp A/B), Chan A/D A/B (8-bit Flash) `<9>`, `U1500` (Head Dig Ctrl `<11>`) | Custom analog / 8-bit Flash ADCs | **U-refs confirmed** (`070-7041-00` pp. 4-38..39; `diag` pp. 500–537) |
| **Variable Gain Dual DAC** | `0x7018`, `0x701A` | A24/A27 `U1201` (Parts A & B) `<10>` | Unspecified commercial dual DAC | **U-ref confirmed** (`diag` pp. 504, 506) |
| **Comparator Ref & Signal Offset DACs** | `0x740D..0x741B` | A24/A27 `U711`/`U710` (14-bit Comp Ref A/B), `U811`/`U810` (14-bit Signal Offset A/B) `<10>` | Unspecified commercial 14-bit DACs | **U-refs confirmed** (`070-7041-00` p. 4-39; `diag` pp. 508, 525) |
| **Oscor, TDR Delay & Head Control Quad DACs** | `0x7400..0x741C` | A24/A27 `U1200` (a/b=Oscor, c/d=TDR Delay), `U1101` (Blow By), `U1100` (Loop Gain), `U900` (Head Offset), `U1000` (TDR Level) `<10>` | Unspecified commercial 8-bit quad DACs | **U-refs confirmed** (`diag` pp. 509, 549–557) |

---

## 6. Remaining Unknowns (Not Documented in Module-Level Service Manuals)

Because Tektronix 11801 service manuals (`070-7041-00`, `070-8781-00`, `070-9972-02`) are **module-replacement level** (no board-level schematics or component-level BOMs, unlike the 11801 Diagnostics manual which cites schematic sheet numbers `<1>..<44>` and U-designators), the following items remain without exact commercial part numbers until a component-level schematic set or physical board photo audit is available:
1. **Tektronix Custom ASICs (156-/165- P/Ns)**: A15 MMU Gate Array (`U210`), A7 VRS Generation & Control Custom Gate Array (`U125`), A5 TBC Slow 48-bit CMOS PDG (`U1250`), A5 TBC Fast 3×6-bit TECL PDG (`U1450`).
2. **Commercial DAC/ADC P/Ns**: A14 Temp/Tone DAC (`U212`), A8 CRT Intensity DAC (`U601`), A5 TBC DACs (`U800`, `U1120`, `U1121`, `U1220`, `U1230`, `U1280`, `U1380`, `U1480`) & 10-bit Diag ADC (`U750`), A24/A27 Acquisition Analog DACs (`U710/711`, `U810/811`, `U900`, `U1000`, `U1100/1101`, `U1200/1201`), 8-bit Diag ADC (`U1410`), and 8-bit Flash A/D Converters.
3. **Unreferenced EXP/ACQM Board Latches**: EXP `0x8002..0x8040` (A17 POST LED/wait-state latches), EXP `0xA000` (probe port), ACQM `0x6820`/`0x6830` U-designators, and ACQM `U120` FIRQ timer commercial P/N.
