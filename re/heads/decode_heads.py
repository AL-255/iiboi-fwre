#!/usr/bin/env python3
"""
Tektronix 11801 / CSA803 Sampling Head NMC9346 EEPROM Decoder & Verifier.

Parses all 128-byte (64 x 16-bit word) sampling head EEPROM dumps in
`raw/heads/*.bin`, verifies the 16-bit two's-complement word checksum used by
ACQM Bank 0 `validate_head_eeprom` ($B087..$B1CB), decodes all capability
bitfields, all 9 calibration/control records, and the ASCII model/serial
strings, and writes the structured result to `re/heads/decoded.json`.
"""

from __future__ import annotations

import json
import struct
import sys
from pathlib import Path
from typing import Any

REPO_ROOT = Path(__file__).resolve().parents[2]
RAW_HEADS_DIR = REPO_ROOT / "raw" / "heads"
OUTPUT_JSON = Path(__file__).resolve().parent / "decoded.json"

# ACQM Bank 0 ROM table $F2FE: 3-bit attenuation index (bits 8..6) -> multiplier
ATTEN_TABLE: tuple[int | None, ...] = (1, 2, 5, 10, 20, 50, 100, None)

# Capability bit definitions (EEPROM Words 0 & 1)
CAP_BITS: tuple[tuple[int, str], ...] = (
    (0x0001, "CH_PRESENT"),
    (0x0002, "OFFSET_NULL"),
    (0x0004, "TDR_GEN"),
    (0x0008, "TDR_OR_LOOP"),
    (0x0010, "TDR_DELAY"),
    (0x0020, "ALT_REC12"),
    (0x0200, "ALT_GROUP_0200"),
    (0x0400, "ALT_GROUP_0400"),
    (0x0800, "TBC_BIT11"),
    (0x1000, "ALT_PARAM11"),
    (0x2000, "ALT_PARAM12"),
    (0x4000, "RESERVED_14"),
    (0x8000, "RESERVED_15"),
)

# 9 calibration/control records matching ACQM $F3FD (7-word vs 5-word) & $F3D0/$F388
RECORD_SPECS: tuple[dict[str, Any], ...] = (
    {
        "index": 0,
        "name": "loop_gain_ch0",
        "label": "Loop Gain (Ch 1)",
        "start_word": 2,
        "word_count": 7,
        "acqm_offset": 0x04,
        "subchannel": 0,
        "param_id": 1,
        "dac_reg": "0x7010",
        "dac_bits": 12,
        "cap_mask": 0x0001,
        "mode_labels": ("normal", "smoothing"),
    },
    {
        "index": 1,
        "name": "tdr_amp_ch0",
        "label": "TDR Amplitude (Ch 1)",
        "start_word": 9,
        "word_count": 7,
        "acqm_offset": 0x12,
        "subchannel": 0,
        "param_id": 4,
        "dac_reg": "0x741C",
        "dac_bits": 8,
        "cap_mask": 0x000C,
        "mode_labels": ("positive", "negative"),
    },
    {
        "index": 2,
        "name": "tdr_amp_ch1",
        "label": "TDR Amplitude (Ch 2)",
        "start_word": 16,
        "word_count": 7,
        "acqm_offset": 0x20,
        "subchannel": 1,
        "param_id": 4,
        "dac_reg": "0x741C",
        "dac_bits": 8,
        "cap_mask": 0x000C,
        "mode_labels": ("positive", "negative"),
    },
    {
        "index": 3,
        "name": "tdr_delay",
        "label": "TDR Delay (Shared)",
        "start_word": 23,
        "word_count": 5,
        "acqm_offset": 0x2E,
        "subchannel": "shared",
        "param_id": 5,
        "dac_reg": "0x7402",
        "dac_bits": 8,
        "cap_mask": 0x0010,
        "mode_labels": ("delay",),
    },
    {
        "index": 4,
        "name": "loop_gain_ch1",
        "label": "Loop Gain (Ch 2)",
        "start_word": 28,
        "word_count": 7,
        "acqm_offset": 0x3C,
        "subchannel": 1,
        "param_id": 1,
        "dac_reg": "0x7010",
        "dac_bits": 12,
        "cap_mask": 0x0001,
        "mode_labels": ("normal", "smoothing"),
    },
    {
        "index": 5,
        "name": "blowby_ch1",
        "label": "Blowby (Ch 2)",
        "start_word": 35,
        "word_count": 5,
        "acqm_offset": 0x4A,
        "subchannel": 1,
        "param_id": 2,
        "dac_reg": "0x7404",
        "dac_bits": 8,
        "cap_mask": 0x0001,
        "mode_labels": ("blowby",),
    },
    {
        "index": 6,
        "name": "blowby_ch0",
        "label": "Blowby (Ch 1)",
        "start_word": 40,
        "word_count": 5,
        "acqm_offset": 0x58,
        "subchannel": 0,
        "param_id": 2,
        "dac_reg": "0x7404",
        "dac_bits": 8,
        "cap_mask": 0x0001,
        "mode_labels": ("blowby",),
    },
    {
        "index": 7,
        "name": "offset_null_ch0",
        "label": "Offset Null (Ch 1)",
        "start_word": 45,
        "word_count": 5,
        "acqm_offset": 0x66,
        "subchannel": 0,
        "param_id": 3,
        "dac_reg": "0x7408",
        "dac_bits": 8,
        "cap_mask": 0x0002,
        "mode_labels": ("offset_null",),
    },
    {
        "index": 8,
        "name": "offset_null_ch1",
        "label": "Offset Null (Ch 2)",
        "start_word": 50,
        "word_count": 5,
        "acqm_offset": 0x74,
        "subchannel": 1,
        "param_id": 3,
        "dac_reg": "0x7408",
        "dac_bits": 8,
        "cap_mask": 0x0002,
        "mode_labels": ("offset_null",),
    },
)


def to_int16(val: int) -> int:
    return val - 0x10000 if val >= 0x8000 else val


def to_int8(val: int) -> int:
    return val - 0x100 if val >= 0x80 else val


def decode_ascii_words(words: tuple[int, ...]) -> str:
    chars = bytearray()
    for w in words:
        chars.append((w >> 8) & 0xFF)
        chars.append(w & 0xFF)
    return chars.decode("ascii", errors="replace")


def decode_capabilities(cap: int) -> dict[str, Any]:
    atten_idx = (cap >> 6) & 0x07
    flags = [name for mask, name in CAP_BITS if cap & mask]
    return {
        "raw": f"0x{cap:04X}",
        "raw_int": cap,
        "present": bool(cap & 0x0001),
        "flags": flags,
        "attenuation_index": atten_idx,
        "attenuation_factor": ATTEN_TABLE[atten_idx],
    }


def record_is_active(spec: dict[str, Any], ch0_cap: int, ch1_cap: int) -> bool:
    mask = spec["cap_mask"]
    subch = spec["subchannel"]
    if subch == 0:
        return (ch0_cap & mask) == mask
    if subch == 1:
        return (ch1_cap & mask) == mask
    return ((ch0_cap & mask) == mask) or ((ch1_cap & mask) == mask)


def decode_record(words: tuple[int, ...], spec: dict[str, Any], ch0_cap: int, ch1_cap: int) -> dict[str, Any]:
    start = spec["start_word"]
    count = spec["word_count"]
    rec_words = words[start : start + count]

    min_limit = to_int16(rec_words[0])
    max_limit = to_int16(rec_words[1])
    scale_unit = rec_words[2]
    scale_exp = to_int8((scale_unit >> 8) & 0xFF)
    unit_byte = scale_unit & 0xFF
    unit_char = chr(unit_byte) if 0x20 <= unit_byte <= 0x7E else f"\\x{unit_byte:02x}"

    entry: dict[str, Any] = {
        "index": spec["index"],
        "name": spec["name"],
        "label": spec["label"],
        "eeprom_words": f"{start}..{start + count - 1}",
        "eeprom_byte_offset": f"0x{start * 2:02X}",
        "acqm_cache_offset": f"0x{spec['acqm_offset']:02X}",
        "word_count": count,
        "subchannel": spec["subchannel"],
        "param_id": spec["param_id"],
        "dac_reg": spec["dac_reg"],
        "dac_bits": spec["dac_bits"],
        "active": record_is_active(spec, ch0_cap, ch1_cap),
        "min_limit": min_limit,
        "max_limit": max_limit,
        "scale_exponent": scale_exp,
        "unit": unit_char,
        "scale_unit_raw": f"0x{scale_unit:04X}",
    }

    if count == 7:
        m0, m1 = spec["mode_labels"]
        entry["values"] = {
            m0: {
                "factory": rec_words[3],
                "factory_hex": f"0x{rec_words[3]:04X}",
                "calibrated": rec_words[4],
                "calibrated_hex": f"0x{rec_words[4]:04X}",
            },
            m1: {
                "factory": rec_words[5],
                "factory_hex": f"0x{rec_words[5]:04X}",
                "calibrated": rec_words[6],
                "calibrated_hex": f"0x{rec_words[6]:04X}",
            },
        }
    else:
        (m0,) = spec["mode_labels"]
        entry["values"] = {
            m0: {
                "factory": rec_words[3],
                "factory_hex": f"0x{rec_words[3]:04X}",
                "calibrated": rec_words[4],
                "calibrated_hex": f"0x{rec_words[4]:04X}",
            }
        }

    return entry


def decode_head_file(path: Path) -> dict[str, Any]:
    raw = path.read_bytes()
    if len(raw) != 128:
        raise ValueError(f"{path.name}: expected 128 bytes (NMC9346), got {len(raw)}")

    words = struct.unpack("<64H", raw)
    ch0_cap, ch1_cap = words[0], words[1]

    model_raw = decode_ascii_words(words[55:59])
    serial_raw = decode_ascii_words(words[59:63])
    stored_cksum = words[63]
    sum_0_62 = sum(words[:63]) & 0xFFFF
    expected_cksum = (-sum_0_62) & 0xFFFF
    sum_all_64 = (sum_0_62 + stored_cksum) & 0xFFFF
    checksum_valid = sum_all_64 == 0

    ch_count = (1 if (ch0_cap & 0x0001) else 0) + (1 if (ch1_cap & 0x0001) else 0)
    records = [decode_record(words, spec, ch0_cap, ch1_cap) for spec in RECORD_SPECS]

    return {
        "file": path.name,
        "size_bytes": len(raw),
        "word_endianness_in_file": "little-endian (<64H)",
        "model": model_raw.strip(),
        "model_raw": model_raw,
        "serial": serial_raw.strip(),
        "serial_raw": serial_raw,
        "is_shs_simulator": model_raw.startswith("SHS-"),
        "channel_count": ch_count,
        "channels": {
            "ch0": decode_capabilities(ch0_cap),
            "ch1": decode_capabilities(ch1_cap),
        },
        "checksum": {
            "stored": f"0x{stored_cksum:04X}",
            "expected": f"0x{expected_cksum:04X}",
            "sum_words_0_62": f"0x{sum_0_62:04X}",
            "sum_all_64_words": f"0x{sum_all_64:04X}",
            "valid": checksum_valid,
        },
        "records": records,
        "raw_words_hex": [f"0x{w:04X}" for w in words],
    }


def main() -> int:
    bin_files = sorted(RAW_HEADS_DIR.glob("*.bin"))
    if not bin_files:
        print(f"ERROR: No .bin files found in {RAW_HEADS_DIR}", file=sys.stderr)
        return 1

    decoded_heads = [decode_head_file(p) for p in bin_files]
    all_valid = all(h["checksum"]["valid"] for h in decoded_heads)

    payload = {
        "format": "Tektronix 11801 / CSA803 Sampling Head NMC9346 EEPROM (64 x 16-bit words)",
        "checksum_algorithm": "16-bit modular two's-complement word sum: sum(words[0..63]) & 0xFFFF == 0",
        "file_count": len(decoded_heads),
        "all_checksums_valid": all_valid,
        "heads": decoded_heads,
    }
    OUTPUT_JSON.write_text(json.dumps(payload, indent=2) + "\n", encoding="utf-8")

    print(f"Decoded {len(decoded_heads)} sampling head EEPROMs -> {OUTPUT_JSON.relative_to(REPO_ROOT)}")
    print(f"{'File':<24} {'Model':<8} {'Serial':<9} {'Ch':<3} {'Ch0Cap':<8} {'Ch1Cap':<8} {'CkSum':<8} {'Status'}")
    print("-" * 82)
    for h in decoded_heads:
        ck = h["checksum"]
        status = "OK" if ck["valid"] else f"FAIL (exp {ck['expected']})"
        print(
            f"{h['file']:<24} {h['model']:<8} {h['serial']:<9} {h['channel_count']:<3} "
            f"{h['channels']['ch0']['raw']:<8} {h['channels']['ch1']['raw']:<8} "
            f"{ck['stored']:<8} {status}"
        )

    return 0 if all_valid else 2


if __name__ == "__main__":
    raise SystemExit(main())
