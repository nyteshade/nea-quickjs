/*
 * unistd.h -- POSIX stub for SAS/C 6.58 / AmigaOS
 * Provides the minimum definitions needed by quickjs-libc.c.
 * Function declarations that SAS/C already provides are omitted.
 */
#ifndef _AMIGA_UNISTD_H
#define _AMIGA_UNISTD_H

#include <stddef.h>

/* Standard file descriptors */
#define STDIN_FILENO   0
#define STDOUT_FILENO  1
#define STDERR_FILENO  2

/* sysconf constants */
#define _SC_NPROCESSORS_ONLN  1
#define _SC_PAGE_SIZE         2
#define _SC_OPEN_MAX          3

/* access() mode flags */
#define F_OK  0
#define R_OK  4
#define W_OK  2
#define X_OK  1

/* lseek whence values (also in <stdio.h>) */
#ifndef SEEK_SET
#define SEEK_SET  0
#define SEEK_CUR  1
#define SEEK_END  2
#endif

typedef long    ssize_t;
typedef long    off_t;
typedef int     pid_t;
typedef unsigned int uid_t;
typedef unsigned int gid_t;

/*
 * SAS/C 6.58 provides many of these via its own POSIX emulation layer.
 * Only declare functions SAS/C definitely does not provide.
 */
int    access(const char *path, int mode);
int    dup(int fd);
int    dup2(int oldfd, int newfd);
int    pipe(int pipefd[2]);
int    isatty(int fd);
long   sysconf(int name);

#if defined(__AC__)
/* ac.lib has no POSIX descriptor layer; amiga_compat.c supplies these.
 * SAS/C declares the same names in its own unistd.h, which this stub
 * replaces only because -I include is first.  Keep the SAS/C path
 * unchanged: those prototypes stay omitted unless AC is compiling. */
int     open(const char *path, int flags, ...);
int     close(int fd);
int     read(int fd, void *buf, unsigned int count);
int     write(int fd, const void *buf, unsigned int count);
long    lseek(int fd, long offset, int whence);
int     unlink(const char *path);
int     rmdir(const char *path);
char   *getcwd(char *buf, unsigned int size);
int     chdir(const char *path);
/* POSIX three-argument setenv; amiga_compat.c implements these via
 * dos.library SetVar/DeleteVar.  AC's cclib prototypes use a two-argument
 * setenv and are not on this include path. */
int     setenv(const char *name, const char *value, int overwrite);
int     unsetenv(const char *name);
#endif

/* fork/exec -- not available on AmigaOS; all return -1/ENOSYS */
pid_t  fork(void);
int    execv(const char *path, char *const argv[]);
int    execve(const char *path, char *const argv[], char *const envp[]);
int    execvp(const char *file, char *const argv[]);

/* environ */
extern char **environ;

#endif /* _AMIGA_UNISTD_H */
