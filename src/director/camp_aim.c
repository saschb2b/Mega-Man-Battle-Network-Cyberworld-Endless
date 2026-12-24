/* The one who formed takes aim (camp.h): something growls under him, and it
 * is the eye that growled. His arm's light is all there is at first; as it
 * grows it shows whose arm it is. MegaMan as Double Team DS's opening draws
 * him (cel.h), in the light and the lines of the projection he is on the
 * Nest's floor (director_echo.h). Red in the low byte, as the core's. */
#include "camp_stage.h"

#include <math.h>
#include <stdlib.h>

#include "cel.h"
#include "emu.h"
#include "jack_in_art.h"

/* The middle of his arm's muzzle in both cels, and where it is in the
 * picture: before the eye at first, and then where all of him shows. The
 * cels end just under it: what is seen of the muzzle there is its upper
 * half again. */
enum { MUZZLE_U = 68, MUZZLE_V = 184, NEAR_X = 112, NEAR_Y = 88, AWAY_X = 60, AWAY_Y = 152 };
/* How far from it a pixel of a cel can be, up to where he has his own colours
 * in its light, and how much of them (of 256) far from it */
enum { FARTHEST = 320, BRIGHT = 34, FAINT = 96 };
_Static_assert((CEL_W - MUZZLE_U) * (CEL_W - MUZZLE_U) + MUZZLE_V * MUZZLE_V < FARTHEST * FARTHEST, "a cel's corner lies within FARTHEST of the muzzle");
#define NIGHT colour(1, 3, 12)

/* A cel and its colours: his own, the projection's in their place, and what
 * there is of both far from the muzzle */
typedef struct {
	uint8_t px[CEL_H][CEL_W];
	uint32_t own[256], ghost[256], faint[256];
} Pose;
static struct {
	Pose pose[2];   /* he aims; he fires */
	bool whole;
} *A;

bool camp_aim_make(void) {
	if (A) return true;
	A = malloc(sizeof *A);
	if (!A) return true;
	A->whole = true;
	for (int k = 0; k < 2; ++k) {
		Pose *p = &A->pose[k];
		uint16_t pal[256];
		A->whole &= cel_read(k ? CEL_FIRES : CEL_AIMS, p->px[0], pal);
		for (int i = 0; A->whole && i < 256; ++i) {
			uint32_t c = p->own[i] = from_555(pal[i]);
			int light = (int)((c & 0xFF) * 77 + (c >> 8 & 0xFF) * 151 + (c >> 16 & 0xFF) * 28) >> 8;
			p->ghost[i] = mix(colour(10, 34, 92), colour(176, 250, 255), light);
			p->faint[i] = mix(p->ghost[i], c, FAINT);
		}
	}
	return true;
}

void camp_aim_drop(void) {
	free(A);
	A = NULL;
}

/* His colour `i` as it is `far` from the muzzle: his own in its light, and
 * past it less and less of it */
static inline uint32_t his(const Pose *p, unsigned i, int far) {
	int own = 256 - (far - BRIGHT) * 3;
	return own >= 256 ? p->own[i] : own <= FAINT ? p->faint[i] : mix(p->ghost[i], p->own[i], own);
}

/* A row of the picture out of a row of him, `cel`, which is `down` from the
 * muzzle: from `u` on, `one` a pixel (65536ths of his), `dark` the night on
 * him by how far from the muzzle he is. He is as large as he was drawn or
 * larger, so the next pixel is of the same of his or of the one beside it;
 * and how far that is is counted on from there, `square` the distance's own
 * and `in` and `out` those of `far` and of the next whole one. A root for
 * each pixel took a PSP half the frame. */
static void row_of(uint32_t *px, const Pose *p, const uint8_t *cel, int down, int u, int one, const Wash *dark) {
	int cu = u >> 16, du = cu - MUZZLE_U, square = du * du + down * down, far = abs(down), in = far * far, out = in + 2 * far + 1;
	for (int i = 0; i < EMU_W; square += 2 * du++ + 1, ++cu) {
		const unsigned of = cu >= 0 && cu < CEL_W ? cel[cu] : 0;
		uint32_t c = NIGHT;
		if (of) {
			while (square >= out) in = out, out += 2 * ++far + 1;
			while (square < in) out = in, in -= 2 * --far + 1;
			c = his(p, of, far);
			if (dark[far].left < 256) c = washed(c, dark[far]);
		}
		do { px[i++] = c; u += one; } while (i < EMU_W && u >> 16 == cu);
	}
}

/* His shot is all the light there is: white about (x, y), wider with every
 * frame of it, and less so towards its edge */
static void flash(uint32_t *px, float x, float y, int fired) {
	const float r = 16 * expf((float)fired / 2.6f);
	for (int j = 0; j < EMU_H; ++j) {
		const float dy = (float)j - y, left = r * r - dy * dy, wide = left > 0 ? sqrtf(left) : 0;
		for (int i = (int)larger(x - wide, 0), e = (int)smaller(x + wide, EMU_W - 1); left > 0 && i <= e; ++i) {
			const float dx = (float)i - x, square = dx * dx + dy * dy, in = square < .3f * r * r ? 1 : (r - sqrtf(square)) / (r * .45f);
			if (in > 0) px[j * EMU_W + i] = in >= 1 ? 0xFFFFFF : mix(px[j * EMU_W + i], 0xFFFFFF, (int)(256 * in));
		}
	}
}

/* What the charge draws in from the dark: a bit at a time, into the muzzle */
static void gathers(uint32_t *px, float x, float y, float size, int t, float strength) {
	enum { MANY = 26, COMES = 26 };
	for (unsigned n = 0; n < MANY; ++n) {
		int age = (t + (int)n * 7) % COMES;
		unsigned which = n * 31 + (unsigned)((t + (int)n * 7) / COMES);
		float turn = chance(which, 0) * 6.2832f, left = 1 - (float)age / COMES, r = (24 + 62 * chance(which, 1)) * left * left * size + 6 * size;
		int u = (int)(x + r * cosf(turn)), v = (int)(y + r * sinf(turn)), k = (int)(230 * strength * (1 - left));
		for (int i = 0; i < 4; ++i) dot(px, u + (i & 1), v + (i >> 1), i ? colour(255, 120, 200) : colour(255, 206, 240), k);
	}
}

/* `t` frames of it, of which he has fired the last `fired`, 0 not yet */
void camp_aim_picture(uint32_t *px, int t, int fired) {
	enum { SHOWS = 26, SHOWN = 92 };   /* (what the light reaches of him) */
	float back = smooth((float)t, 18, SHOWN + 6), size = 1.75f - .75f * back + .0005f * (float)t, reach = 30 * smooth((float)t, 0, SHOWS) + 330 * smooth((float)t, SHOWS, SHOWN);
	float shake = fired ? 3 * expf(-(float)fired / 4) : .9f * smooth((float)t, SHOWN, SHOWN + 30);
	float x = NEAR_X + (AWAY_X - NEAR_X) * back + shake * sinf((float)t * 2.3f), y = NEAR_Y + (AWAY_Y - NEAR_Y) * back + shake * cosf((float)t * 1.9f);
	/* (a tear in the picture of him, now and then) */
	unsigned beat = (unsigned)t >> 2;
	int torn = chance(beat, 0) > .74f ? (int)(chance(beat, 1) * EMU_H) : -99, by = (int)((chance(beat, 2) - .5f) * 26);
	int one = (int)(65536 / size), pulse = (int)(28 * sinf((float)t * .4f));
	/* (every third row is a line of the projection's, darker past the light) */
	Wash dark[2][FARTHEST];
	for (int i = 0; i < FARTHEST; ++i) {
		int lit = reach > 0 ? (int)(255 * (1 - smooth((float)i, reach * .35f, reach))) : 0, line = i < BRIGHT ? lit : lit * 190 >> 8;
		dark[0][i] = wash_of(NIGHT, lit ? 255 - lit : 256);
		dark[1][i] = wash_of(NIGHT, line ? 255 - line : 256);
	}
	const Pose *p = A && A->whole ? &A->pose[fired > 0] : NULL;
	for (int j = 0; j < EMU_H; ++j) {
		int down = (int)(((float)j - y) / size), v = MUZZLE_V + (down < CEL_H - MUZZLE_V ? down : -down);
		int u = (int)((MUZZLE_U - (x + (j >= torn && j < torn + 9 ? (float)by : 0)) / size) * 65536);
		if (p && v >= 0 && v < CEL_H) row_of(px + j * EMU_W, p, p->px[v], down, u, one, dark[(j + (t >> 1)) % 3 == 0]);
		else for (int i = 0; i < EMU_W; ++i) px[j * EMU_W + i] = NIGHT;
	}
	glow(px, x, y, (44 + (float)pulse * .2f) * size * smooth((float)t, 0, SHOWS), colour(255, 72, 168), .55f + (float)pulse * .004f);
	if (!fired) gathers(px, x, y, size, t, smooth((float)t, 8, SHOWS));
	if (fired) flash(px, x, y, fired);
}
