/* The error a ROM that cannot be used shows (game.h's error_show): where
 * there is no launcher to choose another (a PortMaster handheld, the 3DS,
 * a --rom-dir given), or a ROM that could not be decoded. Where the
 * launcher is (src/launcher/), a missing ROM is its open cartridge slot.
 * A device on the network that shares its ROMs is offered here too
 * (launcher_share.h): a handheld's one way in without its card taken out. */
#include <stdio.h>
#include <string.h>

#include "game.h"
#include "launcher_roms.h"
#include "launcher_share.h"
#include "pixfont.h"
#include "platform.h"

static char note[3][96];
static int lines, tick;
static char copy_dir[600], ended[128];
static void (*copied)(void);

void error_copy_to(const char *dir, void (*begin)(void)) {
	snprintf(copy_dir, sizeof copy_dir, "%s", dir ? dir : "");
	copied = begin;
}

void error_roms(const char *folder) {
	tick = lines = 0;
	if (!folder) snprintf(note[0], sizeof note[0], "Copy beside Cybeast Gregar");
	else {
		size_t len = strlen(folder), first = len > 48 ? len - 48 : 0;
		do {
			snprintf(note[0], sizeof note[0], "Folder  %s%s", first ? "..." : "", folder + first);
			if (pixfont_width(note[0], 1) <= CORE_W - 100) break;
		} while (++first < len);
	}
	scene_set(&scene_error);
}

void error_show(const char *msg) {
	/* A long path must leave room for the reason the file was refused.
	 * The full diagnostic is also in the log. */
	char short_msg[192];
	if (pixfont_width(msg, 1) > 2 * (CORE_W - 32)) {
		const char *end = msg + strlen(msg);
		while (end > msg && pixfont_width(end - 1, 1) <= CORE_W - 32) --end;
		snprintf(short_msg, sizeof short_msg, "%.27s...%s", msg, end);
		msg = short_msg;
	}
	lines = pixfont_wrap(msg, CORE_W - 32, 1, note, 3);
	tick = 0;
	scene_set(&scene_error);
}

/* The game's font is not available until all three games are verified. */
static void error_draw(void) {
	launcher_draw_check(tick, note, lines, ended);
}

/* The offer taken with A, each ROM read as it lands, the game begun with
 * the last. True where B was the copy's */
static bool copy_step(void) {
	char msg[sizeof ended];
	if (!copy_dir[0]) return false;
	CopyNews news = copy_tick(msg, sizeof msg);
	if (news == COPY_LANDED) {
		RomScan scan = { .before = roms_loaded() };
		roms_reload(copy_dir, false, &scan);
	} else if (news == COPY_ENDED) snprintf(ended, sizeof ended, "%s", msg);
	if (news == COPY_ENDED && !roms_missing()) {
		copied();
		return true;
	}
	if (copy_busy()) {
		if (btn_pressed(BTN_B)) copy_cancel();
		return true;
	}
	return btn_pressed(BTN_A) && copy_start(copy_dir);
}

static void error_update(void) {
	tick = (tick + 1) % 120;
	if (copy_step()) return;
	if (btn_pressed(BTN_START) || btn_pressed(BTN_B)) P.quit = true;
}

const Scene scene_error = { "error", NULL, error_update, error_draw, NULL, NULL };
