/* ds_song.h: the players, their sound taken from the DS's 32,728 Hz to the
 * device's 48,000 and a video's 32,000. */
#include "ds_song.h"

#include <math.h>
#include <stddef.h>
#include <string.h>

#include "ds_state.h"

/* 44 samples of the device's to 30 of the DS's, 32,727 Hz for its 32,728,
 * and of a video's to 45 */
#define OUT_PHASES 44
#define OUT_STEP 30
#define CLIP_STEP 45
#define OUT_CUT 0.945        /* the filter's edge, of the DS's half rate */
#define OUT_SHAPE 6.0        /* a Kaiser window's */
#define FILTER_ONE 14        /* its coefficients' point */
#define FULL 65536           /* a gain of 1 */
#define LOUDNESS 210         /* 256ths of the DS's own: its songs' median, -14.6 LUFS, to BN6's -16.3 */
#define RAMP (FULL / 480)    /* a sample's step of it at most: 10 ms from none to all */
#define SPAN 16              /* the samples between two looks at what it is to be */
#define FADE_BITS 14         /* a fade's gain has these more */
#define CUT ((FULL << FADE_BITS) / 480)   /* a stop's: gone in 10 ms */

static DsSong players[DS_PLAYERS];
static int16_t filter[OUT_PHASES][DS_TAPS];

/* I0, for the window */
static double bessel(double x) {
	double sum = 1, term = 1;
	for (int k = 1; k < 20; ++k) {
		term *= x * x / (4.0 * k * k);
		sum += term;
	}
	return sum;
}

static void filter_init(void) {
	const double pi = acos(-1.0), half = DS_TAPS / 2.0;
	for (int p = 0; p < OUT_PHASES; ++p) {
		double tap[DS_TAPS], sum = 0;
		for (int k = 0; k < DS_TAPS; ++k) {
			double x = k - half + p / (double)OUT_PHASES, at = x / half;
			double wave = x == 0 ? OUT_CUT : sin(pi * OUT_CUT * x) / (pi * x);
			tap[k] = at * at < 1 ? wave * bessel(OUT_SHAPE * sqrt(1 - at * at)) : 0;
			sum += tap[k];
		}
		/* (the newest sample's first: the line has the oldest first) */
		for (int k = 0; k < DS_TAPS; ++k) filter[p][DS_TAPS - 1 - k] = (int16_t)lround(tap[k] / sum * (1 << FILTER_ONE));
	}
}

static void silence(DsSong *s) {
	memset(s, 0, sizeof *s);
	s->end = DS_TAPS;
	for (int i = 0; i < DS_CHANNELS; ++i) s->channel[i] = (DsChannel){ .id = (uint8_t)i, .track = DS_NONE, .next = DS_NONE };
	for (int i = 0; i < DS_TRACKS; ++i) s->track[i].head = DS_NONE;
}

void ds_songs_init(void) {
	if (filter[0][DS_TAPS / 2]) return;
	ds_channels_init();
	filter_init();
}

bool ds_song_has(int song) { return rom_ds_songs() && song > 0 && song <= BN5_DS_LAST_MUSIC; }

void ds_song_start(DsPlayer p, int song, uint32_t ticks) {
	if (!ds_song_has(song)) return;
	ds_songs_init();
	DsSong *s = &players[p];
	silence(s);
	ds_seq_start(s, song, rom_ds_songs());
	if (ticks) ds_seq_skip(s, ticks);
	s->on = true;
	s->heard = DS_AS_IT_IS;
	s->gain = -1;
	s->fade = FULL << FADE_BITS;
}

void ds_song_stop(DsPlayer p) {
	players[p].song = -1;
	players[p].fade_step = CUT;
}

void ds_song_hold(DsPlayer p, bool held) { players[p].held = held; }

void ds_song_fade(DsPlayer p, int speed) {
	DsSong *s = &players[p];
	if (s->on && speed > 0) s->fade_step = (FULL << FADE_BITS) / (speed * 16 * 800);
}

void ds_song_follow(DsPlayer p, DsHeard heard) { players[p].heard = heard; }

int ds_song_on(DsPlayer p) { return players[p].on && players[p].sequence ? players[p].song : -1; }

int ds_song_state(DsPlayer p, uint8_t *levels, int max, int *tracks) {
	const DsSong *s = &players[p];
	uint32_t loops = UINT32_MAX;
	int n = 0;
	*tracks = 0;
	if (ds_song_on(p) < 0 || s->held) return -1;
	memset(levels, 0, (size_t)max);
	for (int i = 0; i < DS_TRACKS; ++i) {
		const DsTrack *t = &s->track[i];
		if (!t->on || !t->at) continue;
		if (t->loops < loops) loops = t->loops;
		int at = n++ % max;
		for (unsigned c = t->head; c != DS_NONE; c = s->channel[c].next) {
			int loud = ds_channel_loudness(&s->channel[c]) >> 3;
			if (loud > levels[at]) levels[at] = (uint8_t)loud;
		}
	}
	*tracks = n < max ? n : max;
	return loops == UINT32_MAX ? 0 : (int)loops;
}

/* ---- the sound ---- */

/* A tick of the driver's and its samples after the last DS_TAPS - 1;
 * false once nothing sounds and nothing will */
static bool tick(DsSong *s) {
	int kept = s->end - s->at;
	ds_channels_apply(s);
	ds_seq_tick(s);
	ds_channels_tick(s);
	s->odd = !s->odd;
	memmove(s->line, s->line + s->at, (size_t)kept * sizeof *s->line);
	s->at = 0;
	s->end = kept + (s->odd ? DS_BLOCK : DS_BLOCK - 1);
	ds_spu_mix(s, s->line + kept, s->end - kept);
	bool any = s->sequence != NULL;
	for (int i = 0; i < DS_CHANNELS; ++i) any |= s->channel[i].active || s->channel[i].voice.on;
	return any;
}

/* `n` of the output's samples over `out`, their gain on its way to `to` */
static void render(DsSong *s, int16_t *out, int n, int32_t to, int step) {
	/* (a song's first note at once at its level, any change after it eased) */
	int32_t gain = s->gain < 0 ? to : s->gain;
	int phase = s->phase;
	for (int i = 0; i < n; ++i) {
		int32_t way = to - gain;
		gain += way > RAMP ? RAMP : way < -RAMP ? -RAMP : way;
		const int16_t *h = filter[phase], (*x)[2] = (const int16_t (*)[2])&s->line[s->at];
		int32_t sum[2] = { 0 };
		for (int k = 0; k < DS_TAPS; ++k) {
			sum[0] += x[k][0] * h[k];
			sum[1] += x[k][1] * h[k];
		}
		for (int k = 0; k < 2; ++k) {
			int v = out[2 * i + k] + (int)((int64_t)sum[k] * gain >> (FILTER_ONE + 16));
			out[2 * i + k] = (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
		}
		for (phase += step; phase >= OUT_PHASES; phase -= OUT_PHASES)
			if (++s->at + DS_TAPS > s->end && !tick(s)) { silence(s); return; }
	}
	s->gain = gain;
	s->phase = phase;
}

void ds_song_mix(DsPlayer p, int16_t *out, int frames, int share) {
	DsSong *s = &players[p];
	for (int n; frames && s->on && share; frames -= n, out += 2 * n) {
		if (s->held && !s->gain) return;
		n = frames < SPAN ? frames : SPAN;
		int32_t to = s->held ? 0 : (int32_t)((int64_t)(s->fade >> FADE_BITS) * share * s->heard.level * LOUDNESS >> 24);
		render(s, out, n, to, p == DS_OF_CLIP ? CLIP_STEP : OUT_STEP);
		s->fade -= s->fade_step * n;
		if (s->on && s->fade <= 0) silence(s);
	}
}
