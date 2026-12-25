/*
 * LibInit.c - ROMTag, DataTab, L_OpenLibs for quickjs.library
 *
 * CLib39x layout: version strings and the resident live here so a bump
 * does not rebuild StartUp.c.  dos.library is opened because the engine
 * and amiga_compat.c call proto/dos.h entry points, and a library has
 * no c.o auto-open.
 */

#define __USE_SYSBASE
/* Keep timer.h on TimeVal so a later POSIX sys/time.h in this library
 * still owns struct timeval. */
#define __USE_NEW_TIMEVAL__

#include <exec/types.h>
#include <exec/memory.h>
#include <exec/libraries.h>
#include <exec/execbase.h>
#include <exec/resident.h>
#include <exec/initializers.h>
#include <dos/dos.h>
#include <dos/dosextens.h>

#include <proto/exec.h>

#include "quickjsbase.h"
#include "private/qjs_build.h"
#include "compiler.h"

#define QJSLIBNAME "quickjs"
#define QJSLIBVER  " 0.51 (29.3.2026)"

const char QJS_LibName[] = QJSLIBNAME ".library";
const char QJS_LibID[]   = QJSLIBNAME QJSLIBVER;
const char QJS_VerString[] = "\0$VER: " QJSLIBNAME QJSLIBVER;

extern struct ExecBase *SysBase;
extern struct DosLibrary *DOSBase;

ULONG __SAVE_DS__
L_OpenLibs(struct QuickJSBase *base)
{
    SysBase = *((struct ExecBase **)4L);

    if (base != NULL) {
        base->qjs_SysBase = (APTR)SysBase;
        base->qjs_DOSBase = NULL;
    }

    DOSBase = (struct DosLibrary *)OpenLibrary("dos.library", 37);
    if (DOSBase == NULL) {
        return 1;
    }
    if (base != NULL) {
        base->qjs_DOSBase = (APTR)DOSBase;
    }

    return 0;
}

VOID __SAVE_DS__
L_CloseLibs(VOID)
{
    if (DOSBase != NULL) {
        CloseLibrary((struct Library *)DOSBase);
        DOSBase = NULL;
    }
}

extern struct InitTable InitTab;
extern APTR EndResident;

struct Resident ROMTag = {
    RTC_MATCHWORD,
    &ROMTag,
    &EndResident,
    RTF_AUTOINIT,
    QJS_LIB_VERSION,
    NT_LIBRARY,
    0,
    (APTR)QJS_LibName,
    (APTR)QJS_LibID,
    (APTR)&InitTab
};

APTR EndResident;

struct MyDataInit DataTab = {
    0xE000, 8,  NT_LIBRARY,
    0x80,   10, (ULONG)QJS_LibName,
    0xE000, 14, LIBF_SUMUSED | LIBF_CHANGED,
    0xE000, 20, QJS_LIB_VERSION,
    0xE000, 22, QJS_LIB_REVISION,
    0x80,   24, (ULONG)QJS_LibID,
    (ULONG)0
};

#ifdef __SASC
void __regargs __chkabort(void) { }
void __regargs _CXBRK(void)     { }
#endif
