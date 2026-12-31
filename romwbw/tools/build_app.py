#!/usr/bin/env python3
import struct
import sys
from pathlib import Path

# HBIOS APPBOOT copies 0x8000 bytes starting at HB_END (0x4028) into BID_AUX
# (BANK_SYS, 8Dh) at offset 0. romldr occupies BID_AUX:0x0000-0x0FFF, and its
# Z entry loads 0x2E00 bytes from BID_AUX:0x2000 to 0xD000 and enters at 0xEA00.
# loader.bin holds common at 0xDF00 and xstart at 0xEA00, so BID_AUX:0x2F00-0x3A2C
# must not carry kernel bytes. Kernel part A (0x1000 bytes) goes in the unused
# BID_AUX:0x1000-0x1FFF slot (already at its runtime address 0x1000 in BANK_SYS);
# kernel part B goes at BID_AUX:0x3B00 and is copied to 0x2000 by xstart.
PARTB_AUX = 0x3B00

if sys.argv[1] == "--inc":
    inc_path = Path(sys.argv[3])
    inc_path.parent.mkdir(parents=True, exist_ok=True)
    inc_path.write_text("KERNEL_SRC\tequ\t0%04Xh\n" % PARTB_AUX)
    raise SystemExit

stock_path, kernel_path, loader_path, inc_path, output_path = map(Path, sys.argv[1:6])
stock = stock_path.read_bytes()
assert len(stock) >= 0x5000
hbios = stock[:-0x5000]
romldr = bytearray(stock[-0x5000:-0x4000])
assert len(romldr) == 0x1000

pattern = b"\x00\x5a\xff\xff\x00\x20\x00\xd0\x00\x2e"
assert romldr.count(pattern) == 1
start = romldr.index(pattern) + len(pattern)
romldr[start:start + 2] = struct.pack("<H", 0xEA00)

kernel = kernel_path.read_bytes()
common = (loader_path.parent.parent / "sc503" / "common.bin").read_bytes()
loader = bytearray(loader_path.read_bytes())
assert len(common) <= 0xEA00 - 0xDF00
assert 0xF00 + len(common) <= len(loader)
loader[0xF00:0xF00 + len(common)] = common
loader = bytes(loader)
assert len(loader) <= PARTB_AUX - 0x2000
part_a = kernel[:0x1000]
part_b = kernel[0x1000:]
assert PARTB_AUX + len(part_b) <= 0x8000

payload = (romldr.ljust(0x1000, b"\0") + part_a + loader).ljust(PARTB_AUX, b"\0") + part_b
assert len(payload) <= 0x8000
inc_path.write_text("KERNEL_SRC\tequ\t0%04Xh\n" % PARTB_AUX)
output_path.write_bytes(hbios + payload)
