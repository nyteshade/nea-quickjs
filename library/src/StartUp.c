/*
 * StartUp.c - LVO trap and FuncTab for quickjs.library (CLib39x)
 *
 * FuncTab order MUST match library/fd/quickjs_lib.fd and
 * library/include/pragmas/quickjs_pragmas.h.  New vectors append.
 * StartUp.o is first in the link so LibStart is the hunk entry:
 * running the library as a program returns immediately.
 */

#define __USE_SYSBASE
/* POSIX timeval (tv_sec/tv_usec).  dosextens.h pulls devices/timer.h,
 * which otherwise defines struct timeval as tv_secs/tv_micro.  The
 * engine headers included via qjs_funcs.h need the POSIX layout. */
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
#include "qjs_funcs.h"
#include "qjs_entry.h"

extern ULONG __SAVE_DS__ L_OpenLibs(struct QuickJSBase *base);
extern VOID __SAVE_DS__ L_CloseLibs(VOID);

extern struct Resident ROMTag;
extern const char QJS_LibName[];
extern const char QJS_LibID[];
extern struct MyDataInit DataTab;

struct QuickJSBase *QuickJSLibBase = NULL;

/* proto/exec.h and proto/dos.h in the engine objects read these. */
struct ExecBase *SysBase = NULL;
struct DosLibrary *DOSBase = NULL;

LONG __ASM__ LibStart(void);
struct QuickJSBase * __ASM__ __SAVE_DS__ InitLib(
    __REG__(a6, struct ExecBase *sysbase),
    __REG__(a0, BPTR seglist),
    __REG__(d0, struct QuickJSBase *base));
struct QuickJSBase * __ASM__ __SAVE_DS__ OpenLib(
    __REG__(a6, struct QuickJSBase *base));
BPTR __ASM__ __SAVE_DS__ CloseLib(
    __REG__(a6, struct QuickJSBase *base));
BPTR __ASM__ __SAVE_DS__ ExpungeLib(
    __REG__(a6, struct QuickJSBase *base));
ULONG __ASM__ ExtFuncLib(void);

APTR FuncTab[];

struct InitTable InitTab = {
    (ULONG)sizeof(struct QuickJSBase),
    (APTR *)FuncTab,
    (APTR)&DataTab,
    (APTR)InitLib
};

APTR FuncTab[] = {
    (APTR)OpenLib,
    (APTR)CloseLib,
    (APTR)ExpungeLib,
    (APTR)ExtFuncLib,
    (APTR)QJS_NewRuntime,
    (APTR)QJS_FreeRuntime,
    (APTR)QJS_SetMemoryLimit,
    (APTR)QJS_SetMaxStackSize,
    (APTR)QJS_RunGC,
    (APTR)QJS_SetRuntimeInfo,
    (APTR)QJS_GetRuntimeOpaque,
    (APTR)QJS_SetRuntimeOpaque,
    (APTR)QJS_UpdateStackTop,
    (APTR)QJS_IsLiveObject,
    (APTR)QJS_NewContext,
    (APTR)QJS_FreeContext,
    (APTR)QJS_DupContext,
    (APTR)QJS_GetRuntime,
    (APTR)QJS_GetContextOpaque,
    (APTR)QJS_SetContextOpaque,
    (APTR)QJS_NewContextRaw,
    (APTR)QJS_AddIntrinsicBaseObjects,
    (APTR)QJS_AddIntrinsicDate,
    (APTR)QJS_AddIntrinsicEval,
    (APTR)QJS_AddIntrinsicRegExpCompiler,
    (APTR)QJS_AddIntrinsicRegExp,
    (APTR)QJS_AddIntrinsicJSON,
    (APTR)QJS_AddIntrinsicProxy,
    (APTR)QJS_AddIntrinsicMapSet,
    (APTR)QJS_AddIntrinsicTypedArrays,
    (APTR)QJS_AddIntrinsicPromise,
    (APTR)QJS_AddIntrinsicBigInt,
    (APTR)QJS_AddIntrinsicWeakRef,
    (APTR)QJS_AddPerformance,
    (APTR)QJS_AddIntrinsicDOMException,
    (APTR)QJS_Eval,
    (APTR)QJS_EvalThis,
    (APTR)QJS_EvalFunction,
    (APTR)QJS_DetectModule,
    (APTR)QJS_ResolveModule,
    (APTR)QJS_NewInt32,
    (APTR)QJS_NewFloat64,
    (APTR)QJS_NewString,
    (APTR)QJS_NewStringLen,
    (APTR)QJS_NewBool,
    (APTR)QJS_NewObject,
    (APTR)QJS_NewArray,
    (APTR)QJS_NewNumber,
    (APTR)QJS_NewAtomString,
    (APTR)QJS_NewObjectProto,
    (APTR)QJS_NewObjectClass,
    (APTR)QJS_NewObjectProtoClass,
    (APTR)QJS_NewError,
    (APTR)QJS_NewDate,
    (APTR)QJS_NewSymbol,
    (APTR)QJS_ToCString,
    (APTR)QJS_FreeCString,
    (APTR)QJS_ToCStringLen2,
    (APTR)QJS_ToInt32,
    (APTR)QJS_ToFloat64,
    (APTR)QJS_ToBool,
    (APTR)QJS_ToNumber,
    (APTR)QJS_ToString,
    (APTR)QJS_ToPropertyKey,
    (APTR)QJS_ToObject,
    (APTR)QJS_IsNumber,
    (APTR)QJS_IsString,
    (APTR)QJS_IsObject,
    (APTR)QJS_IsUndefined,
    (APTR)QJS_IsNull,
    (APTR)QJS_IsException,
    (APTR)QJS_IsError,
    (APTR)QJS_IsFunction,
    (APTR)QJS_IsConstructor,
    (APTR)QJS_IsArray,
    (APTR)QJS_IsProxy,
    (APTR)QJS_IsPromise,
    (APTR)QJS_IsDate,
    (APTR)QJS_IsRegExp,
    (APTR)QJS_IsMap,
    (APTR)QJS_IsSet,
    (APTR)QJS_IsDataView,
    (APTR)QJS_IsArrayBuffer,
    (APTR)QJS_FreeValue,
    (APTR)QJS_FreeValueRT,
    (APTR)QJS_DupValue,
    (APTR)QJS_DupValueRT,
    (APTR)QJS_GetPropertyStr,
    (APTR)QJS_SetPropertyStr,
    (APTR)QJS_GetProperty,
    (APTR)QJS_SetProperty,
    (APTR)QJS_GetPropertyUint32,
    (APTR)QJS_SetPropertyUint32,
    (APTR)QJS_HasProperty,
    (APTR)QJS_DeleteProperty,
    (APTR)QJS_GetOwnPropertyNames,
    (APTR)QJS_FreePropertyEnum,
    (APTR)QJS_DefinePropertyValue,
    (APTR)QJS_DefinePropertyValueStr,
    (APTR)QJS_DefinePropertyValueUint32,
    (APTR)QJS_DefinePropertyGetSet,
    (APTR)QJS_GetOwnProperty,
    (APTR)QJS_DefineProperty,
    (APTR)QJS_SetPrototype,
    (APTR)QJS_GetPrototype,
    (APTR)QJS_IsExtensible,
    (APTR)QJS_PreventExtensions,
    (APTR)QJS_SealObject,
    (APTR)QJS_FreezeObject,
    (APTR)QJS_SetConstructorBit,
    (APTR)QJS_SetConstructor,
    (APTR)QJS_Call,
    (APTR)QJS_CallConstructor,
    (APTR)QJS_Invoke,
    (APTR)QJS_Throw,
    (APTR)QJS_GetException,
    (APTR)QJS_HasException,
    (APTR)QJS_IsUncatchableError,
    (APTR)QJS_SetUncatchableError,
    (APTR)QJS_ClearUncatchableError,
    (APTR)QJS_ResetUncatchableError,
    (APTR)QJS_ThrowOutOfMemory,
    (APTR)QJS_ThrowTypeErrorMsg,
    (APTR)QJS_ThrowRangeErrorMsg,
    (APTR)QJS_ThrowReferenceErrorMsg,
    (APTR)QJS_ThrowSyntaxErrorMsg,
    (APTR)QJS_ThrowInternalErrorMsg,
    (APTR)QJS_NewAtom,
    (APTR)QJS_NewAtomLen,
    (APTR)QJS_NewAtomUInt32,
    (APTR)QJS_DupAtom,
    (APTR)QJS_FreeAtom,
    (APTR)QJS_AtomToValue,
    (APTR)QJS_AtomToString,
    (APTR)QJS_ValueToAtom,
    (APTR)QJS_GetGlobalObject,
    (APTR)QJS_ParseJSON,
    (APTR)QJS_JSONStringify,
    (APTR)QJS_NewArrayBufferCopy,
    (APTR)QJS_GetArrayBuffer,
    (APTR)QJS_DetachArrayBuffer,
    (APTR)QJS_GetUint8Array,
    (APTR)QJS_NewUint8ArrayCopy,
    (APTR)QJS_NewTypedArray,
    (APTR)QJS_GetTypedArrayBuffer,
    (APTR)QJS_GetTypedArrayType,
    (APTR)QJS_NewPromiseCapability,
    (APTR)QJS_PromiseState,
    (APTR)QJS_PromiseResult,
    (APTR)QJS_NewSettledPromise,
    (APTR)QJS_NewCModule,
    (APTR)QJS_AddModuleExport,
    (APTR)QJS_SetModuleExport,
    (APTR)QJS_GetModuleName,
    (APTR)QJS_GetImportMeta,
    (APTR)QJS_GetModuleNamespace,
    (APTR)QJS_LoadModule,
    (APTR)QJS_NewCFunction2,
    (APTR)QJS_NewCFunctionData,
    (APTR)QJS_SetPropertyFunctionList,
    (APTR)QJS_NewClassID,
    (APTR)QJS_NewClass,
    (APTR)QJS_GetClassID,
    (APTR)QJS_IsRegisteredClass,
    (APTR)QJS_SetClassProto,
    (APTR)QJS_GetClassProto,
    (APTR)QJS_SetOpaque,
    (APTR)QJS_GetOpaque,
    (APTR)QJS_GetOpaque2,
    (APTR)QJS_GetClassName,
    (APTR)QJS_Malloc,
    (APTR)QJS_Free,
    (APTR)QJS_Realloc,
    (APTR)QJS_Mallocz,
    (APTR)QJS_Strdup,
    (APTR)QJS_FreeCStringRT,
    (APTR)QJS_WriteObject,
    (APTR)QJS_ReadObject,
    (APTR)QJS_IsJobPending,
    (APTR)QJS_ExecutePendingJob,
    (APTR)QJS_IsEqual,
    (APTR)QJS_IsStrictEqual,
    (APTR)QJS_IsSameValue,
    (APTR)QJS_IsInstanceOf,
    (APTR)QJS_InitModuleStd,
    (APTR)QJS_InitModuleOs,
    (APTR)QJS_StdAddHelpers,
    (APTR)QJS_StdInitHandlers,
    (APTR)QJS_StdFreeHandlers,
    (APTR)QJS_StdLoop,
    (APTR)QJS_StdDumpError,
    (APTR)QJS_StdEvalBinary,
    (APTR)QJS_GetVersion,
    (APTR)QJS_ComputeMemoryUsage,
    (APTR)QJS_GetScriptOrModuleName,
    (APTR)QJS_SetDumpFlags,
    (APTR)QJS_GetGCThreshold,
    (APTR)QJS_SetGCThreshold,
    (APTR)QJS_NewProxy,
    (APTR)QJS_GetProxyTarget,
    (APTR)QJS_GetProxyHandler,
    (APTR)QJS_SetIsHTMLDDA,
    (APTR)QJS_SetInterruptHandler,
    (APTR)QJS_SetModuleLoaderFunc,
    (APTR)QJS_SetCanBlock,
    (APTR)QJS_EnqueueJob,
    (APTR)QJS_MarkValue,
    (APTR)QJS_AddRuntimeFinalizer,
    (APTR)QJS_NewObjectFrom,
    (APTR)QJS_NewObjectFromStr,
    (APTR)QJS_NewArrayFrom,
    (APTR)QJS_SetLength,
    (APTR)QJS_PrintValue,
    (APTR)QJS_Eval2,
    (APTR)QJS_IsImmutableArrayBuffer,
    (APTR)QJS_SetImmutableArrayBuffer,
    (APTR)((LONG)-1)
};

LONG
__ASM__ LibStart(void)
{
    return -1;
}

struct QuickJSBase *
__ASM__ __SAVE_DS__ InitLib(
    __REG__(a6, struct ExecBase *sysbase),
    __REG__(a0, BPTR seglist),
    __REG__(d0, struct QuickJSBase *base))
{
    QuickJSLibBase = base;

    base->qjs_Lib.lib_Node.ln_Type = NT_LIBRARY;
    base->qjs_Lib.lib_Flags = LIBF_SUMUSED | LIBF_CHANGED;
    base->qjs_Lib.lib_Version = QJS_LIB_VERSION;
    base->qjs_Lib.lib_Revision = QJS_LIB_REVISION;
    base->qjs_Lib.lib_IdString = (STRPTR)QJS_LibID;

    base->qjs_SysBase = (APTR)sysbase;
    base->qjs_SegList = seglist;

    if (L_OpenLibs(base) != 0) {
        return (struct QuickJSBase *)NULL;
    }

    /* Every function runs on a big enough stack: qjs_entry.s. */
    if (qjs_entry_patch(&base->qjs_Lib) != 0) {
        L_CloseLibs();
        return (struct QuickJSBase *)NULL;
    }

    return base;
}

struct QuickJSBase *
__ASM__ __SAVE_DS__ OpenLib(__REG__(a6, struct QuickJSBase *base))
{
    QuickJSLibBase = base;
    base->qjs_Lib.lib_OpenCnt++;
    base->qjs_Lib.lib_Flags &= ~LIBF_DELEXP;
    return base;
}

BPTR
__ASM__ __SAVE_DS__ CloseLib(__REG__(a6, struct QuickJSBase *base))
{
    base->qjs_Lib.lib_OpenCnt--;

    if (base->qjs_Lib.lib_OpenCnt == 0) {
        if (base->qjs_Lib.lib_Flags & LIBF_DELEXP) {
            return ExpungeLib(base);
        }
    }

    return 0;
}

BPTR
__ASM__ __SAVE_DS__ ExpungeLib(__REG__(a6, struct QuickJSBase *base))
{
    BPTR seg;

    if (base->qjs_Lib.lib_OpenCnt != 0) {
        base->qjs_Lib.lib_Flags |= LIBF_DELEXP;
        return 0;
    }

    seg = base->qjs_SegList;

    qjs_entry_cleanup();
    L_CloseLibs();

    Remove(&base->qjs_Lib.lib_Node);
    FreeMem((APTR)((BYTE *)base - base->qjs_Lib.lib_NegSize),
            base->qjs_Lib.lib_NegSize + base->qjs_Lib.lib_PosSize);

    QuickJSLibBase = NULL;
    SysBase = NULL;

    return seg;
}

ULONG
__ASM__ ExtFuncLib(void)
{
    return 0;
}
