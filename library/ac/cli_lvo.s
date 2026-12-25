* cli_lvo.s - exec LVOs used by qjs.c before quickjs.library is open
*
* VBCC qjs.c called FindTask and SetSignal through a function-pointer
* cast with __reg parameters.  AC ignores that cast and would push
* the arguments on the stack, so these C-callable stubs do the
* register setup instead.
*
*   void *qjs_ac_FindTask(void *sysbase, void *name);   LVO -294 a1
*   unsigned long qjs_ac_SetSignal(void *sysbase,
*                                  unsigned long neu,
*                                  unsigned long mask); LVO -306 d0/d1

	MACHINE	68020
	SECTION	1,CODE
	XDEF	_qjs_ac_FindTask
	XDEF	_qjs_ac_SetSignal

_qjs_ac_FindTask:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),a1
	jsr	-294(a6)
	move.l	(sp)+,a6
	rts

_qjs_ac_SetSignal:
	move.l	a6,-(sp)
	move.l	8(sp),a6
	move.l	12(sp),d0
	move.l	16(sp),d1
	jsr	-306(a6)
	move.l	(sp)+,a6
	rts

	END
