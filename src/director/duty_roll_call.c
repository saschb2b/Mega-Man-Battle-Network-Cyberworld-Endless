/* A call on the night phone. Up and Down lead Roll's heart along the
 * caller's voice. Nothing counts down and nothing beeps: the song itself
 * comes apart when the two lose each other, and grows back when they are
 * together again. It keeps time with the song that sounds, and by its own
 * clock where none does. */
#include "duty_roll.h"

#include <stdlib.h>
#include <string.h>

#include "audio.h"
#include "emu.h"

/* The heart, in 16ths of a pixel a frame */
enum { RUN = 24, RUN_UP = 8, RUN_MOST = 52, HEAVY = 7 };
/* Frames: it leans on a still voice before a held key takes it off, and a
 * slip this short still counts as singing along */
enum { LEAN = 12, SLIP = 9 };
/* What of its loudness each part keeps, 256ths */
enum { FULL = 256, HUSHED = 130, WHISPER = 64, FAR = 90, ALONE = 30 };
enum { LATE = 75 * TUNE_TICK / 2 };   /* apart from the song by so much, it goes on where the song is */
enum { AT_REST = 96, HUNG_UP = 280 };
enum { WHOLE_VERSE = 85 };   /* percent */
enum { A_BOX = 118 };   /* a box is up for so long where the song leaves room for it */

static RollCall C;
static RollRing ring_of;
static int level[ROLL_PARTS];

const RollCall *roll_call_view(void) { return &C; }
int roll_call_percent(void) { return 100 * C.light / ROLL_WHOLE; }

static int toward(int d, int most) { return d > most ? most : d < -most ? -most : d; }
static int place(int tick) { return tick * TUNE_TICK; }

/* ---- what they say ---- */

/* Frames until the song is at `tick` */
static int until(int tick) { return (place(tick) - C.at) / roll_tune_step(&C.tune, C.at); }

static void say(const char *words, int room) {
	int boxes = 1;
	for (const char *s = words; *s; ++s) boxes += *s == '|';
	C.words = words;
	C.said = 0;
	C.span = room < boxes * A_BOX ? room : boxes * A_BOX;
}

static void talk(void) {
	if (C.words && ++C.said >= C.span) C.words = NULL;
	if (C.part != ROLL_HOME) return;
	if (C.age == ROLL_ARRIVES) audio_sfx(SFX_REVEAL);
	if (C.age == ROLL_ARRIVES + 12) say(roll_words_home(C.who), until(C.tune.end) + AT_REST - 6);
}

/* ---- the song ---- */

static void part(int track, int to, int frames) {
	if (level[track] == to) return;
	level[track] = to;
	audio_theme_part(track, to, frames);
}

/* Which verse the parts have come in by */
static int joined(void) { return C.part == ROLL_OPENS ? 0 : C.part >= ROLL_HOME ? ROLL_NEVER - 1 : C.verse + (C.part == ROLL_SINGS); }

static void band(void) {
	bool lost = C.part == ROLL_SINGS && C.off > ALONE;
	int now = joined(), lead = roll_tune_lead(&C.tune, roll_tune_grain(&C.tune, C.at));
	for (int i = 0; i < ROLL_PARTS; ++i) {
		if (i == lead) {
			bool sings = C.part == ROLL_SINGS || C.part == ROLL_HOME || C.part == ROLL_RESTS;
			part(i, !sings ? 0 : C.on || C.part != ROLL_SINGS ? FULL : WHISPER, C.on ? 5 : 9);
		} else if (C.tune.join[i] > now) part(i, 0, 12);
		else part(i, lost ? FAR : C.who == ROLL_WHISPER && C.part < ROLL_HOME ? HUSHED : FULL, lost ? 14 : 22);
	}
}

static void pace(int to) {
	if (C.pace == to) return;
	C.pace = to;
	audio_theme_pace(to);
}

/* A frame on. The song that sounds leads, gently. */
static void keep_time(void) {
	int step = roll_tune_step(&C.tune, C.at) * C.pace / FULL, song = audio_theme_place();
	if (song != AUDIO_NO_PLACE && C.pace) {
		int off = song - C.at - step;
		step = abs(off) > LATE ? step + off : step + toward(off / 8, step / 3);
	}
	C.at += step;
}

void roll_call_start(const RollRing *ring) {
	ring_of = *ring;
	memset(&C, 0, sizeof C);   /* (too much of it for a small stack) */
	C.who = ring->who;
	C.pace = FULL;
	C.nerve = ROLL_NERVE;
	C.heart = 16 * ROLL_HER;
	roll_tune_read(ring->who, &C.tune);
	C.at = place(C.tune.begin);
}

/* The wipe has opened: their song from the bar before the first verse,
 * all of it silent but what is there from the start */
static void ring(void) {
	duty_stage_song(ROLL_CARTRIDGE, C.tune.song);
	for (int i = 0; i < ROLL_PARTS; ++i) {
		level[i] = C.tune.join[i] || i == roll_tune_lead(&C.tune, 0) ? 0 : FULL;
		audio_theme_part(i, level[i], 0);
	}
	audio_theme_from(C.tune.begin);
	say(roll_words_hello(ring_of.calls, ring_of.again), A_BOX);
}

/* ---- the heart ---- */

static void lead(uint32_t keys, int voice) {
	int way = !!(keys & KEY_DOWN) - !!(keys & KEY_UP), d = voice - C.heart;
	if (!way) {
		C.run = C.hold = 0;
		if (C.who == ROLL_SINKS && C.heart < 16 * ROLL_LOW) C.heart += HEAVY;
		return;
	}
	C.run = C.run * way < RUN ? way * RUN : toward(C.run + way * RUN_UP, RUN_MOST);
	if (d * way >= 0 && abs(d) <= abs(C.run) && C.hold < LEAN) {
		C.hold = abs(d) > 4 ? 0 : C.hold + 1;
		C.heart = voice;
		if (C.hold == LEAN) C.run = 0;
	} else C.heart += C.run;
	if (C.heart < 16 * (ROLL_TOP - 8)) C.heart = 16 * (ROLL_TOP - 8);
	if (C.heart > 16 * (ROLL_LOW + 8)) C.heart = 16 * (ROLL_LOW + 8);
}

/* ---- together ---- */

static void part_begin(RollPart to) {
	C.part = to;
	C.age = 0;
}

static void hang_up(void) {
	part_begin(ROLL_DEAD);
	C.on = 0;
	audio_sfx(SFX_CANCEL);
	audio_theme_fade(2);
	say(roll_words_dead(), HUNG_UP - 10);
}

/* The first time they are about to hang up Roll hums the next bar herself. */
static void slipping(void) {
	if (C.helped) { hang_up(); return; }
	C.helped = true;
	C.helping = C.at + place(TUNE_BAR);
	say(roll_words_help(ring_of.sang), 2 * A_BOX);
}

static void listen(int voice) {
	bool near = abs(voice - C.heart) <= ROLL_EDGE || C.helping;
	if (near) { ++C.on; C.off = 0; }
	else if (++C.off > SLIP) C.on = 0;
	bool together = C.on > 0;
	C.warm += toward((together ? ROLL_WHOLE : 0) - C.warm, together ? 24 : 14);
	C.nerve += together ? 2 : -3;
	if (C.nerve > ROLL_NERVE) C.nerve = ROLL_NERVE;
	if (C.nerve <= 0) slipping();
}

/* The grains gone by since the last frame */
static void count(int from, int to) {
	for (int g = from + 1; g <= to; ++g) {
		if (g < 0 || !C.tune.loud[g]) continue;
		++C.heard;
		C.kept[g] = C.on > 0;
		C.sung += C.kept[g];
	}
}

static int whole(void) {
	static int who = -1, n;
	if (who == C.who) return n;
	who = C.who;
	n = 0;
	for (int g = 0; g < C.tune.count; ++g) n += C.tune.loud[g] > 0;
	return n ? n : 1;
}

static void sing(uint32_t keys, int was) {
	int g = roll_tune_grain(&C.tune, C.at);
	if (g < 0) return;
	if (C.helping && C.at >= C.helping) {
		C.helping = 0;
		C.nerve = ROLL_NERVE / 2;
	}
	if (C.helping) C.heart += toward(C.tune.high[g] - C.heart, 5 * 16);
	else lead(keys, C.tune.high[g]);
	if (C.tune.loud[g] || C.waits) listen(C.tune.high[g]);
	if (C.part == ROLL_SINGS) count(roll_tune_grain(&C.tune, was), g);
	C.light = ROLL_WHOLE * C.sung / whole();
}

/* She takes a picture. He stops in the middle, and goes on once they have
 * stayed with him. (The brothers' marks are the tune's own.) */
static void marks(void) {
	if (C.part != ROLL_SINGS) return;
	if (!C.waits) {
		if (C.marked >= C.tune.marks || C.at < place(C.tune.mark[C.marked])) return;
		if (C.who != ROLL_STOPS) {
			if (C.who == ROLL_FLASH) audio_sfx(SFX_GUARD);
			++C.marked;
			return;
		}
		C.waits = 1;
		say(roll_words_stop(), ROLL_WAIT);
		return;
	}
	if (C.on || C.waits > 1) C.waits = C.on ? C.waits + 1 : 1;
	if (C.waits <= ROLL_WAIT) return;
	C.waits = 0;
	++C.marked;
}

/* ---- from the first ring to the last bar ---- */

static void next(void) {
	int tick = C.at / TUNE_TICK;
	switch (C.part) {
	case ROLL_OPENS:
	case ROLL_BREATHES: if (tick >= C.tune.from[C.verse]) part_begin(ROLL_SINGS); break;
	case ROLL_SINGS:
		if (tick < C.tune.to[C.verse]) break;
		C.close = 100 * (C.sung - C.before[1]) >= WHOLE_VERSE * (C.heard - C.before[0]);
		C.before[0] = C.heard;
		C.before[1] = C.sung;
		part_begin(++C.verse < C.tune.verses ? ROLL_BREATHES : ROLL_HOME);
		C.off = C.helping = 0;
		C.words = NULL;
		if (C.part == ROLL_BREATHES) say(roll_words_breath(C.who, C.verse - 1), until(C.tune.from[C.verse]) - 26);
		break;
	case ROLL_HOME:
		/* The band slows down into the last beat, and holds it. */
		if (tick >= C.tune.end) { pace(0); audio_theme_fade(5); part_begin(ROLL_RESTS); }
		else pace(tick < C.tune.end - TUNE_BAR ? FULL : FULL - 110 * (tick - C.tune.end + TUNE_BAR) / TUNE_BAR);
		break;
	case ROLL_RESTS: if (C.age >= AT_REST) { C.end = DUTY_WELL; duty_stage_close(); } break;
	case ROLL_DEAD: if (C.age >= HUNG_UP) { C.end = DUTY_SHORT; duty_stage_close(); } break;
	}
}

void roll_call_play(uint32_t keys, uint32_t press) {
	(void)press;
	if (C.end) return;
	if (!C.tick++) ring();
	++C.age;
	int was = C.at;
	if (C.part != ROLL_RESTS) keep_time();
	if (C.part <= ROLL_BREATHES) sing(keys, was);
	marks();
	next();
	talk();
	if (C.part <= ROLL_BREATHES) pace(C.waits ? 0 : C.part == ROLL_SINGS ? C.tune.pace[C.verse] : FULL);
	if (C.part != ROLL_DEAD) band();
}

/* (`rollgo` is where the voice is in nine frames, for whoever plays without eyes) */
void roll_call_describe(FILE *f) {
	static const char *const part_name[] = { "opens", "sings", "breathes", "home", "rests", "dead" };
	int g = roll_tune_grain(&C.tune, C.at), soon = roll_tune_grain(&C.tune, C.at + 9 * roll_tune_step(&C.tune, C.at));
	int voice = g < 0 ? -1 : C.tune.high[g] / 16, to = soon < 0 ? -1 : C.tune.high[soon] / 16, d = to - C.heart / 16;
	fprintf(f, "roll %s who %d verse %d age %d\n", part_name[C.part], C.who, C.verse, C.age);
	fprintf(f, "rollgo %s\n", C.part > ROLL_BREATHES || to < 0 ? "over" : d > 3 ? "down" : d < -3 ? "up" : "stay");
	fprintf(f, "rollcall heart %d voice %d soon %d loud %d on %d off %d nerve %d light %d helped %d end %d\n", C.heart / 16,
		voice, to, g < 0 ? 0 : C.tune.loud[g], C.on, C.off, C.nerve, C.light, C.helped, C.end);
	fprintf(f, "rollsays %s\n", C.words ? C.words : "nothing");
}
