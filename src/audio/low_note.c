/* low_note.h. A low sine and four more over it, not quite in tune with it,
 * each dying away in its own time, the lowest last: a small speaker has only
 * the upper ones, and one hears it as low all the same. */
#include "low_note.h"

#include <SDL.h>
#include <math.h>

#define RATE 48000
#define LASTS (2 * RATE)   /* (its beat is 128 frames, a little more) */
#define PEAK 2400.f
enum { PARTS = 5 };

/* Its pitch in Hz, how loud it is, and the seconds till a third of that is left */
static const struct { float hz, loud, dies; } part[PARTS] = {
	{ 73.4f, 1, 0.38f }, { 147.2f, 0.8f, 0.31f }, { 220.9f, 0.6f, 0.26f }, { 294.6f, 0.45f, 0.22f }, { 441.8f, 0.3f, 0.18f },
};

static SDL_atomic_t asked;   /* the level of one that has yet to begin, 0 none */
static int count;

static struct {
	int left;                 /* samples of it, 0 silent */
	float loud, rise;
	/* (a sine that dies away, each sample out of the two before it) */
	float a[PARTS], b[PARTS], y1[PARTS], y2[PARTS];
} N;

void low_note(int level) {
	++count;
	SDL_AtomicSet(&asked, level < 1 ? 1 : level > 256 ? 256 : level);
}

int low_note_count(void) { return count; }

static void begin(int level) {
	N.left = LASTS;
	N.loud = PEAK * (float)level / 256;
	N.rise = 0;
	for (int k = 0; k < PARTS; ++k) {
		float w = 6.2831853f * part[k].hz / RATE, r = expf(-1 / (part[k].dies * RATE));
		N.a[k] = 2 * r * cosf(w);
		N.b[k] = -r * r;
		N.y1[k] = 0;
		N.y2[k] = -part[k].loud * sinf(w) / r;
	}
}

static float next(void) {
	float v = 0;
	for (int k = 0; k < PARTS; ++k) {
		float y = N.a[k] * N.y1[k] + N.b[k] * N.y2[k];
		N.y2[k] = N.y1[k];
		v += N.y1[k] = y;
	}
	N.rise += (1 - N.rise) * 0.001f;   /* (in within a twentieth of a second) */
	return v * N.rise;
}

void low_note_mix(int16_t *out, int frames, int gain) {
	int level = SDL_AtomicSet(&asked, 0);
	if (level) begin(level);
	for (int f = 0; f < frames && N.left; ++f, --N.left) {
		int v = (int)(next() * N.loud * (float)gain / 256);
		for (int s = 0; s < 2; ++s) {
			int o = out[2 * f + s] + v;
			out[2 * f + s] = (int16_t)(o > 32767 ? 32767 : o < -32768 ? -32768 : o);
		}
	}
}
