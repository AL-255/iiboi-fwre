# Tektronix 11801 Time Base Controller (TBC) Firmware Reverse Engineering

Reverse-engineering documentation, annotated 80186 disassembly, reconstructed C source code, and symbol map for the **Tektronix 11801 Digital Sampling Oscilloscope Time Base Controller (TBC)** firmware (`firmware/tbc_80186.bin`, 256 KiB).

---

## 1. Executive Summary & Dual-Image Architecture

The TBC board is driven by an **Intel 80186** microprocessor (16-bit data bus, 20-bit real-mode address space) executing from 256 KiB of interleaved EPROM (`0xC0000..0xFFFFF`) backed by 128 KiB of static RAM (`0x00000..0x1FFFF`).

A key finding of this analysis is that `tbc_80186.bin` contains **two independently compiled and linked Intel iC-86 firmware executables**, one in each 128 KiB EPROM pair:

| EPROM Pair | Physical Range | Tektronix Tags | Role | C Runtime Lib | Entry Point |
|---|---|---|---|---|---|
| **U400 / U410** (`160-4384-05` / `160-4386-05`) | `0xE0000..0xFFFFF` | `0xF8` / `0xF9` | **Boot, Early Hardware POST, Extended Diagnostics, Interactive Exerciser & Executive Monitor** | `CS=0xEADE` (23 funcs) | `FFFF:0000 -> FFC0:0000 -> EEE5:0004` |
| **U300 / U310** (`160-4394-05` / `160-4385-05`) | `0xC0000..0xDFFFF` | `0xD8` / `0xD9` | **Operational Time Base Controller Firmware** (Custom 28-syscall RTOS, DMA IPC, Strobe/Trigger/Calibration, MCU A–D control) | `CS=0xC0CB` (13 funcs) | `DFFF:0000 -> C5C1:0009 -> C0F7:0048` |

Both ROM halves begin with interleaved Tektronix ROM headers (`Copr. (c)Tek, Inc., 1988,89` duplicated across even/odd byte lanes) carrying per-chip Fletcher-16 checksums and socket/location tags (`0xD8/0xD9` and `0xF8/0xF9`). Unused ROM space is padded with `0xCC` (`INT 3`).

After Power-On Self-Test (POST) succeeds, the Upper ROM enters an Executive IPC monitor loop. When the Executive Processor (80286) commands normal operation, the Upper ROM writes handoff magic (`0x1234`, `0xBCDE`) to top-of-RAM (`1FFF:0004..0006`), clears the diagnostic LEDs (`3000:001A = 0`), and executes `lcall DFFF:0000` (`EEE5:091A`) to transfer control to the Lower ROM Operational Firmware.

---

## 2. 80186 Chip Selects & Physical Memory Map

At hardware reset (`FFC0:0005..0027`, `FFC0:00D8`), the boot code configures the 80186 integrated Chip-Select Unit and relocates the 256-byte Peripheral Control Block (PCB) from I/O space (`0xFF00..0xFFFF`) into **memory space at `0x37F00..0x37FFF`**:

| 80186 Register | Port | Value | Decoded Configuration |
|---|---|---|---|
| **UMCS** | `0xFFA0` | `0xC03C` | 256 KiB ROM at `0xC0000..0xFFFFF`, 0 wait states, ignore READY (`R2=1`) |
| **LMCS** | `0xFFA2` | `0x1FFC` | 128 KiB Static RAM at `0x00000..0x1FFFF`, 0 wait states, ignore READY (`R2=1`) |
| **PACS** | `0xFFA4` | `0x303E` | `PCS0..PCS6` base at `0x30000..0x3037F` (128 B each), 2 wait states, ignore READY (`R2=1`) |
| **MMCS** | `0xFFA6` | `0x39F8` | `MCS0..MCS3` base at `0x38000..0x3FFFF`, 0 wait states, external READY (`R2=0`) |
| **MPCS** | `0xFFA8` | `0x84F9` | 32 KiB total MCS (4 × 8 KiB), `PCS` in **Memory space** (`MS=1`), `PCS5/6` active (`EX=1`), 1 WS |
| **RELREG** | `0xFFFE` | `0x337F` | Relocate 80186 internal PCB to **Memory space** `0x37F00..0x37FFF` (`37F0:0000`, `M/IO=1`) |

### Complete 20-Bit Physical Memory Map

| Physical Address | Segment:Offset | Size | Region / Function |
|---|---|---|---|
| `0x00000..0x0007F` | `0000:0000` | 128 B | 80186 Interrupt Vector Table (vectors `0x00..0x1F`) & boot handoff words |
| `0x00080..0x000A1` | `0008:0000` | 34 B | Inter-firmware POST / 34-bank slot presence status block |
| `0x00100..0x100FF` | `0010:0000` | 64 KiB | C Data Segment (`DS=0x0010`): globals, DMA rings, dispatch tables, shadows |
| `0x0CE50..0x0CF6B` | `0CE5:0000` | 284 B | RTOS Kernel private data segment (`C0F7` TCBs, timers, queues) |
| `0x10100..0x1EE1F` | `1010:0000` | ~59 KiB | Operational FW RTOS heap & task stacks (pre-filled with `0xFACE` guard) |
| `0x1EE30..0x1EFAF` | `1EE3:0000` | 384 B | RTOS kernel cold-start stack (`SS=1EE3, SP=0180`) |
| `0x1EFB0..0x1EFEF` | `1EFB:0000` | ~256 B | Calibration constants struct (`DS:0x013A`, offsets `+0xD2..+0xEA`) |
| `0x1FFF0..0x1FFFF` | `1FFF:0000` | 16 B | Battery-backed NVRAM confidence words (`+0=0x5555`, `+2=0xAAAA`, `+4=0x1234`, `+6=0xBCDE` in A5 `U500`/`U511` SmartSockets, checked by `T133X`) & Upper→Lower FW handoff magic (`+4/+6`) |
| `0x20000..0x27FFF` | `2000:0000` | 32 KiB | Dual-Port Acquisition Shared Memory: **Bank 0** (`0x20000..0x23FFF`, Mainframe Acq 1 `ACQM`, bays M1/M2 = CH 1/2, 3/4) & **Bank 1** (`0x24000..0x27FFF`, Mainframe Acq 2 `ACQM2`, bays M3/M4 = CH 5/6, 7/8) |
| `0x28000..0x2FFFF` | `2800:0000` | 32 KiB | Pipeline / Correction Table / Sampling Head Select RAM (`+0x7040` Ref Clk cfg `0xFFFE`/`0xFFEC`, `+0x7080`, `+0x7700`) |
| `0x30000..0x3007F` | `3000:0000` | 128 B | **PCS0**: TBC Control, Exec I/F Ctrl, Strobe Gen, Slow PDG (`U1250`), Trigger, VCO/Ramp DACs, `U841`/`U750` Cal ADC, Timer 0/1 Prescalers, Diag LEDs |
| `0x30200..0x302FF` | `3000:0200` | 256 B | **PCS4/PCS5**: 34-bank MCU Shared-Memory Arbiter & active-low Group Status registers |
| `0x37F00..0x37FFF` | `37F0:0000` | 256 B | **Relocated 80186 Internal PCB** (PIC, Timers 0/1/2, Chip Selects, DMA0/DMA1) |
| `0x38000..0x3BFFF` | `3800:0000` | 16 KiB | **MCS0/MCS1**: Executive Processor Interface (`0x38000`/`0x38002`, loopback `0x3BFFE`, live 16-bit RAG DMA & 9-bit word offset `tbc_to_exp_addr`) |
| `0x3C000..0x3FFFF` | `3C00:0000` | 16 KiB | **MCS2/MCS3**: Executive Waveform Interface (8-bit ACQM ADC byte -> signed 16-bit sample loopback & live DMA1 transfer to EXP RAG) |
| `0x40000..0xBFFFF` | `4000:0000` | 512 KiB | **MCU A–D Shared Waveform Memory** (32 banks × 16 KiB, sentinel `0xFACE` at `+0x2804`) |
| `0xC0000..0xDFFFF` | `C000:0000` | 128 KiB | Lower ROM (U300/U310) — Operational TBC Firmware (`0xC0000..0xD43FF` + `0xDFFF0` stubs) |
| `0xE0000..0xFFFFF` | `E000:0000` | 128 KiB | Upper ROM (U400/U410) — Boot/POST/Diag/Exerciser (`0xE0000..0xF08FF` + `0xFFC00` boot) |

---

## 3. TBC Hardware Register Map (`PCS0` at `0x30000`, `RAM28` at `0x28000`)

All TBC board peripherals are memory-mapped through `PCS0` (`3000:0000`) and `PCS4/5` (`3000:0200`):

| Offset | Address | Access | Register Name | Description & Bitfields |
|---|---|---|---|---|
| `+0x00` | `0x30000` | R/W | `STROBE_LATCH_00` | Strobe/delay latch & dummy read target during gate trigger (`C2FFF`) |
| `+0x10` | `0x30010` | R/W | `EXEC_CTRL_STS` | **Read**: bit 9 (`0x0200`) = `RX_DRQ` (cleared by reading `0x38000`); bit 10 (`0x0400`) = `EXEC_TX_READY`; bit 11 (`0x0800`) = `TX_DRQ` (cleared by reading `0x3001E`); bit 12 (`0x1000`) = `U750` 10-bit Cal ADC Busy; bits `[7:0]` = control readback. **Write**: bit 4 (`0x0010`) = loopback mode (`1`=local POST loopback, `0`=live EXP↔TBC IBCS); bits `[6:5]` = loopback FIFO/DRQ reset strobes (`0x30`/`0x50` → `0x10`); bit 7 (`0x0080`) = `MCS2/3` (`0x3C000`) 8-bit ADC byte select (`1`=Ch A high byte, `0`=Ch B low byte); live bits `[3:0]`: `0x0..0xD` = A15 MMU RAG waveform channel (`0..13`), `0x000E` (`TX_START`) → words to `0x38000..0x3BFFE` (forwards data + 9-bit word offset), `0x000F` (`TX_COMMIT`) arms one-shot commit + dummy write `0` to `0x38000` → EXP IRQ. |
| `+0x12` | `0x30012` | W | `STROBE_ARM` | Written with `0x0003` to arm strobe/trigger hardware (`C2FFF`, `E4722`) |
| `+0x14` | `0x30014` | R/W | `STROBE_GATE` | Write `0` to fire strobe gate; read to acknowledge/clear (`C2FFF`, `E4722`) |
| `+0x16` | `0x30016` | R | `STROBE_STS` | Strobe / acquisition hardware status; in loopback mode, read selects latched 13-bit word addr `((addr - 0x38000/0x3C000) >> 1) & 0x1FFF` for `0x38000` readback & asserts `DRQ0` (POST #5 & #7) |
| `+0x18` | `0x30018` | R/W | `CORCT_ADDR` | **Write**: 8-bit Ramp Slope LUT data (`U1150`/`U1151` at `(pdg_cnt40 >> 10) & 0xFF`) & `U1280` Slope DAC (`U841` mux ch 2 `ANSLOP`). **Read**: in loopback mode, selects latched 16-bit data for `0x38000` readback & asserts `DRQ0`+`DRQ1` (POST #5 & #6). |
| `+0x1A` | `0x3001A` | R/W | `DIAG_LEDS_INT3ACK` | **Write**: Active-low diagnostic LEDs (`~(id+0x20)` running, `~(id+0x60)` fail, `0x0043` operational). **Read**: Clears external `INT3` (`GPSIG`, EXP port `0x0000` bit 5 -> `U760A-5`) latch (`CA77:0439`). |
| `+0x1C` | `0x3001C` | R/W | `STROBE_CTRL` | Strobe Gen, `U841` Mux & Slow PDG Control: bits `[1:0]` mode (`1`=serial shift-in, `2`=4ch pipe shift, `3`=LUT latch / EXT Timer 0 clock / pipe shift-out), bit 2 = 48b adder / 24b inc (`0x0004`), bit 3 = pipe latch/load (`0x0008`), bits `[6:4]` = `U841` 8:1 Cal ADC mux (`0`=VCO Temp, `1`=DADJ, `2`=ANSLOP, `3`=ANDLY, `4`=TRIG_LVL, `5`=MVCO, `6`=VCO_FINE), bits `[9:8]` = Slow PDG shadow select (`0`=Dot Delay 48b, `1`=Init Dot Delay 48b, `2`=Holdoff 24b), `0x0403` = Mainframe Acq 1/2 gated strobe mode, bit 14 (`0x4000`) = run enable, bit 15 (`0x8000`) = TDR/fast mode. |
| `+0x1E` | `0x3001E` | R/W | `CORCT_DATA_DMA1ACK` | **Write**: 12-bit Ramp Position LUT data (`U950`/`U951`/`U1050` at `(pdg_cnt40 >> 10) & 0xFF`) & `U1480` Fine Ramp Position DAC (`U841` mux ch 3 `ANDLY`, 10000 ps FS). **Read**: Clears `DRQ1` / acknowledges DMA1 Exec TX interrupt (POST #5 & `CA77:02B1`) and returns Position LUT entry. |
| `+0x20` | `0x30020` | W | `TRIG_MUX_CTRL` | Trigger / VCO source multiplexer & 8-bit Trigger Level DAC (`U800`, `U841` mux ch 4 `TRIG_LVL`) |
| `+0x22` | `0x30022` | R/W | `TIMEBASE_MODE` | Timebase & Strobe Mode Control (`0x600E` base mask, `0x6020..0x60C2`; bit 0 = ext/int source, bit 1 = `0` VCO freq Mode 1 / `1` Strobe Mode 2, bit 4 = slope/lead-trail, bit 7 = Variable Holdoff DAC enable; `(val & 0x00C2) == 0x00C2` = Ref Clocks `T2341`) |
| `+0x24` | `0x30024` | R/W | `VCO_FINE_DAC` | **Write**: 12-bit VCO Fine Frequency DAC (`U1121`, `0x000..0xFFF`, midscale `0x800`, `U841` mux ch 6 `VCO_FINE`). **Read**: 8-bit hardware prescaler feeding EXT-mode Timer 0 (cleared on `T0CNT` write). |
| `+0x26` | `0x30026` | R/W | `VCO_COARSE_DAC` | **Write**: 8-bit VCO Coarse Frequency DAC (`U1220`, `0x00..0xFF`, midscale `0x80`, `U841` mux ch 5 `MVCO`). **Read**: 8-bit hardware prescaler feeding EXT-mode Timer 1 (cleared on `T1CNT` write). |
| `+0x28` | `0x30028` | R/W | `HOLDOFF_LO_STS` | Holdoff lower 6 bits in `[7:2]`, Variable Holdoff DAC in `[15:8]` (inverted: `0x00` adds +1024 ps vs `0xFF` when `0x30022` bit 7=1); write also loads 48-bit `pdg_cnt40` from Initial Dot Delay shadow (`pdg_shadow[1]`). |
| `+0x2C` | `0x3002C` | R/W | `RAMP_DAC_ADC` | **Write**: 12-bit Trigger Delay Adjust / Ramp DAC (`U1120`, `0x400..0xC00`, midscale `0x800`, `U841` mux ch 1 `DADJ`). **Read**: `U750` 10-bit Cal ADC two-read protocol (triggered by reading `0x3002E`): 1st read `[7:0]=adc[9:2]`, 2nd read `[7:6]=adc[1:0]`; `adc10 = ((r1 & 0xFF) << 2) \| ((r2 >> 6) & 3)`. |
| `+0x2E` | `0x3002E` | R/W | `DELAY_REG_2E` | **Write**: Parallel load into Slow PDG shadow selected by `STROBE_CTRL[9:8]`. **Read**: Triggers `U750` 10-bit Cal ADC conversion on `U841` mux `STROBE_CTRL[6:4]` and resets two-read phase to 0. |
| `+0x36` | `0x30036` | W | `TRIG_DLY_ADJ_DAC` | 8-bit VCO Temperature Compensation DAC (`U1220`, default `0xB4`, `U841` mux ch 5 `MVCO`) |
| `+0x40` | `0x30040` | R/W | `CORCT_WR_STROBE` | **Slow PDG `pdg_cnt40` (48-bit)**: Read shifts out MSB (bit 47). Write: `ctrl[1:0]==1` serial shift-in; `ctrl&0x0B==0x0B` latches `pipe_in->pipe_latch`; `ctrl[2:0]==7` adds `pdg_shadow[0]` (Dot Delay) to `pdg_cnt40`; `ctrl[1:0]==3` latches Slope/Position LUT at `(pdg_cnt40>>10)&0xFF` into `pipe_latch[1..3]` & clocks EXT Timer 0; `ctrl==0x0403` fires gated strobe sample (`0x8080` -> Bank 0/1 offsets `0x02..0x08` on strobes 1..4). |
| `+0x42` | `0x30042` | R/W | `PDG_CNT42` | **Slow PDG `pdg_cnt42` (24-bit coarse counter)**: Read shifts out MSB (bit 23); Write `ctrl[1:0]==1` serial shift-in, `ctrl[2:0]==7` increment `+1`. |
| `+0x44` | `0x30044` | R/W | `PDG_CNT44` | **Slow PDG `pdg_cnt44` (24-bit holdoff counter)**: Read shifts out MSB (bit 23); Write `ctrl[1:0]==1` serial shift-in, `ctrl[2:0]==7` increment `+1`. |
| `+0x46` | `0x30046` | W | `HOLDOFF_RESET` | Write loads active Slow PDG counters from shadows (`pdg_cnt40=shadow[1]`, `pdg_cnt42=shadow[1]>>24`, `pdg_cnt44=shadow[2]`). |
| `+0x48` | `0x30048` | R/W | `PDG_SHADOW_SER` | Slow PDG shadow serial port (MSB-first R/W of shadow selected by `STROBE_CTRL[9:8]`: `0`=Dot Delay 48b, `1`=Init Dot Delay 48b, `2`=Holdoff 24b). |
| `+0x4A` | `0x3004A` | R/W | `PIPELINE_RD_STS` | **Write**: `ctrl&0x0B==0x0B` parallel-loads `pipe_latch->pipe_out`; `ctrl[1:0]==2` shifts bits `[4:1]` into 4×8-bit `pipe_in`. **Read**: bits `[4:1]` = MSB of `pipe_out[0..3]` (shifts left when `ctrl&0x0B==3`); bit 5 (`0x20`) = active-low TC for `pdg_cnt42`; bit 6 (`0x40`) = active-low TC for `pdg_cnt44`. |
| `+0x200..+0x2BC` | `0x30200..` | R/W | `MCU_ARB[0..33]` | Shared-memory arbiter control registers: **Bank 0** (`0x20000..0x23FFF`, Main Acq 1 M1/M2) at `0x30200` (ctrl) / `0x30202` (Group 0 active-low status: bit 0=Acq 1, bit 1=Acq 2); **Bank 1** (`0x24000..0x27FFF`, Acq 2 M3/M4) at `0x30204` (ctrl) / `0x30206` (bit 1=Acq 2). Odd words (`0x30202`, `0x30206`, `0x30242`…) are read-only active-low MCU→TBC IRQ status (`0xFFFF`=idle). Writing `0x30200`/`0x30204` raises ACQM1/ACQM2 IRQ; ACQM IRQ clears its status bit & raises TBC `INT2`; reading `0x30200`/`0x30204` clears the latch. MCU banks 2..33=`+0x240..+0x2BC` stride 4. |

Additional pipeline/head registers reside in `RAM28` (`0x28000`):
- `0x2F040` (`2800:7040`): Pipeline / Reference Clock config (`0xFFEC` = 100 kHz / init in `C6073`, `0xFFFE` = 1 MHz in `T2341`)
- `0x2F080` (`2800:7080`): Pipeline mode register (bit 0 set during strobe gating in `C2FFF`)
- `0x2F700` (`2800:7700`): 8-bit Sampling Head / Channel selector (`C2FFF`, `E4722`)

---

## 3a. Peripheral Chips in Memory & I/O Space (Known & Unknown)

All TBC peripherals except the initial reset-time 80186 Chip-Select configuration ports (`0xFFA0..0xFFFE`) are **memory-mapped** into the 80186's 20-bit physical address space after `boot_ffc0.asm` sets `MPCS = 0x84F9` (`PCS` in memory space) and `RELREG = 0x337F` (PCB relocated to memory space `0x37F00..0x37FFF`). Cross-referenced against `070-7041-00` (Sec. 4, pp. 4-12..4-13, 4-36..4-37, 4-44..4-45; Sec. 5, p. 5-7) and `Tek_11801_11802_SM11_diagnostics.pdf` (pp. 135–152, 379–492) — see also [re/PERIPHERALS.md](file:///home/yukidama/github/iiboi-fwre/re/PERIPHERALS.md).

### Known Peripheral Chips (Identified IC / Board & U-Designator)

| Peripheral / IC Family | Board & U-Ref (Tek P/N) | Address / Port Range | IRQ / DMA Wiring | Firmware & Manual Evidence |
|---|---|---|---|---|
| **Intel `80186` CPU & Integrated PCB** (PIC, Timers 0–2, DMA 0–1, CSU) | A5 `U440` `<17>` (`670-9362-00`) | Reset I/O `0xFFA0..0xFFFE` → MMIO `0x37F00..0x37FFF` (`RELREG=0x337F`) | Vectors `0x08` (T0), `0x0A/0x0B` (DMA0/1), `0x0C..0x0F` (`INT0..3`), `0x12/0x13` (T1/T2) | Reset CSU (`boot_ffc0.asm`), IVT/PIC (`isrs_ca77.asm`), POST #0–3 (`diag` pp. 135, 140). POST #3 (`E733`) verifies: writing non-zero bits `[2:0]` to `INTSTS` (`0x30`) drives `REQST` (`0x2E`) bit 0 (`TMR`), `DIV`/`IDIV` `INT 0` pushes next-instruction `IP` (trap), and undefined opcode `0x63` raises `INT 6` (`#UD`). |
| **4× `27512` UV-EPROMs** (256 KiB total) | A5 `U300`/`U310` (`160-4394/4385-05`), `U400`/`U410` (`160-4384/4386-05`) `<17>` | `0xC0000..0xDFFFF` (Lo), `0xE0000..0xFFFFF` (Hi) (`UMCS=0xC03C`) | Read-only 16-bit bus | Interleaved headers, tags `0xD8/0xD9` & `0xF8/0xF9`, Fletcher-16 (`diag` pp. 136–137, 379–386). |
| **128 KiB Static RAM & Battery-Backed Calibration NVRAM** | A5 `U501`/`U510` (Lo `0x00000`), **`U500`/`U511`** (Hi `0x10000`, mounted in **2× Tek `119-2746-00` battery-backed CMOS SRAM SmartSockets**) `<17>` | `0x00000..0x1FFFF` (`LMCS=0x1FFC`); cal struct `0x1EFB0..0x1EFEF`; confidence words `0x1FFF0..0x1FFF6` (`5555/AAAA/1234/BCDE`) | DMA0 target / DMA1 source | `070-7041-00` p. 5-7 (`119-2746-00`: `MICROCKT SOCKET, W/BATTERY BACK UP & CONTROL FOR CMOS SRAMS`); `diag` pp. 388, 391 (`T133X Battery`). |

### Custom ASICs & Remaining Unidentified Peripherals (U-Designators Confirmed, Commercial P/Ns Not Listed)

| Peripheral / Subsystem | Board & U-Ref | Physical Address(es) | Observed Behavior & Manual / Firmware Evidence | Status |
|---|---|---|---|---|
| **MMU / Executive Parallel Interface** | A5 `U651` (MMU Mode Reg), `U583`/`U680` (Data Port Latches), `U561`/`U661` (Transceivers), `U851A` (Status), `U480A`/`U491C` (DMA Req FF), `U760A-5` (`INT3` from EXP `GPSIG`) `<19>` | `0x38000..0x3BFFF` (`MCS0/1`), `0x30010`, `0x3001E`, `0x3C000..0x3FFFF` (`MCS2/3`) | 16-bit bidirectional parallel port to A15 MMU (`J83`) driving DMA0 RX & DMA1 TX (`diag` pp. 143–147, 313). | U-refs confirmed; discrete TTL latches/buffers. |
| **Slow Programmable Delay Generator (PDG)** | A5 `U1250` `<21>` | `PCS0` (`0x3001C`, `0x30028`, `0x3002E`, `0x30040..0x3004A`) | Custom **CMOS IC** containing **48-bit active strobe delay counter (`0x30040`)**, 24-bit coarse (`0x30042`) & holdoff (`0x30044`) counters, 3 shadow regs (`0x30048` serial / `0x3002E` parallel: Dot Delay 48b, Init Dot Delay 48b, Holdoff 24b), and 4×8-bit pipeline (`0x3004A`) (`070-7041-00` p. 4-13; `diag` pp. 416, 429). | Custom Tektronix CMOS ASIC (exact P/N not in manuals). |
| **Fast Programmable Delay Generator (PDG)** | A5 `U1450` `<23>` | `PCS0` (`0x30012..0x30016`) | Custom **TECL IC** containing **three 6-bit high-speed counters** (`070-7041-00` p. 4-13; `diag` pp. 409, 429). | Custom Tektronix TECL ASIC (exact P/N not in manuals). |
| **PDG Control, Serial & Correction Pipeline Regs** | A5 `U1140`/`U1040` (PDG Ctrl), `U930`/`U940` (P→S), `U1041` (Serial Rd), `U941` (Holdoff), `U1161` (FINE), `U1160` (SLOPE), `U1061`/`U1060` (POS) `<21>/<23>` | `PCS0` (`0x30000`, `0x3001C`, `0x30028`, `0x3002E`, `0x30046`, `0x3004A`) | Shifts/latches delay and linearization words into the analog delay DACs (`diag` pp. 414–429). | U-refs confirmed; discrete/custom logic. |
| **256-Entry Ramp Linearization / Correction LUT RAMs** | A5 `U1150`/`U1151` (Slope LUT, 256×8), `U950`/`U951`/`U1050` (Position LUT, 256×12) `<21>` | `0x30018` (Slope), `0x3001E` (Position), `0x30040` (addr/latch strobe) | Fast SRAM lookup tables indexed by Slow PDG `(pdg_cnt40 >> 10) & 0xFF` (`corct_table_load_linear` `EA352`; `diag` pp. 422–426). | U-refs confirmed; commercial SRAM P/N not listed. |
| **VCO / PLL & Frequency Control DACs** | A5 `U1330`/`U1430` (VCO), `U1220` (Dual 8-bit Coarse/TComp DAC), `U1121` (12-bit Fine DAC), `U1120` (12-bit Delay Adj DAC) `<23>` | `0x30024` (Fine W / T0 prescale R), `0x30026` (Coarse W / T1 prescale R), `0x30036` (TComp) | Closed-loop calibrated via EXT-mode 80186 Timer 0/1 + 8-bit hardware prescalers (`diag` pp. 408–409, 451). | U-refs confirmed; commercial DAC P/Ns not listed. |
| **Ramp / Trigger / Holdoff DACs & 10-Bit Diagnostic ADC** | A5 `U1480` (12-bit Pos DAC), `U1280` (8-bit Slope DAC), `U1380` (8-bit Fine Interp MDAC) `<21>`; `U1570` (Main Delay Adj `<23>`); `U800` (Trig Level DAC), `U1230` (Var Holdoff DAC) `<22>`; `U750` (10-bit Diag ADC) + `U841` (Mux) `<18>` | `0x3001C[6:4]` (mux), `0x3002E` (R trigger), `0x3002C` (two-read ADC / DADJ W), `0x30010[12]` (`ADC_BUSY`) | `U841` mux (`0`=VCO Temp, `1`=DADJ, `2`=ANSLOP, `3`=ANDLY, `4`=TRIG_LVL, `5`=MVCO, `6`=VCO_FINE) -> `U750` 10-bit ADC (`diag` pp. 408–409, 426–451). | U-refs confirmed; commercial DAC/ADC P/Ns not listed. |
| **Trigger Source Mux & Mode Registers** | A5 `U850`/`U751` (Amode `<18>`), `U920`/`U1021` (Tgmode `<23>`) + **A30 Trigger Select (`671-0326-00`)** | `0x30020`, `0x30022` | Controls A30 AC/DC, ×1/×10, EXT/INT CLK relays & diode-bridge protection (`070-7041-00` pp. 4-44..45; `diag` pp. 404, 429). | U-refs confirmed; discrete latches + A30 relays. |
| **Diagnostic LED Latch & `INT3` Ack** | A5 (`<19>`) | `0x3001A` (`PCS0+0x1A`) | W: active-low diag LEDs; R: clears `INT3` latch (`U760A-5`). | Discrete latch. |
| **34-Bank MCU A–D Shared Memory & Strobe Distribution** | A5 `<20>` (TBC-ACQ Data Transceivers, Addr Buffers, Gated Strobe Control) + **A1 M/F Strobe Driver (`670-9365-01`)** + **A19 Strobe/TDR Buffer (`670-9879-00`)** | `0x30200..0x302BC` (`PCS4/5`), `0x20000..0x2FFFF`, `0x40000..0xBFFFF` | Arbitrates 34 × 16 KiB shared-RAM banks across Mainframe Acq 1–2 and SM-11 MCU A–D (`070-7041-00` pp. 4-13, 4-36..37; `diag` pp. 472–490). | Functional blocks confirmed; discrete TTL/PAL arbiters. |

---

## 4. Interrupt, Timer, DMA & Custom RTOS Architecture

### Operational Firmware IVT (`CA77:001C`) & 80186 PIC (`37F0:0028..003E`)

| Vector | IVT Addr | Source | Handler (`CS:IP`) | Role |
|---|---|---|---|---|
| `0x00..0x07` | `0x0000..0x001C` | CPU Exceptions / NMI | `CA77:0237..0273` | Divide, Step, NMI, Breakpoint, Overflow, Bounds, Invalid Op, ESC |
| `0x08` | `0x0020` | **80186 Timer 0** | `CA77:0391` | External strobe/VCO pulse counter; increments `[0xB22A]` or signals RTOS |
| `0x0A` | `0x0028` | **80186 DMA0** | `CA77:0315` | **Executive IPC RX**: increments ring count `[0xA828]`, re-arms DMA0 (`0xB747`) into next 32-byte slot of 80-slot ring at `DS:0xA82A` |
| `0x0B` | `0x002C` | **80186 DMA1** | `CA77:02A4` | **Executive IPC TX**: acks `3000:001E`, polls `3000:0010 & 0x400`, commits `0x0F` -> `3000:0010` and `3800:0000` |
| `0x0C..0x0D` | `0x0030..0x0034` | `INT0` / `INT1` | `CA77:027C/0285` | Masked in operational FW (`IMASK = 0x0030`) |
| `0x0E` | `0x0038` | **`INT2`** | `CA77:0400` | Calls `D388:05D2` (signals RTOS semaphore 1) + EOI |
| `0x0F` | `0x003C` | **`INT3`** | `CA77:041B` | Sets `[0xA7C2] = 1`, acknowledges latch by reading `3000:001A` + EOI |
| `0x12` | `0x0048` | **80186 Timer 1** | `CA77:03B8` | Strobe/calibration measurement gate; signals RTOS event via `INT 1Fh (AL=7)` |
| `0x13` | `0x004C` | **80186 Timer 2** | `C0F7:00C8` | **RTOS 10 ms (100 Hz) System Tick**: calls `CA77:03E7` (`inc [0xB242]`, EOI) and advances RTOS timers (`C0F7:00E7`) |
| `0x1F` | `0x007C` | **Software `INT 1Fh`** | `C0F7:0099` | **Custom RTOS Syscall Dispatcher** (28 syscalls `AL=0x00..0x1B`, kernel `DS=0x0CE5`) |

### Custom 80186 RTOS (`CS=0xC0F7`)
The Operational Firmware runs on a compact custom multitasking kernel at `C0F7:0000` using `DS=0x0CE5` (12 TCB/queue nodes of 16 bytes each) and a dynamic heap at `1010:0000..1EE1:FFFF`:
- **`INT 1Fh` Syscalls (`0x00..0x1B`)**: Task creation (`AL=0x01`), sleep/delay, semaphore create/wait/signal (`AL=0x04/0x07/0x0E/0x10`), memory pool init (`AL=0x17`), scheduler control.
- **Primary Task**: `CA06:00EC` (`0xCA14C`, priority `0x80`, stack `0x2F0`), spawned by `C5C1:0098`.

---

## 5. Executive Processor IPC, Waveform RAG DMA & MCU Shared Memory Protocols

### Executive IPC & Waveform RAG Interface (`0x38000` MCS0/1, `0x3C000` MCS2/3, `0x30010` PCS0, DMA0/1)
- **Upper ROM (`E609`)**: Framed with `word[0]=peer_id`, `word[1]=words+1`, `word[2]=0xBEEF`, followed by payload. Uses polled DMA1 (`0xB687`) for TX and interrupt-driven DMA0 (`0xBF67`, 10 words) for RX. Extended Diagnostics announces via message `0x0313`; Exerciser announces via `0x0316`.
- **Operational FW (`CB70` / `D087F` / `D090C`)**:
  - **RX**: DMA0 (`0xB747`) continuously fills an **80-slot (`0x50`) × 32-byte ring buffer** at `DS:0xA82A` (10 words transferred per message). `D087F` pops messages and dispatches opcodes `0x00..0x6B` through a **108-entry function pointer table** at `DS:0x0894` (105 custom handlers installed by `D090C` across modules `CD00`, `CD5A`, `CD77`, `CD94`, `CDF4`, `CE59`, `CE82`, `CEAA`, `CEE1`, `CCC0`, `CCFC`, `D059`, `D0E5`, `D0FC`, `D10D`, `D10F`, `D19F`, `D363`, `C2A0`).
  - **Live IBCS TX & Pacing**: `CB75E` looks up message word count in `DS:0xBC70[msg[0]]`, arms DMA1 (`0xB787`) to `0x38002`, writes `0x000E` (`TX_START`) to `3000:0010`, and writes the destination header to `3800:0000`. Each write forwards both the 16-bit word and its **9-bit word offset** `((addr - 0x38000) >> 1) & 0x01FF` (`tbc_to_exp_addr`) to the A15 MMU RAG. Hardware DMA1 pacing (~1 word per 20 cycles) ensures the CPU's header write lands before `ISR_DMA1` (`CA77:02A4`) completes the **one-shot commit** (`0x000F` -> `3000:0010`, then dummy `0` -> `3800:0000`, which disarms commit and asserts `TBC->EXP IRQ` without pushing `0`).
  - **Live Waveform Transfer to EXP RAG (`0x38000` & `0x3C000`)**: When `0x30010` bit 4 = `0` and low nibble `rag_ch < 0x0E` (`0..13`), DMA1 writes target EXP 256 KiB Waveform RAM (`0x40000..0x7FFFF`) via A15 MMU RAG pointer `exp_wca_regs[rag_ch]` (EXP ports `0x1800 + 2*rag_ch`): `byte_off = ((rag_blk << 10) + ((addr - base) & 0x3FFE)) & 0x3FFFE`. Writes to **`MCS2/3` (`0x3C000..0x3FFFE`)** extract 8-bit ACQM Flash ADC Channel A (high byte, `0x30010` bit 7 = `1`) or Channel B (low byte, bit 7 = `0`) and convert unsigned `0x00..0xFF` to signed 16-bit `((b ^ 0x80) << 8) | lo` (`0x00 -> 0x8001`, `0x80 -> 0x0000`, `0xFF -> 0x7FFF`); in loopback mode (`0x30010` bit 4 = `1`), `MCS2/3` latches `sample16` and 13-bit word address `((addr - 0x3C000) >> 1) & 0x1FFF` for readback via `0x38000`.

### Mainframe Acq 1–2 & MCU A–D 34-Bank Shared Memory (`CB8BF` / `EEE5:169C`)
- Supports 34 × 16 KiB banks: **Bank 0** (`0x20000..0x23FFF`, Mainframe Acq 1 `ACQM` 6809, bays M1/M2 = CH 1/2, 3/4, mailbox `0x2BA2..0x2C47`), **Bank 1** (`0x24000..0x27FFF`, Mainframe Acq 2 `ACQM2` 6809, bays M3/M4 = CH 5/6, 7/8), and 32 SM-11 MCU A–D banks starting at `0x40000`.
- Each bank is paired with an arbiter control register at `0x30200` (Bank 0), `0x30204` (Bank 1), and `0x30240..0x302BC` (Banks 2..33, stride 4); odd arbiter words (`0x30202`, `0x30206`, `0x30242`, `0x30282`…) are read-only active-low IRQ status (`0xFFFF` = idle). Writing `0x30200`/`0x30204` raises ACQM1/ACQM2 IRQ; ACQM IRQ clears its bit (`0x30202` bit 0 for Bank 0, `0x30202`/`0x30206` bit 1 for Bank 1) and raises TBC `INT2`; reading `0x30200`/`0x30204` clears the latch.
- **Gated Strobe Sampling**: Writing `0x0403` to `0x3001C` arms gated strobe mode; strobes 1..4 on `0x30040` sample midscale `0x8080` into Bank 0 & Bank 1 word offsets `0x02..0x08` (replacing `0x5AA5`). During live waveform acquisition (EXT Timer 0 running, Timer 1 unarmed), strobes pulse ACQM/ACQM2 Flash ADCs at normalized dot position `T0CNT / T0CMPB`.
- Active banks detected during POST are marked with the `0xFACE` sentinel at offset `+0x2804` and mapped into compact acquisition tables (`DS:0xB8F8`, `DS:0xB980`, `DS:0xBB6E`).

---

## 6. POST Diagnostics & Interactive Exerciser (Upper ROM)

1. **Pre-RAM Hardware POST (`FFC0:0000`)**: CPU register walking patterns (`0x5AA5`/`0xA55A`), `UMCS` readback, `RELREG=0x337F`, stackless ROM Fletcher-16 checksum verification (`E42E:011F`) of both byte lanes (U400/U410) using ROM return-address table `FFC0:0214..0223`, and two Static RAM tests (`E42E:014C`, `E42E:01C4`).
2. **C-Level POST Suite (`EEE5:0F5C`)**: Executes 10 tests from `E142:0004` covering Timers 0/1/2 (`E83E0`, `E8478`, `E861D`), Interrupts/PCB (`E7330`, `E1EDE`), and Executive Interface Control/DMA/Data/Handshake/Messages (`EBAC2`, `EBB6A`, `EC1DE`, `EC640`, `E1A16`). Faults display `~(id + 0x60)` on `3000:001A` and loop the failing test for oscilloscope probing.
3. **Interactive Exerciser (`mode == 2`, `E081A..E11DE`)**: Provides menus for VCO Coarse/Fine/Temp-Comp DACs & VCO Power, Strobe Pipeline (Initial Dot Delay, Dot Delay, Holdoff, Strobes/Dummy Strobes, Holdoff Arm, Lead/Trail), Trigger (Source: Internal TDR / External / Delay Line 1–2 / Mainframe / Freerun / Head; Slope, Coupling, Attenuation, Level, Delay Adj), Internal Clock (TDR) Rate & Drive, Between-Head Adjust, SDS Plot, Ramp DACs, Pipeline, Correction Table, Slow/Fast Count, Arbitor Test, and Shared Memory.

---

## 7. Compiler & ABI Notes

- **Compiler**: **Intel iC-86** (16-bit x86 Large Memory Model, 80186 instruction set).
- **Code Generation**: Uses 80186 instructions (`enter N, 0`, `leave`, `push imm8`, `imul reg, rm, imm8`, `pusha`/`popa`). Each translation unit is linked into its own paragraph-aligned `CS` segment.
- **Calling Convention**: Far calls (`lcall CS:IP`) with callee-cleanup (`retf N`) for fixed-argument functions; `AX` (16-bit) or `DX:AX` (32-bit) return values; `DS=0x0010` preserved as global data segment.
- **ROM-to-RAM `.data` Loader**: `F064:0004` (Upper ROM, from `E006:0000`) and `C5BA:0009` (Lower ROM, from `C006:0000`) copy `(uint16_t size, far void *dst, uint8_t data[])` records into RAM before `main`.

---

## 8. Coverage Summary (100% Byte Accounting)

All **262,144 bytes** (`0xC0000..0xFFFFF`) across both Lower ROM (U300/U310) and Upper ROM (U400/U410) are accounted for in [coverage.json](file:///home/yukidama/github/iiboi-fwre/re/tbc/coverage.json) with **0 unaccounted bytes** and **769 / 769 functions covered** (538 Ghidra Lower ROM + 217 Ghidra Upper ROM + 14 ASM/trampoline routines):

| Category | Bytes | % of 256 KiB | Key Regions / Notes |
|---|---:|---:|---|
| **Code** | 141,163 | 53.85% | Lower Operational FW (`0xC0C00..0xD4381`), Upper Boot/POST/Diag/Exerciser (`0xE1A16..0xF0843`, `0xFFC00..0xFFE13`, `0xFFFA0..0xFFFBA`) |
| **Data & Tables** | 7,508 | 2.86% | Lower `.data` (49 records), RTOS 28-syscall & priority tables, `CA77` ptrs; Upper `.data`, 4.2 KiB string pool, FRU/POST/Diag/Exerciser tables, stackless ROM return table |
| **ROM Headers** | 136 | 0.05% | Interleaved Tektronix copyright & Fletcher-16 checksum headers (`0xC0000..0xC0043`, `0xE0000..0xE0043`) |
| **Entry Vectors** | 20 | 0.01% | Lower cold/trap (`0xDFFF0..0xDFFF9`), Upper warm re-entry (`0xFFFE0..0xFFFE4`), CPU reset (`0xFFFF0..0xFFFF4`) |
| **Padding (`0xCC`)** | 113,317 | 43.23% | Unused `INT 3` (`0xCC`) EPROM fill and paragraph alignment gaps |
| **Unaccounted** | **0** | **0.00%** | **100.0% full-binary coverage** |
| **Total** | **262,144** | **100.00%** | **57 contiguous non-overlapping regions (`0xC0000..0xFFFFF`)** |

---

## 9. Deliverable Index

- **[README.md](file:///home/yukidama/github/iiboi-fwre/re/tbc/README.md)** — Architecture, hardware register map, and full-coverage reverse-engineering reference.
- **[coverage.json](file:///home/yukidama/github/iiboi-fwre/re/tbc/coverage.json)** — Exact 262,144-byte non-overlapping region accounting (`unaccounted_bytes = 0`, 769/769 functions).
- **[symbols.json](file:///home/yukidama/github/iiboi-fwre/re/tbc/symbols.json)** — Machine-readable map of segments, hardware/PCB registers, IVT vectors, all 28 RTOS syscalls, all 108 Executive IPC opcodes, 10 POST tests, and key functions.
- **Disassembly (`re/tbc/disasm/`)** — Byte-exact annotated 80186 assembly verified against `firmware/tbc_80186.bin`:
  - [boot_ffc0.asm](file:///home/yukidama/github/iiboi-fwre/re/tbc/disasm/boot_ffc0.asm) — Hardware reset (`FFFF:0000`), warm re-entry (`FFFE:0000 -> FFFA:0000`), `FFC0:0000` chip-select/POST boot, ROM return table, complete `E42E` stackless Fletcher-16 & SRAM tests, and `F06B` Upper ROM ISR trampolines.
  - [isrs_ca77.asm](file:///home/yukidama/github/iiboi-fwre/re/tbc/disasm/isrs_ca77.asm) — Complete `CA77` segment: far-pointer table, IVT/PIC init (`CA77:001C`), `cli`/`sti`, debug trap (`CA77:014E`), CPU exceptions `0x00..0x07`, and all hardware ISRs (DMA0, DMA1, Timer 0/1/2, INT2, INT3).
  - [rtos_c0f7.asm](file:///home/yukidama/github/iiboi-fwre/re/tbc/disasm/rtos_c0f7.asm) — Lower ROM entry (`DFFF:0000`, `C5C1:0009`, `C5C1:0048`), complete custom 28-syscall `INT 1Fh` RTOS (`C0F7:0000..085A`), and C-callable `INT 1Fh` wrappers (`C17CB..C1A4F`).
- **Reconstructed C Source (`re/tbc/src/`)** — Clean human-readable C covering all 652 C functions (with complete Ghidra 11.4.2 + 80186 decompilations), verified with `gcc -fsyntax-only -Wall -Wextra -Werror`:
  - [hw_regs.h](file:///home/yukidama/github/iiboi-fwre/re/tbc/src/hw_regs.h) — Complete 80186 PCB, TBC `PCS0`/`PCS4`, `RAM28`, Executive FIFO, and MCU shared-memory register definitions.
  - [tbc_internal.h](file:///home/yukidama/github/iiboi-fwre/re/tbc/src/tbc_internal.h) — Shared 80186 Real-Mode helper macros and forward declarations for all 755 Ghidra-discovered functions.
  - [crt_runtime.c](file:///home/yukidama/github/iiboi-fwre/re/tbc/src/crt_runtime.c) — Intel iC-86 C runtime library helpers (Lower `C0C0`/`C0CB`/`C5BA`/`C682` & Upper `EADE`/`EA3D`/`F064`/`F075`), `seg_to_phys20`, and 24-bit serial pipeline shifter.
  - [exec_ipc.c](file:///home/yukidama/github/iiboi-fwre/re/tbc/src/exec_ipc.c) — Executive Processor DMA0/DMA1 IPC protocols (Upper ROM `E609` and Operational FW `CB70`/`D087F`/`D090C`).
  - [ipc_handlers.c](file:///home/yukidama/github/iiboi-fwre/re/tbc/src/ipc_handlers.c) — Complete 108-opcode Executive IPC dispatch table (`0x00..0x6B`) and command handlers across all 18 Lower ROM modules (`CCC0..D10D`).
  - [timebase_strobe.c](file:///home/yukidama/github/iiboi-fwre/re/tbc/src/timebase_strobe.c) — Strobe pipeline loader, 256-entry correction table, 10-bit Cal ADC, master strobe/timer programmer, and 3-state background self-calibration.
  - [mcu_acq_main.c](file:///home/yukidama/github/iiboi-fwre/re/tbc/src/mcu_acq_main.c) — Main RTOS operational task (`CA14C`), 34-bank MCU A–D shared memory discovery (`CB8BF`), acquisition engine, and hardware shadow init.
  - [boot_post_diag.c](file:///home/yukidama/github/iiboi-fwre/re/tbc/src/boot_post_diag.c) — Upper ROM `diag_main`, `.data` copier, 10-test POST runner, and Operational FW handoff.
  - [diag_post_tests.c](file:///home/yukidama/github/iiboi-fwre/re/tbc/src/diag_post_tests.c) — Upper ROM hardware POST & Extended Diagnostic test suites (Timers 0/1/2, PIC/Interrupts, Exec I/F Ctrl/DMA/Data/Handshake, 34-bank probe, Pipeline shift).
  - [diag_exerciser.c](file:///home/yukidama/github/iiboi-fwre/re/tbc/src/diag_exerciser.c) — Upper ROM Interactive Hardware Exerciser (VCO/Strobe/Trigger/TDR/SDS Plot/Correction Table/Shared Memory).
