/* jack_in_diver.h */
#include "jack_in_diver.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "bn4_navis_other.h"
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
	for (int i = 0; i < COLOURS; ++i) {
		int r = pal[i] & 31, g = pal[i] >> 5 & 31, b = pal[i] >> 10 & 31;
		d->hue[i] = colour(r << 3 | r >> 2, g << 3 | g >> 2, b << 3 | b >> 2);
	}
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

/* Twice as large, `n` pixels a side in and `n` x 2 out: a corner between two
 * alike takes their colour (the rule known as Scale2x) */
static void doubled(const uint8_t *in, uint8_t *out, int n) {
	for (int v = 0; v < n; ++v) for (int u = 0; u < n; ++u) {
		uint8_t p = in[v * n + u], a = v ? in[(v - 1) * n + u] : p, d = v < n - 1 ? in[(v + 1) * n + u] : p;
		uint8_t c = u ? in[v * n + u - 1] : p, b = u < n - 1 ? in[v * n + u + 1] : p;
		uint8_t *o = out + (v * 2 * n + u) * 2;
		o[0] = c == a && c != d && a != b ? a : p;
		o[1] = a == b && a != c && b != d ? b : p;
		o[2 * n] = d == c && d != b && c != a ? c : p;
		o[2 * n + 1] = b == d && b != a && d != c ? d : p;
	}
}

bool diver_step(Diver *d) {
	static uint8_t once[CELL][CELL], twice[2 * CELL][2 * CELL];
	if (d->made == DIVER_POSES) return true;
	int k = d->made++;
	read_pose(d, k, once);
	doubled(once[0], twice[0], CELL);
	doubled(twice[0], d->px[k][0], 2 * CELL);
	int n = 0, x = 0, y = 0;
	for (int v = 0; v < PIXELS; ++v) for (int u = 0; u < PIXELS; ++u) if (d->px[k][v][u]) { ++n; x += u; y += v; }
	d->x[k] = n ? (float)x / (float)n : PIXELS / 2;
	d->y[k] = n ? (float)y / (float)n : PIXELS / 2;
	return d->made == DIVER_POSES;
}

void diver_draw(const Diver *d, uint32_t *px, DiverAt at, int strength, int blue) {
	enum { ONE = 65536, REACH = 24, OUTLINE = 1, LIT = 3 };   /* (LIT rows of the picture under his upper edge) */
	const uint32_t light = colour(190, 244, 255), haze = colour(52, 122, 214);
	const uint8_t *pose = d->px[at.pose][0];
	float roll = at.turn - drawn[at.pose].head, reach = at.size * REACH;
	int places = strength < 256 ? 1 : 4;   /* (looked at in a pixel: one will do for what is gone in a moment) */
	int cs = (int)(cosf(roll) / at.size * FINE * ONE), sn = (int)(sinf(roll) / at.size * FINE * ONE);
	int from_x = (int)fmaxf(at.x - reach, 0), to_x = (int)fminf(at.x + reach, EMU_W - 1), from_y = (int)fmaxf(at.y - reach, 0), to_y = (int)fminf(at.y + reach, EMU_H - 1);
	for (int j = from_y; j <= to_y; ++j) {
		float dy = (float)j + .25f - at.y, dx = (float)from_x + .25f - at.x - at.swing * (dy * dy) / (reach * reach);
		int u = (int)(d->x[at.pose] * ONE + dx * (float)cs + dy * (float)sn), v = (int)(d->y[at.pose] * ONE + dy * (float)cs - dx * (float)sn);
		for (int i = from_x; i <= to_x; ++i, u += cs, v -= sn) {
			int n = 0, line = 0, r = 0, g = 0, b = 0;
			for (int k = 0; k < places; ++k) {
				int a = k & 1, e = k >> 1, su = (u + (a * cs + e * sn) / 2) >> 16, sv = (v + (e * cs - a * sn) / 2) >> 16;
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
			uint32_t c = mix(mix(colour(r / n, g / n, b / n), light, edge ? 160 * (n - line) / places : 0), haze, blue);
			px[j * EMU_W + i] = mix(px[j * EMU_W + i], c, n * strength / places);
		}
	}
}
