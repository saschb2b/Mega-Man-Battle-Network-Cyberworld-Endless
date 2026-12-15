/* The archive in Lan's HP (docs/game/meta/archive.md). One deposit
 * after the greeting, one optional report at the terminal. The week
 * has neither the program nor a deposit. */
#include "director_home.h"

#include <stdio.h>
#include <string.h>

#include "archive.h"
#include "archive_words.h"
#include "bn6.h"
#include "chips.h"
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
#include "talk.h"

/* A choice encoded in four of the original six pick flags. */
#define ARCHIVE_PICK_FLAG 0x14E4   /* 0x14E4-0x14E9 */
#define ARCHIVE_HEARD_FLAG 0x14EA
#define RELIST_EVERY 120

static struct {
	ArchiveOffers list;
	ArchiveReport news;
	unsigned t;
} A;

static bool there(void) { return !save_slot_weekly(); }

static void clear_flags(void) {
	for (int k = 0; k < ARCHIVE_LISTED; ++k) flag_clear(ARCHIVE_PICK_FLAG + k);
	flag_clear(ARCHIVE_HEARD_FLAG);
}

static void words(void) {
	static TextArchive t;
	static uint8_t out[TEXT_ARCHIVE_MAX];
	char names[ARCHIVE_LISTED][24];
	const char *labels[ARCHIVE_LISTED];
	for (int k = 0; k < A.list.n; ++k) {
		char name[20];
		ArchivePick o = A.list.pick[k];
		chips_name(o.id, name, sizeof name);
		snprintf(names[k], sizeof names[k], "%s %c", name, o.code >= 26 ? '*' : 'A' + o.code);
		labels[k] = names[k];
	}
	ArchiveTalk a = { !(profile.heard & HEARD_ARCHIVE), profile.archive_manual, ARCHIVE_HEARD_FLAG,
		ARCHIVE_PICK_FLAG, archive_kinds(), labels, &A.list, &A.news };
	ta_begin(&t);
	ta_archive(&t, &a);
	int n = ta_build(&t, out);
	if (!lanhp_archive_say(out, n) && emu_debug_on()) fprintf(stderr, "archive: his words did not fit (%d bytes)\n", n);
}

static void relist(bool always) {
	ArchiveOffers now;
	archive_offers(&now);
	if (!always && !memcmp(&now, &A.list, sizeof now)) return;
	A.list = now;
	words();
}

void home_archive_visit(void) {
	memset(&A, 0, sizeof A);
	clear_flags();
	if (!there()) { flag_set(LANHP_ARCHIVE_GONE_FLAG); return; }
	flag_clear(LANHP_ARCHIVE_GONE_FLAG);
	relist(true);
}

void home_archive_collect(void) {
	if (!there() || profile.archive_manual) return;
	A.news = archive_collect(-1);
	if (A.news.sent) profile_save();
	relist(true);
}

ArchiveReport home_archive_report(void) { return A.news; }

void home_archive_resume(ArchiveReport report) {
	if (!there()) return;
	A.news = report;
	clear_flags();
	relist(true);
}

/* Recheck the spare and its reservation. An old offer must not spend
 * food the player was never asked about. */
static void send_one(TextArchive *t, int k) {
	ArchivePick o = A.list.pick[k];
	char name[20];
	chips_name(o.id, name, sizeof name);
	ArchiveSent s = { name, o.code, 0, archive_codes(o.id), 0, false };
	ArchiveOffers now;
	archive_offers(&now);
	if (k >= now.n || now.pick[k].id != o.id || now.pick[k].code != o.code ||
	    (now.pick[k].food && !o.food) || !archive_take_one(o.id, o.code)) s.gone = true;
	else {
		profile_save();
		D.home_saved = false;
		s.left = archive_left(o.id);
		s.kinds = archive_kinds();
	}
	talk_archive(t, ta_archive_sent(t, &s));
}

static void chosen(int action) {
	static TextArchive t;
	ta_begin(&t);
	if (action == ARCHIVE_AUTO) {
		profile.archive_manual = !profile.archive_manual;
		profile_save();
		talk_archive(&t, ta_archive_mode(&t, profile.archive_manual));
	} else if (action == ARCHIVE_ALL) {
		ArchiveReport r = archive_collect(A.list.send);
		if (r.sent) { profile_save(); D.home_saved = false; }
		talk_archive(&t, ta_archive_report(&t, &r));
	} else if (action > 0 && action <= A.list.n) send_one(&t, action - 1);
}

void home_archive_frame(void) {
	if (!home_in_hp() || !there() || talk_busy() || emu_read8(BN6_CHATBOX) || !on_map()) return;
	int action = 0;
	for (int k = 0; k < ARCHIVE_BITS; ++k)
		if (flag_get(ARCHIVE_PICK_FLAG + k)) action |= 1 << k;
	if (action || flag_get(ARCHIVE_HEARD_FLAG)) {
		if (!(profile.heard & HEARD_ARCHIVE)) {
			profile.heard |= HEARD_ARCHIVE;
			if (!action) profile_save();
		}
		if (A.news.sent) home_archive_read();
		A.news = (ArchiveReport){ 0 };
		clear_flags();
		if (action) chosen(action);
		relist(true);
	} else if (++A.t % RELIST_EVERY == 0) relist(false);
}

/* A PET tag above Mr.Prog's antenna, anchored to the displayed camera,
 * clear of the HP box, the place name and the player's conversations. */
void director_draw_archive(void) {
	if (!D.active || !D.home || !D.town || !A.news.sent || !home_in_hp() || director_cover() != COVER_NONE ||
	    director_pick_shown() || director_fork_shown() || director_lab_shown() || director_spar_shown() || director_den_shown()) return;
	uint32_t cam = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CAMERA);
	if (cam < BN6_EWRAM || cam > BN6_EWRAM_END - 80) return;
	int cx = (int32_t)emu_read32(cam + BN6_CAMERA_RENDER_X) >> 16;
	int cy = (int32_t)emu_read32(cam + BN6_CAMERA_RENDER_Y) >> 16;
	int cz = (int32_t)emu_read32(cam + BN6_CAMERA_RENDER_Z) >> 16;
	int x = 120 + HP_FILE_X + HP_FILE_Y - cx - cy;
	int y = 81 + (HP_FILE_Y - HP_FILE_X) / 2 - (cy - cx) / 2 + cz - 45;
	int w = look_caps_width("NEW") + 6;
	if (x < w / 2 + 2 || x > 238 - w / 2 || y < 19 || y > 139) return;
	look_tag(P.core_x + x - w / 2, P.core_y + y, w, 10, "NEW", LOOK_NEW_SHADE);
}

void home_archive_describe(FILE *f) {
	if (!home_in_hp()) return;
	fprintf(f, "archive %s kinds %d pack %d offers %d", flag_get(LANHP_ARCHIVE_GONE_FLAG) ? "none" : "prog",
		archive_kinds(), archive_pack(), A.list.n);
	for (int k = 0; k < A.list.n; ++k) {
		ArchivePick o = A.list.pick[k];
		fprintf(f, " %d%c", o.id, o.code >= 26 ? '*' : 'A' + o.code);
	}
	fprintf(f, "\nfiling %s send %d food %d news %u filled %u\n", profile.archive_manual ? "off" : "on",
		A.list.send, A.list.kept, A.news.sent, A.news.filled);
}
