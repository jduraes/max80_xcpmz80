#!/usr/bin/env python3
import struct
import sys
from pathlib import Path

if sys.argv[1] == "--inc":
    stock_path, inc_path = map(Path, sys.argv[2:4])
    stock = stock_path.read_bytes()
    assert len(stock) >= 0x5000
    kernel_src = 0x100 + len(stock) - 0x5000 + 0x4000
    inc_path.parent.mkdir(parents=True, exist_ok=True)
    inc_path.write_text("KERNEL_SRC\tequ\t0%04Xh\n" % kernel_src)
    raise SystemExit

stock_path, kernel_path, loader_path, inc_path, output_path = map(Path, sys.argv[1:6])
stock = stock_path.read_bytes()
assert len(stock) >= 0x5000
hbios = stock[:-0x5000]
romldr = bytearray(stock[-0x5000:-0x4000])

pattern = b"\x00\x5a\xff\xff\x00\x20\x00\xd0\x00\x2e"
assert romldr.count(pattern) == 1
start = romldr.index(pattern) + len(pattern)
romldr[start:start + 2] = struct.pack("<H", 0xEA00)

kernel = kernel_path.read_bytes()
loader = loader_path.read_bytes()
assert len(loader) <= 0x3000
payload = romldr.ljust(0x1000, b"\0") + loader.ljust(0x3000, b"\0")
kernel_src = 0x100 + len(hbios) + len(payload)
inc_path.write_text("KERNEL_SRC\tequ\t0%04Xh\n" % kernel_src)
output_path.write_bytes(hbios + payload + kernel)
