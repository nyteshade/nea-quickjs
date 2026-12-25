/*
 * qjs_stack_chunk_ac.c - the AmigaOS side of the growable JavaScript
 * stack for the AC build (library and CLI): the calling task's stack
 * bounds, and blocks of memory to continue on when it runs low.
 *
 * Same interface and behaviour as library/vbcc/qjs_stack_chunk.c,
 * which documents QJS_STACK_MARGIN; the policy is in
 * quickjs-master/amiga/stack/stack-chain.h and the design in
 * docs/STACK.md.  Uses the SysBase global, which the CLI's start-up
 * code and the library's L_OpenLibs set.
 *
 * Inside quickjs.library this is what makes the library safe to call
 * from a task with a small stack (a Shell's default 4-8 KB): the
 * engine reads the caller's real bounds here, and JavaScript moves to
 * a block of its own as soon as the caller's stack is too small.
 */
#include <exec/types.h>
#include <exec/memory.h>
#include <exec/execbase.h>
#include <exec/tasks.h>
#include <proto/exec.h>

#include "qjs_stack_chunk.h"

extern struct ExecBase *SysBase;

/* qjs_stack_switch_ac.s */
extern void qjs_stack_switch(struct StackSwapStruct *sss,
                             void (*fn)(void *), void *arg,
                             struct ExecBase *sys);

/* The bounds of the stack the calling task is on.  Returns 0 when
 * tc_SPLower/tc_SPUpper do not describe the stack we are running on
 * (a program that moved its stack without StackSwap). */
int qjs_amiga_stack_bounds(unsigned long *lower_out, unsigned long *upper_out)
{
    struct Task *task;
    unsigned long lower, upper, here;
    char marker;

    if (SysBase == NULL)
        return 0;
    task = FindTask(NULL);
    lower = (unsigned long)task->tc_SPLower;
    upper = (unsigned long)task->tc_SPUpper;
    here = (unsigned long)&marker;

    if (lower == 0 || upper <= lower || here <= lower || here > upper)
        return 0;

    *lower_out = lower;
    *upper_out = upper;
    return 1;
}

/* A block.  The header sits at the high end, above the part used as
 * stack, out of the way of a stack that overruns the low end. */
struct QJSStackChunk {
    struct StackSwapStruct sss; /* exchanged by StackSwap() */
    void *mem;                  /* what AllocMem returned */
    ULONG mem_size;
    ULONG lower, upper;         /* the stack part: [lower, upper) */
};

/* MEMF_PUBLIC: exec saves the task's registers on its stack at a task
 * switch, so a stack must never be paged out. */
void *qjs_stack_chunk_alloc(unsigned long size, unsigned long *lower,
                            unsigned long *upper)
{
    struct QJSStackChunk *chunk;
    void *mem;

    if (SysBase == NULL || size < sizeof(*chunk) + 1024)
        return 0;
    size &= ~3UL;
    mem = AllocMem(size, MEMF_PUBLIC);
    if (!mem)
        return 0;
    chunk = (struct QJSStackChunk *)((char *)mem + size - sizeof(*chunk));
    chunk->mem = mem;
    chunk->mem_size = size;
    chunk->lower = (ULONG)mem;
    chunk->upper = (ULONG)chunk;
    *lower = chunk->lower;
    *upper = chunk->upper;
    return chunk;
}

void qjs_stack_chunk_bounds(void *handle, unsigned long *lower,
                            unsigned long *upper)
{
    struct QJSStackChunk *chunk = handle;

    *lower = chunk->lower;
    *upper = chunk->upper;
}

void qjs_stack_chunk_free(void *handle)
{
    struct QJSStackChunk *chunk = handle;

    if (chunk && SysBase)
        FreeMem(chunk->mem, chunk->mem_size);
}

/* Run fn(arg) on the block, which is empty when this is called. */
void qjs_stack_chunk_run(void *handle, void (*fn)(void *), void *arg)
{
    struct QJSStackChunk *chunk = handle;

    chunk->sss.stk_Lower = (APTR)chunk->lower;
    chunk->sss.stk_Upper = chunk->upper;
    chunk->sss.stk_Pointer = (APTR)chunk->upper;
    qjs_stack_switch(&chunk->sss, fn, arg, SysBase);
}
