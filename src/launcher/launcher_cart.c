/* launcher_cart.h. Small pixel drawings of our own, never traced, in the
 * real things' proportions (docs/research/sources.md): a Game Pak 57 x
 * 35 mm, its shoulders wider than its foot, an arched grip along its top, a
 * wide label and an arrow under it; a DS card 33 x 35 mm, darker, its label
 * cut at the lower left. Drawn into pixels once, the label printed from the
 * ROM, and kept as a texture. */
#include "launcher_cart.h"

#include <stdint.h>
#include <string.h>

#include "gfx.h"
#include "launcher_label.h"
#include "launcher_text.h"
#include "pet_look.h"
#include "pixfont.h"
#include "platform.h"
#include "rom.h"

/* a shell's plastic: lit from the upper left, itself, in the shade, its
 * outline and the recess its label lies in */
typedef struct { uint32_t hi, mid, lo, line, recess; } Plastic;
static const Plastic pak = { 0xFF7E8698u, 0xFF4A505Cu, 0xFF30353Fu, 0xFF12161Eu, 0xFF22262Eu };
static const Plastic card = { 0xFF626876u, 0xFF363A46u, 0xFF22252Eu, 0xFF0E1016u, 0xFF16181Eu };
#define SHADOW 0x50000000u
#define SHADOW_BY 2
#define PRINT 0xFFE8EEF4u    /* the DS label's strip: its word, */
#define STRIP 0xFF20242Eu    /* its ground */
#define STRIP_H (PIXFONT_CAP + 2)

typedef struct { int w, h; SDL_Rect label; } Shape;

static const Shape *shape_of(int slot, int size) {
	static const Shape paks[CART_SIZES] = {
		[CART_COMPACT] = { CART_COMPACT_W, CART_COMPACT_H, { 8, 9, 54, 28 } },
		[CART_SMALL] = { 92, 57, { 11, 12, 70, 36 } },
		[CART_LARGE] = { 114, 70, { 14, 15, 86, 45 } },
	}, cards[CART_SIZES] = {
		[CART_COMPACT] = { 41, CART_COMPACT_H, { 4, 3, 33, 34 } },
		[CART_SMALL] = { 53, 57, { 4, 4, 45, 46 } },
		[CART_LARGE] = { 66, 70, { 5, 5, 56, 57 } },
	};
	return slot == SLOT_BN5 ? &cards[size] : &paks[size];
}

int cart_w(int size) { return shape_of(SLOT_BN6, size)->w; }
int cart_h(int size) { return shape_of(SLOT_BN6, size)->h; }

SDL_Rect cart_place(int slot, SDL_Rect r, int size) {
	const Shape *s = shape_of(slot, size);
	return (SDL_Rect){ r.x + (r.w - s->w) / 2, r.y, s->w, s->h };
}

/* ---- the shapes ---- */

/* a cartridge's arch: how far over its shoulders `u` pixels in from its end */
static int rise_of(int h) { return (h + 12) / 25; }
static int arch(int u, int h) {
	int up = u < 1 ? 0 : u < 4 ? 1 : u < 9 ? 2 : 3;
	return up < rise_of(h) ? up : rise_of(h);
}

static bool in_pak(int x, int y, int w, int h) {
	int side = x < w - 1 - x ? x : w - 1 - x, down = y - rise_of(h);
	if (side < 0 || y >= h || down < -arch(side - w * 27 / 100, h)) return false;
	if (y < h / 5) return side + down >= 2;
	return side >= (w * 2 + 50) / 100 + (y == h - 1);
}

static bool in_card(int x, int y, int w, int h) {
	static const int corner[4] = { 4, 2, 1, 1 };
	int up = h - 1 - y;
	if (x < 0 || y < 0 || x >= w || y >= h) return false;
	if (y == 0 && (x == 0 || x == w - 1)) return false;
	if (up < 4 && x < corner[up]) return false;
	return up >= 8 || x < w - 1;
}

static bool inside(int slot, int x, int y, int w, int h) { return slot == SLOT_BN5 ? in_card(x, y, w, h) : in_pak(x, y, w, h); }

/* ---- the shells ---- */

typedef struct { uint32_t *px; int w, h; } Img;

static void put(Img *im, int x, int y, uint32_t c) {
	if (x >= 0 && y >= 0 && x < im->w && y < im->h) im->px[y * im->w + x] = c;
}

static void box(Img *im, SDL_Rect r, uint32_t c) {
	for (int j = 0; j < r.h; ++j)
		for (int i = 0; i < r.w; ++i) put(im, r.x + i, r.y + j, c);
}

static SDL_Rect wider(SDL_Rect r, int by) { return (SDL_Rect){ r.x - by, r.y - by, r.w + 2 * by, r.h + 2 * by }; }

static void body(Img *im, int slot, const Shape *s, const Plastic *p) {
	int w = s->w, h = s->h;
#define IN(x, y) inside(slot, x, y, w, h)
	for (int y = 0; y < im->h; ++y)
		for (int x = 0; x < im->w; ++x) {
			if (!IN(x, y)) { if (IN(x - SHADOW_BY, y - SHADOW_BY)) put(im, x, y, SHADOW); }
			else if (!IN(x - 1, y) || !IN(x + 1, y) || !IN(x, y - 1) || !IN(x, y + 1)) put(im, x, y, p->line);
			else put(im, x, y, !IN(x, y - 2) || !IN(x - 2, y) ? p->hi : !IN(x, y + 2) || !IN(x + 2, y) ? p->lo : p->mid);
		}
#undef IN
}

/* the hollow under a cartridge's arch, for a thumb: its lower lip in the light */
static void grip(Img *im, const Shape *s) {
	int from = s->w * 29 / 100, wide = s->w - 2 * from, deep = s->label.y - 5;
	for (int i = 0; i < wide; ++i) {
		int off = 2 * i - (wide - 1), down = deep * (wide * wide - off * off) / (wide * wide);
		box(im, (SDL_Rect){ from + i, 2, 1, down }, pak.lo);
		put(im, from + i, 2 + down, pak.hi);
	}
}

/* a triangle pointing down, `rows` high, round column `x` */
static void arrow(Img *im, int x, int y, int half, int rows, uint32_t c) {
	for (int r = 0; r < rows; ++r) {
		int reach = half * (rows - r) / rows;
		box(im, (SDL_Rect){ x - reach, y + r, 2 * reach + 1, 1 }, c);
	}
}

static void word_ds(Img *im, int x, int y) {
	for (const char *s = "DS"; *s; ++s) {
		const PixLetter *l = pixfont_letter(*s);
		for (int j = 0; j < PIXFONT_CAP; ++j)
			for (int i = 0; i < l->w; ++i)
				if (l->row[j] >> i & 1) put(im, x + i, y + j, PRINT);
		x += l->w + 1;
	}
}

static void print(Img *im, int slot, SDL_Rect at) {
	if (!label_print(slot, im->px + at.y * im->w + at.x, im->w, at.w, at.h)) box(im, at, STRIP);
}

static void shell_card(Img *im, const Shape *s) {
	SDL_Rect l = s->label, art = { l.x, l.y + STRIP_H, l.w, l.h - STRIP_H };
	body(im, SLOT_BN5, s, &card);
	box(im, wider(l, 1), card.recess);
	box(im, l, STRIP);
	word_ds(im, l.x + 2, l.y + 1);
	print(im, SLOT_BN5, art);
	for (int k = 0; k < 4; ++k) box(im, (SDL_Rect){ l.x, l.y + l.h - 4 + k, k + 1, 1 }, card.recess);
	arrow(im, s->w / 2, s->h - 5, 2, 2, card.hi);
}

static void shell_pak(Img *im, int slot, const Shape *s) {
	SDL_Rect l = s->label, rim = wider(l, 2);
	body(im, slot, s, &pak);
	grip(im, s);
	/* the label's bed: dark where its rim shades it, light where the rim faces up */
	box(im, rim, pak.hi);
	box(im, (SDL_Rect){ rim.x, rim.y, rim.w - 1, rim.h - 1 }, pak.lo);
	box(im, wider(l, 1), pak.recess);
	print(im, slot, l);
	for (int k = 0; k < 4; ++k) put(im, l.x + (k & 1 ? l.w - 1 : 0), l.y + (k & 2 ? l.h - 1 : 0), pak.recess);
	int foot = l.y + l.h + 3;
	arrow(im, s->w / 2, foot, s->w * 9 / 100, (s->h - 3 - foot + 1) * 2 / 3, pak.lo);
}

/* A texture a slot and size, and the ROM its label was printed from */
static struct { SDL_Texture *t; const uint8_t *of; } shells[SLOTS][CART_SIZES];
static int shells_lost;

static SDL_Texture *shell(int slot, int size) {
	if (shells_lost != P.textures_lost) {
		/* (the renderer reset: textures gone; their handles freed by SDL) */
		memset(shells, 0, sizeof shells);
		shells_lost = P.textures_lost;
	}
	const uint8_t *of = slot == SLOT_BN6 ? R.data : XR[slot - 1].data;
	SDL_Texture **t = &shells[slot][size].t;
	if (*t && shells[slot][size].of == of) return *t;
	if (*t) SDL_DestroyTexture(*t);
	static uint32_t px[(114 + SHADOW_BY) * (70 + SHADOW_BY)];
	const Shape *s = shape_of(slot, size);
	Img im = { px, s->w + SHADOW_BY, s->h + SHADOW_BY };
	memset(px, 0, sizeof px);
	if (slot == SLOT_BN5) shell_card(&im, s);
	else shell_pak(&im, slot, s);
	*t = SDL_CreateTexture(P.renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC, im.w, im.h);
	if (!*t) return NULL;
	SDL_UpdateTexture(*t, NULL, px, im.w * 4);
	SDL_SetTextureBlendMode(*t, SDL_BLENDMODE_BLEND);
	shells[slot][size].of = of;
	return *t;
}

void cart_draw(int slot, SDL_Rect r, int size, int flash) {
	SDL_Texture *t = shell(slot, size);
	SDL_Rect to = { r.x, r.y, r.w + SHADOW_BY, r.h + SHADOW_BY }, l = shape_of(slot, size)->label;
	if (t) SDL_RenderCopy(P.renderer, t, NULL, &to);
	if (flash > 0) fill_rect(r.x + l.x, r.y + l.y, l.w, l.h, rgba(255, 255, 255, flash > 255 ? 255 : flash));
}

void cart_spot(int slot, SDL_Rect r, int phase, bool lit) {
	SDL_Rect row[80], dash[512];
	int rows = 0, n = 0;
#define IN(x, y) inside(slot, x, y, r.w, r.h)
	for (int y = 0; y < r.h && rows < 80; ++y) {
		int from = 0, to = r.w;
		while (from < to && !IN(from, y)) ++from;
		while (to > from && !IN(to - 1, y)) --to;
		row[rows++] = (SDL_Rect){ r.x + from, r.y + y, to - from, 1 };
		for (int x = from; x < to && n < 512; ++x) {
			/* (dashes of three, a gap of two, clockwise round the edge) */
			int at = !IN(x, y - 1) ? x : !IN(x + 1, y) ? r.w + y : !IN(x, y + 1) ? 2 * r.w + r.h - x : !IN(x - 1, y) ? 2 * (r.w + r.h) - y : -1;
			if (at >= 0 && (at + phase) % 5 < 3) dash[n++] = (SDL_Rect){ r.x + x, r.y + y, 1, 1 };
		}
	}
#undef IN
	fill_rects(row, rows, rgba(10, 58, 80, 255));
	fill_rects(dash, n, lit ? LOOK_LABEL_GOLD : LOOK_EDGE);
}
