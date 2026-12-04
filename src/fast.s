; Stronkie's Opoly - fast 68000 copy/fill helpers (called from C, m68k-linux ABI:
; arguments on the stack, d0-d1/a0-a1 free to use, everything else saved)
; Created By Mark Stronks, Stronkie Soft (c) 2026

	section .text,code

; void fast_copy40(const void *src, void *dst, long srcstride, long rows)
; copies 40 bytes (one screen line) per row, dst stride 40
	xdef fast_copy40
fast_copy40:
	movem.l d2-d7/a2-a6,-(sp)
	move.l 48(sp),a0
	move.l 52(sp),a1
	move.l 56(sp),a4
	move.l 60(sp),d0
	lea -40(a4),a4
	subq.w #1,d0
	bmi.s .done
.loop:	movem.l (a0)+,d1-d7/a2-a3/a6
	movem.l d1-d7/a2-a3/a6,(a1)
	lea 40(a1),a1
	add.l a4,a0
	dbra d0,.loop
.done:	movem.l (sp)+,d2-d7/a2-a6
	rts

; void fast_fill40(void *dst, long rows, unsigned long val)
	xdef fast_fill40
fast_fill40:
	movem.l d2-d7/a2-a6,-(sp)
	move.l 48(sp),a0
	move.l 52(sp),d0
	move.l 56(sp),d1
	move.l d1,d2
	move.l d1,d3
	move.l d1,d4
	move.l d1,d5
	move.l d1,d6
	move.l d1,d7
	move.l d1,a2
	move.l d1,a3
	move.l d1,a6
	lea 40(a0),a0
	subq.w #1,d0
	bmi.s .done
.loop:	movem.l d1-d7/a2-a3/a6,-(a0)
	lea 80(a0),a0
	dbra d0,.loop
.done:	movem.l (sp)+,d2-d7/a2-a6
	rts

; void *memcpy(void *d, const void *s, unsigned long n)
	xdef memcpy
memcpy:
	move.l 4(sp),a1
	move.l 8(sp),a0
	move.l 12(sp),d0
	move.l a1,d1
	btst #0,d1
	bne.s .bytes
	move.l a0,d1
	btst #0,d1
	bne.s .bytes
	movem.l d2-d7/a2-a6,-(sp)
	move.l d0,d1
	lsr.l #2,d1
	divu #11,d1             ; d1.w = blocks of 44 bytes, high word = rest longs
	bvs.s .big
	move.l d1,d2
	swap d2                 ; rest longs
	subq.w #1,d1
	bmi.s .rest
.blk:	movem.l (a0)+,d3-d7/a2-a6
	movem.l d3-d7/a2-a6,(a1)
	lea 40(a1),a1
	move.l (a0)+,(a1)+
	dbra d1,.blk
.rest:	subq.w #1,d2
	bmi.s .tail
.rl:	move.l (a0)+,(a1)+
	dbra d2,.rl
.tail:	movem.l (sp)+,d2-d7/a2-a6
	and.w #3,d0
	bra.s .bt
.big:	movem.l (sp)+,d2-d7/a2-a6
	bra.s .bytes
.bl:	move.b (a0)+,(a1)+
.bytes:	subq.l #1,d0
	bcc.s .bl
	move.l 4(sp),d0
	move.l d0,a0
	rts
.bt:	subq.w #1,d0
	bmi.s .out
.bb:	move.b (a0)+,(a1)+
	dbra d0,.bb
.out:	move.l 4(sp),d0
	move.l d0,a0
	rts

; void cookie_put(unsigned short *dst, const unsigned short *mask, const unsigned short *data,
;                 long rows, long np, long planesize)
; a 3 word wide masked image (dst must be even): data holds np planes of rows*3 words
	xdef cookie_put
cookie_put:
	movem.l d2-d7/a2-a4,-(sp)
	move.l 40(sp),a0        ; dst
	move.l 44(sp),d5        ; mask
	move.l 48(sp),a3        ; data
	move.l 52(sp),d6        ; rows
	move.l 56(sp),d7        ; planes
	move.l 60(sp),a4        ; plane size
	subq.w #1,d6
	subq.w #1,d7
.plane:	move.l a0,a1
	move.l d5,a2
	move.w d6,d4
.row:	move.w (a2)+,d1
	not.w d1
	and.w d1,(a1)
	move.w (a3)+,d2
	or.w d2,(a1)+
	move.w (a2)+,d1
	not.w d1
	and.w d1,(a1)
	move.w (a3)+,d2
	or.w d2,(a1)+
	move.w (a2)+,d1
	not.w d1
	and.w d1,(a1)
	move.w (a3)+,d2
	or.w d2,(a1)+
	lea 34(a1),a1
	dbra d4,.row
	add.l a4,a0
	dbra d7,.plane
	movem.l (sp)+,d2-d7/a2-a4
	rts

; void fill_core(unsigned char *dst, long rows, long inner, long m0, long m1, long on)
; one plane of fill_rect: left edge byte (mask m0), inner full bytes, right edge byte (m1, 0 = none)
	xdef fill_core
fill_core:
	movem.l d2-d7,-(sp)
	move.l 28(sp),a0
	move.l 32(sp),d1
	move.l 36(sp),d2
	move.l 40(sp),d3
	move.l 44(sp),d5
	move.l 48(sp),d7
	moveq #0,d6
	tst.l d7
	beq.s .off
	moveq #-1,d6
	subq.w #1,d1
	bmi.s .done
.onrow:	move.l a0,a1
	or.b d3,(a1)+
	move.w d2,d4
	beq.s .onr
	move.l a1,d0
	btst #0,d0
	beq.s .one
	move.b d6,(a1)+
	subq.w #1,d4
.one:	move.w d4,d0
	lsr.w #2,d0
	bra.s .onl2
.onl:	move.l d6,(a1)+
.onl2:	dbra d0,.onl
	and.w #3,d4
	bra.s .onb2
.onb:	move.b d6,(a1)+
.onb2:	dbra d4,.onb
.onr:	tst.b d5
	beq.s .onn
	or.b d5,(a1)
.onn:	lea 40(a0),a0
	dbra d1,.onrow
.done:	movem.l (sp)+,d2-d7
	rts
.off:	not.b d3
	not.b d5
	subq.w #1,d1
	bmi.s .done
.ofrow:	move.l a0,a1
	and.b d3,(a1)+
	move.w d2,d4
	beq.s .ofr
	move.l a1,d0
	btst #0,d0
	beq.s .ofe
	move.b d6,(a1)+
	subq.w #1,d4
.ofe:	move.w d4,d0
	lsr.w #2,d0
	bra.s .ofl2
.ofl:	move.l d6,(a1)+
.ofl2:	dbra d0,.ofl
	and.w #3,d4
	bra.s .ofb2
.ofb:	move.b d6,(a1)+
.ofb2:	dbra d4,.ofb
.ofr:	cmp.b #$ff,d5
	beq.s .ofn
	and.b d5,(a1)
.ofn:	lea 40(a0),a0
	dbra d1,.ofrow
	bra.s .done
