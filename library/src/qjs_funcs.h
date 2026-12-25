/*
 * qjs_funcs.h - prototypes of the functions in StartUp.c's FuncTab
 *
 * Same functions, order and registers as library/fd/quickjs_lib.fd and
 * library/include/pragmas/quickjs_pragmas.h, which the callers use.  They
 * are defined in quickjs_library.c: change both files together.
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
    __REG__(a0, JSRuntime *rt));

void __ASM__ __SAVE_DS__ QJS_SetMemoryLimit(
    __REG__(a0, JSRuntime *rt),
    __REG__(d0, ULONG limit));

void __ASM__ __SAVE_DS__ QJS_SetMaxStackSize(
    __REG__(a0, JSRuntime *rt),
    __REG__(d0, ULONG stack_size));

void __ASM__ __SAVE_DS__ QJS_RunGC(
    __REG__(a0, JSRuntime *rt));

void __ASM__ __SAVE_DS__ QJS_SetRuntimeInfo(
    __REG__(a0, JSRuntime *rt),
    __REG__(a1, const char *info));

void * __ASM__ __SAVE_DS__ QJS_GetRuntimeOpaque(
    __REG__(a0, JSRuntime *rt));

void __ASM__ __SAVE_DS__ QJS_SetRuntimeOpaque(
    __REG__(a0, JSRuntime *rt),
    __REG__(a1, void *opaque));

void __ASM__ __SAVE_DS__ QJS_UpdateStackTop(
    __REG__(a0, JSRuntime *rt));

int __ASM__ __SAVE_DS__ QJS_IsLiveObject(
    __REG__(a0, JSRuntime *rt),
    __REG__(a1, const JSValue *obj));

JSContext * __ASM__ __SAVE_DS__ QJS_NewContext(
    __REG__(a0, JSRuntime *rt));

void __ASM__ __SAVE_DS__ QJS_FreeContext(
    __REG__(a0, JSContext *ctx));

JSContext * __ASM__ __SAVE_DS__ QJS_DupContext(
    __REG__(a0, JSContext *ctx));

JSRuntime * __ASM__ __SAVE_DS__ QJS_GetRuntime(
    __REG__(a0, JSContext *ctx));

void * __ASM__ __SAVE_DS__ QJS_GetContextOpaque(
    __REG__(a0, JSContext *ctx));

void __ASM__ __SAVE_DS__ QJS_SetContextOpaque(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, void *opaque));

JSContext * __ASM__ __SAVE_DS__ QJS_NewContextRaw(
    __REG__(a0, JSRuntime *rt));

int __ASM__ __SAVE_DS__ QJS_AddIntrinsicBaseObjects(
    __REG__(a0, JSContext *ctx));

int __ASM__ __SAVE_DS__ QJS_AddIntrinsicDate(
    __REG__(a0, JSContext *ctx));

int __ASM__ __SAVE_DS__ QJS_AddIntrinsicEval(
    __REG__(a0, JSContext *ctx));

void __ASM__ __SAVE_DS__ QJS_AddIntrinsicRegExpCompiler(
    __REG__(a0, JSContext *ctx));

int __ASM__ __SAVE_DS__ QJS_AddIntrinsicRegExp(
    __REG__(a0, JSContext *ctx));

int __ASM__ __SAVE_DS__ QJS_AddIntrinsicJSON(
    __REG__(a0, JSContext *ctx));

int __ASM__ __SAVE_DS__ QJS_AddIntrinsicProxy(
    __REG__(a0, JSContext *ctx));

int __ASM__ __SAVE_DS__ QJS_AddIntrinsicMapSet(
    __REG__(a0, JSContext *ctx));

int __ASM__ __SAVE_DS__ QJS_AddIntrinsicTypedArrays(
    __REG__(a0, JSContext *ctx));

int __ASM__ __SAVE_DS__ QJS_AddIntrinsicPromise(
    __REG__(a0, JSContext *ctx));

int __ASM__ __SAVE_DS__ QJS_AddIntrinsicBigInt(
    __REG__(a0, JSContext *ctx));

int __ASM__ __SAVE_DS__ QJS_AddIntrinsicWeakRef(
    __REG__(a0, JSContext *ctx));

int __ASM__ __SAVE_DS__ QJS_AddPerformance(
    __REG__(a0, JSContext *ctx));

int __ASM__ __SAVE_DS__ QJS_AddIntrinsicDOMException(
    __REG__(a0, JSContext *ctx));

void __ASM__ __SAVE_DS__ QJS_Eval(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *input),
    __REG__(d0, ULONG input_len),
    __REG__(a3, const char *filename),
    __REG__(d1, int eval_flags));

void __ASM__ __SAVE_DS__ QJS_EvalThis(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *this_obj),
    __REG__(a3, const char *input),
    __REG__(d0, ULONG input_len),
    __REG__(d1, const char *filename),
    __REG__(d2, int eval_flags));

void __ASM__ __SAVE_DS__ QJS_EvalFunction(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, JSValue *fun_obj));

int __ASM__ __SAVE_DS__ QJS_DetectModule(
    __REG__(a0, const char *input),
    __REG__(d0, ULONG input_len));

int __ASM__ __SAVE_DS__ QJS_ResolveModule(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *obj));

void __ASM__ __SAVE_DS__ QJS_NewInt32(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(d0, int val));

void __ASM__ __SAVE_DS__ QJS_NewFloat64(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const double *dval));

void __ASM__ __SAVE_DS__ QJS_NewString(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *str));

void __ASM__ __SAVE_DS__ QJS_NewStringLen(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *str),
    __REG__(d0, ULONG len));

void __ASM__ __SAVE_DS__ QJS_NewBool(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(d0, int val));

void __ASM__ __SAVE_DS__ QJS_NewObject(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx));

void __ASM__ __SAVE_DS__ QJS_NewArray(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx));

void __ASM__ __SAVE_DS__ QJS_NewNumber(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const double *dval));

void __ASM__ __SAVE_DS__ QJS_NewAtomString(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *str));

void __ASM__ __SAVE_DS__ QJS_NewObjectProto(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *proto));

void __ASM__ __SAVE_DS__ QJS_NewObjectClass(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(d0, JSClassID class_id));

void __ASM__ __SAVE_DS__ QJS_NewObjectProtoClass(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *proto),
    __REG__(d0, JSClassID class_id));

void __ASM__ __SAVE_DS__ QJS_NewError(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx));

void __ASM__ __SAVE_DS__ QJS_NewDate(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const double *epoch_ms));

void __ASM__ __SAVE_DS__ QJS_NewSymbol(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *description),
    __REG__(d0, int is_global));

const char * __ASM__ __SAVE_DS__ QJS_ToCString(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *val));

void __ASM__ __SAVE_DS__ QJS_FreeCString(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const char *str));

const char * __ASM__ __SAVE_DS__ QJS_ToCStringLen2(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, ULONG *plen),
    __REG__(a2, const JSValue *val),
    __REG__(d0, int cesu8));

int __ASM__ __SAVE_DS__ QJS_ToInt32(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, long *pres),
    __REG__(a2, const JSValue *val));

int __ASM__ __SAVE_DS__ QJS_ToFloat64(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, double *pres),
    __REG__(a2, const JSValue *val));

int __ASM__ __SAVE_DS__ QJS_ToBool(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *val));

void __ASM__ __SAVE_DS__ QJS_ToNumber(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *val));

void __ASM__ __SAVE_DS__ QJS_ToString(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *val));

void __ASM__ __SAVE_DS__ QJS_ToPropertyKey(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *val));

void __ASM__ __SAVE_DS__ QJS_ToObject(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *val));

int __ASM__ __SAVE_DS__ QJS_IsNumber(
    __REG__(a0, const JSValue *val));

int __ASM__ __SAVE_DS__ QJS_IsString(
    __REG__(a0, const JSValue *val));

int __ASM__ __SAVE_DS__ QJS_IsObject(
    __REG__(a0, const JSValue *val));

int __ASM__ __SAVE_DS__ QJS_IsUndefined(
    __REG__(a0, const JSValue *val));

int __ASM__ __SAVE_DS__ QJS_IsNull(
    __REG__(a0, const JSValue *val));

int __ASM__ __SAVE_DS__ QJS_IsException(
    __REG__(a0, const JSValue *val));

int __ASM__ __SAVE_DS__ QJS_IsError(
    __REG__(a0, const JSValue *val));

int __ASM__ __SAVE_DS__ QJS_IsFunction(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *val));

int __ASM__ __SAVE_DS__ QJS_IsConstructor(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *val));

int __ASM__ __SAVE_DS__ QJS_IsArray(
    __REG__(a0, const JSValue *val));

int __ASM__ __SAVE_DS__ QJS_IsProxy(
    __REG__(a0, const JSValue *val));

int __ASM__ __SAVE_DS__ QJS_IsPromise(
    __REG__(a0, const JSValue *val));

int __ASM__ __SAVE_DS__ QJS_IsDate(
    __REG__(a0, const JSValue *val));

int __ASM__ __SAVE_DS__ QJS_IsRegExp(
    __REG__(a0, const JSValue *val));

int __ASM__ __SAVE_DS__ QJS_IsMap(
    __REG__(a0, const JSValue *val));

int __ASM__ __SAVE_DS__ QJS_IsSet(
    __REG__(a0, const JSValue *val));

int __ASM__ __SAVE_DS__ QJS_IsDataView(
    __REG__(a0, const JSValue *val));

int __ASM__ __SAVE_DS__ QJS_IsArrayBuffer(
    __REG__(a0, const JSValue *obj));

void __ASM__ __SAVE_DS__ QJS_FreeValue(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, JSValue *val));

void __ASM__ __SAVE_DS__ QJS_FreeValueRT(
    __REG__(a0, JSRuntime *rt),
    __REG__(a1, JSValue *val));

void __ASM__ __SAVE_DS__ QJS_DupValue(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *val));

void __ASM__ __SAVE_DS__ QJS_DupValueRT(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSRuntime *rt),
    __REG__(a2, const JSValue *val));

void __ASM__ __SAVE_DS__ QJS_GetPropertyStr(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *this_obj),
    __REG__(a3, const char *prop));

int __ASM__ __SAVE_DS__ QJS_SetPropertyStr(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *this_obj),
    __REG__(a2, const char *prop),
    __REG__(a3, JSValue *val));

void __ASM__ __SAVE_DS__ QJS_GetProperty(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *this_obj),
    __REG__(d0, JSAtom prop));

int __ASM__ __SAVE_DS__ QJS_SetProperty(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *this_obj),
    __REG__(d0, JSAtom prop),
    __REG__(a2, JSValue *val));

void __ASM__ __SAVE_DS__ QJS_GetPropertyUint32(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *this_obj),
    __REG__(d0, ULONG idx));

int __ASM__ __SAVE_DS__ QJS_SetPropertyUint32(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *this_obj),
    __REG__(d0, ULONG idx),
    __REG__(a2, JSValue *val));

int __ASM__ __SAVE_DS__ QJS_HasProperty(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *this_obj),
    __REG__(d0, JSAtom prop));

int __ASM__ __SAVE_DS__ QJS_DeleteProperty(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *obj),
    __REG__(d0, JSAtom prop),
    __REG__(d1, int flags));

int __ASM__ __SAVE_DS__ QJS_GetOwnPropertyNames(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, JSPropertyEnum **ptab),
    __REG__(a2, ULONG *plen),
    __REG__(a3, const JSValue *obj),
    __REG__(d0, int flags));

void __ASM__ __SAVE_DS__ QJS_FreePropertyEnum(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, JSPropertyEnum *tab),
    __REG__(d0, ULONG len));

int __ASM__ __SAVE_DS__ QJS_DefinePropertyValue(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *this_obj),
    __REG__(d0, JSAtom prop),
    __REG__(a2, JSValue *val),
    __REG__(d1, int flags));

int __ASM__ __SAVE_DS__ QJS_DefinePropertyValueStr(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *this_obj),
    __REG__(a2, const char *prop),
    __REG__(a3, JSValue *val),
    __REG__(d0, int flags));

int __ASM__ __SAVE_DS__ QJS_DefinePropertyValueUint32(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *this_obj),
    __REG__(d0, ULONG idx),
    __REG__(a2, JSValue *val),
    __REG__(d1, int flags));

int __ASM__ __SAVE_DS__ QJS_DefinePropertyGetSet(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *this_obj),
    __REG__(d0, JSAtom prop),
    __REG__(a2, JSValue *getter),
    __REG__(a3, JSValue *setter),
    __REG__(d1, int flags));

int __ASM__ __SAVE_DS__ QJS_GetOwnProperty(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, JSPropertyDescriptor *desc),
    __REG__(a2, const JSValue *obj),
    __REG__(d0, JSAtom prop));

int __ASM__ __SAVE_DS__ QJS_DefineProperty(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *this_obj),
    __REG__(d0, JSAtom prop),
    __REG__(a2, const JSValue *val),
    __REG__(a3, const JSValue *getter),
    __REG__(d1, const JSValue *setter),
    __REG__(d2, int flags));

int __ASM__ __SAVE_DS__ QJS_SetPrototype(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *obj),
    __REG__(a2, const JSValue *proto_val));

void __ASM__ __SAVE_DS__ QJS_GetPrototype(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *val));

int __ASM__ __SAVE_DS__ QJS_IsExtensible(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *obj));

int __ASM__ __SAVE_DS__ QJS_PreventExtensions(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *obj));

int __ASM__ __SAVE_DS__ QJS_SealObject(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *obj));

int __ASM__ __SAVE_DS__ QJS_FreezeObject(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *obj));

int __ASM__ __SAVE_DS__ QJS_SetConstructorBit(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *func_obj),
    __REG__(d0, int val));

int __ASM__ __SAVE_DS__ QJS_SetConstructor(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *func_obj),
    __REG__(a2, const JSValue *proto));

void __ASM__ __SAVE_DS__ QJS_Call(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *func_obj),
    __REG__(a3, const JSValue *this_obj),
    __REG__(d0, int argc),
    __REG__(d1, JSValueConst *argv));

void __ASM__ __SAVE_DS__ QJS_CallConstructor(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *func_obj),
    __REG__(d0, int argc),
    __REG__(d1, JSValueConst *argv));

void __ASM__ __SAVE_DS__ QJS_Invoke(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *this_val),
    __REG__(d0, JSAtom atom),
    __REG__(d1, int argc),
    __REG__(d2, JSValueConst *argv));

void __ASM__ __SAVE_DS__ QJS_Throw(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, JSValue *obj));

void __ASM__ __SAVE_DS__ QJS_GetException(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx));

int __ASM__ __SAVE_DS__ QJS_HasException(
    __REG__(a0, JSContext *ctx));

int __ASM__ __SAVE_DS__ QJS_IsUncatchableError(
    __REG__(a0, const JSValue *val));

void __ASM__ __SAVE_DS__ QJS_SetUncatchableError(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *val));

void __ASM__ __SAVE_DS__ QJS_ClearUncatchableError(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *val));

void __ASM__ __SAVE_DS__ QJS_ResetUncatchableError(
    __REG__(a0, JSContext *ctx));

void __ASM__ __SAVE_DS__ QJS_ThrowOutOfMemory(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx));

void __ASM__ __SAVE_DS__ QJS_ThrowTypeErrorMsg(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *msg));

void __ASM__ __SAVE_DS__ QJS_ThrowRangeErrorMsg(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *msg));

void __ASM__ __SAVE_DS__ QJS_ThrowReferenceErrorMsg(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *msg));

void __ASM__ __SAVE_DS__ QJS_ThrowSyntaxErrorMsg(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *msg));

void __ASM__ __SAVE_DS__ QJS_ThrowInternalErrorMsg(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *msg));

JSAtom __ASM__ __SAVE_DS__ QJS_NewAtom(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const char *str));

JSAtom __ASM__ __SAVE_DS__ QJS_NewAtomLen(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const char *str),
    __REG__(d0, ULONG len));

JSAtom __ASM__ __SAVE_DS__ QJS_NewAtomUInt32(
    __REG__(a0, JSContext *ctx),
    __REG__(d0, ULONG n));

JSAtom __ASM__ __SAVE_DS__ QJS_DupAtom(
    __REG__(a0, JSContext *ctx),
    __REG__(d0, JSAtom v));

void __ASM__ __SAVE_DS__ QJS_FreeAtom(
    __REG__(a0, JSContext *ctx),
    __REG__(d0, JSAtom v));

void __ASM__ __SAVE_DS__ QJS_AtomToValue(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(d0, JSAtom atom));

void __ASM__ __SAVE_DS__ QJS_AtomToString(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(d0, JSAtom atom));

JSAtom __ASM__ __SAVE_DS__ QJS_ValueToAtom(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *val));

void __ASM__ __SAVE_DS__ QJS_GetGlobalObject(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx));

void __ASM__ __SAVE_DS__ QJS_ParseJSON(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *buf),
    __REG__(d0, ULONG buf_len),
    __REG__(a3, const char *filename));

void __ASM__ __SAVE_DS__ QJS_JSONStringify(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *obj),
    __REG__(a3, const JSValue *replacer),
    __REG__(d0, const JSValue *space));

void __ASM__ __SAVE_DS__ QJS_NewArrayBufferCopy(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const UBYTE *buf),
    __REG__(d0, ULONG len));

UBYTE * __ASM__ __SAVE_DS__ QJS_GetArrayBuffer(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, ULONG *psize),
    __REG__(a2, const JSValue *obj));

void __ASM__ __SAVE_DS__ QJS_DetachArrayBuffer(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *obj));

UBYTE * __ASM__ __SAVE_DS__ QJS_GetUint8Array(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, ULONG *psize),
    __REG__(a2, const JSValue *obj));

void __ASM__ __SAVE_DS__ QJS_NewUint8ArrayCopy(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const UBYTE *buf),
    __REG__(d0, ULONG len));

void __ASM__ __SAVE_DS__ QJS_NewTypedArray(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(d0, int argc),
    __REG__(a2, JSValueConst *argv),
    __REG__(d1, int array_type));

void __ASM__ __SAVE_DS__ QJS_GetTypedArrayBuffer(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *obj),
    __REG__(a3, ULONG *pbyte_offset),
    __REG__(d0, ULONG *pbyte_length),
    __REG__(d1, ULONG *pbytes_per_element));

int __ASM__ __SAVE_DS__ QJS_GetTypedArrayType(
    __REG__(a0, const JSValue *obj));

void __ASM__ __SAVE_DS__ QJS_NewPromiseCapability(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, JSValue *resolving_funcs));

int __ASM__ __SAVE_DS__ QJS_PromiseState(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *promise));

void __ASM__ __SAVE_DS__ QJS_PromiseResult(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *promise));

void __ASM__ __SAVE_DS__ QJS_NewSettledPromise(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(d0, int is_reject),
    __REG__(a2, const JSValue *value));

JSModuleDef * __ASM__ __SAVE_DS__ QJS_NewCModule(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const char *name_str),
    __REG__(a2, JSModuleInitFunc *func));

int __ASM__ __SAVE_DS__ QJS_AddModuleExport(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, JSModuleDef *m),
    __REG__(a2, const char *name_str));

int __ASM__ __SAVE_DS__ QJS_SetModuleExport(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, JSModuleDef *m),
    __REG__(a2, const char *export_name),
    __REG__(a3, JSValue *val));

JSAtom __ASM__ __SAVE_DS__ QJS_GetModuleName(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, JSModuleDef *m));

void __ASM__ __SAVE_DS__ QJS_GetImportMeta(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, JSModuleDef *m));

void __ASM__ __SAVE_DS__ QJS_GetModuleNamespace(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, JSModuleDef *m));

void __ASM__ __SAVE_DS__ QJS_LoadModule(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *basename),
    __REG__(a3, const char *filename));

void __ASM__ __SAVE_DS__ QJS_NewCFunction2(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, JSCFunction *func),
    __REG__(a3, const char *name),
    __REG__(d0, int length),
    __REG__(d1, int cproto),
    __REG__(d2, int magic));

void __ASM__ __SAVE_DS__ QJS_NewCFunctionData(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, JSCFunctionData *func),
    __REG__(d0, int length),
    __REG__(d1, int magic),
    __REG__(d2, int data_len),
    __REG__(d3, JSValueConst *data));

int __ASM__ __SAVE_DS__ QJS_SetPropertyFunctionList(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *obj),
    __REG__(a2, const JSCFunctionListEntry *tab),
    __REG__(d0, int len));

JSClassID __ASM__ __SAVE_DS__ QJS_NewClassID(
    __REG__(a0, JSRuntime *rt),
    __REG__(a1, JSClassID *pclass_id));

int __ASM__ __SAVE_DS__ QJS_NewClass(
    __REG__(a0, JSRuntime *rt),
    __REG__(d0, JSClassID class_id),
    __REG__(a1, const JSClassDef *class_def));

JSClassID __ASM__ __SAVE_DS__ QJS_GetClassID(
    __REG__(a0, const JSValue *val));

int __ASM__ __SAVE_DS__ QJS_IsRegisteredClass(
    __REG__(a0, JSRuntime *rt),
    __REG__(d0, JSClassID class_id));

void __ASM__ __SAVE_DS__ QJS_SetClassProto(
    __REG__(a0, JSContext *ctx),
    __REG__(d0, JSClassID class_id),
    __REG__(a1, JSValue *obj));

void __ASM__ __SAVE_DS__ QJS_GetClassProto(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(d0, JSClassID class_id));

int __ASM__ __SAVE_DS__ QJS_SetOpaque(
    __REG__(a0, const JSValue *obj),
    __REG__(a1, void *opaque));

void * __ASM__ __SAVE_DS__ QJS_GetOpaque(
    __REG__(a0, const JSValue *obj),
    __REG__(d0, JSClassID class_id));

void * __ASM__ __SAVE_DS__ QJS_GetOpaque2(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *obj),
    __REG__(d0, JSClassID class_id));

JSAtom __ASM__ __SAVE_DS__ QJS_GetClassName(
    __REG__(a0, JSRuntime *rt),
    __REG__(d0, JSClassID class_id));

void * __ASM__ __SAVE_DS__ QJS_Malloc(
    __REG__(a0, JSContext *ctx),
    __REG__(d0, ULONG size));

void __ASM__ __SAVE_DS__ QJS_Free(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, void *ptr));

void * __ASM__ __SAVE_DS__ QJS_Realloc(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, void *ptr),
    __REG__(d0, ULONG size));

void * __ASM__ __SAVE_DS__ QJS_Mallocz(
    __REG__(a0, JSContext *ctx),
    __REG__(d0, ULONG size));

char * __ASM__ __SAVE_DS__ QJS_Strdup(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const char *str));

void __ASM__ __SAVE_DS__ QJS_FreeCStringRT(
    __REG__(a0, JSRuntime *rt),
    __REG__(a1, const char *ptr));

UBYTE * __ASM__ __SAVE_DS__ QJS_WriteObject(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, ULONG *psize),
    __REG__(a2, const JSValue *obj),
    __REG__(d0, int flags));

void __ASM__ __SAVE_DS__ QJS_ReadObject(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const UBYTE *buf),
    __REG__(d0, ULONG buf_len),
    __REG__(d1, int flags));

int __ASM__ __SAVE_DS__ QJS_IsJobPending(
    __REG__(a0, JSRuntime *rt));

int __ASM__ __SAVE_DS__ QJS_ExecutePendingJob(
    __REG__(a0, JSRuntime *rt),
    __REG__(a1, JSContext **pctx));

int __ASM__ __SAVE_DS__ QJS_IsEqual(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *op1),
    __REG__(a2, const JSValue *op2));

int __ASM__ __SAVE_DS__ QJS_IsStrictEqual(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *op1),
    __REG__(a2, const JSValue *op2));

int __ASM__ __SAVE_DS__ QJS_IsSameValue(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *op1),
    __REG__(a2, const JSValue *op2));

int __ASM__ __SAVE_DS__ QJS_IsInstanceOf(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *val),
    __REG__(a2, const JSValue *obj));

void * __ASM__ __SAVE_DS__ QJS_InitModuleStd(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const char *name));

void * __ASM__ __SAVE_DS__ QJS_InitModuleOs(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const char *name));

void __ASM__ __SAVE_DS__ QJS_StdAddHelpers(
    __REG__(a0, JSContext *ctx),
    __REG__(d0, int argc),
    __REG__(a1, char **argv));

void __ASM__ __SAVE_DS__ QJS_StdInitHandlers(
    __REG__(a0, JSRuntime *rt));

void __ASM__ __SAVE_DS__ QJS_StdFreeHandlers(
    __REG__(a0, JSRuntime *rt));

int __ASM__ __SAVE_DS__ QJS_StdLoop(
    __REG__(a0, JSContext *ctx));

void __ASM__ __SAVE_DS__ QJS_StdDumpError(
    __REG__(a0, JSContext *ctx));

void __ASM__ __SAVE_DS__ QJS_StdEvalBinary(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const UBYTE *buf),
    __REG__(d0, ULONG buf_len),
    __REG__(d1, int load_only));

const char * __ASM__ __SAVE_DS__ QJS_GetVersion(void);

void __ASM__ __SAVE_DS__ QJS_ComputeMemoryUsage(
    __REG__(a0, JSRuntime *rt),
    __REG__(a1, JSMemoryUsage *s));

JSAtom __ASM__ __SAVE_DS__ QJS_GetScriptOrModuleName(
    __REG__(a0, JSContext *ctx),
    __REG__(d0, int n_stack_levels));

void __ASM__ __SAVE_DS__ QJS_SetDumpFlags(
    __REG__(a0, JSRuntime *rt),
    __REG__(d0, ULONG flags));

ULONG __ASM__ __SAVE_DS__ QJS_GetGCThreshold(
    __REG__(a0, JSRuntime *rt));

void __ASM__ __SAVE_DS__ QJS_SetGCThreshold(
    __REG__(a0, JSRuntime *rt),
    __REG__(d0, ULONG gc_threshold));

void __ASM__ __SAVE_DS__ QJS_NewProxy(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *target),
    __REG__(a3, const JSValue *handler));

void __ASM__ __SAVE_DS__ QJS_GetProxyTarget(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *proxy));

void __ASM__ __SAVE_DS__ QJS_GetProxyHandler(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *proxy));

void __ASM__ __SAVE_DS__ QJS_SetIsHTMLDDA(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *obj));

void __ASM__ __SAVE_DS__ QJS_SetInterruptHandler(
    __REG__(a0, JSRuntime *rt),
    __REG__(a1, JSInterruptHandler *cb),
    __REG__(a2, void *opaque));

void __ASM__ __SAVE_DS__ QJS_SetModuleLoaderFunc(
    __REG__(a0, JSRuntime *rt),
    __REG__(a1, JSModuleNormalizeFunc *module_normalize),
    __REG__(a2, JSModuleLoaderFunc *module_loader),
    __REG__(a3, void *opaque));

void __ASM__ __SAVE_DS__ QJS_SetCanBlock(
    __REG__(a0, JSRuntime *rt),
    __REG__(d0, int can_block));

int __ASM__ __SAVE_DS__ QJS_EnqueueJob(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, JSJobFunc *job_func),
    __REG__(d0, int argc),
    __REG__(a2, JSValueConst *argv));

void __ASM__ __SAVE_DS__ QJS_MarkValue(
    __REG__(a0, JSRuntime *rt),
    __REG__(a1, const JSValue *val),
    __REG__(a2, JS_MarkFunc *mark_func));

int __ASM__ __SAVE_DS__ QJS_AddRuntimeFinalizer(
    __REG__(a0, JSRuntime *rt),
    __REG__(a1, JSRuntimeFinalizer *finalizer),
    __REG__(a2, void *arg));

void __ASM__ __SAVE_DS__ QJS_NewObjectFrom(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(d0, int count),
    __REG__(a2, const JSAtom *props),
    __REG__(a3, const JSValue *values));

void __ASM__ __SAVE_DS__ QJS_NewObjectFromStr(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(d0, int count),
    __REG__(a2, const char **props),
    __REG__(a3, const JSValue *values));

void __ASM__ __SAVE_DS__ QJS_NewArrayFrom(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(d0, int count),
    __REG__(a2, const JSValue *values));

int __ASM__ __SAVE_DS__ QJS_SetLength(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *obj),
    __REG__(d0, long len));

void __ASM__ __SAVE_DS__ QJS_PrintValue(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, JSPrintValueWrite *write_func),
    __REG__(a2, void *write_opaque),
    __REG__(a3, const JSValue *val),
    __REG__(d0, const JSPrintValueOptions *options));

void __ASM__ __SAVE_DS__ QJS_Eval2(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *input),
    __REG__(d0, ULONG input_len),
    __REG__(a3, JSEvalOptions *options));

int __ASM__ __SAVE_DS__ QJS_IsImmutableArrayBuffer(
    __REG__(a0, const JSValue *obj));

int __ASM__ __SAVE_DS__ QJS_SetImmutableArrayBuffer(
    __REG__(a0, const JSValue *obj),
    __REG__(d0, int immutable));

#endif /* QJS_FUNCS_H */
