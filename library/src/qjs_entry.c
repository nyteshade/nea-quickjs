/*
 * qjs_entry.c - the stacks quickjs.library functions run on when the
 * caller's own is too small; qjs_entry.s has the stubs and the switch.
 *
 * A block is a qjs_stack_chunk (src/qjs_stack_chunk_ac.c) of
 * QJS_ENTRY_STACK bytes.  Blocks are kept in a pool for the life of the
 * library.  A task gets back the block it had last when it is free:
 * QuickJS measures its stack limits on the stack a runtime first ran
 * on, and a runtime belongs to one task, so the limits stay right.
 * Deeper recursion continues on further blocks through the engine's
 * own chained stack (QJS_CHAINED_STACK).
 *
 * The pool is guarded by a SignalSemaphore: never Forbid or Disable.
 */
#include <exec/types.h>
#include <exec/memory.h>
#include <exec/execbase.h>
#include <exec/tasks.h>
#include <exec/semaphores.h>
#include <proto/exec.h>

#include "qjs_entry.h"
#include "qjs_stack_chunk.h"

#define QJS_ENTRY_STACK (64UL * 1024UL)

extern struct ExecBase *SysBase;
extern APTR FuncTab[];
extern char qjs_entry_stubs[];
extern char qjs_entry_stubs_end[];

struct QJSEntryBlock {
    struct StackSwapStruct *sss;    /* the chunk: StackSwapStruct first */
    struct QJSEntryBlock *next;
    struct Task *owner;             /* task that had it last */
    UBYTE in_use;
};

static struct SignalSemaphore entry_lock;
static struct QJSEntryBlock *entry_blocks;

/* Called from qjs_entry.s, on the caller's stack.  Returns the chunk
 * (its StackSwapStruct ready for StackSwap) or NULL. */
struct StackSwapStruct *qjs_entry_get(void)
{
    struct Task *me = SysBase->ThisTask;
    struct QJSEntryBlock *b, *any = NULL;
    unsigned long lower, upper;

    ObtainSemaphore(&entry_lock);
    for (b = entry_blocks; b != NULL; b = b->next) {
        if (b->in_use)
            continue;
        if (b->owner == me)
            break;
        if (any == NULL)
            any = b;
    }
    if (b == NULL)
        b = any;
    if (b == NULL) {
        b = (struct QJSEntryBlock *)AllocMem(sizeof(*b), MEMF_PUBLIC | MEMF_CLEAR);
        if (b != NULL) {
            b->sss = (struct StackSwapStruct *)
                qjs_stack_chunk_alloc(QJS_ENTRY_STACK, &lower, &upper);
            if (b->sss == NULL) {
                FreeMem(b, sizeof(*b));
                b = NULL;
            } else {
                b->next = entry_blocks;
                entry_blocks = b;
            }
        }
    }
    if (b != NULL) {
        b->in_use = 1;
        b->owner = me;
    }
    ReleaseSemaphore(&entry_lock);
    if (b == NULL)
        return NULL;

    qjs_stack_chunk_bounds(b->sss, &lower, &upper);
    b->sss->stk_Lower = (APTR)lower;
    b->sss->stk_Upper = upper;
    b->sss->stk_Pointer = (APTR)upper;
    return b->sss;
}

void qjs_entry_put(struct StackSwapStruct *sss)
{
    struct QJSEntryBlock *b;

    ObtainSemaphore(&entry_lock);
    for (b = entry_blocks; b != NULL; b = b->next) {
        if (b->sss == sss) {
            b->in_use = 0;
            break;
        }
    }
    ReleaseSemaphore(&entry_lock);
}

/* From InitLib: route every user function (FuncTab from index 4) through
 * its stub.  Returns 0, or -1 when there are more functions than stubs. */
int qjs_entry_patch(struct Library *base)
{
    ULONG n, i;
    UBYTE *vec;

    InitSemaphore(&entry_lock);
    entry_blocks = NULL;

    for (n = 0; FuncTab[n] != (APTR)-1; n++)
        ;
    if (n * 4 > (ULONG)(qjs_entry_stubs_end - qjs_entry_stubs))
        return -1;

    for (i = 4; i < n; i++) {
        vec = (UBYTE *)base - 6 * (i + 1);
        *(UWORD *)vec = 0x4EF9;                 /* jmp abs.l */
        *(ULONG *)(vec + 2) = (ULONG)(qjs_entry_stubs + 4 * i);
    }
    CacheClearU();
    return 0;
}

/* From ExpungeLib: no caller is inside the library any more. */
void qjs_entry_cleanup(void)
{
    struct QJSEntryBlock *b, *next;

    for (b = entry_blocks; b != NULL; b = next) {
        next = b->next;
        qjs_stack_chunk_free(b->sss);
        FreeMem(b, sizeof(*b));
    }
    entry_blocks = NULL;
}
