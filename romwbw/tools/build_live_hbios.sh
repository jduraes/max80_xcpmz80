#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
ROMWBW=${ROMWBW:-../../RomWBW}
cp config/SCZ180_sc503_live.asm "$ROMWBW/Source/HBIOS/Config/"
python3 - "$ROMWBW" <<'PY'
import sys
from pathlib import Path
root = Path(sys.argv[1])
stock = Path("base/SCZ180_sc503_std.com").read_bytes()
(root / "Source/ZSDOS/zsys_wbw.bin").write_bytes(stock[-0x3000:])
PY
make -C "$ROMWBW/Tools/unix" -j2 all
make -C "$ROMWBW/Source/Fonts"
make -C "$ROMWBW/Source/HBIOS" ROM=SCZ180_sc503_live clean
make -C "$ROMWBW/Source/HBIOS" ROM=SCZ180_sc503_live SCZ180_sc503_live.com
cp "$ROMWBW/Source/HBIOS/SCZ180_sc503_live.com" base/
