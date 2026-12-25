/*
 * quickjsbase.h - library base for quickjs.library (CLib39x)
 *
 * Callers keep struct Library *QuickJSBase.  Extra fields sit after the
 * standard Library node so OpenLibrary still returns a usable base.
 */

#ifndef QUICKJSBASE_H
#define QUICKJSBASE_H

#include <exec/types.h>
#include <exec/libraries.h>
#include <dos/dos.h>

struct QuickJSBase
{
    struct Library qjs_Lib;
    BPTR           qjs_SegList;
    APTR           qjs_SysBase;
    APTR           qjs_DOSBase;
};

#endif /* QUICKJSBASE_H */
