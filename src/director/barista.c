/* Cafe Shift. Alternate regulars with passing customers. One ticket
 * at a time, no clock, and a change to the cup never costs a chip. */
#include "barista.h"

#include "audio.h"
#include "cafe_game.h"
#include "emu.h"
#include "friend_words.h"

static Barista bar;

const Barista *barista_view(void) { return &bar; }
int barista_result(void) { return bar.serve >= BREW_SERVE ? WON : PLAYING; }

static void walk_in(Barista *order, unsigned beat) {
	static const int faces[] = { FACE_PROG, FACE_TECH, FACE_HEEL };
	static const char *const names[] = { "Mr.Prog", "GirlNavi", "HeelNavi" };
	int i = beat % 3;
	order->face = faces[i];
	order->name = names[i];
	for (int k = 0; k < BREW_STEPS; ++k) {
		beat /= BREW_OPTIONS;
		order->want[k] = beat % BREW_OPTIONS;
	}
}

/* The customer speaks before play. Both the chat and the order slip
 * use the same moment at the counter, however long the player reads. */
Barista barista_ticket(int round, unsigned beat) {
	static const int usual[FRIEND_COUNT][2][BREW_STEPS] = {
		[FRIEND_ROLL]  = { { 1, 1, 1, 2 }, { 2, 1, 1, 2 } },
		[FRIEND_GUTS]  = { { 0, 0, 0, 0 }, { 0, 1, 2, 0 } },
		[FRIEND_GLIDE] = { { 2, 2, 0, 1 }, { 2, 2, 0, 2 } },
		[FRIEND_MICK]  = { { 1, 0, 2, 0 }, { 1, 1, 2, 0 } },
		[FRIEND_TAB]   = { { 0, 2, 1, 1 }, { 2, 2, 1, 1 } },
	};
	int who = round % 2 ? -1 : friend_seated(round / 2 % FRIEND_SEATS);
	Barista order = { .guest = who };
	if (who >= 0) {
		order.refill = round / 2 >= FRIEND_SEATS;
		order.face = friend_face(who);
		order.name = friend_name(who);
		for (int i = 0; i < BREW_STEPS; ++i) order.want[i] = usual[who][order.refill][i];
	} else walk_in(&order, beat);
	for (int i = 0; i < BREW_STEPS; ++i) order.cup[i] = -1;
	return order;
}

void barista_start(int round, unsigned beat) {
	bar = barista_ticket(round, beat);
}

static void stage(int step) {
	bar.step = step;
	bar.choice = step < BREW_STEPS && bar.cup[step] >= 0 ? bar.cup[step] : 0;
	bar.pour = 0;
	bar.reach = 0;
}

static void check(void) {
	for (int i = 0; i < BREW_STEPS; ++i) {
		if (bar.cup[i] == bar.want[i]) continue;
		stage(i);
		bar.fix = 1;
		audio_sfx(SFX_CANCEL);
		return;
	}
	bar.serve = 1;
	audio_sfx(SFX_CONFIRM);
}

static void next(void) {
	int i = bar.step + 1;
	while (i < BREW_STEPS && bar.cup[i] >= 0) ++i;
	stage(i);
}

void barista_keys(uint32_t press) {
	if (bar.reach) --bar.reach;
	if (bar.serve) {
		if (++bar.serve == BREW_REACT) audio_sfx(SFX_SELECT);
		return;
	}
	if (bar.pour) {
		if (++bar.pour >= BREW_POUR || press) next();
		else return;
	}
	if ((press & KEY_UP) && bar.step) {
		stage(bar.step - 1);
		bar.reach = 10;
		bar.fix = 0;
		audio_sfx(SFX_CURSOR);
		return;
	}
	if (bar.step == BREW_STEPS) {
		if (press & KEY_A) check();
		return;
	}
	if (press & (KEY_LEFT | KEY_RIGHT)) {
		int d = press & KEY_LEFT ? BREW_OPTIONS - 1 : 1;
		bar.choice = (bar.choice + d) % BREW_OPTIONS;
		bar.reach = 10;
		audio_sfx(SFX_CURSOR);
	}
	if (!(press & KEY_A)) return;
	bar.cup[bar.step] = bar.choice;
	bar.fix = 0;
	bar.pour = 1;
	audio_sfx(bar.step == BREW_BASE || bar.choice ? SFX_CHIP_SELECT : SFX_SELECT);
}

void barista_describe(FILE *f) {
	fprintf(f, "brew step %d cup ", bar.step);
	for (int i = 0; i < BREW_STEPS; ++i) fputc(bar.cup[i] < 0 ? '-' : '0' + bar.cup[i], f);
	fputs(" want ", f);
	for (int i = 0; i < BREW_STEPS; ++i) fputc('0' + bar.want[i], f);
	fprintf(f, " choice %d fix %d pour %d serve %d customer %d refill %d\n",
		bar.choice, bar.fix, bar.pour, bar.serve, bar.guest, bar.refill);
}
