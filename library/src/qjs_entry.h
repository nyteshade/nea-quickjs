/* qjs_entry.h - quickjs.library functions on a big enough stack
 * (qjs_entry.c, qjs_entry.s). */
#ifndef QJS_ENTRY_H
#define QJS_ENTRY_H

#include <exec/libraries.h>

int qjs_entry_patch(struct Library *base);
void qjs_entry_cleanup(void);

#endif /* QJS_ENTRY_H */
