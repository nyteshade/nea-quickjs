/*
 * alloca.h - stack allocation for the Amiga QuickJS builds
 *
 * VBCC maps alloca to _vbcc_alloca (amiga_compat_vbcc.h).
 * AC has no alloca intrinsic; the library and CLI link alloca_ac.s.
 * SAS/C typically provides alloca from the runtime.
 */
#ifndef _QJS_ALLOCA_H
#define _QJS_ALLOCA_H

#if defined(__VBCC__)
void *_vbcc_alloca(unsigned long size);
#define alloca(size) _vbcc_alloca(size)
#else
void *alloca(unsigned long size);
#endif

#endif /* _QJS_ALLOCA_H */
