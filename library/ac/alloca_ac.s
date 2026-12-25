* alloca_ac.s - stack allocation for AC (SAS/C stack arguments)
*
* void *alloca(unsigned long size);
* AC pushes the size; after jsr it sits at 4(sp).  The block lives
* until the calling function returns, because alloca itself does not
* restore SP: it pops the return address, lowers SP, and jumps back.

	MACHINE	68020
	SECTION	1,CODE
	XDEF	_alloca

_alloca:
	move.l	4(sp),d0		; size
	addq.l	#3,d0
	andi.l	#$fffffffc,d0		; longword align
	move.l	(sp)+,a0		; return address
	sub.l	d0,sp			; carve the block
	move.l	sp,d0			; pointer to the block
	jmp	(a0)

	END
