; ROM OS image entered by RomWBW's Z-System menu entry. The stock
; Z-System image is replaced by this loader and XCPM's common part.
	include	"hw.inc"
	include	"layout.inc"
	ifdef	SC503APP
KERNEL_ROM_BANK	equ	BANK_SYS
	include	"app.inc"
	else
KERNEL_ROM_BANK	equ	2
	endif
	org	0D000h
	block	0EA00h-$,0
xstart:	di
	ld	sp,STKTOP
	ifdef	SC503APP
	; Kernel part A is already at 0x1000 in BANK_SYS (BID_AUX). Copy
	; part B from KERNEL_SRC in BID_AUX to 0x2000 to complete it.
	ld	b,BF_SYSSETCPY
	ld	d,BANK_SYS
	ld	e,BANK_SYS
	ld	hl,KERNEL_SIZE-1000h
	call	HB_INVOKE
	ld	hl,KERNEL_SRC
	ld	de,02000h
	ld	b,BF_SYSBNKCPY
	call	HB_INVOKE
	else
	ld	b,BF_SYSSETCPY
	ld	d,BANK_SYS
	ld	e,KERNEL_ROM_BANK
	ld	hl,KERNEL_SIZE
	call	HB_INVOKE
	ld	hl,0
	ld	de,1000h
	ld	b,BF_SYSBNKCPY
	call	HB_INVOKE
	endif
	ld	a,BANK_SYS
	BANKSET
	jp	cold
	assert	$ <= 0FE00h
