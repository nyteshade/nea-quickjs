; qjs_entry.s - run every quickjs.library function on a big enough stack
;
; A library function runs on its caller's stack, and a Shell's default
; is 4-8 KB.  The engine needs far more (docs/STACK.md), so InitLib
; points each user LVO's jump vector at one of the stubs below
; (qjs_entry_patch in qjs_entry.c).  A stub is "bsr.w common": its
; return address says which function was called, and FuncTab (StartUp.c)
; gives the real address.
;
; Fast path: the caller has QJS_ENTRY_MIN bytes free between A7 and
; tc_SPLower (a big stack, or a nested call from a JavaScript callback
; already on a library block).  The stub's return address is replaced
; by the real one and "rts" jumps there: one compare per call.
;
; Slow path: a block comes from qjs_entry_get (pool, semaphore, the
; same block for the same task), exec StackSwap() moves to it, all
; registers are restored (the LVO arguments are in registers) and the
; real function runs.  D0/D1 go back into the register snapshot, the
; stack is swapped back, the block returned, and every register comes
; back from the snapshot, so the caller sees a normal library call.
;
; Never Forbid/Disable: StackSwap itself is the only exec call that
; touches the task, and the pool uses a SignalSemaphore.

QJS_ENTRY_MIN	EQU	32768
_LVOStackSwap	EQU	-732
ThisTask	EQU	276
tc_SPLower	EQU	58

	SECTION	qjs_entry,CODE

	XDEF	_qjs_entry_stubs
	XDEF	_qjs_entry_stubs_end
	XREF	_FuncTab
	XREF	_qjs_entry_get
	XREF	_qjs_entry_put

_qjs_entry_common:
	move.l	a0,-(a7)
	move.l	4,a0
	move.l	ThisTask(a0),a0
	move.l	tc_SPLower(a0),a0
	add.l	#QJS_ENTRY_MIN,a0
	cmp.l	a0,a7
	bcs.s	.slow
	; fast: turn the stub's return address into the real function
	move.l	4(a7),a0
	sub.l	#_qjs_entry_stubs+4,a0
	add.l	#_FuncTab,a0
	move.l	(a0),4(a7)
	move.l	(a7)+,a0
	rts

.slow:
	move.l	(a7)+,a0
	movem.l	d0-d7/a0-a6,-(a7)	; snapshot: 60 bytes, then stub ret
	move.l	a7,a3			; a3 = snapshot (stays readable)
	jsr	_qjs_entry_get		; d0 = block (StackSwapStruct first)
	tst.l	d0
	beq.s	.nostack
	move.l	d0,a2
	move.l	a2,a0
	move.l	4,a6
	jsr	_LVOStackSwap(a6)	; now on the block
	move.l	a2,-(a7)
	move.l	a3,-(a7)
	move.l	60(a3),d0		; stub return address
	sub.l	#_qjs_entry_stubs+4,d0	; = index * 4
	lea	_FuncTab,a0
	move.l	0(a0,d0.l),-(a7)	; real function
	movem.l	(a3),d0-d7/a0-a6	; the caller's registers
	bsr.s	.call
	addq.l	#4,a7			; real function
	move.l	(a7)+,a3
	move.l	(a7)+,a2
	move.l	d0,(a3)			; results into the snapshot
	move.l	d1,4(a3)
	move.l	a2,a0
	move.l	4,a6
	jsr	_LVOStackSwap(a6)	; back on the caller's stack
	move.l	a2,-(a7)
	jsr	_qjs_entry_put
	addq.l	#4,a7
	movem.l	(a7)+,d0-d7/a0-a6
	addq.l	#4,a7			; stub return address
	rts

.call:
	move.l	4(a7),-(a7)		; real function, above our return
	rts

	; no block to be had: run where we are, as before
.nostack:
	move.l	60(a3),d0
	sub.l	#_qjs_entry_stubs+4,d0
	lea	_FuncTab,a0
	move.l	0(a0,d0.l),60(a3)
	movem.l	(a7)+,d0-d7/a0-a6
	rts

	CNOP	0,4
_qjs_entry_stubs:
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
	bsr.w	_qjs_entry_common
_qjs_entry_stubs_end:

	END
