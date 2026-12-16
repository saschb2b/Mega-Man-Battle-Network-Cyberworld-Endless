/* A clearing in Green Town's woods. Work in the source map's colour
 * indices up to the last step. Only the player's ROM supplies pixels.
 * See docs/rom/net-maps.md and docs/game/virus-partner.md. */
#include "hp_tiles.h"

#include <stdlib.h>
#include <string.h>
#include "area_src.h"
#include "den_habitat.h"

enum { W = HP_TW * 8, H = HP_TH * 8 };
typedef struct {
	AreaSrc town;
	uint8_t lawn[H][W];
} Meadow;

static uint8_t sample(const Meadow *m, int x, int y) {
	return m->town.idx[y * m->town.tw * 8 + x];
}

static void field(Meadow *m) {
	memset(m->lawn, 34, sizeof m->lawn);
	static const int beds[][2] = {
		{ -232,-16 }, { -176,-32 }, { -112,64 }, { -144,80 }, { -16,88 },
		{ 120,48 }, { 152,64 }, { 192,-8 }, { 224,-24 }, { 232,40 },
		{ -208,56 }, { -72,-40 }, { 40,-24 }, { 80,-48 }, { 16,56 },
		{ -176,72 }, { -128,-64 }, { 56,80 }, { 176,72 },
		{ 272,-16 }, { 248,56 }, { -48,112 }, { 48,112 }, { 256,72 }
	};
	for (int k = 0; k < 150; ++k) {
		int u = (k % 17) * 40 - 320 + (k * 17 % 4) * 8;
		int v = (k / 17) * 40 - 160 + (k * 19 % 5) * 8;
		for (int j = 0; j < 16; ++j)
			for (int i = 0; i < 32; ++i)
				m->lawn[H / 2 + v + j][W / 2 + u + i] = sample(m, 72 + i, 376 + j);
	}
	for (size_t k = 0; k < sizeof beds / sizeof beds[0]; ++k)
		for (int j = 0; j < 16; ++j)
			for (int i = 0; i < (k % 3 == 2 ? 24 : 56); ++i)
				m->lawn[H / 2 + beds[k][1] + j][W / 2 + beds[k][0] + i - 24] = sample(m, 496 + (k % 2 ? 55 - i : i), 584 + j);
}

/* Mirror the unbroken half of the Judge Tree's crown over the sign.
 * Layering the crowns hides the cut along the edges of the clearing. */
static void tree(Meadow *m, int u, int v) {
	for (int y = -160; y < 0; ++y) {
		if ((unsigned)(H / 2 + v + y) >= H) continue;
		for (int x = -104; x < 104; ++x) {
			int i = W / 2 + u + x, j = H / 2 + v + y;
			if ((unsigned)i >= W) continue;
			int a = x < 0 ? x + 104 : 103 - x;
			uint8_t c = sample(m, 120 + a, 296 + y);
			if (a > 72 && y > -136 && y < -16 && (c < 18 || c > 22)) c = 20;
			if (c >= 18 && c <= 22) m->lawn[j][i] = c;
		}
	}
}

static void pines(Meadow *m, int u, int v) {
	for (int j = 0; j < 72; ++j)
		for (int i = 0; i < 32; ++i) {
			uint8_t c = sample(m, 504 + i, 184 + j);
			if ((c >= 19 && c <= 22) || (c >= 116 && c <= 118))
				m->lawn[H / 2 + v - 72 + j][W / 2 + u - 16 + i] = c;
		}
}

/* Lily rafts from Green Town's pool. Let the dark open water join up
 * between them, with a narrow border of the lawn's own long grass. */
static void water(Meadow *m) {
	for (int v = -152; v < -24; ++v) {
		for (int u = -128; u < 152; ++u) {
			uint8_t *p = &m->lawn[H / 2 + v][W / 2 + u];
			if (!den_water(u, v)) {
				if (den_water(u, v - 4) || den_water(u, v + 4) || den_water(u + 6, v) || den_water(u - 6, v)) *p = (u + v) & 2 ? 36 : 37;
				continue;
			}
			/* Leave an uninterrupted lane across the cove. */
			int x = v < -87 ? u - 63 : -2 - u;
			int y = v < -87 ? v + 143 : v + 33;
			if (abs(x) + 2 * abs(y) > 61) { *p = 139; continue; }
			int c = sample(m, 432 + x, 448 + y);
			bool lily = (c >= 80 && c <= 84) || (c >= 161 && c <= 163) || c == 91 || (c >= 34 && c <= 37);
			*p = lily || c == 137 ? (uint8_t)c : 139;
		}
	}
}

/* Same source, two deliberate framings. At the clearing, the trees
 * frame the swing. At the cove, the lily rafts frame open water. */
static void backdrop(Meadow *m, bool pool, int u, int v) {
	field(m);
	for (int k = -1; k <= 1; ++k)
		tree(m, u + k * 120, v - 38 + abs(k) * 21);
	for (int i = 0; i < 5; ++i) {
		int side = i & 1 ? -1 : 1;
		pines(m, u + side * (122 - i * 18), v - 10 - 8 * i);
	}
	if (pool) water(m);
	else {
		pines(m, u - 122, v + 44);
		pines(m, u + 108, v + 24);
	}
	for (int j = 0; j < 2; ++j) {
		int side = j ? 1 : -1;
		pines(m, u + side * 119, v + 104);
		pines(m, u + side * 100, v + 131);
	}
}

bool den_playfield(uint32_t *pixels, bool pool) {
	Meadow *m = calloc(1, sizeof *m);
	if (!m) return false;
	bool ok = area_src_load(4, 0, &m->town) && m->town.tw >= 69 && m->town.th >= 75;
	if (ok) {
		int u = pool ? 77 : 0, v = pool ? -87 : 0;
		backdrop(m, pool, u, v);
		for (int j = 0; j < DEN_VIEW_H; ++j) {
			const uint8_t *row = &m->lawn[H / 2 + v - DEN_VIEW_H / 2 + j][W / 2 + u - DEN_VIEW_W / 2];
			for (int i = 0; i < DEN_VIEW_W; ++i) *pixels++ = m->town.colors[row[i]];
		}
	}
	area_src_free(&m->town);
	free(m);
	return ok;
}
