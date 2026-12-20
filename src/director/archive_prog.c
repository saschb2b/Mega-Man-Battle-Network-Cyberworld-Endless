/* The archive in Lan's HP (docs/game/meta/archive.md). One deposit
 * after the greeting, one optional report at the terminal. The week
 * has neither the program nor a deposit. */
#include "director_home.h"

#include <stdio.h>
#include <string.h>

#include "archive.h"
#include "archive_screen.h"
#include "bn6.h"
#include "bn6_chips.h"
#include "chips.h"
#include "text.h"
#include "debug.h"
#include "director.h"
#include "director_save.h"
#include "director_state.h"
#include "emu.h"
#include "flags.h"
#include "hp_garden.h"
#include "lanhp.h"
#include "pet_look.h"
#include "platform.h"
#include "save.h"
#include "script_kit.h"
#include "talk.h"

/* Either the terminal or its keeper opens the same screen. */
#define ARCHIVE_HEARD_FLAG 0x14EA
#define RELIST_EVERY 120

static struct {
	ArchiveBatch list;
	ArchiveReport news;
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
	if (!home_in_hp() || !there() || talk_busy() || emu_read8(BN6_CHATBOX) || !on_map()) return;
	if (flag_get(ARCHIVE_HEARD_FLAG)) {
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
		char name[24];
		chips_name(id, name, sizeof name);
		int left = archive_left(id), total = archive_codes(id);
		if (left) snprintf(tag, size, "%s %d/%d", name, total - left, total);
		else snprintf(tag, size, "%s DONE", name);
	} else if (A.news.sent) snprintf(tag, size, "FILED +%d", A.news.sent);
	else if (A.list.count) snprintf(tag, size, "SEND %d", A.list.count);
	else return false;
	return true;
}

/* A PET tag above Mr.Prog's antenna, anchored to the displayed camera,
 * clear of the HP box, the place name and the player's conversations. */
void director_draw_archive(void) {
	if (!D.active || !home_in_hp() || !there() || director_cover() != COVER_NONE || talk_busy() || emu_read8(BN6_CHATBOX) ||
	    director_pick_shown() || director_fork_shown() || director_lab_shown() || director_spar_shown() || director_den_shown()) return;
	char tag[40];
	if (!desk_tag(tag, sizeof tag)) return;
	uint32_t cam = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CAMERA);
	if (cam < BN6_EWRAM || cam > BN6_EWRAM_END - 80) return;
	int cx = (int32_t)emu_read32(cam + BN6_CAMERA_RENDER_X) >> 16;
	int cy = (int32_t)emu_read32(cam + BN6_CAMERA_RENDER_Y) >> 16;
	int cz = (int32_t)emu_read32(cam + BN6_CAMERA_RENDER_Z) >> 16;
	int x = 120 + HP_FILE_X + HP_FILE_Y - cx - cy;
	int y = 81 + (HP_FILE_Y - HP_FILE_X) / 2 - (cy - cx) / 2 + cz - 45;
	int w = look_caps_width(tag) + 6;
	if (x < w / 2 + 2 || x > 238 - w / 2 || y < 19 || y > 139) return;
	look_tag(P.core_x + x - w / 2, P.core_y + y, w, 10, tag, LOOK_NEW_SHADE);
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
