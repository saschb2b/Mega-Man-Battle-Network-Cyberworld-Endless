/* The archive in Lan's HP (docs/game/meta/archive.md). One deposit
 * after the greeting, one optional report at the terminal. The week
 * has neither the program nor a deposit. */
#include "director_home.h"

#include <stdio.h>
#include <string.h>

#include "archive.h"
#include "archive_screen.h"
#include "bn6_chips.h"
#include "chips.h"
#include "debug.h"
#include "director.h"
#include "director_save.h"
#include "director_see.h"
#include "director_state.h"
#include "emu.h"
#include "flags.h"
#include "hp_garden.h"
#include "lanhp.h"
#include "map_label.h"
#include "pet_look.h"
#include "platform.h"
#include "save.h"
#include "script_kit.h"
#include "talk.h"

#define RELIST_EVERY 120

static struct {
	ArchiveBatch list;
	ArchiveReport news;
	char tag[40];
	int x, y, width;
	unsigned t;
} A;

static bool there(void) { return !save_slot_weekly(); }

const ArchiveBatch *archive_refresh(void) {
	archive_plan(&A.list);
	return &A.list;
}

static void terminal(void) {
	static TextArchive t;
	static uint8_t out[TEXT_ARCHIVE_MAX];
	flag_clear(ARCHIVE_HEARD_FLAG);
	ta_begin(&t);
	ta_script(&t);
	ta_flag_set(&t, ARCHIVE_HEARD_FLAG);
	ta_end(&t);
	int n = ta_build(&t, out);
	if (!lanhp_archive_say(out, n) && emu_debug_on()) fprintf(stderr, "archive: could not install terminal\n");
	archive_refresh();
}

void home_archive_visit(void) {
	home_archive_end_pan();
	memset(&A, 0, sizeof A);
	flag_clear(ARCHIVE_HEARD_FLAG);
	if (!there()) { flag_set(LANHP_ARCHIVE_GONE_FLAG); return; }
	flag_clear(LANHP_ARCHIVE_GONE_FLAG);
	terminal();
}

void home_archive_collect(void) {
	if (!there() || profile.archive_manual) return;
	A.news = archive_collect(-1);
	if (A.news.sent) profile_save();
	terminal();
}

ArchiveReport home_archive_report(void) { return A.news; }

void home_archive_resume(ArchiveReport report) {
	if (!there()) return;
	A.news = report;
	flag_clear(ARCHIVE_HEARD_FLAG);
	terminal();
}

void home_archive_frame(void) {
	if (home_archive_pan()) return;
	if (!home_in_hp() || !there() || talk_busy() || emu_read8(BN6_CHATBOX) || !on_map()) return;
	if (flag_get(ARCHIVE_HEARD_FLAG)) {
		if (home_archive_tells()) return;   /* (the file opens after it) */
		flag_clear(ARCHIVE_HEARD_FLAG);
		if (A.news.sent) home_archive_read();
		archive_screen_open(A.news);
		A.news = (ArchiveReport){ 0 };
	} else if (++A.t % RELIST_EVERY == 0) archive_refresh();
}

/* The same small tag at the desk carries the player's choice. Leave a
 * finished chip here until they come to see it, even across runs. */
static bool desk_tag(char *tag, size_t size) {
	int id = profile.archive_target;
	if (archive_takes(id)) {
		char name[ROM_NAME];
		chips_name(id, name, sizeof name);
		int left = archive_left(id), total = archive_codes(id);
		if (left) snprintf(tag, size, "%s %d/%d", name, total - left, total);
		else snprintf(tag, size, "%s DONE", name);
	} else if (A.news.sent) snprintf(tag, size, "FILED +%d", A.news.sent);
	else if (A.list.count) snprintf(tag, size, "SEND %d", A.list.count);
	else return false;
	return true;
}

/* Read the map and its camera alongside the rest of the finished frame.
 * The next GBA frame can run while the tag is drawn. */
void home_archive_see(void) {
	A.width = 0;
	if (!D.active || !seen.on_map || !home_in_hp() || !there()) return;
	int camera[3], x, y;
	if (!map_label_camera(camera)) return;
	map_label_floor(HP_FILE_X, HP_FILE_Y, 0, camera, &x, &y);
	y -= 46;   /* above Mr.Prog's antenna */
	if (x < 0 || x >= 240 || y < 19 || y > 139 || !desk_tag(A.tag, sizeof A.tag)) return;
	int w = look_caps_width(A.tag) + 6;
	if (x < w / 2 + 2 || x > 238 - w / 2) return;
	A.x = x - w / 2;
	A.y = y;
	A.width = w;
}

void director_draw_archive(void) {
	if (!A.width || director_cover() != COVER_NONE || talk_busy() ||
	    director_pick_shown() || director_fork_shown() || director_lab_shown() || director_spar_shown() || director_den_shown()) return;
	look_tag(P.core_x + A.x, P.core_y + A.y, A.width, 10, A.tag, LOOK_NEW_SHADE);
}

void home_archive_describe(FILE *f) {
	if (!home_in_hp()) return;
	int offers = A.list.offered;
	fprintf(f, "archive %s kinds %d pack %d offers %d", flag_get(LANHP_ARCHIVE_GONE_FLAG) ? "none" : "prog",
		archive_kinds(), archive_pack(), offers);
	for (int id = 1; id < CHIPS_IDS && offers; ++id) {
		int bits = A.list.give[id] | A.list.hold[id];
		for (int k = 0; bits && k < 4; ++k) {
			if (!(bits >> k & 1)) continue;
			int code = chips_record(id)[BN6_CHIP_CODES + k];
			fprintf(f, " %d%c", id, code == 26 ? '*' : 'A' + code);
			--offers;
		}
	}
	fprintf(f, "\nfiling %s send %d food %d news %u filled %u\n", profile.archive_manual ? "off" : "on",
		A.list.count, A.list.kept, A.news.sent, A.news.filled);
	char tag[40];
	fprintf(f, "filehint %s track %u\ndesktag %s\n", profile.heard & HEARD_ARCHIVE ? "heard" : "unseen",
		profile.archive_target, there() && desk_tag(tag, sizeof tag) ? tag : "off");
}
