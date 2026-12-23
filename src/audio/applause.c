/* applause.h. A clap is a few milliseconds of noise through what cupped
 * hands sound like, two bands about 1.1 and 2.5 kHz; its moment, its
 * strength and its side are chance's. */
#include "applause.h"

#include <SDL.h>
#include <math.h>
#include <stdbool.h>

#define RATE 48000
#define ECHO 4096        /* the room, about 85 ms of it, */
#define KEPT 1024.f      /* ... in whole numbers of a 1024th: half a float's memory */

static SDL_atomic_t want;

/* A band of the noise (two poles, a zero at either end), and what it holds */
typedef struct { float a, b, g, x1, x2, y1, y2; } Band;
typedef struct { float env; Band low, high; } Side;

static struct {
	bool ready;
	uint32_t chance;
	float hall;          /* how many clap, 0-1, on its way to what is asked */
	Side side[2];
	int16_t room[2][ECHO];
	int at;
	int whistle;         /* somebody's whistle: samples of it left, */
	float phase;
} A;

void applause_set(int level) { SDL_AtomicSet(&want, level < 0 ? 0 : level > 256 ? 256 : level); }

static float chance(void) {
	A.chance ^= A.chance << 13;
	A.chance ^= A.chance >> 17;
	A.chance ^= A.chance << 5;
	return (float)(A.chance >> 8) / 16777216.f;
}

static Band band(float hz, float wide) {
	float r = expf(-3.14159265f * wide / RATE);
	return (Band){ .a = 2 * r * cosf(6.2831853f * hz / RATE), .b = -r * r, .g = (1 - r * r) / 2 };
}

static float through(Band *b, float in) {
	float y = b->g * (in - b->x2) + b->a * b->y1 + b->b * b->y2;
	b->x2 = b->x1;
	b->x1 = in;
	b->y2 = b->y1;
	b->y1 = y;
	return y;
}

static void set_up(void) {
	A.ready = true;
	A.chance = 0x2F6E2B1u;
	for (int s = 0; s < 2; ++s) A.side[s] = (Side){ .low = band(1240 + 60 * s, 800), .high = band(2700 + 130 * s, 1900) };
}

/* One side's next sample, before the room */
static float clap(Side *s, float rate) {
	/* (loud ones are few) */
	if (chance() < rate) { float k = chance(); s->env += 0.25f + k * k * k * 1.6f; }
	s->env *= 0.9966f;
	float noise = (2 * chance() - 1) * s->env;
	return 1.5f * through(&s->low, noise) + 1.9f * through(&s->high, noise);
}

/* Two fingers and a lot of joy: up, and down again */
#define WHISTLE (RATE * 11 / 20)
static float whistle(void) {
	if (!A.whistle) return 0;
	float t = 1 - (float)A.whistle-- / WHISTLE, up = sinf(t * 3.14159265f);
	A.phase += (1750 + 950 * up * up + 25 * sinf(t * 90)) / RATE;
	A.phase -= floorf(A.phase);
	return sinf(A.phase * 6.2831853f) * up * 0.035f;
}

void applause_mix(int16_t *out, int frames, int gain) {
	float ask = (float)SDL_AtomicGet(&want) / 256;
	if (!ask && A.hall < 0.002f) { A.hall = 0; return; }
	if (!A.ready) set_up();
	for (int f = 0; f < frames; ++f) {
		/* (in within a quarter second, out over a whole one) */
		A.hall += (ask - A.hall) * (ask > A.hall ? 0.00012f : 0.00004f);
		float rate = (18 + 420 * A.hall) * A.hall / RATE, loud = 0.7f + 0.3f * A.hall, w;
		if (!A.whistle && ask > 0.9f && chance() < 0.55f / RATE) A.whistle = WHISTLE;
		w = whistle();
		for (int s = 0; s < 2; ++s) {
			int16_t *room = A.room[s];
			float v = clap(&A.side[s], rate) * loud + w * (s ? 0.7f : 1);
			v += (0.34f * room[(A.at - 1733 - 211 * s) & (ECHO - 1)] + 0.22f * room[(A.at - 3541 + 307 * s) & (ECHO - 1)]) / KEPT;
			room[A.at] = (int16_t)(KEPT * SDL_clamp(v, -31, 31));
			int o = out[2 * f + s] + (int)(v * 3400 * (float)gain / 256);
			out[2 * f + s] = (int16_t)(o > 32767 ? 32767 : o < -32768 ? -32768 : o);
		}
		A.at = (A.at + 1) & (ECHO - 1);
	}
}
