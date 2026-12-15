/* The game's own updates (docs/engine/updates.md): once a start, on a
 * thread of its own, a look at the newest release's update.json; where it
 * names a newer version, the title says so beside the version, and the
 * title's Options has a line for it. Where this copy can put the new one
 * in place itself (the AppImage, the Windows installer's copy, a
 * PortMaster handheld's, Android's app, the Switch's .nro, the 3DS's
 * .3dsx), A on that line downloads it, checks its SHA-256, and the game
 * ends and starts again as the new version (on Android, Android's
 * installer ends it and puts the new one in place; the 3DS's is started
 * again from the Homebrew Launcher). The .deb goes to Downloads for
 * the desktop's installer. Elsewhere the line says where it comes from.
 * On by default (the owner's call, 2026-11-14), Options' Updates line and
 * settings.ini's `updates = off` switch it off. Nothing is sent but the
 * request for that one file.
 *
 * A developer's look elsewhere: CYBERWORLD_UPDATE_URL (another
 * update.json, any build, headless too) and CYBERWORLD_UPDATE_FROM (the
 * version this build counts as); on Android, the same names as
 * GameActivity's string extras. And what a host cannot reach by itself:
 * CYBERWORLD_UPDATE_WAY=releases (this copy updated from the releases
 * page, the box's QR code with it), or deb (Linux's package in Downloads),
 * CYBERWORLD_UPDATE_PENDING=VERSION (as
 * if settings.ini's update_pending said so, left as it is). */
#ifndef CW_UPDATE_H
#define CW_UPDATE_H

#include <stdbool.h>
#include <stddef.h>

/* Where it stands: nothing (none found, not looked, or switched off), a
 * newer version found, its download under way, failed, or done and in
 * place (the game ends at the next tick and starts it; on Android, in
 * the hands of Android's installer, which ends the game itself). A
 * DOWNLOADED package still needs the player's OK outside the game. */
typedef enum { UPDATE_IDLE, UPDATE_FOUND, UPDATE_GETTING, UPDATE_FAILED, UPDATE_READY, UPDATE_DOWNLOADED } UpdateState;
typedef enum { UPDATE_TRANSFER, UPDATE_WRITE, UPDATE_CHECK, UPDATE_MISSING } UpdateFailure;

/* How this copy is updated: by the game itself, from the download page
 * in the browser, from the releases page by hand (a PortMaster handheld
 * whose launcher cannot put it in place, the 3DS's CIA, the Vita: no
 * browser), by the itch app that installed it, or from the console's
 * store (the PS5's Prospero Store), or by opening the checked .deb */
typedef enum {
	UPDATE_WAY_NONE, UPDATE_WAY_INSTALL, UPDATE_WAY_PAGE, UPDATE_WAY_RELEASES, UPDATE_WAY_ITCH, UPDATE_WAY_STORE, UPDATE_WAY_DEB
} UpdateWay;

/* A frame of the title's, or of Options' over anything (title_version.c,
 * options.c): the first starts the look (settings.ini read by then); a
 * download done ends the game, which starts the new version as it exits */
void update_tick(void);

/* Whether this build looks at all (Options' Updates line) */
bool update_here(void);
/* ... and whether it may: the switch, kept in settings.ini */
bool update_on(void);
void update_set_on(bool on);

UpdateState update_state(void);
/* The reason for UPDATE_FAILED. */
UpdateFailure update_failure(void);
UpdateWay update_way(void);
/* Whether the game, where it installs one, starts the new version itself
 * as it ends (the 3DS's .3dsx is started again from the Homebrew Launcher) */
bool update_starts_again(void);
/* The newer version found ("0.22.0"), "" where none */
const char *update_version(void);
/* The download's share in, 0-100 */
int update_percent(void);
/* Whether Options shows the update's line: one found, and the title the
 * scene under it (a run's PET never ends the game) */
bool update_line_shown(void);
/* ... once a start, when Options opens with it: its cursor goes there */
bool update_line_first(void);
/* Start the download or ask the desktop to open the site or checked package. */
bool update_press(void);
/* The checked package's name in Downloads, or "" where none. */
const char *update_package_name(void);

/* The newer version's changes: its CHANGELOG section as update.json has
 * it, a paragraph a line, a headline marked "# " ("" where it has none) */
const char *update_changes(void);
/* Whether the title's update box asks now: a newer version found, on the
 * title, and not offered before (a No or B remembered for that version,
 * settings.ini's update_offered); once asked, update_box_done keeps it */
bool update_box_due(void);
void update_box_done(void);

/* What the last update came to, read at the start: as it was handed over
 * at the game's end (READY) its version is kept in settings.ini
 * (update_pending), and the next start sees whether it went in, this
 * build that version or newer, and clears it. The version that went in
 * ("0.22.2", the title says Updated to it once), or the one that did not
 * (it says so, the box asks again and Options' line says why); "" where
 * none */
const char *update_installed(void);
const char *update_missed(void);
/* The found version's release page on GitHub (the box's QR code, where the
 * update is on the releases page): false where none is found */
bool update_release_page(char *url, size_t n);

#endif
