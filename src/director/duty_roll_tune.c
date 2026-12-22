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
enum { TITLE = 0x01, CENTRAL_TOWN = 0x03, INDOORS = 0x04, SEASIDE_TOWN = 0x06, GREEN_TOWN = 0x08, GRAVEYARD = 0x09,
	GOOD_TIMES = 0x0E, JUDGE_TREE = 0x12, UNDERNET = 0x14, PAVILION = 0x18, NAVICUST = 0x1E, ACDC_TOWN = 0x24 };

/* From, to: beats of the song, the first of them where its tune begins. */
typedef struct { uint8_t from, to; } Verse;
typedef struct {
	uint8_t song, pickup;   /* the tick of its first bar line */
	uint8_t begin, end;
	Verse verse[ROLL_VERSES];
	uint8_t join[ROLL_PARTS];
} Song;

#define B(bar) (4 * (bar))
static const Song songs[LOST_NAVIS] = {
	{ INDOORS, 12, B(7), B(32), { { B(8), B(14) }, { B(16), B(22) }, { B(24), B(30) } }, { 1, 1, 0, 3, 2, 2, 3 } },
	{ GREEN_TOWN, 12, B(17), B(38), { { B(18), B(22) }, { B(24), B(29) }, { B(31), B(36) } }, { 1, 1, 0, 3, 2, 2, 3 } },
	{ GOOD_TIMES, 36, B(12), B(30), { { B(14) - 1, B(18) }, { B(20), B(25) }, { B(28) - 1, B(33) } }, { 2, 1, 0, 3, 2, 3, 3 } },
	{ ACDC_TOWN, 12, B(26), B(52), { { B(27), B(31) }, { B(33), B(39) }, { B(41), B(48) } }, { 1, 1, 0, 3, 2, 2, 3 } },
	{ CENTRAL_TOWN, 12, B(9), B(24), { { B(10), B(14) }, { B(16), B(20) }, { B(21), B(24) } }, { 2, 1, 0, 3, 2, 2, 3 } },
	{ GRAVEYARD, 12, B(15), B(34), { { B(16), B(20) }, { B(22), B(26) }, { B(28), B(32) } }, { 1, 1, 0, 3, 2, 2, 3 } },
	{ PAVILION, 12, B(7), B(24), { { B(8), B(12) }, { B(14), B(18) }, { B(20), B(24) } }, { 1, 1, 0, 3, 2, 2, 3 } },
	{ TITLE, 12, 0, B(23), { { B(1) - 1, B(5) }, { B(7), B(11) }, { B(13), B(16) }, { B(17), B(19) }, { B(20), B(21) } }, { 1, 1, 0, 3, 2, 2, 3 } },
	{ JUDGE_TREE, 12, B(9), B(24), { { B(10), B(14) }, { B(14), B(18) }, { B(18), B(22) } }, { 1, 1, 0, 3, 2, 2, 3 } },
	{ NAVICUST, 12, B(15), B(37), { { B(16), B(20) }, { B(26), B(30) }, { B(32), B(37) } }, { 1, 1, 0, 3, 2, 2, 3 } },
	{ UNDERNET, 12, B(7), B(30), { { B(8), B(14) }, { B(16), B(20) }, { B(22), B(28) } }, { 1, 1, 0, 3, 2, 2, 3 } },
	{ SEASIDE_TOWN, 12, B(9), B(30), { { B(10), B(14) }, { B(14), B(18) }, { B(20), B(24) } }, { 1, 1, 0, 3, 2, 2, 3 } },
};

enum { NOTES = 400, LEAD_TRACK = 1 };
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

static void line(RollTune *t, int a, int b, int from, int to) {
	int g = (a - t->begin) / ROLL_GRAIN, n = (b - a) / ROLL_GRAIN;
	for (int i = 0; i < n; ++i)
		if (g + i >= 0 && g + i < t->count) t->high[g + i] = (int16_t)(from + (to - from) * i / n);
}

static void swell(RollTune *t, const TuneNote *n) {
	int g = (n->tick - t->begin) / ROLL_GRAIN, many = n->len / ROLL_GRAIN;
	for (int i = 0; i < many; ++i)
		if (g + i >= 0 && g + i < t->count) t->loud[g + i] = (uint8_t)(i < 20 ? 255 - 6 * i : i < 60 ? 135 - (i - 20) : 95);
}

static void sing(RollTune *t, const Hum *h, int from, int to) {
	for (int i = 0; i < h->count; ++i) {
		int last = run_end(h, i), a = h->n[i].tick, b = last + 1 < h->count ? h->n[last + 1].tick : to;
		if (!i) line(t, from, a, height(h, 0), height(h, 0));
		if (last > i) line(t, a, h->n[last].tick, height(h, i), height(h, last));
		line(t, last > i ? h->n[last].tick : a, b, height(h, last), height(h, last));
		for (int k = i; k <= last; ++k) swell(t, &h->n[k]);
		i = last;
	}
}

/* Between two verses the line hangs on its way to where the next begins */
static void hang(RollTune *t, int a, int b) {
	int g = (a - t->begin) / ROLL_GRAIN, k = (b - t->begin) / ROLL_GRAIN;
	int middle = 8 * (ROLL_TOP + ROLL_LOW);
	line(t, a, b, g > 0 ? t->high[g - 1] : middle, k < t->count && t->loud[k] ? t->high[k] : middle);
}

/* No voice turns a corner */
static void smooth(RollTune *t) {
	enum { REACH = GLIDE / ROLL_GRAIN / 2 };
	static int16_t was[ROLL_GRAINS];
	for (int pass = 0; pass < 2; ++pass) {
		memcpy(was, t->high, sizeof was);
		for (int i = 0; i < t->count; ++i) {
			int sum = 0;
			for (int k = -REACH; k <= REACH; ++k) sum += was[i + k < 0 ? 0 : i + k >= t->count ? t->count - 1 : i + k];
			t->high[i] = (int16_t)(sum / (2 * REACH + 1));
		}
	}
}

void roll_tune_read(int who, RollTune *t) {
	static Hum h;
	const Song *s = &songs[who];
	memset(t, 0, sizeof *t);
	t->song = s->song;
	t->lead = LEAD_TRACK;
	t->begin = s->pickup + s->begin * TUNE_BEAT;
	t->end = s->pickup + s->end * TUNE_BEAT;
	memcpy(t->join, s->join, sizeof t->join);
	t->tempos = mp2k_tune_tempos(0, t->song, t->end, t->tempo, 8);
	t->count = (t->end - t->begin) / ROLL_GRAIN;
	if (t->count > ROLL_GRAINS) t->count = ROLL_GRAINS;
	for (int i = 0; i < ROLL_VERSES && s->verse[i].to; ++i) {
		int from = s->pickup + s->verse[i].from * TUNE_BEAT, to = s->pickup + s->verse[i].to * TUNE_BEAT;
		t->from[i] = from;
		t->to[i] = to;
		t->verses = i + 1;
		h.count = mp2k_tune_notes(0, t->song, t->lead, from, to, h.n, NOTES);
		tidy(&h);
		fold(&h);
		sing(t, &h, from, to);
	}
	for (int i = 0; i <= t->verses; ++i) hang(t, i ? t->to[i - 1] : t->begin, i < t->verses ? t->from[i] : t->end);
	smooth(t);
}

int roll_tune_step(const RollTune *t, int at) {
	int i = 0;
	while (i + 1 < t->tempos && t->tempo[i + 1].tick * TUNE_TICK <= at) ++i;
	return t->tempo[i].tempo;
}

int roll_tune_grain(const RollTune *t, int at) {
	int tick = at / TUNE_TICK - t->begin;
	return tick < 0 || tick / ROLL_GRAIN >= t->count ? -1 : tick / ROLL_GRAIN;
}
