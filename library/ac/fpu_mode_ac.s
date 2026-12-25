* fpu_mode_ac.s - FPU-mode thunks for the AC / A68k library build
*
* Same code as library/vbcc/sharedlib_fpu_mode.s.  The VBCC file pulls
* NDK Include_I headers whose BITDEF macros A68k 4.01 does not expand
* (BITDEF stays an undefined symbol).  The offsets and LVOs below are
* the values those headers define for OS 3.x.
*
* Offsets from exec/libraries.i (LN_SIZE = 14):
*   LIB_NEGSIZE  16
*   LIB_VERSION  20
*   LIB_VECTSIZE  6
*   LIB_RESERVED  4
*   LIB_USERDEF  -30
* MEMF_PUBLIC = 1
* AllocMem -198, FreeMem -210, CacheClearU -636

	MACHINE	68020

LIB_NEGSIZE	EQU	16
LIB_VERSION	EQU	20
LIB_VECTSIZE	EQU	6
LIB_RESERVED	EQU	4
LIB_BASE	EQU	-LIB_VECTSIZE
LIB_USERDEF	EQU	LIB_BASE-(LIB_RESERVED*LIB_VECTSIZE)
MEMF_PUBLIC	EQU	1
_LVOAllocMem	EQU	-198
_LVOFreeMem	EQU	-210
_LVOCacheClearU	EQU	-636

	IFND	QJS_FPCR_MODE
QJS_FPCR_MODE	EQU	$80
	ENDC

	SECTION	code

thunk_start:
	fmove.l	fpcr,-(sp)
	fmove.l	#QJS_FPCR_MODE,fpcr
	dc.w	$4eb9
thunk_target:
	dc.l	0
	fmove.l	(sp)+,fpcr
	rts
thunk_end:
THUNK_SIZE	EQU	thunk_end-thunk_start
THUNK_TARGET	EQU	thunk_target-thunk_start

JMP_ABS_L	EQU	$4ef9

	XDEF	_qjs_fpu_thunks_install
_qjs_fpu_thunks_install:
	movem.l	d2-d3/a2-a3/a6,-(sp)
	move.l	24(sp),a2
	move.l	28(sp),a6
	moveq	#0,d2
	move.w	LIB_NEGSIZE(a2),d2
	divu.w	#LIB_VECTSIZE,d2
	ext.l	d2
	subq.l	#LIB_RESERVED,d2
	ble.s	.ok
	move.l	d2,d0
	mulu.w	#THUNK_SIZE,d0
	move.l	d0,thunk_bytes
	move.l	#MEMF_PUBLIC,d1
	jsr	_LVOAllocMem(a6)
	move.l	d0,thunk_mem
	beq.s	.fail
	move.l	d0,a3
	lea	LIB_USERDEF(a2),a2
.next:
	cmp.w	#JMP_ABS_L,(a2)
	bne.s	.skip
	lea	thunk_start(pc),a0
	move.l	a3,a1
	moveq	#THUNK_SIZE/2-1,d0
.copy:
	move.w	(a0)+,(a1)+
	dbf	d0,.copy
	move.l	2(a2),THUNK_TARGET(a3)
	move.l	a3,2(a2)
	lea	THUNK_SIZE(a3),a3
.skip:
	subq.l	#LIB_VECTSIZE,a2
	subq.l	#1,d2
	bne.s	.next
	cmp.w	#37,LIB_VERSION(a6)
	bcs.s	.ok
	jsr	_LVOCacheClearU(a6)
.ok:
	moveq	#0,d0
	bra.s	.done
.fail:
	moveq	#1,d0
.done:
	movem.l	(sp)+,d2-d3/a2-a3/a6
	rts

	XDEF	_qjs_fpu_thunks_free
_qjs_fpu_thunks_free:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	thunk_mem,d0
	beq.s	.none
	move.l	d0,a1
	move.l	thunk_bytes,d0
	jsr	_LVOFreeMem(a6)
	clr.l	thunk_mem
.none:
	move.l	(sp)+,a6
	rts

* sharedlib_math_pow.c used VBCC inline asm for these two FPCR moves.
* AC stack convention: the argument of fpcr_leave sits at 4(sp).
	XDEF	_fpcr_enter_extended
_fpcr_enter_extended:
	fmove.l	fpcr,d0
	fmove.l	#0,fpcr
	rts

	XDEF	_fpcr_leave
_fpcr_leave:
	move.l	4(sp),d0
	fmove.l	d0,fpcr
	rts

	SECTION	bss
thunk_mem:	ds.l	1
thunk_bytes:	ds.l	1

	END
