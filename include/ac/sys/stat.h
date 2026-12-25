/*
 * sys/stat.h -- POSIX file status for the AC build of the SAS/C tree.
 *
 * SAS/C ships this header.  AC's AC:Include/stat.h is the cclib form:
 * including it pulls <proto/cclib.h>, and because AC predefines __SASC
 * that header takes the SAS/C pragma path.  After <stdio.h> has already
 * defined getchar() as a macro, cclib's prototype int getchar(void)
 * no longer parses.  This stub is searched first (-I include/ac) so
 * the SAS/C sources see a POSIX struct stat and never open cclib.
 *
 * SAS/C itself does not use this file: its IDIR list is include/, not
 * include/ac/.
 */
#ifndef _AMIGA_AC_SYS_STAT_H
#define _AMIGA_AC_SYS_STAT_H

#include <sys/types.h>
#include <time.h>

/* AC's <sys/types.h> already provides mode_t and off_t under __MODE_T
 * and __OFF_T.  Do not typedef those names a second time. */
#if !defined(__MODE_T) && !defined(_MODE_T_DEFINED)
#define _MODE_T_DEFINED
typedef unsigned long mode_t;
#endif

#if !defined(_DEV_T_DEFINED)
#define _DEV_T_DEFINED
typedef unsigned long dev_t;
#endif

#if !defined(_INO_T_DEFINED)
#define _INO_T_DEFINED
typedef unsigned long ino_t;
#endif

#if !defined(_NLINK_T_DEFINED)
#define _NLINK_T_DEFINED
typedef unsigned long nlink_t;
#endif

#if !defined(__OFF_T) && !defined(_OFF_T_DEFINED)
#define _OFF_T_DEFINED
typedef long off_t;
#endif

struct stat {
    dev_t   st_dev;
    ino_t   st_ino;
    mode_t  st_mode;
    nlink_t st_nlink;
    unsigned int st_uid;
    unsigned int st_gid;
    dev_t   st_rdev;
    off_t   st_size;
    time_t  st_atime;
    time_t  st_mtime;
    time_t  st_ctime;
};

#define S_IFMT   0170000
#define S_IFIFO  0010000
#define S_IFCHR  0020000
#define S_IFDIR  0040000
#define S_IFBLK  0060000
#define S_IFREG  0100000
#define S_IFLNK  0120000
#define S_IFSOCK 0140000

#define S_ISUID  0004000
#define S_ISGID  0002000
#define S_ISVTX  0001000

#define S_IRWXU  0000700
#define S_IRUSR  0000400
#define S_IWUSR  0000200
#define S_IXUSR  0000100
#define S_IRWXG  0000070
#define S_IRGRP  0000040
#define S_IWGRP  0000020
#define S_IXGRP  0000010
#define S_IRWXO  0000007
#define S_IROTH  0000004
#define S_IWOTH  0000002
#define S_IXOTH  0000001

#define S_ISDIR(m)  (((m) & S_IFMT) == S_IFDIR)
#define S_ISCHR(m)  (((m) & S_IFMT) == S_IFCHR)
#define S_ISBLK(m)  (((m) & S_IFMT) == S_IFBLK)
#define S_ISREG(m)  (((m) & S_IFMT) == S_IFREG)
#define S_ISFIFO(m) (((m) & S_IFMT) == S_IFIFO)
#define S_ISLNK(m)  (((m) & S_IFMT) == S_IFLNK)

int stat(const char *path, struct stat *buf);
int lstat(const char *path, struct stat *buf);
int fstat(int fd, struct stat *buf);
int mkdir(const char *path, mode_t mode);
int chmod(const char *path, mode_t mode);

#endif /* _AMIGA_AC_SYS_STAT_H */
