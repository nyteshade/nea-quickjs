/*
 * quickjs_library.c - QuickJS AmigaOS shared library LVO implementations
 *
 * CLib39x layout: each public vector is a QJS_* function with the
 * register convention from quickjs_lib.fd.  StartUp.c places those
 * symbols in FuncTab[] in FD order.  The linker does not need LIBFD,
 * LIBPREFIX, or SAS/C libent.o.
 *
 * JSVALUE HANDLING:
 *   JSValue is a 12-byte struct on 68k. It cannot be returned in
 *   registers via the library jump table, so functions that upstream
 *   return JSValue instead take a JSValue *result as their first
 *   parameter. JSValueConst parameters become const JSValue pointers.
 *
 * REGISTER CONVENTION:
 *   __ASM__ __SAVE_DS__ on every LVO.  __ASM__ takes arguments in the
 *   registers named by __REG__ (A0-A3 pointers, D0-D7 integers).
 *   __SAVE_DS__ loads A4 with the library data base before near-data
 *   C library helpers run.  See quickjs_lib.fd for the assignment.
 */

/* POSIX timeval before any OS header that can pull devices/timer.h. */
#define __USE_NEW_TIMEVAL__

#include <exec/types.h>
#include <exec/libraries.h>
#include <proto/exec.h>
#include <string.h>

#include "compiler.h"

/* QuickJS headers */
#include "cutils.h"
#include "quickjs.h"
#include "quickjs-libc.h"

/* =====================================================================
 * AmigaOS-native memory allocator for QuickJS
 *
 * The C runtime's malloc/free/realloc are NOT available in a shared
 * library context because c.o startup never ran to initialize the
 * heap. Instead, we use exec.library's AllocMem/FreeMem.
 *
 * To support realloc and malloc_usable_size, we prepend each
 * allocation with a small header storing the block size.
 * ===================================================================== */

#include <exec/memory.h>

/* Header stored before each allocation */
typedef struct {
    ULONG size;    /* total allocation size including header */
    ULONG magic;   /* 0x514A5321 = "QJS!" — sanity check    */
} AllocHeader;

#define ALLOC_MAGIC 0x514A5321UL
#define HEADER_SIZE ((sizeof(AllocHeader) + 7) & ~7)  /* 8-byte aligned */

static void *amiga_js_calloc(void *opaque, size_t count, size_t size)
{
    ULONG total;
    AllocHeader *hdr;
    size_t alloc_size = count * size;
    (void)opaque;

    total = (ULONG)(alloc_size + HEADER_SIZE);
    hdr = (AllocHeader *)AllocMem(total, MEMF_PUBLIC | MEMF_CLEAR);
    if (!hdr) return NULL;

    hdr->size = total;
    hdr->magic = ALLOC_MAGIC;
    return (char *)hdr + HEADER_SIZE;
}

static void *amiga_js_malloc(void *opaque, size_t size)
{
    ULONG total;
    AllocHeader *hdr;
    (void)opaque;

    total = (ULONG)(size + HEADER_SIZE);
    hdr = (AllocHeader *)AllocMem(total, MEMF_PUBLIC);
    if (!hdr) return NULL;

    hdr->size = total;
    hdr->magic = ALLOC_MAGIC;
    return (char *)hdr + HEADER_SIZE;
}

static void amiga_js_free(void *opaque, void *ptr)
{
    AllocHeader *hdr;
    (void)opaque;

    if (!ptr) return;
    hdr = (AllocHeader *)((char *)ptr - HEADER_SIZE);
    if (hdr->magic != ALLOC_MAGIC) return;  /* corrupt or double-free */
    hdr->magic = 0;  /* prevent double-free */
    FreeMem(hdr, hdr->size);
}

static void *amiga_js_realloc(void *opaque, void *ptr, size_t new_size)
{
    AllocHeader *old_hdr;
    void *new_ptr;
    ULONG old_data_size;
    ULONG copy_size;

    if (!ptr) return amiga_js_malloc(opaque, new_size);
    if (new_size == 0) {
        amiga_js_free(opaque, ptr);
        return NULL;
    }

    old_hdr = (AllocHeader *)((char *)ptr - HEADER_SIZE);
    if (old_hdr->magic != ALLOC_MAGIC) return NULL;

    old_data_size = old_hdr->size - HEADER_SIZE;

    /* If shrinking and difference is small, just keep the block */
    if (new_size <= old_data_size) {
        /* Only reallocate if we'd save more than 256 bytes */
        if (old_data_size - new_size < 256)
            return ptr;
    }

    new_ptr = amiga_js_malloc(opaque, new_size);
    if (!new_ptr) return NULL;

    copy_size = old_data_size < (ULONG)new_size
                ? old_data_size : (ULONG)new_size;
    memcpy(new_ptr, ptr, copy_size);
    amiga_js_free(opaque, ptr);
    return new_ptr;
}

static size_t amiga_js_malloc_usable_size(const void *ptr)
{
    const AllocHeader *hdr;
    if (!ptr) return 0;
    hdr = (const AllocHeader *)((const char *)ptr - HEADER_SIZE);
    if (hdr->magic != ALLOC_MAGIC) return 0;
    return (size_t)(hdr->size - HEADER_SIZE);
}

static const JSMallocFunctions amiga_malloc_funcs = {
    amiga_js_calloc,
    amiga_js_malloc,
    amiga_js_free,
    amiga_js_realloc,
    amiga_js_malloc_usable_size,
};

/* =====================================================================
 * Runtime management
 * ===================================================================== */

JSRuntime * __ASM__ __SAVE_DS__ QJS_NewRuntime(void)
{
    return JS_NewRuntime2(&amiga_malloc_funcs, NULL);
}

void __ASM__ __SAVE_DS__ QJS_FreeRuntime(
    __REG__(a0, JSRuntime *rt))
{
    JS_FreeRuntime(rt);
}

void __ASM__ __SAVE_DS__ QJS_SetMemoryLimit(
    __REG__(a0, JSRuntime *rt),
    __REG__(d0, ULONG limit))
{
    JS_SetMemoryLimit(rt, (size_t)limit);
}

void __ASM__ __SAVE_DS__ QJS_SetMaxStackSize(
    __REG__(a0, JSRuntime *rt),
    __REG__(d0, ULONG stack_size))
{
    JS_SetMaxStackSize(rt, (size_t)stack_size);
}

void __ASM__ __SAVE_DS__ QJS_RunGC(
    __REG__(a0, JSRuntime *rt))
{
    JS_RunGC(rt);
}

void __ASM__ __SAVE_DS__ QJS_SetRuntimeInfo(
    __REG__(a0, JSRuntime *rt),
    __REG__(a1, const char *info))
{
    JS_SetRuntimeInfo(rt, info);
}

void * __ASM__ __SAVE_DS__ QJS_GetRuntimeOpaque(
    __REG__(a0, JSRuntime *rt))
{
    return JS_GetRuntimeOpaque(rt);
}

void __ASM__ __SAVE_DS__ QJS_SetRuntimeOpaque(
    __REG__(a0, JSRuntime *rt),
    __REG__(a1, void *opaque))
{
    JS_SetRuntimeOpaque(rt, opaque);
}

void __ASM__ __SAVE_DS__ QJS_UpdateStackTop(
    __REG__(a0, JSRuntime *rt))
{
    JS_UpdateStackTop(rt);
}

int __ASM__ __SAVE_DS__ QJS_IsLiveObject(
    __REG__(a0, JSRuntime *rt),
    __REG__(a1, const JSValue *obj))
{
    return JS_IsLiveObject(rt, *obj);
}

/* =====================================================================
 * Context management
 * ===================================================================== */

JSContext * __ASM__ __SAVE_DS__ QJS_NewContext(
    __REG__(a0, JSRuntime *rt))
{
    return JS_NewContext(rt);
}

void __ASM__ __SAVE_DS__ QJS_FreeContext(
    __REG__(a0, JSContext *ctx))
{
    JS_FreeContext(ctx);
}

JSContext * __ASM__ __SAVE_DS__ QJS_DupContext(
    __REG__(a0, JSContext *ctx))
{
    return JS_DupContext(ctx);
}

JSRuntime * __ASM__ __SAVE_DS__ QJS_GetRuntime(
    __REG__(a0, JSContext *ctx))
{
    return JS_GetRuntime(ctx);
}

void * __ASM__ __SAVE_DS__ QJS_GetContextOpaque(
    __REG__(a0, JSContext *ctx))
{
    return JS_GetContextOpaque(ctx);
}

void __ASM__ __SAVE_DS__ QJS_SetContextOpaque(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, void *opaque))
{
    JS_SetContextOpaque(ctx, opaque);
}

JSContext * __ASM__ __SAVE_DS__ QJS_NewContextRaw(
    __REG__(a0, JSRuntime *rt))
{
    return JS_NewContextRaw(rt);
}

/* =====================================================================
 * Intrinsics
 * ===================================================================== */

int __ASM__ __SAVE_DS__ QJS_AddIntrinsicBaseObjects(
    __REG__(a0, JSContext *ctx))
{
    return JS_AddIntrinsicBaseObjects(ctx);
}

int __ASM__ __SAVE_DS__ QJS_AddIntrinsicDate(
    __REG__(a0, JSContext *ctx))
{
    return JS_AddIntrinsicDate(ctx);
}

int __ASM__ __SAVE_DS__ QJS_AddIntrinsicEval(
    __REG__(a0, JSContext *ctx))
{
    return JS_AddIntrinsicEval(ctx);
}

void __ASM__ __SAVE_DS__ QJS_AddIntrinsicRegExpCompiler(
    __REG__(a0, JSContext *ctx))
{
    JS_AddIntrinsicRegExpCompiler(ctx);
}

int __ASM__ __SAVE_DS__ QJS_AddIntrinsicRegExp(
    __REG__(a0, JSContext *ctx))
{
    return JS_AddIntrinsicRegExp(ctx);
}

int __ASM__ __SAVE_DS__ QJS_AddIntrinsicJSON(
    __REG__(a0, JSContext *ctx))
{
    return JS_AddIntrinsicJSON(ctx);
}

int __ASM__ __SAVE_DS__ QJS_AddIntrinsicProxy(
    __REG__(a0, JSContext *ctx))
{
    return JS_AddIntrinsicProxy(ctx);
}

int __ASM__ __SAVE_DS__ QJS_AddIntrinsicMapSet(
    __REG__(a0, JSContext *ctx))
{
    return JS_AddIntrinsicMapSet(ctx);
}

int __ASM__ __SAVE_DS__ QJS_AddIntrinsicTypedArrays(
    __REG__(a0, JSContext *ctx))
{
    return JS_AddIntrinsicTypedArrays(ctx);
}

int __ASM__ __SAVE_DS__ QJS_AddIntrinsicPromise(
    __REG__(a0, JSContext *ctx))
{
    return JS_AddIntrinsicPromise(ctx);
}

int __ASM__ __SAVE_DS__ QJS_AddIntrinsicBigInt(
    __REG__(a0, JSContext *ctx))
{
    return JS_AddIntrinsicBigInt(ctx);
}

int __ASM__ __SAVE_DS__ QJS_AddIntrinsicWeakRef(
    __REG__(a0, JSContext *ctx))
{
    return JS_AddIntrinsicWeakRef(ctx);
}

int __ASM__ __SAVE_DS__ QJS_AddPerformance(
    __REG__(a0, JSContext *ctx))
{
    return JS_AddPerformance(ctx);
}

int __ASM__ __SAVE_DS__ QJS_AddIntrinsicDOMException(
    __REG__(a0, JSContext *ctx))
{
    return JS_AddIntrinsicDOMException(ctx);
}

/* =====================================================================
 * Eval
 * ===================================================================== */

void __ASM__ __SAVE_DS__ QJS_Eval(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *input),
    __REG__(d0, ULONG input_len),
    __REG__(a3, const char *filename),
    __REG__(d1, int eval_flags))
{
    *result = JS_Eval(ctx, input, (size_t)input_len, filename, eval_flags);
}

void __ASM__ __SAVE_DS__ QJS_EvalThis(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *this_obj),
    __REG__(a3, const char *input),
    __REG__(d0, ULONG input_len),
    __REG__(d1, const char *filename),
    __REG__(d2, int eval_flags))
{
    *result = JS_EvalThis(ctx, *this_obj, (const char *)input,
                          (size_t)input_len, (const char *)filename,
                          eval_flags);
}

void __ASM__ __SAVE_DS__ QJS_EvalFunction(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, JSValue *fun_obj))
{
    *result = JS_EvalFunction(ctx, *fun_obj);
}

int __ASM__ __SAVE_DS__ QJS_DetectModule(
    __REG__(a0, const char *input),
    __REG__(d0, ULONG input_len))
{
    return JS_DetectModule(input, (size_t)input_len);
}

int __ASM__ __SAVE_DS__ QJS_ResolveModule(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *obj))
{
    return JS_ResolveModule(ctx, *obj);
}

/* =====================================================================
 * Value creation
 * ===================================================================== */

void __ASM__ __SAVE_DS__ QJS_NewInt32(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(d0, int val))
{
    *result = JS_NewInt32(ctx, val);
}

void __ASM__ __SAVE_DS__ QJS_NewFloat64(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const double *dval))
{
    *result = JS_NewFloat64(ctx, *dval);
}

void __ASM__ __SAVE_DS__ QJS_NewString(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *str))
{
    *result = JS_NewString(ctx, str);
}

void __ASM__ __SAVE_DS__ QJS_NewStringLen(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *str),
    __REG__(d0, ULONG len))
{
    *result = JS_NewStringLen(ctx, str, (size_t)len);
}

void __ASM__ __SAVE_DS__ QJS_NewBool(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(d0, int val))
{
    *result = JS_NewBool(ctx, val);
}

void __ASM__ __SAVE_DS__ QJS_NewObject(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx))
{
    *result = JS_NewObject(ctx);
}

void __ASM__ __SAVE_DS__ QJS_NewArray(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx))
{
    *result = JS_NewArray(ctx);
}

void __ASM__ __SAVE_DS__ QJS_NewNumber(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const double *dval))
{
    *result = JS_NewNumber(ctx, *dval);
}

void __ASM__ __SAVE_DS__ QJS_NewAtomString(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *str))
{
    *result = JS_NewAtomString(ctx, str);
}

void __ASM__ __SAVE_DS__ QJS_NewObjectProto(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *proto))
{
    *result = JS_NewObjectProto(ctx, *proto);
}

void __ASM__ __SAVE_DS__ QJS_NewObjectClass(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(d0, JSClassID class_id))
{
    *result = JS_NewObjectClass(ctx, class_id);
}

void __ASM__ __SAVE_DS__ QJS_NewObjectProtoClass(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *proto),
    __REG__(d0, JSClassID class_id))
{
    *result = JS_NewObjectProtoClass(ctx, *proto, class_id);
}

void __ASM__ __SAVE_DS__ QJS_NewError(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx))
{
    *result = JS_NewError(ctx);
}

void __ASM__ __SAVE_DS__ QJS_NewDate(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const double *epoch_ms))
{
    *result = JS_NewDate(ctx, *epoch_ms);
}

void __ASM__ __SAVE_DS__ QJS_NewSymbol(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *description),
    __REG__(d0, int is_global))
{
    *result = JS_NewSymbol(ctx, description, is_global);
}

/* =====================================================================
 * Value extraction
 * ===================================================================== */

const char * __ASM__ __SAVE_DS__ QJS_ToCString(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *val))
{
    return JS_ToCString(ctx, *val);
}

void __ASM__ __SAVE_DS__ QJS_FreeCString(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const char *str))
{
    JS_FreeCString(ctx, str);
}

const char * __ASM__ __SAVE_DS__ QJS_ToCStringLen2(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, ULONG *plen),
    __REG__(a2, const JSValue *val),
    __REG__(d0, int cesu8))
{
    size_t len;
    const char *s = JS_ToCStringLen2(ctx, &len, *val, cesu8);
    if (plen) *plen = (ULONG)len;
    return s;
}

int __ASM__ __SAVE_DS__ QJS_ToInt32(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, long *pres),
    __REG__(a2, const JSValue *val))
{
    int32_t res;
    int ret = JS_ToInt32(ctx, &res, *val);
    if (pres) *pres = (long)res;
    return ret;
}

int __ASM__ __SAVE_DS__ QJS_ToFloat64(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, double *pres),
    __REG__(a2, const JSValue *val))
{
    return JS_ToFloat64(ctx, pres, *val);
}

int __ASM__ __SAVE_DS__ QJS_ToBool(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *val))
{
    return JS_ToBool(ctx, *val);
}

void __ASM__ __SAVE_DS__ QJS_ToNumber(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *val))
{
    *result = JS_ToNumber(ctx, *val);
}

void __ASM__ __SAVE_DS__ QJS_ToString(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *val))
{
    *result = JS_ToString(ctx, *val);
}

void __ASM__ __SAVE_DS__ QJS_ToPropertyKey(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *val))
{
    *result = JS_ToPropertyKey(ctx, *val);
}

void __ASM__ __SAVE_DS__ QJS_ToObject(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *val))
{
    *result = JS_ToObject(ctx, *val);
}

/* =====================================================================
 * Type checking
 * ===================================================================== */

int __ASM__ __SAVE_DS__ QJS_IsNumber(
    __REG__(a0, const JSValue *val))
{
    return JS_IsNumber(*val);
}

int __ASM__ __SAVE_DS__ QJS_IsString(
    __REG__(a0, const JSValue *val))
{
    return JS_IsString(*val);
}

int __ASM__ __SAVE_DS__ QJS_IsObject(
    __REG__(a0, const JSValue *val))
{
    return JS_IsObject(*val);
}

int __ASM__ __SAVE_DS__ QJS_IsUndefined(
    __REG__(a0, const JSValue *val))
{
    return JS_IsUndefined(*val);
}

int __ASM__ __SAVE_DS__ QJS_IsNull(
    __REG__(a0, const JSValue *val))
{
    return JS_IsNull(*val);
}

int __ASM__ __SAVE_DS__ QJS_IsException(
    __REG__(a0, const JSValue *val))
{
    return JS_IsException(*val);
}

int __ASM__ __SAVE_DS__ QJS_IsError(
    __REG__(a0, const JSValue *val))
{
    return JS_IsError(*val);
}

int __ASM__ __SAVE_DS__ QJS_IsFunction(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *val))
{
    return JS_IsFunction(ctx, *val);
}

int __ASM__ __SAVE_DS__ QJS_IsConstructor(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *val))
{
    return JS_IsConstructor(ctx, *val);
}

int __ASM__ __SAVE_DS__ QJS_IsArray(
    __REG__(a0, const JSValue *val))
{
    return JS_IsArray(*val);
}

int __ASM__ __SAVE_DS__ QJS_IsProxy(
    __REG__(a0, const JSValue *val))
{
    return JS_IsProxy(*val);
}

int __ASM__ __SAVE_DS__ QJS_IsPromise(
    __REG__(a0, const JSValue *val))
{
    return JS_IsPromise(*val);
}

int __ASM__ __SAVE_DS__ QJS_IsDate(
    __REG__(a0, const JSValue *val))
{
    return JS_IsDate(*val);
}

int __ASM__ __SAVE_DS__ QJS_IsRegExp(
    __REG__(a0, const JSValue *val))
{
    return JS_IsRegExp(*val);
}

int __ASM__ __SAVE_DS__ QJS_IsMap(
    __REG__(a0, const JSValue *val))
{
    return JS_IsMap(*val);
}

int __ASM__ __SAVE_DS__ QJS_IsSet(
    __REG__(a0, const JSValue *val))
{
    return JS_IsSet(*val);
}

int __ASM__ __SAVE_DS__ QJS_IsDataView(
    __REG__(a0, const JSValue *val))
{
    return JS_IsDataView(*val);
}

int __ASM__ __SAVE_DS__ QJS_IsArrayBuffer(
    __REG__(a0, const JSValue *obj))
{
    return JS_IsArrayBuffer(*obj);
}

/* =====================================================================
 * Value lifecycle
 * ===================================================================== */

void __ASM__ __SAVE_DS__ QJS_FreeValue(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, JSValue *val))
{
    JS_FreeValue(ctx, *val);
}

void __ASM__ __SAVE_DS__ QJS_FreeValueRT(
    __REG__(a0, JSRuntime *rt),
    __REG__(a1, JSValue *val))
{
    JS_FreeValueRT(rt, *val);
}

void __ASM__ __SAVE_DS__ QJS_DupValue(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *val))
{
    *result = JS_DupValue(ctx, *val);
}

void __ASM__ __SAVE_DS__ QJS_DupValueRT(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSRuntime *rt),
    __REG__(a2, const JSValue *val))
{
    *result = JS_DupValueRT(rt, *val);
}

/* =====================================================================
 * Properties
 * ===================================================================== */

void __ASM__ __SAVE_DS__ QJS_GetPropertyStr(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *this_obj),
    __REG__(a3, const char *prop))
{
    *result = JS_GetPropertyStr(ctx, *this_obj, prop);
}

int __ASM__ __SAVE_DS__ QJS_SetPropertyStr(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *this_obj),
    __REG__(a2, const char *prop),
    __REG__(a3, JSValue *val))
{
    return JS_SetPropertyStr(ctx, *this_obj, prop, *val);
}

void __ASM__ __SAVE_DS__ QJS_GetProperty(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *this_obj),
    __REG__(d0, JSAtom prop))
{
    *result = JS_GetProperty(ctx, *this_obj, prop);
}

int __ASM__ __SAVE_DS__ QJS_SetProperty(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *this_obj),
    __REG__(d0, JSAtom prop),
    __REG__(a2, JSValue *val))
{
    return JS_SetProperty(ctx, *this_obj, prop, *val);
}

void __ASM__ __SAVE_DS__ QJS_GetPropertyUint32(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *this_obj),
    __REG__(d0, ULONG idx))
{
    *result = JS_GetPropertyUint32(ctx, *this_obj, (uint32_t)idx);
}

int __ASM__ __SAVE_DS__ QJS_SetPropertyUint32(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *this_obj),
    __REG__(d0, ULONG idx),
    __REG__(a2, JSValue *val))
{
    return JS_SetPropertyUint32(ctx, *this_obj, (uint32_t)idx, *val);
}

int __ASM__ __SAVE_DS__ QJS_HasProperty(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *this_obj),
    __REG__(d0, JSAtom prop))
{
    return JS_HasProperty(ctx, *this_obj, prop);
}

int __ASM__ __SAVE_DS__ QJS_DeleteProperty(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *obj),
    __REG__(d0, JSAtom prop),
    __REG__(d1, int flags))
{
    return JS_DeleteProperty(ctx, *obj, prop, flags);
}

int __ASM__ __SAVE_DS__ QJS_GetOwnPropertyNames(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, JSPropertyEnum **ptab),
    __REG__(a2, ULONG *plen),
    __REG__(a3, const JSValue *obj),
    __REG__(d0, int flags))
{
    uint32_t len;
    int ret = JS_GetOwnPropertyNames(ctx, ptab, &len, *obj, flags);
    if (plen) *plen = (ULONG)len;
    return ret;
}

void __ASM__ __SAVE_DS__ QJS_FreePropertyEnum(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, JSPropertyEnum *tab),
    __REG__(d0, ULONG len))
{
    JS_FreePropertyEnum(ctx, tab, (uint32_t)len);
}

int __ASM__ __SAVE_DS__ QJS_DefinePropertyValue(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *this_obj),
    __REG__(d0, JSAtom prop),
    __REG__(a2, JSValue *val),
    __REG__(d1, int flags))
{
    return JS_DefinePropertyValue(ctx, *this_obj, prop, *val, flags);
}

int __ASM__ __SAVE_DS__ QJS_DefinePropertyValueStr(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *this_obj),
    __REG__(a2, const char *prop),
    __REG__(a3, JSValue *val),
    __REG__(d0, int flags))
{
    return JS_DefinePropertyValueStr(ctx, *this_obj, prop, *val, flags);
}

int __ASM__ __SAVE_DS__ QJS_DefinePropertyValueUint32(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *this_obj),
    __REG__(d0, ULONG idx),
    __REG__(a2, JSValue *val),
    __REG__(d1, int flags))
{
    return JS_DefinePropertyValueUint32(ctx, *this_obj, (uint32_t)idx,
                                        *val, flags);
}

int __ASM__ __SAVE_DS__ QJS_DefinePropertyGetSet(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *this_obj),
    __REG__(d0, JSAtom prop),
    __REG__(a2, JSValue *getter),
    __REG__(a3, JSValue *setter),
    __REG__(d1, int flags))
{
    return JS_DefinePropertyGetSet(ctx, *this_obj, prop,
                                    *getter, *setter, flags);
}

int __ASM__ __SAVE_DS__ QJS_GetOwnProperty(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, JSPropertyDescriptor *desc),
    __REG__(a2, const JSValue *obj),
    __REG__(d0, JSAtom prop))
{
    return JS_GetOwnProperty(ctx, desc, *obj, prop);
}

int __ASM__ __SAVE_DS__ QJS_DefineProperty(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *this_obj),
    __REG__(d0, JSAtom prop),
    __REG__(a2, const JSValue *val),
    __REG__(a3, const JSValue *getter),
    __REG__(d1, const JSValue *setter),
    __REG__(d2, int flags))
{
    return JS_DefineProperty(ctx, *this_obj, prop,
                              *val, *getter,
                              *((const JSValue *)setter), flags);
}

/* =====================================================================
 * Object operations
 * ===================================================================== */

int __ASM__ __SAVE_DS__ QJS_SetPrototype(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *obj),
    __REG__(a2, const JSValue *proto_val))
{
    return JS_SetPrototype(ctx, *obj, *proto_val);
}

void __ASM__ __SAVE_DS__ QJS_GetPrototype(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *val))
{
    *result = JS_GetPrototype(ctx, *val);
}

int __ASM__ __SAVE_DS__ QJS_IsExtensible(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *obj))
{
    return JS_IsExtensible(ctx, *obj);
}

int __ASM__ __SAVE_DS__ QJS_PreventExtensions(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *obj))
{
    return JS_PreventExtensions(ctx, *obj);
}

int __ASM__ __SAVE_DS__ QJS_SealObject(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *obj))
{
    return JS_SealObject(ctx, *obj);
}

int __ASM__ __SAVE_DS__ QJS_FreezeObject(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *obj))
{
    return JS_FreezeObject(ctx, *obj);
}

int __ASM__ __SAVE_DS__ QJS_SetConstructorBit(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *func_obj),
    __REG__(d0, int val))
{
    return JS_SetConstructorBit(ctx, *func_obj, val);
}

int __ASM__ __SAVE_DS__ QJS_SetConstructor(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *func_obj),
    __REG__(a2, const JSValue *proto))
{
    return JS_SetConstructor(ctx, *func_obj, *proto);
}

/* =====================================================================
 * Function calls
 * ===================================================================== */

void __ASM__ __SAVE_DS__ QJS_Call(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *func_obj),
    __REG__(a3, const JSValue *this_obj),
    __REG__(d0, int argc),
    __REG__(d1, JSValueConst *argv))
{
    *result = JS_Call(ctx, *func_obj, *this_obj, argc, argv);
}

void __ASM__ __SAVE_DS__ QJS_CallConstructor(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *func_obj),
    __REG__(d0, int argc),
    __REG__(d1, JSValueConst *argv))
{
    *result = JS_CallConstructor(ctx, *func_obj, argc, argv);
}

void __ASM__ __SAVE_DS__ QJS_Invoke(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *this_val),
    __REG__(d0, JSAtom atom),
    __REG__(d1, int argc),
    __REG__(d2, JSValueConst *argv))
{
    *result = JS_Invoke(ctx, *this_val, atom, argc, argv);
}

/* =====================================================================
 * Error handling
 * ===================================================================== */

void __ASM__ __SAVE_DS__ QJS_Throw(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, JSValue *obj))
{
    *result = JS_Throw(ctx, *obj);
}

void __ASM__ __SAVE_DS__ QJS_GetException(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx))
{
    *result = JS_GetException(ctx);
}

int __ASM__ __SAVE_DS__ QJS_HasException(
    __REG__(a0, JSContext *ctx))
{
    return JS_HasException(ctx);
}

int __ASM__ __SAVE_DS__ QJS_IsUncatchableError(
    __REG__(a0, const JSValue *val))
{
    return JS_IsUncatchableError(*val);
}

void __ASM__ __SAVE_DS__ QJS_SetUncatchableError(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *val))
{
    JS_SetUncatchableError(ctx, *val);
}

void __ASM__ __SAVE_DS__ QJS_ClearUncatchableError(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *val))
{
    JS_ClearUncatchableError(ctx, *val);
}

void __ASM__ __SAVE_DS__ QJS_ResetUncatchableError(
    __REG__(a0, JSContext *ctx))
{
    JS_ResetUncatchableError(ctx);
}

void __ASM__ __SAVE_DS__ QJS_ThrowOutOfMemory(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx))
{
    *result = JS_ThrowOutOfMemory(ctx);
}

/* Non-variadic error throwers — wrap the variadic upstream functions
 * with a single message string (no printf formatting). */

void __ASM__ __SAVE_DS__ QJS_ThrowTypeErrorMsg(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *msg))
{
    *result = JS_ThrowTypeError(ctx, "%s", msg);
}

void __ASM__ __SAVE_DS__ QJS_ThrowRangeErrorMsg(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *msg))
{
    *result = JS_ThrowRangeError(ctx, "%s", msg);
}

void __ASM__ __SAVE_DS__ QJS_ThrowReferenceErrorMsg(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *msg))
{
    *result = JS_ThrowReferenceError(ctx, "%s", msg);
}

void __ASM__ __SAVE_DS__ QJS_ThrowSyntaxErrorMsg(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *msg))
{
    *result = JS_ThrowSyntaxError(ctx, "%s", msg);
}

void __ASM__ __SAVE_DS__ QJS_ThrowInternalErrorMsg(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *msg))
{
    *result = JS_ThrowInternalError(ctx, "%s", msg);
}

/* =====================================================================
 * Atoms
 * ===================================================================== */

JSAtom __ASM__ __SAVE_DS__ QJS_NewAtom(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const char *str))
{
    return JS_NewAtom(ctx, str);
}

JSAtom __ASM__ __SAVE_DS__ QJS_NewAtomLen(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const char *str),
    __REG__(d0, ULONG len))
{
    return JS_NewAtomLen(ctx, str, (size_t)len);
}

JSAtom __ASM__ __SAVE_DS__ QJS_NewAtomUInt32(
    __REG__(a0, JSContext *ctx),
    __REG__(d0, ULONG n))
{
    return JS_NewAtomUInt32(ctx, (uint32_t)n);
}

JSAtom __ASM__ __SAVE_DS__ QJS_DupAtom(
    __REG__(a0, JSContext *ctx),
    __REG__(d0, JSAtom v))
{
    return JS_DupAtom(ctx, v);
}

void __ASM__ __SAVE_DS__ QJS_FreeAtom(
    __REG__(a0, JSContext *ctx),
    __REG__(d0, JSAtom v))
{
    JS_FreeAtom(ctx, v);
}

void __ASM__ __SAVE_DS__ QJS_AtomToValue(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(d0, JSAtom atom))
{
    *result = JS_AtomToValue(ctx, atom);
}

void __ASM__ __SAVE_DS__ QJS_AtomToString(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(d0, JSAtom atom))
{
    *result = JS_AtomToString(ctx, atom);
}

JSAtom __ASM__ __SAVE_DS__ QJS_ValueToAtom(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *val))
{
    return JS_ValueToAtom(ctx, *val);
}

/* =====================================================================
 * Global object
 * ===================================================================== */

void __ASM__ __SAVE_DS__ QJS_GetGlobalObject(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx))
{
    *result = JS_GetGlobalObject(ctx);
}

/* =====================================================================
 * JSON
 * ===================================================================== */

void __ASM__ __SAVE_DS__ QJS_ParseJSON(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *buf),
    __REG__(d0, ULONG buf_len),
    __REG__(a3, const char *filename))
{
    *result = JS_ParseJSON(ctx, buf, (size_t)buf_len, filename);
}

void __ASM__ __SAVE_DS__ QJS_JSONStringify(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *obj),
    __REG__(a3, const JSValue *replacer),
    __REG__(d0, const JSValue *space))
{
    *result = JS_JSONStringify(ctx, *obj, *replacer,
                                *((const JSValue *)space));
}

/* =====================================================================
 * ArrayBuffer and TypedArray
 * ===================================================================== */

void __ASM__ __SAVE_DS__ QJS_NewArrayBufferCopy(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const UBYTE *buf),
    __REG__(d0, ULONG len))
{
    *result = JS_NewArrayBufferCopy(ctx, buf, (size_t)len);
}

UBYTE * __ASM__ __SAVE_DS__ QJS_GetArrayBuffer(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, ULONG *psize),
    __REG__(a2, const JSValue *obj))
{
    size_t sz;
    UBYTE *p = (UBYTE *)JS_GetArrayBuffer(ctx, &sz, *obj);
    if (psize) *psize = (ULONG)sz;
    return p;
}

void __ASM__ __SAVE_DS__ QJS_DetachArrayBuffer(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *obj))
{
    JS_DetachArrayBuffer(ctx, *obj);
}

UBYTE * __ASM__ __SAVE_DS__ QJS_GetUint8Array(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, ULONG *psize),
    __REG__(a2, const JSValue *obj))
{
    size_t sz;
    UBYTE *p = (UBYTE *)JS_GetUint8Array(ctx, &sz, *obj);
    if (psize) *psize = (ULONG)sz;
    return p;
}

void __ASM__ __SAVE_DS__ QJS_NewUint8ArrayCopy(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const UBYTE *buf),
    __REG__(d0, ULONG len))
{
    *result = JS_NewUint8ArrayCopy(ctx, buf, (size_t)len);
}

void __ASM__ __SAVE_DS__ QJS_NewTypedArray(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(d0, int argc),
    __REG__(a2, JSValueConst *argv),
    __REG__(d1, int array_type))
{
    *result = JS_NewTypedArray(ctx, argc, argv,
                                (JSTypedArrayEnum)array_type);
}

void __ASM__ __SAVE_DS__ QJS_GetTypedArrayBuffer(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *obj),
    __REG__(a3, ULONG *pbyte_offset),
    __REG__(d0, ULONG *pbyte_length),
    __REG__(d1, ULONG *pbytes_per_element))
{
    size_t off, len, bpe;
    *result = JS_GetTypedArrayBuffer(ctx, *obj, &off, &len, &bpe);
    if (pbyte_offset) *pbyte_offset = (ULONG)off;
    if (pbyte_length) *pbyte_length = (ULONG)len;
    if (pbytes_per_element) *pbytes_per_element = (ULONG)bpe;
}

int __ASM__ __SAVE_DS__ QJS_GetTypedArrayType(
    __REG__(a0, const JSValue *obj))
{
    return JS_GetTypedArrayType(*obj);
}

/* =====================================================================
 * Promise
 * ===================================================================== */

void __ASM__ __SAVE_DS__ QJS_NewPromiseCapability(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, JSValue *resolving_funcs))
{
    *result = JS_NewPromiseCapability(ctx, resolving_funcs);
}

int __ASM__ __SAVE_DS__ QJS_PromiseState(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *promise))
{
    return (int)JS_PromiseState(ctx, *promise);
}

void __ASM__ __SAVE_DS__ QJS_PromiseResult(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *promise))
{
    *result = JS_PromiseResult(ctx, *promise);
}

void __ASM__ __SAVE_DS__ QJS_NewSettledPromise(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(d0, int is_reject),
    __REG__(a2, const JSValue *value))
{
    *result = JS_NewSettledPromise(ctx, is_reject, *value);
}

/* =====================================================================
 * Module system
 * ===================================================================== */

JSModuleDef * __ASM__ __SAVE_DS__ QJS_NewCModule(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const char *name_str),
    __REG__(a2, JSModuleInitFunc *func))
{
    return JS_NewCModule(ctx, name_str, func);
}

int __ASM__ __SAVE_DS__ QJS_AddModuleExport(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, JSModuleDef *m),
    __REG__(a2, const char *name_str))
{
    return JS_AddModuleExport(ctx, m, name_str);
}

int __ASM__ __SAVE_DS__ QJS_SetModuleExport(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, JSModuleDef *m),
    __REG__(a2, const char *export_name),
    __REG__(a3, JSValue *val))
{
    return JS_SetModuleExport(ctx, m, export_name, *val);
}

JSAtom __ASM__ __SAVE_DS__ QJS_GetModuleName(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, JSModuleDef *m))
{
    return JS_GetModuleName(ctx, m);
}

void __ASM__ __SAVE_DS__ QJS_GetImportMeta(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, JSModuleDef *m))
{
    *result = JS_GetImportMeta(ctx, m);
}

void __ASM__ __SAVE_DS__ QJS_GetModuleNamespace(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, JSModuleDef *m))
{
    *result = JS_GetModuleNamespace(ctx, m);
}

void __ASM__ __SAVE_DS__ QJS_LoadModule(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *basename),
    __REG__(a3, const char *filename))
{
    *result = JS_LoadModule(ctx, basename, filename);
}

/* =====================================================================
 * C function creation
 * ===================================================================== */

void __ASM__ __SAVE_DS__ QJS_NewCFunction2(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, JSCFunction *func),
    __REG__(a3, const char *name),
    __REG__(d0, int length),
    __REG__(d1, int cproto),
    __REG__(d2, int magic))
{
    *result = JS_NewCFunction2(ctx, func, name, length,
                                (JSCFunctionEnum)cproto, magic);
}

void __ASM__ __SAVE_DS__ QJS_NewCFunctionData(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, JSCFunctionData *func),
    __REG__(d0, int length),
    __REG__(d1, int magic),
    __REG__(d2, int data_len),
    __REG__(d3, JSValueConst *data))
{
    *result = JS_NewCFunctionData(ctx, func, length, magic,
                                   data_len, data);
}

int __ASM__ __SAVE_DS__ QJS_SetPropertyFunctionList(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *obj),
    __REG__(a2, const JSCFunctionListEntry *tab),
    __REG__(d0, int len))
{
    return JS_SetPropertyFunctionList(ctx, *obj, tab, len);
}

/* =====================================================================
 * Class system
 * ===================================================================== */

JSClassID __ASM__ __SAVE_DS__ QJS_NewClassID(
    __REG__(a0, JSRuntime *rt),
    __REG__(a1, JSClassID *pclass_id))
{
    return JS_NewClassID(rt, pclass_id);
}

int __ASM__ __SAVE_DS__ QJS_NewClass(
    __REG__(a0, JSRuntime *rt),
    __REG__(d0, JSClassID class_id),
    __REG__(a1, const JSClassDef *class_def))
{
    return JS_NewClass(rt, class_id, class_def);
}

JSClassID __ASM__ __SAVE_DS__ QJS_GetClassID(
    __REG__(a0, const JSValue *val))
{
    return JS_GetClassID(*val);
}

int __ASM__ __SAVE_DS__ QJS_IsRegisteredClass(
    __REG__(a0, JSRuntime *rt),
    __REG__(d0, JSClassID class_id))
{
    return JS_IsRegisteredClass(rt, class_id);
}

void __ASM__ __SAVE_DS__ QJS_SetClassProto(
    __REG__(a0, JSContext *ctx),
    __REG__(d0, JSClassID class_id),
    __REG__(a1, JSValue *obj))
{
    JS_SetClassProto(ctx, class_id, *obj);
}

void __ASM__ __SAVE_DS__ QJS_GetClassProto(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(d0, JSClassID class_id))
{
    *result = JS_GetClassProto(ctx, class_id);
}

int __ASM__ __SAVE_DS__ QJS_SetOpaque(
    __REG__(a0, const JSValue *obj),
    __REG__(a1, void *opaque))
{
    return JS_SetOpaque(*obj, opaque);
}

void * __ASM__ __SAVE_DS__ QJS_GetOpaque(
    __REG__(a0, const JSValue *obj),
    __REG__(d0, JSClassID class_id))
{
    return JS_GetOpaque(*obj, class_id);
}

void * __ASM__ __SAVE_DS__ QJS_GetOpaque2(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *obj),
    __REG__(d0, JSClassID class_id))
{
    return JS_GetOpaque2(ctx, *obj, class_id);
}

JSAtom __ASM__ __SAVE_DS__ QJS_GetClassName(
    __REG__(a0, JSRuntime *rt),
    __REG__(d0, JSClassID class_id))
{
    return JS_GetClassName(rt, class_id);
}

/* =====================================================================
 * Memory management
 * ===================================================================== */

void * __ASM__ __SAVE_DS__ QJS_Malloc(
    __REG__(a0, JSContext *ctx),
    __REG__(d0, ULONG size))
{
    return js_malloc(ctx, (size_t)size);
}

void __ASM__ __SAVE_DS__ QJS_Free(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, void *ptr))
{
    js_free(ctx, ptr);
}

void * __ASM__ __SAVE_DS__ QJS_Realloc(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, void *ptr),
    __REG__(d0, ULONG size))
{
    return js_realloc(ctx, ptr, (size_t)size);
}

void * __ASM__ __SAVE_DS__ QJS_Mallocz(
    __REG__(a0, JSContext *ctx),
    __REG__(d0, ULONG size))
{
    return js_mallocz(ctx, (size_t)size);
}

char * __ASM__ __SAVE_DS__ QJS_Strdup(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const char *str))
{
    return js_strdup(ctx, str);
}

void __ASM__ __SAVE_DS__ QJS_FreeCStringRT(
    __REG__(a0, JSRuntime *rt),
    __REG__(a1, const char *ptr))
{
    JS_FreeCStringRT(rt, ptr);
}

/* =====================================================================
 * Serialization (binary JSON)
 * ===================================================================== */

UBYTE * __ASM__ __SAVE_DS__ QJS_WriteObject(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, ULONG *psize),
    __REG__(a2, const JSValue *obj),
    __REG__(d0, int flags))
{
    size_t sz;
    UBYTE *p = (UBYTE *)JS_WriteObject(ctx, &sz, *obj, flags);
    if (psize) *psize = (ULONG)sz;
    return p;
}

void __ASM__ __SAVE_DS__ QJS_ReadObject(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const UBYTE *buf),
    __REG__(d0, ULONG buf_len),
    __REG__(d1, int flags))
{
    *result = JS_ReadObject(ctx, buf, (size_t)buf_len, flags);
}

/* =====================================================================
 * Job queue
 * ===================================================================== */

int __ASM__ __SAVE_DS__ QJS_IsJobPending(
    __REG__(a0, JSRuntime *rt))
{
    return JS_IsJobPending(rt);
}

int __ASM__ __SAVE_DS__ QJS_ExecutePendingJob(
    __REG__(a0, JSRuntime *rt),
    __REG__(a1, JSContext **pctx))
{
    return JS_ExecutePendingJob(rt, pctx);
}

/* =====================================================================
 * Comparison
 * ===================================================================== */

int __ASM__ __SAVE_DS__ QJS_IsEqual(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *op1),
    __REG__(a2, const JSValue *op2))
{
    return JS_IsEqual(ctx, *op1, *op2);
}

int __ASM__ __SAVE_DS__ QJS_IsStrictEqual(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *op1),
    __REG__(a2, const JSValue *op2))
{
    return JS_IsStrictEqual(ctx, *op1, *op2);
}

int __ASM__ __SAVE_DS__ QJS_IsSameValue(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *op1),
    __REG__(a2, const JSValue *op2))
{
    return JS_IsSameValue(ctx, *op1, *op2);
}

int __ASM__ __SAVE_DS__ QJS_IsInstanceOf(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *val),
    __REG__(a2, const JSValue *obj))
{
    return JS_IsInstanceOf(ctx, *val, *obj);
}

/* =====================================================================
 * std/os library helpers
 * ===================================================================== */

void * __ASM__ __SAVE_DS__ QJS_InitModuleStd(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const char *name))
{
    return (void *)js_init_module_std(ctx, name);
}

void * __ASM__ __SAVE_DS__ QJS_InitModuleOs(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const char *name))
{
    return (void *)js_init_module_os(ctx, name);
}

void __ASM__ __SAVE_DS__ QJS_StdAddHelpers(
    __REG__(a0, JSContext *ctx),
    __REG__(d0, int argc),
    __REG__(a1, char **argv))
{
    js_std_add_helpers(ctx, argc, argv);
}

void __ASM__ __SAVE_DS__ QJS_StdInitHandlers(
    __REG__(a0, JSRuntime *rt))
{
    js_std_init_handlers(rt);
}

void __ASM__ __SAVE_DS__ QJS_StdFreeHandlers(
    __REG__(a0, JSRuntime *rt))
{
    js_std_free_handlers(rt);
}

int __ASM__ __SAVE_DS__ QJS_StdLoop(
    __REG__(a0, JSContext *ctx))
{
    return js_std_loop(ctx);
}

void __ASM__ __SAVE_DS__ QJS_StdDumpError(
    __REG__(a0, JSContext *ctx))
{
    js_std_dump_error(ctx);
}

void __ASM__ __SAVE_DS__ QJS_StdEvalBinary(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const UBYTE *buf),
    __REG__(d0, ULONG buf_len),
    __REG__(d1, int load_only))
{
    js_std_eval_binary(ctx, buf, (size_t)buf_len, load_only);
}

/* =====================================================================
 * Miscellaneous
 * ===================================================================== */

const char * __ASM__ __SAVE_DS__ QJS_GetVersion(void)
{
    return JS_GetVersion();
}

void __ASM__ __SAVE_DS__ QJS_ComputeMemoryUsage(
    __REG__(a0, JSRuntime *rt),
    __REG__(a1, JSMemoryUsage *s))
{
    JS_ComputeMemoryUsage(rt, s);
}

JSAtom __ASM__ __SAVE_DS__ QJS_GetScriptOrModuleName(
    __REG__(a0, JSContext *ctx),
    __REG__(d0, int n_stack_levels))
{
    return JS_GetScriptOrModuleName(ctx, n_stack_levels);
}

void __ASM__ __SAVE_DS__ QJS_SetDumpFlags(
    __REG__(a0, JSRuntime *rt),
    __REG__(d0, ULONG flags))
{
    JS_SetDumpFlags(rt, (uint64_t)flags);
}

ULONG __ASM__ __SAVE_DS__ QJS_GetGCThreshold(
    __REG__(a0, JSRuntime *rt))
{
    return (ULONG)JS_GetGCThreshold(rt);
}

void __ASM__ __SAVE_DS__ QJS_SetGCThreshold(
    __REG__(a0, JSRuntime *rt),
    __REG__(d0, ULONG gc_threshold))
{
    JS_SetGCThreshold(rt, (size_t)gc_threshold);
}

/* =====================================================================
 * Additional value operations
 * ===================================================================== */

void __ASM__ __SAVE_DS__ QJS_NewProxy(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *target),
    __REG__(a3, const JSValue *handler))
{
    *result = JS_NewProxy(ctx, *target, *handler);
}

void __ASM__ __SAVE_DS__ QJS_GetProxyTarget(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *proxy))
{
    *result = JS_GetProxyTarget(ctx, *proxy);
}

void __ASM__ __SAVE_DS__ QJS_GetProxyHandler(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const JSValue *proxy))
{
    *result = JS_GetProxyHandler(ctx, *proxy);
}

void __ASM__ __SAVE_DS__ QJS_SetIsHTMLDDA(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *obj))
{
    JS_SetIsHTMLDDA(ctx, *obj);
}

/* =====================================================================
 * Callbacks
 * ===================================================================== */

void __ASM__ __SAVE_DS__ QJS_SetInterruptHandler(
    __REG__(a0, JSRuntime *rt),
    __REG__(a1, JSInterruptHandler *cb),
    __REG__(a2, void *opaque))
{
    JS_SetInterruptHandler(rt, cb, opaque);
}

void __ASM__ __SAVE_DS__ QJS_SetModuleLoaderFunc(
    __REG__(a0, JSRuntime *rt),
    __REG__(a1, JSModuleNormalizeFunc *module_normalize),
    __REG__(a2, JSModuleLoaderFunc *module_loader),
    __REG__(a3, void *opaque))
{
    JS_SetModuleLoaderFunc(rt, module_normalize, module_loader, opaque);
}

void __ASM__ __SAVE_DS__ QJS_SetCanBlock(
    __REG__(a0, JSRuntime *rt),
    __REG__(d0, int can_block))
{
    JS_SetCanBlock(rt, can_block);
}

int __ASM__ __SAVE_DS__ QJS_EnqueueJob(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, JSJobFunc *job_func),
    __REG__(d0, int argc),
    __REG__(a2, JSValueConst *argv))
{
    return JS_EnqueueJob(ctx, job_func, argc, argv);
}

/* =====================================================================
 * Additional functions
 * ===================================================================== */

void __ASM__ __SAVE_DS__ QJS_MarkValue(
    __REG__(a0, JSRuntime *rt),
    __REG__(a1, const JSValue *val),
    __REG__(a2, JS_MarkFunc *mark_func))
{
    JS_MarkValue(rt, *val, mark_func);
}

int __ASM__ __SAVE_DS__ QJS_AddRuntimeFinalizer(
    __REG__(a0, JSRuntime *rt),
    __REG__(a1, JSRuntimeFinalizer *finalizer),
    __REG__(a2, void *arg))
{
    return JS_AddRuntimeFinalizer(rt, finalizer, arg);
}

void __ASM__ __SAVE_DS__ QJS_NewObjectFrom(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(d0, int count),
    __REG__(a2, const JSAtom *props),
    __REG__(a3, const JSValue *values))
{
    *result = JS_NewObjectFrom(ctx, count, props, values);
}

void __ASM__ __SAVE_DS__ QJS_NewObjectFromStr(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(d0, int count),
    __REG__(a2, const char **props),
    __REG__(a3, const JSValue *values))
{
    *result = JS_NewObjectFromStr(ctx, count, props, values);
}

void __ASM__ __SAVE_DS__ QJS_NewArrayFrom(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(d0, int count),
    __REG__(a2, const JSValue *values))
{
    *result = JS_NewArrayFrom(ctx, count, values);
}

int __ASM__ __SAVE_DS__ QJS_SetLength(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, const JSValue *obj),
    __REG__(d0, long len))
{
    return JS_SetLength(ctx, *obj, (int64_t)len);
}

void __ASM__ __SAVE_DS__ QJS_PrintValue(
    __REG__(a0, JSContext *ctx),
    __REG__(a1, JSPrintValueWrite *write_func),
    __REG__(a2, void *write_opaque),
    __REG__(a3, const JSValue *val),
    __REG__(d0, const JSPrintValueOptions *options))
{
    JS_PrintValue(ctx, write_func, write_opaque, *val, options);
}

void __ASM__ __SAVE_DS__ QJS_Eval2(
    __REG__(a0, JSValue *result),
    __REG__(a1, JSContext *ctx),
    __REG__(a2, const char *input),
    __REG__(d0, ULONG input_len),
    __REG__(a3, JSEvalOptions *options))
{
    *result = JS_Eval2(ctx, input, (size_t)input_len, options);
}

int __ASM__ __SAVE_DS__ QJS_IsImmutableArrayBuffer(
    __REG__(a0, const JSValue *obj))
{
    return JS_IsImmutableArrayBuffer(*obj);
}

int __ASM__ __SAVE_DS__ QJS_SetImmutableArrayBuffer(
    __REG__(a0, const JSValue *obj),
    __REG__(d0, int immutable))
{
    return JS_SetImmutableArrayBuffer(*obj, immutable);
}
