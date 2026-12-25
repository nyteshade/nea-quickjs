/*
 * qjs_funcs.h - LVO prototypes for StartUp.c FuncTab
 *
 * Order and registers follow library/vbcc/quickjs_lib.sfd,
 * the ABI Nami and AWebGo already call.
 */

#ifndef QJS_FUNCS_H
#define QJS_FUNCS_H

#include <exec/types.h>
#include "compiler.h"
#include "cutils.h"
#include "quickjs.h"
#include "quickjs-libc.h"

JSRuntime * __ASM__ __SAVE_DS__ QJS_NewRuntime(void);

void __ASM__ __SAVE_DS__ QJS_FreeRuntime(
    __REG__(a0, JSRuntime * rt));

JSContext * __ASM__ __SAVE_DS__ QJS_NewContext(
    __REG__(a0, JSRuntime * rt));

JSContext * __ASM__ __SAVE_DS__ QJS_NewContextRaw(
    __REG__(a0, JSRuntime * rt));

void __ASM__ __SAVE_DS__ QJS_FreeContext(
    __REG__(a0, JSContext * ctx));

const char * __ASM__ __SAVE_DS__ QJS_GetVersion(void);

void __ASM__ __SAVE_DS__ QJS_SetMemoryLimit(
    __REG__(a0, JSRuntime * rt),
    __REG__(d0, ULONG limit));

void __ASM__ __SAVE_DS__ QJS_SetMaxStackSize(
    __REG__(a0, JSRuntime * rt),
    __REG__(d0, ULONG stack_size));

void __ASM__ __SAVE_DS__ QJS_RunGC(
    __REG__(a0, JSRuntime * rt));

int __ASM__ __SAVE_DS__ QJS_AddBaseObjects(
    __REG__(a0, JSContext * ctx));

int __ASM__ __SAVE_DS__ QJS_AddEval(
    __REG__(a0, JSContext * ctx));

int __ASM__ __SAVE_DS__ QJS_AddDate(
    __REG__(a0, JSContext * ctx));

int __ASM__ __SAVE_DS__ QJS_AddRegExp(
    __REG__(a0, JSContext * ctx));

int __ASM__ __SAVE_DS__ QJS_AddJSON(
    __REG__(a0, JSContext * ctx));

int __ASM__ __SAVE_DS__ QJS_AddProxy(
    __REG__(a0, JSContext * ctx));

int __ASM__ __SAVE_DS__ QJS_AddMapSet(
    __REG__(a0, JSContext * ctx));

int __ASM__ __SAVE_DS__ QJS_AddTypedArrays(
    __REG__(a0, JSContext * ctx));

int __ASM__ __SAVE_DS__ QJS_AddPromise(
    __REG__(a0, JSContext * ctx));

int __ASM__ __SAVE_DS__ QJS_AddWeakRef(
    __REG__(a0, JSContext * ctx));

int __ASM__ __SAVE_DS__ QJS_AddDOMException(
    __REG__(a0, JSContext * ctx));

int __ASM__ __SAVE_DS__ QJS_AddPerformance(
    __REG__(a0, JSContext * ctx));

long __ASM__ __SAVE_DS__ QJS_EvalSimple(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, const char * input),
    __REG__(d0, ULONG input_len));

void __ASM__ __SAVE_DS__ QJS_Eval(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, const char * input),
    __REG__(d0, ULONG input_len),
    __REG__(a3, const char * filename),
    __REG__(d1, int eval_flags));

void __ASM__ __SAVE_DS__ QJS_SetRuntimeInfo(
    __REG__(a0, JSRuntime * rt),
    __REG__(a1, const char * info));

void * __ASM__ __SAVE_DS__ QJS_GetRuntimeOpaque(
    __REG__(a0, JSRuntime * rt));

void __ASM__ __SAVE_DS__ QJS_SetRuntimeOpaque(
    __REG__(a0, JSRuntime * rt),
    __REG__(a1, void * opaque));

void __ASM__ __SAVE_DS__ QJS_UpdateStackTop(
    __REG__(a0, JSRuntime * rt));

void __ASM__ __SAVE_DS__ QJS_SetDumpFlags(
    __REG__(a0, JSRuntime * rt),
    __REG__(a1, unsigned long long * flags_ptr));

void __ASM__ __SAVE_DS__ QJS_GetDumpFlags(
    __REG__(a0, JSRuntime * rt),
    __REG__(a1, unsigned long long * result_ptr));

ULONG __ASM__ __SAVE_DS__ QJS_GetGCThreshold(
    __REG__(a0, JSRuntime * rt));

void __ASM__ __SAVE_DS__ QJS_SetGCThreshold(
    __REG__(a0, JSRuntime * rt),
    __REG__(d0, ULONG threshold));

int __ASM__ __SAVE_DS__ QJS_IsLiveObject(
    __REG__(a0, JSRuntime * rt),
    __REG__(a1, JSValue * obj_ptr));

JSContext * __ASM__ __SAVE_DS__ QJS_DupContext(
    __REG__(a0, JSContext * ctx));

void * __ASM__ __SAVE_DS__ QJS_GetContextOpaque(
    __REG__(a0, JSContext * ctx));

void __ASM__ __SAVE_DS__ QJS_SetContextOpaque(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, void * opaque));

JSRuntime * __ASM__ __SAVE_DS__ QJS_GetRuntime(
    __REG__(a0, JSContext * ctx));

void __ASM__ __SAVE_DS__ QJS_SetClassProto(
    __REG__(a0, JSContext * ctx),
    __REG__(d0, ULONG class_id),
    __REG__(a2, JSValue * obj_ptr));

void __ASM__ __SAVE_DS__ QJS_GetClassProto(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(d0, ULONG class_id));

void __ASM__ __SAVE_DS__ QJS_GetFunctionProto(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx));

int __ASM__ __SAVE_DS__ QJS_AddBigInt(
    __REG__(a0, JSContext * ctx));

void __ASM__ __SAVE_DS__ QJS_AddRegExpCompiler(
    __REG__(a0, JSContext * ctx));

int __ASM__ __SAVE_DS__ QJS_IsEqual(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * op1_ptr),
    __REG__(a2, JSValue * op2_ptr));

int __ASM__ __SAVE_DS__ QJS_IsStrictEqual(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * op1_ptr),
    __REG__(a2, JSValue * op2_ptr));

int __ASM__ __SAVE_DS__ QJS_IsSameValue(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * op1_ptr),
    __REG__(a2, JSValue * op2_ptr));

int __ASM__ __SAVE_DS__ QJS_IsSameValueZero(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * op1_ptr),
    __REG__(a2, JSValue * op2_ptr));

void __ASM__ __SAVE_DS__ QJS_ComputeMemoryUsage(
    __REG__(a0, JSRuntime * rt),
    __REG__(a1, void * s));

int __ASM__ __SAVE_DS__ QJS_AddRuntimeFinalizer(
    __REG__(a0, JSRuntime * rt),
    __REG__(a1, void * finalizer),
    __REG__(a2, void * arg));

void __ASM__ __SAVE_DS__ QJS_FreeValue(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * val_ptr));

void __ASM__ __SAVE_DS__ QJS_FreeValueRT(
    __REG__(a0, JSRuntime * rt),
    __REG__(a1, JSValue * val_ptr));

void __ASM__ __SAVE_DS__ QJS_DupValue(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, JSValue * val_ptr));

void __ASM__ __SAVE_DS__ QJS_DupValueRT(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSRuntime * rt),
    __REG__(a2, JSValue * val_ptr));

void __ASM__ __SAVE_DS__ QJS_NewNumber(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, double * d_ptr));

void __ASM__ __SAVE_DS__ QJS_NewBigInt64(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, long long * v_ptr));

void __ASM__ __SAVE_DS__ QJS_NewBigUint64(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, unsigned long long * v_ptr));

void __ASM__ __SAVE_DS__ QJS_NewStringLen(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, const char * str),
    __REG__(d0, ULONG len));

void __ASM__ __SAVE_DS__ QJS_NewAtomString(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, const char * str));

void __ASM__ __SAVE_DS__ QJS_ToString(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, JSValue * val_ptr));

void __ASM__ __SAVE_DS__ QJS_ToPropertyKey(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, JSValue * val_ptr));

const char * __ASM__ __SAVE_DS__ QJS_ToCStringLen2(
    __REG__(a0, JSContext * ctx),
    __REG__(a2, ULONG * plen),
    __REG__(a1, JSValue * val_ptr),
    __REG__(d0, int cesu8));

void __ASM__ __SAVE_DS__ QJS_FreeCString(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, const char * ptr));

int __ASM__ __SAVE_DS__ QJS_ToBool(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * val_ptr));

int __ASM__ __SAVE_DS__ QJS_ToInt32(
    __REG__(a0, JSContext * ctx),
    __REG__(a2, long * pres),
    __REG__(a1, JSValue * val_ptr));

int __ASM__ __SAVE_DS__ QJS_ToInt64(
    __REG__(a0, JSContext * ctx),
    __REG__(a2, long long * pres),
    __REG__(a1, JSValue * val_ptr));

int __ASM__ __SAVE_DS__ QJS_ToFloat64(
    __REG__(a0, JSContext * ctx),
    __REG__(a2, double * pres),
    __REG__(a1, JSValue * val_ptr));

void __ASM__ __SAVE_DS__ QJS_ToNumber(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, JSValue * val_ptr));

void __ASM__ __SAVE_DS__ QJS_NewObject(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx));

void __ASM__ __SAVE_DS__ QJS_NewObjectClass(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(d0, ULONG class_id));

void __ASM__ __SAVE_DS__ QJS_NewObjectProto(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, JSValue * proto_ptr));

void __ASM__ __SAVE_DS__ QJS_NewArray(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx));

int __ASM__ __SAVE_DS__ QJS_IsArray(
    __REG__(a0, JSValue * val_ptr));

int __ASM__ __SAVE_DS__ QJS_IsFunction(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * val_ptr));

int __ASM__ __SAVE_DS__ QJS_IsConstructor(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * val_ptr));

void __ASM__ __SAVE_DS__ QJS_GetGlobalObject(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx));

void __ASM__ __SAVE_DS__ QJS_ToObject(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, JSValue * val_ptr));

void __ASM__ __SAVE_DS__ QJS_Throw(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, JSValue * obj_ptr));

void __ASM__ __SAVE_DS__ QJS_GetException(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx));

int __ASM__ __SAVE_DS__ QJS_HasException(
    __REG__(a0, JSContext * ctx));

int __ASM__ __SAVE_DS__ QJS_IsError(
    __REG__(a0, JSValue * val_ptr));

void __ASM__ __SAVE_DS__ QJS_NewError(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx));

void __ASM__ __SAVE_DS__ QJS_ThrowOutOfMemory(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx));

int __ASM__ __SAVE_DS__ QJS_DetectModule(
    __REG__(a0, const char * input),
    __REG__(d0, ULONG input_len));

void * __ASM__ __SAVE_DS__ QJS_Malloc(
    __REG__(a0, JSContext * ctx),
    __REG__(d0, ULONG size));

void __ASM__ __SAVE_DS__ QJS_Free(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, void * ptr));

void * __ASM__ __SAVE_DS__ QJS_Realloc(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, void * ptr),
    __REG__(d0, ULONG size));

void * __ASM__ __SAVE_DS__ QJS_Calloc(
    __REG__(a0, JSContext * ctx),
    __REG__(d0, ULONG count),
    __REG__(d1, ULONG size));

void * __ASM__ __SAVE_DS__ QJS_Mallocz(
    __REG__(a0, JSContext * ctx),
    __REG__(d0, ULONG size));

char * __ASM__ __SAVE_DS__ QJS_Strdup(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, const char * str));

void __ASM__ __SAVE_DS__ QJS_GetProperty(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, JSValue * this_ptr),
    __REG__(d0, ULONG prop));

void __ASM__ __SAVE_DS__ QJS_GetPropertyUint32(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, JSValue * this_ptr),
    __REG__(d0, ULONG idx));

void __ASM__ __SAVE_DS__ QJS_GetPropertyStr(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, JSValue * this_ptr),
    __REG__(a3, const char * prop_str));

void __ASM__ __SAVE_DS__ QJS_GetPropertyInt64(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, JSValue * this_ptr),
    __REG__(d0, LONG idx));

int __ASM__ __SAVE_DS__ QJS_SetProperty(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * this_ptr),
    __REG__(d0, ULONG prop),
    __REG__(a2, JSValue * val_ptr));

int __ASM__ __SAVE_DS__ QJS_SetPropertyUint32(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * this_ptr),
    __REG__(d0, ULONG idx),
    __REG__(a2, JSValue * val_ptr));

int __ASM__ __SAVE_DS__ QJS_SetPropertyStr(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * this_ptr),
    __REG__(a2, const char * prop_str),
    __REG__(a3, JSValue * val_ptr));

int __ASM__ __SAVE_DS__ QJS_HasProperty(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * this_ptr),
    __REG__(d0, ULONG prop));

int __ASM__ __SAVE_DS__ QJS_DeleteProperty(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * obj_ptr),
    __REG__(d0, ULONG prop),
    __REG__(d1, int flags));

int __ASM__ __SAVE_DS__ QJS_SetPrototype(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * obj_ptr),
    __REG__(a2, JSValue * proto_ptr));

void __ASM__ __SAVE_DS__ QJS_GetPrototype(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, JSValue * val_ptr));

int __ASM__ __SAVE_DS__ QJS_GetLength(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * obj_ptr),
    __REG__(a2, long long * pres));

int __ASM__ __SAVE_DS__ QJS_SetLength(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * obj_ptr),
    __REG__(d0, LONG len));

int __ASM__ __SAVE_DS__ QJS_IsExtensible(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * obj_ptr));

int __ASM__ __SAVE_DS__ QJS_PreventExtensions(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * obj_ptr));

int __ASM__ __SAVE_DS__ QJS_SealObject(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * obj_ptr));

int __ASM__ __SAVE_DS__ QJS_FreezeObject(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * obj_ptr));

int __ASM__ __SAVE_DS__ QJS_DefinePropertyValue(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * this_ptr),
    __REG__(d0, ULONG prop),
    __REG__(a2, JSValue * val_ptr),
    __REG__(d1, int flags));

int __ASM__ __SAVE_DS__ QJS_DefinePropertyValueUint32(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * this_ptr),
    __REG__(d0, ULONG idx),
    __REG__(a2, JSValue * val_ptr),
    __REG__(d1, int flags));

int __ASM__ __SAVE_DS__ QJS_DefinePropertyValueStr(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * this_ptr),
    __REG__(a2, JSValue * val_ptr),
    __REG__(a3, const char * prop_str),
    __REG__(d0, int flags));

int __ASM__ __SAVE_DS__ QJS_SetOpaque(
    __REG__(a1, JSValue * obj_ptr),
    __REG__(a0, void * opaque));

void * __ASM__ __SAVE_DS__ QJS_GetOpaque(
    __REG__(a0, JSValue * obj_ptr),
    __REG__(d0, ULONG class_id));

void * __ASM__ __SAVE_DS__ QJS_GetOpaque2(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * obj_ptr),
    __REG__(d0, ULONG class_id));

int __ASM__ __SAVE_DS__ QJS_GetOwnPropertyNames(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, void ** ptab),
    __REG__(a2, ULONG * plen),
    __REG__(a3, JSValue * obj_ptr),
    __REG__(d0, int flags));

void __ASM__ __SAVE_DS__ QJS_FreePropertyEnum(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, void * tab),
    __REG__(d0, ULONG len));

int __ASM__ __SAVE_DS__ QJS_IsInstanceOf(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * val_ptr),
    __REG__(a2, JSValue * obj_ptr));

ULONG __ASM__ __SAVE_DS__ QJS_NewAtomLen(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, const char * str),
    __REG__(d0, ULONG len));

ULONG __ASM__ __SAVE_DS__ QJS_NewAtom(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, const char * str));

ULONG __ASM__ __SAVE_DS__ QJS_NewAtomUInt32(
    __REG__(a0, JSContext * ctx),
    __REG__(d0, ULONG n));

ULONG __ASM__ __SAVE_DS__ QJS_DupAtom(
    __REG__(a0, JSContext * ctx),
    __REG__(d0, ULONG v));

void __ASM__ __SAVE_DS__ QJS_FreeAtom(
    __REG__(a0, JSContext * ctx),
    __REG__(d0, ULONG v));

void __ASM__ __SAVE_DS__ QJS_AtomToValue(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(d0, ULONG atom));

void __ASM__ __SAVE_DS__ QJS_AtomToString(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(d0, ULONG atom));

const char * __ASM__ __SAVE_DS__ QJS_AtomToCStringLen(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, ULONG * plen),
    __REG__(d0, ULONG atom));

ULONG __ASM__ __SAVE_DS__ QJS_ValueToAtom(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * val_ptr));

void __ASM__ __SAVE_DS__ QJS_EvalFunction(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, JSValue * fun_ptr));

void __ASM__ __SAVE_DS__ QJS_Call(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, JSValue * func_ptr),
    __REG__(a3, JSValue * this_ptr),
    __REG__(d0, int argc),
    __REG__(d1, ULONG argv_addr));

void __ASM__ __SAVE_DS__ QJS_Invoke(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, JSValue * this_ptr),
    __REG__(a3, JSValue * argv),
    __REG__(d0, ULONG atom),
    __REG__(d1, int argc));

void __ASM__ __SAVE_DS__ QJS_CallConstructor(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, JSValue * func_ptr),
    __REG__(a3, JSValue * argv),
    __REG__(d0, int argc));

void __ASM__ __SAVE_DS__ QJS_ParseJSON(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, const char * buf),
    __REG__(a3, const char * filename),
    __REG__(d0, ULONG buf_len));

void __ASM__ __SAVE_DS__ QJS_JSONStringify(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, JSValue * obj_ptr));

unsigned char * __ASM__ __SAVE_DS__ QJS_WriteObject(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, ULONG * psize),
    __REG__(a2, JSValue * obj_ptr),
    __REG__(d0, int flags));

void __ASM__ __SAVE_DS__ QJS_ReadObject(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, const unsigned char * buf),
    __REG__(d0, ULONG buf_len),
    __REG__(d1, int flags));

ULONG __ASM__ __SAVE_DS__ QJS_NewClassID(
    __REG__(a0, JSRuntime * rt),
    __REG__(a1, ULONG * pclass_id));

int __ASM__ __SAVE_DS__ QJS_NewClass(
    __REG__(a0, JSRuntime * rt),
    __REG__(a1, void * class_def),
    __REG__(d0, ULONG class_id));

int __ASM__ __SAVE_DS__ QJS_IsRegisteredClass(
    __REG__(a0, JSRuntime * rt),
    __REG__(d0, ULONG class_id));

ULONG __ASM__ __SAVE_DS__ QJS_GetClassID(
    __REG__(a0, JSValue * val_ptr));

void __ASM__ __SAVE_DS__ QJS_SetModuleLoaderFunc(
    __REG__(a0, JSRuntime * rt),
    __REG__(a1, void * normalize_func),
    __REG__(a2, void * loader_func),
    __REG__(a3, void * opaque));

void __ASM__ __SAVE_DS__ QJS_GetImportMeta(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, void * m));

ULONG __ASM__ __SAVE_DS__ QJS_GetModuleName(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, void * m));

void __ASM__ __SAVE_DS__ QJS_GetModuleNamespace(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, void * m));

void * __ASM__ __SAVE_DS__ QJS_NewCModule(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, const char * name_str),
    __REG__(a2, void * func));

int __ASM__ __SAVE_DS__ QJS_AddModuleExport(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, void * m),
    __REG__(a2, const char * name_str));

int __ASM__ __SAVE_DS__ QJS_SetModuleExport(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, void * m),
    __REG__(a2, const char * export_name),
    __REG__(a3, JSValue * val_ptr));

int __ASM__ __SAVE_DS__ QJS_ResolveModule(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * obj_ptr));

ULONG __ASM__ __SAVE_DS__ QJS_GetScriptOrModuleName(
    __REG__(a0, JSContext * ctx),
    __REG__(d0, int n_stack_levels));

void __ASM__ __SAVE_DS__ QJS_NewCFunction2(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, void * func),
    __REG__(a3, const char * name),
    __REG__(d0, int length),
    __REG__(d1, int cproto),
    __REG__(d2, int magic));

int __ASM__ __SAVE_DS__ QJS_SetConstructor(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * func_ptr),
    __REG__(a2, JSValue * proto_ptr));

int __ASM__ __SAVE_DS__ QJS_SetPropertyFunctionList(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * obj_ptr),
    __REG__(a2, void * tab),
    __REG__(d0, int len));

int __ASM__ __SAVE_DS__ QJS_IsJobPending(
    __REG__(a0, JSRuntime * rt));

int __ASM__ __SAVE_DS__ QJS_ExecutePendingJob(
    __REG__(a0, JSRuntime * rt),
    __REG__(a1, void * pctx));

void __ASM__ __SAVE_DS__ QJS_NewPromiseCapability(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, JSValue * resolving_funcs));

int __ASM__ __SAVE_DS__ QJS_PromiseState(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * promise_ptr));

void __ASM__ __SAVE_DS__ QJS_PromiseResult(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, JSValue * promise_ptr));

int __ASM__ __SAVE_DS__ QJS_IsPromise(
    __REG__(a0, JSValue * val_ptr));

void __ASM__ __SAVE_DS__ QJS_SetInterruptHandler(
    __REG__(a0, JSRuntime * rt),
    __REG__(a1, void * cb),
    __REG__(a2, void * opaque));

void __ASM__ __SAVE_DS__ QJS_SetHostPromiseRejectionTracker(
    __REG__(a0, JSRuntime * rt),
    __REG__(a1, void * cb),
    __REG__(a2, void * opaque));

void __ASM__ __SAVE_DS__ QJS_SetCanBlock(
    __REG__(a0, JSRuntime * rt),
    __REG__(d0, int can_block));

void __ASM__ __SAVE_DS__ QJS_NewArrayBufferCopy(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, const unsigned char * buf),
    __REG__(d0, ULONG len));

unsigned char * __ASM__ __SAVE_DS__ QJS_GetArrayBuffer(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, ULONG * psize),
    __REG__(a2, JSValue * obj_ptr));

int __ASM__ __SAVE_DS__ QJS_IsArrayBuffer(
    __REG__(a0, JSValue * val_ptr));

void __ASM__ __SAVE_DS__ QJS_DetachArrayBuffer(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * obj_ptr));

unsigned char * __ASM__ __SAVE_DS__ QJS_GetUint8Array(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, ULONG * psize),
    __REG__(a2, JSValue * obj_ptr));

void __ASM__ __SAVE_DS__ QJS_NewUint8ArrayCopy(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, const unsigned char * buf),
    __REG__(d0, ULONG len));

int __ASM__ __SAVE_DS__ QJS_IsDate(
    __REG__(a0, JSValue * val_ptr));

int __ASM__ __SAVE_DS__ QJS_IsRegExp(
    __REG__(a0, JSValue * val_ptr));

int __ASM__ __SAVE_DS__ QJS_IsMap(
    __REG__(a0, JSValue * val_ptr));

int __ASM__ __SAVE_DS__ QJS_IsSet(
    __REG__(a0, JSValue * val_ptr));

void __ASM__ __SAVE_DS__ QJS_NewSymbol(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, const char * description),
    __REG__(d0, int is_global));

void __ASM__ __SAVE_DS__ QJS_NewDate(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, double * epoch_ms_ptr));

void __ASM__ __SAVE_DS__ QJS_SetIsHTMLDDA(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * obj_ptr));

int __ASM__ __SAVE_DS__ QJS_SetConstructorBit(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, JSValue * func_ptr),
    __REG__(d0, int val));

void __ASM__ __SAVE_DS__ QJS_LoadModule(
    __REG__(a0, JSValue * result),
    __REG__(a1, JSContext * ctx),
    __REG__(a2, const char * basename),
    __REG__(a3, const char * filename));

void * __ASM__ __SAVE_DS__ QJS_GetLibcOpaque(
    __REG__(a0, JSRuntime * rt));

void __ASM__ __SAVE_DS__ QJS_SetLibcOpaque(
    __REG__(a0, JSRuntime * rt),
    __REG__(a1, void * opaque));

int __ASM__ __SAVE_DS__ QJS_AddModuleExportList(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, void * m),
    __REG__(a2, void * tab),
    __REG__(d0, int len));

int __ASM__ __SAVE_DS__ QJS_SetModuleExportList(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, void * m),
    __REG__(a2, void * tab),
    __REG__(d0, int len));

long __ASM__ __SAVE_DS__ QJS_EvalBuf(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, const char * input),
    __REG__(d0, ULONG input_len),
    __REG__(a2, const char * filename),
    __REG__(d1, int eval_flags));

void * __ASM__ __SAVE_DS__ QJS_InitModuleStd(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, const char * module_name));

void * __ASM__ __SAVE_DS__ QJS_InitModuleOS(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, const char * module_name));

void * __ASM__ __SAVE_DS__ QJS_InitModuleBJSON(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, const char * module_name));

void __ASM__ __SAVE_DS__ QJS_StdInitHandlers(
    __REG__(a0, JSRuntime * rt));

void __ASM__ __SAVE_DS__ QJS_StdFreeHandlers(
    __REG__(a0, JSRuntime * rt));

void __ASM__ __SAVE_DS__ QJS_StdAddHelpers(
    __REG__(a0, JSContext * ctx),
    __REG__(d0, int argc),
    __REG__(a1, char ** argv));

int __ASM__ __SAVE_DS__ QJS_StdLoop(
    __REG__(a0, JSContext * ctx));

void __ASM__ __SAVE_DS__ QJS_StdEvalBinary(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, const void * buf),
    __REG__(d0, ULONG buf_len),
    __REG__(d1, int flags));

void __ASM__ __SAVE_DS__ QJS_StdDumpError(
    __REG__(a0, JSContext * ctx));

void * __ASM__ __SAVE_DS__ QJS_LoadFile(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, ULONG * pbuf_len),
    __REG__(a2, const char * filename));

void __ASM__ __SAVE_DS__ QJS_SetModuleLoader(
    __REG__(a0, JSRuntime * rt));

void __ASM__ __SAVE_DS__ QJS_InstallExtended(
    __REG__(a0, JSContext * ctx));

struct QJSWorker * __ASM__ __SAVE_DS__ QJS_WorkerSpawn(
    __REG__(a0, QJSWorkerJobFn job_fn),
    __REG__(a1, void * user_data),
    __REG__(d0, unsigned long flags));

long __ASM__ __SAVE_DS__ QJS_WorkerPoll(
    __REG__(a0, struct QJSWorker * worker));

long __ASM__ __SAVE_DS__ QJS_WorkerJoin(
    __REG__(a0, struct QJSWorker * worker));

void __ASM__ __SAVE_DS__ QJS_WorkerDestroy(
    __REG__(a0, struct QJSWorker * worker));

struct Library * __ASM__ __SAVE_DS__ QJS_WorkerGetBase(
    __REG__(a0, struct QJSWorker * worker),
    __REG__(d0, unsigned long which));

ULONG __ASM__ __SAVE_DS__ QJS_GetNetCapabilities(void);

void * __ASM__ __SAVE_DS__ QJS_InitModuleNet(
    __REG__(a0, JSContext * ctx),
    __REG__(a1, const char * module_name));

struct Library * __ASM__ __SAVE_DS__ QJS_GetMathBase(
    __REG__(d0, unsigned long which));

void __ASM__ __SAVE_DS__ QJS_InstallChildProcessGlobal(
    __REG__(a0, JSContext * ctx));

void __ASM__ __SAVE_DS__ QJS_InstallCryptoGlobal(
    __REG__(a0, JSContext * ctx));

void __ASM__ __SAVE_DS__ QJS_InstallAmigaFFIGlobal(
    __REG__(a0, JSContext * ctx));

void __ASM__ __SAVE_DS__ QJS_SetStackSizes(
    __REG__(a0, JSRuntime * rt),
    __REG__(d0, ULONG floor),
    __REG__(d1, ULONG chunk),
    __REG__(d2, ULONG cap));

void __ASM__ __SAVE_DS__ QJS_GetStackInfo(
    __REG__(a0, JSRuntime * rt),
    __REG__(a1, void * info),
    __REG__(d0, ULONG size));

#endif /* QJS_FUNCS_H */
