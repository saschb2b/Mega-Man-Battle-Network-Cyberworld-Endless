/* A clearing in Green Town's woods. Work in the source map's colour
 * indices up to the last step. Only the player's ROM supplies pixels.
 * See docs/rom/net-maps.md and docs/game/virus-partner.md. */
#include "hp_tiles.h"

#include <stdlib.h>
#include <string.h>
#include "area_src.h"
#include "bytes.h"

enum { W = HP_TW * 8, H = HP_TH * 8 };
typedef struct {
	AreaSrc town;
	uint8_t lawn[H][W];
} Meadow;

/* A whole clearing across the camera, with a bay at the north and a
 * shady cove in the south. The return ring is well inside the west edge. */
bool den_water(int u, int v) {
	int x = u - 32, y = 2 * (v + 88);
	int a = u + 40, b = 2 * (v + 84);
	return x * x + y * y < 11236 || a * a + b * b < 3600;
}

/* The same banks for the whole family. Push the tree line out to
 * make room first for the flowers, then the grove, then the far bank. */
static int east(void) {
	static const int edge[] = { 88, 168, 248, 304 };
	return edge[den_stage()];
}

static int south(void) { return 80 + 16 * den_stage(); }

bool den_floor(int cx, int cy) {
	int u = (cx + cy) * 8 + 8, v = (cy - cx) * 4;
	if (abs(u - DEN_JUKE_X - DEN_JUKE_Y) < 17 && abs(v - (DEN_JUKE_Y - DEN_JUKE_X) / 2) < 10) return false;
	return u > -256 && u < east() && v > -112 && v < south() &&
		2 * abs(v) - u < 376 && u + 2 * abs(v) < east() + 120 &&
		!den_water(u, v) && (u < east() - 72 || v < south() - 24) &&
		(u > -168 || v > -32) && (u < east() - 64 || v > -24);
}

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

static void woods(Meadow *m) {
	for (int i = -384; i <= 384; i += 128) tree(m, i, -96 + abs(i / 16) % 16);
	tree(m, -344, 16);
	tree(m, east() + 104, 8);
	tree(m, -352, 128);
	tree(m, east() + 104, 136);
	static const int row[][2] = {
		{ -288,104 }, { -272,-32 }, { -232,-56 }, { -216,-32 }, { -176,-40 }, { -152,-96 },
		{ -112,-88 }, { -72,-112 }, { 128,-96 }, { 160,-88 },
		{ -312,80 }, { -336,56 }, { -360,32 }, { -224,144 }, { -248,128 }, { -272,112 }
	};
	for (size_t k = 0; k < sizeof row / sizeof row[0]; ++k) pines(m, row[k][0], row[k][1]);
	for (int i = 0; i < 4; ++i) {
		pines(m, east() + 16 + 24 * i, 80 - 24 * i);
		pines(m, east() - 88 + 32 * i, south() + 56 - 8 * i);
	}
	pines(m, east() - 32, -40);
	pines(m, east() - 64, -32);
	for (int i = -384; i <= 384; i += 128) tree(m, i, south() + 168 + i / 16 % 16);
}

/* Lily rafts from Green Town's pool. Let the dark open water join up
 * between them, with a narrow border of the lawn's own long grass. */
static void water(Meadow *m, bool open) {
	for (int v = -152; v < -24; ++v) {
		for (int u = -128; u < 152; ++u) {
			uint8_t *p = &m->lawn[H / 2 + v][W / 2 + u];
			if (!den_water(u, v)) {
				if (den_water(u, v - 4) || den_water(u, v + 4) || den_water(u + 6, v) || den_water(u - 6, v)) *p = (u + v) & 2 ? 36 : 37;
				continue;
			}
			int x = 56 - u, y = v + 72;
			if (u < 0) { x = u + 48; y = v + 96; }
			if (open) {
				/* Leave an uninterrupted lane across the cove. */
				if (v < -87) { x = u - 63; y = v + 143; }
				else { x = -2 - u; y = v + 33; }
			}
			if (abs(x) + 2 * abs(y) > 61) { *p = 139; continue; }
			int c = sample(m, 432 + x, 448 + y);
			bool lily = (c >= 80 && c <= 84) || (c >= 161 && c <= 163) || c == 91 || (c >= 34 && c <= 37);
			*p = lily || c == 137 ? (uint8_t)c : 139;
		}
	}
}

/* Real-world maps have 256 inks per tile. The Net takes fifteen.
 * Pick one bank for each tile and deduplicate the result. */
enum { FOLIAGE_BANKS = 9 };  /* 0 is sky, 10 and 11 are the ring */
typedef struct { uint8_t ink[256], used; } Palette;

static bool convert(const uint8_t *p, Palette *bank, uint8_t tile[32]) {
	Palette next = *bank;
	for (int j = 0; j < 8; ++j) {
		uint8_t row[8];
		for (int i = 0; i < 8; ++i) {
			int k = p[j * W + i];
			if (!next.ink[k]) {
				if (next.used >= 15) return false;
				next.ink[k] = ++next.used;
			}
			row[i] = next.ink[k];
		}
		for (int i = 0; i < 4; ++i) tile[4 * j + i] = (uint8_t)(row[2 * i] | row[2 * i + 1] << 4);
	}
	*bank = next;
	return true;
}

static void colours(HpTiles *art, const AreaSrc *a, const Palette *pal) {
	for (int i = 0; i < FOLIAGE_BANKS && pal[i].used; ++i) {
		for (int k = 0; k < 256; ++k) {
			if (!pal[i].ink[k]) continue;
			uint32_t c = a->colors[k];
			uint16_t gba = (uint16_t)(((c >> 19) & 31) | ((c >> 6) & 992) | ((c << 7) & 31744));
			put16(art->pal[i + 1] + pal[i].ink[k] * 2, gba);
		}
		art->banks = i + 2;
	}
}

/* The Net's map entry can flip an 8x8, including at a canopy's seam. */
static int mirror(uint8_t tile[32]) {
	uint8_t other[32];
	for (int k = 0; k < 32; ++k) {
		uint8_t px = tile[k ^ 3];
		other[k] = (uint8_t)((px >> 4) | (px << 4));
	}
	if (memcmp(tile, other, 32) <= 0) return 0;
	memcpy(tile, other, 32);
	return 0x400;
}

static bool pack(Meadow *m, HpTiles *art) {
	Palette pal[FOLIAGE_BANKS] = { 0 };
	for (int i = 0; i < HP_CELLS; ++i) {
		const uint8_t *p = &m->lawn[i / HP_TW * 8][i % HP_TW * 8];
		uint8_t tile[32];
		int b = 0, t = 1;
		while (b < FOLIAGE_BANKS && !convert(p, &pal[b], tile)) ++b;
		if (b == FOLIAGE_BANKS) return false;
		int flip = mirror(tile);
		while (t < art->count && memcmp(art->tiles[t], tile, 32)) ++t;
		if (t >= DEN_TILES) return false;
		if (t == art->count) memcpy(art->tiles[art->count++], tile, 32);
		art->map[0][i] = (uint16_t)(t | flip | (b + 1) << 12);
	}
	colours(art, &m->town, pal);
	return true;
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
	if (pool) water(m, true);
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

bool den_meadow(HpTiles *art) {
	Meadow *m = calloc(1, sizeof *m);
	if (!m) return false;
	bool ok = area_src_load(4, 0, &m->town) && m->town.tw >= 69 && m->town.th >= 75;
	if (ok) {
		field(m);
		woods(m);
		water(m, false);
		ok = pack(m, art);
	}
	area_src_free(&m->town);
	free(m);
	return ok;
}
