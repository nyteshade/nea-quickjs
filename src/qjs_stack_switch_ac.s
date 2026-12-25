; qjs_stack_switch_ac.s - run one C function on another stack block
; (A68k syntax, for the AC build; library/vbcc/qjs_stack_switch.s is
; the vbcc copy and explains the design).
;
;   void qjs_stack_switch(struct StackSwapStruct *sss,   4(sp)
;                         void (*fn)(void *),            8(sp)
;                         void *arg,                    12(sp)
;                         struct ExecBase *SysBase);    16(sp)
;
; StackSwap() (exec LVO -732) also exchanges the task's tc_SPLower and
; tc_SPUpper, which qjs_amiga_stack_bounds reads.  Between the two
; calls nothing is addressed relative to the old stack: sss, fn, arg
; and SysBase stay in A2/A3/A5/A6, which C functions preserve.

_LVOStackSwap	EQU	-732

	SECTION	qjs_stack_switch,CODE

	XDEF	_qjs_stack_switch
_qjs_stack_switch:
	movem.l	a2/a3/a5/a6,-(a7)
	move.l	20(a7),a2
	move.l	24(a7),a3
	move.l	28(a7),a5
	move.l	32(a7),a6
	move.l	a2,a0
	jsr	_LVOStackSwap(a6)
	move.l	a5,-(a7)
	jsr	(a3)
	addq.l	#4,a7
	move.l	a2,a0
	jsr	_LVOStackSwap(a6)
	movem.l	(a7)+,a2/a3/a5/a6
	rts

	END
