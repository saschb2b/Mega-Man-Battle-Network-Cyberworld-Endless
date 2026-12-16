/* The desktop builds' own: the file chooser the launcher opens for a ROM,
 * the ROM looked for where front ends and downloads keep theirs, and the
 * AppImage's entry in the application menu and Steam's, asked in the
 * desktop's own dialogs (zenity or kdialog, else SDL's) before the game's
 * window is made. */
#ifndef DESKTOP_H
#define DESKTOP_H

#include <stdbool.h>
#include <stddef.h>

/* Whether there is a file chooser: zenity or kdialog on Linux (none in
 * the Flatpak's sandbox), macOS's open panel, Windows' own */
bool desktop_can_choose(void);
/* The file chooser for ROM `slot` (the launcher's cartridge: 0 BN6, 1 +
 * an extra ROM's XRomId, as its title says): one path per line; false where
 * none was chosen. It waits for the player: the launcher runs it on a
 * thread of its own (pick_desktop.c) */
bool desktop_choose_rom(int slot, char *path, size_t n);
/* The folder for ROMs (2), or SAVES' chooser for a file to import (0), the place to export to (1) or
 * the folder for the copy (2), titled `title` and opened at `start`: the
 * path chosen, false for none. It waits for the player: pick_desktop.c
 * runs it on a thread of its own. */
bool desktop_choose_path(int kind, const char *title, const char *start, char *path, size_t n);
/* The desktop's Downloads (user-dirs.dirs, else ~/Downloads; Windows' own),
 * SAVES' place where no folder is chosen; nothing made */
bool desktop_saves_default(char *path, size_t n);

/* Run as an AppImage: offers to add it to the application menu (until it
 * is added or the player says not to ask again), and keeps an entry it
 * made pointing at the AppImage when the file moved. */
void desktop_menu_entry(const char *data_dir);

/* --add-to-steam, --remove-from-steam: runs the add-to-steam.py this build
 * carries (python3, on the host), or in the Flatpak says the command to
 * run outside it. The process's exit status. */
int desktop_steam_command(bool remove);

/* A build outside a sandbox, started from the desktop with Steam installed
 * and the game not in it: offers once to add it, with its artwork. */
void desktop_steam_offer(const char *data_dir);

/* Started by Steam's Gaming Mode or Big Picture, or in gamescope (a Steam
 * Deck, SteamOS on a TV): the game fills the screen there, where a window
 * would be scaled to it by a fraction and blur. */
bool desktop_big_screen(void);

/* The desktop's ROM and Downloads folders. Stop when visit says the set
 * is complete. A scan never descends into unrelated folders. */
typedef bool (*DesktopVisit)(const char *dir, void *ctx);
void desktop_rom_folders(DesktopVisit visit, void *ctx);

#endif
