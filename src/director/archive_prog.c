/* The chip archive's Mr.Prog in Lan's HP (docs/game/meta/archive.md, issue
 * #918): he takes a spare chip (a copy past MegaMan's folders') in a code
 * the archive lacks, the Pack one copy less and the profile's archive one
 * code more, and the run is saved again with it gone. His course at home,
 * beside the Lab keeper's (director_home.h). */
#include "director_home.h"

#include <stdio.h>

#include "archive.h"
#include "archive_words.h"
#include "bn6.h"
#include "chips.h"
#include "debug.h"
#include "director_state.h"
#include "emu.h"
#include "flags.h"
#include "gamecall.h"
#include "lanhp.h"
#include "meta.h"
#include "pack_spares.h"
#include "save.h"
#include "talk.h"

/* the flags his picks set (+ the chip's place in his list), and the one
 * his first words end with */
#define ARCHIVE_PICK_FLAG 0x14E4   /* 0x14E4-0x14E9 */
#define ARCHIVE_HEARD_FLAG 0x14EA
#define RELIST_EVERY 120           /* frames between looks at the Pack for his list */

typedef struct { uint16_t id; uint8_t code, left; } Offer;

static struct {
	Offer offer[ARCHIVE_LISTED];
	int n;
	unsigned t;
} A;

static bool there(void) { return !save_slot_weekly(); }

/* (an offer before another: the kind nearer whole, then the lower id) */
static bool before(Offer a, Offer b) { return a.left != b.left ? a.left < b.left : a.id < b.id; }

/* the spares the archive lacks, the kinds nearest whole first, into `out`: how many */
static int offers(Offer *out) {
	int n = 0;
	for (int id = 1; id < META_LIBRARY_IDS; ++id) {
		const uint8_t *rec = chips_record(id);
		for (int s = 0; rec && s < 4; ++s) {
			/* (the Pack first, a few reads: the chip's own details only for a spare) */
			int code = rec[BN6_CHIP_CODES + s];
			if (code > 26 || !pack_spare((unsigned)id, (unsigned)code) || !archive_lacks(id, code)) continue;
			Offer o = { (uint16_t)id, (uint8_t)code, (uint8_t)archive_left(id) };
			int k;
			if (n < ARCHIVE_LISTED) k = n++;
			else if (before(o, out[ARCHIVE_LISTED - 1])) k = ARCHIVE_LISTED - 1;
			else continue;
			for (; k > 0 && before(o, out[k - 1]); --k) out[k] = out[k - 1];
			out[k] = o;
		}
	}
	return n;
}

static void clear_flags(void) {
	for (int k = 0; k < ARCHIVE_LISTED; ++k) flag_clear(ARCHIVE_PICK_FLAG + k);
	flag_clear(ARCHIVE_HEARD_FLAG);
}

/* his talk into his archive, from the list as it stands */
static void words(void) {
	static TextArchive t;
	static uint8_t out[TEXT_ARCHIVE_MAX];
	char names[ARCHIVE_LISTED][24];
	const char *labels[ARCHIVE_LISTED];
	for (int k = 0; k < A.n; ++k) {
		char name[20];
		chips_name(A.offer[k].id, name, sizeof name);
		snprintf(names[k], sizeof names[k], "%s %c", name, A.offer[k].code >= 26 ? '*' : 'A' + A.offer[k].code);
		labels[k] = names[k];
	}
	ArchiveTalk a = { !(profile.heard & HEARD_ARCHIVE), ARCHIVE_HEARD_FLAG, ARCHIVE_PICK_FLAG, archive_kinds(), labels, A.n };
	ta_begin(&t);
	ta_archive(&t, &a);
	int n = ta_build(&t, out);
	if (!lanhp_archive_say(out, n) && emu_debug_on()) fprintf(stderr, "archive: his words did not fit (%d bytes)\n", n);
}

/* the list looked at again: his words written where it changed */
static void relist(bool always) {
	Offer now[ARCHIVE_LISTED];
	int n = offers(now);
	if (n > ARCHIVE_LISTED) n = ARCHIVE_LISTED;
	bool same = n == A.n;
	for (int k = 0; same && k < n; ++k) same = now[k].id == A.offer[k].id && now[k].code == A.offer[k].code && now[k].left == A.offer[k].left;
	if (same && !always) return;
	for (int k = 0; k < n; ++k) A.offer[k] = now[k];
	A.n = n;
	words();
}

void home_archive_visit(void) {
	A.n = 0;
	A.t = 0;
	clear_flags();
	if (there()) flag_clear(LANHP_ARCHIVE_GONE_FLAG);
	else flag_set(LANHP_ARCHIVE_GONE_FLAG);
	relist(true);
}

/* the chip at his list's place `k` sent, and his word on it */
static void send(int k) {
	static TextArchive t;
	Offer o = A.offer[k];
	char name[20];
	chips_name(o.id, name, sizeof name);
	ArchiveSent s = { name, o.code, 0, archive_codes(o.id), 0, false };
	/* (BN6's PET may have put it in a folder since the list was written) */
	if (!pack_spare(o.id, o.code) || !archive_lacks(o.id, o.code)) s.gone = true;
	else {
		game_call_ret(BN6_TAKE_CHIPS, o.id, o.code, 1, NULL);
		archive_send(o.id, o.code);
		profile_save();
		/* (the run saved again with the chip gone, as the archive keeps its code) */
		D.home_saved = false;
		s.left = archive_left(o.id);
		s.kinds = archive_kinds();
		if (emu_debug_on()) fprintf(stderr, "archive: sent %d %d, %d codes left, %d kinds\n", o.id, o.code, s.left, s.kinds);
	}
	ta_begin(&t);
	talk_archive(&t, ta_archive_sent(&t, &s));
}

void home_archive_frame(void) {
	if (!home_in_hp() || !there()) return;
	if (talk_busy() || emu_read8(BN6_CHATBOX) || !on_map()) return;
	if (flag_get(ARCHIVE_HEARD_FLAG)) {
		flag_clear(ARCHIVE_HEARD_FLAG);
		profile.heard |= HEARD_ARCHIVE;
		profile_save();
		words();   /* (a box, from the next talk on) */
	}
	for (int k = 0; k < A.n; ++k) {
		if (!flag_get(ARCHIVE_PICK_FLAG + k)) continue;
		clear_flags();
		send(k);
		relist(true);
		return;
	}
	if (++A.t % RELIST_EVERY == 0) relist(false);
}

void home_archive_describe(FILE *f) {
	if (!home_in_hp()) return;
	fprintf(f, "archive %s kinds %d pack %d offers %d", flag_get(LANHP_ARCHIVE_GONE_FLAG) ? "none" : "prog", archive_kinds(), archive_pack(), A.n);
	for (int k = 0; k < A.n; ++k) fprintf(f, " %d%c", A.offer[k].id, A.offer[k].code >= 26 ? '*' : 'A' + A.offer[k].code);
	fputc('\n', f);
}
