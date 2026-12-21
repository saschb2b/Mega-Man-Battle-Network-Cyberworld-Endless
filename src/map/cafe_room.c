/* The NetCafe boardwalk. Cut the kitchen and stools from the
 * Hikari house, books and upholstery from the school. Like the Virus Den,
 * pack the town colours back into BN6's two 4-bit map planes. */
#include "hp_tiles.h"

#include <stdlib.h>
#include <string.h>
#include "area_src.h"
#include "bytes.h"

enum { W = 576, H = 528, BANKS = 10 };
enum { HOUSE = 0, VINE, SCHOOL = 256, BEDROOM = 512, HALL = 768, COURT = 1024, INKS = 1280 };
typedef struct {
	AreaSrc src;
	uint16_t picture[H][W];
	uint32_t ink[INKS];
	uint8_t nearest[INKS][BANKS];
	unsigned cost[INKS][BANKS];
} CafeArt;

static int porch(int x, int y) {
	if (x >= -160 && x < -80 && abs(y) <= 48) return 1;
	if (x >= -80 && x < -64 && abs(y) <= 24) return 2;
	if (x >= -64 && x < 96 && y >= -80 && y < 96) return 3;
	if (x >= 96 && x < 192 && y >= -80 && y < 80) return 4;
	if (x >= 0 && x < 104 && y >= 80 && y < 168) return 5;
	return 0;
}

/* Keep plant feet and furniture on the same grid as their barriers.
 * The order queue ends at -16. The whole length of y = 0 is open. */
static const struct { int x, y, kind; } pots[] = {
	{ 80,-48,HOUSE }, { 160,-48,COURT }, { 176,64,COURT },
	{ 16,64,HALL }, { 80,72,VINE }
};

static bool table(int x, int y) {
	/* Both seats share the table's centre line. */
	return abs(x) <= 12 && abs(y) <= 28;
}

bool cafe_floor(int cx, int cy) {
	int x = 8 * cx + 4, y = 8 * cy + 4;
	if (!porch(x, y)) return false;
	if (x >= -64 && x < 56 && y < -16) return false;
	for (size_t i = 0; i < sizeof pots / sizeof pots[0]; ++i)
		if (abs(x - pots[i].x) < 8 && abs(y - pots[i].y) < 8) return false;
	if (x >= 56 && y < -64) return false;
	if (x >= 176) return false;
	if (table(x + 32, y - 64) || table(x - 128, y - 48)) return false;
	return !(x >= 16 && x < 80 && y >= 88 && y < 144);
}

static void dot(CafeArt *r, int u, int v, int c) {
	if ((unsigned)(u + W / 2) < W && (unsigned)(v + H / 2) < H && c)
		r->picture[H / 2 + v][W / 2 + u] = (uint16_t)c;
}

static int sample(const CafeArt *r, int x, int y) {
	return r->src.idx[y * 8 * r->src.tw + x];
}

static int deck(int u, int v) { return porch((u >> 1) - v, (u >> 1) + v); }

static int carpet(int x, int y, int c) {
	bool lounge = x >= 0 && x < 96 && y >= 72;
	if (lounge || (y >= 16 && (x < 0 || x >= 96))) {
		int a = lounge ? abs(x - 48) - 46 : abs(x - (x < 0 ? -32 : 128)) - 27;
		int b = lounge ? abs(y - 116) - 40 : abs(y - (x < 0 ? 64 : 48)) - 27;
		int d = a > b ? a : b;
		if (d < 0) c = d == -1 ? 43 : d == -2 || d == -5 ? 101 : d == -3 ? 102 : 103;
	}
	return c;
}

static void boards(CafeArt *r) {
	static const int edge[] = { 48,41,43,43,54,34,32,13,34,35,54,63 };
	for (int v = -144; v < 152; ++v) {
		for (int u = -232; u < 280; ++u) {
			int k = deck(u, v);
			if (!k) continue;
			int x = (u >> 1) - v, y = (u >> 1) + v;
			int c = sample(r, 232 + (u & 31), 172 + (v & 15));
			if (k == 2) c = (x & 7) == 0 ? 35 : (x & 7) == 1 ? 13 : 15;
			if (k == 1) c = (x ^ y) & 8 ? 104 : 105;
			c = carpet(x, y, c);
			if (!deck(u, v - 1) || !deck(u, v - 2)) c = 43;
			if (!deck(u, v - 3) && deck(u, v - 2)) c = 48;
			dot(r, u, v, c);
			if (!deck(u, v + 1))
				for (int i = 0; i < 12; ++i) dot(r, u, v + i, edge[i]);
		}
	}
}

/* The bar faces the arriving guests. The counter curves away from
 * the old wall on the left, leaving Mr.Prog room at the register. */
static void bar(CafeArt *r) {
	for (int x = 160; x < 264; ++x) {
		int d = (x - 160) / 2;
		for (int y = 49 + d; y <= 161; ++y) {
			int c = sample(r, x, y);
			if (x >= 240 && y >= 145 - (x - 240) / 2) continue;
			if (c == 1 || c == 3 || (c >= 49 && c <= 52)) continue;
			dot(r, 168 - x, y - 152, c);
		}
	}
	/* Frame the open end. Keep the oven and tiles inside the hatch. */
	for (int k = 0; k < 2; ++k)
		for (int i = 0; i < 6; ++i)
			for (int j = 0; j < (k ? 80 : 40); ++j) {
				int c = i == 0 || i == 5 ? 43 : i == 1 ? 84 : 41;
				dot(r, -101 + k * 109 + i, -16 - k * 10 - j, c);
			}
}

/* Striped valance with a scalloped lip over the serving hatch. */
static void shade(CafeArt *r) {
	for (int x = 0; x < 128; ++x) {
		int u = x - 104, v = -48 - x / 2;
		bool red = (x / 8) % 2;
		for (int h = 0; h <= 24; ++h) {
			int k = v - h;
			int c = h == 24 || !x ? 43 : red ? (h < 12 ? 18 : 17) : (h < 12 ? 26 : 6);
			dot(r, u - h, k, c);
			dot(r, u - h, k + 1, c);
			dot(r, u - h, k + 2, c);
		}
		int end = 7 - (abs(2 * (x % 8) - 7) / 3);
		for (int h = 1; h <= end; ++h)
			dot(r, u, v + h, h == end ? 43 : red ? 20 : 84);
	}
}

/* Let the Hikari kitchen's trailing vine spill over the rim of
 * the living room pot, away from the table and the lounge rug. */
static void vine(CafeArt *r, int u, int v) {
	for (int y = 176; y <= 188; ++y) {
		for (int x = 53; x <= 68; ++x) {
			int c = sample(r, x, y);
			if (c >= 6 && c <= 12) dot(r, u + x - 61, v + y - 177, c);
		}
	}
	for (int y = 82; y <= 110; ++y) {
		for (int x = 280; x <= 299; ++x) {
			int c = sample(r, x, y);
			if ((c >= 96 && c <= 99) || (c >= 6 && c <= 11))
				dot(r, u + 287 - x, v + y - 96, c);
		}
	}
}

/* The picture over the Hikari house planter shares the dark green of
 * the leaves. Stop at its frame until the rightmost leaf crosses it. */
static void house_plant(CafeArt *r, int u, int v) {
	for (int y = 147; y <= 188; ++y) {
		for (int x = 47; x < (y < 158 ? 70 : 76); ++x) {
			int c = sample(r, x, y);
			bool stem = y >= 164 && y <= 176 && c >= 41 && c <= 43;
			bool pot = y >= 175 && x >= 53 && x <= 68 && c >= 6 && c <= 12;
			if ((c >= 96 && c <= 100) || stem || pot)
				dot(r, u + x - 61, v + y - 188, c);
		}
	}
}

/* Green Town's tall leaves bookend the shelves. Keep the school
 * hall's flowerpot low beside the lounge by resting the foliage
 * on the bowl, leaving out the pedestal and soil above it. */
static void planter(CafeArt *r, const AreaSrc *a, int u, int v, int kind) {
	bool tall = kind == COURT;
	int bottom = tall ? 215 : 180;
	for (int y = tall ? 144 : 152; y <= bottom; ++y) {
		int row = !tall && y >= 174 ? y + 11 : y;
		for (int x = 306; x <= 333; ++x) {
			int c = a->idx[row * a->tw * 8 + x];
			bool leaf = c == 18 || (c >= 34 && c <= 39);
			bool pot = x >= 312 && x <= 327 && y >= 189 && (c == 44 || (c >= 48 && c <= 52));
			bool flowers = c == 80 || (c >= 95 && c <= 111);
			if (tall ? leaf || pot : flowers) dot(r, u + x - 320, v + y - bottom, kind + c);
		}
	}
}

static bool greenery(CafeArt *r) {
	AreaSrc a = { 0 };
	int loaded = 0;
	for (size_t i = 0; i < sizeof pots / sizeof pots[0]; ++i) {
		int u = pots[i].x + pots[i].y, v = (pots[i].y - pots[i].x) / 2;
		int kind = pots[i].kind;
		if (kind == HOUSE) house_plant(r, u, v);
		else if (kind == VINE) {
			/* Face the aisle. Leave clear boards above and below the
			 * trailing tip, with the base inside its blocked cells. */
			vine(r, u - 7, v - 7);
		} else {
			if (kind != loaded) {
				area_src_free(&a);
				if (!area_src_load(kind == HALL ? 2 : 4, kind == HALL ? 6 : 1, &a)) return false;
				memcpy(r->ink + kind, a.colors, sizeof a.colors);
				loaded = kind;
			}
			if (kind == HALL) planter(r, &a, u - 8, v + 4, kind);
			else planter(r, &a, u, v, kind);
		}
	}
	area_src_free(&a);
	return true;
}

static void stool(CafeArt *r, int u, int v) {
	for (int y = 124; y < 144; ++y)
		for (int x = 167; x < 184; ++x) {
			int c = sample(r, x, y);
			if (c >= 64 && c <= 72) dot(r, u + x - 175, v + y - 143, c);
		}
}

static void oval(CafeArt *r, int u, int v, int w, int h, int c) {
	for (int y = -h; y <= h; ++y)
		for (int x = -w; x <= w; ++x)
			if (x*x*h*h + y*y*w*w <= w*w*h*h) dot(r, u + x, v + y, c);
}

static void signboard(CafeArt *r, int u, int v) {
	oval(r, u, v + 1, 16, 16, 63);
	oval(r, u, v, 15, 15, 101);
	oval(r, u, v, 13, 13, 43);
	oval(r, u + 6, v + 1, 4, 4, 6);
	oval(r, u + 6, v + 1, 2, 2, 43);
	oval(r, u - 1, v + 7, 9, 1, 26);
	oval(r, u - 1, v, 7, 6, 6);
	oval(r, u - 1, v - 3, 8, 3, 6);
	oval(r, u - 1, v - 3, 6, 2, 41);
	for (int i = 0; i < 5; ++i)
		for (int k = -1; k <= 1; k += 2)
			dot(r, u + k * 2 - (i / 2 % 2), v - 7 - i, 26);
}

/* Cafe tables use the same feet and seats as the breakfast bar. */
static void bistro(CafeArt *r, int u, int v) {
	stool(r, u - 24, v - 10);
	stool(r, u + 24, v + 12);
	oval(r, u, v, 14, 5, 43);
	stool(r, u, v);
	oval(r, u, v - 9, 18, 9, 43);
	oval(r, u, v - 12, 18, 9, 19);
	oval(r, u, v - 13, 17, 8, 6);
	oval(r, u, v - 13, 14, 6, 26);
	for (int i = -1; i <= 1; i += 2) {
		int x = u + i * 7, y = v - 14 + i * 2;
		oval(r, x, y + 1, 6, 2, 87);
		oval(r, x, y, 5, 2, 6);
		oval(r, x, y - 2, 3, 3, 19);
		oval(r, x, y - 4, 4, 2, 6);
		oval(r, x, y - 4, 2, 1, 43);
		dot(r, x + 4, y - 2, 6);
	}
}

/* The pair of armchairs, tea table and settee from Principal Ito's
 * office. Leave the office floor, rug and wall in the school. */
static void lounge(CafeArt *r) {
	for (int y = 264; y < 352; ++y)
		for (int x = 200; x < 320; ++x) {
			if (x < 256 && y < 295) continue;
			int c = sample(r, x, y);
			if ((c >= 176 && c <= 190) || (y > 295 && y < 322 && x > 235 && x < 280 && c >= 49 && c <= 60))
				dot(r, x - 96, y - 272, c + SCHOOL);
		}
}

/* Two walls meet at (192,-80). The head rail and baseboard on the
 * long wall are an unbroken strip from the school office. The other
 * wall uses the complete height of its fitted bookcases, including
 * both uprights, and repeats whole bays between them. */
static void walls(CafeArt *r) {
	for (int i = 0; i < 256; ++i) {
		int u = 111 - i, v = -136 + i / 2;
		for (int j = 0; j < 120; ++j) {
			int c = sample(r, 130, 114 + (j < 60 ? j : j < 76 ? 60 : j - 16));
			if (i >= 4 && i < 112 && j >= 53 && j < 76) {
				int x = 164 - (i - 4) % 80;
				if (x >= 142 && x <= 161) c = sample(r, x, 146 - x / 2 + j);
			}
			dot(r, u, v - 120 + j, c + SCHOOL);
		}
	}
	for (int i = 0; i < 160; ++i) {
		int x = i < 16 || i >= 144 ? 312 : 312 + (i - 16) % 32;
		int u = 112 + i, v = -136 + i / 2;
		for (int j = 0; j < 120; ++j) {
			int c = sample(r, x, 40 + (x - 312) / 2 + j);
			dot(r, u, v - 120 + j, c + SCHOOL);
		}
	}
}

/* The framed rider from Lan's bedroom faces the tables. The paper
 * slopes the other way on the long wall, so turn the whole frame. */
static bool picture(CafeArt *r) {
	AreaSrc room = { 0 };
	if (!area_src_load(1, 2, &room)) return false;
	memcpy(r->ink + BEDROOM, room.colors, sizeof room.colors);
	for (int i = 0; i < 38; ++i) {
		int x = 263 - i;
		for (int j = 0; j < 33; ++j) {
			int k = 78 + (x - 229) / 2 + j - 2;
			int c = j == 0 || j == 32 || i == 0 || i == 37 ? 43 : 84;
			if (i >= 3 && i < 35 && j >= 2 && j < 31)
				c = BEDROOM + room.idx[k * room.tw * 8 + x];
			dot(r, 38 + i, -157 - i / 2 + j, c);
		}
	}
	area_src_free(&room);
	return true;
}

/* House, school and courthouse inks. Choose a bank for a whole tile to keep edges. */
static const uint16_t colours[BANKS][15] = {
	[1] = { 48,49,50,51,41,43,54,63,34,32,13,35,15,104,105 },
	[2] = { HALL+97,49,50,51,43,6,7,9,HALL+95,12,96,97,98,99,100 },
	[3] = { 48,49,50,51,43,6,26,19,87,101,102,103,63,69,67 },
	[4] = { 6,7,9,12,17,18,19,20,21,26,43,84,86,33,63 },
	[5] = { 176,177,178,179,184,185,187,188,190,19,21,23,24,7,10 },
	[6] = { 6,66,67,68,69,70,71,72,63,49,50,51,43,19,20 },
	[7] = { 176,177,178,179,180,181,182,183,186,187,188,189,190,31,195 },
	[8] = { 10,11,12,14,57,58,59,60,37,35,89,80,83,85,38 },
	[9] = { 11,14,128,129,130,131,134,137,138,140,141,144,147,148,151 },
};

static unsigned distance(uint32_t a, uint32_t b) {
	int dr = (int)(a >> 16 & 255) - (int)(b >> 16 & 255);
	int dg = (int)(a >> 8 & 255) - (int)(b >> 8 & 255);
	int db = (int)(a & 255) - (int)(b & 255);
	return (unsigned)(dr * dr + dg * dg + db * db);
}

static void banks(CafeArt *r, HpTiles *art) {
	art->banks = BANKS;
	for (int b = 1; b < BANKS; ++b) {
		for (int j = 0; j < 15; ++j) {
			uint32_t c = r->ink[colours[b][j] + (b == 5 ? BEDROOM : b >= 7 ? SCHOOL : 0)];
			uint16_t gba = (uint16_t)(((c >> 19) & 31) | ((c >> 6) & 992) | ((c << 7) & 31744));
			put16(art->pal[b] + (j + 1) * 2, gba);
			for (int i = 1; i < INKS; ++i) {
				unsigned d = distance(c, r->ink[i]);
				if (j && d >= r->cost[i][b]) continue;
				r->cost[i][b] = d;
				r->nearest[i][b] = (uint8_t)(j + 1);
			}
		}
	}
}

static bool pack(const CafeArt *r, HpTiles *art, int x, int y, int plane) {
	uint16_t pixel[64];
	unsigned cost[BANKS] = { 0 };
	int bank = 1;
	for (int k = 0; k < 64; ++k) {
		pixel[k] = r->picture[y + k / 8][x + k % 8];
		for (int b = 1; b < BANKS; ++b) cost[b] += r->cost[pixel[k]][b];
	}
	for (int b = 2; b < BANKS; ++b)
		if (cost[b] < cost[bank]) bank = b;
	uint8_t data[32];
	for (int k = 0; k < 32; ++k)
		data[k] = (uint8_t)(r->nearest[pixel[2 * k]][bank] | r->nearest[pixel[2 * k + 1]][bank] << 4);
	int i = 0;
	while (i < art->count && memcmp(data, art->tiles[i], sizeof data)) ++i;
	if (i >= DEN_TILES) return false;
	if (i == art->count) memcpy(art->tiles[art->count++], data, sizeof data);
	int at = (HP_TH / 2 + (y - H / 2) / 8) * HP_TW + HP_TW / 2 + (x - W / 2) / 8;
	if (i) art->map[plane][at] = (uint16_t)(i | bank << 12);
	return true;
}

/* Restore the counter's original foreground over the barista's
 * feet. The house has the same priority cells behind this ledge. */
static bool ledge(CafeArt *r, HpTiles *art) {
	for (int v = -48; v < -16; ++v)
		for (int u = -64; u < -16; ++u) {
			int at = (152 + v) * 8 * r->src.tw + 168 - u;
			if (!r->src.front[at]) r->picture[H / 2 + v][W / 2 + u] = 0;
		}
	for (int v = -48; v < -16; v += 8)
		for (int u = -64; u < -16; u += 8)
			if (!pack(r, art, W / 2 + u, H / 2 + v, 1)) return false;
	return true;
}

bool cafe_room(HpTiles *art) {
	CafeArt *r = calloc(1, sizeof *r);
	bool ok = r && area_src_load(1, 1, &r->src);
	if (ok) {
		memcpy(r->ink, r->src.colors, sizeof r->src.colors);
		boards(r);
		AreaSrc house = r->src;
		r->src = (AreaSrc){ 0 };
		ok = area_src_load(2, 8, &r->src);
		if (ok) {
			memcpy(r->ink + SCHOOL, r->src.colors, sizeof r->src.colors);
			walls(r);
			lounge(r);
		}
		area_src_free(&r->src);
		r->src = house;
	}
	if (ok) ok = picture(r) && greenery(r);
	if (ok) {
		bar(r);
		shade(r);
		signboard(r, -98, -56);
		bistro(r, 32, 48);
		bistro(r, 176, -40);
		banks(r, art);
		for (int y = 0; y < H && ok; y += 8)
			for (int x = 0; x < W && ok; x += 8) ok = pack(r, art, x, y, 0);
	}
	if (ok) ok = ledge(r, art);
	if (r) area_src_free(&r->src);
	free(r);
	return ok;
}

/* Mark the fork in the HP with the same enameled cup as the hatch.
 * No object slot, trigger, or change to the Den's palette. */
static bool placard(HpTiles *art, CafeArt *r, int bank) {
	static const uint8_t inks[] = { 0, 6, 26, 41, 43, 63, 101, 19, 20, 84, 18 };
	uint8_t code[256] = { 0 };
	for (unsigned i = 1; i < sizeof inks; ++i) {
		uint32_t c = r->src.colors[inks[i]];
		put16(art->pal[bank] + i * 2, (uint16_t)(((c >> 19) & 31) | ((c >> 6) & 992) | ((c << 7) & 31744)));
		code[inks[i]] = (uint8_t)i;
	}
	/* Keep the foot inside its two tiles, past the last rim tile. */
	oval(r, 0, 19, 7, 3, 63);
	oval(r, 0, 18, 6, 2, 101);
	for (int k = -2; k <= 2; ++k)
		for (int j = 11; j <= 18; ++j) dot(r, k, j, k == -1 ? 84 : 43);
	signboard(r, 0, 0);
	int u = HP_CAFE_X + HP_CAFE_Y + 48, v = (HP_CAFE_Y - HP_CAFE_X) / 2 - 24;
	for (int y = -16; y < 24; y += 8) {
		for (int x = -16; x < 24; x += 8) {
			uint8_t tile[32] = { 0 };
			for (int i = 0; i < 64; ++i) {
				int ink = r->picture[H / 2 + y + i / 8][W / 2 + x + i % 8];
				tile[i / 2] |= (uint8_t)(code[ink] << (4 * (i % 2)));
			}
			if (!memcmp(tile, art->tiles[0], sizeof tile)) continue;
			if (art->count >= HP_TILES) return false;
			int at = (HP_TH / 2 + (v + y) / 8) * HP_TW + HP_TW / 2 + (u + x) / 8;
			memcpy(art->tiles[art->count], tile, sizeof tile);
			art->map[1][at] = (uint16_t)(bank << 12 | art->count++);
		}
	}
	return true;
}

bool cafe_sign(HpTiles *art) {
	if (art->banks > 8) return false;
	CafeArt *r = calloc(1, sizeof *r);
	bool ok = r && area_src_load(1, 1, &r->src) && placard(art, r, 8);
	if (r) area_src_free(&r->src);
	free(r);
	return ok;
}
