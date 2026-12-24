/* The sparring HeelNavi in Lan's HP (docs/world/level-design/virus-battler.md,
 * Practice at home; issue #921): there once the player has a BtlrCard of
 * their own (partner_card). Talked to, he opens a screen of ours over the
 * held game (BN6 has none for it): the five Battlers' series a page each,
 * their rounds a row each, and A fights the round under the cursor, BN6's
 * own record in battle mode 6, inside a snapshot of the game
 * (lab_battle_record), so nothing of it stays: no stake, no pot, no prize.
 * The round over, the screen is back with his word and the round's mark,
 * the cursor on the next round after a win. Its picture in spar_draw.c,
 * its words in spar_words.c. */
#include "director_home.h"

#include <stdio.h>
#include <string.h>

#include "battler.h"
#include "bn6.h"
#include "debug.h"
#include "director.h"
#include "director_battler.h"
#include "director_state.h"
#include "emu.h"
#include "flags.h"
#include "lab_battle.h"
#include "lanhp.h"
#include "partner.h"
#include "save.h"
#include "spar_state.h"
#include "spar_words.h"
#include "talk.h"

/* the flag his talk sets to open his screen; the director clears it */
#define SPAR_OPEN_FLAG 0x14DE

SparScreen SS;

static struct {
	bool fighting;    /* a round asked for or on: SS.page's, SS.at's */
	int k, round;     /* ... which */
	uint32_t held_after;   /* the keys held as the screen left, each until let go */
} S;

/* his talk into his archive: his first words while the profile has not heard them */
static void words(void) {
	static TextArchive t;
	static uint8_t out[TEXT_ARCHIVE_MAX];
	ta_begin(&t);
	ta_spar(&t, SPAR_OPEN_FLAG, !(profile.heard & HEARD_SPAR));
	int n = ta_build(&t, out);
	if (!lanhp_spar_say(out, n) && emu_debug_on()) fprintf(stderr, "spar: his words did not fit (%d bytes)\n", n);
}

void home_spar_visit(void) {
	memset(&SS, 0, sizeof SS);
	S.fighting = false;
	for (int k = 0; k < BN6_VB_BATTLERS; ++k)
		for (int r = 0; r < battler_rounds(k + 1) && r < SPAR_ROUNDS_MOST; ++r)
			if (!battler_names(k + 1, r, SS.pair[k][r], sizeof SS.pair[k][r])) snprintf(SS.pair[k][r], sizeof SS.pair[k][r], "?");
	flag_clear(SPAR_OPEN_FLAG);
	if (partner_card()) flag_clear(LANHP_SPAR_GONE_FLAG);
	else flag_set(LANHP_SPAR_GONE_FLAG);
	words();
}

static void open(int say) {
	SS.up = true;
	SS.t = 0;
	SS.was = ~0u;   /* (a key held as it opens counts once let go) */
	SS.say = say;
	SS.rest = 0;
}

static void shut(void) {
	SS.up = false;
	S.held_after = ~0u;
}

/* the cursor's round on the page shown kept in its rows */
static void scroll(void) {
	int k = SS.page, n = battler_rounds(k + 1);
	if (SS.at[k] >= n) SS.at[k] = n - 1;
	if (SS.at[k] < SS.top[k]) SS.top[k] = SS.at[k];
	if (SS.at[k] >= SS.top[k] + SPAR_ROWS) SS.top[k] = SS.at[k] - SPAR_ROWS + 1;
}

/* A on a round: the screen gone, the round asked for inside a snapshot */
static void fight(void) {
	S.k = SS.page;
	S.round = SS.at[S.k];
	S.fighting = true;
	shut();
	lab_battle_record(battler_record(S.k + 1, S.round));
	if (emu_debug_on()) fprintf(stderr, "spar: Battler %d's round %d, record %08x\n", S.k + 1, S.round + 1, battler_record(S.k + 1, S.round));
}

/* the round over: its mark, his word, the cursor on the next after a win, the screen again */
static void round_over(void) {
	int result = lab_battle_record_result(), rounds = battler_rounds(S.k + 1);
	S.fighting = false;
	SS.mark[S.k][S.round] = (uint8_t)result;
	SS.page = S.k;
	SS.said_round = S.round + 1;
	if (result == BN6_RESULT_WON && S.round + 1 < rounds) {
		SS.at[S.k] = S.round + 1;
		scroll();
	}
	open(result == BN6_RESULT_WON ? S.round + 1 < rounds ? SPAR_SAY_WON : SPAR_SAY_SERIES
		: result == BN6_RESULT_DRAW ? SPAR_SAY_DRAW : SPAR_SAY_LOST);
}

void home_spar_frame(void) {
	if (!home_in_hp()) return;
	if (S.fighting) {
		if (!lab_battle_on()) round_over();
		return;
	}
	if (!flag_get(SPAR_OPEN_FLAG) || talk_busy() || emu_read8(BN6_CHATBOX) || !on_map()) return;
	flag_clear(SPAR_OPEN_FLAG);
	if (!(profile.heard & HEARD_SPAR)) {
		profile.heard |= HEARD_SPAR;
		profile_save();
		words();   /* (a box, from the next talk on) */
	}
	open(SPAR_SAY_HELLO);
}

bool director_spar_shown(void) { return SS.up; }

bool spar_ready(void) { return SS.t + 1 >= SPAR_SEEN && SS.rest >= SPAR_REST; }

void director_spar_keys(uint32_t keys) {
	if (!SS.up) return;
	bool ready = spar_ready();   /* (as the cursor showed it the frame before) */
	++SS.t;
	uint32_t now = keys & ~SS.was;
	SS.was = keys;
	SS.rest = keys & KEY_A ? 0 : SS.rest + 1;
	if (SS.t < SPAR_LOCK) return;
	int k = SS.page, n = battler_rounds(k + 1);
	if (now & KEY_UP) SS.at[k] = (SS.at[k] + n - 1) % n;
	else if (now & KEY_DOWN) SS.at[k] = (SS.at[k] + 1) % n;
	else if (now & (KEY_LEFT | KEY_L)) SS.page = (k + BN6_VB_BATTLERS - 1) % BN6_VB_BATTLERS;
	else if (now & (KEY_RIGHT | KEY_R)) SS.page = (k + 1) % BN6_VB_BATTLERS;
	else if ((now & KEY_A) && ready) { fight(); return; }
	else if (now & KEY_B) { shut(); return; }
	scroll();
}

uint32_t director_spar_after(uint32_t keys) {
	if (SS.up) return 0;
	S.held_after &= keys;
	return keys & ~S.held_after;
}

void director_spar_shut(void) {
	SS.up = false;
	S.fighting = false;
}

void home_spar_describe(FILE *f) {
	if (!home_in_hp()) return;
	fprintf(f, "spar %s\n", SS.up ? "screen" : S.fighting ? "fighting" : flag_get(LANHP_SPAR_GONE_FLAG) ? "none" : "heel");
	if (SS.up) {
		int k = SS.page, r = SS.at[k];
		const char *mark = spar_mark(SS.mark[k][r]);
		static const char *const says[] = { "hello", "won", "series", "lost", "draw" };
		fprintf(f, "sparpage %d\nsparat %d/%d\nsparmark %s\nsparsays %s\n", k + 1, r + 1, battler_rounds(k + 1), *mark ? mark : "none", says[SS.say % 5]);
	}
	if (S.fighting && !on_map()) battler_round_describe(f);
}
