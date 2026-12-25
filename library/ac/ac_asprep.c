/*
 * ac_asprep.c - make a vasm Motorola source acceptable to A68k
 *
 * A68k requires an END directive.  The VBCC library assembly files
 * omit it.  This filter copies the source and appends END when the
 * file does not already contain one.  Optional argv[3] is a line
 * written first.  Further arguments are extra leading lines
 * (INCLUDE, EQU, MACHINE).
 *
 * ANSI C89.
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

static int
has_end(const char *line)
{
    const char *p;

    p = line;
    while (*p == ' ' || *p == '\t')
        p++;
    if ((p[0] == 'E' || p[0] == 'e')
        && (p[1] == 'N' || p[1] == 'n')
        && (p[2] == 'D' || p[2] == 'd')
        && (p[3] == '\0' || p[3] == '\n' || p[3] == '\r'
            || p[3] == ' ' || p[3] == '\t' || p[3] == ';'))
        return 1;
    return 0;
}

int
main(int argc, char **argv)
{
    FILE *in, *out;
    char buf[1024];
    int saw_end, i;

    if (argc < 3) {
        fprintf(stderr, "usage: ac_asprep infile outfile [first-line]\n");
        return 1;
    }
    in = fopen(argv[1], "r");
    if (in == NULL) {
        fprintf(stderr, "ac_asprep: cannot read %s\n", argv[1]);
        return 1;
    }
    out = fopen(argv[2], "w");
    if (out == NULL) {
        fclose(in);
        fprintf(stderr, "ac_asprep: cannot write %s\n", argv[2]);
        return 1;
    }
    /* Leading lines are written in column 0 so labels and EQU work. */
    for (i = 3; i < argc; i++)
        fprintf(out, "%s\n", argv[i]);
    saw_end = 0;
    while (fgets(buf, sizeof(buf), in) != NULL) {
        if (has_end(buf))
            saw_end = 1;
        fputs(buf, out);
    }
    if (!saw_end)
        fprintf(out, "\tEND\n");
    fclose(in);
    fclose(out);
    return 0;
}
