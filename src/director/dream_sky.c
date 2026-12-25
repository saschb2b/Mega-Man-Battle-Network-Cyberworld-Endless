/* dream_sky.h. In steps of a few colours each, one speckled into the next,
 * as the series' own skies are. */
#include "dream_sky.h"

#include "camp_stage.h"
#include "emu.h"

typedef struct { uint8_t r, g, b; } Ink;

static uint32_t ink(Ink c) { return 0xFF000000u | (uint32_t)c.b << 16 | (uint32_t)c.g << 8 | c.r; }

static void put(uint32_t *px, int x, int y, uint32_t c) {
	if (x >= 0 && x < EMU_W && y >= 0 && y < EMU_H) px[y * EMU_W + x] = c;
}
static void bar(uint32_t *px, int x, int y, int w, int h, Ink c) {
	for (int v = y; v < y + h; ++v) for (int u = x; u < x + w; ++u) put(px, u, v, ink(c));
}

/* From the top down to where the ground begins */
static const Ink sky[] = {
	{ 16, 16, 56 }, { 16, 24, 72 }, { 24, 24, 88 }, { 32, 32, 104 }, { 48, 40, 120 }, { 64, 48, 136 }, { 88, 64, 144 }, { 112, 80, 152 },
};
enum { SKIES = sizeof sky / sizeof *sky, HORIZON = 118, BAND = HORIZON / SKIES + 1, MEADOW = HORIZON + 2 /* the first row with no sky left in it */ };

/* The same each time, for a place of the sky */
static unsigned chance(int a, int b) {
	unsigned h = ((unsigned)a * 0x9E3779B1u ^ (unsigned)b * 0x85EBCA6Bu) * 0x2C1B3C6Du;
	return h ^ h >> 15;
}

/* Stars nobody has drawn anything with, a good way behind the ones
 * somebody has: one in each few squares of the sky, and it twinkles */
enum { SQUARE = 16, FAR = 3 };
static void far_stars(uint32_t *px, int t, int along) {
	int from = along / FAR;
	for (int row = 0; row * SQUARE < HORIZON - 14; ++row) for (int n = from / SQUARE - 1; n * SQUARE < from + EMU_W; ++n) {
		unsigned h = chance(n, row);
		if (h % 5 > 2) continue;
		int x = n * SQUARE - from + (int)(h >> 4 & 15), y = row * SQUARE + (int)(h >> 9 & 15), lit = camp_breath(t + (int)(h >> 16 & 127));
		bool bright = h % 5 == 0 && lit > 100;
		put(px, x, y, ink(bright ? (Ink){ 216, 224, 255 } : lit > 60 ? (Ink){ 136, 144, 216 } : (Ink){ 88, 96, 168 }));
	}
}

void dream_sky(uint32_t *px, int t, int along) {
	for (int y = 0; y < MEADOW; ++y) {
		int k = y / BAND, in = y % BAND;
		uint32_t *row = px + y * EMU_W, a = ink(sky[k < SKIES ? k : SKIES - 1]), b = ink(sky[k + 1 < SKIES ? k + 1 : SKIES - 1]);
		for (int x = 0; x < EMU_W; ++x) row[x] = a;
		/* (the last rows of a band have more and more of the next) */
		int each = in >= BAND - 2 ? 2 : in >= BAND - 5 ? 4 : 0;
		for (int x = (y & 1) * (each / 2); each && x < EMU_W; x += each) row[x] = b;
	}
	far_stars(px, t, along);
}

/* ---- the moon ---- */

enum { MOON_R = 31, GLOW = 12, HALF = MOON_R + GLOW, DISC = 2 * HALF + 1 };
enum { NO_MOON, PALE, SHADE, SPOT, LIGHT };

/* What of it there is (x, y) from its middle */
static int moon_at(int x, int y) {
	static const struct { int8_t x, y, r; } spots[] = { { -14, 12, 6 }, { 15, -14, 5 }, { 19, 8, 4 }, { -20, -9, 3 }, { 5, 20, 5 } };
	int far = x * x + y * y;
	if (far > MOON_R * MOON_R + MOON_R) {
		/* (its light, thinning out) */
		int off = far > (MOON_R + GLOW / 2) * (MOON_R + GLOW / 2) ? 4 : 2;
		return far <= HALF * HALF && (x + (y & 1) * (off / 2) + 64) % off == 0 ? LIGHT : NO_MOON;
	}
	for (int i = 0; i < (int)(sizeof spots / sizeof *spots); ++i) {
		int a = x - spots[i].x, b = y - spots[i].y;
		if (a * a + b * b <= spots[i].r * spots[i].r + spots[i].r) return SPOT;
	}
	return (x + 5) * (x + 5) + (y + 4) * (y + 4) > MOON_R * MOON_R ? SHADE : PALE;
}

static void moon(uint32_t *px) {
	static const Ink of[] = { [PALE] = { 248, 240, 200 }, [SHADE] = { 232, 216, 168 }, [SPOT] = { 224, 208, 152 } };
	static uint8_t disc[DISC][DISC];   /* (it is the same every night) */
	if (!disc[HALF][HALF]) for (int j = 0; j < DISC; ++j) for (int i = 0; i < DISC; ++i) disc[j][i] = (uint8_t)moon_at(i - HALF, j - HALF);
	for (int j = 0; j < DISC; ++j) for (int i = 0; i < DISC; ++i) {
		int is = disc[j][i], u = MOON_X - HALF + i, v = MOON_Y - HALF + j, k = v / BAND + 2;
		if (is) put(px, u, v, ink(is == LIGHT ? sky[k < SKIES ? k : SKIES - 1] : of[is]));
	}
}

/* ---- the ground ---- */

/* The meadow's edge at column x: hills, and not one blade like the next */
static int edge(int x) { return HORIZON - 3 + (camp_breath(x / 2 + 20) + 40) / 80 + (int)(chance(x / 2, 7) % 3 == 0); }

void dream_ground(uint32_t *px) {
	static const Ink dark = { 8, 24, 40 }, grass = { 16, 48, 56 }, tip = { 40, 88, 88 }, wood = { 72, 56, 72 }, lit = { 152, 120, 112 }, under = { 40, 32, 56 };
	enum { NEAR = MEADOW + 10, TUFTS = 80 };   /* (from that row on it is dark, but for a tuft here and there) */
	moon(px);
	for (int x = 0; x < EMU_W; ++x) {
		int top = edge(x), deep = top + 7 + (int)(chance(x, 3) % 4);
		px[top * EMU_W + x] = ink(tip);
		for (int y = top + 1; y < NEAR; ++y) px[y * EMU_W + x] = ink(y < deep ? grass : dark);
	}
	for (uint32_t *p = px + NEAR * EMU_W; p < px + EMU_H * EMU_W; ++p) *p = ink(dark);
	for (int i = 0; i < TUFTS; ++i) put(px, (int)(chance(i, 11) % EMU_W), NEAR + (int)(chance(i, 12) % (EMU_H - NEAR)), ink(grass));
	/* a hurdle, just wide enough for one of them to stand on */
	enum { LEFT = 95, RIGHT = 142, POST = 4, FOOT = 125 };
	for (int i = 0; i < 2; ++i) {
		int x = i ? RIGHT : LEFT;
		bar(px, x, FENCE_Y - 4, POST, FOOT - FENCE_Y + 4, wood);
		bar(px, x, FENCE_Y - 4, 1, FOOT - FENCE_Y + 4, lit);
		bar(px, x, FENCE_Y - 5, POST, 1, lit);
	}
	for (int i = 0; i < 2; ++i) {
		int y = FENCE_Y + i * 8;
		bar(px, LEFT - 3, y, RIGHT - LEFT + POST + 6, 3, wood);
		bar(px, LEFT - 3, y, RIGHT - LEFT + POST + 6, 1, lit);
		bar(px, LEFT - 3, y + 3, RIGHT - LEFT + POST + 6, 1, under);
	}
}
