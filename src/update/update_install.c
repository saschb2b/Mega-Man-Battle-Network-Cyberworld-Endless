/* update_install.h. */
#if defined(__linux__) && defined(CW_DESKTOP) && !defined(__ANDROID__) && !defined(__EMSCRIPTEN__)
#define CW_DEB 1
#ifndef _GNU_SOURCE
#define _GNU_SOURCE   /* renameat2 with RENAME_NOREPLACE */
#endif
#endif
#include "update_install.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <SDL.h>

/* the project's download page, which leads with the system it is opened on */
#define PAGE_URL "https://saschb2b.github.io/Mega-Man-Battle-Network-Cyberworld-Endless/download/"

static bool open_url(const char *url) {
#if SDL_VERSION_ATLEAST(2, 0, 14)
	if (SDL_OpenURL(url) == 0) return true;
	printf("update: could not open %s: %s\n", url, SDL_GetError());
#else
	(void)url;
#endif
	return false;
}

#if defined(__linux__) && !defined(__ANDROID__) && !defined(__EMSCRIPTEN__)

#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#ifndef CW_DESKTOP
#include "game.h"
#include "update_port.h"
#endif

/* (the download beside the AppImage, so that the rename is one file
 * system's: the AppImage's name and ".update"; or in the PortMaster
 * launcher's update folder, update.zip and ready.txt beside it once
 * checked, which port/update.py puts in place as the game ends) */
static char staged[1100], port_zip[1100], port_ready[1100];
/* (a launcher older than 0.22.0's: the game runs update.py itself, with
 * the python3 and the launcher it found) */
static bool port_self;
#ifndef CW_DESKTOP
static char port_python[600], port_launcher[1100];
#endif

/* the AppImage's own path, "" where this is no AppImage */
static const char *appimage(void) {
	const char *a = getenv("APPIMAGE");
	return a && a[0] == '/' ? a : "";
}

#ifdef CW_DESKTOP
#include "desktop.h"

/* The .deb belongs to the system. Keep the download in the player's
 * Downloads, where they can still open it if the desktop has no handler.
 * Only a file this process created is ever removed. */
static bool deb;
static char downloads[1024], package[1100];
static struct stat saved;

static FILE *deb_open(void) {
	if (!desktop_saves_default(downloads, sizeof downloads) || downloads[0] != '/' || strlen(downloads) == sizeof downloads - 1 ||
		(mkdir(downloads, 0755) != 0 && errno != EEXIST)) return NULL;
	snprintf(staged, sizeof staged, "%s/.cyberworld-endless-XXXXXX", downloads);
	int fd = mkstemp(staged);
	if (fd < 0) {
		staged[0] = 0;
		return NULL;
	}
	FILE *f = fdopen(fd, "wb");
	if (!f) close(fd);
	return f;
}

/* Publish only after verification, beside any previous download. */
static bool deb_place(const char *version) {
	if (lstat(staged, &saved) != 0) return false;
	for (int i = 1; i <= 100; ++i) {
		char suffix[16] = "";
		if (i > 1) snprintf(suffix, sizeof suffix, "-%d", i);
		int n = snprintf(package, sizeof package, "%s/cyberworld-endless-%s%s.deb", downloads, version, suffix);
		if (n < 0 || (size_t)n >= sizeof package) break;
		if (renameat2(AT_FDCWD, staged, AT_FDCWD, package, RENAME_NOREPLACE) == 0) {
			staged[0] = 0;
			printf("update: saved %s\n", package);
			return true;
		}
		if (errno != EEXIST) break;
	}
	package[0] = 0;
	return false;
}

/* SDL hands a URI to the desktop. Spaces, #, % and non-ASCII bytes in a
 * player's Downloads path must survive that trip. */
static UpdateOpen deb_launch(void) {
	/* Open .deb can be pressed again much later, after the player moved
	 * or replaced the file in Downloads. Offer a fresh download then. */
	struct stat now;
	if (!package[0] || lstat(package, &now) != 0 || now.st_dev != saved.st_dev || now.st_ino != saved.st_ino ||
		now.st_size != saved.st_size || now.st_mtim.tv_sec != saved.st_mtim.tv_sec || now.st_mtim.tv_nsec != saved.st_mtim.tv_nsec)
		return OPEN_MISSING;
	char url[8 + 3 * sizeof package] = "file://";
	size_t n = strlen(url);
	for (size_t i = 0; package[i]; ++i) {
		unsigned char c = (unsigned char)package[i];
		if (SDL_isalnum(c) || strchr("/-._~", c)) url[n++] = (char)c;
		else n += (size_t)snprintf(url + n, 4, "%%%02X", (unsigned)c);
	}
	url[n] = 0;
	return open_url(url) ? OPEN_SENT : OPEN_REFUSED;
}

/* `file`'s folder holds the itch app's receipt (.itch/): its install */
static bool itch_beside(const char *file) {
	char dir[1100], probe[1200];
	snprintf(dir, sizeof dir, "%s", file);
	char *slash = strrchr(dir, '/');
	if (!slash) return false;
	*slash = 0;
	snprintf(probe, sizeof probe, "%s/.itch", dir);
	struct stat st;
	return stat(probe, &st) == 0 && S_ISDIR(st.st_mode);
}

/* `file`'s folder can be written to */
static bool folder_writable(const char *file) {
	char dir[1100];
	snprintf(dir, sizeof dir, "%s", file);
	char *slash = strrchr(dir, '/');
	if (!slash) return false;
	*slash = 0;
	return access(dir[0] ? dir : "/", W_OK) == 0;
}
#else
/* A launcher older than 0.22.0's (a folder copied over by hand keeps the
 * launcher beside it): the update folder the game makes itself, where
 * update.py is in the game's folder, python3 on the PATH and the launcher
 * that started the game beside that folder, its shell's argument */
static bool port_own(char *dir, size_t n) {
	char update_py[600], args[4096], proc[64];
	snprintf(update_py, sizeof update_py, "%s/update.py", g_data_dir);
	if (access(update_py, R_OK) != 0 || !update_port_dir(g_data_dir, dir, n)) return false;
	if (!update_port_find(getenv("PATH"), "python3", port_python, sizeof port_python)) return false;
	snprintf(proc, sizeof proc, "/proc/%d/cmdline", (int)getppid());
	FILE *f = fopen(proc, "rb");
	if (!f) return false;
	size_t len = fread(args, 1, sizeof args - 1, f);
	fclose(f);
	args[len] = 0;
	if (!update_port_launcher(args, len, g_data_dir, port_launcher, sizeof port_launcher)) return false;
	if (mkdir(dir, 0755) != 0 && errno != EEXIST) return false;
	port_self = access(dir, W_OK) == 0;
	return port_self;
}

/* (the game becomes update.py, which the launcher waits on as it waited
 * on the game; its lines in update.log, as the 0.22.0 launcher keeps them) */
static void port_apply(void) {
	static char update_py[600], apply[] = "apply", game_flag[] = "--game-dir", launcher_flag[] = "--launcher";
	char log[600];
	snprintf(update_py, sizeof update_py, "%s/update.py", g_data_dir);
	snprintf(log, sizeof log, "%s/update.log", g_data_dir);
	printf("update: update.py puts it in place, %s\n", port_launcher);
	fflush(NULL);
	int fd = open(log, O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (fd >= 0) {
		dup2(fd, 1);
		dup2(fd, 2);
		close(fd);
	}
	char *args[] = { port_python, update_py, apply, game_flag, g_data_dir, launcher_flag, port_launcher, NULL };
	execv(port_python, args);
	printf("update: update.py did not start\n");
}
#endif

UpdateWay update_install_way(const char **key) {
	*key = NULL;
#ifndef CW_DESKTOP
	/* (a PortMaster handheld: its launcher's update folder, where the
	 * launcher can put the update in place; an older launcher's, the
	 * game's own, update.py run by the game as it ends; without python3:
	 * the releases page, there being no browser) */
	char own[600];   /* (the game's folder is 512 at most) */
	const char *dir = getenv("CYBERWORLD_UPDATE_DIR");
	if (!dir || dir[0] != '/' || access(dir, W_OK) != 0) {
		if (!port_own(own, sizeof own)) return UPDATE_WAY_RELEASES;
		dir = own;
	}
	snprintf(staged, sizeof staged, "%s/update.zip.part", dir);
	snprintf(port_zip, sizeof port_zip, "%s/update.zip", dir);
	snprintf(port_ready, sizeof port_ready, "%s/ready.txt", dir);
	*key = "portmaster";
	return UPDATE_WAY_INSTALL;
#else
	char self[1100];
	ssize_t n = readlink("/proc/self/exe", self, sizeof self - 1);
	self[n > 0 ? n : 0] = 0;
	const char *a = appimage();
	if (itch_beside(a[0] ? a : self)) return UPDATE_WAY_ITCH;
	if (access("/.flatpak-info", F_OK) == 0) return UPDATE_WAY_PAGE;
	/* build.py's deb() installs this exact binary under /usr. A tarball
	 * on the same machine must never switch to the system package. */
	const char *way = getenv("CYBERWORLD_UPDATE_WAY");
	if (!a[0] && (!strcmp(self, "/usr/lib/cyberworld-endless/cyberworld-endless") ||
		(way && !strcmp(way, "deb") && getenv("CYBERWORLD_UPDATE_URL")))) {
		deb = true;
		*key = "deb";
		return UPDATE_WAY_DEB;
	}
	if (!a[0] || !folder_writable(a)) return UPDATE_WAY_PAGE;
	snprintf(staged, sizeof staged, "%s.update", a);
	*key = "appimage";
	return UPDATE_WAY_INSTALL;
#endif
}

/* (and on a handheld an update the launcher did not put in place as the
 * last game ended: stale) */
void update_install_tidy(void) {
	if (staged[0]) remove(staged);
#ifdef CW_DESKTOP
	if (deb) staged[0] = 0;
#endif
	if (port_zip[0]) {
		remove(port_ready);
		remove(port_zip);
	}
}

FILE *update_install_open(void) {
#ifdef CW_DESKTOP
	if (deb) return deb_open();
#endif
	return staged[0] ? fopen(staged, "wb") : NULL;
}

/* (the running AppImage keeps the file it was started from: the new one
 * replaces its name, never its bytes; a handheld's zip waits for its
 * launcher, ready.txt last) */
bool update_install_place(const char *version) {
	if (!staged[0]) return false;
#ifdef CW_DESKTOP
	if (deb) return deb_place(version);
#endif
	if (!port_zip[0]) return chmod(staged, 0755) == 0 && rename(staged, appimage()) == 0;
	FILE *f = rename(staged, port_zip) == 0 ? fopen(port_ready, "w") : NULL;
	if (!f) return false;
	bool ok = fprintf(f, "%s\n", version) > 0;
	return fclose(f) == 0 && ok;
}

void update_install_drop(void) { update_install_tidy(); }

/* (the same process, the AppImage's runtime started anew in it: a
 * launcher that waits for the game, Steam's among them, goes on waiting;
 * the game's arguments as the system has them, the first the AppImage) */
void update_install_start(void) {
	static char line[8192];
	static char *args[128];
#ifndef CW_DESKTOP
	if (port_self) {
		port_apply();
		return;
	}
#endif
	const char *a = appimage();
	/* (a handheld's launcher puts it in place and starts it) */
	FILE *f = a[0] && !port_zip[0] ? fopen("/proc/self/cmdline", "rb") : NULL;
	if (!f) return;
	size_t n = fread(line, 1, sizeof line - 1, f);
	fclose(f);
	line[n] = 0;
	int argc = 0;
	args[argc++] = (char *)(uintptr_t)a;
	for (size_t at = strlen(line) + 1; at < n && argc < 127; at += strlen(line + at) + 1) args[argc++] = line + at;
	args[argc] = NULL;
	fflush(NULL);
	execv(a, args);
}

/* (the older launcher ends with the game's update.py: the player starts
 * the new version from the ports' list) */
bool update_install_starts_again(void) { return !port_self; }

#elif defined(_WIN32)

#include <windows.h>

#define APP_KEY L"Software\\io.github.saschb2b.Mega-Man-Battle-Network-Cyberworld-Endless"

static wchar_t staged[MAX_PATH + 64];

/* the .exe's folder, without its last backslash */
static bool exe_folder(wchar_t *dir, DWORD size) {
	DWORD n = GetModuleFileNameW(NULL, dir, size);
	if (!n || n >= size) return false;
	wchar_t *slash = wcsrchr(dir, L'\\');
	if (!slash) return false;
	*slash = 0;
	return true;
}

/* the installer's folder, as it wrote it (windows/installer.nsi) */
static bool installed_folder(wchar_t *dir, DWORD size) {
	DWORD bytes = size * sizeof *dir;
	if (RegGetValueW(HKEY_CURRENT_USER, APP_KEY, L"InstallDir", RRF_RT_REG_SZ, NULL, dir, &bytes) != ERROR_SUCCESS) return false;
	size_t n = wcslen(dir);
	if (n && dir[n - 1] == L'\\') dir[n - 1] = 0;
	return true;
}

UpdateWay update_install_way(const char **key) {
	wchar_t here[MAX_PATH], there[MAX_PATH], probe[MAX_PATH + 8];
	*key = NULL;
	if (!exe_folder(here, MAX_PATH)) return UPDATE_WAY_PAGE;
	_snwprintf(probe, MAX_PATH + 8, L"%ls\\.itch", here);
	probe[MAX_PATH + 7] = 0;
	DWORD at = GetFileAttributesW(probe);
	if (at != INVALID_FILE_ATTRIBUTES && (at & FILE_ATTRIBUTE_DIRECTORY)) return UPDATE_WAY_ITCH;
	/* (the zip's folder: the download page) */
	if (!installed_folder(there, MAX_PATH) || _wcsicmp(here, there)) return UPDATE_WAY_PAGE;
	wchar_t temp[MAX_PATH];
	DWORD n = GetTempPathW(MAX_PATH, temp);
	if (!n || n >= MAX_PATH) return UPDATE_WAY_PAGE;
	_snwprintf(staged, MAX_PATH + 64, L"%lscyberworld-endless-update-setup.exe", temp);
	staged[MAX_PATH + 63] = 0;
	*key = "windows-setup";
	return UPDATE_WAY_INSTALL;
}

void update_install_tidy(void) {
	if (staged[0]) DeleteFileW(staged);
}

FILE *update_install_open(void) { return staged[0] ? _wfopen(staged, L"wb") : NULL; }

/* (the installer stays where it was downloaded, and runs after the game's end) */
bool update_install_place(const char *version) {
	(void)version;
	return staged[0] != 0;
}

void update_install_drop(void) { update_install_tidy(); }

/* (silently, for this user alone as the first install was: it waits for
 * the game's .exe to be free, puts the new one over it and, asked by
 * /RUN, starts it) */
void update_install_start(void) {
	wchar_t line[MAX_PATH + 96];
	_snwprintf(line, MAX_PATH + 96, L"\"%ls\" /S /RUN", staged);
	line[MAX_PATH + 95] = 0;
	STARTUPINFOW si = { .cb = sizeof si };
	PROCESS_INFORMATION pi;
	if (!CreateProcessW(staged, line, NULL, NULL, FALSE, DETACHED_PROCESS, NULL, NULL, &si, &pi)) {
		printf("update: the installer did not start (%lu)\n", (unsigned long)GetLastError());
		return;
	}
	printf("update: the installer runs\n");
	fflush(stdout);
	CloseHandle(pi.hThread);
	CloseHandle(pi.hProcess);
}

bool update_install_starts_again(void) { return true; }

#elif defined(__SWITCH__) || (defined(__3DS__) && defined(CW_3DS_CURL))

#include "update_swap.h"

#ifdef __SWITCH__
#include <switch/types.h>
#include <switch/result.h>
#include <switch/runtime/env.h>
#define SELF_EXT ".nro"
#define SELF_KEY "switch"
#else
#include <3ds/types.h>
#include <3ds/env.h>
#define SELF_EXT ".3dsx"
#define SELF_KEY "3ds-3dsx"
#endif

/* (the loader's arguments, libnx's and libctru's own: the first the
 * file's path, as the Homebrew Menu or Launcher started it) */
extern int __system_argc;
extern char **__system_argv;

/* (the file the game runs from, and the new one beside it) */
static char self[600], staged[620];

UpdateWay update_install_way(const char **key) {
	*key = NULL;
#ifdef __3DS__
	/* (the CIA, a title of the HOME Menu's: the releases page, for now) */
	if (!envIsHomebrew()) return UPDATE_WAY_RELEASES;
#endif
	/* (a copy sent over the network, nxlink's or 3dslink's, or one whose
	 * loader named no file: the releases page) */
	if (__system_argc < 1 || !update_swap_self(__system_argv[0], SELF_EXT, self, sizeof self)) return UPDATE_WAY_RELEASES;
	update_swap_staged(self, staged, sizeof staged);
	*key = SELF_KEY;
	return UPDATE_WAY_INSTALL;
}

void update_install_tidy(void) {
	if (self[0]) update_swap_tidy(self);
}

/* (on the SD card as it comes, never in memory: the 3DS's heap) */
FILE *update_install_open(void) { return staged[0] ? fopen(staged, "wb") : NULL; }

/* (checked whole, it waits beside the old one for the game's end) */
bool update_install_place(const char *version) {
	(void)version;
	return staged[0] != 0;
}

void update_install_drop(void) {
	if (staged[0]) remove(staged);
}

/* (the old file is free once the game has ended: no RomFS holds it. The
 * Switch's loader then starts the new one, as aio-switch-updater's
 * forwarder hands over; the 3DS's Homebrew Launcher comes back, where the
 * player starts it) */
void update_install_start(void) {
	if (!update_swap(self)) {
		printf("update: %s not swapped in\n", staged);
		return;
	}
	printf("update: %s in place\n", self);
#ifdef __SWITCH__
	char line[620];
	if (strchr(self, ' ')) snprintf(line, sizeof line, "\"%s\"", self);
	else snprintf(line, sizeof line, "%s", self);
	if (envHasNextLoad()) envSetNextLoad(self, line);
#endif
}

bool update_install_starts_again(void) {
#ifdef __SWITCH__
	return envHasNextLoad();
#else
	return false;
#endif
}

#else

#ifdef __ANDROID__
#include "update_android.h"

/* (Android: GameActivity's Java downloads the APK, checks it and hands
 * it to Android's installer, update_android.h; nothing is written here) */
UpdateWay update_install_way(const char **key) {
	*key = "android";
	return UPDATE_WAY_INSTALL;
}

void update_install_tidy(void) { update_android_tidy(); }
#else
/* (the systems whose updates come another way: the Vita's VPK from the
 * releases page, by hand through VitaShell; the PS5's app from Prospero
 * Store, whose listing follows the releases; the others look not yet) */
UpdateWay update_install_way(const char **key) {
	*key = NULL;
#if defined(__vita__)
	return UPDATE_WAY_RELEASES;
#elif defined(CW_PS5)
	return UPDATE_WAY_STORE;
#else
	return UPDATE_WAY_NONE;
#endif
}

void update_install_tidy(void) {}
#endif

FILE *update_install_open(void) { return NULL; }

bool update_install_place(const char *version) {
	(void)version;
	return false;
}

void update_install_drop(void) {}

void update_install_start(void) {}

/* (Android's installer ends the game, and its notes say so) */
bool update_install_starts_again(void) {
#ifdef __ANDROID__
	return true;
#else
	return false;
#endif
}

#endif

const char *update_package_name(void) {
#ifdef CW_DEB
	if (update_state() == UPDATE_DOWNLOADED) return package + strlen(downloads) + 1;
#endif
	return "";
}

UpdateOpen update_install_external(UpdateWay way) {
#ifdef CW_DEB
	if (way == UPDATE_WAY_DEB) return deb_launch();
#endif
	return way == UPDATE_WAY_PAGE && open_url(PAGE_URL) ? OPEN_SENT : OPEN_REFUSED;
}
