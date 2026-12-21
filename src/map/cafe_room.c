/* The NetCafe boardwalk. Cut the kitchen and stools from the
 * Hikari house, books and upholstery from the school. Like the Virus Den,
 * pack the town colours back into BN6's two 4-bit map planes. */
#include "hp_tiles.h"
#include "cafe_wash.h"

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
	{ 64,-32,HOUSE }, { 160,-48,COURT }, { 176,64,COURT },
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

/* The Net's raised panels have short bevels. Keep each bevel
 * inside the last floor cell, with the whole approach walkable. */
enum { PAD_LEFT = -202, PAD_RIGHT = -39, LOUNGE_RIGHT = 265 };

static int deck(int u, int v) {
	int x = (u >> 1) - v, y = (u >> 1) + v;
	int k = porch(x, y);
	if (k == 1 && (y == 48 || u < PAD_LEFT || u > PAD_RIGHT || v < 19 || v >= 101)) return 0;
	if (k == 2 && y == 24) return 0;
	if (k == 3 && v >= 77) return 0;
	if (k == 5 && (v >= 81 || u > LOUNGE_RIGHT)) return 0;
	return k;
}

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

/* The light runs round the underside of the deck, including the
 * returns at either side of the entrance. */
static void edging(CafeArt *r, int u, int v, int inset) {
	static const int edge[] = { 48,41,43,43,54,34,32,13,34,35,54,63 };
	int height = inset < 4 ? 4 + 2 * inset : 12;
	for (int i = 0; i < height; ++i)
		dot(r, u, v + i, edge[i * 11 / (height - 1)]);
}

/* The return at each end of the landing and at the far lounge
 * corner follows the same bevel as the end posts. */
static int rim_inset(int k, int u) {
	if (k == 1) return u < (PAD_LEFT + PAD_RIGHT) / 2 ? u - PAD_LEFT : PAD_RIGHT - u;
	if (k == 5) return LOUNGE_RIGHT - u;
	return 4;
}

static void boards(CafeArt *r) {
	for (int v = -144; v < 152; ++v) {
		for (int u = -232; u < 280; ++u) {
			int k = deck(u, v);
			if (!k) continue;
			int x = (u >> 1) - v, y = (u >> 1) + v;
			int c = sample(r, 232 + (u & 31), 172 + (v & 15));
			if (k == 2) c = (x & 7) == 0 ? 35 : (x & 7) == 1 ? 13 : 15;
			if (k == 1) c = (x ^ y) & 8 ? 104 : 105;
			c = carpet(x, y, c);
			if (!deck(u, v - 1) || !deck(u, v - 2) || !deck(u - 2, v) || !deck(u + 2, v)) c = 43;
			else if (!deck(u, v - 3)) c = 48;
			dot(r, u, v, c);
			if (!deck(u, v + 1)) edging(r, u, v, rim_inset(k, u));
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

/* The white WC on the face of the door. */
static void plaque(CafeArt *r, int u, int v) {
	for (int x = -9; x <= 8; ++x) {
		for (int j = 0; j <= 10; ++j) {
			int c = x == -9 || x == 8 || j == 0 || j == 10 ? 6 : 72;
			if (j >= 2 && j <= 8 && (x == -7 || x == -1 || x == 1 || (x == -4 && j >= 5))) c = 6;
			if (j == 8 && x >= -6 && x <= -2) c = 6;
			if ((j == 2 || j == 8) && x >= 1 && x <= 6) c = 6;
			dot(r, u + x, v - 41 + j - (x >> 1), c);
		}
	}
}

/* The school's teal door sits between the two pots. Keep the
 * jambs and lever, clear the old exit sign and add a striped mat. */
static void restroom(CafeArt *r, const AreaSrc *a) {
	int u = CAFE_DOOR_X + CAFE_DOOR_Y + 2, v = (CAFE_DOOR_Y - CAFE_DOOR_X) / 2 - 1;
	for (int x = 0; x < 39; ++x) {
		for (int j = 0; j < 54; ++j) {
			int at = (297 - x / 2 - j) * a->tw * 8 + 92 + x;
			int c = a->idx[at];
			if (c >= 134) dot(r, u - 19 + x, v + 9 - x / 2 - j, HALL + c);
		}
	}
	for (int x = -12; x < 12; ++x) {
		for (int y = 3; y < 12; ++y) {
			int c = x == -12 || x == 11 || y == 3 || y == 11 ? 35 : (x & 3) == 1 ? 13 : 15;
			dot(r, u + x + y, v + ((y - x) >> 1), c);
		}
	}
	plaque(r, u, v);
}

/* Load each donor once. The school hall supplies both the door
 * and the pink flowers, whatever the order of the planters. */
static bool greenery(CafeArt *r) {
	AreaSrc a = { 0 };
	if (!area_src_load(2, 6, &a)) return false;
	memcpy(r->ink + HALL, a.colors, sizeof a.colors);
	restroom(r, &a);
	for (size_t i = 0; i < sizeof pots / sizeof pots[0]; ++i) {
		int u = pots[i].x + pots[i].y, v = (pots[i].y - pots[i].x) / 2;
		int kind = pots[i].kind;
		if (kind == HOUSE) house_plant(r, u, v);
		else if (kind == VINE) {
			/* Face the aisle. Leave clear boards above and below the
			 * trailing tip, with the base inside its blocked cells. */
			vine(r, u - 7, v - 7);
		} else if (kind == HALL) planter(r, &a, u - 8, v + 4, kind);
	}
	area_src_free(&a);
	if (!area_src_load(4, 1, &a)) return false;
	memcpy(r->ink + COURT, a.colors, sizeof a.colors);
	for (size_t i = 0; i < sizeof pots / sizeof pots[0]; ++i) {
		if (pots[i].kind == COURT)
			planter(r, &a, pots[i].x + pots[i].y, (pots[i].y - pots[i].x) / 2, COURT);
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

/* Look across the hatch from the stools during Cafe Shift. Straighten
 * the two walls for the front view. Use the same wood, fitted shelves,
 * enamel sign and scallops as the isometric room. */
static void counter_view(CafeArt *r, const AreaSrc *office) {
	for (int x = 0; x < 240; ++x) {
		int book = 312 + (x & 31);
		for (int y = 0; y < 66; ++y) {
			int u = x < 111 ? 130 : book;
			int v = x < 111 ? 126 + y : 112 + (book - 312) / 2 + y;
			int c = SCHOOL + office->idx[v * 8 * office->tw + u];
			if (y >= 48) c = sample(r, 232 + (x & 31), 172 + (y & 15));
			dot(r, x, y, c);
		}
	}
	house_plant(r, 11, 61);
	house_plant(r, 118, 56);
	bistro(r, 205, 59);
	for (int x = 0; x < 240; ++x) {
		bool red = (x / 12) % 2;
		int h = 16 - abs(2 * (x % 12) - 11) / 4;
		for (int y = 0; y < h; ++y)
			dot(r, x, y, y == h - 1 ? 43 : red ? (y < 9 ? 18 : 20) : (y < 9 ? 26 : 84));
	}
	signboard(r, 78, 33);
}

bool cafe_counter_view(uint32_t *pixels) {
	CafeArt *r = calloc(1, sizeof *r);
	AreaSrc office = { 0 };
	bool ok = r && area_src_load(1, 1, &r->src) && area_src_load(2, 8, &office);
	if (ok) {
		memcpy(r->ink, r->src.colors, sizeof r->src.colors);
		memcpy(r->ink + SCHOOL, office.colors, sizeof office.colors);
		counter_view(r, &office);
		for (int y = 0; y < 66; ++y)
			for (int x = 0; x < 240; ++x)
				pixels[y * 240 + x] = r->ink[r->picture[H / 2 + y][W / 2 + x]];
	}
	area_src_free(&office);
	if (r) area_src_free(&r->src);
	free(r);
	return ok;
}

/* Return the school's woodwork around a square post at each open end.
 * The top and foot both follow the floor's two-to-one diagonals. */
static void end_post(CafeArt *r, int u, int v, bool outer) {
	static const int moulding[] = { 131,128,129,129,130,131,129,130, 131,128,129,130,130,131,130,131 };
	for (int i = 0; i < 16; ++i) {
		int d = (i < 8 ? 7 - i : i - 8) / 2;
		int x = u - 8 + i, foot = v - d;
		if (outer) edging(r, x, foot, u < 0 ? i : 15 - i);
		for (int j = 1; j <= 120; ++j) {
			int c = moulding[i];
			if (j == 1 || j == 6 || j == 115) c = 131;
			if (j == 7 || j == 120) c = 128;
			dot(r, x, foot - j, SCHOOL + c);
		}
		for (int j = d; j < 8 - d; ++j)
			dot(r, x, v - 121 - j, SCHOOL + (j == 7 - d ? 131 : 129));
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
			if (i >= 87 && i < 107 && j >= 53 && j < 76) {
				int x = 248 - i;
				c = sample(r, x, 146 - x / 2 + j);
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
	end_post(r, -144, -4, true);
	end_post(r, 112, -132, false);
	end_post(r, 272, -52, true);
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
			dot(r, 65 + i, -183 - i / 2 + j, c);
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
	[5] = { BEDROOM+176,BEDROOM+177,BEDROOM+178,BEDROOM+179,BEDROOM+184,BEDROOM+185,BEDROOM+187,BEDROOM+188,BEDROOM+190,BEDROOM+19,BEDROOM+21,BEDROOM+23,BEDROOM+24,BEDROOM+7,BEDROOM+10 },
	[6] = { 6,66,67,68,69,70,71,72,63,49,50,51,HALL+171,HALL+173,HALL+174 },
	[7] = { SCHOOL+176,SCHOOL+177,SCHOOL+178,SCHOOL+179,SCHOOL+180,SCHOOL+181,SCHOOL+182,SCHOOL+183,SCHOOL+186,SCHOOL+187,SCHOOL+188,SCHOOL+189,SCHOOL+190,SCHOOL+31,SCHOOL+195 },
	[8] = { SCHOOL+10,SCHOOL+11,SCHOOL+12,SCHOOL+14,SCHOOL+57,SCHOOL+58,SCHOOL+59,SCHOOL+60,SCHOOL+37,SCHOOL+35,SCHOOL+89,SCHOOL+80,SCHOOL+83,SCHOOL+85,SCHOOL+38 },
	[9] = { SCHOOL+11,SCHOOL+14,SCHOOL+128,SCHOOL+129,SCHOOL+130,SCHOOL+131,SCHOOL+134,SCHOOL+137,SCHOOL+138,SCHOOL+140,SCHOOL+141,SCHOOL+144,SCHOOL+147,SCHOOL+148,SCHOOL+151 },
};

static unsigned distance(uint32_t a, uint32_t b) {
	int dr = (int)(a >> 16 & 255) - (int)(b >> 16 & 255);
	int dg = (int)(a >> 8 & 255) - (int)(b >> 8 & 255);
	int db = (int)(a & 255) - (int)(b & 255);
	return (unsigned)(dr * dr + dg * dg + db * db);
}

static void banks(CafeArt *r, HpTiles *art, const uint16_t tones[BANKS][15]) {
	art->banks = BANKS;
	for (int b = 1; b < BANKS; ++b) {
		for (int j = 0; j < 15; ++j) {
			uint32_t c = r->ink[tones[b][j]];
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

static bool finish_map(CafeArt *r, HpTiles *art, const uint16_t tones[BANKS][15]) {
	banks(r, art, tones);
	for (int y = 0; y < H; y += 8)
		for (int x = 0; x < W; x += 8)
			if (!pack(r, art, x, y, 0)) return false;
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
		ok = finish_map(r, art, colours);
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

/* The other side of the door reuses the cafe's map budget. Here
 * the aquarium and the Expo share the Hikari house palette with
 * the water fixtures, screens and foot scanners. */
enum { AQUA = 256, EXPO = 512 };

static const uint16_t wash_inks[BANKS][15] = {
	[1] = { AQUA+3,AQUA+33,AQUA+34,AQUA+163,AQUA+164,6,13,14,15,34,32,35,43,9,10 },
	[2] = { 66,67,68,69,70,71,72,6,10,13,14,15,34,32,35 },
	[3] = { AQUA+3,AQUA+33,AQUA+34,AQUA+163,6,7,9,12,96,97,98,99,100,10,43 },
	[4] = { AQUA+3,AQUA+5,AQUA+7,AQUA+8,AQUA+84,AQUA+86,AQUA+87,AQUA+88,AQUA+89,AQUA+90,6,13,14,15,35 },
	[5] = { AQUA+3,AQUA+6,AQUA+9,AQUA+24,AQUA+71,AQUA+72,AQUA+98,AQUA+99,AQUA+100,AQUA+101,AQUA+103,6,13,14,15 },
	[6] = { EXPO+54,EXPO+56,EXPO+57,EXPO+58,EXPO+59,EXPO+103,EXPO+104,EXPO+108,EXPO+110,EXPO+122,EXPO+124,AQUA+3,AQUA+33,AQUA+34,6 },
	[7] = { EXPO+84,EXPO+87,EXPO+88,EXPO+89,EXPO+90,EXPO+91,EXPO+92,EXPO+93,EXPO+95,EXPO+97,EXPO+99,13,14,15,35 },
	[8] = { 6,7,9,11,13,14,15,35,72,EXPO+54,EXPO+58,EXPO+59,EXPO+103,EXPO+104,AQUA+33 },
	[9] = { 6,7,9,13,14,15,35,72,AQUA+3,AQUA+33,AQUA+34,AQUA+163,AQUA+164,EXPO+58,EXPO+59 }
};

bool cafe_wash_floor(int cx, int cy) {
	int x = cx * 8 + 4, y = cy * 8 + 4;
	return x >= -64 && x < 56 && y >= -24 && y < WASH_EXIT_Y && !(x >= 32 && y >= 24);
}

static bool wash_deck(int u, int v) {
	int x = (u >> 1) - v, y = (u >> 1) + v;
	return x >= -64 && x < 64 && y >= -56 && y < WASH_EXIT_Y;
}

static void porcelain(CafeArt *r) {
	for (int x = 0; x < 128; ++x) {
		for (int h = 0; h < 72; ++h) {
			int c = (x % 16 == 0 || h % 12 == 0) ? 14 : 13;
			if (h < 5 || h > 67) c = h == 0 ? 35 : h == 71 ? 6 : 15;
			if (h >= 12 && h <= 16) c = h == 16 || h == 12 ? 35 : 15;
			dot(r, x - 120, 3 - h - (x >> 1), c);
		}
	}
}

/* Frame the bright water behind the sink using the whole window. */
static void wash_walls(CafeArt *r, const AreaSrc *a) {
	porcelain(r);
	for (int x = 0; x < 112; ++x)
		for (int h = 0; h < 72; ++h) {
			int c = (x % 16 == 0 || h % 12 == 0) ? 15 : 14;
			if (h < 5 || h > 67 || (h >= 12 && h <= 16)) c = h == 71 ? 13 : 35;
			dot(r, 8 + x, -61 + x / 2 - h, c);
		}
	for (int i = 0; i < 60; ++i)
		for (int j = 0; j < 34; ++j) {
			int px = 161 + i, py = 284 - i / 2 + j;
			int c = a->idx[py * a->tw * 8 + px];
			dot(r, 14 + i, -107 + i / 2 + j, AQUA + c);
		}
	for (int i = 0; i < 38; ++i)
		for (int j = 0; j < 29; ++j) {
			int px = 280 + i, py = 233 - i / 2 + j;
			int c = a->idx[py * a->tw * 8 + px];
			dot(r, 116 - i, -69 - i / 2 + j, AQUA + c);
		}
}

static void wash_floor(CafeArt *r, const AreaSrc *a) {
	static const int edge[] = { 35,15,14,6,35,34,32,34,35,72 };
	for (int v = -60; v <= 60; ++v) {
		for (int u = -120; u < 120; ++u) {
			if (!wash_deck(u, v)) continue;
			int c = a->idx[(304 + (v & 7)) * a->tw * 8 + 290 + (u & 15)];
			dot(r, u, v, AQUA + c);
			if (!wash_deck(u, v + 1))
				for (int h = 0; h < 10; ++h) dot(r, u, v + h, edge[h]);
		}
	}
	for (int x = -16; x < 16; ++x)
		for (int y = 36; y < WASH_EXIT_Y; ++y) {
			int c = x == -16 || x == 15 || y == 36 || y == WASH_EXIT_Y - 1 ? 35 : 15;
			if (abs(x) <= 8 && y >= 48 - abs(x) && y <= 51 - abs(x)) c = 6;
			dot(r, x + y, (y - x) >> 1, c);
		}
}

/* A panel from the Expo feeds the cache flush. Keep the recesses,
 * keypads and indicator lamps, with a large arrow over the bowl. */
static void terminal(CafeArt *r, const AreaSrc *a, int u, int v) {
	for (int i = 0; i < 53; ++i) {
		for (int j = 0; j < 46; ++j) {
			int px = 328 + i, py = 326 + i / 2 + j;
			int c = a->idx[py * a->tw * 8 + px];
			if (c >= 84 && c <= 101) dot(r, u + 26 - i, v + i / 2 + j - 67, c + EXPO);
		}
	}
}

/* The Hikari kitchen's sink and tap sit under twin vents. */
static void air_vents(CafeArt *r, int u, int v) {
	for (int i = -20; i <= 20; ++i) {
		for (int h = 16; h < 36; ++h) {
			int c = abs(i) == 20 || h == 16 ? 72 : i > 17 || h == 35 ? 6 : 68;
			if (h > 18 && h < 32 && abs(i) <= 16) c = i == 0 ? 70 : (h & 1) ? 35 : 72;
			dot(r, u + i + 2, v - h - (i >> 1), c);
		}
	}
}

static void cabinet(CafeArt *r, int px, int py, int i, int j) {
	if (i != -20 && j != 23) return;
	for (int z = 0; z < 22; ++z) {
		int c = j == 23 ? 67 : 69;
		if (z >= 18 || z <= 2) c = z == 18 || z == 2 ? 35 : 15;
		else if (i == -20 || i == 19 || !i) c = 71;
		else if (abs(i) < 6 && z == 14) c = 70;
		else if (abs(i) < 6 && z == 15) c = 6;
		dot(r, px, py - z, c);
	}
}

static void dryer(CafeArt *r, int u, int v) {
	air_vents(r, u, v);
	for (int i = -20; i < 20; ++i) {
		for (int j = 0; j < 24; ++j) {
			int px = u + i + j, py = v + ((j - i) >> 1);
			cabinet(r, px, py, i, j);
			int x = 197 + i + j, y = 96 + ((j - i) >> 1);
			int c = sample(r, x, y);
			if (!(c >= 65 && c <= 72) && !(c >= 10 && c <= 15)) c = 66;
			dot(r, px, py - 22, c);
		}
	}
}

static void cistern(CafeArt *r, int u, int v) {
	for (int i = -14; i < 14; ++i) {
		for (int j = 0; j < 11; ++j) {
			int px = u + i + j, py = v + ((j - i) >> 1);
			if (i == -14 || j == 10) {
				for (int k = 0; k < 32; ++k) {
					int c = j == 10 ? 66 : 69;
					if (i == -14 || i == 13 || !k) c = 70;
					if (k > 27) c = k == 28 ? 15 : 7;
					if (k == 20 && i > 5 && i < 11) c = 15;
					dot(r, px, py - k, c);
				}
			}
			dot(r, px, py - 32, i >= 4 && i <= 8 && j >= 4 && j <= 6 ? 35 : 6);
		}
	}
}

static void flush(CafeArt *r, int u, int v) {
	oval(r, u, v, 17, 7, 35);
	cistern(r, u - 21, v - 10);
	for (int h = 0; h < 17; ++h) {
		int w = h > 10 ? 16 : h <= 3 ? 12 : 7 + h / 3;
		for (int i = -w; i <= w; ++i) {
			int c = abs(i) < w * 2 / 3 ? 66 : i < 0 ? 68 : 6;
			int k = v - h + (12 - abs(i)) / 3;
			dot(r, u + i, k, !h || abs(i) == w ? 70 : h == 12 ? 15 : c);
		}
	}
	oval(r, u, v - 16, 16, 8, 6);
	oval(r, u, v - 16, 13, 6, 10);
	oval(r, u, v - 15, 11, 5, 15);
	oval(r, u + 1, v - 15, 8, 3, 13);
	oval(r, u + 2, v - 15, 4, 2, 35);
	for (int j = 0; j < 5; ++j) {
		int x = (j * 7) % 11 - 7, y = -32 + 3 * j;
		oval(r, u + x, v + y, 2, 2, 35);
		oval(r, u + x, v + y, 1, 1, 6);
	}
}

/* A down arrow over the cache, three rising jets over the dryer. */
static bool pictogram(int i, int j, bool vents) {
	if (abs(i) >= 6 || j < 42 || j > 54) return false;
	if (vents) return (i - (j / 3) % 2) % 4 == 0;
	return abs(i) <= (j > 47 ? 2 : j - 42);
}

static void fixture(CafeArt *r, const AreaSrc *a, int x, bool vents) {
	int u = x - 56, v = (-56 - x) / 2;
	if (!vents) terminal(r, a, u, v + 3);
	for (int i = -16; i <= 16; ++i) {
		for (int j = 35; j <= 60; ++j) {
			int c = abs(i) == 16 || j == 35 ? 72 : j == 60 || i == -15 ? 6 : 7;
			if (abs(i) < 14 && j > 37 && j < 59) c = EXPO + 59;
			if (abs(i) == 14 && j > 37 && j < 59) c = 35;
			if (pictogram(i, j, vents)) c = 13;
			dot(r, u + i, v - j - (i >> 1) + (vents ? 3 : 2), c);
		}
	}
	if (vents) dryer(r, u + 5, v + 3);
	else flush(r, u + 19, v + 10);
}

static void sensor(CafeArt *r, const AreaSrc *a, int x) {
	for (int i = 0; i < 48; ++i) {
		int top = i < 32 ? 480 - i / 2 : 464 + i - 32;
		int bottom = i < 16 ? 480 + i : 496 - (i - 16) / 2;
		for (int j = top; j <= bottom; ++j) {
			int c = a->idx[j * a->tw * 8 + 320 + i];
			dot(r, x - 36 + i, (-12 - x) / 2 + j - 480, EXPO + c);
		}
	}
}

bool cafe_wash(HpTiles *art) {
	CafeArt *r = calloc(1, sizeof *r);
	AreaSrc a = { 0 };
	bool ok = r && area_src_load(1, 1, &r->src) && area_src_load(3, 2, &a);
	if (ok) {
		memcpy(r->ink, r->src.colors, sizeof a.colors);
		memcpy(r->ink + AQUA, a.colors, sizeof a.colors);
		wash_floor(r, &a);
		wash_walls(r, &a);
		area_src_free(&a);
		ok = area_src_load(6, 1, &a);
	}
	if (ok) {
		memcpy(r->ink + EXPO, a.colors, sizeof a.colors);
		house_plant(r, 98, 4);
		fixture(r, &a, WASH_LEFT_X, false);
		fixture(r, &a, WASH_RIGHT_X, true);
		sensor(r, &a, WASH_LEFT_X);
		sensor(r, &a, WASH_RIGHT_X);
		memset(art, 0, sizeof *art);
		art->count = 1;
		ok = finish_map(r, art, wash_inks);
	}
	area_src_free(&a);
	if (r) area_src_free(&r->src);
	free(r);
	return ok;
}
