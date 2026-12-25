/*
 * ac_rt.c - compiler runtime for quickjs.library built with AC
 *
 * The shared library is linked without c.o / ac.lib.  These symbols
 * stand in for the C start-up and for abort/_exit, matching the role
 * of library/vbcc/sharedlib_vbcc.c on the VBCC build.
 *
 * SysBase is filled in CustomLibInit from the library base; code that
 * still names the flat exec base finds it here.
 */

#include <exec/types.h>
#include <exec/execbase.h>
#include <exec/lists.h>

struct ExecBase *SysBase = 0;

void
abort(void)
{
    for (;;)
        ;
}

void
_exit(int code)
{
    (void)code;
    for (;;)
        ;
}

void
__exit(int code)
{
    (void)code;
    for (;;)
        ;
}

int
main(void)
{
    return 0;
}

void
__XCEXIT(void)
{
}

/* NewList is a macro in exec headers; the VBCC library called a
 * helper of this name from C.  Keep the same symbol for the AC link. */
void
__NewList(struct ExecBase *sysBase, struct List *list)
{
    (void)sysBase;
    list->lh_Head = (struct Node *)&list->lh_Tail;
    list->lh_Tail = NULL;
    list->lh_TailPred = (struct Node *)&list->lh_Head;
}
