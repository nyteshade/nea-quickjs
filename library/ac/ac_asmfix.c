/*
 * ac_asmfix.c - adapt VBCC qjsfuncs_asm_all.s to the AC/SAS struct-return ABI
 *
 * VBCC returns a 16-byte JSValue in d0/d1/a0/a1.  The wrappers then
 * movem those registers through *result.  AC follows SAS/C: the caller
 * pushes the address of the result space after the arguments, and the
 * callee copies the 16 bytes there.
 *
 * For every wrapper that ends a C call with
 *     jsr  _JS_...
 *     lea  N(sp),sp
 *     movem.l d0/d1/a0/a1,(a4)
 * this filter inserts `move.l a4,-(sp)` before the jsr, adds 4 to N,
 * and drops the movem.  Other return conventions (int64 in d0/d1) stay.
 *
 * ANSI C89.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXLINE 512
#define MAXFILE 8000

static char *lines[MAXFILE];
static int nline;

static int
is_jsvalue_store(const char *s)
{
    while (*s == ' ' || *s == '\t')
        s++;
    return strncmp(s, "movem.l", 7) == 0
        && strstr(s, "d0/d1/a0/a1") != NULL
        && strstr(s, "(a4)") != NULL;
}

static int
is_jsr(const char *s)
{
    while (*s == ' ' || *s == '\t')
        s++;
    return strncmp(s, "jsr", 3) == 0;
}

static int
lea_adjust(char *s)
{
    char *p;
    int n, extra;
    char buf[MAXLINE];
    char *num, *rest;

    p = s;
    while (*p == ' ' || *p == '\t')
        p++;
    if (strncmp(p, "lea", 3) != 0)
        return 0;
    num = strchr(p, ' ');
    if (num == NULL)
        num = strchr(p, '\t');
    if (num == NULL)
        return 0;
    while (*num == ' ' || *num == '\t')
        num++;
    n = atoi(num);
    extra = n + 4;
    rest = strchr(num, '(');
    if (rest == NULL)
        return 0;
    /* keep the original indent */
    {
        int ind = (int)(p - s);
        memcpy(buf, s, (size_t)ind);
        sprintf(buf + ind, "lea\t%d%s", extra, rest);
        strcpy(s, buf);
    }
    return 1;
}

int
main(int argc, char **argv)
{
    FILE *in, *out;
    char buf[MAXLINE];
    int i, j, k;
    int *need;

    if (argc < 3) {
        fprintf(stderr, "usage: ac_asmfix infile outfile\n");
        return 1;
    }
    in = fopen(argv[1], "r");
    if (in == NULL) {
        fprintf(stderr, "ac_asmfix: cannot read %s\n", argv[1]);
        return 1;
    }
    nline = 0;
    while (fgets(buf, sizeof(buf), in) != NULL) {
        if (nline >= MAXFILE) {
            fprintf(stderr, "ac_asmfix: too many lines\n");
            return 1;
        }
        lines[nline] = (char *)malloc(strlen(buf) + 1);
        if (lines[nline] == NULL)
            return 1;
        strcpy(lines[nline], buf);
        nline++;
    }
    fclose(in);

    need = (int *)calloc((size_t)nline, sizeof(int));
    if (need == NULL)
        return 1;

    /* Mark the jsr that belongs to each JSValue store. */
    for (i = 0; i < nline; i++) {
        if (!is_jsvalue_store(lines[i]))
            continue;
        j = i - 1;
        while (j >= 0 && !is_jsr(lines[j]))
            j--;
        if (j >= 0)
            need[j] = 1;
        /* drop the store */
        lines[i][0] = '\0';
    }

    out = fopen(argv[2], "w");
    if (out == NULL) {
        fprintf(stderr, "ac_asmfix: cannot write %s\n", argv[2]);
        return 1;
    }
    fprintf(out, "* AC ABI: JSValue returned through a hidden pointer in a4\n");
    for (i = 0; i < nline; i++) {
        if (need[i]) {
            /* SAS/C: hidden result pointer is pushed after the arguments. */
            fprintf(out, "\tmove.l\ta4,-(sp)\t\t; AC hidden JSValue result\n");
            fputs(lines[i], out);
            /* bump the following lea N(sp),sp */
            k = i + 1;
            while (k < nline && lines[k][0] == '\0')
                k++;
            if (k < nline)
                lea_adjust(lines[k]);
            continue;
        }
        if (lines[i][0] != '\0')
            fputs(lines[i], out);
    }
    fclose(out);
    for (i = 0; i < nline; i++)
        free(lines[i]);
    free(need);
    return 0;
}
