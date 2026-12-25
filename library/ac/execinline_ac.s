* execinline_ac.s - exec.library LVOs with an explicit SysBase
*
* AC cannot call through a function-pointer cast whose parameters are
* register arguments: the cast is ignored and the arguments go on the
* stack.  These C-callable stubs take stack arguments (SysBase first),
* load the LVO registers, and jsr the vector.  Prototypes are in
* library/vbcc/execinline.h.
*
* Stack after jsr (A68k / AC):
*   4(sp)  first C argument
*
* A6 is saved because every Amiga library call requires the base in A6.

	MACHINE	68020
	SECTION	1,CODE

	XDEF	___OpenLibrary
	XDEF	___CloseLibrary
	XDEF	___Remove
	XDEF	___AllocMem
	XDEF	___FreeMem
	XDEF	___AllocVec
	XDEF	___FreeVec
	XDEF	___CreatePool
	XDEF	___DeletePool
	XDEF	___AllocPooled
	XDEF	___FreePooled
	XDEF	___CopyMem
	XDEF	___AllocSignal
	XDEF	___FreeSignal
	XDEF	___SetSignal
	XDEF	___OpenDevice
	XDEF	___CloseDevice

* OpenLibrary(sysBase, name, version)  LVO -552  a1/d0
___OpenLibrary:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),a1
	move.l	16(sp),d0
	jsr	-552(a6)
	move.l	(sp)+,a6
	rts

* CloseLibrary(sysBase, lib)  LVO -414  a1
___CloseLibrary:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),a1
	jsr	-414(a6)
	move.l	(sp)+,a6
	rts

* Remove(sysBase, node)  LVO -252  a1
___Remove:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),a1
	jsr	-252(a6)
	move.l	(sp)+,a6
	rts

* AllocMem(sysBase, size, attrs)  LVO -198  d0/d1
___AllocMem:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),d0
	move.l	16(sp),d1
	jsr	-198(a6)
	move.l	(sp)+,a6
	rts

* FreeMem(sysBase, mem, size)  LVO -210  a1/d0
___FreeMem:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),a1
	move.l	16(sp),d0
	jsr	-210(a6)
	move.l	(sp)+,a6
	rts

* AllocVec(sysBase, size, attrs)  LVO -684  d0/d1
___AllocVec:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),d0
	move.l	16(sp),d1
	jsr	-684(a6)
	move.l	(sp)+,a6
	rts

* FreeVec(sysBase, mem)  LVO -690  a1
___FreeVec:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),a1
	jsr	-690(a6)
	move.l	(sp)+,a6
	rts

* CreatePool(sysBase, attrs, puddle, thresh)  LVO -696  d0/d1/d2
___CreatePool:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),d0
	move.l	16(sp),d1
	move.l	20(sp),d2
	jsr	-696(a6)
	move.l	(sp)+,a6
	rts

* DeletePool(sysBase, pool)  LVO -702  a0
___DeletePool:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),a0
	jsr	-702(a6)
	move.l	(sp)+,a6
	rts

* AllocPooled(sysBase, pool, size)  LVO -708  a0/d0
___AllocPooled:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),a0
	move.l	16(sp),d0
	jsr	-708(a6)
	move.l	(sp)+,a6
	rts

* FreePooled(sysBase, pool, mem, size)  LVO -714  a0/a1/d0
___FreePooled:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),a0
	move.l	16(sp),a1
	move.l	20(sp),d0
	jsr	-714(a6)
	move.l	(sp)+,a6
	rts

* CopyMem(sysBase, src, dest, size)  LVO -624  a0/a1/d0
___CopyMem:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),a0
	move.l	16(sp),a1
	move.l	20(sp),d0
	jsr	-624(a6)
	move.l	(sp)+,a6
	rts

* AllocSignal(sysBase, signalNum)  LVO -330  d0
___AllocSignal:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),d0
	jsr	-330(a6)
	move.l	(sp)+,a6
	rts

* FreeSignal(sysBase, signalNum)  LVO -336  d0
___FreeSignal:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),d0
	jsr	-336(a6)
	move.l	(sp)+,a6
	rts

* SetSignal(sysBase, newSignals, signalMask)  LVO -306  d0/d1
___SetSignal:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),d0
	move.l	16(sp),d1
	jsr	-306(a6)
	move.l	(sp)+,a6
	rts

* OpenDevice(sysBase, name, unit, ior, flags)  LVO -444  a0/d0/a1/d1
* BYTE result is widened to LONG by sign-extending D0, matching
* the C prototype in execinline.h.
___OpenDevice:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),a0
	move.l	16(sp),d0
	move.l	20(sp),a1
	move.l	24(sp),d1
	jsr	-444(a6)
	ext.w	d0
	ext.l	d0
	move.l	(sp)+,a6
	rts

* CloseDevice(sysBase, ior)  LVO -450  a1
___CloseDevice:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),a1
	jsr	-450(a6)
	move.l	(sp)+,a6
	rts

	END
