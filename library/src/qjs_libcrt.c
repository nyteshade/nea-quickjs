/*
 * qjs_libcrt.c - process-startup stand-ins for quickjs.library
 *
 * ac.lib is a program C library.  Its stdio unit stores a flush hook in
 * __ac_stdio_exit, which lives in exit.o.  exit.o calls __ac_final in
 * startup.o, and startup.o needs _main and __ac_unwind from c.o.  A
 * shared library has neither c.o nor main().
 *
 * These definitions satisfy the engine and ac.lib without pulling
 * exit.o or startup.o.  exit() runs atexit handlers and the stdio
 * flush hook, then returns: js_std_exit() in a library throws after
 * exit() so the host process stays alive.  malloc still comes from
 * ac.lib and uses SysBase, which LibInit opens before any LVO runs.
 */

#include <exec/types.h>

#define ATEXIT_MAX 32

static void (*atexit_fn[ATEXIT_MAX])(void);
static int atexit_n;

/* ac.lib stdio and malloc store their shutdown hooks here. */
void (*__ac_stdio_exit)(void);
void (*__ac_mem_exit)(void);

int
atexit(void (*fn)(void))
{
    if (fn == NULL || atexit_n >= ATEXIT_MAX) {
        return -1;
    }
    atexit_fn[atexit_n++] = fn;
    return 0;
}

void
exit(int rc)
{
    (void)rc;
    while (atexit_n > 0) {
        (*atexit_fn[--atexit_n])();
    }
    if (__ac_stdio_exit != NULL) {
        (*__ac_stdio_exit)();
    }
}

void
_Exit(int rc)
{
    (void)rc;
}

void
abort(void)
{
    exit(20);
}

/* Present so a stray reference cannot pull ac.lib startup.o. */
void
__ac_final(int rc)
{
    (void)rc;
}
