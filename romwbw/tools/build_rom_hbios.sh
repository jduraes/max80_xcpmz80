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
for extra in RomDsk/rom0_wbw.dat RomDsk/rom128_wbw.dat RomDsk/rom256_wbw.dat RomDsk/rom384_wbw.dat RomDsk/rom896_wbw.dat Forth/camel80.bin TastyBasic/src/tastybasic.bin ZSDOS/zsys_wbw.bin CPM22/cpm_wbw.bin HBIOS/netboot-mt.mod; do
	if [ -e "$ROMWBW_SRC/Source/$extra" ] && [ ! -e "$ROMWBW/Source/$extra" ]; then
		cp "$ROMWBW_SRC/Source/$extra" "$ROMWBW/Source/$extra"
	fi
done
cp config/SCZ180_sc503_xcpm.asm "$ROMWBW/Source/HBIOS/Config/"
make -C "$ROMWBW/Source/Fonts"
make -C "$ROMWBW/Source/HBIOS" ROM=SCZ180_sc503_xcpm clean
make -C "$ROMWBW/Source/HBIOS" ROM=SCZ180_sc503_xcpm SCZ180_sc503_xcpm.rom
cp "$ROMWBW/Source/HBIOS/SCZ180_sc503_xcpm.rom" base/SCZ180_sc503_xcpm.rom
