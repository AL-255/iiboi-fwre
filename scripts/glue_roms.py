#!/usr/bin/env python3
"""
Verify and glue Tektronix 11801 raw EPROM dumps into contiguous per-processor
firmware images ready for reverse engineering.

Header format verified from Executive POST code (e1d4:0000, e1d4:0092, e1d4:012e, e201:0004):
  [0..1] : Big-endian 16-bit ones'-complement Fletcher checksum over bytes [2..65535]
  [2..3] : BCD Tektronix part number (middle 4 digits of 160-XXXX-YY)
  [4..5] : Complement pair (0x00, 0xFF; checked via b[4] ^ b[5] == 0xFF)
  [6]    : Location / bank / bus-lane tag:
             bit 0   : 0 = Even/LSB (D0..D7), 1 = Odd/MSB (D8..D15)
             bit 1   : Executive ROM bank (0 = Bank 0, 1 = Bank 1; selected via I/O port 0x00 bits [3:2])
             bit 3   : 0 = 8-bit bus (ACQM 6809), 1 = 16-bit bus (80186/80286)
             bits 7..5: 128 KiB window within 1 MiB space (0x80->0x80000, 0xA0->0xA0000, 0xC0->0xC0000, 0xE0->0xE0000)
  [7..]  : ASCII copyright string ("Copr. (c)Tek, Inc., ...")
"""

import hashlib
import json
import os
import zlib
from datetime import datetime, timezone

RAW_DIR = "raw"
OUT_DIR = "firmware"


def tek_fletcher16(buf: bytes) -> int:
    """Compute Tektronix 11801 EPROM checksum (matches e201:0004 in EXP ROM)."""
    bl = 0
    bh = 0
    for byte in buf[2:]:
        s = bl + byte
        bl = (s & 0xFF) + (s >> 8)
        bl = (bl & 0xFF) + (bl >> 8)
        s2 = bh + bl
        bh = (s2 & 0xFF) + (s2 >> 8)
        bh = (bh & 0xFF) + (bh >> 8)
    return (bh << 8) | bl


def interleave_16bit(even_bytes: bytes, odd_bytes: bytes) -> bytes:
    """Interleave 8-bit Even (D0..D7) and Odd (D8..D15) EPROMs into 16-bit image."""
    assert len(even_bytes) == len(odd_bytes)
    out = bytearray(len(even_bytes) + len(odd_bytes))
    out[0::2] = even_bytes
    out[1::2] = odd_bytes
    return bytes(out)


def verify_raw_rom(filename: str, expected_b6: int) -> bytes:
    path = os.path.join(RAW_DIR, filename)
    buf = open(path, "rb").read()
    assert len(buf) == 65536, f"{filename}: expected 65536 bytes, got {len(buf)}"

    stored_ck = int.from_bytes(buf[0:2], "big")
    calc_ck = tek_fletcher16(buf)
    assert stored_ck == calc_ck, (
        f"{filename}: Fletcher-16 mismatch (stored=0x{stored_ck:04x}, calc=0x{calc_ck:04x})"
    )

    bcd_pn = buf[2:4].hex()
    expected_pn = filename.split("-")[1]
    assert bcd_pn == expected_pn, f"{filename}: BCD part number {bcd_pn} != {expected_pn}"

    assert (buf[4] ^ buf[5]) == 0xFF, f"{filename}: header bytes [4..5] = {buf[4]:02x} {buf[5]:02x}"
    assert buf[6] == expected_b6, f"{filename}: b[6] = 0x{buf[6]:02x} != expected 0x{expected_b6:02x}"
    return buf


IMAGES = [
    {
        "output": "acqm_6809.bin",
        "subsystem": "ACQM",
        "description": "Acquisition MPU (Board A25)",
        "cpu": "Motorola 6809",
        "data_bus_bits": 8,
        "base_address": "0x0000",
        "end_address": "0xFFFF",
        "reset_vector": "0x82EF (from 0xFFFE..0xFFFF)",
        "segments": [
            {
                "address_range": "0x0000..0xFFFF",
                "mode": "8bit",
                "chip": {"filename": "160-4288-05.bin", "socket": "A25U611", "b6": 0xF0},
            }
        ],
    },
    {
        "output": "dsy_80186.bin",
        "subsystem": "DSY",
        "description": "Display Subsystem",
        "cpu": "Intel 80186",
        "data_bus_bits": 16,
        "base_address": "0xE0000",
        "end_address": "0xFFFFF",
        "reset_vector": "FFC0:0000 (from FFFF:0000)",
        "segments": [
            {
                "address_range": "0xE0000..0xFFFFF",
                "mode": "16bit_interleaved",
                "even_lsb": {"filename": "160-5503-02.bin", "socket": "U612", "b6": 0xF8},
                "odd_msb": {"filename": "160-5502-02.bin", "socket": "U602", "b6": 0xF9},
            }
        ],
    },
    {
        "output": "tbc_80186.bin",
        "subsystem": "TBC",
        "description": "Time Base Controller",
        "cpu": "Intel 80186",
        "data_bus_bits": 16,
        "base_address": "0xC0000",
        "end_address": "0xFFFFF",
        "reset_vector": "FFC0:0000 (from FFFF:0000)",
        "segments": [
            {
                "address_range": "0xC0000..0xDFFFF",
                "mode": "16bit_interleaved",
                "even_lsb": {"filename": "160-4394-05.bin", "socket": "U300", "b6": 0xD8},
                "odd_msb": {"filename": "160-4385-05.bin", "socket": "U310", "b6": 0xD9},
            },
            {
                "address_range": "0xE0000..0xFFFFF",
                "mode": "16bit_interleaved",
                "even_lsb": {"filename": "160-4384-05.bin", "socket": "U400", "b6": 0xF8},
                "odd_msb": {"filename": "160-4386-05.bin", "socket": "U410", "b6": 0xF9},
            },
        ],
    },
    {
        "output": "exp_bank0_80286.bin",
        "subsystem": "EXP",
        "description": "Executive Processor — ROM Bank 0 (I/O port 0x00 bits[3:2] = 0) + common 0xE0000..0xFFFFF",
        "cpu": "Intel 80286 (real mode with external MMU bank switching)",
        "data_bus_bits": 16,
        "bank": 0,
        "base_address": "0x80000",
        "end_address": "0xFFFFF",
        "reset_vector": "E006:0000 (from FFFF:0000)",
        "segments": [
            {
                "address_range": "0x80000..0x9FFFF",
                "mode": "16bit_interleaved",
                "even_lsb": {"filename": "160-6518-02.bin", "socket": "U240 Mem Xpn", "b6": 0x98},
                "odd_msb": {"filename": "160-6517-02.bin", "socket": "U230 Mem Xpn", "b6": 0x99},
            },
            {
                "address_range": "0xA0000..0xBFFFF",
                "mode": "16bit_interleaved",
                "even_lsb": {"filename": "160-5414-04.bin", "socket": "U210 Mem Xpn", "b6": 0xB8},
                "odd_msb": {"filename": "160-5415-04.bin", "socket": "U220 Mem Xpn", "b6": 0xB9},
            },
            {
                "address_range": "0xC0000..0xDFFFF",
                "mode": "16bit_interleaved",
                "even_lsb": {"filename": "160-5481-04.bin", "socket": "U630", "b6": 0xD8},
                "odd_msb": {"filename": "160-5482-04.bin", "socket": "U730", "b6": 0xD9},
            },
            {
                "address_range": "0xE0000..0xFFFFF",
                "mode": "16bit_interleaved",
                "note": "Common boot/kernel window mapped in both Bank 0 and Bank 1",
                "even_lsb": {"filename": "160-5494-04.bin", "socket": "U250", "b6": 0xFA},
                "odd_msb": {"filename": "160-5495-04.bin", "socket": "U240", "b6": 0xFB},
            },
        ],
    },
    {
        "output": "exp_bank1_80286.bin",
        "subsystem": "EXP",
        "description": "Executive Processor — ROM Bank 1 (I/O port 0x00 bits[3:2] = 1) + common 0xE0000..0xFFFFF",
        "cpu": "Intel 80286 (real mode with external MMU bank switching)",
        "data_bus_bits": 16,
        "bank": 1,
        "base_address": "0x80000",
        "end_address": "0xFFFFF",
        "reset_vector": "E006:0000 (from FFFF:0000)",
        "segments": [
            {
                "address_range": "0x80000..0x9FFFF",
                "mode": "16bit_interleaved",
                "even_lsb": {"filename": "160-5483-04.bin", "socket": "U620", "b6": 0x9A},
                "odd_msb": {"filename": "160-5484-04.bin", "socket": "U720", "b6": 0x9B},
            },
            {
                "address_range": "0xA0000..0xBFFFF",
                "mode": "16bit_interleaved",
                "even_lsb": {"filename": "160-5485-04.bin", "socket": "U612", "b6": 0xBA},
                "odd_msb": {"filename": "160-5486-04.bin", "socket": "U712", "b6": 0xBB},
            },
            {
                "address_range": "0xC0000..0xDFFFF",
                "mode": "16bit_interleaved",
                "even_lsb": {"filename": "160-5487-04.bin", "socket": "U600", "b6": 0xDA},
                "odd_msb": {"filename": "160-5620-04.bin", "socket": "U700", "b6": 0xDB},
            },
            {
                "address_range": "0xE0000..0xFFFFF",
                "mode": "16bit_interleaved",
                "note": "Common boot/kernel window mapped in both Bank 0 and Bank 1",
                "even_lsb": {"filename": "160-5494-04.bin", "socket": "U250", "b6": 0xFA},
                "odd_msb": {"filename": "160-5495-04.bin", "socket": "U240", "b6": 0xFB},
            },
        ],
    },
]


def main() -> None:
    os.makedirs(OUT_DIR, exist_ok=True)
    used_raw = set()
    manifest_images = []

    for spec in IMAGES:
        chunks = []
        seg_meta = []
        for seg in spec["segments"]:
            if seg["mode"] == "8bit":
                c = seg["chip"]
                buf = verify_raw_rom(c["filename"], c["b6"])
                used_raw.add(c["filename"])
                chunks.append(buf)
                seg_meta.append({
                    "address_range": seg["address_range"],
                    "mode": seg["mode"],
                    "chip": {**c, "b6": f"0x{c['b6']:02x}", "fletcher16": f"0x{int.from_bytes(buf[0:2], 'big'):04x}"},
                })
            else:
                ev = seg["even_lsb"]
                od = seg["odd_msb"]
                ebuf = verify_raw_rom(ev["filename"], ev["b6"])
                obuf = verify_raw_rom(od["filename"], od["b6"])
                used_raw.add(ev["filename"])
                used_raw.add(od["filename"])
                chunks.append(interleave_16bit(ebuf, obuf))
                entry = {
                    "address_range": seg["address_range"],
                    "mode": seg["mode"],
                    "even_lsb": {**ev, "b6": f"0x{ev['b6']:02x}", "fletcher16": f"0x{int.from_bytes(ebuf[0:2], 'big'):04x}"},
                    "odd_msb": {**od, "b6": f"0x{od['b6']:02x}", "fletcher16": f"0x{int.from_bytes(obuf[0:2], 'big'):04x}"},
                }
                if "note" in seg:
                    entry["note"] = seg["note"]
                seg_meta.append(entry)

        image = b"".join(chunks)
        out_path = os.path.join(OUT_DIR, spec["output"])
        with open(out_path, "wb") as f:
            f.write(image)

        sha256 = hashlib.sha256(image).hexdigest()
        crc32 = f"{zlib.crc32(image) & 0xFFFFFFFF:08x}"
        print(f"OK  {spec['output']:22s} {len(image):7d} B  {spec['base_address']}..{spec['end_address']}  sha256={sha256[:16]}...")

        meta = {k: v for k, v in spec.items() if k != "segments"}
        meta["size_bytes"] = len(image)
        meta["sha256"] = sha256
        meta["crc32"] = crc32
        meta["segments"] = seg_meta
        manifest_images.append(meta)

    raw_manifest = json.load(open(os.path.join(RAW_DIR, "manifest.json")))
    all_raw = {e["filename"] for e in raw_manifest["files"]}
    unused = sorted(all_raw - used_raw)
    assert not unused, f"Unaccounted raw ROMs: {unused}"
    print(f"\nVerified all {len(used_raw)}/{len(all_raw)} raw ROMs (Tektronix Fletcher-16 + BCD P/N + b[6] tag).")

    out_manifest = {
        "instrument": "Tektronix 11801",
        "generated_at": datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ"),
        "raw_rom_count": len(used_raw),
        "images": manifest_images,
    }
    manifest_path = os.path.join(OUT_DIR, "manifest.json")
    with open(manifest_path, "w", encoding="utf-8") as f:
        json.dump(out_manifest, f, indent=2)
        f.write("\n")
    print(f"Wrote {manifest_path}")


if __name__ == "__main__":
    main()
