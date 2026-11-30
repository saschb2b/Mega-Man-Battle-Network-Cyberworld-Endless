/* compat.h */
#include "compat.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <io.h>
#include <windows.h>
#elif defined(__APPLE__)
#include <limits.h>
#include <mach-o/dyld.h>
#include <stdlib.h>
#else
#include <unistd.h>
#endif
#if !defined(_WIN32) && !defined(__3DS__) && !defined(__EMSCRIPTEN__)
#include <fcntl.h>
#include <unistd.h>
#endif

bool cw_exe_path(char *out, size_t n) {
#ifdef _WIN32
	wchar_t w[MAX_PATH * 2];
	DWORD len = GetModuleFileNameW(NULL, w, (DWORD)(sizeof w / sizeof *w));
	if (len == 0 || len >= sizeof w / sizeof *w) return false;
	/* (the ANSI calls' code page, as every path of the program: compat.h) */
	if (WideCharToMultiByte(CP_ACP, 0, w, -1, out, (int)n, NULL, NULL) <= 0) return false;
	for (char *c = out; *c; ++c)
		if (*c == '\\') *c = '/';
	return true;
#elif defined(__APPLE__)
	char path[PATH_MAX];
	uint32_t size = sizeof path;
	if (_NSGetExecutablePath(path, &size) != 0) return false;
	char *real = realpath(path, NULL);
	if (!real) return false;
	snprintf(out, n, "%s", real);
	free(real);
	return true;
#else
	ssize_t len = readlink("/proc/self/exe", out, n - 1);
	if (len <= 0) return false;
	out[len] = 0;
	return true;
#endif
}

#ifdef _WIN32
/* a path from one code page into another, by way of UTF-16 */
static bool recode(const char *in, UINT from, UINT to, char *out, size_t n) {
	wchar_t w[1024];
	return MultiByteToWideChar(from, 0, in, -1, w, (int)(sizeof w / sizeof *w)) > 0 &&
		WideCharToMultiByte(to, 0, w, -1, out, (int)n, NULL, NULL) > 0;
}
#endif

void cw_path_from_utf8(char *path, size_t n) {
#ifdef _WIN32
	char out[1024];
	if (GetACP() == CP_UTF8 || !recode(path, CP_UTF8, CP_ACP, out, sizeof out) || strlen(out) >= n) return;
	memcpy(path, out, strlen(out) + 1);
#else
	(void)path; (void)n;
#endif
}

const char *cw_path_utf8(const char *path, char *buf, size_t n) {
#ifdef _WIN32
	if (GetACP() != CP_UTF8 && recode(path, CP_ACP, CP_UTF8, buf, n)) return buf;
#else
	(void)buf; (void)n;
#endif
	return path;
}

bool cw_rename(const char *from, const char *to) {
#ifdef _WIN32
	/* (the ANSI calls' own paths: UTF-8 where the .exe's manifest is honoured) */
	return MoveFileExA(from, to, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
#else
	/* (the 3DS's, the Switch's, the Vita's and the PSP's file systems
	 * rename onto no file that is there) */
#if defined(__3DS__) || defined(__SWITCH__) || defined(__vita__) || defined(__PSP__)
	remove(to);
#endif
	return rename(from, to) == 0;
#endif
}

bool cw_fsync_file(FILE *f) {
	if (fflush(f) != 0) return false;
#ifdef _WIN32
	return _commit(_fileno(f)) == 0;
#elif defined(__3DS__) || defined(__EMSCRIPTEN__)
	return true;
#else
	return fsync(fileno(f)) == 0;
#endif
}

void cw_fsync_dir(const char *dir) {
#if defined(_WIN32) || defined(__3DS__) || defined(__EMSCRIPTEN__)
	(void)dir;
#else
	int fd = open(dir, O_RDONLY);
	if (fd < 0) return;
	fsync(fd);
	close(fd);
#endif
}
