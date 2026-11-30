/* What differs between the POSIX builds and Windows (MinGW-w64): making a
 * folder, and where the running program is. Paths are UTF-8 with '/' on
 * both (the Windows build's manifest makes the C library's paths UTF-8, and
 * Windows takes '/'). */
#ifndef COMPAT_H
#define COMPAT_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#ifdef _WIN32
#include <direct.h>
#define cw_mkdir(path) _mkdir(path)
#define cw_rmdir(path) _rmdir(path)
#else
#include <sys/stat.h>
#include <unistd.h>
#define cw_mkdir(path) mkdir(path, 0755)
#define cw_rmdir(path) rmdir(path)
#endif

/* The running program's path; false when it cannot be told. */
bool cw_exe_path(char *out, size_t n);

/* Windows: the program's paths are the ANSI calls' own (fopen's,
 * getenv's): UTF-8 where the .exe's manifest is honoured (Windows 10 1903
 * and later), the system's code page before it. A path from elsewhere
 * crosses here. A run on a Russian Windows 10 1809 whose user folder was
 * Cyrillic read every save but its checkpoint, which mGBA opened taking
 * the path for UTF-8 (issue #1000). Elsewhere both leave a path as it is.
 *
 * A UTF-8 path (SDL's: the arguments, a file dropped) made the
 * program's, in place: */
void cw_path_from_utf8(char *path, size_t n);
/* ... and the program's as UTF-8, for a library that takes one (mGBA's
 * VFileOpen): in `buf`, or `path` itself where they are the same */
const char *cw_path_utf8(const char *path, char *buf, size_t n);

/* rename(), replacing `to` where it exists, as POSIX's does: Windows' C
 * library and the 3DS's SD card refuse a name that is taken (a save's
 * .tmp was left beside the old save, which stayed) */
bool cw_rename(const char *from, const char *to);

/* A file's written bytes on the disk itself, and a folder's names, before
 * a rename counts on them (a power cut after it keeps whole files): where
 * the system has fsync (not the 3DS's, nor the browser's memory) */
bool cw_fsync_file(FILE *f);
void cw_fsync_dir(const char *dir);

#endif
