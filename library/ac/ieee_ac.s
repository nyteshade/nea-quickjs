* ieee_ac.s - mathieeedoubtrans LVOs for AC stack calls
*
* VBCC sharedlib_math_fpu_aux.c used __reg("fp0") inline asm.  AC has
* no __fp0 keyword and passes a double as 8 stack bytes (high long
* first on big-endian m68k).  mathieeedoubtrans expects the argument
* in D0/D1 and the library base in A6, and returns D0/D1.
*
* C prototypes (stack):
*   double __ieee_atan(void *base, double x);

	MACHINE	68020
	SECTION	1,CODE

	XDEF	___ieee_atan
	XDEF	___ieee_sin
	XDEF	___ieee_cos
	XDEF	___ieee_tan
	XDEF	___ieee_sinh
	XDEF	___ieee_cosh
	XDEF	___ieee_tanh
	XDEF	___ieee_exp
	XDEF	___ieee_log
	XDEF	___ieee_asin
	XDEF	___ieee_acos
	XDEF	___ieee_log10

* After jsr: 4(sp)=base, 8(sp)=x high, 12(sp)=x low.
* After saving A6 those offsets grow by 4.

___ieee_atan:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),d0
	move.l	16(sp),d1
	jsr	-30(a6)
	move.l	(sp)+,a6
	rts

___ieee_sin:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),d0
	move.l	16(sp),d1
	jsr	-36(a6)
	move.l	(sp)+,a6
	rts

___ieee_cos:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),d0
	move.l	16(sp),d1
	jsr	-42(a6)
	move.l	(sp)+,a6
	rts

___ieee_tan:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),d0
	move.l	16(sp),d1
	jsr	-48(a6)
	move.l	(sp)+,a6
	rts

___ieee_sinh:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),d0
	move.l	16(sp),d1
	jsr	-60(a6)
	move.l	(sp)+,a6
	rts

___ieee_cosh:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),d0
	move.l	16(sp),d1
	jsr	-66(a6)
	move.l	(sp)+,a6
	rts

___ieee_tanh:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),d0
	move.l	16(sp),d1
	jsr	-72(a6)
	move.l	(sp)+,a6
	rts

___ieee_exp:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),d0
	move.l	16(sp),d1
	jsr	-78(a6)
	move.l	(sp)+,a6
	rts

___ieee_log:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),d0
	move.l	16(sp),d1
	jsr	-84(a6)
	move.l	(sp)+,a6
	rts

___ieee_asin:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),d0
	move.l	16(sp),d1
	jsr	-114(a6)
	move.l	(sp)+,a6
	rts

___ieee_acos:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),d0
	move.l	16(sp),d1
	jsr	-120(a6)
	move.l	(sp)+,a6
	rts

___ieee_log10:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),d0
	move.l	16(sp),d1
	jsr	-126(a6)
	move.l	(sp)+,a6
	rts

	END
