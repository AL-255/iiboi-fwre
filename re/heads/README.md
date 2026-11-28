# Tektronix 11801 / CSA803 Sampling Head EEPROM Specification

Complete reverse-engineered specification of the binary data structure stored in the onboard serial EEPROM of Tektronix SD-series sampling heads (`SD-20`, `SD-22`, `SD-24`, `SD-26`, `SD-32`, etc.), cross-referenced directly against the Acquisition MPU (ACQM MC6809), Timebase Controller (TBC 80186), and Executive Processor (EXP 80286) firmwares.

---

## 1. Hardware & Endianness Overview

* **Device:** National Semiconductor **NMC9346** (1024-bit Microwire serial EEPROM, organized as **64 × 16-bit words = 128 bytes**).
* **Bus Interface:** Bit-banged by the ACQM MC6809 at `$6800..$6803` (Head 1 / Ch 1–2) and `$6804..$6807` (Head 2 / Ch 3–4), via `U301` + `U300B` on A25/A28 (`re/acqm/src/hw_drivers.c`). Words are clocked **MSB-first** (bit 15 down to bit 0).
* **Byte Order in `.bin` Dumps (`raw/heads/*.bin`):**
  * Each 16-bit word in the raw programmer dumps is stored in **little-endian** byte order (`<64H`, low byte first, high byte second).
  * Because ASCII identification strings are packed 2 characters per 16-bit word (MSB = first character, LSB = second character), they appear byte-swapped in a raw byte hexdump (e.g., `"SD-20   "` = words `0x5344, 0x2D32, 0x3020, 0x2020` → bytes `44 53 32 2D 20 30 20 20` = `"DS2- 0  "`).
* **Byte Order & Expansion in ACQM RAM (`$2A66` / `$2AFA`):**
  * `validate_head_eeprom` (ACQM Bank 0 `$B087`) reads the 64-word EEPROM and expands it into a **74-word (148-byte, `0x94`)** big-endian structure in shared mailbox RAM (`$2A66..$2AF9` for Head 1, `$2AFA..$2B8D` for Head 2).
  * Each of the five 5-word records (Records 3, 5, 6, 7, 8) is followed by **2 zero-padding words (4 bytes)** so that all 9 records occupy a uniform **7-word (14-byte, `0x0E`)** stride.
  * TBC maps packed EEPROM word indices `0..63` to this 74-word ACQM cache using `ipc_head_cal_cde81` (`re/tbc/src/ipc_handlers.c:1509`).

---

## 2. Complete Word & Byte Offset Map

| EEPROM Words | `.bin` Bytes | ACQM Cache Offset | Size | Field / Record | Subchannel | Hardware DAC / Usage |
|---:|---:|---:|---:|---|---|---|
| `0` | `0x00..0x01` | `+0x00` | 1w (2 B) | `ch0_cap` | Subch 0 (Ch 1/3) | Channel 0 capability & attenuation bitfield |
| `1` | `0x02..0x03` | `+0x02` | 1w (2 B) | `ch1_cap` | Subch 1 (Ch 2/4) | Channel 1 capability bitfield (`0x0000` on 1-ch heads) |
| `2..8` | `0x04..0x11` | `+0x04..+0x11` | 7w (14 B) | **Record 0** (`rec7`) | Subch 0 | **Loop Gain** (`param_id=1`, 12-bit DAC `$7010`, norm & smoothing) |
| `9..15` | `0x12..0x1F` | `+0x12..+0x1F` | 7w (14 B) | **Record 1** (`rec7`) | Subch 0 | **TDR Amplitude** (`param_id=4`, 8-bit `U1000` `$741C`, + / − polarity) |
| `16..22` | `0x20..0x2D` | `+0x20..+0x2D` | 7w (14 B) | **Record 2** (`rec7`) | Subch 1 | **TDR Amplitude** (`param_id=4`, 8-bit `U1000` `$741C`, + / − polarity) |
| `23..27` | `0x2E..0x37` | `+0x2E..+0x3B`* | 5w (10 B) | **Record 3** (`rec5`) | Shared (0 & 1) | **TDR Delay** (`param_id=5`, 8-bit `U1200 c/d` `$7402`) |
| `28..34` | `0x38..0x45` | `+0x3C..+0x49` | 7w (14 B) | **Record 4** (`rec7`) | Subch 1 | **Loop Gain** (`param_id=1`, 12-bit DAC `$7010`, norm & smoothing) |
| `35..39` | `0x46..0x4F` | `+0x4A..+0x57`* | 5w (10 B) | **Record 5** (`rec5`) | **Subch 1** | **Blowby** (`param_id=2`, 8-bit `U1101` `$7404`) — *note reversed order* |
| `40..44` | `0x50..0x59` | `+0x58..+0x65`* | 5w (10 B) | **Record 6** (`rec5`) | **Subch 0** | **Blowby** (`param_id=2`, 8-bit `U1101` `$7404`) — *note reversed order* |
| `45..49` | `0x5A..0x63` | `+0x66..+0x73`* | 5w (10 B) | **Record 7** (`rec5`) | Subch 0 | **Offset Null** (`param_id=3`, 8-bit `U900` `$7408`) |
| `50..54` | `0x64..0x6D` | `+0x74..+0x81`* | 5w (10 B) | **Record 8** (`rec5`) | Subch 1 | **Offset Null** (`param_id=3`, 8-bit `U900` `$7408`) |
| `55..58` | `0x6E..0x75` | `+0x82..+0x89` | 4w (8 B) | `model_words[4]` | Head | 8-char space-padded ASCII model (e.g. `"SD-24   "`) |
| `59..62` | `0x76..0x7D` | `+0x8A..+0x91` | 4w (8 B) | `serial_words[4]` | Head | 8-char space-padded ASCII serial (e.g. `"B022902 "`) |
| `63` | `0x7E..0x7F` | `+0x92..+0x93` | 1w (2 B) | `checksum` | Head | 16-bit two's-complement checksum: `(-sum(w[0..62])) & 0xFFFF` |

*\* In the 74-word ACQM mailbox cache, Records 3, 5, 6, 7, and 8 are padded with 2 zero words (`+0x0A..+0x0D` within each 14-byte slot).*

---

## 3. Channel Capability Word Bitfields (Words 0 & 1)

Word 0 describes Subchannel 0 (Ch 1 / Ch 3) and Word 1 describes Subchannel 1 (Ch 2 / Ch 4; `0x0000` on single-channel heads). On power-on, ACQM `read_all_head_eeproms` (`$AFA5`) treats Word 0 == `0x0000` or `0xFFFF` as **no head installed**.

| Bit(s) | Mask | Name | Firmware Behavior & Evidence |
|---:|---:|---|---|
| `0` | `0x0001` | `CH_PRESENT` | Standard electrical sampling channel present. Enables `param_id=1` (Loop Gain) and `param_id=2` (Blowby) via ACQM `$F3D0`. Tested by TBC as big-endian `0x0100` (`mcu_acq_main.c:7497`, `timebase_strobe.c:3964`). |
| `1` | `0x0002` | `OFFSET_NULL` | Head Offset / Offset Null DAC (`$7408`, `U900`) present. Enables `param_id=3` (Records 7 & 8) via ACQM `$F3D5`. |
| `2` | `0x0004` | `TDR_GEN` | TDR step generator capability (set on `SD-24`). Combined with bit 3 (`0x000C`) in ACQM `$F3DA` to expose `param_id=4` (TDR Amplitude). |
| `3` | `0x0008` | `TDR_OR_LOOP` | Set on `SD-20` (`0x0009`, loop-through) and `SD-24` (`0x001D`, TDR). ACQM `$F3DA` requires `(cap & 0x000C) == 0x000C` to report `param_id=4`, while `$B4DC`/`$B78C` test `(cap & 0x000C) != 0` for Record 1/2 DAC load/save. |
| `4` | `0x0010` | `TDR_DELAY` | TDR Delay DAC (`$7402`, `U1200 c/d`) present. Enables `param_id=5` (Record 3, shared across both subchannels) via ACQM `$F3DF`. Set on `SD-24`. |
| `5` | `0x0020` | `ALT_REC12` | Alternate Record 1/2 parameter (`param_id=6`, ACQM `$F3E4`). |
| `8..6` | `0x01C0` | `ATTEN_INDEX` | 3-bit head attenuation index `(cap & 0x01C0) >> 6` indexing ACQM ROM table `$F2FE`: `0→1×`, `1→2×`, `2→5×`, `3→10×`, `4→20×`, `5→50×`, `6→100×`, `7→invalid (0xFFFF)`. Used at ACQM `$8ECB` and `$9A76` to scale vertical sensitivity. All 5 dumps have `0` (`1×`). |
| `9` | `0x0200` | `ALT_GROUP_0200` | Alternate parameter group: `param_id=7` (Rec 0/4) and `param_id=8` (Rec 1/2), ACQM `$F3E9`. |
| `10` | `0x0400` | `ALT_GROUP_0400` | Alternate parameter group: `param_id=9` (Rec 7/8) and `param_id=10` (Rec 5/6), ACQM `$F3EE`. |
| `11` | `0x0800` | `TBC_BIT11` | Tested by TBC `acq_mcu_sync_d42e0` (`mcu_acq_main.c:9797`, big-endian mask `0x0008`). |
| `12` | `0x1000` | `ALT_PARAM11` | Alternate Rec 0/4 parameter (`param_id=11`, ACQM `$F3F3`); tested by TBC as big-endian `0x0110` (`0x1001`, `ipc_handlers.c:2816`). |
| `13` | `0x2000` | `ALT_PARAM12` | Alternate Rec 0/4 parameter (`param_id=12`, ACQM `$F3F8`); tested by TBC as big-endian `0x0120` (`0x2001`, `ipc_handlers.c:1456`, `mcu_acq_main.c:9623`). |
| `15..14` | `0xC000` | `RESERVED` | Unused (`0` in all known dumps). |

---

## 4. Calibration / Control Record Format

ACQM Bank 0 ROM table `$F3FD` (9 words: `1, 1, 1, 0, 1, 0, 0, 0, 0`) defines whether each of the 9 records is a **7-word dual-mode record** (`tek_head_rec7_t`) or a **5-word single-mode record** (`tek_head_rec5_t`):

| Offset (Words) | Offset (Bytes) | Type | Field | Description |
|---:|---:|---|---|---|
| `+0` | `+0x00` | `int16_t` | `min_limit` | Display/UI minimum limit (`-100 = 0xFF9C` for Loop Gain/Delay/Blowby/Offset; `0 = 0x0000` for TDR Amplitude) |
| `+1` | `+0x02` | `int16_t` | `max_limit` | Display/UI maximum limit (`+100 = 0x0064`) |
| `+2` | `+0x04` | `uint16_t` | `scale_unit` | **High byte** (`bits 15..8`): signed `int8_t` decimal scale exponent (`0` on all 5 electrical heads; `-6..0` supported by TBC `acq_acq_sweep_c9c2b` at `0xC9C2B`). **Low byte** (`bits 7..0`): ASCII unit character (`0x25 = '%'`). |
| `+3` | `+0x06` | `uint16_t` | `factory_0` | Factory default DAC value 0 (Loop Gain Smoothing OFF, TDR Positive step, or single-mode default). Loaded when `use_factory=1` (`ipc_cmd_0F @ $B35E`). |
| `+4` | `+0x08` | `uint16_t` | `cal_0` | Current/calibrated DAC value 0. Loaded at boot (`init_meas_defaults @ $8F61`) and updated in EEPROM by calibration write-back (`$B855`). |
| `+5` *(rec7)* | `+0x0A` | `uint16_t` | `factory_1` | Factory default DAC value 1 (Loop Gain Smoothing ON, or TDR Negative step). |
| `+6` *(rec7)* | `+0x0C` | `uint16_t` | `cal_1` | Current/calibrated DAC value 1. |

### Mode Switching in ACQM Firmware
* **Loop Gain (Records 0 & 4, 12-bit DAC `$7010`):** `ipc_cmd_1F` (`$A64B`) toggles head Smoothing (`ch_config.flags bit 2 = 0x04` and `U1500` Head Digital Control `$7008` bit `0x01 << head`) and reloads `$7010` from `cal_0` (Smoothing OFF) or `cal_1` (Smoothing ON) for both channels of the head.
* **TDR Amplitude (Records 1 & 2, 8-bit DAC `$741C`, `U1000`):** `init_meas_defaults` (`$9078`) initializes `$741C` to `0x80` (0 V / TDR OFF). `ipc_cmd_11` (`$A741`, TDR ON/OFF) and `ipc_cmd_12` (`$A80A`, TDR Polarity) select `cal_0` (positive step, `> 0x80`) or `cal_1` (negative step, `< 0x80`).
* **Blowby (Records 5 & 6, 8-bit DAC `$7404`, `U1101`):** Note that Subchannel 1 is stored in **Record 5** and Subchannel 0 in **Record 6** (verified in ACQM tuple table `$F388` and `init_meas_defaults` `$8FEA..$900E`).

---

## 5. Checksum Algorithm

Verified in ACQM Bank 0 `validate_head_eeprom` (`$B194..$B1CB`), ACQM Bank 0 checksum writer (`$B811..$B854` and `$B8E8..$B93C`), and ACQM Bank 1 EEPROM display exerciser (`$F94F..$F995`):

```c
uint16_t sum = 0;
for (int i = 0; i < 63; i++) {
    sum = (uint16_t)(sum + words[i]);
}
uint16_t expected_word63 = (uint16_t)(~sum + 1u); // two's complement: (-sum) & 0xFFFF
bool valid = ((uint16_t)(sum + words[63]) == 0u);
```

Because the 10 padding words in the 74-word ACQM mailbox cache are zero, ACQM's `validate_head_eeprom` simply sums all `0x4A` (74) 16-bit words and checks `sum == 0` (`0` = OK, `1` = checksum error).

---

## 6. Firmware Cross-References

* **ACQM Bank 0 (`re/acqm/disasm/bank0_cal_eeprom_crt_data.asm`):**
  * `$AFA5` (`read_all_head_eeproms`): Reads both heads into `$2A66`/`$2AFA`, checks `w0 != 0x0000 && w0 != 0xFFFF`, checks `"SHS-"` simulator prefix at `$F41F` (sets `$40DA[head]`).
  * `$B087` (`validate_head_eeprom`): Expands 64-word EEPROM to 74-word cache using `$F3FD`, verifies 16-bit two's-complement checksum.
  * `$B1CF` (`ipc_cmd_24_run_cal`): Builds 35-word (`0x23`) capability + up to 5 parameter descriptors message for TBC/EXP using `$F3D0..$F3FC` and `$F388..$F3CF`.
  * `$B36E` / `$B5FC` (`load_head_cal_params`): Loads calibrated (`cal_0/1`) or factory (`factory_0/1`) values into active DACs and RAM shadows (`$4184`, `$41FE`, `$420F`, `$4269`).
  * `$B855` / `$B8E8` / `$B93D` / `$B9BE`: Writes updated calibration constants back to EEPROM and recomputes Word 63 checksum.
  * `$F2FE`: Attenuation factor lookup table `{1, 2, 5, 10, 20, 50, 100, -1}`.
* **ACQM Bank 0 (`re/acqm/disasm/bank0_drivers_isr_ipc.asm`):**
  * `$8962..$89DF`: Hot-plug detection polls serial number words `59..62` (`0x3B..0x3E`) against cached `$2A66 + 0x8A`.
  * `$8F61` (`init_meas_defaults`): Loads all 9 records into hardware DACs (`$7010`, `$7402`, `$7404`, `$7408`, `$741C`).
* **TBC (`re/tbc/src/ipc_handlers.c`, `mcu_acq_main.c`):**
  * `ipc_head_cal_cde81` (`0xCDE81`): Maps packed EEPROM word index `0..63` to 74-word ACQM mailbox offset.
  * `acq_acq_sweep_c9c2b` (`0xC9C2B`): Reads `scale_unit` exponent (`+0x2A6E`) and `max_limit` (`+0x2A6C`) from Record 0/4.
* **EXP (`re/exp/src/common/error_and_param_tables.c`, `re/exp/src/bank0/menus_tdr_storage.c`):**
  * Parameter labels (`0xE348D..0xE34B6`): `"Blowby"`, `"Offset Null"`, `"TDR amplitude"`, `"Loopgain"`, `"TDR Delay"`.

---

## 7. Decoded Comparison of All Dumps in `raw/heads/`

All 5 dumps pass the 16-bit two's-complement checksum (`sum(w[0..63]) & 0xFFFF == 0x0000`).

| File | Model | Serial | Ch | `ch0_cap` | `ch1_cap` | Atten | Word 63 (CkSum) | Status |
|---|---|---|---:|---:|---:|---:|---:|---|
| `Tek_SD20_B010594.bin` | `SD-20` | `B010594` | 1 | `0x0009` | `0x0000` | 1× | `0x0D66` | **PASS** |
| `Tek_SD22_B010254.bin` | `SD-22` | `B010254` | 2 | `0x0001` | `0x0001` | 1× | `0x19E8` | **PASS** |
| `Tek_SD24_B022902.bin` | `SD-24` | `B022902` | 2 | `0x001D` | `0x001D` | 1× | `0x0735` | **PASS** |
| `Tek_SD26_B022381.bin` | `SD-26` | `B022381` | 2 | `0x0001` | `0x0001` | 1× | `0x13C4` | **PASS** |
| `Tek_SD32_B010122.bin` | `SD-32` | `B010122` | 1 | `0x0001` | `0x0000` | 1× | `0x11FD` | **PASS** |

### Active Calibration Constants (`factory / calibrated`)

| Head | Loop Gain Ch1 (`$7010`) Norm / Smooth | Loop Gain Ch2 (`$7010`) Norm / Smooth | Blowby Ch1 (`$7404`) | Blowby Ch2 (`$7404`) | TDR Amp Ch1 (`$741C`) + / − | TDR Amp Ch2 (`$741C`) + / − | TDR Delay (`$7402`) |
|---|---|---|---|---|---|---|---|
| **SD-20** | `0x0615/0x03D8` ; `0x0612/0x0612` | *(unused)* | `0x5C/0x5C` | *(unused)* | *(unused)* | *(unused)* | *(unused)* |
| **SD-22** | `0x06CE/0x0691` ; `0x06C8/0x0689` | `0x0529/0x0529` ; `0x0525/0x0525` | `0x50/0x44` | `0x48/0x50` | *(unused)* | *(unused)* | *(unused)* |
| **SD-24** | `0x06EA/0x06F0` ; `0x06E3/0x06EB` | `0x076C/0x0774` ; `0x076A/0x076F` | `0x7D/0x20` | `0x7D/0x7D` | `0xEA/0xEA` ; `0x17/0x18` | `0xE9/0xE9` ; `0x16/0x17` | `0x80/0x84` |
| **SD-26** | `0x0760/0x075C` ; `0x075F/0x075B` | `0x052E/0x04FF` ; `0x052E/0x04FE` | `0x6F/0x72` | `0x70/0x77` | *(unused)* | *(unused)* | *(unused)* |
| **SD-32** | `0x0562/0x0576` ; `0x055B/0x056F` | *(unused)* | `0x4F/0x4F` | *(unused)* | *(unused)* | *(unused)* | *(unused)* |

### Factory Template Placeholders (Unused Records)
Records that are inactive for a given head retain identical Tektronix factory template placeholder values across all dumps:
* **Record 1 (unused TDR Amp Ch 1 on SD-20/22/26/32):** `0x00F0 / 0x00E8`, `0x000F / 0x001B`
* **Record 2 (unused TDR Amp Ch 2 on SD-20/22/26/32):** `0x00F0 / 0x00EC`, `0x000F / 0x0017`
* **Record 3 (TDR Delay default):** `0x0080 / 0x0084`
* **Record 4 (unused Loop Gain Ch 2 on 1-ch SD-20/32):** `0x0800 / 0x0810`, `0x0A00 / 0x0A10`
* **Record 5 (unused Blowby Ch 2 on 1-ch SD-20/32):** `0x0080 / 0x0086`
* **Record 7 (unused Offset Null Ch 1 on all 5 heads):** `0x0080 / 0x008A`
* **Record 8 (unused Offset Null Ch 2 on all 5 heads):** `0x0080 / 0x008C`

---

## 8. Tools & Files in `re/heads/`

* [`head_eeprom.h`](file:///home/yukidama/github/iiboi-fwre/re/heads/head_eeprom.h) — C11 header defining packed 64-word EEPROM structs, 74-word ACQM cache structs, capability bitmasks, parameter IDs, static size assertions, and checksum verifier.
* [`decode_heads.py`](file:///home/yukidama/github/iiboi-fwre/re/heads/decode_heads.py) — Python 3 decoder and checksum verifier; reads `raw/heads/*.bin` and writes `re/heads/decoded.json`.
* [`decoded.json`](file:///home/yukidama/github/iiboi-fwre/re/heads/decoded.json) — Machine-readable decode and checksum verification output for all 5 dumps.

```bash
python3 re/heads/decode_heads.py
gcc -fsyntax-only -Wall -Wextra -std=c11 -x c re/heads/head_eeprom.h
```
