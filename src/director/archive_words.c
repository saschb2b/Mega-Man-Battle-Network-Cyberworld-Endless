/* The chip archive's Mr.Prog's words (archive_words.h): a Mr.Prog of Dad's
 * lab, capitals and cheer, the archive and its gift in a box each. */
#include "archive_words.h"

#include <stdio.h>

#include "archive.h"
#include "script_kit.h"

/* the archive's count and the next dive's gift, two boxes */
static void count(char *s, size_t n, int kinds) {
	int pack = archive_pack_of(kinds);
	if (!pack) snprintf(s, n, "ARCHIVED: %d KINDS!|%d MORE,AND A DIVE'S FIRST GIFT COMES FROM HERE!", kinds, archive_next_step(kinds) - kinds);
	else snprintf(s, n, "ARCHIVED: %d KINDS!|A DIVE'S FIRST GIFT IS %d CHIP%s FROM HERE!", kinds, pack, pack > 1 ? "S" : "");
}

/* the chips to send, two a box, More... going on, Back to the first; each
 * from script `pick` on, B to `bye` */
static void menu(TextArchive *t, const char *const *labels, int n, int pick, int bye) {
	int boxes = (n + 1) / 2, box = ta_script(t);
	for (int b = 0; b < boxes; ++b) {
		if (b) ta_script(t);
		ta_mugshot(t, FACE_PROG);
		ta_clear(t);
		const char *shown[3];
		int to[3], k = 0;
		for (int i = 2 * b; i < n && i < 2 * b + 2; ++i) { shown[k] = labels[i]; to[k++] = pick + i; }
		if (boxes > 1) { shown[k] = b + 1 < boxes ? "More..." : "Back"; to[k++] = b + 1 < boxes ? box + b + 1 : box; }
		ta_options(t, shown, k);
		ta_choose(t, to, k, bye);
	}
}

int ta_archive(TextArchive *t, const ArchiveTalk *a) {
	int i = ta_script(t);
	bool open = true;
	if (a->first) {
		ta_pages(t, "HELLO,HELLO! I'M DR.HIKARI'S ARCHIVE PROGRAM!|"
			"A DIVE'S CHIPS VANISH WHEN IT ENDS.|THE LAB KEEPS THEIR DATA,THOUGH!|"
			"SEND A SPARE CHIP IN EVERY CODE IT HAS!|THEN IT'S ARCHIVED FOR GOOD!",
			FACE_PROG, &open);
		ta_flag_set(t, a->heard);
	} else ta_pages(t, "HELLO! CHIP DATA FOR THE LAB?", FACE_PROG, &open);
	char s[96];
	count(s, sizeof s, a->kinds);
	ta_pages(t, s, FACE_PROG, &open);
	if (!a->n) {
		ta_page(t, FACE_PROG, "NO SPARE CHIPS THE ARCHIVE LACKS! COME BACK WITH MORE!", false);
		ta_end(t);
		return i;
	}
	ta_page(t, FACE_PROG, "WHICH ONE?", false);
	/* (the menu's boxes follow: (n + 1) / 2 of them, the picks after, B last) */
	int boxes = (a->n + 1) / 2;
	ta_jump(t, i + 1);
	menu(t, a->labels, a->n, i + 1 + boxes, i + 1 + boxes + a->n);
	for (int k = 0; k < a->n; ++k) {
		ta_script(t);
		ta_flag_set(t, a->pick + k);
		ta_end(t);
	}
	ta_say(t, FACE_PROG, "SEE YOU! DIVE SAFE!");
	return i;
}

int ta_archive_sent(TextArchive *t, const ArchiveSent *s) {
	char w[200];
	char code = s->code >= 26 ? '*' : (char)('A' + s->code);
	if (s->gone) snprintf(w, sizeof w, "OH NO! %s %c IS IN A FOLDER NOW!", s->name, code);
	else if (s->left)
		snprintf(w, sizeof w, "%s %c,RECEIVED!|%s: %d OF %d CODES! %d TO GO!", s->name, code, s->name, s->codes - s->left, s->codes, s->left);
	else {
		int pack = archive_pack_of(s->kinds), before = archive_pack_of(s->kinds - 1);
		int at = snprintf(w, sizeof w, "%s %c,RECEIVED!|EVERY CODE! %s IS ARCHIVED! THAT'S %d KINDS!", s->name, code, s->name, s->kinds);
		if (pack > before && at > 0 && (size_t)at < sizeof w)
			snprintf(w + at, sizeof w - (size_t)at, pack == 1 ? "|A DIVE'S FIRST GIFT IS FROM HERE NOW!" : "|A DIVE'S FIRST GIFT IS %d CHIPS NOW!", pack);
	}
	return ta_talk(t, w, FACE_PROG);
}
