; Console on RomWBW's current HBIOS serial console. Soroc IQ-120 codes
; from legacy MAX-80 apps are translated to ANSI; native VT100/ANSI
; sequences (ESC [ CSI and other escape sequences) pass straight through.

crtout:	push	af
	push	bc
	push	de
	push	hl
	ld	a,c
	and	7Fh
	ld	c,a
	ld	a,(ESCST)
	or	a
	jp	nz,co_esc
	ld	a,c
	cp	1Bh
	jp	z,co_start
	cp	20h
	jp	c,co_ctl
	ld	a,(CURCOL)
	inc	a
	cp	COLS
	jp	c,co_pcol
	xor	a
co_pcol:ld	(CURCOL),a
co_send:ld	a,c
	call	hbout
co_done:pop	hl
	pop	de
	pop	bc
	pop	af
	ret
co_start:
	ld	a,1
co_state:
	ld	(ESCST),a
	jp	co_done
co_ctl:	cp	0Dh
	jp	z,co_cr
	cp	0Ah
	jp	z,co_send
	cp	08h
	jp	z,co_bs
	cp	09h
	jp	z,co_tab
	cp	07h
	jp	z,co_send
	cp	0Bh
	jp	z,co_up
	cp	0Ch
	jp	z,co_right
	cp	1Ah
	jp	z,co_clear
	cp	1Eh
	jp	z,co_home
	jp	co_done
co_cr:	xor	a
co_cset:ld	(CURCOL),a
	jp	co_send
co_bs:	ld	a,(CURCOL)
	or	a
	jp	z,co_send
	dec	a
	jp	co_cset
co_tab:	ld	a,(CURCOL)
	add	a,8
	and	0F8h
	cp	COLS
	jp	c,co_cset
	xor	a
	jp	co_cset
co_up:	ld	hl,ansi_up
	jp	co_str
co_right:ld	a,(CURCOL)
	inc	a
	cp	COLS
	jp	nc,co_done
	ld	(CURCOL),a
	ld	hl,ansi_right
	jp	co_str
co_home:	xor	a
	ld	(CURCOL),a
	ld	hl,ansi_home
	jp	co_str
co_clear:xor	a
	ld	(CURCOL),a
	ld	hl,ansi_clear
co_str:	call	hbstr
	jp	co_done

co_esc:	cp	4
	jp	z,co_csi_pass
	cp	5
	jp	z,co_ss3_pass
	cp	2
	jp	z,co_row
	cp	3
	jp	c,co_esc_sorc
	jp	co_col

co_esc_sorc:
	ld	a,c
	cp	'['
	jp	z,co_ansi_csi
	cp	'O'
	jp	z,co_ansi_ss3
	cp	'='
	jp	z,co_eq
	cp	'*'
	jp	z,co_clear
	cp	'Y'
	jp	z,co_eos
	cp	'T'
	jp	z,co_eol
	cp	'E'
	jp	z,co_ins
	cp	'R'
	jp	z,co_del
	cp	')'
	jp	z,co_inv
	cp	'('
	jp	z,co_nrm
	cp	'0'
	jp	z,co_hide
	cp	'1'
	jp	z,co_show
	jp	co_ansi_esc

co_csi_pass:
	ld	a,c
	cp	040h
	jp	c,co_csi_cont
	xor	a
	ld	(ESCST),a
	jp	co_send
co_csi_cont:
	ld	a,4
	ld	(ESCST),a
	jp	co_send

co_ss3_pass:
	xor	a
	ld	(ESCST),a
	jp	co_send

co_ansi_csi:
	ld	a,1Bh
	call	hbout
	ld	a,'['
	call	hbout
	ld	a,4
	jp	co_state

co_ansi_ss3:
	ld	a,1Bh
	call	hbout
	ld	a,'O'
	call	hbout
	ld	a,5
	jp	co_state

co_ansi_esc:
	ld	a,1Bh
	call	hbout
	jp	co_send
co_eq:	ld	a,2
	jp	co_state
co_row:	ld	a,c
	ld	(ESCROW),a
	ld	a,3
	jp	co_state
co_col:	xor	a
	ld	(ESCST),a
	ld	a,(ESCROW)
	sub	20h
	jp	c,co_done
	cp	ROWS
	jp	nc,co_done
	inc	a
	push	af
	ld	a,c
	sub	20h
	jp	c,co_done_pop
	cp	COLS
	jp	nc,co_done_pop
	ld	(CURCOL),a
	inc	a
	push	af
	ld	hl,ansi_pos
	call	hbstr
	pop	af
	push	af
	call	hbnum
	ld	a,';'
	call	hbout
	pop	af
	call	hbnum
	ld	a,'H'
	call	hbout
	pop	af
	jp	co_done
co_done_pop:
	pop	af
	jp	co_done
co_eos:	ld	hl,ansi_eos
	jp	co_str
co_eol:	ld	hl,ansi_eol
	jp	co_str
co_ins:	ld	hl,ansi_ins
	jp	co_str
co_del:	ld	hl,ansi_del
	jp	co_str
co_inv:	ld	hl,ansi_inv
	jp	co_str
co_nrm:	ld	hl,ansi_nrm
	jp	co_str
co_hide:ld	hl,ansi_hide
	jp	co_str
co_show:ld	hl,ansi_show
	jp	co_str

hbout:	ld	e,a
	ld	b,BF_CIOOUT
	ld	c,CIO_CONSOLE
	jp	HB_INVOKE
hbstr:	ld	a,(hl)
	or	a
	ret	z
	push	hl
	call	hbout
	pop	hl
	inc	hl
	jp	hbstr
hbnum:	ld	b,0
hbn_1:	inc	b
	sub	10
	jp	nc,hbn_1
	add	a,10
	dec	b
	push	af
	ld	a,b
	or	a
	jp	z,hbn_2
	add	a,'0'
	call	hbout
hbn_2:	pop	af
	add	a,'0'
	jp	hbout

ansi_up:	db	1Bh,"[A",0
ansi_right:	db	1Bh,"[C",0
ansi_home:	db	1Bh,"[H",0
ansi_clear:	db	1Bh,"[2J",1Bh,"[H",0
ansi_pos:	db	1Bh,"[",0
ansi_eos:	db	1Bh,"[0J",0
ansi_eol:	db	1Bh,"[0K",0
ansi_ins:	db	1Bh,"[L",0
ansi_del:	db	1Bh,"[M",0
ansi_inv:	db	1Bh,"[7m",0
ansi_nrm:	db	1Bh,"[27m",0
ansi_hide:	db	1Bh,"[?25l",0
ansi_show:	db	1Bh,"[?25h",0

; HBIOS input is polled into the same small ring the MAX-80 keyboard ISR
; filled, so the fast BDOS console paths continue to work unchanged.
kbdst:	call	kpoll
	ld	a,(KTAKE)
	ld	b,a
	ld	a,(KFILL)
	sub	b
	ret	z
	ld	a,0FFh
	ret
kpoll:	push	af
	push	bc
	push	de
	push	hl
kp_top:	ld	a,(KPEND)
	or	a
	jp	z,kp_host
	ld	e,a
	call	kp_room
	jp	z,kp_done
	xor	a
	ld	(KPEND),a
	jp	kp_store
kp_host:call	kp_room		; never pop from HBIOS when KRING is full:
	jp	z,kp_done	; an unread char must stay in HBIOS for flow control
	ld	b,BF_CIOIST
	ld	c,CIO_CONSOLE
	call	HB_INVOKE
	or	a
	jp	z,kp_done
	bit	7,a
	jp	nz,kp_done
	ld	b,BF_CIOIN
	ld	c,CIO_CONSOLE
	call	HB_INVOKE
	ld	a,e
	call	kfilter
	jp	c,kp_top
	ld	e,a
	call	kp_room
	jp	z,kp_done
kp_store:ld	a,(KFILL)
	ld	l,a
	ld	h,high KRING
	ld	(hl),e
	ld	a,b
	ld	(KFILL),a
	jr	kp_top		; keep draining HBIOS into KRING until empty or full
kp_done:pop	hl
	pop	de
	pop	bc
	pop	af
	ret
kp_room:ld	a,(KFILL)
	inc	a
	and	7Fh
	ld	b,a
	ld	a,(KTAKE)
	cp	b
	ret

; Raw VT100/ANSI keyboard pass-through: applications receive ESC and CSI
; sequences unmodified and bare ESC immediately (ANSI apps decode arrows
; and bare ESC with their own timeout). A = char, CF = 0.
kfilter:or	a
	ret
kpeek:	push	hl
	ld	a,(KTAKE)
	ld	l,a
	ld	a,(KFILL)
	cp	l
	ld	a,0
	jp	z,kk_1
	ld	h,high KRING
	ld	a,(hl)
kk_1:	pop	hl
	ret
kbdin:	push	bc
	push	hl
ci1:	call	kbdst
	jp	z,ci1
	ld	a,(KTAKE)
	ld	l,a
	ld	h,high KRING
	ld	c,(hl)
	inc	a
	and	7Fh
	ld	(KTAKE),a
	ld	a,c
	pop	hl
	pop	bc
	ret
