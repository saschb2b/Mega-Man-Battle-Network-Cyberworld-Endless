/* The floor and banks of the Virus Den. Reuse the same 8x8s in the
 * colours of each clearing. Keep the second plane for the things growing
 * there and the return ring. See docs/game/virus-partner.md. */
#include "hp_tiles.h"

#include <stdlib.h>
#include <string.h>
#include "area_src.h"
#include "bytes.h"
#include "den_habitat.h"
#include "xchips_partner.h"

enum { EDGE = 8, LILY, BANKS };
typedef struct {
	HpTiles *art;
	AreaSrc src;
	bool full;
} Garden;

/* Green Town indices. In each clearing the first four inks are turf.
 * The edge bank carries the base colour of every clearing at its index,
 * then the lake, tree canopy and shallows. Leave bank ten for the pad. */
static const uint8_t colours[BANKS][15] = {
	[DEN_GREEN] = { 34,35,36,37, 19,20,21,22,116,117,118,86,90,92,93 },
	[DEN_ROCK]  = { 99,98,100,97, 0,0,0,0,0,0,103,105,68,67,65 },
	[DEN_TIDE]  = { 149,150,151,97 },
	[DEN_SKY]   = { 27,28,29,48, 48,27,28,29,31,86,64,65,66,67,68 },
	[DEN_SHADE] = { 142,55,56,54, 54,55,142,56,57,178,180,80,81,83,84 },
	[DEN_COAL]  = { 130,144,147,149, 144,145,146,147,183,180,136,90,91,92,93 },
	[DEN_FRUIT] = { 49,50,51,48, 32,34,36,37,116,117,118,80,81,83,84 },
	[EDGE]      = { 34,99,149,27,142,130,49,139, 18,19,20,21,22,137,161 },
	[LILY]      = { 34,35,36,37,80,81,82,83,84,91,137,161,162,163,139 }
};

static void palette(Garden *g, int bank, int ink, int index) {
	uint32_t c = g->src.colors[index];
	uint16_t gba = (uint16_t)(((c >> 19) & 31) | ((c >> 6) & 992) | ((c << 7) & 31744));
	put16(g->art->pal[bank] + ink * 2, gba);
}

static uint8_t sample(const Garden *g, int x, int y) {
	return g->src.idx[y * g->src.tw * 8 + x];
}

static void tile(Garden *g, int plane, int at, int bank, const uint8_t *pixels) {
	uint8_t data[32];
	HpTiles *a = g->art;
	for (int k = 0; k < 32; ++k)
		data[k] = (uint8_t)(pixels[2 * k] | pixels[2 * k + 1] << 4);
	int i = 0;
	while (i < a->count && memcmp(data, a->tiles[i], sizeof data)) ++i;
	if (i >= DEN_TILES) { g->full = true; return; }
	if (!i) return;
	if (i == a->count) memcpy(a->tiles[a->count++], data, sizeof data);
	a->map[plane][at] = (uint16_t)(i | bank << 12);
}

/* Blend along the contour halfway between the four sampled corners.
 * Give the canopy and the pool a little depth where they meet the lawn. */
static int coverage(int mask, int x, int y) {
	int top = (mask & 1 ? 16 - x : 0) + (mask & 2 ? x : 0);
	int bot = (mask & 4 ? 16 - x : 0) + (mask & 8 ? x : 0);
	return top * (16 - y) + bot * y;
}

static int shore(const enum DenLand corner[4], int x, int y) {
	int wet = 0, leaves = 0, count = 0;
	enum DenLand a = DEN_WOODS, b = DEN_WOODS;
	for (int k = 0; k < 4; ++k) {
		if (corner[k] == DEN_WOODS) leaves |= 1 << k;
		else if (corner[k] == DEN_LAKE) wet |= 1 << k;
		else {
			if (!a) a = corner[k];
			if (corner[k] == a) count |= 1 << k;
			else b = corner[k];
		}
	}
	int rough = ((x & 2) == (y & 2) ? -19 : 18) + ((y + x * 3) & 6);
	int lake = coverage(wet, x, y) + rough / 2;
	if (lake >= 104) return lake < 129 ? 14 : lake < 202 ? 15 : DEN_LAKE;
	int woods = coverage(leaves, x, y) + rough;
	if (woods > 86 || !a) return woods < 136 ? 13 : woods < 168 ? 12 : 11;
	return !b || coverage(count, x, y) + rough * 3 >= 128 ? a : b;
}

static int turf(const Garden *g, int bank, int col, int row, int i) {
	bool dry = bank == DEN_TIDE || bank == DEN_ROCK || bank == DEN_COAL;
	int x = (col + row / 4 * 3) % (dry ? 5 : 6), y = (row + col / 6 * 2) % 4;
	if (dry) {
		if (x == 0 || y == 3 || (bank == DEN_COAL && ((row * 3 + col) % 4))) return 1;
		int ink = sample(g, 744 + x * 8 + i % 8, 344 + y * 8 + i / 8);
		return ink >= 149 && ink <= 151 ? ink - 148 : 1;
	}
	if (x >= 4 || y >= 2) return 1;
	return sample(g, 72 + x * 8 + i % 8, 376 + y * 8 + i / 8) - 33;
}

static void ground(Garden *g, int col, int row) {
	int u = (col - HP_TW / 2) * 8, v = (row - HP_TH / 2) * 8;
	enum DenLand c[] = { den_land(u, v), den_land(u + 8, v), den_land(u, v + 8), den_land(u + 8, v + 8) };
	bool plain = c[0] == c[1] && c[0] == c[2] && c[0] == c[3];
	uint8_t pixels[64];
	int bank = EDGE;
	if (!plain) {
		for (int i = 0; i < 64; ++i) pixels[i] = (uint8_t)shore(c, i % 8 * 2 + 1, i / 8 * 2 + 1);
	} else if (c[0] == DEN_WOODS) {
		/* Under the pines, overlap the Judge Tree's leaf clusters. */
		int x = 144 + (col + row / 8 * 5) % 8 * 8, y = 160 + (row + col / 8 * 3) % 8 * 8;
		for (int i = 0; i < 64; ++i) {
			int k = sample(g, x + i % 8, y + i / 8);
			pixels[i] = (uint8_t)(k >= 18 && k <= 22 ? k - 9 : 11);
		}
	} else if (c[0] == DEN_LAKE) memset(pixels, DEN_LAKE, sizeof pixels);
	else {
		bank = c[0];
		for (int i = 0; i < 64; ++i) pixels[i] = (uint8_t)turf(g, bank, col, row, i);
	}
	tile(g, 0, row * HP_TW + col, bank, pixels);
}

typedef struct {
	int x, y, w, h; /* measured on the source map */
	uint8_t index[16];
} Plant;

/* A mask in the map's own inks. The same pines can grow in green,
 * bright sun, or the long shadows on the east side. */
static const Plant pine = { 504,184,32,72, { [5] = 19,20,21,22,116,117,118 } };
static const Plant bloom = { 496,584,56,16, { [12] = 86,90,92,93 } };
static const Plant lilies = { 384,424,96,48, { [1] = 34,35,36,37,80,81,82,83,84,91,137 } };
static const Plant raft = { 416,436,32,24, { [1] = 34,35,36,37,80,81,82,83,84,91,137 } };
static const Plant palm = { 440,136,64,64, { [5] = 11,12,13,14,15,41,42,193,194,195,196 } };
static const Plant apple = { 432,344,32,48, { [5] = 176,178,180,182,187,189,190 } };
static const Plant breeze = { 12,372,48,32, { [5] = 108, [11] = 96 } };
static const Plant stones = { 656,256,40,40, { [5] = 17,18,19,20,21,22 } };
static const Plant crag = { 656,256,80,72, { [5] = 17,18,19,20,21,22 } };

/* The rocks in the seal pen share a midtone with the floor.
 * Keep it inside the outline, let the grass through outside it. */
static bool rock_end(const Garden *g, int x, int y, int dx) {
	for (int i = x + dx; i >= crag.x && i < crag.x + crag.w; i += dx) {
		int k = sample(g, i, y);
		if (k != 19) return k >= 17 && k <= 22;
	}
	return false;
}

static int detail(const Garden *g, const Plant *p, const uint8_t mask[256], int a, int b) {
	if (p == &lilies && abs(a - 48) + 2 * abs(b - 24) > 46) return 0;
	if (p == &raft && abs(a - 16) + abs(b - 12) > 16) return 0;
	if (p == &stones) {
		if (b < 4) return 0;
		a *= 2;
		b = 2 * (b - 4);
	}
	int x = p->x + a, y = p->y + b;
	int ink = mask[sample(g, x, y)];
	if ((p == &crag || p == &stones) && ink == 7 &&
		(!rock_end(g, x, y, -1) || !rock_end(g, x, y, 1))) return 0;
	return ink;
}

static void stamp(Garden *g, const Plant *p, int bank, int u, int v) {
	int x = HP_TW / 2 + u / 8 - p->w / 16, y = HP_TH / 2 + v / 8 - p->h / 8;
	uint8_t mask[256] = { 0 };
	for (int i = 1; i < 16; ++i)
		if (p->index[i]) mask[p->index[i]] = (uint8_t)i;
	if (p == &bloom) mask[91] = 13;
	if (p == &apple) {
		for (int k = 176; k <= 186; ++k) mask[k] = (uint8_t)(5 + (k - 176) / 3);
		mask[188] = 9;
	}
	if (p == &palm) mask[40] = 10;
	for (int j = 0; j < p->h / 8; ++j) {
		for (int i = 0; i < p->w / 8; ++i) {
			if ((unsigned)(x + i) >= HP_TW || (unsigned)(y + j) >= HP_TH) continue;
			uint8_t pixels[64];
			for (int k = 0; k < 64; ++k) {
				int a = i * 8 + k % 8, b = j * 8 + k / 8;
				pixels[k] = (uint8_t)detail(g, p, mask, a, b);
			}
			tile(g, 1, (y + j) * HP_TW + x + i, bank, pixels);
		}
	}
}

/* Add the taller trees last, only where their entire crown has room.
 * Stagger the rows and keep the forest back from both shores. */
static bool open_woods(const Garden *g, int u, int v) {
	int at = (HP_TH / 2 + v / 8 - 1) * HP_TW + HP_TW / 2 + u / 8;
	for (int j = 0; j < 9; ++j) {
		for (int i = -2; i < 2; ++i) {
			int k = at - j * HP_TW + i;
			if ((unsigned)k >= HP_CELLS) continue;
			if (g->art->map[1][k] || (g->art->map[0][k] >> 12) != EDGE) return false;
			if (den_land(u + i * 8, v - j * 8) != DEN_WOODS) return false;
		}
	}
	return true;
}

static void forest(Garden *g) {
	for (int pass = 0; pass < 3; ++pass) {
		for (int j = 0; j < 14; ++j) {
			for (int i = 0; i < 19; ++i) {
				int u = i * 40 + (j * 3 + pass) % 4 * 8 - 376;
				int v = j * 40 - 208 + (i * 3 + j * 2 + pass) % 5 * 8;
				if (open_woods(g, u, v)) stamp(g, &pine, DEN_GREEN, u, v);
			}
		}
	}
}

static void commons(Garden *g) {
	stamp(g, &lilies, LILY, 48, -56);
	stamp(g, &raft, LILY, -40, -64);
	if (den_lives_here(2)) stamp(g, &raft, LILY, -72, -80);
	if (den_lives_here(14)) stamp(g, &raft, LILY, -24, -88);
	if (den_lives_here(15)) stamp(g, &raft, LILY, 16, -96);
	stamp(g, &bloom, DEN_GREEN, -184, -16);
	stamp(g, &bloom, DEN_GREEN, -144, 56);
	stamp(g, &bloom, DEN_GREEN, -56, 32);
	stamp(g, &bloom, DEN_GREEN, 32, -8);
	stamp(g, &bloom, DEN_GREEN, -8, 72);
}

/* Follow the outside bank, not a row of objects at the feet of each
 * resident. A gap in the tree line remains a good way to find the path. */
static void homes(Garden *g) {
	static const struct { int ai, u, v; } trees[] = {
		{ 4,48,240 }, { 16,-16,232 }, { 16,-48,256 },
		{ 12,-104,248 }, { 11,-168,232 }, { 8,-208,208 },
		{ 5,344,-8 }, { 25,328,72 }, { 26,360,104 }, { 26,296,168 },
		{ 3,264,176 }, { 29,216,208 }, { 29,176,232 },
		{ 19,136,216 }, { 19,104,240 }
	};
	for (size_t i = 0; i < sizeof trees / sizeof trees[0]; ++i) {
		int ai = trees[i].ai;
		if (!den_lives_here(ai)) continue;
		int bank = den_native(ai) == DEN_COAL ? DEN_FRUIT : DEN_SHADE;
		stamp(g, &pine, bank, trees[i].u, trees[i].v);
	}
	for (int ai = 1; ai <= PARTNER_FAMILIES; ++ai) {
		if (!den_lives_here(ai)) continue;
		DenPoint p = den_home(ai);
		enum DenLand land = den_native(ai);
		if (land == DEN_FRUIT || land == DEN_SHADE) {
			stamp(g, &bloom, land, p.u - 8, p.v + 24);
			if (land == DEN_FRUIT) stamp(g, &bloom, DEN_GREEN, p.u + 56, p.v + 8);
		}
	}
}

static bool source(Garden *g, int group, int number, int tw, int th) {
	area_src_free(&g->src);
	return area_src_load(group, number, &g->src) && g->src.tw >= tw && g->src.th >= th;
}

static bool planted(enum DenLand land) {
	for (int ai = 1; ai <= PARTNER_FAMILIES; ++ai)
		if (den_lives_here(ai) && den_native(ai) == land) return true;
	return false;
}

static bool orchard(Garden *g) {
	if (!planted(DEN_FRUIT) && !planted(DEN_SHADE)) return true;
	if (!source(g, 0, 0, 58, 49)) return false;
	if (den_lives_here(22)) stamp(g, &apple, DEN_FRUIT, -328, 0);
	if (den_lives_here(21)) stamp(g, &apple, DEN_FRUIT, -328, 64);
	if (den_lives_here(20)) stamp(g, &apple, DEN_FRUIT, -296, 136);
	for (int i = 0; den_landmark(i); ++i) {
		const DenLandmark *m = den_landmark(i);
		if (m->land == DEN_FRUIT || m->land == DEN_SHADE)
			stamp(g, &apple, m->land, m->foot.u, m->foot.v);
	}
	return true;
}

static bool ridge(Garden *g) {
	if (!planted(DEN_SKY)) return true;
	if (!source(g, 5, 0, 8, 51)) return false;
	for (int ai = 1; ai <= PARTNER_FAMILIES; ++ai) {
		if (!den_lives_here(ai) || den_native(ai) != DEN_SKY) continue;
		DenPoint p = den_home(ai);
		stamp(g, &breeze, DEN_SKY, p.u - 8, p.v + (ai == 7 ? 8 : 32));
		if (ai != 18) stamp(g, &breeze, DEN_SKY, p.u - 56, p.v + (ai == 9 ? 0 : 16));
	}
	return true;
}

static bool shore_plants(Garden *g) {
	if (!planted(DEN_ROCK) && !planted(DEN_TIDE) && !planted(DEN_COAL)) return true;
	if (!source(g, 3, 2, 92, 41)) return false;
	for (int i = 5; i < 16; ++i) palette(g, DEN_TIDE, i, palm.index[i]);
	for (int i = 5; i <= 10; ++i) palette(g, DEN_ROCK, i, crag.index[i]);
	if (den_lives_here(4)) stamp(g, &stones, DEN_COAL, 16, 208);
	if (den_lives_here(11)) stamp(g, &stones, DEN_COAL, -128, 208);
	for (int ai = 1; ai <= PARTNER_FAMILIES; ++ai) {
		if (!den_lives_here(ai)) continue;
		DenPoint p = den_home(ai);
		if (den_native(ai) == DEN_TIDE) stamp(g, &palm, DEN_TIDE, p.u - 8, p.v - (ai == 14 ? 40 : 32));
		if (den_native(ai) == DEN_ROCK) stamp(g, &crag, DEN_ROCK, p.u - (ai == 27 ? 32 : 64), p.v - (ai == 28 ? 24 : 16));
	}
	for (int i = 0; den_landmark(i); ++i) {
		const DenLandmark *m = den_landmark(i);
		if (m->land == DEN_ROCK || m->land == DEN_COAL)
			stamp(g, &stones, m->land, m->foot.u, m->foot.v);
	}
	return true;
}

bool den_meadow(HpTiles *art) {
	Garden g = { .art = art };
	bool ok = orchard(&g) && ridge(&g) && shore_plants(&g) && source(&g, 4, 0, 98, 75);
	if (ok) {
		for (int b = 1; b < BANKS; ++b)
			for (int k = 0; k < 15; ++k)
				if (colours[b][k]) palette(&g, b, k + 1, colours[b][k]);
		art->banks = BANKS;
		for (int y = 0; y < HP_TH; ++y)
			for (int x = 0; x < HP_TW; ++x) ground(&g, x, y);
		commons(&g);
		homes(&g);
		forest(&g);
	}
	area_src_free(&g.src);
	return ok && !g.full;
}
