/*
 * QuickJS stand alone interpreter
 *
 * Copyright (c) 2017-2021 Fabrice Bellard
 * Copyright (c) 2017-2021 Charlie Gordon
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
 * THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <inttypes.h>
#include <string.h>
#include <assert.h>
#include <errno.h>
#include <fcntl.h>
#include <time.h>

#include "cutils.h"
#include "quickjs.h"
#include "quickjs-libc.h"

#if defined(__VBCC__) || defined(__SASC) || defined(__AC__)
/* The stack qjs gives itself when the Shell's is smaller: the "floor".
 *
 * vbcc, SAS/C and AC start-up code all read the variable __stack: if
 * the stack the program was started with is smaller than that many
 * bytes, it allocates a block of that size, moves to it with exec's
 * StackSwap() before main() runs, and moves back and frees it on exit.
 * A Shell whose Stack setting is already larger is left alone.  AC
 * predefines __SASC; the __AC__ test is kept so a future AC that
 * drops that SAS/C alias still gets the floor.
 *
 * 64 KB is what qjs itself and the engine need to get going. It used
 * to be 512 KB, because that block was all the stack JavaScript would
 * ever have (about 640 nested calls). It no longer is: when a script
 * recurses deeper, quickjs.library continues on further blocks, taken
 * when needed and given back afterwards, up to the cap (--stack-size,
 * 1 MB unless told otherwise). docs/STACK.md has the whole story; the
 * options --stack-floor, --stack-chunk and --stack-size set the three
 * sizes for one run or, in S:QJS-Config.txt, for every run.
 *
 * This number is the floor qjs is built with and cannot be lowered at
 * run time, because the start-up code has used it before any option is
 * read. --stack-floor can raise it: the library then runs JavaScript
 * on a first block of that size instead of on this one. To build a qjs
 * with another floor, change this one number (or build with
 * -DQJS_OWN_STACK_SIZE=n); 0 turns the feature off and goes back to
 * asking the user to type "Stack 65536". */
#ifndef QJS_OWN_STACK_SIZE
#define QJS_OWN_STACK_SIZE (64UL * 1024UL)
#endif
#if QJS_OWN_STACK_SIZE > 0
unsigned long __stack = QJS_OWN_STACK_SIZE;
#endif
#endif /* __VBCC__ || __SASC || __AC__ */

#ifdef __VBCC__
/* AmigaOS port version — bump in step with library/vbcc/libraryconfig.h
 * LIBRARY_VERSION_STRING so --help and the $VER string agree. */
#define AMIGA_PORT_VERSION "0.241"
#define AMIGA_PORT_DATE    "15.11.2026"
#define AMIGA_PORT_DATE_US "11/15/2026"
/* AmigaOS version string — queryable via the "version" CLI command */
static const char amiga_ver[] =
    "$VER: qjs " AMIGA_PORT_VERSION " (" AMIGA_PORT_DATE ")";
extern int amiga_force_color;
#include <proto/dos.h>
#include "amiga_compat_vbcc.h"

#ifdef QJS_USE_LIBRARY
/* When using the library, quickjs-libc functions are inside
 * quickjs.library. Route all calls through bridge trampolines. */
extern void *bridge_InitModuleStd(void *ctx, const char *name);
extern void *bridge_InitModuleOS(void *ctx, const char *name);
extern void *bridge_InitModuleBJSON(void *ctx, const char *name);
extern void *bridge_InitModuleNet(void *ctx, const char *name);
extern void bridge_InstallChildProcessGlobal(void *ctx);
extern void bridge_InstallCryptoGlobal(void *ctx);
extern void bridge_InstallAmigaFFIGlobal(void *ctx);
extern void  bridge_StdInitHandlers(void *rt);
extern void  bridge_StdFreeHandlers(void *rt);
extern void  bridge_StdAddHelpers(void *ctx, int argc, char **argv);
extern int   bridge_StdLoop(void *ctx);
extern void  bridge_StdEvalBinary(void *ctx, const void *buf,
                                  unsigned long len, int flags);
extern void  bridge_StdDumpError(void *ctx);
extern void *bridge_LoadFile(void *ctx, size_t *plen, const char *fn);
extern void  bridge_SetModuleLoader(void *rt);
/* QJS_SetStackSizes: floor, block size and cap of the growable stack,
 * in bytes; QJS_STACK_KEEP leaves one as it is (docs/STACK.md). */
extern void  bridge_SetStackSizes(void *rt, unsigned long floor,
                                  unsigned long chunk, unsigned long cap);
#define QJS_STACK_KEEP (~0UL)

#define js_init_module_std(ctx, name)    bridge_InitModuleStd(ctx, name)
#define js_init_module_os(ctx, name)     bridge_InitModuleOS(ctx, name)
#define js_init_module_bjson(ctx, name)  bridge_InitModuleBJSON(ctx, name)
#define js_std_init_handlers(rt)         bridge_StdInitHandlers(rt)
#define js_std_free_handlers(rt)         bridge_StdFreeHandlers(rt)
#define js_std_add_helpers(ctx, ac, av)  bridge_StdAddHelpers(ctx, ac, av)
#define js_std_loop(ctx)                 bridge_StdLoop(ctx)
#define js_std_eval_binary(c, b, l, f)   bridge_StdEvalBinary(c, b, l, f)
#define js_std_dump_error(ctx)           bridge_StdDumpError(ctx)
#define js_load_file(ctx, pl, fn)        bridge_LoadFile(ctx, pl, fn)
#endif /* QJS_USE_LIBRARY */

#elif defined(__SASC)
static const char amiga_ver[] = "$VER: qjs 0.49 (27.3.2026)";
#include "amiga_ssl.h"
extern int amiga_force_color;
#include <proto/dos.h>
#endif

#if defined(__SASC) || defined(__VBCC__)
/* Read S:QJS-Config.txt and inject options into argc/argv.
 * Format: one option per line (e.g. "--std").  Blank lines and
 * lines starting with '#' are ignored.  CLI args override config. */
static void amiga_load_config(int *pargc, char ***pargv)
{
    static char config_buf[1024];
    static char *new_argv[64];
    FILE *f;
    int new_argc, orig_argc, i;
    char *p, *end;

    f = fopen("S:QJS-Config.txt", "r");
    if (!f) return;

    i = fread(config_buf, 1, sizeof(config_buf) - 1, f);
    fclose(f);
    if (i <= 0) return;
    config_buf[i] = '\0';

    orig_argc = *pargc;
    new_argc = 0;
    new_argv[new_argc++] = (*pargv)[0];

    p = config_buf;
    end = config_buf + i;
    while (p < end && new_argc < 60) {
        while (p < end && (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n'))
            p++;
        if (p >= end) break;
        if (*p == '#') {
            while (p < end && *p != '\n') p++;
            continue;
        }
        new_argv[new_argc++] = p;
        while (p < end && *p != '\n' && *p != '\r')
            p++;
        if (p < end) *p++ = '\0';
        {
            char *t = new_argv[new_argc - 1] + strlen(new_argv[new_argc - 1]) - 1;
            while (t >= new_argv[new_argc - 1] && (*t == ' ' || *t == '\t'))
                *t-- = '\0';
        }
        if (new_argv[new_argc - 1][0] == '\0')
            new_argc--;
    }

    for (i = 1; i < orig_argc && new_argc < 63; i++)
        new_argv[new_argc++] = (*pargv)[i];

    new_argv[new_argc] = NULL;
    *pargc = new_argc;
    *pargv = new_argv;
}
#endif /* __SASC || __VBCC__ */

#ifdef QJS_USE_MIMALLOC
#include <mimalloc.h>
#endif

extern const uint8_t qjsc_repl[];
extern const uint32_t qjsc_repl_size;
extern const uint8_t qjsc_standalone[];
extern const uint32_t qjsc_standalone_size;
#ifdef __VBCC__
/* Extended mode is ON by default on Amiga — scripts get URL, TextEncoder,
 * console.*, process, path, AbortController, etc. without needing a flag.
 * Pass --no-extensions (or -nox) to disable for a stock-quickjs-ng env.
 * The bytecode lives in quickjs.library; call via the LVO bridge. */
extern void bridge_InstallExtended(struct JSContext *ctx);
static int extended_mode = 1;
#endif

/* Must match standalone.js */
#define TRAILER_SIZE 12
static const char trailer_magic[] = "quickjs2";
static const int trailer_magic_size = sizeof(trailer_magic) - 1;
static const int trailer_size = TRAILER_SIZE;

static int qjs__argc;
static char **qjs__argv;


static bool is_standalone(const char *exe)
{
    FILE *exe_f;
    uint8_t buf[TRAILER_SIZE];

    exe_f = fopen(exe, "rb");
    if (!exe_f)
        return false;
    if (fseek(exe_f, -trailer_size, SEEK_END) < 0)
        goto fail;
    if (fread(buf, 1, trailer_size, exe_f) != trailer_size)
        goto fail;
    fclose(exe_f);
    return !memcmp(buf, trailer_magic, trailer_magic_size);
fail:
    fclose(exe_f);
    return false;
}

static JSValue load_standalone_module(JSContext *ctx)
{
    JSModuleDef *m;
    JSValue obj, val;
    obj = JS_ReadObject(ctx, qjsc_standalone, qjsc_standalone_size, JS_READ_OBJ_BYTECODE);
    if (JS_IsException(obj))
        goto exception;
    assert(JS_VALUE_GET_TAG(obj) == JS_TAG_MODULE);
    if (JS_ResolveModule(ctx, obj) < 0) {
        JS_FreeValue(ctx, obj);
        goto exception;
    }
    if (js_module_set_import_meta(ctx, obj, false, true) < 0) {
        JS_FreeValue(ctx, obj);
        goto exception;
    }
    val = JS_EvalFunction(ctx, JS_DupValue(ctx, obj));
    val = js_std_await(ctx, val);

    if (JS_IsException(val)) {
        JS_FreeValue(ctx, obj);
    exception:
        js_std_dump_error(ctx);
        exit(1);
    }
    JS_FreeValue(ctx, val);

    m = JS_VALUE_GET_PTR(obj);
    JS_FreeValue(ctx, obj);
    return JS_GetModuleNamespace(ctx, m);
}

static int eval_buf(JSContext *ctx, const void *buf, int buf_len,
                    const char *filename, int eval_flags)
{
    bool use_realpath;
    JSValue val;
    int ret;

#ifdef QJS_USE_LIBRARY
    /* Use library's EvalBuf which runs entirely inside the library,
     * avoiding the JS_Eval bridge trampoline issue. Handles both
     * global scripts and module evaluation. */
    {
        extern long bridge_EvalBuf(JSContext *ctx, const char *input,
            unsigned long input_len, const char *filename, int eval_flags);
        long esr = bridge_EvalBuf(ctx, buf, (unsigned long)buf_len,
                                   filename, eval_flags);
        fflush(stdout);
        ret = (esr < 0) ? -1 : 0;
        if (ret < 0) {
            js_std_dump_error(ctx);
        }
    }
    return ret;
#else
    if ((eval_flags & JS_EVAL_TYPE_MASK) == JS_EVAL_TYPE_MODULE) {
        /* for the modules, we compile then run to be able to set
           import.meta */
        val = JS_Eval(ctx, buf, buf_len, filename,
                      eval_flags | JS_EVAL_FLAG_COMPILE_ONLY);
        if (!JS_IsException(val)) {
            /* ex. "<cmdline>" pr "/dev/stdin" */
            use_realpath =
                !(*filename == '<' || !strncmp(filename, "/dev/", 5));
            if (js_module_set_import_meta(ctx, val, use_realpath, true) < 0) {
                js_std_dump_error(ctx);
                ret = -1;
                goto end;
            }
            val = JS_EvalFunction(ctx, val);
        }
        val = js_std_await(ctx, val);
    } else {
        val = JS_Eval(ctx, buf, buf_len, filename, eval_flags);
    }
    if (JS_IsException(val)) {
        js_std_dump_error(ctx);
        ret = -1;
    } else {
        ret = 0;
    }
end:
    JS_FreeValue(ctx, val);
    return ret;
#endif
}

static int eval_file(JSContext *ctx, const char *filename, int module)
{
    uint8_t *buf;
    int ret, eval_flags;
    size_t buf_len;

    buf = js_load_file(ctx, &buf_len, filename);
    if (!buf) {
        perror(filename);
        exit(1);
    }

#ifdef QJS_USE_LIBRARY
    /* Whether the file is a module is decided by the library while it
     * compiles it (QJS_EVAL_AUTO_MODULE, bit 14 of the flags; see
     * QJS_EvalBuf_impl). JS_DetectModule would build a second runtime
     * and compile the file twice. Needs quickjs.library 0.230. */
    if (module < 0 && !js__has_suffix(filename, ".mjs"))
        eval_flags = JS_EVAL_TYPE_GLOBAL | 0x4000;
    else if (module)
        eval_flags = JS_EVAL_TYPE_MODULE;
    else
        eval_flags = JS_EVAL_TYPE_GLOBAL;
#else
    if (module < 0) {
        module = (js__has_suffix(filename, ".mjs") ||
                  JS_DetectModule((const char *)buf, buf_len));
    }
    if (module)
        eval_flags = JS_EVAL_TYPE_MODULE;
    else
        eval_flags = JS_EVAL_TYPE_GLOBAL;
#endif
    ret = eval_buf(ctx, buf, buf_len, filename, eval_flags);
    js_free(ctx, buf);
    return ret;
}

static int64_t parse_limit(const char *arg) {
    /* Integer-only parser — upstream used strtod to accept fractional
     * values like "1.5m". We drop that to keep the CLI FPU-free so it
     * runs on no-FPU 68k hardware (A1200). Suffix is required when
     * the value would otherwise overflow the non-suffixed implied unit. */
    const char *p = arg;
    unsigned long unit = 1024; /* default to traditional KB */
    unsigned long long value = 0;
    int any = 0;

    while (*p >= '0' && *p <= '9') {
        value = value * 10 + (unsigned long)(*p - '0');
        p++;
        any = 1;
    }

    if (!any) {
        fprintf(stderr, "Invalid limit: %s\n", arg);
        return -1;
    }

    if (*p) {
        switch (*p++) {
        case 'b': case 'B': unit = 1UL <<  0; break;
        case 'k': case 'K': unit = 1UL << 10; break; /* IEC kibibytes */
        case 'm': case 'M': unit = 1UL << 20; break; /* IEC mebibytes */
        case 'g': case 'G': unit = 1UL << 30; break; /* IEC gigibytes */
        default:
            fprintf(stderr, "Invalid limit: %s, unrecognized suffix, only k,m,g are allowed\n", arg);
            return -1;
        }
        if (*p) {
            fprintf(stderr, "Invalid limit: %s, only one suffix allowed\n", arg);
            return -1;
        }
    }

    return (int64_t)(value * unit);
}

static JSValue js_gc(JSContext *ctx, JSValueConst this_val,
                     int argc, JSValueConst *argv)
{
    JS_RunGC(JS_GetRuntime(ctx));
    return JS_UNDEFINED;
}

static JSValue js_navigator_get_userAgent(JSContext *ctx, JSValueConst this_val)
{
    char version[32];
    snprintf(version, sizeof(version), "quickjs-ng/%s", JS_GetVersion());
    return JS_NewString(ctx, version);
}

static const JSCFunctionListEntry navigator_proto_funcs[] = {
    JS_CGETSET_DEF2("userAgent", js_navigator_get_userAgent, NULL, JS_PROP_CONFIGURABLE | JS_PROP_ENUMERABLE),
    JS_PROP_STRING_DEF("[Symbol.toStringTag]", "Navigator", JS_PROP_CONFIGURABLE),
};

static const JSCFunctionListEntry global_obj[] = {
    JS_CFUNC_DEF("gc", 0, js_gc),
};

/* also used to initialize the worker context */
static JSContext *JS_NewCustomContext(JSRuntime *rt)
{
    JSContext *ctx;
    JSValue global, args, navigator_proto, navigator;
    int i;

    ctx = JS_NewContext(rt);
    if (!ctx)
        return NULL;
    /* system modules */
    js_init_module_std(ctx, "qjs:std");
    js_init_module_os(ctx, "qjs:os");
    js_init_module_bjson(ctx, "qjs:bjson");
#ifdef QJS_USE_LIBRARY
    bridge_InitModuleNet(ctx, "qjs:net");
    bridge_InstallChildProcessGlobal(ctx);
    bridge_InstallCryptoGlobal(ctx);
    bridge_InstallAmigaFFIGlobal(ctx);
#endif

    global = JS_GetGlobalObject(ctx);
    JS_SetPropertyFunctionList(ctx, global, global_obj, countof(global_obj));
    args = JS_NewArray(ctx);
    for(i = 0; i < qjs__argc; i++) {
        JS_SetPropertyUint32(ctx, args, i, JS_NewString(ctx, qjs__argv[i]));
    }
    JS_DefinePropertyValueStr(ctx, global, "execArgv", args, JS_PROP_C_W_E);
    { JSValue s = JS_NewString(ctx, qjs__argv[0]);
      JS_DefinePropertyValueStr(ctx, global, "argv0", s, JS_PROP_C_W_E); }
    navigator_proto = JS_NewObject(ctx);
    JS_SetPropertyFunctionList(ctx, navigator_proto, navigator_proto_funcs, countof(navigator_proto_funcs));
    navigator = JS_NewObjectProto(ctx, navigator_proto);
    JS_DefinePropertyValueStr(ctx, global, "navigator", navigator, JS_PROP_CONFIGURABLE | JS_PROP_ENUMERABLE);
    JS_FreeValue(ctx, global);
    JS_FreeValue(ctx, navigator_proto);

    /* Clear any exception from navigator/SPFL setup */
    if (JS_HasException(ctx)) {
        JSValue exc = JS_GetException(ctx);
        JS_FreeValue(ctx, exc);
    }

    return ctx;
}

struct trace_malloc_data {
    uint8_t *base;
};

static inline unsigned long long js_trace_malloc_ptr_offset(uint8_t *ptr,
                                                struct trace_malloc_data *dp)
{
    return ptr - dp->base;
}

static void JS_PRINTF_FORMAT_ATTR(2, 3) js_trace_malloc_printf(void *opaque, JS_PRINTF_FORMAT const char *fmt, ...)
{
    va_list ap;
    int c;

    va_start(ap, fmt);
    while ((c = *fmt++) != '\0') {
        if (c == '%') {
            /* only handle %p and %zd */
            if (*fmt == 'p') {
                uint8_t *ptr = va_arg(ap, void *);
                if (ptr == NULL) {
                    printf("NULL");
                } else {
                    printf("H%+06lld.%zd",
                           js_trace_malloc_ptr_offset(ptr, opaque),
                           js__malloc_usable_size(ptr));
                }
                fmt++;
                continue;
            }
            if (fmt[0] == 'z' && fmt[1] == 'd') {
                size_t sz = va_arg(ap, size_t);
                printf("%zd", sz);
                fmt += 2;
                continue;
            }
        }
        putc(c, stdout);
    }
    va_end(ap);
}

static void js_trace_malloc_init(struct trace_malloc_data *s)
{
    free(s->base = malloc(8));
}

static void *js_trace_calloc(void *opaque, size_t count, size_t size)
{
    void *ptr;
    ptr = calloc(count, size);
    js_trace_malloc_printf(opaque, "C %zd %zd -> %p\n", count, size, ptr);
    return ptr;
}

static void *js_trace_malloc(void *opaque, size_t size)
{
    void *ptr;
    ptr = malloc(size);
    js_trace_malloc_printf(opaque, "A %zd -> %p\n", size, ptr);
    return ptr;
}

static void js_trace_free(void *opaque, void *ptr)
{
    if (!ptr)
        return;
    js_trace_malloc_printf(opaque, "F %p\n", ptr);
    free(ptr);
}

static void *js_trace_realloc(void *opaque, void *ptr, size_t size)
{
    js_trace_malloc_printf(opaque, "R %zd %p", size, ptr);
    ptr = realloc(ptr, size);
    js_trace_malloc_printf(opaque, " -> %p\n", ptr);
    return ptr;
}

static const JSMallocFunctions trace_mf = {
    js_trace_calloc,
    js_trace_malloc,
    js_trace_free,
    js_trace_realloc,
    js__malloc_usable_size
};

#ifdef QJS_USE_MIMALLOC
static void *js_mi_calloc(void *opaque, size_t count, size_t size)
{
    return mi_calloc(count, size);
}

static void *js_mi_malloc(void *opaque, size_t size)
{
    return mi_malloc(size);
}

static void js_mi_free(void *opaque, void *ptr)
{
    if (!ptr)
        return;
    mi_free(ptr);
}

static void *js_mi_realloc(void *opaque, void *ptr, size_t size)
{
    return mi_realloc(ptr, size);
}

static const JSMallocFunctions mi_mf = {
    js_mi_calloc,
    js_mi_malloc,
    js_mi_free,
    js_mi_realloc,
    mi_malloc_usable_size
};
#endif

#define PROG_NAME "qjs"

#ifdef __VBCC__
/* Compile-time engine version so help() doesn't need to call JS_GetVersion
 * via LVO — that would force opening quickjs.library (~1MB disk load on
 * floppy) just to print --help. */
#define QJS__STR(x) #x
#define QJS__XSTR(x) QJS__STR(x)
#define QJS_ENGINE_VERSION_STATIC \
    QJS__XSTR(QJS_VERSION_MAJOR) "." QJS__XSTR(QJS_VERSION_MINOR) "." QJS__XSTR(QJS_VERSION_PATCH)

/* Ctrl-C aborts the running script (T-ctrl-c-kill-jsvm). The engine
 * polls this handler periodically during interpretation; returning 1
 * raises an uncatchable interrupted error, so a runaway script (e.g.
 * for(;;);) returns control to the Shell / REPL instead of requiring
 * the whole Shell to be killed.
 *
 * SetSignal(0, SIGBREAKF_CTRL_C) atomically test-and-clears the
 * Ctrl-C bit and returns the previous signal set. Raw exec call
 * (SysBase@4, LVO -306) in the established qjs.c style so this
 * callback — invoked from inside quickjs.library's interpreter
 * loop — has zero dependence on the CLI's data segment or any
 * link library. SIGBREAKF_CTRL_C = 1<<12. */
static int amiga_ctrl_c_interrupt(JSRuntime *rt, void *opaque)
{
    void *sysbase = *(void **)4;
    unsigned long (*setsignal)(__reg("a6") void *,
                               __reg("d0") unsigned long,
                               __reg("d1") unsigned long) =
        (void *)((char *)sysbase - 306);
    (void)rt; (void)opaque;
    if (setsignal(sysbase, 0UL, 0x1000UL) & 0x1000UL)
        return 1; /* abort the running script */
    return 0;
}

#endif /* __VBCC__ */

#ifdef __VBCC__
#include <exec/libraries.h>

extern struct Library *QJSBase;

/* -v / --version: one line for the CLI, one for the library that is
 * actually loaded, and one per bytecode file found beside it. The library line comes from the loaded library's
 * own identification string, so it shows the variant (020soft, 060fpu,
 * ...) and tells an old library still in memory from a new one on
 * disk. */
extern void qjs_show_qjsb_versions(unsigned long library_version);  /* library/vbcc/cli_qjsb_versions.c */

static void version(void)
{
    printf("qjs " AMIGA_PORT_VERSION " (" AMIGA_PORT_DATE "), QuickJS-ng %s\n",
           QJS_ENGINE_VERSION_STATIC);

    if (QJSBase && QJSBase->lib_IdString) {
        const char *id = (const char *)QJSBase->lib_IdString;
        int length = 0;

        /* the string ends with CR LF, which is left off */
        while (id[length] && id[length] != '\r' && id[length] != '\n')
            length++;

        printf("%.*s\n", length, id);
    } else {
        printf("quickjs.library is not open\n");
    }

    /* The bytecode files beside the library (LIBS:quickjs/#?.qjsb),
     * each with its own version string, so that a file left over from
     * another release shows. Only -v opens them all. */
    qjs_show_qjsb_versions(QJSBase ? QJSBase->lib_Version : 0);

    exit(0);
}
#endif

void help(void)
{
#ifdef __VBCC__
    printf("QuickJS-ng version %s (Amiga port " AMIGA_PORT_VERSION
           " " AMIGA_PORT_DATE_US ")\n"
           "Written and ported by Brielle Harrison,\n"
           "co-authored by Anthropic Opus 4.6 in Claude Code\n"
           "\n"
           "usage: " PROG_NAME " [options] [file [args]]\n"
#else
    printf("QuickJS-ng version %s\n"
           "usage: " PROG_NAME " [options] [file [args]]\n"
#endif
           "-h  --help         list options\n"
#ifdef __VBCC__
           "-v  --version      show the versions of qjs and the loaded library\n"
#endif
           "-e  --eval EXPR    evaluate EXPR\n"
           "-i  --interactive  go to interactive mode\n"
           "-C  --script       load as JS classic script (default=autodetect)\n"
           "-m  --module       load as ES module (default=autodetect)\n"
           "-I  --include file include an additional file\n"
           "    --std          make 'std', 'os' and 'bjson' available to script\n"
           "-T  --trace        trace memory allocation\n"
           "-d  --dump         dump the memory usage stats\n"
           "-D  --dump-flags   flags for dumping debug data (see DUMP_* defines)\n"
           "-c  --compile FILE compile the given JS file as a standalone executable\n"
           "-o  --out FILE     output file for standalone executables\n"
           "    --exe          select the executable to use as the base, defaults to the current one\n"
           "    --memory-limit n       limit the memory usage to 'n' Kbytes\n"
#ifdef __VBCC__
           "    --stack-size n         let scripts use at most 'n' Kbytes of stack in all\n"
           "                           (default 1024; the stack grows in blocks as needed)\n"
           "    --stack-floor n        run scripts on a first stack block of at least\n"
           "                           'n' Kbytes (default 64)\n"
           "    --stack-chunk n        grow the stack by blocks of 'n' Kbytes (default 128;\n"
           "                           0 = never grow, use the Shell's stack only)\n"
#else
           "    --stack-size n         limit the stack size to 'n' Kbytes\n"
#endif
           "-q  --quit         just instantiate the interpreter and quit\n"
           "    --color        enable colored REPL output (AmigaOS default: off)\n"
#ifdef __VBCC__
           "-nox --no-extensions  disable Amiga-port extensions (default: on)\n"
           "                      (URL, TextEncoder/Decoder, path, process,\n"
           "                      console.*, AbortController, structuredClone, ...)\n"
#endif
#ifdef __VBCC__
           , QJS_ENGINE_VERSION_STATIC);
#else
           , JS_GetVersion());
#endif
    exit(1);
}

int main(int argc, char **argv)
{
    JSRuntime *rt;
    JSContext *ctx;
    JSValue ret = JS_UNDEFINED;
    struct trace_malloc_data trace_data = { NULL };
    int r = 0;
    int optind = 1;
    char exebuf[JS__PATH_MAX];
    size_t exebuf_size = sizeof(exebuf);
    char *compile_file = NULL;
    char *exe = NULL;
    char *expr = NULL;
    char *dump_flags_str = NULL;
    char *out = NULL;
    int standalone = 0;
    int interactive = 0;
    int dump_memory = 0;
    int dump_flags = 0;
    int trace_memory = 0;
    int empty_run = 0;
    int module = -1;
    int load_std = 0;
    char *include_list[32];
    int i, include_count = 0;
    JSValue ns, func, call_args[3]; /* C89: hoisted from later if-blocks */
    int64_t memory_limit = -1;
    int64_t stack_size = -1;
#ifdef __VBCC__
    int64_t stack_floor = -1;   /* --stack-floor, bytes; -1 = not given */
    int64_t stack_chunk = -1;   /* --stack-chunk */
#endif

#if defined(__VBCC__) && defined(QJS_NO_STACK_CHECK)
    /* Host-test hook, never in a release build. vamos leaves
     * tc_SPLower/tc_SPUpper at 0 even after the start-up code has
     * swapped to its own stack of __stack bytes, so the library could
     * not find the stack and its limit could not be tested on the Mac.
     * Publish bounds here: the top is just above this frame, and the
     * bottom is put 8 KB higher than it can really be, so the claim is
     * never larger than the truth. */
    {
        extern unsigned long __stack;
        void *sysbase = *(void **)4;
        void *(*findtask)(__reg("a6") void *, __reg("a1") void *) =
            (void *)((char *)sysbase - 294);
        char *task = (char *)findtask(sysbase, (void *)0);
        unsigned long *sp_lower = (unsigned long *)(task + 58);
        unsigned long *sp_upper = (unsigned long *)(task + 62);

        if (*sp_lower == 0 && *sp_upper == 0 && __stack > 16384) {
            *sp_upper = ((unsigned long)&task + 512) & ~3UL;
            *sp_lower = *sp_upper - __stack + 8192;
        }
    }
#endif

#if defined(__VBCC__) && !defined(QJS_NO_STACK_CHECK)
    /* (QJS_NO_STACK_CHECK is a host-test hook: vamos reports a zero
     * tc_SPLower/tc_SPUpper, so the check can never pass there.) */
    /* AmigaOS task stack check. The QuickJS bytecode interpreter uses
     * alloca() for argument buffers and has deep call chains. Shell
     * default stack (4KB) is far too small — 64KB minimum required.
     * Check early, before loading the ~1MB library from disk. */
    {
        /* Raw exec access — FindTask(NULL) via SysBase@4 LVO -294.
         * Task.tc_SPLower offset=58, tc_SPUpper offset=62. */
        void *sysbase = *(void **)4;
        void *(*findtask)(__reg("a6") void *, __reg("a1") void *) =
            (void *)((char *)sysbase - 294);
        char *task = (char *)findtask(sysbase, (void *)0);
        unsigned long sp_lower = *(unsigned long *)(task + 58);
        unsigned long sp_upper = *(unsigned long *)(task + 62);
        unsigned long stk = sp_upper - sp_lower;
        if (stk < 65536) {
            char have[16], need[16];
            /* Local comma-formatter — thousands separator for readability.
             * Keeps the pre-library path free of any stdio fanciness. */
            {
                unsigned long n; int i, len, j; char tmp[16];
                unsigned long vals[2] = { stk, 65536UL };
                char *outs[2] = { have, need };
                int k;
                for (k = 0; k < 2; k++) {
                    n = vals[k]; len = 0;
                    if (n == 0) tmp[len++] = '0';
                    while (n) { tmp[len++] = '0' + (int)(n % 10); n /= 10; }
                    j = 0;
                    for (i = 0; i < len; i++) {
                        if (i > 0 && (len - i) % 3 == 0) outs[k][j++] = ',';
                        outs[k][j++] = tmp[len - 1 - i];
                    }
                    outs[k][j] = 0;
                }
            }
            fprintf(stderr,
"\n"
"QuickJS needs at least %s bytes of stack to run safely. Your environment\n"
"only provides %s. Run the following command before starting qjs:\n"
"\n"
"    Stack 65536\n"
"\n"
"Or you can add it to your Startup-Sequence, or Shell-Startup, both located\n"
"in S:\n"
"\n",
                need, have);
            return 3;
        }
    }
#endif

#if defined(__SASC) || defined(__VBCC__)
    /* Load S:QJS-Config.txt — injects default flags before CLI args */
    amiga_load_config(&argc, &argv);
#endif


#ifdef __VBCC__
    /* Pre-scan for --help / -h before opening quickjs.library. On floppy,
     * loading the library costs a ~1MB disk read and several seconds — we
     * shouldn't pay that just to print help text. help() uses only
     * compile-time strings so it doesn't need the library. */
    {
        int ai;
        for (ai = 1; ai < argc; ai++) {
            const char *a = argv[ai];
            if (!strcmp(a, "-h") || !strcmp(a, "--help")) {
                help();
                /* help() calls exit(1); unreachable */
            }
            /* Stop scanning at first non-option (script path) or '--'. */
            if (a[0] != '-' || (a[0] == '-' && a[1] == '-' && a[2] == 0))
                break;
        }
    }
#endif

#ifdef QJS_USE_LIBRARY
    /* Open quickjs.library — bridge provides all JS_* symbols via LVO */
    {
        extern int quickjs_bridge_init(void);
        if (quickjs_bridge_init() < 0) {
            fprintf(stderr, "qjs: cannot open quickjs.library\n");
            exit(2);
        }
    }
#endif


    /* save for later */
    qjs__argc = argc;
    qjs__argv = argv;

    /* check if this is a standalone executable */

    if (!js_exepath(exebuf, &exebuf_size) && is_standalone(exebuf)) {
        standalone = 1;
        goto start;
    }

    dump_flags_str = getenv("QJS_DUMP_FLAGS");
    dump_flags = dump_flags_str ? strtol(dump_flags_str, NULL, 16) : 0;

    /* cannot use getopt because we want to pass the command line to
       the script */
    while (optind < argc && *argv[optind] == '-') {
        char *arg = argv[optind] + 1;
        const char *longopt = "";
        char *optarg = NULL;
        /* a single - is not an option, it also stops argument scanning */
        if (!*arg)
            break;
        optind++;
#ifdef __VBCC__
        /* -nox: the documented short form of --no-extensions. It is
         * three letters, so it cannot go through the single-letter
         * scan below (which used to read it as -n -o -x and print the
         * help). */
        if (!strcmp(arg, "nox")) {
            longopt = "no-extensions";
            arg += strlen(arg);
        } else
#endif
        if (*arg == '-') {
            longopt = arg + 1;
            optarg = strchr(longopt, '=');
            if (optarg)
                *optarg++ = '\0';
            arg += strlen(arg);
            /* -- stops argument scanning */
            if (!*longopt)
                break;
        }
        for (; *arg || *longopt; longopt = "") {
            char opt = *arg;
            if (opt) {
                arg++;
                if (!optarg && *arg)
                    optarg = arg;
            }
            if (opt == 'h' || opt == '?' || !strcmp(longopt, "help")) {
                help();
                continue;
            }
#ifdef __VBCC__
            if (opt == 'v' || !strcmp(longopt, "version")) {
                version();
                continue;
            }
#endif
            if (opt == 'e' || !strcmp(longopt, "eval")) {
                if (!optarg) {
                    if (optind >= argc) {
                        fprintf(stderr, "qjs: missing expression for -e\n");
                        exit(1);
                    }
                    optarg = argv[optind++];
                }
                expr = optarg;
                break;
            }
            if (opt == 'I' || !strcmp(longopt, "include")) {
                if (optind >= argc) {
                    fprintf(stderr, "expecting filename");
                    exit(1);
                }
                if (include_count >= countof(include_list)) {
                    fprintf(stderr, "too many included files");
                    exit(1);
                }
                include_list[include_count++] = argv[optind++];
                continue;
            }
            if (opt == 'i' || !strcmp(longopt, "interactive")) {
                interactive++;
                continue;
            }
            if (opt == 'm' || !strcmp(longopt, "module")) {
                module = 1;
                continue;
            }
            if (opt == 'C' || !strcmp(longopt, "script")) {
                module = 0;
                continue;
            }
            if (opt == 'd' || !strcmp(longopt, "dump")) {
                dump_memory++;
                continue;
            }
            if (opt == 'D' || !strcmp(longopt, "dump-flags")) {
                dump_flags = optarg ? strtol(optarg, NULL, 16) : 0;
                break;
            }
            if (opt == 'T' || !strcmp(longopt, "trace")) {
                trace_memory++;
                continue;
            }
            if (!strcmp(longopt, "std")) {
                load_std = 1;
                continue;
            }
#if defined(__SASC) || defined(__VBCC__)
            if (!strcmp(longopt, "color")) {
                /* Override NO_COLOR default — enable REPL colors.
                 * The library and CLI have separate amiga_force_color
                 * globals (one in each binary). The library reads its
                 * own copy when std.getenv("NO_COLOR") is called. We
                 * communicate cross-binary via dos.library SetVar. */
                amiga_force_color = 1;
                /* SetVar() from <proto/dos.h> uses inline asm — safe */
                SetVar((CONST_STRPTR)"NO_COLOR",
                       (CONST_STRPTR)"0", 1, 0);
                continue;
            }
#endif
#if defined(__VBCC__)
            /* -x / --extended kept as no-op alias (extended mode is now
             * the default).  Users stuck with old scripts or docs that
             * pass -x continue to work. */
            if (opt == 'x' || !strcmp(longopt, "extended")) {
                extended_mode = 1;
                continue;
            }
            /* --no-extensions / -nox disables the default-on extensions. */
            if (!strcmp(longopt, "no-extensions")) {
                extended_mode = 0;
                continue;
            }
#endif
            if (opt == 'q' || !strcmp(longopt, "quit")) {
                empty_run++;
                continue;
            }
            if (!strcmp(longopt, "memory-limit")) {
                if (!optarg) {
                    if (optind >= argc) {
                        fprintf(stderr, "expecting memory limit");
                        exit(1);
                    }
                    optarg = argv[optind++];
                }
                memory_limit = parse_limit(optarg);
                break;
            }
            if (!strcmp(longopt, "stack-size")) {
                if (!optarg) {
                    if (optind >= argc) {
                        fprintf(stderr, "expecting stack size");
                        exit(1);
                    }
                    optarg = argv[optind++];
                }
                stack_size = parse_limit(optarg);
                break;
            }
#ifdef __VBCC__
            if (!strcmp(longopt, "stack-floor")) {
                if (!optarg) {
                    if (optind >= argc) {
                        fprintf(stderr, "expecting stack floor size");
                        exit(1);
                    }
                    optarg = argv[optind++];
                }
                stack_floor = parse_limit(optarg);
                break;
            }
            if (!strcmp(longopt, "stack-chunk")) {
                if (!optarg) {
                    if (optind >= argc) {
                        fprintf(stderr, "expecting stack chunk size");
                        exit(1);
                    }
                    optarg = argv[optind++];
                }
                stack_chunk = parse_limit(optarg);
                break;
            }
#endif
            if (opt == 'c' || !strcmp(longopt, "compile")) {
                if (!optarg) {
                    if (optind >= argc) {
                        fprintf(stderr, "qjs: missing file for -c\n");
                        exit(1);
                    }
                    optarg = argv[optind++];
                }
                compile_file = optarg;
                break;
            }
            if (opt == 'o' || !strcmp(longopt, "out")) {
                if (!optarg) {
                    if (optind >= argc) {
                        fprintf(stderr, "qjs: missing file for -o\n");
                        exit(1);
                    }
                    optarg = argv[optind++];
                }
                out = optarg;
                break;
            }
            if (!strcmp(longopt, "exe")) {
                if (!optarg) {
                    if (optind >= argc) {
                        fprintf(stderr, "qjs: missing file for --exe\n");
                        exit(1);
                    }
                    optarg = argv[optind++];
                }
                exe = optarg;
                break;
            }
            if (opt) {
                fprintf(stderr, "qjs: unknown option '-%c'\n", opt);
            } else {
                fprintf(stderr, "qjs: unknown option '--%s'\n", longopt);
            }
            help();
        }
    }

    if (compile_file && !out)
        help();

start:

    if (trace_memory) {
        js_trace_malloc_init(&trace_data);
        rt = JS_NewRuntime2(&trace_mf, &trace_data);
    } else {
#ifdef QJS_USE_MIMALLOC
        rt = JS_NewRuntime2(&mi_mf, NULL);
#else
        rt = JS_NewRuntime();
#endif
    }
    if (!rt) {
        fprintf(stderr, "qjs: cannot allocate JS runtime\n");
        exit(2);
    }
    if (memory_limit >= 0)
        JS_SetMemoryLimit(rt, (size_t)memory_limit);
#if defined(__VBCC__) && defined(QJS_USE_LIBRARY)
    /* The three sizes of the growable stack (docs/STACK.md). What was
     * not given stays at the library's default. --stack-size is the
     * cap on the whole chain; it used to be limited by the Shell's
     * Stack setting, and is not any more. */
    if (stack_size >= 0 || stack_floor >= 0 || stack_chunk >= 0)
        bridge_SetStackSizes(rt,
            stack_floor >= 0 ? (unsigned long)stack_floor : QJS_STACK_KEEP,
            stack_chunk >= 0 ? (unsigned long)stack_chunk : QJS_STACK_KEEP,
            stack_size >= 0 ? (unsigned long)stack_size : QJS_STACK_KEEP);
#else
    if (stack_size >= 0)
        JS_SetMaxStackSize(rt, (size_t)stack_size);
#endif
    if (dump_flags != 0)
        JS_SetDumpFlags(rt, dump_flags);
#ifdef __VBCC__
    /* Shell Ctrl-C aborts the running script — see amiga_ctrl_c_interrupt. */
    JS_SetInterruptHandler(rt, amiga_ctrl_c_interrupt, NULL);
#endif
#ifndef QJS_USE_LIBRARY
    js_std_set_worker_new_context_func(JS_NewCustomContext);
#endif
    js_std_init_handlers(rt);
    ctx = JS_NewCustomContext(rt);
    if (!ctx) {
        fprintf(stderr, "qjs: cannot allocate JS context\n");
        exit(2);
    }
    /* loader for ES6 modules */
#ifdef QJS_USE_LIBRARY
    bridge_SetModuleLoader(rt);
#else
    JS_SetModuleLoaderFunc2(rt, NULL, js_module_loader, js_module_check_attributes, NULL);
#endif

    /* exit on unhandled promise rejections */
#ifndef QJS_USE_LIBRARY
    JS_SetHostPromiseRejectionTracker(rt, js_std_promise_rejection_tracker, NULL);
#endif
    if (!empty_run) {
        js_std_add_helpers(ctx, argc - optind, argv + optind);

        /* make 'std' and 'os' visible to non module code */
        if (load_std) {
            const char *str =
                "import * as bjson from 'qjs:bjson';\n"
                "import * as std from 'qjs:std';\n"
                "import * as os from 'qjs:os';\n"
                "globalThis.bjson = bjson;\n"
                "globalThis.std = std;\n"
                "globalThis.os = os;\n";
            eval_buf(ctx, str, strlen(str), "<input>", JS_EVAL_TYPE_MODULE);
        }

#ifdef __VBCC__
        /* -x/--extended: install Node/web-style APIs via precompiled
         * bytecode.  The bytecode imports qjs:std and qjs:os, so we
         * must run it AFTER js_std_add_helpers and the std/os init. */
        if (extended_mode) {
            bridge_InstallExtended(ctx);
        }
#endif

        for(i = 0; i < include_count; i++) {
            if (eval_file(ctx, include_list[i], 0))
                goto fail;
        }

#if defined(__SASC) || defined(__VBCC__)
        /* Load S:QJS-Startup.js if it exists — runs before user code.
         * Uses Lock()/UnLock() to check existence without error messages. */
        {
            BPTR lock = Lock("S:QJS-Startup.js", ACCESS_READ);
            if (lock) {
                UnLock(lock);
                eval_file(ctx, "S:QJS-Startup.js", -1);
                /* errors are non-fatal — startup script is optional */
            }
        }
#endif

        if (standalone) {
            ns = load_standalone_module(ctx);
            if (JS_IsException(ns))
                goto fail;
            func = JS_GetPropertyStr(ctx, ns, "runStandalone");
            JS_FreeValue(ctx, ns);
            if (JS_IsException(func))
                goto fail;
            ret = JS_Call(ctx, func, JS_UNDEFINED, 0, NULL);
            JS_FreeValue(ctx, func);
        } else if (compile_file) {
            ns = load_standalone_module(ctx);
            if (JS_IsException(ns))
                goto fail;
            func = JS_GetPropertyStr(ctx, ns, "compileStandalone");
            JS_FreeValue(ctx, ns);
            if (JS_IsException(func))
                goto fail;
            call_args[0] = JS_NewString(ctx, compile_file);
            call_args[1] = JS_NewString(ctx, out);
            call_args[2] = exe != NULL ? JS_NewString(ctx, exe) : JS_UNDEFINED;
            ret = JS_Call(ctx, func, JS_UNDEFINED, 3, (JSValueConst *)call_args);
            JS_FreeValue(ctx, func);
            JS_FreeValue(ctx, call_args[0]);
            JS_FreeValue(ctx, call_args[1]);
            JS_FreeValue(ctx, call_args[2]);
        } else if (expr) {
            int flags = (module > 0) ? JS_EVAL_TYPE_MODULE : JS_EVAL_TYPE_GLOBAL;
            /* Clear any pending exception from context setup */
            if (JS_HasException(ctx)) {
                JSValue exc = JS_GetException(ctx);
                JS_FreeValue(ctx, exc);
            }
            if (eval_buf(ctx, expr, strlen(expr), "<cmdline>", flags)) {
                goto fail;
            }
            fflush(stdout);
        } else if (optind >= argc) {
            /* interactive mode */
            interactive = 1;
        } else {
            const char *filename;
            filename = argv[optind];
            if (eval_file(ctx, filename, module))
                goto fail;
        }
        if (interactive) {
            JS_SetHostPromiseRejectionTracker(rt, NULL, NULL);
            js_std_eval_binary(ctx, qjsc_repl, qjsc_repl_size, 0);
        }
        if (standalone || compile_file) {
            if (JS_IsException(ret)) {
                r = 1;
            } else {
                JS_FreeValue(ctx, ret);
                r = js_std_loop(ctx);
            }
        } else {
            r = js_std_loop(ctx);
        }
        if (r) {
            js_std_dump_error(ctx);
            goto fail;
        }
    }

    if (dump_memory) {
        JSMemoryUsage stats;
        JS_ComputeMemoryUsage(rt, &stats);
        JS_DumpMemoryUsage(stdout, &stats, rt);
    }
#ifdef __SASC
    /* Clean up AmiSSL before freeing JS runtime — SSL resources
     * must be released while the runtime is still valid */
    amiga_ssl_cleanup();
#endif
    js_std_free_handlers(rt);
    JS_FreeContext(ctx);
    JS_FreeRuntime(rt);

#if !defined(__VBCC__)
    /* Microbench path disabled in VBCC CLI build to keep the CLI
     * FPU-free; doubles here would force a hardware-FPU dependency
     * even on the 020soft path. */
    if (empty_run && dump_memory) {
        clock_t t[5];
        double best[5] = {0};
        int i, j;
        for (i = 0; i < 100; i++) {
            t[0] = clock();
            rt = JS_NewRuntime();
            t[1] = clock();
            ctx = JS_NewContext(rt);
            t[2] = clock();
            JS_FreeContext(ctx);
            t[3] = clock();
            JS_FreeRuntime(rt);
            t[4] = clock();
            for (j = 4; j > 0; j--) {
                double ms = 1000.0 * (t[j] - t[j - 1]) / CLOCKS_PER_SEC;
                if (i == 0 || best[j] > ms)
                    best[j] = ms;
            }
        }
        printf("\nInstantiation times (ms): %.3f = %.3f+%.3f+%.3f+%.3f\n",
               best[1] + best[2] + best[3] + best[4],
               best[1], best[2], best[3], best[4]);
    }
#endif
#ifdef QJS_USE_LIBRARY
    { extern void quickjs_bridge_cleanup(void); quickjs_bridge_cleanup(); }
#endif
    return 0;
 fail:
    js_std_free_handlers(rt);
    JS_FreeContext(ctx);
    JS_FreeRuntime(rt);
#ifdef QJS_USE_LIBRARY
    { extern void quickjs_bridge_cleanup(void); quickjs_bridge_cleanup(); }
#endif
    return 1;
}
