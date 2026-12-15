/* One report for the trip. The lab's program saves his news for a visit
 * to the terminal so MegaMan can walk straight to the next act. */
#include "archive_words.h"

#include <stdio.h>
#include "archive.h"
#include "chips.h"
#include "data.h"
#include "partner.h"
#include "script_kit.h"

static void count(char *s, size_t n, int kinds) {
	int next = archive_next_step(kinds);
	if (next == ARCHIVE_STEP_1) snprintf(s, n, "%d KIND%s FILED!\n%d TO GO FOR A\nCHIP FROM THE LAB!", kinds, kinds == 1 ? "" : "S", next - kinds);
	else if (next) snprintf(s, n, "%d KINDS FILED!\n%d MORE FOR A\n%d-CHIP PACK!", kinds, next - kinds, archive_pack_of(next));
	else snprintf(s, n, "%d KINDS FILED!\nA 3-CHIP PACK FOR\nYOUR NEXT DIVE!", kinds);
}

static void food(TextArchive *t, int ai, int kept, bool *first) {
	char s[64], name[20];
	enemy_name(partner_id(ai, PET_V1), name, sizeof name);
	snprintf(s, sizeof s, "I'LL SAVE %d CHIP%s FOR %s!", kept, kept == 1 ? "" : "S", name);
	ta_pages(t, s, FACE_PROG, first);
}

static void report(TextArchive *t, const ArchiveReport *r, bool *first) {
	char s[110];
	int pack = archive_pack_of(r->kinds);
	if (pack > archive_pack_of(r->kinds - r->filled)) {
		snprintf(s, sizeof s, pack == 1 ? "WE DID IT! A GIFT CHIP FOR YOUR NEXT DIVE!" :
			"WE DID IT! YOUR NEXT PACK HAS %d CHIPS!", pack);
		ta_pages(t, s, FACE_PROG, first);
	}
	if (r->kept && partner_family(r->family)) {
		char name[20];
		enemy_name(partner_id(r->family, PET_V1), name, sizeof name);
		snprintf(s, sizeof s, "%d NEW CODE%s!\n%d CHIP%s KEPT FOR\n%s!", r->sent, r->sent == 1 ? "" : "S",
			r->kept, r->kept == 1 ? "" : "S", name);
	} else snprintf(s, sizeof s, "%d NEW CODE%s FOR THE LAB!", r->sent, r->sent == 1 ? "" : "S");
	ta_pages(t, s, FACE_PROG, first);
	if (r->filled) {
		char a[20], b[20];
		chips_name(r->name[0], a, sizeof a);
		if (r->filled > 1) chips_name(r->name[1], b, sizeof b);
		if (r->filled == 1) snprintf(s, sizeof s, "%s! THAT'S EVERY CODE!", a);
		else if (r->filled == 2) snprintf(s, sizeof s, "EVERY CODE FOR %s AND %s!", a, b);
		else snprintf(s, sizeof s, "ALL CODES FOR\n%s,%s\nAND %d MORE!", a, b, r->filled - 2);
		ta_pages(t, s, FACE_PROG, first);
	}
	count(s, sizeof s, r->kinds);
	ta_pages(t, s, FACE_PROG, first);
}

int ta_archive_report(TextArchive *t, const ArchiveReport *r) {
	if (!r->sent) return ta_talk(t, "OH! THE PACK'S CHANGED! LET ME CHECK AGAIN.", FACE_PROG);
	int i = ta_script(t);
	bool first = true;
	report(t, r, &first);
	ta_end(t);
	return i;
}

int ta_archive_mode(TextArchive *t, bool manual) {
	return ta_talk(t, manual ? "I'LL WAIT FOR YOU TO PICK WHAT TO SEND!" : "GOT IT! I'LL FILE YOUR SPARES WHEN YOU GET HOME!", FACE_PROG);
}

static void options(TextArchive *t, const char *const *labels, int *to, int n, int back) {
	ta_clear(t);
	ta_options(t, labels, n);
	ta_choose(t, to, n, back);
}

static void action(TextArchive *t, int flag, int value) {
	for (int bit = 0; bit < ARCHIVE_BITS; ++bit)
		if (value & (1 << bit)) ta_flag_set(t, flag + bit);
	ta_end(t);
}

/* Indexes relative to the talk's beginning. The chip list comes last. */
enum { MENU = 1, CHECK_ALL, MODE, BYE, SEND, TOGGLE, CHIPS };

static void main_menu(TextArchive *t, const ArchiveTalk *a, int i) {
	const ArchiveOffers *o = a->offers;
	char all[24];
	snprintf(all, sizeof all, "Send all (%d)", o->send);
	const char *shown[3];
	int to[3], n = 0;
	if (o->n) { shown[n] = "Pick a chip"; to[n++] = i + CHIPS; }
	if (o->send) { shown[n] = all; to[n++] = i + CHECK_ALL; }
	shown[n] = a->manual ? "Auto: OFF" : "Auto: ON";
	to[n++] = i + MODE;
	if (!o->n) { shown[n] = "Bye"; to[n++] = i + BYE; }
	ta_script(t);
	options(t, shown, to, n, i + BYE);
}

static void choices(TextArchive *t, const ArchiveTalk *a, int i) {
	const ArchiveOffers *o = a->offers;
	char s[90];
	ta_script(t);
	snprintf(s, sizeof s, "SEND %d SPARE CHIP%s TO THE LAB?", o->send, o->send == 1 ? "" : "S");
	ta_page(t, FACE_PROG, s, false);
	options(t, (const char *[]){ "Send all", "Go back" }, (int[]){ i + SEND, i + MENU }, 2, i + MENU);
	ta_script(t);
	ta_page(t, FACE_PROG, "FILE SPARE CHIPS\nAFTER EACH GUARDIAN?", false);
	int toggle = i + TOGGLE, back = i + MENU;
	options(t, (const char *[]){ "Auto on", "Auto off" }, (int[]){ a->manual ? toggle : back, a->manual ? back : toggle }, 2, back);
	ta_say(t, FACE_PROG, "DIVE SAFE!");
	ta_script(t);
	action(t, a->pick, ARCHIVE_ALL);
	ta_script(t);
	action(t, a->pick, ARCHIVE_AUTO);
}

/* The familiar list, two chips per page. A chip reserved for the den
 * takes a deliberate second choice and defaults to staying in the Pack. */
static void singles(TextArchive *t, const ArchiveTalk *a, int i) {
	int n = a->offers->n, boxes = (n + 1) / 2, pick = i + CHIPS + boxes;
	for (int b = 0; b < boxes; ++b) {
		ta_script(t);
		const char *shown[3];
		int to[3], k = 0;
		for (int j = 2 * b; j < n && j < 2 * b + 2; ++j) { shown[k] = a->labels[j]; to[k++] = pick + j; }
		if (boxes > 1) { shown[k] = b + 1 < boxes ? "More..." : "Back"; to[k++] = b + 1 < boxes ? i + CHIPS + b + 1 : i + MENU; }
		options(t, shown, to, k, i + MENU);
	}
	int confirm = pick + n;
	for (int k = 0; k < n; ++k) {
		ta_script(t);
		if (!a->offers->pick[k].food) { action(t, a->pick, k + 1); continue; }
		ta_page(t, FACE_PROG, "THAT ONE'S YOUR PARTNER'S FOOD!", false);
		options(t, (const char *[]){ "Keep it", "Send it" }, (int[]){ i + MENU, confirm++ }, 2, i + MENU);
	}
	for (int k = 0; k < n; ++k) {
		if (!a->offers->pick[k].food) continue;
		ta_script(t);
		action(t, a->pick, k + 1);
	}
}

int ta_archive(TextArchive *t, const ArchiveTalk *a) {
	int i = ta_script(t);
	bool first = true;
	if (a->report->sent) report(t, a->report, &first);
	else {
		if (a->first) ta_pages(t, "HELLO,HELLO! I FILE CHIP DATA FOR DR.HIKARI!|"
			"SEND EVERY CODE OF A CHIP TO FILE IT!", FACE_PROG, &first);
		char s[72];
		count(s, sizeof s, a->kinds);
		ta_pages(t, s, FACE_PROG, &first);
		if (a->offers->kept) food(t, partner_run()->active, a->offers->kept, &first);
		if (!a->offers->n) ta_page(t, FACE_PROG, "NO NEW CODES FOR ME TODAY!", false);
	}
	if (a->first || a->report->sent) ta_flag_set(t, a->heard);
	ta_jump(t, i + MENU);
	main_menu(t, a, i);
	choices(t, a, i);
	singles(t, a, i);
	return i;
}

int ta_archive_sent(TextArchive *t, const ArchiveSent *s) {
	char w[200];
	char code = s->code >= 26 ? '*' : (char)('A' + s->code);
	if (s->gone) snprintf(w, sizeof w, "OH! CHECK %s %c IN YOUR PACK!", s->name, code);
	else if (s->left)
		snprintf(w, sizeof w, "%s %c,RECEIVED!|%s: %d OF %d CODES! %d TO GO!", s->name, code, s->name, s->codes - s->left, s->codes, s->left);
	else {
		int pack = archive_pack_of(s->kinds), before = archive_pack_of(s->kinds - 1);
		int at = snprintf(w, sizeof w, "%s %c,RECEIVED!|EVERY CODE! %s IS ARCHIVED! THAT'S %d KIND%s!",
			s->name, code, s->name, s->kinds, s->kinds == 1 ? "" : "S");
		if (pack > before && at > 0 && (size_t)at < sizeof w)
			snprintf(w + at, sizeof w - (size_t)at, pack == 1 ? "|WE DID IT! A GIFT CHIP FOR YOUR NEXT DIVE!" : "|WE DID IT! YOUR NEXT PACK HAS %d CHIPS!", pack);
	}
	return ta_talk(t, w, FACE_PROG);
}
