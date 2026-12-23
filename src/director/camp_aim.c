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
enum { MUZZLE_U = 68, MUZZLE_V = 184, NEAR_X = 112, NEAR_Y = 88, AWAY_X = 60, AWAY_Y = 152, BRIGHT = 34, FARTHEST = 320 };
static struct {
	uint8_t px[2][CEL_H][CEL_W];   /* he aims; he fires */
	uint32_t hue[2][256];
	bool whole;
} *A;

bool camp_aim_make(void) {
	if (A) return true;
	A = malloc(sizeof *A);
	if (!A) return true;
	A->whole = true;
	for (int k = 0; k < 2; ++k) {
		uint16_t pal[256];
		A->whole &= cel_read(k ? CEL_FIRES : CEL_AIMS, A->px[k][0], pal);
		for (int i = 0; A->whole && i < 256; ++i) A->hue[k][i] = from_555(pal[i]);
	}
	return true;
}

void camp_aim_drop(void) {
	free(A);
	A = NULL;
}

/* A pixel of him `far` from the muzzle, `lit` of 256 by its light: his own
 * colours in it, and past it the projection's */
static uint32_t his(uint32_t c, int far, int lit) {
	const uint32_t night = colour(1, 3, 12);
	int light = (int)((c & 0xFF) * 77 + (c >> 8 & 0xFF) * 151 + (c >> 16 & 0xFF) * 28) >> 8;
	uint32_t ghost = mix(colour(10, 34, 92), colour(176, 250, 255), light);
	int own = far < BRIGHT ? 256 : 256 - (far - BRIGHT) * 3;
	return mix(night, mix(ghost, c, own < 96 ? 96 : own), lit);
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
	const uint32_t night = colour(1, 3, 12);
	float back = smooth((float)t, 18, SHOWN + 6), size = 1.75f - .75f * back + .0005f * (float)t, reach = 30 * smooth((float)t, 0, SHOWS) + 330 * smooth((float)t, SHOWS, SHOWN);
	float shake = fired ? 3 * expf(-(float)fired / 4) : .9f * smooth((float)t, SHOWN, SHOWN + 30);
	float x = NEAR_X + (AWAY_X - NEAR_X) * back + shake * sinf((float)t * 2.3f), y = NEAR_Y + (AWAY_Y - NEAR_Y) * back + shake * cosf((float)t * 1.9f);
	/* (a tear in the picture of him, now and then) */
	unsigned beat = (unsigned)t >> 2;
	int torn = chance(beat, 0) > .74f ? (int)(chance(beat, 1) * EMU_H) : -99, by = (int)((chance(beat, 2) - .5f) * 26);
	int one = (int)(65536 / size), pulse = (int)(28 * sinf((float)t * .4f));
	uint8_t lit[FARTHEST];
	for (int i = 0; i < FARTHEST; ++i) lit[i] = (uint8_t)(255 * (1 - smooth((float)i, reach * .35f, reach)));
	for (int j = 0; j < EMU_H; ++j) {
		int down = (int)(((float)j - y) / size), v = MUZZLE_V + (down < CEL_H - MUZZLE_V ? down : -down), line = (j + (t >> 1)) % 3 ? 256 : 190;
		int u = (int)((MUZZLE_U - (x + (j >= torn && j < torn + 9 ? (float)by : 0)) / size) * 65536);
		for (int i = 0; i < EMU_W; ++i, u += one) {
			int cu = u >> 16, du = cu - MUZZLE_U, far = (int)sqrtf((float)(du * du + down * down));
			uint8_t p = A && A->whole && cu >= 0 && cu < CEL_W && v >= 0 && v < CEL_H ? A->px[fired > 0][v][cu] : 0;
			if (!p) { px[j * EMU_W + i] = night; continue; }
			int k = far < FARTHEST ? lit[far] : 0;
			if (far >= BRIGHT) k = k * line >> 8;
			px[j * EMU_W + i] = k ? his(A->hue[fired > 0][p], far, k + 1) : night;
		}
	}
	glow(px, x, y, (44 + (float)pulse * .2f) * size * smooth((float)t, 0, SHOWS), colour(255, 72, 168), .55f + (float)pulse * .004f);
	if (!fired) gathers(px, x, y, size, t, smooth((float)t, 8, SHOWS));
	/* (and his shot is all the light there is) */
	float r = 16 * expf((float)fired / 2.6f);
	for (int j = 0; fired && j < EMU_H; ++j) for (int i = 0; i < EMU_W; ++i) {
		float dx = (float)i - x, dy = (float)j - y, in = (r - sqrtf(dx * dx + dy * dy)) / (r * .45f);
		if (in > 0) px[j * EMU_W + i] = mix(px[j * EMU_W + i], 0xFFFFFF, (int)(256 * fminf(in, 1)));
	}
}
