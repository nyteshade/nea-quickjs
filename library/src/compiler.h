/*
 * compiler.h - CLib39x pattern: NDK clib/compiler-specific.h + InitTable
 *
 * Provides __ASM__, __REG__, __SAVE_DS__ for SAS/C and AC.  InitTable and
 * MyDataInit cover toolchains whose exec/initializers.h omit them.
 */

#ifndef QUICKJS_COMPILER_H
#define QUICKJS_COMPILER_H

#include <exec/types.h>
#include <clib/compiler-specific.h>

#ifndef QJS_INITTABLE_DEFINED
#define QJS_INITTABLE_DEFINED 1
struct InitTable
{
    ULONG it_LibSize;
    APTR *it_FuncTable;
    APTR  it_DataTable;
    APTR  it_InitFunc;
};
#endif

struct MyDataInit
{
    ULONG md_Init[19];
};

#endif /* QUICKJS_COMPILER_H */
