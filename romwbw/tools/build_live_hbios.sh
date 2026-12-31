#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
ROMWBW_SRC=${ROMWBW_SRC:-/mnt/GitHub/RomWBW}
ROMWBW=${ROMWBW:-/home/miguel/xcpm-romwbw/romwbw-live-wt}
if [ ! -d "$ROMWBW/Source/HBIOS" ]; then
	git -C "$ROMWBW_SRC" worktree add --detach "$ROMWBW" master
fi
if [ ! -e "$ROMWBW/Tools/Linux" ]; then
	ln -s "$ROMWBW_SRC/Tools/Linux" "$ROMWBW/Tools/Linux"
fi
for f in "$ROMWBW_SRC"/Source/Fonts/font*.bin; do
	[ -e "$f" ] || continue
	base=$(basename "$f")
	[ -e "$ROMWBW/Source/Fonts/$base" ] || cp "$f" "$ROMWBW/Source/Fonts/$base"
	asm="${base%.bin}.asm"
	if [ ! -e "$ROMWBW/Source/Fonts/$asm" ] && [ -e "$ROMWBW_SRC/Source/Fonts/$asm" ]; then
		cp "$ROMWBW_SRC/Source/Fonts/$asm" "$ROMWBW/Source/Fonts/$asm"
	fi
done
cp config/SCZ180_sc503_live.asm "$ROMWBW/Source/HBIOS/Config/"
if [ ! -f "$ROMWBW/Source/ZSDOS/zsys_wbw.bin" ]; then
	cp "$ROMWBW_SRC/Source/ZSDOS/zsys_wbw.bin" "$ROMWBW/Source/ZSDOS/"
fi
make -C "$ROMWBW/Source/Fonts"
make -C "$ROMWBW/Source/HBIOS" ROM=SCZ180_sc503_live clean
make -C "$ROMWBW/Source/HBIOS" ROM=SCZ180_sc503_live SCZ180_sc503_live.com
cp "$ROMWBW/Source/HBIOS/SCZ180_sc503_live.com" base/
