/* jack_in_diver.h */
#include "jack_in_diver.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "bn4_navis_other.h"
#include "doubled.h"
#include "emu.h"
#include "gfx.h"
#include "jack_in_art.h"
#include "look_apply.h"
#include "rom.h"

/* A pose is kept FINE times as large as it is drawn, its steps rounded off
 * into slopes, with a clear edge all round */
enum { FINE = 4, CELL = 32 + 2, PIXELS = CELL * FINE, COLOURS = 16 };

struct Diver {
	Sprite *sprite;
	uint32_t hue[COLOURS];
	uint8_t px[DIVER_POSES][PIXELS][PIXELS];   /* its palette's numbers, 0 where he is not */
	float x[DIVER_POSES], y[DIVER_POSES];      /* the middle of him, in those */
	int made;
};

/* The frames: where the 32 x 32 pixels he fills begin, from the ground under
 * his feet, how many of its rows are above that ground's shadow, and which
 * way his head points as he is drawn */
static const struct { uint8_t anim, frame; int8_t x, y, rows; bool mirrored; float head; } drawn[DIVER_POSES] = {
	[DIVER_LEAPS] = { BN4_OW_ANIM_LEAPS, 0, -20, -33, 32, false, .15f },
	[DIVER_TUCKS] = { BN4_OW_ANIM_FALLS, 0, -13, -29, 29, true, 2.2f },
	[DIVER_DIVES] = { BN4_OW_ANIM_FALLS, 1, -16, -32, 32, true, 2.5f },
	[DIVER_KICKS] = { BN4_OW_ANIM_FALLS, 2, -16, -31, 31, true, 2.35f },
	[DIVER_LANDS] = { BN4_OW_ANIM_HOPS, 1, -14, -17, 32, false, 0 },
};

Diver *diver_begin(const Look *worn) {
	const XRom *bn4 = &XR[XROM_BN4_RED_SUN_US];
	uint16_t pal[COLOURS];
	Sprite *s = bn4->data ? sprite_get_rom(bn4->data, bn4->layout->sprite_lists, SPR_NPC, BN4_OW_MEGAMAN) : NULL;
	Diver *d = s && look_palette_of(worn, LOOK_SPRITE_FIELD, pal) ? calloc(1, sizeof *d) : NULL;
	if (!d) return NULL;
	d->sprite = s;
	for (int i = 0; i < COLOURS; ++i) d->hue[i] = from_555(pal[i]);
	return d;
}

void diver_free(Diver *d) { free(d); }

/* A pose as its sprite has it, its colours' numbers for its colours */
static void read_pose(Diver *d, int pose, uint8_t out[CELL][CELL]) {
	static uint32_t px[CELL][CELL];
	uint8_t pal[2 * COLOURS] = { 0 };
	for (int i = 0; i < COLOURS; ++i) pal[2 * i] = (uint8_t)i;
	memset(px, 0, sizeof px);
	gfx_draw_into(px[0], CELL, CELL, CELL * 4);
	sprite_draw_into_as(d->sprite, drawn[pose].anim, drawn[pose].frame, 1 - drawn[pose].x, 1 - drawn[pose].y, pal);
	gfx_draw_into(NULL, 0, 0, 0);
	for (int v = 0; v < CELL; ++v) for (int u = 0; u < CELL; ++u) {
		bool his = v >= 1 && v <= drawn[pose].rows && u >= 1 && u < CELL - 1;
		out[v][drawn[pose].mirrored ? CELL - 1 - u : u] = his ? (uint8_t)(px[v][u] >> 27) : 0;
	}
}

bool diver_step(Diver *d) {
	static uint8_t once[CELL][CELL], twice[2 * CELL][2 * CELL];
	if (d->made == DIVER_POSES) return true;
	int k = d->made++;
	read_pose(d, k, once);
	doubled(once[0], CELL, CELL, twice[0]);
	doubled(twice[0], 2 * CELL, 2 * CELL, d->px[k][0]);
	int n = 0, x = 0, y = 0;
	for (int v = 0; v < PIXELS; ++v) for (int u = 0; u < PIXELS; ++u) if (d->px[k][v][u]) { ++n; x += u; y += v; }
	d->x[k] = n ? (float)x / (float)n : PIXELS / 2;
	d->y[k] = n ? (float)y / (float)n : PIXELS / 2;
	return d->made == DIVER_POSES;
}

static int floored(int a, int b) { return a / b - (a % b < 0); }   /* (`b` over 0) */

/* `*first` to `*last` cut down to the steps n at which `at + n * by` is from
 * `low` to before `high` */
static void within(int at, int by, int low, int high, int *first, int *last) {
	int from = by > 0 ? -floored(at - low, by) : by < 0 ? floored(at - high, -by) + 1 : 0;
	int to = by > 0 ? floored(high - 1 - at, by) : by < 0 ? floored(at - low, -by) : at >= low && at < high ? *last : -1;
	if (from > *first) *first = from;
	if (to < *last) *last = to;
}

void diver_draw(const Diver *d, uint32_t *px, DiverAt at, int strength, int blue) {
	enum { ONE = 65536, REACH = 24, OUTLINE = 1, LIT = 3 };   /* (LIT rows of the picture under his upper edge) */
	const uint32_t light = colour(190, 244, 255), haze = colour(52, 122, 214);
	const uint8_t *pose = d->px[at.pose][0];
	float roll = at.turn - drawn[at.pose].head, reach = at.size * REACH;
	/* (in a pixel he is looked at in four places; one will do for what is gone in a moment) */
	const int twice = strength < 256 ? 0 : 2, places = 1 << twice;
	static const int nth[5] = { 0, 65536, 32768, 21846, 16384 };   /* (a sum of n as one of them: a division takes a PSP longer than all the rest) */
	int cs = (int)(cosf(roll) / at.size * FINE * ONE), sn = (int)(sinf(roll) / at.size * FINE * ONE), far = (abs(cs) + abs(sn)) / 2;
	int du[4], dv[4];
	for (int k = 0; k < places; ++k) { int a = k & 1, e = k >> 1; du[k] = (a * cs + e * sn) / 2; dv[k] = (e * cs - a * sn) / 2; }
	int from_x = (int)larger(at.x - reach, 0), to_x = (int)smaller(at.x + reach, EMU_W - 1), from_y = (int)larger(at.y - reach, 0), to_y = (int)smaller(at.y + reach, EMU_H - 1);
	for (int j = from_y; j <= to_y; ++j) {
		float dy = (float)j + .25f - at.y, dx = (float)from_x + .25f - at.x - at.swing * (dy * dy) / (reach * reach);
		int u = (int)(d->x[at.pose] * ONE + dx * (float)cs + dy * (float)sn), v = (int)(d->y[at.pose] * ONE + dy * (float)cs - dx * (float)sn);
		int first = 0, last = to_x - from_x;   /* (of the row's pixels, those that look at the pose at all) */
		within(u, cs, -far, PIXELS * ONE + far, &first, &last);
		within(v, -sn, -far, PIXELS * ONE + far, &first, &last);
		if (first > last) continue;
		u += first * cs;
		v -= first * sn;
		for (uint32_t *to = px + j * EMU_W + from_x + first, *end = px + j * EMU_W + from_x + last; to <= end; ++to, u += cs, v -= sn) {
			int n = 0, line = 0, r = 0, g = 0, b = 0;
			for (int k = 0; k < places; ++k) {
				int su = (u + du[k]) >> 16, sv = (v + dv[k]) >> 16;
				uint8_t p = (unsigned)su < PIXELS && (unsigned)sv < PIXELS ? pose[sv * PIXELS + su] : 0;
				if (!p) continue;
				++n;
				line += p == OUTLINE;
				r += (int)(d->hue[p] & 0xFF);
				g += (int)(d->hue[p] >> 8 & 0xFF);
				b += (int)(d->hue[p] >> 16 & 0xFF);
			}
			if (!n) continue;
			int au = (u - LIT * sn) >> 16, av = (v - LIT * cs) >> 16;
			bool edge = (unsigned)au >= PIXELS || (unsigned)av >= PIXELS || !pose[av * PIXELS + au];
			uint32_t c = n > 1 ? colour(r * nth[n] >> 16, g * nth[n] >> 16, b * nth[n] >> 16) : colour(r, g, b);
			if (edge) c = mix(c, light, 160 * (n - line) >> twice);
			*to = mix(*to, mix(c, haze, blue), n * strength >> twice);
		}
	}
}
