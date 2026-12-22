/* The rescue pack's picture as far as nothing in it moves, painted once
 * for a deal: the way home from below, a room for each place, and Tab's
 * shop with its two boards, the screen on its wall and the hatch. */
#include "duty_tab.h"

#include <stdlib.h>
#include <string.h>

#include "gfx.h"
#include "lcd_canvas.h"
#include "platform.h"

enum { W = 240, H = 160, LIT = 42 };

typedef struct {
	TabDeal deal;
	SDL_Texture *texture;
	int lost;
	unsigned generation;
	uint32_t pixel[W * (H + CUT_H)];   /* under the picture its tunnel once more, lit */
} Painting;
static Painting *painting;
static uint32_t *px;

static void dot(int x, int y, uint32_t c) {
	if (x >= 0 && x < W && y >= 0 && y < H + CUT_H) px[y * W + x] = 0xFF000000u | c;
}

static void box(int x, int y, int w, int h, uint32_t c) {
	for (int v = y; v < y + h; ++v)
		for (int u = x; u < x + w; ++u) dot(u, v, c);
}

/* `k` of 16 from one colour to the other */
static uint32_t blend(uint32_t a, uint32_t b, int k) {
	uint32_t c = 0;
	k = k < 0 ? 0 : k > 16 ? 16 : k;
	for (int s = 0; s < 24; s += 8) c |= (uint32_t)((int)(a >> s & 255) + ((int)(b >> s & 255) - (int)(a >> s & 255)) * k / 16) << s;
	return c;
}

/* From top to bottom in bands, as the game's own skies have them */
static void sky(int x, int y, int w, int h, uint32_t a, uint32_t b) {
	for (int v = 0; v < h; ++v) box(x, y + v, w, 1, blend(a, b, 16 * (v * 9 / h) / 8));
}

/* The same rough edge every time */
static int rough(int x, int seed) {
	unsigned h = (unsigned)x * 2654435761u ^ (unsigned)seed * 40503u;
	h ^= h >> 13; h *= 0x5BD1E995u;
	return (int)((h ^ h >> 15) & 255);
}

static void disc(int cx, int cy, int rx, int ry, uint32_t c) {
	for (int v = -ry; v <= ry; ++v)
		for (int u = -rx; u <= rx; ++u)
			if (u * u * ry * ry + v * v * rx * rx <= rx * rx * ry * ry) dot(cx + u, cy + v, c);
}

/* ---- the floor ---- */

typedef struct { uint32_t top, edge, front, seam; } Floor;
static const Floor net = { 0x4AA5D6, 0xC6F7FF, 0x1F4F86, 0x2E6DA6 }, ice = { 0xE7F7FF, 0xFFFFFF, 0x6BADDE, 0x94CEF7 },
	night = { 0x2B3561, 0x475A94, 0x141A3A, 0x1D2750 }, warm = { 0xC69463, 0xFFDE9C, 0x6B4231, 0x8C5A42 };

/* A gap in it, wider the further down */
static bool hole(int place, int in, int down) {
	int near = 9 - down / 5 + rough(down / 3, place) % 3, far = PLACE_W - 9 + down / 5 - rough(down / 3, place + 9) % 3;
	return in >= near && in < far;
}

static void floor_at(int x, int to, int dy, const Floor *f, int gap) {
	int g = tab_ground(x), seam = x % 14 == 0;
	for (int y = g - 4; y < CUT_H; ++y) {
		if (gap >= 0 && hole(gap, x - tab_place_x(gap), y - g + 4)) continue;
		uint32_t c = y < g + 2 ? (seam ? f->seam : f->top) : y == g + 2 ? f->edge : (y - g) % 6 == 5 || seam ? f->seam : f->front;
		if (y == g - 4) c = blend(f->top, 0, 5);
		dot(to, y + dy, c);
	}
	if (tab_ground(x - 1) > g)
		for (int y = g - 4; y < g + 3; ++y) dot(to, y + dy, f->front);
}

/* ---- the rooms ---- */

/* Panels with a line of light in them, the walls down there */
static void wall(int x, int w, int y0, uint32_t a, uint32_t b, uint32_t line) {
	sky(x, y0, w, CUT_H, a, b);
	for (int u = 6; u < w; u += 15) {
		box(x + u, y0, 1, CUT_H, line);
		for (int v = 9 + u % 11; v < CUT_H; v += 25) {
			box(x + u, y0 + v, 6, 1, line);
			box(x + u + 6, y0 + v - 1, 2, 3, blend(line, 0xFFFFFF, 7));
		}
	}
}

static void tunnel(int x, int y0, bool lit) {
	uint32_t rock = lit ? 0x7B5A73 : 0x10132C, deep = lit ? 0xE7B57B : 0x05060F, mid = lit ? 0xB57B6B : 0x0A0C1E;
	box(x, y0, PLACE_W, CUT_H, rock);
	for (int u = 0; u < PLACE_W; ++u) {
		int in = abs(2 * u - PLACE_W + 1), top = 12 + in * in * in / 3400 + rough(u / 4, 5) % 3;
		box(x + u, y0 + top, 1, CUT_H - top, mid);
		box(x + u, y0 + top + 5, 1, CUT_H - top, deep);
	}
	if (lit) {
		for (int i = 0; i < 9; ++i) box(x + rough(i, 1) % 38, y0 + rough(i, 2) % 58, 3, 1, blend(rock, 0, 5));
	} else
		for (int i = 0; i < 7; ++i) box(x + rough(i, 1) % 38, y0 + rough(i, 2) % 14, 4, 1, 0x1E234A);
}

static void open_sky(int x) {
	sky(x, 0, PLACE_W, CUT_H, 0x4A9CF7, 0xC6F0FF);
	disc(x + 9, 13, 7, 4, 0xFFFFFF);
	disc(x + 15, 10, 6, 5, 0xFFFFFF);
	disc(x + 21, 13, 7, 3, 0xFFFFFF);
	box(x + 3, 15, 24, 2, 0xD6EFFF);
	disc(x + 33, 30, 5, 3, 0xF0FBFF);
	disc(x + 37, 28, 4, 3, 0xF0FBFF);
}

static void icy(int x) {
	sky(x, 0, PLACE_W, CUT_H, 0x5A8CCE, 0xB5E0FA);
	for (int i = 0; i < 6; ++i) {
		int w = 5 + rough(i, 3) % 3, h = 9 + rough(i, 4) % 12, at = x + 7 * i;
		for (int v = 0; v < h; ++v) {
			int in = w - w * v / h;
			box(at + (w - in) / 2, v, in, 1, 0xE7F7FF);
			dot(at + (w - in) / 2 + in - 1, v, 0x94CEF7);
		}
	}
	for (int v = 0; v < 20; ++v) box(x + 27 + v / 3, 42 + v, 13 - 2 * (v / 3) + v / 2, 1, v < 2 ? 0xFFFFFF : 0x9CD6F7);
}

static void pit(int x) {
	wall(x, PLACE_W, 0, 0x2B4A84, 0x5A6BAD, 0x7394D6);
	int g = tab_ground(x);
	for (int y = g - 5; y < CUT_H; ++y)
		for (int u = 0; u < PLACE_W; ++u) dot(x + u, y, blend(0x2A1B52, 0x080414, 2 * (y - g + 5)));
}

/* What the kid drew: a dragon as high as the page */
static void drawn(int x) {
	static const char *const dragon[] = {
		"................gg........", "..r............gggg..g....", "...rr.........gg.ggggg....", ".o..rrr......gggggggg.....",
		"..oo..rrrr..ggggggg.......", ".r..ooo..rrrrggwwg........", "..rr...ooorr.gggg.........", ".............gggg...bb....",
		"..............gggg.bbb....", "......gg......ggggbbbb....", ".....g.gg....gggggbbb.....", "....g....ggggggggggb......",
		".........gggyyygggg.......", "..........ggyyyggggg......", "..........ggyyygg.ggg.....", "..........ggggggg...gg..g.",
		"..........gg..ggg....gggg.", ".........ggg..ggg.........", ".........g.g..g.g........."
	};
	wall(x, PLACE_W, 0, 0x31638C, 0x63A5C6, 0x84C6E7);
	box(x + 4, 9, 34, 36, 0x22486B);
	box(x + 3, 7, 34, 36, 0xFFFBEF);
	for (int v = 0; v < (int)(sizeof dragon / sizeof *dragon); ++v)
		for (int u = 0; dragon[v][u]; ++u) {
			char c = dragon[v][u];
			if (c != '.') dot(x + 7 + u, 14 + v, c == 'g' ? 0x39B54A : c == 'r' ? 0xEF4A4A : c == 'o' ? 0xF7A521 : c == 'y' ? 0xFFDE4A : c == 'b' ? 0x4A7BDE : 0x212121);
		}
	for (int u = 0; u < 28; ++u) dot(x + 6 + u, 36 + rough(u, 8) % 2, 0x9C6B42);
	box(x + 1, 5, 8, 4, 0xE7D69C);
	box(x + 31, 5, 8, 4, 0xE7D69C);
}

static void room(int i, int kind) {
	int x = tab_place_x(i);
	const Floor *f = kind == PLACE_COLD ? &ice : kind == PLACE_DARK ? &night : &net;
	switch (kind) {
	case PLACE_DARK: tunnel(x, 0, false); break;
	case PLACE_WIND: open_sky(x); break;
	case PLACE_STAIRS: wall(x, PLACE_W, 0, 0x4A4294, 0x9C73C6, 0xBD9CE7); break;
	case PLACE_GAP: pit(x); break;
	case PLACE_COLD: icy(x); break;
	default: drawn(x);
	}
	for (int u = 0; u < PLACE_W; ++u) floor_at(x + u, x + u, 0, f, kind == PLACE_GAP ? i : -1);
	if (kind == PLACE_DARK) {
		tunnel(0, H, true);
		for (int u = 0; u < PLACE_W; ++u) floor_at(x + u, u, H, &warm, -1);
	}
	/* The rooms are open to us. Only what holds them up is in between. */
	box(x - 1, 0, 2, tab_ground(x) - 4, 0x18294A);
	dot(x + 1, 0, 0x18294A);
}

static void ends(void) {
	/* The shaft from above, light falling down it */
	wall(0, PLACE_X, 0, 0x2B4A84, 0x20356B, 0x3C64A5);
	for (int y = 0; y < CUT_H; ++y) {
		int half = 9 + y / 9;
		for (int u = SEAT_X - half; u <= SEAT_X + half; ++u)
			if (u >= 0) dot(u, y, blend(px[y * W + u], 0xBDEFFF, 7 - y / 16));
	}
	box(0, 0, 3, CUT_H, 0x18294A);
	int x = tab_place_x(PLACES);
	wall(x, W - x, 0, 0x3184BD, 0xA5EFFF, 0xDEFFFF);
	for (int u = 0; u < PLACE_X; ++u) floor_at(u, u, 0, &net, -1);
	for (int u = x; u < W; ++u) floor_at(u, u, 0, &net, -1);
	box(x - 1, 0, 2, tab_ground(x) - 4, 0x18294A);
	box(W - 3, 0, 3, CUT_H, 0x18294A);
	box(0, 0, W, 2, 0x18294A);
	box(SEAT_X - 9, 0, 19, 2, 0xDEF7FF);
}

/* ---- the shop ---- */

static void board(int y) {
	box(0, y, 158, 1, 0xFFDE9C);
	box(0, y + 1, 158, 5, 0xB56B39);
	box(0, y + 6, 158, 1, 0x6B3921);
	box(0, y + 7, 158, 3, 0xC6945A);
	for (int i = 0; i < 9; ++i) box(rough(i, y) % 150, y + 2 + rough(i, y + 1) % 3, 6, 1, 0xA55A31);
}

static void shop(void) {
	/* The phone between them and the shop */
	box(0, VOICE_Y, W, SHOP_Y - VOICE_Y, 0x10526B);
	box(0, VOICE_Y, W, 1, 0x00314A);
	box(0, SHOP_Y - 3, W, 1, 0x42C6E7);
	box(0, SHOP_Y - 2, W, 1, 0xC6DEEF);
	box(0, SHOP_Y - 1, W, 1, 0x638494);
	/* A warm wall of planks */
	for (int x = 0; x < W; ++x) box(x, SHOP_Y, 1, H - SHOP_Y, x % 20 == 0 ? 0xC6945A : x % 20 == 1 ? 0xF7D69C : 0xE7BD7B);
	box(0, SHOP_Y, W, 2, 0xB58452);
	board(SHOP_Y + 26);
	board(SHOP_Y + 26 + 33);
	/* The bench with the screen on its wall */
	box(158, SHOP_Y, W - 158, H - SHOP_Y, 0x4A6B7B);
	box(158, SHOP_Y, 1, H - SHOP_Y, 0x21424F);
	box(159, SHOP_Y, 1, H - SHOP_Y, 0x84A5B5);
	box(160, SHOP_Y, W - 160, 2, 0x2F4F5F);
	int x = GRID_X - 5, y = GRID_Y - 5, w = SQUARE * PACK_W + 10, h = SQUARE * PACK_H + 9;
	box(x - 1, y - 1, w + 2, h + 2, 0x00314A);
	box(x, y, w, h, 0xA5BDD6);
	box(x + 2, y + 2, w - 4, h - 4, 0x0A3A50);
	for (int u = 0; u <= PACK_W; ++u) box(GRID_X + u * SQUARE, GRID_Y, 1, SQUARE * PACK_H, 0x105F7A);
	for (int v = 0; v <= PACK_H; ++v) box(GRID_X, GRID_Y + v * SQUARE, SQUARE * PACK_W, 1, 0x105F7A);
}

/* ---- the texture ---- */

void tab_paint_end(void) {
	if (!painting) return;
	if (painting->texture && painting->lost == P.textures_lost) SDL_DestroyTexture(painting->texture);
	free(painting);
	painting = NULL;
}

static bool painted(void) {
	Painting *p = painting;
	if (p && p->lost == P.textures_lost && p->generation == lcd_canvas_gen() && !memcmp(&p->deal, &tab.deal, sizeof p->deal)) return p->texture != NULL;
	tab_paint_end();
	p = painting = calloc(1, sizeof *p);
	if (!p) return false;
	p->deal = tab.deal;
	p->lost = P.textures_lost;
	p->generation = lcd_canvas_gen();
	px = p->pixel;
	for (int i = 0; i < PLACES; ++i) room(i, tab.deal.place[i]);
	ends();
	shop();
	lcd_canvas_pixels(p->pixel, W * (H + CUT_H));
	p->texture = SDL_CreateTexture(P.renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC, W, H + CUT_H);
	if (p->texture) SDL_UpdateTexture(p->texture, NULL, p->pixel, W * 4);
	return p->texture != NULL;
}

bool tab_paint(int x, int y) {
	if (!painted()) return false;
	SDL_Rect from = { 0, 0, W, H }, to = { x, y, W, H };
	SDL_RenderCopy(P.renderer, painting->texture, &from, &to);
	return true;
}

void tab_paint_lit(int x, int y, SDL_Rect r) {
	for (int i = 0; i < PLACES; ++i) {
		SDL_Rect place = { tab_place_x(i) + 1, 0, PLACE_W - 2, tab_ground(tab_place_x(i) + PLACE_W / 2) + 4 }, cut;   /* (down to the floor) */
		if (tab.deal.place[i] != PLACE_DARK || !painting || !painting->texture || !SDL_IntersectRect(&r, &place, &cut)) continue;
		SDL_Rect from = { cut.x - tab_place_x(i), H + cut.y, cut.w, cut.h }, to = { x + cut.x, y + cut.y, cut.w, cut.h };
		SDL_RenderCopy(P.renderer, painting->texture, &from, &to);
	}
}
