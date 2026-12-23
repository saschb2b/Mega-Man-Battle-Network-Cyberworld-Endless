/* The Windows build's desktop (desktop.h): the ROM chosen in the system's
 * file dialog or found in Downloads and the usual ROM folders. No menu
 * entry (the installer makes the Start menu's) and no Steam script
 * (Steam's own "Add a Non-Steam Game" takes the .exe). */
#include "desktop.h"

#if defined(CW_DESKTOP) && defined(_WIN32)
#include <windows.h>
#include <commdlg.h>
#include <objbase.h>
#include <shlobj.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL_syswm.h>

#include "backup.h"
#include "compat.h"
#include "platform.h"
#include "rom.h"

/* UTF-16 to the program's own paths (compat.h: the ANSI calls' code
 * page, UTF-8 where the manifest is honoured) with '/' */
static bool narrow(const wchar_t *w, char *out, size_t n) {
	if (WideCharToMultiByte(CP_ACP, 0, w, -1, out, (int)n, NULL, NULL) <= 0) return false;
	for (char *c = out; *c; ++c)
		if (*c == '\\') *c = '/';
	return true;
}

/* ---- the ROM: the launcher's file chooser (pick_desktop.c, on a thread
 * of its own: COM made ready there, the dialog owned by the game's window,
 * which it keeps in front of and stills while it is open) ---- */

bool desktop_can_choose(void) { return true; }

/* Explorer gives one complete path, or a folder followed by a list of
 * basenames. Use the same one-path-per-line result as the other desktops. */
static bool selected_paths(const wchar_t *file, char *out, size_t n) {
	const wchar_t *name = file + wcslen(file) + 1;
	if (!*name) return narrow(file, out, n) && *out;
	char dir[1024], leaf[1024];
	if (!narrow(file, dir, sizeof dir)) return false;
	size_t used = 0;
	for (; *name; name += wcslen(name) + 1) {
		if (!narrow(name, leaf, sizeof leaf)) return false;
		int k = snprintf(out + used, n - used, "%s%s/%s", used ? "\n" : "", dir, leaf);
		if (k < 0 || (size_t)k >= n - used) return false;
		used += (size_t)k;
	}
	return used > 0;
}

bool desktop_choose_rom(int slot, char *path, size_t n) {
	wchar_t file[16384] = L"";
	OPENFILENAMEW ofn;
	memset(&ofn, 0, sizeof ofn);
	ofn.lStructSize = sizeof ofn;
	SDL_SysWMinfo info;
	SDL_VERSION(&info.version);
	if (P.window && SDL_GetWindowWMInfo(P.window, &info) && info.subsystem == SDL_SYSWM_WINDOWS) ofn.hwndOwner = info.info.win.window;
	ofn.lpstrFilter = L"GBA / DS ROM (*.gba, *.nds, *.zip)\0*.gba;*.nds;*.zip\0All files\0*.*\0";
	ofn.lpstrFile = file;
	ofn.nMaxFile = (DWORD)(sizeof file / sizeof *file);
	/* (its title the game's name, an extra ROM's from its layout: "Mega Man Battle Network 5"; ASCII, widened) */
	const XRomLayout *x = slot > 0 ? xrom_layout(slot - 1) : NULL;
	const char *game = x ? x->name : "Mega Man Battle Network 6", *colon = strchr(game, ':');
	char title[96];
	wchar_t wide[96];
	snprintf(title, sizeof title, "Choose %.*s and any other ROMs", colon ? (int)(colon - game) : (int)strlen(game), game);
	for (size_t i = 0; i < sizeof wide / sizeof *wide; ++i)
		if (!(wide[i] = (wchar_t)(unsigned char)title[i])) break;
	ofn.lpstrTitle = wide;
	ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR | OFN_EXPLORER | OFN_ALLOWMULTISELECT;
	HRESULT com = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
	bool ok = GetOpenFileNameW(&ofn) && selected_paths(file, path, n);
	if (SUCCEEDED(com)) CoUninitialize();
	return ok;
}

bool desktop_saves_default(char *path, size_t n) {
	PWSTR w = NULL;
	bool ok = SHGetKnownFolderPath(&FOLDERID_Downloads, 0, NULL, &w) == S_OK && narrow(w, path, n);
	CoTaskMemFree(w);
	return ok;
}

static HWND game_window(void) {
	SDL_SysWMinfo info;
	SDL_VERSION(&info.version);
	return P.window && SDL_GetWindowWMInfo(P.window, &info) && info.subsystem == SDL_SYSWM_WINDOWS ? info.info.win.window : NULL;
}

bool desktop_choose_path(int kind, const char *title, const char *start, char *path, size_t n) {
	wchar_t initial[2048] = L"", file[2048] = L"", heading[128] = L"";
	if (!MultiByteToWideChar(CP_UTF8, 0, start, -1, initial, (int)(sizeof initial / sizeof *initial)) ||
		!MultiByteToWideChar(CP_UTF8, 0, title, -1, heading, (int)(sizeof heading / sizeof *heading))) return false;
	HRESULT com = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
	bool ok = false;
	if (kind == 2) {
		BROWSEINFOW bi;
		memset(&bi, 0, sizeof bi);
		bi.hwndOwner = game_window();
		bi.lpszTitle = heading;
		bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;
		PIDLIST_ABSOLUTE id = SHBrowseForFolderW(&bi);
		ok = id && SHGetPathFromIDListW(id, file) && narrow(file, path, n);
		CoTaskMemFree(id);
	} else {
		OPENFILENAMEW ofn;
		memset(&ofn, 0, sizeof ofn);
		if (kind == 1) MultiByteToWideChar(CP_UTF8, 0, BACKUP_NAME, -1, file, (int)(sizeof file / sizeof *file));
		ofn.lStructSize = sizeof ofn;
		ofn.hwndOwner = game_window();
		ofn.lpstrFilter = L"Saves (*.cwsave)\0*.cwsave\0All files\0*.*\0";
		ofn.lpstrFile = file;
		ofn.nMaxFile = (DWORD)(sizeof file / sizeof *file);
		ofn.lpstrInitialDir = initial;
		ofn.lpstrDefExt = L"cwsave";
		ofn.lpstrTitle = heading;
		ofn.Flags = OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR | OFN_EXPLORER | (kind == 1 ? OFN_OVERWRITEPROMPT : OFN_FILEMUSTEXIST);
		ok = (kind == 1 ? GetSaveFileNameW(&ofn) : GetOpenFileNameW(&ofn)) && narrow(file, path, n);
	}
	if (SUCCEEDED(com)) CoUninitialize();
	return ok;
}

/* ---- the ROM where downloads and front ends keep it ---- */

void desktop_rom_folders(DesktopVisit visit, void *ctx) {
	char places[8][1024];
	int n = 0;
	PWSTR w = NULL;
	if (SHGetKnownFolderPath(&FOLDERID_Downloads, 0, NULL, &w) == S_OK && narrow(w, places[n], sizeof places[n])) ++n;
	CoTaskMemFree(w);
	const char *home = getenv("USERPROFILE");
	if (home && *home) {
		/* EmuDeck's folders, a ROMs folder: GBA games, and BN5 with the DS's */
		static const char *const under[] = { "Emulation/roms/gba", "Emulation/roms/nds", "ROMs/gba", "ROMs/nds", "ROMs", "roms" };
		for (size_t i = 0; i < sizeof under / sizeof *under; ++i) {
			snprintf(places[n], sizeof places[n], "%s/%s", home, under[i]);
			for (char *c = places[n]; *c; ++c)
				if (*c == '\\') *c = '/';
			++n;
		}
	}
	for (int i = 0; i < n; ++i)
		if (visit(places[i], ctx)) break;
}

/* ---- the rest of desktop.h ---- */

void desktop_menu_entry(const char *data_dir) { (void)data_dir; }

bool desktop_big_screen(void) {
	const char *deck = getenv("SteamDeck"), *ui = getenv("SteamGamepadUI");
	return (deck && !strcmp(deck, "1")) || (ui && !strcmp(ui, "1"));
}

int desktop_steam_command(bool remove) {
	(void)remove;
	SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Cyberworld Endless",
		"On Windows, add the game with Steam's own \"Add a Non-Steam Game to My Library\" (the Games menu), "
		"choosing cyberworld-endless.exe.", NULL);
	return 1;
}

void desktop_steam_offer(const char *data_dir) { (void)data_dir; }

#else
typedef int desktop_win_unused;
#endif
