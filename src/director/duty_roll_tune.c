/* Twelve callers, twelve songs of the player's own cartridge. Which song,
 * which of its parts sings and which of its beats is all there is of them
 * here. The notes come out of the ROM (mp2k_tune.h) and are drawn the way
 * somebody hums them: a run is one sweep, a grace note is gone, and a leap
 * too wide for one voice comes back by an octave. */
#include "duty_roll.h"

#include <stdlib.h>
#include <string.h>

#include "mp2k_tune.h"

/* BN6's songs by their numbers, as the Jukebox calls them (jukebox_text.c) */
enum { TITLE = 0x01, CENTRAL_TOWN = 0x03, INDOORS = 0x04, SEASIDE_TOWN = 0x06, SKY_TOWN = 0x07, GREEN_TOWN = 0x08,
	GRAVEYARD = 0x09, GOOD_TIMES = 0x0E, JUDGE_TREE = 0x12, UNDERNET = 0x14, NAVICUST = 0x1E, ACDC_TOWN = 0x24 };

/* All of it in beats of the song, whose first bar line is at tick `pickup`.
 * A verse's pace is in percent of the song's own tempo, 0 the same. The
 * marks are where a caller's own way of being on the phone happens. */
typedef struct { uint8_t from, to, pace; } Verse;
typedef struct {
	uint8_t song, pickup, begin, end;
	Verse verse[ROLL_VERSES];
	uint8_t join[ROLL_PARTS];
	uint8_t mark[ROLL_MARKS];
} Song;

#define B(bar) (4 * (bar))
static const Song songs[LOST_NAVIS] = {
	[ROLL_ROUND] = { INDOORS, 12, B(7), B(32), { { B(8), B(14) }, { B(16), B(22), 106 }, { B(24), B(30), 113 } },
		{ 1, 1, 0, 3, 2, 2, 3 }, { 0 } },
	[ROLL_WHISPER] = { GREEN_TOWN, 12, B(17), B(38), { { B(18), B(22) }, { B(24), B(29) }, { B(31), B(36) } },
		{ 1, 1, 0, 3, 2, 2, 3 }, { 0 } },
	[ROLL_HURRY] = { GOOD_TIMES, 36, B(13), B(35), { { B(14) - 1, B(18), 112 }, { B(20), B(25), 120 }, { B(28) - 1, B(33), 88 } },
		{ 2, 1, 0, 3, 2, 3, 3 }, { 0 } },
	[ROLL_CRAYON] = { ACDC_TOWN, 12, B(26), B(52), { { B(27), B(31) }, { B(33), B(39) }, { B(41), B(48) } },
		{ 1, 1, 0, 3, 2, 2, 3 }, { 0 } },
	[ROLL_STOPS] = { CENTRAL_TOWN, 12, B(9), B(26), { { B(10), B(14) }, { B(16), B(20) }, { B(21), B(24) } },
		{ 2, 1, 0, 3, 2, 2, 3 }, { B(12), B(17) + 2, B(19), B(22) + 2 } },
	[ROLL_SINKS] = { GRAVEYARD, 12, B(15), B(34), { { B(16), B(20) }, { B(22), B(26) }, { B(28), B(32) } },
		{ 1, 1, 0, 3, 2, 2, 3 }, { 0 } },
	[ROLL_FLASH] = { SKY_TOWN, 36, B(3), B(26), { { B(4), B(9) }, { B(11), B(16) }, { B(18), B(24) } },
		{ 2, 1, 0, 3, 2, 2, 3 }, { B(6), B(8), B(12), B(14), B(19), B(21) } },
	[ROLL_ONE_MORE] = { TITLE, 12, 0, B(25), { { B(1) - 1, B(5) }, { B(7), B(11) }, { B(13), B(16) }, { B(17), B(20) }, { B(21), B(23) } },
		{ 2, 1, 0, 3, 1, 2, 3 }, { 0 } },
	[ROLL_BROTHERS] = { JUDGE_TREE, 12, B(9), B(30), { { B(10), B(14) }, { B(16), B(20) }, { B(22), B(28) } },
		{ 1, 1, 0, 3, 2, 3, 3 }, { B(12), B(14), B(24), B(26) } },
	[ROLL_DIVA] = { NAVICUST, 12, B(17), B(39), { { B(18), B(24) }, { B(26) + 2, B(30) }, { B(32), B(37) } },
		{ 1, 1, 0, 3, 2, 2, 3 }, { 0 } },
	[ROLL_GROWL] = { UNDERNET, 12, B(7), B(30), { { B(8), B(14) }, { B(16), B(20) }, { B(22), B(28) } },
		{ 2, 1, 0, 3, 2, 2, 3 }, { 0 } },
	[ROLL_GUIDE] = { SEASIDE_TOWN, 12, B(1), B(20), { { B(2) - 1, B(8) }, { B(10), B(14) }, { B(15), B(17) + 2 } },
		{ 1, 1, 0, 3, 2, 2, 3 }, { 0 } },
};

enum { NOTES = 400, SECOND_TRACK = 0, LEAD_TRACK = 1 };
enum { GRACE = 6, RUN = 9, LEGATO = 14, GLIDE = 10 };   /* ticks */
enum { WIDE = 22, USUAL = 17 };   /* semitones one voice sings across, and how far from its middle it is most of the time in pixels */

typedef struct { TuneNote n[NOTES]; int count, mid, scale; } Hum;

/* The graces gone, one voice at a time, each note as long as it is sung */
static void tidy(Hum *h) {
	int n = 0;
	for (int i = 0; i < h->count; ++i) {
		TuneNote at = h->n[i];
		bool grace = i + 1 < h->count && at.len <= GRACE && h->n[i + 1].tick - at.tick <= GRACE && h->n[i + 1].len > at.len;
		if (grace) { h->n[i + 1].len += h->n[i + 1].tick - at.tick; h->n[i + 1].tick = at.tick; continue; }
		if (n && h->n[n - 1].tick == at.tick) { if (at.key > h->n[n - 1].key) h->n[n - 1] = at; continue; }
		h->n[n++] = at;
	}
	h->count = n;
	for (int i = 0; i + 1 < n; ++i) {
		int room = h->n[i + 1].tick - h->n[i].tick;
		if (h->n[i].len > room || room - h->n[i].len < LEGATO) h->n[i].len = room;
	}
}

/* The key half of the verse is sung above, by how long each note is held */
static int middle(const Hum *h) {
	int all = 0, at = 0;
	for (int i = 0; i < h->count; ++i) all += h->n[i].len;
	for (int key = 0; key < 128; ++key) {
		for (int i = 0; i < h->count; ++i) at += h->n[i].key == key ? h->n[i].len : 0;
		if (2 * at >= all) return key;
	}
	return 60;
}

/* Leaps out of one voice's range brought back, and the picture's height
 * shared out so that a common step is a real one */
static void fold(Hum *h) {
	h->mid = middle(h);
	int off = 0, all = 1;
	for (int i = 0; i < h->count; ++i) {
		int *k = &h->n[i].key;
		while (*k > h->mid + WIDE / 2 + 2) *k -= 12;
		while (*k < h->mid - WIDE / 2 - 2) *k += 12;
		off += abs(*k - h->mid) * h->n[i].len;
		all += h->n[i].len;
	}
	h->scale = off ? 16 * USUAL * all / off : 16 * 4;
	h->scale = h->scale > 16 * 7 ? 16 * 7 : h->scale < 16 * 3 ? 16 * 3 : h->scale;
}

/* (the far ones lean in: nobody's voice leaves the picture) */
static int height(const Hum *h, int i) {
	enum { HALF = 8 * (ROLL_LOW - ROLL_TOP), FREE = 16 * 20 };
	int d = (h->mid - h->n[i].key) * h->scale, far = abs(d) - FREE;
	if (far > 0) d = (d > 0 ? 1 : -1) * (FREE + far * (HALF - FREE) / (far + HALF - FREE));
	return 8 * (ROLL_TOP + ROLL_LOW) + d;
}

/* A run of four and more quick ones the same way: up to its last */
static int run_end(const Hum *h, int i) {
	int way = 0, k = i;
	for (; k + 1 < h->count && h->n[k + 1].tick - h->n[k].tick <= RUN; ++k) {
		int d = h->n[k + 1].key - h->n[k].key, to = d > 0 ? 1 : d < 0 ? -1 : 0;
		if (!to || (way && to != way)) break;
		way = to;
	}
	return k - i >= 3 ? k : i;
}

static void line(RollTune *t, int16_t *high, int a, int b, int from, int to) {
	int g = (a - t->begin) / ROLL_GRAIN, n = (b - a) / ROLL_GRAIN;
	for (int i = 0; i < n; ++i)
		if (g + i >= 0 && g + i < t->count) high[g + i] = (int16_t)(from + (to - from) * i / n);
}

static void swell(RollTune *t, uint8_t *loud, const TuneNote *n) {
	int g = (n->tick - t->begin) / ROLL_GRAIN, many = n->len / ROLL_GRAIN;
	for (int i = 0; i < many; ++i)
		if (g + i >= 0 && g + i < t->count) loud[g + i] = (uint8_t)(i < 20 ? 255 - 6 * i : i < 60 ? 135 - (i - 20) : 95);
}

static void sing(RollTune *t, const Hum *h, int16_t *high, uint8_t *loud, int from, int to) {
	for (int i = 0; i < h->count; ++i) {
		int last = run_end(h, i), a = h->n[i].tick, b = last + 1 < h->count ? h->n[last + 1].tick : to;
		if (!i) line(t, high, from, a, height(h, 0), height(h, 0));
		if (last > i) line(t, high, a, h->n[last].tick, height(h, i), height(h, last));
		line(t, high, last > i ? h->n[last].tick : a, b, height(h, last), height(h, last));
		for (int k = i; k <= last; ++k) swell(t, loud, &h->n[k]);
		i = last;
	}
}

/* Between two verses the line hangs on its way to where the next begins */
static void hang(RollTune *t, int16_t *high, const uint8_t *loud, int a, int b) {
	int g = (a - t->begin) / ROLL_GRAIN, k = (b - t->begin) / ROLL_GRAIN;
	int half = 8 * (ROLL_TOP + ROLL_LOW);
	line(t, high, a, b, g > 0 ? high[g - 1] : half, k < t->count && loud[k] ? high[k] : half);
}

/* No voice turns a corner */
static void smooth(int16_t *high, int count) {
	enum { REACH = GLIDE / ROLL_GRAIN / 2 };
	static int16_t was[ROLL_GRAINS];
	for (int pass = 0; pass < 2; ++pass) {
		memcpy(was, high, sizeof was);
		for (int i = 0; i < count; ++i) {
			int sum = 0;
			for (int k = -REACH; k <= REACH; ++k) sum += was[i + k < 0 ? 0 : i + k >= count ? count - 1 : i + k];
			high[i] = (int16_t)(sum / (2 * REACH + 1));
		}
	}
}

static void track(RollTune *t, int which, int16_t *high, uint8_t *loud) {
	static Hum h;
	for (int i = 0; i < t->verses; ++i) {
		h.count = mp2k_tune_notes(0, t->song, which, t->from[i], t->to[i], h.n, NOTES);
		tidy(&h);
		fold(&h);
		sing(t, &h, high, loud, t->from[i], t->to[i]);
	}
	for (int i = 0; i <= t->verses; ++i) hang(t, high, loud, i ? t->to[i - 1] : t->begin, i < t->verses ? t->from[i] : t->end);
	smooth(high, t->count);
}

/* A hand that draws with a crayon, and a Navi who gets heavier by the bar */
static void own_way(RollTune *t, RollQuirk q) {
	for (int i = 0; i < t->verses; ++i) {
		int a = (t->from[i] - t->begin) / ROLL_GRAIN, n = (t->to[i] - t->from[i]) / ROLL_GRAIN;
		for (int g = 0; g < n && a + g < t->count; ++g) {
			int wave = g % 36 < 18 ? g % 36 - 9 : 27 - g % 36;
			if (q == ROLL_CRAYON) t->high[a + g] = (int16_t)(t->high[a + g] + 8 * wave);
			if (q == ROLL_SINKS) t->high[a + g] = (int16_t)(t->high[a + g] + 16 * (18 * g / n - 9));
		}
	}
}

/* The two brothers take turns: whoever sings is the voice, the other one
 * hums along on a line of his own. */
static void take_turns(RollTune *t) {
	for (int g = 0; g < t->count; ++g) {
		int tick = t->begin + g * ROLL_GRAIN;
		bool second = (tick >= t->mark[0] && tick < t->mark[1]) || (tick >= t->mark[2] && tick < t->mark[3]);
		if (!second) continue;
		int16_t high = t->high[g];
		uint8_t loud = t->loud[g];
		t->high[g] = t->twin[g];
		t->loud[g] = t->hush[g];
		t->twin[g] = high;
		t->hush[g] = loud;
		t->second[g] = 1;
	}
	smooth(t->high, t->count);
	smooth(t->twin, t->count);
}

void roll_tune_read(int who, RollTune *t) {
	const Song *s = &songs[who];
	memset(t, 0, sizeof *t);
	t->song = s->song;
	t->begin = s->pickup + s->begin * TUNE_BEAT;
	t->end = s->pickup + s->end * TUNE_BEAT;
	memcpy(t->join, s->join, sizeof t->join);
	t->tempos = mp2k_tune_tempos(0, t->song, t->end, t->tempo, ROLL_TEMPOS);
	t->count = (t->end - t->begin) / ROLL_GRAIN;
	if (t->count > ROLL_GRAINS) t->count = ROLL_GRAINS;
	for (int i = 0; i < ROLL_VERSES && s->verse[i].to; ++i) {
		t->from[i] = s->pickup + s->verse[i].from * TUNE_BEAT;
		t->to[i] = s->pickup + s->verse[i].to * TUNE_BEAT;
		t->pace[i] = s->verse[i].pace ? 256 * s->verse[i].pace / 100 : 256;
		t->verses = i + 1;
	}
	for (int i = 0; i < ROLL_MARKS && s->mark[i]; ++i) t->mark[t->marks++] = s->pickup + s->mark[i] * TUNE_BEAT;
	track(t, LEAD_TRACK, t->high, t->loud);
	own_way(t, (RollQuirk)who);
	if (who != ROLL_BROTHERS) return;
	track(t, SECOND_TRACK, t->twin, t->hush);
	take_turns(t);
}

int roll_tune_lead(const RollTune *t, int g) { return g >= 0 && t->second[g] ? SECOND_TRACK : LEAD_TRACK; }

int roll_tune_step(const RollTune *t, int at) {
	int i = 0;
	while (i + 1 < t->tempos && t->tempo[i + 1].tick * TUNE_TICK <= at) ++i;
	return t->tempo[i].tempo;
}

int roll_tune_grain(const RollTune *t, int at) {
	int tick = at / TUNE_TICK - t->begin;
	return tick < 0 || tick / ROLL_GRAIN >= t->count ? -1 : tick / ROLL_GRAIN;
}
