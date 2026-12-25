/*
 * ac_rewrite.c - translate VBCC Amiga C so AC can compile it
 *
 * VBCC library glue uses two forms AC does not parse:
 *   __reg("a6")
 *   type name(...) = "\tjsr\t-N(a6)";
 *   type name(...) = "\tfmove.d\tfp0,...";
 *
 * This filter:
 *   1. Rewrites __reg("d0") to register __d0.  __reg("fp0") is dropped
 *      because AC passes doubles on the stack (D0/D1 on return).
 *   2. Turns every `= "..."` inline-asm function into a prototype.
 *      A jsr stub also emits an A68k trampoline that takes stack
 *      arguments, loads the LVO registers, and jsr -N(a6).  Other
 *      inline asm (the 040/060 ieee stubs) is implemented in ieee_ac.s.
 *      `static` is dropped: the body lives in another object, and AC
 *      would otherwise call a prototyped static function as @name.
 *   3. Adds __asm to remaining functions whose parameter list still
 *      contains register __dN/__aN, so AC uses the Amiga LVO convention.
 *
 * ANSI C89.  Declarations sit at the start of each block.
 *
 *   ac_rewrite infile outfile [stubs.s]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAXSRC   (8L * 1024L * 1024L)
#define MAXSTUB  256
#define MAXNAME  80
#define MAXPARAM 16

struct Stub {
    char name[MAXNAME];
    int  offset;
    char regs[MAXPARAM][4];
    int  nreg;
};

static void
die(const char *msg)
{
    fprintf(stderr, "ac_rewrite: %s\n", msg);
    exit(1);
}

static int
is_ident_start(int c)
{
    return isalpha(c) || c == '_';
}

static int
is_ident(int c)
{
    return isalnum(c) || c == '_';
}

static char *
read_file(const char *path)
{
    FILE *f;
    long n;
    char *buf;
    size_t got;

    f = fopen(path, "rb");
    if (f == NULL) {
        fprintf(stderr, "ac_rewrite: cannot read %s\n", path);
        exit(1);
    }
    if (fseek(f, 0, SEEK_END) != 0) {
        fclose(f);
        die("seek");
    }
    n = ftell(f);
    if (n < 0 || n > MAXSRC) {
        fclose(f);
        die("file too large");
    }
    rewind(f);
    buf = (char *)malloc((size_t)n + 1);
    if (buf == NULL) {
        fclose(f);
        die("out of memory");
    }
    got = fread(buf, 1, (size_t)n, f);
    fclose(f);
    if (got != (size_t)n)
        die("short read");
    buf[n] = '\0';
    return buf;
}

/* Replace __reg("r") .  fp0 is removed entirely. */
static char *
rewrite_reg(const char *in)
{
    long n, i, o;
    char *out;
    const char *p;
    char r0, r1;

    n = (long)strlen(in);
    out = (char *)malloc((size_t)n * 2 + 8);
    if (out == NULL)
        die("out of memory");
    i = 0;
    o = 0;
    while (in[i] != '\0') {
        if (in[i] == '_' && strncmp(in + i, "__reg", 5) == 0
            && !is_ident((unsigned char)in[i + 5])) {
            p = in + i + 5;
            while (*p == ' ' || *p == '\t')
                p++;
            if (*p == '(') {
                p++;
                while (*p == ' ' || *p == '\t')
                    p++;
                if (*p == '"') {
                    p++;
                    r0 = *p++;
                    r1 = *p++;
                    /* fp0 is three characters; d0/a6 are two. */
                    if (r0 == 'f' && r1 == 'p' && isdigit((unsigned char)*p))
                        p++;
                    if (*p == '"')
                        p++;
                    while (*p == ' ' || *p == '\t')
                        p++;
                    if (*p == ')')
                        p++;
                    if (r0 == 'f' && r1 == 'p') {
                        /* AC has no __fp0; doubles use the stack / D0:D1. */
                        i = (long)(p - in);
                        continue;
                    }
                    memcpy(out + o, "register __", 11);
                    o += 11;
                    out[o++] = r0;
                    out[o++] = r1;
                    i = (long)(p - in);
                    continue;
                }
            }
        }
        out[o++] = in[i++];
    }
    out[o] = '\0';
    return out;
}

static int
parse_offset(const char *s, int *off)
{
    int sign, v;

    sign = 1;
    if (*s == '-') {
        sign = -1;
        s++;
    }
    if (!isdigit((unsigned char)*s))
        return 0;
    v = 0;
    while (isdigit((unsigned char)*s)) {
        v = v * 10 + (*s - '0');
        s++;
    }
    if (s[0] != '(' || (s[1] != 'a' && s[1] != 'A')
        || s[2] != '6' || s[3] != ')')
        return 0;
    *off = sign * v;
    return 1;
}

/* Collect register __dN / register __aN from a parameter list. */
static int
collect_regs(const char *s, const char *end, char regs[MAXPARAM][4])
{
    int nreg;

    nreg = 0;
    while (s < end && nreg < MAXPARAM) {
        if (s[0] == 'r' && strncmp(s, "register __", 11) == 0
            && (s[11] == 'd' || s[11] == 'a')
            && isdigit((unsigned char)s[12])
            && (s + 13 == end || !is_ident((unsigned char)s[13]))) {
            regs[nreg][0] = s[11];
            regs[nreg][1] = s[12];
            regs[nreg][2] = '\0';
            nreg++;
            s += 13;
        } else
            s++;
    }
    return nreg;
}

/* Remove "register __rN" tokens from [start, end) into out. */
static void
strip_regs(const char *start, const char *end, char *out, long *o)
{
    const char *s;

    s = start;
    while (s < end) {
        if (s[0] == 'r' && strncmp(s, "register __", 11) == 0
            && (s[11] == 'd' || s[11] == 'a' || s[11] == 'f')
            && s + 13 <= end) {
            s += 13;
            while (s < end && (*s == ' ' || *s == '\t'))
                s++;
            continue;
        }
        out[(*o)++] = *s++;
    }
}

static const char *
skip_string(const char *p)
{
    char q;

    q = *p++;
    while (*p != '\0' && *p != q) {
        if (*p == '\\' && p[1] != '\0')
            p += 2;
        else
            p++;
    }
    if (*p == q)
        p++;
    return p;
}

/*
 * Find `) = "...."` inline asm.  Emit a prototype.  If the body is a
 * jsr -N(a6) stub, record registers for the trampoline.  Register
 * keywords are stripped from the prototype so AC calls it on the stack.
 */
static char *
extract_inline(char *src, struct Stub *stubs, int *nstub)
{
    char *out;
    const char *p, *copied, *eq, *body, *endq, *r, *name_end, *name_start, *decl;
    const char *decl_start;
    const char *s, *lp;
    long n, o;
    int depth, off, is_jsr, nreg, k, len;
    char regs[MAXPARAM][4];

    n = (long)strlen(src);
    out = (char *)malloc((size_t)n + 8);
    if (out == NULL)
        die("out of memory");
    o = 0;
    p = src;
    copied = src;
    while (*p != '\0') {
        if (*p == '"' || *p == '\'') {
            p = skip_string(p);
            continue;
        }
        if (p[0] == '/' && p[1] == '*') {
            p += 2;
            while (*p != '\0' && !(p[0] == '*' && p[1] == '/'))
                p++;
            if (*p != '\0')
                p += 2;
            continue;
        }
        eq = NULL;
        if (*p == ')') {
            const char *q = p + 1;
            while (*q == ' ' || *q == '\t' || *q == '\n' || *q == '\r')
                q++;
            if (q[0] == '=') {
                q++;
                while (*q == ' ' || *q == '\t' || *q == '\n' || *q == '\r')
                    q++;
                if (*q == '"')
                    eq = q;
            }
        }
        if (eq == NULL) {
            p++;
            continue;
        }
        body = eq + 1;
        endq = body;
        while (*endq != '\0' && *endq != '"') {
            if (endq[0] == '\\' && endq[1] != '\0')
                endq += 2;
            else
                endq++;
        }
        depth = 1;
        r = p - 1;
        while (r > src && depth > 0) {
            if (*r == ')')
                depth++;
            else if (*r == '(')
                depth--;
            r--;
        }
        name_end = r + 1;
        while (name_end > src && isspace((unsigned char)name_end[-1]))
            name_end--;
        name_start = name_end;
        while (name_start > src && is_ident((unsigned char)name_start[-1]))
            name_start--;
        /* Start of this declaration: scan back from the name, skipping
         * comments (they may contain '{'), and stop after ';', '{', '}'
         * or a preprocessor line.  Macros have no ';'. */
        decl = name_start;
        while (decl > src) {
            const char *t;

            t = decl - 1;
            if (*t == '\n') {
                const char *line = t;
                while (line > src && line[-1] != '\n')
                    line--;
                while (line < t && (*line == ' ' || *line == '\t'))
                    line++;
                if (*line == '#')
                    break;
            }
            if (*t == '/' && t > src && t[-1] == '*') {
                t--;
                while (t > src && !(t[-1] == '/' && *t == '*'))
                    t--;
                if (t > src)
                    t--;
                decl = t;
                continue;
            }
            if (*t == ';' || *t == '{' || *t == '}')
                break;
            decl = t;
        }
        /* Skip comments and space so `static` is visible.  The
         * trampoline is a global _name; a static prototype would make
         * AC emit jsr @name, which nothing defines. */
        for (;;) {
            while (decl < name_start && isspace((unsigned char)*decl))
                decl++;
            if (decl + 1 < name_start && decl[0] == '/' && decl[1] == '*') {
                decl += 2;
                while (decl + 1 < name_start
                       && !(decl[0] == '*' && decl[1] == '/'))
                    decl++;
                if (decl + 1 < name_start)
                    decl += 2;
                continue;
            }
            if (decl + 1 < name_start && decl[0] == '/' && decl[1] == '/') {
                while (decl < name_start && *decl != '\n')
                    decl++;
                continue;
            }
            break;
        }
        decl_start = decl;
        if (decl + 6 <= name_start
            && strncmp(decl, "static", 6) == 0
            && !is_ident((unsigned char)decl[6])) {
            decl += 6;
            while (decl < name_start && isspace((unsigned char)*decl))
                decl++;
        }

        /* Text before this declaration, then a stack prototype.
         * `static` is omitted so the trampoline's global _name matches. */
        while (copied < decl_start)
            out[o++] = *copied++;
        copied = decl;
        strip_regs(decl, name_start, out, &o);
        s = name_start;
        while (s < name_end)
            out[o++] = *s++;
        lp = name_end;
        while (lp < p && *lp != '(')
            lp++;
        out[o++] = '(';
        strip_regs(lp + 1, p, out, &o);
        out[o++] = ')';
        out[o++] = ';';

        is_jsr = 0;
        off = 0;
        if (strstr(body, "jsr") != NULL) {
            const char *j = strstr(body, "jsr");
            j += 3;
            while (*j == ' ' || *j == '\t' || *j == '\\' || *j == 't'
                   || *j == 'n')
                j++;
            if (parse_offset(j, &off))
                is_jsr = 1;
        }
        if (is_jsr && *nstub < MAXSTUB && name_start < name_end) {
            len = (int)(name_end - name_start);
            if (len >= MAXNAME)
                len = MAXNAME - 1;
            memcpy(stubs[*nstub].name, name_start, (size_t)len);
            stubs[*nstub].name[len] = '\0';
            stubs[*nstub].offset = off;
            nreg = collect_regs(lp, p, regs);
            for (k = 0; k < nreg; k++) {
                stubs[*nstub].regs[k][0] = regs[k][0];
                stubs[*nstub].regs[k][1] = regs[k][1];
                stubs[*nstub].regs[k][2] = '\0';
            }
            stubs[*nstub].nreg = nreg;
            (*nstub)++;
        }

        p = endq;
        if (*p == '"')
            p++;
        /* Adjacent string literals are one asm body in C. */
        for (;;) {
            const char *q = p;
            while (*q == ' ' || *q == '\t' || *q == '\n' || *q == '\r')
                q++;
            if (*q != '"')
                break;
            p = skip_string(q);
        }
        while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r')
            p++;
        if (*p == ';')
            p++;
        copied = p;
    }
    while (*copied != '\0')
        out[o++] = *copied++;
    out[o] = '\0';
    return out;
}

/* Insert __asm before function names whose parameter list has register __. */
static char *
insert_asm(const char *in)
{
    long n, i, o, start, depth, j, b, k;
    char *out;
    int has_reg, is_func, already;

    n = (long)strlen(in);
    out = (char *)malloc((size_t)n * 2 + 8);
    if (out == NULL)
        die("out of memory");
    i = 0;
    o = 0;
    while (in[i] != '\0') {
        if (in[i] == '/' && in[i + 1] == '*') {
            out[o++] = in[i++];
            out[o++] = in[i++];
            while (in[i] != '\0' && !(in[i] == '*' && in[i + 1] == '/'))
                out[o++] = in[i++];
            continue;
        }
        if (in[i] == '/' && in[i + 1] == '/') {
            while (in[i] != '\0' && in[i] != '\n')
                out[o++] = in[i++];
            continue;
        }
        if (in[i] == '"' || in[i] == '\'') {
            char q = in[i];
            out[o++] = in[i++];
            while (in[i] != '\0' && in[i] != q) {
                if (in[i] == '\\' && in[i + 1] != '\0')
                    out[o++] = in[i++];
                out[o++] = in[i++];
            }
            if (in[i] != '\0')
                out[o++] = in[i++];
            continue;
        }
        if (is_ident_start((unsigned char)in[i])) {
            start = i;
            while (is_ident((unsigned char)in[i]))
                i++;
            j = i;
            while (in[j] == ' ' || in[j] == '\t' || in[j] == '\n'
                   || in[j] == '\r')
                j++;
            is_func = (in[j] == '(');
            has_reg = 0;
            if (is_func) {
                depth = 0;
                while (in[j] != '\0') {
                    if (in[j] == '(')
                        depth++;
                    else if (in[j] == ')') {
                        depth--;
                        if (depth == 0)
                            break;
                    } else if (depth == 1 && in[j] == 'r'
                               && strncmp(in + j, "register __", 11) == 0)
                        has_reg = 1;
                    j++;
                }
            }
            if (has_reg) {
                b = start;
                already = 0;
                while (b > 0 && isspace((unsigned char)in[b - 1]))
                    b--;
                if (b >= 5 && strncmp(in + b - 5, "__asm", 5) == 0)
                    already = 1;
                if ((i - start) == 6 && strncmp(in + start, "sizeof", 6) == 0)
                    has_reg = 0;
                if ((i - start) == 6 && strncmp(in + start, "return", 6) == 0)
                    has_reg = 0;
                if (!already && has_reg) {
                    memcpy(out + o, "__asm ", 6);
                    o += 6;
                }
            }
            for (k = start; k < i; k++)
                out[o++] = in[k];
            continue;
        }
        out[o++] = in[i++];
    }
    out[o] = '\0';
    return out;
}

static void
write_stubs(const char *path, struct Stub *stubs, int nstub)
{
    FILE *f;
    int i, r, a6i;

    f = fopen(path, "w");
    if (f == NULL) {
        fprintf(stderr, "ac_rewrite: cannot write %s\n", path);
        exit(1);
    }
    fprintf(f, "* LVO trampolines: AC stack args -> register jsr -N(a6)\n");
    fprintf(f, "\tMACHINE 68020\n");
    fprintf(f, "\tSECTION 1,CODE\n");
    for (i = 0; i < nstub; i++) {
        fprintf(f, "\tXDEF\t_%s\n", stubs[i].name);
        fprintf(f, "_%s:\n", stubs[i].name);
        fprintf(f, "\tmove.l\ta6,-(sp)\n");
        a6i = -1;
        for (r = 0; r < stubs[i].nreg; r++) {
            if (stubs[i].regs[r][0] == 'a' && stubs[i].regs[r][1] == '6')
                a6i = r;
        }
        if (a6i < 0)
            a6i = 0;
        /* After saving a6, argument k sits at 8+4*k(sp). */
        fprintf(f, "\tmove.l\t%d(sp),a6\n", 8 + a6i * 4);
        for (r = 0; r < stubs[i].nreg; r++) {
            if (stubs[i].regs[r][0] == 'a' && stubs[i].regs[r][1] == '6')
                continue;
            fprintf(f, "\tmove.l\t%d(sp),%c%c\n",
                    8 + r * 4,
                    stubs[i].regs[r][0],
                    stubs[i].regs[r][1]);
        }
        fprintf(f, "\tjsr\t%d(a6)\n", stubs[i].offset);
        fprintf(f, "\tmove.l\t(sp)+,a6\n");
        fprintf(f, "\trts\n");
    }
    fprintf(f, "\tEND\n");
    fclose(f);
}

int
main(int argc, char **argv)
{
    char *raw, *s1, *s2, *s3;
    FILE *out;
    struct Stub *stubs;
    int nstub;

    if (argc < 3) {
        fprintf(stderr, "usage: ac_rewrite infile outfile [stubs.s]\n");
        return 1;
    }
    stubs = (struct Stub *)calloc((size_t)MAXSTUB, sizeof(struct Stub));
    if (stubs == NULL)
        return 1;
    nstub = 0;
    raw = read_file(argv[1]);
    s1 = rewrite_reg(raw);
    free(raw);
    s2 = extract_inline(s1, stubs, &nstub);
    free(s1);
    s3 = insert_asm(s2);
    free(s2);
    out = fopen(argv[2], "wb");
    if (out == NULL) {
        fprintf(stderr, "ac_rewrite: cannot write %s\n", argv[2]);
        return 1;
    }
    fputs(s3, out);
    fclose(out);
    free(s3);
    if (argc >= 4)
        write_stubs(argv[3], stubs, nstub);
    free(stubs);
    return 0;
}
