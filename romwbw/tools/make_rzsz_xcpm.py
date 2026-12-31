#!/usr/bin/env python3
"""Build XCPM-compatible RZ.COM or SZ.COM from RomWBW's builds.

RomWBW RZ and SZ check the WBWSTAMP marker ('W', ~'W') at 0040h/0041h. XCPM's
page zero uses 0040h for RSXSTUB (CALL 0005h / JP rsxret), so that check
fails on XCPM. Skip only the two JR NZ branches on the stamp check; their
HBIOS SYSGET CIOFN checks and FastPath I/O remain intact.
"""
import argparse
from pathlib import Path

PATTERN = bytes.fromhex("2140007efe5720"[:12])  # 21 40 00 7e fe 57


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("src", type=Path)
    ap.add_argument("dst", type=Path)
    args = ap.parse_args()
    data = bytearray(args.src.read_bytes())
    i = data.find(PATTERN)
    if i < 0:
        raise SystemExit("WBWSTAMP check pattern not found in " + str(args.src))
    for off in (i + 6, i + 12):
        if data[off] != 0x20:
            raise SystemExit(f"expected JR NZ at file offset {off}")
        data[off] = 0x00
        data[off + 1] = 0x00
    args.dst.write_bytes(data)
    print(f"wrote {args.dst} ({len(data)} bytes, stamp branch offsets {i + 6}, {i + 12})")


if __name__ == "__main__":
    main()
