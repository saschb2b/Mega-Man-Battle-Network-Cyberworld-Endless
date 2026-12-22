/* Guts Quake. The song is the metronome, so nothing beeps the beat out.
 * Dodge all five blows to win. No clock, HP or award hangs on it. */
#include "guts_quake.h"

#include <stdlib.h>

#include "audio.h"
#include "bn4_battle.h"
#include "cafe_game.h"
#include "emu.h"
#include "jukebox_text.h"

/* The song's first beat sounds 14 frames in. Within SLACK the picture
 * runs on by itself. Beyond it a frame is held, or the ones a slow device
 * missed are skipped. */
enum { LEAD = 195, SLACK = 3 * QUAKE_FRAME, BREAK = 12 * QUAKE_FRAME };

static GutsQuake Q;

const GutsQuake *guts_quake_view(void) { return &Q; }
int guts_quake_time(void) { return Q.clock - Q.at; }
int guts_quake_result(void) { return !Q.over ? PLAYING : Q.hits ? MISSED : WON; }

int guts_quake_height(int time) {
	int t = time - QUAKE_BAM, span = QUAKE_CRASH - QUAKE_BAM;
	return t <= 0 ? QUAKE_ABOVE : t >= span ? 0 : QUAKE_ABOVE - QUAKE_ABOVE * t / span * t / span;
}

int guts_quake_crowd(void) {
	/* His stands swap two sets of colours every ten frames. */
	bool cheer = Q.over || (Q.judge == QUAKE_DODGE && guts_quake_time() >= QUAKE_CRASH);
	int beat = (Q.clock + QUAKE_BAR) * (cheer ? 2 : 1) % QUAKE_BEAT;
	return beat < QUAKE_BEAT / 2 ? 0 : 10;
}

/* One step from where MegaMan actually is, even after a miss.
 * Each bit chooses an exit from the middle on a trip out and back. */
static int safe_lane(void) {
	static const unsigned patterns[] = { 2, 5, 1, 6, 3, 4, 0, 7 };
	if (Q.lane != 1) return 1;
	return patterns[Q.round % 8] & (1u << (Q.blow / 2)) ? 2 : 0;
}

static void ready(void) {
	Q.target = Q.lane;
	Q.safe = safe_lane();
	Q.judge = QUAKE_WAIT;
	Q.tapped = Q.way = Q.struck = 0;
}

/* The next bar line with time for a READY and a GO */
static void count_in(void) { Q.at = (Q.clock + 2 * QUAKE_BEAT + QUAKE_BAR - 1) / QUAKE_BAR * QUAKE_BAR; }

void guts_quake_start(int round) {
	Q = (GutsQuake){ .round = round, .lane = 1, .clock = -LEAD, .before = -LEAD };
	ready();
}

/* How far to move on this frame. A song that has run a BREAK ahead went on
 * under Options, so the blow starts over on a new bar line. One that far
 * behind has stalled, and the bout goes on without it. */
static int follow(void) {
	int song = audio_theme_frame();
	int ahead = song * QUAKE_FRAME - LEAD - Q.clock - QUAKE_FRAME;
	if (ahead <= -BREAK) Q.alone = true;
	if (song < 0 || Q.alone) return QUAKE_FRAME;
	if (ahead >= BREAK) {
		Q.clock += ahead;
		if (Q.on) {
			Q.hits &= ~(1u << Q.blow);
			Q.sharp &= ~(1u << Q.blow);
			ready();
			count_in();
		}
		return QUAKE_FRAME;
	}
	Q.waited = !Q.waited && ahead < -SLACK;
	return Q.waited ? 0 : ahead > SLACK ? QUAKE_FRAME + ahead : QUAKE_FRAME;
}

void guts_quake_tick(void) {
	int step = Q.over ? QUAKE_FRAME : follow();
	if (Q.over) ++Q.over;
	Q.before = Q.clock;
	Q.clock += step;
}

static bool reached(int mark) { return Q.before - Q.at < mark && Q.clock - Q.at >= mark; }

/* A fresh tap commits the attempt. Holding through the count or drumming
 * both directions cannot answer the next blow. */
static void step(int t, uint32_t keys, uint32_t press) {
	uint32_t ways = KEY_LEFT | KEY_RIGHT;
	if (t > QUAKE_STEP + QUAKE_GRACE) Q.judge = QUAKE_LATE;
	else if (!(press & ways)) return;
	else if (t < QUAKE_STEP - QUAKE_GRACE) Q.judge = QUAKE_EARLY;
	else if ((keys & ways) != (Q.safe < Q.lane ? KEY_LEFT : KEY_RIGHT)) Q.judge = QUAKE_WRONG;
	else Q.judge = QUAKE_DODGE;
	Q.tapped = t;
	Q.way = press & KEY_LEFT ? -1 : press & KEY_RIGHT ? 1 : 0;
	if (Q.judge != QUAKE_DODGE) {
		Q.hits |= 1u << Q.blow;
		if (Q.way) audio_sfx(SFX_STEP);
		return;
	}
	if (abs(t - QUAKE_STEP) <= QUAKE_SPOT_ON) Q.sharp |= 1u << Q.blow;
	Q.lane = Q.safe;
	audio_sfx(SFX_DASH);
}

void guts_quake_keys(uint32_t keys, uint32_t press) {
	if (!Q.on) {
		if (!(press & KEY_A)) return;
		Q.on = true;
		count_in();
		audio_sfx(SFX_CONFIRM);
		return;
	}
	if (reached(QUAKE_BAR)) {
		if (Q.blow == QUAKE_BLOWS - 1) { Q.over = 1; return; }
		++Q.blow;
		Q.at += QUAKE_BAR;
		ready();
	}
	int t = guts_quake_time();
	if (t < 0) return;
	if (reached(QUAKE_BAM)) audio_sfx_from(JUKE_BN4, BN4_SOUND_QUAKE);
	if (!Q.judge) step(t, keys, press);
	if (Q.judge > QUAKE_DODGE && guts_quake_height(t) <= QUAKE_HELMET && !Q.struck++) audio_sfx(SFX_HURT);
	if (Q.struck == 1 || reached(QUAKE_CRASH)) audio_sfx_from(JUKE_BN4, BN4_SOUND_ROCK);
}

void guts_quake_describe(FILE *f) {
	static const char *const judged[] = { "wait", "dodge", "early", "wrong", "late" };
	int t = guts_quake_time();
	const char *part = Q.over ? "over" : !Q.on ? "ready" : t < 0 ? "count" : t < QUAKE_BAM ? "guts" :
		t < QUAKE_STEP - QUAKE_GRACE ? "bam" : t <= QUAKE_STEP + QUAKE_GRACE ? "step" : "crash";
	fprintf(f, "quake %s blow %d lane %d safe %d hits %d %s time %d\n", part, Q.blow, Q.lane, Q.safe,
		__builtin_popcount(Q.hits), judged[Q.judge], Q.on ? t / QUAKE_FRAME : 0);
}
