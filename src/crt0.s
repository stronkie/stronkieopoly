; ---------------------------------------------------------------------------
; Stronkie's Opoly - startup, AmigaOS call stubs, 68000 maths helpers
; Created By Mark Stronks, Stronkie Soft (c) 2026
; vasmm68k_mot -m68000 -Felf  (linked with the C code by m68k-linux-gnu-ld)
; Only 68000 instructions. C calling: args on the stack, d0/d1/a0/a1 scratch.
; ---------------------------------------------------------------------------

	section	".text.start",code

	xdef	start
	xref	amain
start:	movem.l	d2-d7/a2-a6,-(sp)
	move.l	sp,_save_sp
	jsr	amain
	move.l	_save_sp,sp
	movem.l	(sp)+,d2-d7/a2-a6
	rts

	section	".text",code

; void quit_now(int rc) - leave from anywhere (stack reset)
	xdef	quit_now
quit_now:
	move.l	4(sp),d0
	move.l	_save_sp,sp
	movem.l	(sp)+,d2-d7/a2-a6
	rts

; int setjmp(long *buf) / void longjmp(long *buf, int v)
	xdef	setjmp
setjmp:	move.l	4(sp),a0
	move.l	(sp),(a0)+			; return address
	movem.l	d2-d7/a2-a7,(a0)
	moveq	#0,d0
	rts
	xdef	longjmp
longjmp:
	move.l	4(sp),a0
	move.l	8(sp),d0
	bne.s	.nz
	moveq	#1,d0
.nz	move.l	(a0)+,a1
	movem.l	(a0),d2-d7/a2-a7
	move.l	a1,(sp)				; the saved sp points at the old return address
	rts

; ---------------- exec ----------------
	xdef	OpenLibrary
OpenLibrary:
	move.l	a6,-(sp)
	move.l	4.w,a6
	move.l	8(sp),a1
	move.l	12(sp),d0
	jsr	-552(a6)
	move.l	d0,a0
	move.l	(sp)+,a6
	rts
	xdef	CloseLibrary
CloseLibrary:
	move.l	a6,-(sp)
	move.l	4.w,a6
	move.l	8(sp),a1
	jsr	-414(a6)
	move.l	d0,a0
	move.l	(sp)+,a6
	rts
	xdef	OpenResource
OpenResource:
	move.l	a6,-(sp)
	move.l	4.w,a6
	move.l	8(sp),a1
	jsr	-498(a6)
	move.l	d0,a0
	move.l	(sp)+,a6
	rts
	xdef	Forbid
Forbid:	move.l	a6,-(sp)
	move.l	4.w,a6
	jsr	-132(a6)
	move.l	d0,a0
	move.l	(sp)+,a6
	rts
	xdef	Permit
Permit:	move.l	a6,-(sp)
	move.l	4.w,a6
	jsr	-138(a6)
	move.l	d0,a0
	move.l	(sp)+,a6
	rts
	xdef	FindTask
FindTask:
	move.l	a6,-(sp)
	move.l	4.w,a6
	move.l	8(sp),a1
	jsr	-294(a6)
	move.l	d0,a0
	move.l	(sp)+,a6
	rts
	xdef	WaitPort
WaitPort:
	move.l	a6,-(sp)
	move.l	4.w,a6
	move.l	8(sp),a0
	jsr	-384(a6)
	move.l	d0,a0
	move.l	(sp)+,a6
	rts
	xdef	GetMsg
GetMsg:	move.l	a6,-(sp)
	move.l	4.w,a6
	move.l	8(sp),a0
	jsr	-372(a6)
	move.l	d0,a0
	move.l	(sp)+,a6
	rts
	xdef	ReplyMsg
ReplyMsg:
	move.l	a6,-(sp)
	move.l	4.w,a6
	move.l	8(sp),a1
	jsr	-378(a6)
	move.l	d0,a0
	move.l	(sp)+,a6
	rts

; ---------------- graphics ----------------
	xdef	LoadView
LoadView:					; (gfxbase, view)
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),a1
	jsr	-222(a6)
	move.l	d0,a0
	move.l	(sp)+,a6
	rts
	xdef	WaitTOF
WaitTOF:					; (gfxbase)
	move.l	a6,-(sp)
	move.l	8(sp),a6
	jsr	-270(a6)
	move.l	d0,a0
	move.l	(sp)+,a6
	rts

; ---------------- dos ----------------
	xdef	DosOpen
DosOpen:					; (dosbase, name, mode)
	movem.l	d2/a6,-(sp)
	move.l	12(sp),a6
	move.l	16(sp),d1
	move.l	20(sp),d2
	jsr	-30(a6)
	move.l	d0,a0
	movem.l	(sp)+,d2/a6
	rts
	xdef	DosClose
DosClose:					; (dosbase, fh)
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),d1
	jsr	-36(a6)
	move.l	d0,a0
	move.l	(sp)+,a6
	rts
	xdef	DosRead
DosRead:					; (dosbase, fh, buf, len)
	movem.l	d2-d3/a6,-(sp)
	move.l	16(sp),a6
	move.l	20(sp),d1
	move.l	24(sp),d2
	move.l	28(sp),d3
	jsr	-42(a6)
	move.l	d0,a0
	movem.l	(sp)+,d2-d3/a6
	rts
	xdef	DosWrite
DosWrite:					; (dosbase, fh, buf, len)
	movem.l	d2-d3/a6,-(sp)
	move.l	16(sp),a6
	move.l	20(sp),d1
	move.l	24(sp),d2
	move.l	28(sp),d3
	jsr	-48(a6)
	move.l	d0,a0
	movem.l	(sp)+,d2-d3/a6
	rts

; ---------------- ciaa.resource ----------------
	xdef	AbleICR
AbleICR:					; (res, mask)
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),d0
	jsr	-18(a6)
	move.l	d0,a0
	move.l	(sp)+,a6
	rts
	xdef	SetICR
SetICR:						; (res, mask)
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),d0
	jsr	-24(a6)
	move.l	d0,a0
	move.l	(sp)+,a6
	rts

; ---------------- maths (gcc helpers, 68000 only) ----------------
	xdef	__mulsi3
__mulsi3:
	movem.l	d2-d3,-(sp)
	move.l	12(sp),d0
	move.l	16(sp),d1
	move.l	d0,d2
	swap	d2
	mulu.w	d1,d2				; ah*bl
	move.l	d1,d3
	swap	d3
	mulu.w	d0,d3				; bh*al
	add.w	d3,d2
	swap	d2
	clr.w	d2
	mulu.w	d1,d0				; al*bl
	add.l	d2,d0
	movem.l	(sp)+,d2-d3
	rts

; udiv: d0 = n, d1 = d  ->  d0 = n / d, d1 = n % d   (d2/d3 used)
udiv:	moveq	#0,d2
	moveq	#31,d3
.l	add.l	d0,d0
	addx.l	d2,d2
	cmp.l	d1,d2
	blo.s	.n
	sub.l	d1,d2
	addq.l	#1,d0
.n	dbra	d3,.l
	move.l	d2,d1
	rts

	xdef	__udivsi3
__udivsi3:
	movem.l	d2-d3,-(sp)
	move.l	12(sp),d0
	move.l	16(sp),d1
	bsr	udiv
	movem.l	(sp)+,d2-d3
	rts
	xdef	__umodsi3
__umodsi3:
	movem.l	d2-d3,-(sp)
	move.l	12(sp),d0
	move.l	16(sp),d1
	bsr	udiv
	move.l	d1,d0
	movem.l	(sp)+,d2-d3
	rts
	xdef	__divsi3
__divsi3:
	movem.l	d2-d4,-(sp)
	move.l	16(sp),d0
	move.l	20(sp),d1
	moveq	#0,d4
	tst.l	d0
	bpl.s	.a
	neg.l	d0
	not.b	d4
.a	tst.l	d1
	bpl.s	.b
	neg.l	d1
	not.b	d4
.b	bsr	udiv
	tst.b	d4
	beq.s	.c
	neg.l	d0
.c	movem.l	(sp)+,d2-d4
	rts
	xdef	__modsi3
__modsi3:
	movem.l	d2-d4,-(sp)
	move.l	16(sp),d0
	move.l	20(sp),d1
	moveq	#0,d4
	tst.l	d0
	bpl.s	.a
	neg.l	d0
	not.b	d4
.a	tst.l	d1
	bpl.s	.b
	neg.l	d1
.b	bsr	udiv
	move.l	d1,d0
	tst.b	d4
	beq.s	.c
	neg.l	d0
.c	movem.l	(sp)+,d2-d4
	rts

	section	".bss",bss
_save_sp:	ds.l	1
