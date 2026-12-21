/* Tab's cabinet. The grid and the little CRT share a dial. A crystal
 * travels point first, turns over on contact and keeps its cut. */
#include "converter.h"

#include "cafe_game.h"
#include "gfx.h"
#include "pet_look.h"
#include "pixfont.h"
#include "text.h"

enum { LEFT = 33, BASE = 146, DX = 15, DY = 14, SCREEN = 122, WIDE = 112 };
#define GLASS rgba(0, 3, 5, 255)
#define METAL rgba(98, 102, 105, 255)
#define TRIM rgba(176, 191, 188, 255)
#define LAMP rgba(81, 227, 231, 255)
#define COPPER rgba(221, 110, 39, 255)

/* Typeset the spine bottom to top without rotating a texture. */
static void spine(int x, int y) {
	static const char label[] = "energy converter";
	fill_rect(x + 4, y + 8, 14, 148, METAL);
	fill_rect(x + 7, y + 4, 11, 4, METAL);
	fill_rect(x + 5, y + 6, 3, 2, METAL);
	fill_rect(x + 20, y + 4, 3, 152, COPPER);
	SDL_Rect ink[384];
	int n = 0, v = y + 80 + (pixfont_width(label, 1) + (int)sizeof label - 2) / 2;
	for (const char *p = label; *p; ++p) {
		const char *const *rows;
		int w = pixfont_glyph(*p, &rows);
		for (int r = 0; rows && r < PIXFONT_H && rows[r]; ++r)
			for (int c = 0; c < w && rows[r][c]; ++c)
				if (rows[r][c] == '#' && n < 384) ink[n++] = (SDL_Rect){ x + 7 + r, v - c, 1, 1 };
		v -= w + 2;
	}
	fill_rects(ink, n, WHITE);
}

/* Draw the two rings through both panes. Only the narrow edges of
 * the dial show through the grid and the green scan lines. */
static void dial(int x, int y, int radius) {
	SDL_Rect marks[320];
	int n = 0, a = radius, b = radius - 4;
	for (int h = 0; h <= radius; ++h) {
		while (a && a * a + h * h > radius * radius) --a;
		while (b && b * b + h * h > (radius - 4) * (radius - 4)) --b;
		for (int side = -1; side <= 1; side += 2) {
			marks[n++] = (SDL_Rect){ x - a, y + h * side, a - b + 1, 1 };
			marks[n++] = (SDL_Rect){ x + b, y + h * side, a - b + 1, 1 };
		}
	}
	fill_rects(marks, n, rgba(33, 38, 40, 255));
}

static void field(int x, int y) {
	fill_rect(x, y, 240, 160, rgba(0, 16, 15, 235));
	fill_rect(x + 24, y + 4, 94, 152, TRIM);
	fill_rect(x + 25, y + 5, 92, 150, GLASS);
	dial(x + 120, y + 80, 78);
	dial(x + 120, y + 80, 62);
	spine(x, y);
	SDL_Rect lines[CONV_W + CONV_H + 2], joints[(CONV_W + 1) * (CONV_H + 1)];
	int n = 0, count = 0;
	for (int i = 0; i <= CONV_W; ++i) {
		int u = x + LEFT - 7 + DX * i;
		lines[n++] = (SDL_Rect){ u, y + 5, 1, 150 };
		for (int j = 0; j <= CONV_H; ++j)
			joints[count++] = (SDL_Rect){ u - 1, y + BASE + 6 - DY * j, 3, 3 };
	}
	for (int i = 0; i <= CONV_H; ++i)
		lines[n++] = (SDL_Rect){ x + 26, y + BASE + 7 - DY * i, DX * CONV_W, 1 };
	fill_rects(lines, n, rgba(22, 38, 40, 255));
	fill_rects(joints, count, rgba(36, 64, 65, 255));
	fill_rect(x + 25, y + 153, 92, 1, TRIM);
}

static void block(int x, int y, bool falling, bool lit) {
	int d = falling ? -1 : 1;
	SDL_Color steel = lit ? WHITE : METAL;
	fill_rect(x - 6, y - 6, 12, 12, TRIM);
	fill_rect(x - 5, y - 7, 10, 14, TRIM);
	fill_rect(x - 7, y - 5, 14, 10, TRIM);
	fill_rect(x - 6, y - 5, 12, 10, steel);
	fill_rect(x - 5, y - 6, 10, 12, steel);
	fill_rect(x - 6, y + d * 5, 12, 1, LOOK_INK);
	fill_rect(x - 5, y + d * 6, 10, 1, LOOK_CARD_DARK);
	for (int k = 0; k < 2; ++k)
		fill_rect(x - 5 + k * 9, y + d * 3, 1, 1, WHITE);
	for (int i = 0; i < 3; ++i) {
		fill_rect(x - i - 1, y + d * (i - 2), 1, 1, LOOK_PAGE);
		fill_rect(x + i, y + d * (i - 2), 1, 1, LOOK_PAGE);
	}
	fill_rect(x - 3, y + d, 6, 1, LOOK_CARD_DARK);
}

static const SDL_Color colour[] = {
	{ 0,201,246,255 }, { 239,17,28,255 }, { 252,114,0,255 }, { 58,224,7,255 },
	{ 176,38,243,255 }, { 17,67,255,255 }, { 245,12,124,255 }, { 244,207,0,255 }
};

/* From the point out to the broad edge. Three planes catch the
 * light, with a different tiny notch on each colour. */
static void jewel(int x, int y, int kind, bool falling, bool lit, int tick) {
	if (kind == CONV_BLOCK) { block(x, y, falling, lit); return; }
	static const int cut[][3] = { {2,5,2}, {7,2,2}, {1,2,4}, {2,7,2},
		{5,2,5}, {5,5,5}, {7,7,2}, {7,5,7} };
	int k = kind - 1;
	SDL_Color c = colour[k];
	SDL_Color shade = rgba(c.r * 3 / 7, c.g * 3 / 7, c.b * 3 / 7, 255);
	SDL_Color light = rgba(128 + c.r / 2, 128 + c.g / 2, 128 + c.b / 2, 255);
	int d = falling ? 1 : -1;
	SDL_Rect body[14], plane[14], edge[14], shine[14], mark[9];
	for (int i = 0; i < 14; ++i) {
		int w = i == 13 ? 5 : 1 + i / 2;
		int v = y + (falling ? -7 : 6) + d * i;
		body[i] = (SDL_Rect){ x - w, v, w * 2, 1 };
		plane[i] = (SDL_Rect){ x - w + i / 4, v, w + 1, 1 };
		edge[i] = (SDL_Rect){ x - w, v, i == 12 ? 2 * w : 1, 1 };
		shine[i] = (SDL_Rect){ x + i / 4 - 1, v, i > 9 ? 2 : 1, 1 };
	}
	fill_rects(body, 14, lit ? light : shade);
	fill_rects(plane, 13, lit ? WHITE : c);
	fill_rects(edge, 13, lit ? WHITE : light);
	fill_rects(shine, 13, light);
	int n = 0;
	for (int j = 0; j < 3; ++j)
		for (int i = 0; i < 3; ++i)
			if (cut[k][j] & (4 >> i)) mark[n++] = (SDL_Rect){ x - 3 + i, y + (falling ? 1 : -4) + j, 1, 1 };
	fill_rects(mark, n, shade);
	fill_rect(x - 5, y + d * 4, 11, 1, WHITE);
	int gleam = (tick / 3 + kind * 5) % 18;
	if (gleam < 5) {
		fill_rect(x + 1, y + d * 2, 1, 5, WHITE);
		fill_rect(x - 1, y + d * 3, 5, 1, WHITE);
	}
}

/* A column flashes from top to bottom. Draw behind any piece the
 * player has slid into the gap since the match. */
static void dissolving(const Converter *g, int c, int x, int y, int tick) {
	for (int k = 0; k < g->count[c]; ++k) {
		int t = CONV_CLEAR - g->glow[c] - (g->count[c] - k - 1);
		int v = y + BASE - DY * (g->start[c] + k);
		int kind = g->flash[c][k];
		if (t < 4) {
			jewel(x, v, kind, false, t >= 0, tick);
			if (t >= 1) {
				fill_rect(x - 6, v - 4, 12, 8, WHITE);
				fill_rect(x - 4, v - 6, 8, 12, WHITE);
			}
		} else if (t < 12) {
			SDL_Color ring = kind == CONV_BLOCK ? TRIM : colour[kind - 1];
			int r = t - 1;
			for (int i = -1; i <= 1; i += 2) {
				fill_rect(x - 2, v + r * i, 5, 1, ring);
				fill_rect(x + r * i, v - 2, 1, 5, ring);
				for (int j = -1; j <= 1; j += 2) {
					int u = x + r * i * 3 / 4, h = v + r * j * 3 / 4;
					fill_rect(u - 1, h, 3, 1, LOOK_PANEL_GOLD);
					fill_rect(u, h - 1, 1, 3, WHITE);
				}
			}
		}
	}
}

static void bracket(int x, int y, int tick) {
	int shine = tick / 8 % 2;
	for (int side = -1; side <= 1; side += 2) {
		int v = y + side * 8;
		fill_rect(x - DX, v - 1, DX * 2 + 1, 3, COPPER);
		fill_rect(x - DX, v, DX * 2 + 1, 1, LOOK_GOLD);
		fill_rect(x - 3, v - 1, 7, 2, shine ? WHITE : LOOK_PANEL_GOLD);
		int edge = x + side * DX;
		fill_rect(edge - 1, y - 7, 3, 15, COPPER);
		fill_rect(edge, y - 7, 1, 15, LOOK_GOLD);
	}
	for (int i = -1; i <= 1; i += 2)
		for (int j = -1; j <= 1; j += 2) {
			int u = x + i * DX, v = y + j * 8;
			fill_rect(u - 2, v - 2, 5, 5, LOOK_ORANGE);
			fill_rect(u - 1, v - 1, 3, 3, WHITE);
		}
}

static void bezel(int x, int y, int w, int h) {
	fill_rect(x, y, w, h, TRIM);
	fill_rect(x + 1, y + 1, w - 2, h - 2, GLASS);
}

static void board(const Converter *g, int x, int y, int tick) {
	SDL_Rect glass = { x + 25, y + 5, 92, 150 };
	gfx_clip(&glass);
	for (int c = 0; c < CONV_W; ++c) {
		int u = x + LEFT + c * DX;
		if (g->glow[c]) dissolving(g, c, u, y, tick);
		for (int i = 0; i < g->height[c]; ++i) {
			int a = u, b = y + BASE - i * DY;
			int side = c - g->sx, t = g->swapped;
			if (t && (side == 0 || side == 1) && i == g->destination[side]) {
				a += (side ? -1 : 1) * DX * t / CONV_SWAP;
				b -= (g->sy - i) * DY * t / CONV_SWAP;
				b += (side ? 1 : -1) * t * (CONV_SWAP - t) / 2;
			}
			bool touch = i == g->height[c] - 1 && g->settle[c];
			jewel(a, b, g->stack[c][i], touch && g->settle[c] > 4, touch, tick);
		}
	}
	for (int i = 0; i < CONV_DROPS; ++i) {
		const ConverterDrop *d = &g->fall[i];
		if (!d->kind || d->y > (CONV_H + 1) * CONV_UNIT) continue;
		jewel(x + LEFT + d->col * DX, y + BASE - d->y * DY / CONV_UNIT, d->kind, true, false, tick);
	}
	fill_rect(x + 25, y + BASE + 7 - DY * CONV_H, 92, 1, LOOK_ORANGE);
	SDL_Rect full = { x, y, 240, 160 };
	gfx_clip(&full);
	if (g->over) {
		bezel(x + 28, y + 58, 86, 43);
		fill_rect(x + 29, y + 59, 84, 16, METAL);
		look_title(x + 71 - look_title_width("OVERFLOW") / 2, y + 64, "OVERFLOW", WHITE);
		fill_rect(x + 29, y + 75, 84, 2, COPPER);
		if (g->over >= CONV_SHOT) cafe_key(x + 71, y + 86, true);
		return;
	}
	int u = x + LEFT + g->x * DX + 7, v = y + BASE - g->y * DY;
	bracket(u, v, tick);
	if (!g->running) {
		/* Even from the base row, keep the prompt clear of the
		 * coloured pieces directly above the selected pair. */
		int key = g->y ? v : v - DY;
		cafe_key(u, key + (g->y < 7 ? -18 : 18), tick % 40 < 20);
	}
}

/* A cropped cabinet portrait answers a knockout above the score. */
static void nameplate(const Converter *g, int x, int y) {
	bezel(x, y + 4, WIDE, 31);
	int recoil = g->shot > CONV_SHOT - 12 ? (g->shot - CONV_SHOT + 12) / 3 : 0;
	text_draw(x + 6, y + 12, "MegaMan", recoil ? LAMP : LOOK_TEXT, TEXT_LEFT);
	Anim actor = { .spr = sprite_get(SPR_MUGSHOT, FACE_MEGAMAN) };
	SDL_Rect crop = { x + 59, y, WIDE - 55, 34 };
	gfx_clip(&crop);
	sprite_draw_scaled(&actor, x + 88 - recoil, y + 13, 1, true, 255);
}

static void readout(int x, int y, const char *label, unsigned number, bool plate, bool lit) {
	char digits[16];
	if (plate) {
		fill_rect(x, y + 1, 53, 12, METAL);
		bezel(x + 59, y, WIDE - 59, 14);
	} else bezel(x, y, WIDE, 14);
	fill_rect(x + 55, y + 1, 3, 12, lit ? LOOK_PANEL_GOLD : COPPER);
	look_title(x + (55 - look_title_width(label)) / 2, y + 4, label, LOOK_TEXT);
	snprintf(digits, sizeof digits, "%u", number);
	SDL_Color c = lit ? WHITE : LAMP;
	if (text_width(digits) < 49) text_draw(x + WIDE - 5, y, digits, c, TEXT_RIGHT);
	else look_caps(x + WIDE - 5 - look_caps_width(digits), y + 4, digits, c, GLASS);
}

static void score(const Converter *g, int x, int y) {
	bool hit = g->shot > CONV_SHOT - 7;
	readout(x, y + 37, "BEST", g->best, true, hit && g->score == g->best);
	readout(x, y + 52, "SCORE", g->score, true, hit);
	readout(x, y + 69, "CHAIN", g->chain, false, g->charge > g->window - 8 && g->charge);
	readout(x, y + 84, "SMASH", g->smash, false, hit && !g->hp);
	readout(x, y + 143, "VIRUS HP", g->enter > CONV_BLINK ? 0 : (unsigned)g->hp, false, hit);
	if (g->charge) {
		int width = ((WIDE - 2) * g->charge + g->window - 1) / g->window;
		fill_rect(x + 1, y + 81, width, 3, COPPER);
		fill_rect(x + 1, y + 81, width, 1, LOOK_PANEL_GOLD);
	}
}

/* The luminous edge of the swing curls down to the floor in six
 * frames. The score and the flash hit on the same frame. */
static void arc(int x, int y, int t) {
	SDL_Rect light[40], edge[40];
	int n = 0;
	for (int h = 0; h < 40; ++h) {
		if (h < 7 * t) continue;
		int w = 0;
		while ((w + 1) * (w + 1) <= h * (40 - h)) ++w;
		int thick = 1 + w * 4 / 5;
		int u = x + 6 + w * 2;
		edge[n] = (SDL_Rect){ u - thick, y + h, thick, 1 };
		light[n++] = (SDL_Rect){ u - thick / 2, y + h, 2 + thick / 2, 1 };
	}
	fill_rects(edge, n, rgba(0, 211, 171, 255));
	fill_rects(light, n, t < 3 ? WHITE : rgba(147, 255, 246, 255));
}

static void opponent(const Converter *g, int x, int y, int tick, int t) {
	/* Idling BtlrCard families, with no companion OBJ required. */
	static const int ids[] = { 1, 7, 8, 6, 23, 12, 15, 20 };
	if (!g->hp || g->enter > CONV_BLINK || (g->enter && ((g->enter - 1) / 3) % 2)) return;
	Sprite *s = sprite_get(SPR_VIRUS, ids[g->smash % (sizeof ids / sizeof *ids)]);
	int frames = sprite_frame_count(s, 0);
	bool hit = t >= 2 && t < 8;
	if (frames) sprite_draw_frame(s, 0, tick / 7 % frames, x + (hit ? 2 : 0), y, true, hit ? SPRITE_WHITE : 0, FX_NO_SHADOW);
}

static void arena(const Converter *g, int x, int y, int tick) {
	SDL_Rect crt = { x + 1, y + 98, WIDE - 2, 45 };
	gfx_clip(&crt);
	Anim logo = { .spr = sprite_get(SPR_MUGSHOT, FACE_MEGAMAN) };
	sprite_draw_scaled(&logo, x + 70, y + 112, 3, true, 144);
	fill_rect(x, y + 98, WIDE, 45, rgba(0, 170, 144, 192));
	for (int i = 0; i < 9; ++i)
		fill_rect(x, y + 98 + 3 * i, WIDE, 3, rgba(5, 245, 196, 160 - 18 * i));
	SDL_Rect lines[23];
	for (int i = 0; i < 23; ++i)
		lines[i] = (SDL_Rect){ x, y + 98 + 2 * i, WIDE, 1 };
	fill_rects(lines, 23, GLASS);
	fill_rect(x, y + 98 + tick / 4 % 45, WIDE, 4, rgba(160, 255, 238, 49));
	int t = CONV_SHOT - g->shot;
	opponent(g, x + 84, y + 134, tick, t);
	if (t < 15) {
		cafe_mega(x + 32, y + 139, 19, t < 3 ? 2 : 3, false);
		if (t < 6) arc(x + 33, y + 101, t);
	} else cafe_mega(x + 30, y + 139 - tick / 12 % 2, 0, 0, false);
}

void converter_draw(int x, int y, int tick) {
	const Converter *g = converter_view();
	field(x, y);
	board(g, x, y, tick);
	arena(g, x + SCREEN, y, tick);
	SDL_Rect full = { x, y, 240, 160 };
	gfx_clip(&full);
	score(g, x + SCREEN, y);
	nameplate(g, x + SCREEN, y);
	gfx_clip(&full);
}
