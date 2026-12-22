/* pet_look.h. The measures are BN6's: KeyItem's band is 14 rows over a
 * row of the rails' shadow, its title 7 rows from x 16, y 4; its list
 * window a pixel of light edge, three of cyan band and a sunk blue edge
 * round the navy field; its information box a light green field in a
 * dark outline. The letters of the lists are the chat font's glyphs as
 * the ROM holds them; the capitals are the engine's own (minifont's and
 * pixfont's letters drawn heavier, as BN6's labels and titles are), as
 * BN6 draws its labels from pictures of each word, not from a font. */
#include "pet_look.h"

#include <stdio.h>
#include <string.h>

#include "bn6.h"
#include "chips.h"
#include "minifont.h"
#include "pixfont.h"
#include "pet_type.h"
#include "platform.h"
#include "rom.h"
#include "rom_text.h"
#include "wide_letter.h"

/* a row of pixels from x0 to x1 (both in) */
static void span(int x0, int x1, int y, SDL_Color c) {
	if (x1 >= x0) fill_rect(x0, y, x1 - x0 + 1, 1, c);
}

/* ---- the screen ---- */

/* a rail's column: its light, three of metal and its shadow (the right
 * one mirrored), from row y0 down h */
static void rail(int x, int y0, int h, bool right) {
	fill_rect(x + (right ? 4 : 0), y0, 1, h, right ? LOOK_METAL_LO : LOOK_METAL_HI);
	fill_rect(x + 1, y0, 3, h, LOOK_METAL);
	fill_rect(x + (right ? 0 : 4), y0, 1, h, right ? LOOK_METAL_HI : LOOK_METAL_LO);
}

/* the band's ends: the rails seven wide, their tops rounded */
static void band_ends(int x, int y, int w) {
	int rx = x + w - 1;
	SDL_Rect m[40], hi[40], lo[40];
	int nm = 0, nhi = 0, nlo = 0;
	for (int r = 0; r < LOOK_BAND_H; ++r) {
		int in = r < 4 ? 3 - r : 0;
		m[nm++] = (SDL_Rect){ x + in, y + r, 6 - in, 1 };
		m[nm++] = (SDL_Rect){ x + w - 7, y + r, 7 - in, 1 };
		lo[nlo++] = (SDL_Rect){ x + 6, y + r, 1, 1 };
		hi[nhi++] = (SDL_Rect){ x + w - 7, y + r, 1, 1 };
		if (r == 0) {
			hi[nhi++] = (SDL_Rect){ x + 3, y, 3, 1 };
			hi[nhi++] = (SDL_Rect){ x + w - 7, y, 4, 1 };
		} else if (r < 4) {
			hi[nhi++] = (SDL_Rect){ x + in, y + r, 2, 1 };
			hi[nhi++] = (SDL_Rect){ rx - in - 1, y + r, 2, 1 };
		} else {
			hi[nhi++] = (SDL_Rect){ x, y + r, 1, 1 };
			if (r == 4) hi[nhi++] = (SDL_Rect){ rx, y + r, 1, 1 };
			else lo[nlo++] = (SDL_Rect){ rx, y + r, 1, 1 };
		}
	}
	lo[nlo++] = (SDL_Rect){ x, y + LOOK_BAND_H, 7, 1 };
	lo[nlo++] = (SDL_Rect){ x + w - 7, y + LOOK_BAND_H, 7, 1 };
	fill_rects(m, nm, LOOK_METAL);
	fill_rects(hi, nhi, LOOK_METAL_HI);
	fill_rects(lo, nlo, LOOK_METAL_LO);
}

void look_stripes(int sx, int y, int right, int h) {
	SDL_Rect r[32];
	int n = 0;
	if (right >= sx) r[n++] = (SDL_Rect){ sx, y + 6, right - sx + 1, 1 };
	if (right >= sx - 1) r[n++] = (SDL_Rect){ sx - 1, y + 7, right - sx + 2, 1 };
	for (int k = 8; k < h && n < 30; ++k) r[n++] = (SDL_Rect){ sx + 6 - k, y + k, 3, 1 };
	if (right >= sx + 2) r[n++] = (SDL_Rect){ sx + 2, y + 10, right - sx - 1, 1 };
	if (right >= sx + 1) r[n++] = (SDL_Rect){ sx + 1, y + 11, right - sx, 1 };
	for (int k = 12; k < h && n < 32; ++k) r[n++] = (SDL_Rect){ sx + 12 - k, y + k, 2, 1 };
	fill_rects(r, n, LOOK_GREEN);
}

/* the foot: a rail across, a groove along its middle */
static void foot(int x, int y, int w) {
	span(x, x + w - 1, y, LOOK_METAL_HI);
	fill_rect(x, y + 1, w, 3, LOOK_METAL);
	fill_rect(x, y + 1, 1, 3, LOOK_METAL_LO);
	span(x + 24, x + w - 25, y + 2, LOOK_METAL_LO);
	span(x + 24, x + w - 25, y + 3, LOOK_METAL_HI);
	span(x, x + w - 1, y + 4, LOOK_METAL_LO);
}

void look_band_space(int x, int y, int w, const char *title, int end) {
	fill_rect(x + 7, y, w - 14, LOOK_BAND_H, LOOK_BAND);
	band_ends(x, y, w);
	look_title(x + 16, y + 4, title, LOOK_PAGE);
	int sx = x + w - 97, after = x + 16 + look_title_width(title) + 12;
	if (after < x + end + 10) after = x + end + 10;
	if (after < x + w - 8) look_stripes(sx > after ? sx : after, y, x + w - 8, LOOK_BAND_H);
}

void look_band(int x, int y, int w, const char *title) {
	look_band_space(x, y, w, title, 0);
}

SDL_Rect look_screen(int x, int y, int w, int h, const char *title) {
	if (!gfx_in_memory()) platform_detail_begin();
	look_band(x, y, w, title);
	fill_rect(x + 7, y + LOOK_BAND_H, w - 14, 1, LOOK_GREEN);
	int top = y + LOOK_BAND_H + 1, foot_y = y + h - LOOK_RAIL;
	rail(x, top, foot_y - top, false);
	rail(x + w - LOOK_RAIL, top, foot_y - top, true);
	SDL_Rect body = { x + LOOK_RAIL, top, w - 2 * LOOK_RAIL, foot_y - top };
	fill_rect(body.x, body.y, body.w, body.h, LOOK_GREEN);
	foot(x, foot_y, w);
	return body;
}

void look_band_note(int x, int y, int w, const char *s, SDL_Color c) {
	look_caps(x + w - 10 - look_caps_width(s), y + 12, s, c, LOOK_GREEN_LO);
}

int look_hint_width(const char *key, const char *what) { return look_caps_width(key) + 6 + look_caps_width(what) + 1; }

void look_hint(int x, int y, const char *key, const char *what) {
	int kw = look_caps_width(key) + 1;
	look_caps(x, y, key, LOOK_PAGE, LOOK_GREEN_LO);
	look_caps(x + kw, y, ":", LOOK_PAGE, LOOK_GREEN_LO);
	look_caps(x + kw + 6, y, what, LOOK_ORANGE, LOOK_GREEN_LO);
}

/* ---- windows ---- */

/* a raised edge round x, y, w, h: light along the top and left, blue
 * along the bottom and right, the corners left out */
static void raised(int x, int y, int w, int h) {
	span(x + 1, x + w - 2, y, LOOK_EDGE_HI);
	fill_rect(x, y + 1, 1, h - 2, LOOK_EDGE_HI);
	fill_rect(x + 1, y + 1, 1, 1, LOOK_EDGE_HI);
	span(x + 1, x + w - 2, y + h - 1, LOOK_EDGE_LO);
	fill_rect(x + w - 1, y + 1, 1, h - 2, LOOK_EDGE_LO);
	fill_rect(x + w - 2, y + h - 2, 1, 1, LOOK_EDGE_LO);
}

/* a sunk edge round the field: blue along its top and left, light along
 * its bottom and right, a corner pixel more of each */
static void sunk(SDL_Rect f) {
	span(f.x - 1, f.x + f.w - 1, f.y - 1, LOOK_EDGE_LO);
	fill_rect(f.x - 1, f.y, 1, f.h, LOOK_EDGE_LO);
	fill_rect(f.x, f.y, 1, 1, LOOK_EDGE_LO);
	span(f.x - 1, f.x + f.w, f.y + f.h, LOOK_EDGE_HI);
	fill_rect(f.x + f.w, f.y - 1, 1, f.h + 1, LOOK_EDGE_HI);
	fill_rect(f.x + f.w - 1, f.y + f.h - 1, 1, 1, LOOK_EDGE_HI);
}

static void shadow(int x, int y, int w, int h) {
	fill_rect(x + w, y + 3, 1, h - 3, LOOK_GREEN_LO);
	span(x + 2, x + w, y + h, LOOK_GREEN_LO);
}

SDL_Rect look_window(int x, int y, int w, int h, int top, bool bar) {
	int right = bar ? LOOK_FRAME_BAR : LOOK_FRAME;
	SDL_Rect f = { x + LOOK_FRAME, y + LOOK_FRAME + top, w - LOOK_FRAME - right, h - 2 * LOOK_FRAME - top };
	fill_rect(x + 1, y + 1, w - 2, h - 2, LOOK_EDGE);
	raised(x, y, w, h);
	shadow(x, y, w, h);
	fill_rect(f.x, f.y, f.w, f.h, LOOK_NAVY);
	sunk(f);
	if (bar) {
		/* (the track: two pixels sunk in the band, light on its right and foot) */
		int tx = f.x + f.w + 3;
		fill_rect(tx, f.y, 2, f.h, LOOK_NAVY);
		span(tx, tx + 1, f.y, LOOK_EDGE_LO);
		fill_rect(tx + 2, f.y, 1, f.h + 1, LOOK_EDGE_HI);
		span(tx, tx + 1, f.y + f.h, LOOK_EDGE_HI);
	}
	return f;
}

SDL_Rect look_box_field(int x, int y, int w, int h) {
	/* (too small for the band: the raised edge alone) */
	int in = h < LOOK_BOX_BAND ? 1 : 3;
	return (SDL_Rect){ x + in, y + in, w - 2 * in, h - 2 * in };
}

SDL_Rect look_box(int x, int y, int w, int h, SDL_Color fill) {
	SDL_Rect f = look_box_field(x, y, w, h);
	if (h < LOOK_BOX_BAND) {
		fill_rect(f.x, f.y, f.w, f.h, fill);
		raised(x, y, w, h);
		return f;
	}
	fill_rect(x + 1, y + 1, w - 2, h - 2, LOOK_EDGE);
	raised(x, y, w, h);
	fill_rect(f.x, f.y, f.w, f.h, fill);
	sunk(f);
	return f;
}

void look_scroll(SDL_Rect win, int top, int first, int shown, int n) {
	if (n <= shown || shown <= 0) return;
	int tx = win.x + win.w - LOOK_FRAME_BAR + 3, ty = win.y + LOOK_FRAME + top + 1, th = win.h - 2 * LOOK_FRAME - top - 2;
	int bh = th * shown / n, by = ty + (th - (bh < 5 ? 5 : bh)) * first / (n - shown);
	if (bh < 5) bh = 5;
	fill_rect(tx, by, 2, bh, LOOK_TEXT);
	fill_rect(tx + 1, by + 1, 1, bh - 1, LOOK_GREEN_HI);
}

/* ---- the other kinds ---- */

SDL_Rect look_card(int x, int y, int w, int h) {
	/* (the Library's card: an outline, a light rim along its top and left,
	 * the grey face; its top left corner cut four pixels across) */
	static const SDL_Color line = { 74, 99, 115, 255 }, rim = { 222, 222, 222, 255 };
	const int cut = 4, fy = y + h - LOOK_CARD_FOOT;
	for (int r = 0; r < cut; ++r) {
		fill_rect(x + cut - r, y + r, 1, 1, line);
		span(x + cut - r + 1, x + w - 2, y + r, r == 0 ? rim : r == 1 ? rim : LOOK_CARD_GREY);
		if (r > 0) fill_rect(x + cut - r + 1, y + r, 1, 1, rim);
	}
	fill_rect(x, y + cut, 1, h - cut, line);
	fill_rect(x + w - 1, y, 1, h, line);
	fill_rect(x + 1, y + cut, 1, fy - y - cut, rim);
	fill_rect(x + 2, y + cut, w - 3, fy - y - cut, LOOK_CARD_GREY);
	/* (the contacts: an outline over and under them, gold in columns of two, lighter at their top, a glint at their foot) */
	static const SDL_Color dark = { 173, 132, 57, 255 }, top = { 198, 181, 115, 255 }, gold = { 231, 222, 115, 255 };
	span(x, x + w - 1, fy, line);
	span(x, x + w - 1, y + h - 1, line);
	SDL_Rect rd[64], rt[64], rg[64], rr[64];
	int nd = 0, nt = 0, ng = 0, nr = 0;
	int foot_h = LOOK_CARD_FOOT - 2, gold_h = (LOOK_CARD_FOOT - 1 < 6 ? LOOK_CARD_FOOT - 1 : 6) - 2, rim_h = LOOK_CARD_FOOT - 1 - 6;
	for (int cx = x + 1; cx < x + w - 1 && nd < 64; cx += 4) {
		rd[nd++] = (SDL_Rect){ cx, fy + 1, cx + 2 <= x + w - 1 ? 2 : 1, foot_h };
		if (cx + 2 < x + w - 1) {
			int cw = cx + 4 <= x + w - 1 ? 2 : 1;
			rt[nt++] = (SDL_Rect){ cx + 2, fy + 1, cw, 1 };
			if (gold_h > 0) rg[ng++] = (SDL_Rect){ cx + 2, fy + 2, cw, gold_h };
			if (rim_h > 0) rr[nr++] = (SDL_Rect){ cx + 2, fy + 6, cw, rim_h };
		}
	}
	fill_rects(rd, nd, dark);
	fill_rects(rt, nt, top);
	fill_rects(rg, ng, gold);
	fill_rects(rr, nr, rim);
	return (SDL_Rect){ x + 2, y + 2, w - 4, fy - y - 2 };
}

void look_pill(int x, int y, int w) {
	/* (STATUS's: a light row along its top, its ends pointed, light on their
	 * upper slant and blue on the lower, a blue row along its foot, the
	 * body's shade under it and its right end) */
	static const SDL_Color body = { 66, 198, 231, 255 }, light = { 107, 222, 255, 255 }, blue = { 16, 140, 239, 255 };
	const int half = 7, rx = x + w - 1;
	SDL_Rect rb[16], rl[20], ru[20], rs[12];
	int nb = 0, nl = 0, nu = 0, ns = 0;
	rl[nl++] = (SDL_Rect){ x + half - 1, y, rx - x - 2 * half + 3, 1 };
	for (int r = 1; r < LOOK_PILL_H - 1; ++r) {
		int in = r <= half ? half - r : r - half - 1;
		int bw = rx - x - 2 * in - 3;
		if (bw > 0) rb[nb++] = (SDL_Rect){ x + in + 2, y + r, bw, 1 };
		if (r <= half) {
			rl[nl++] = (SDL_Rect){ x + in, y + r, 2, 1 };
			rl[nl++] = (SDL_Rect){ rx - in - 1, y + r, 2, 1 };
		} else {
			ru[nu++] = (SDL_Rect){ x + in, y + r, 2, 1 };
			ru[nu++] = (SDL_Rect){ rx - in - 1, y + r, 2, 1 };
			rs[ns++] = (SDL_Rect){ rx - in + 1, y + r, 1, 1 };
		}
	}
	ru[nu++] = (SDL_Rect){ x + half - 1, y + LOOK_PILL_H - 1, rx - x - 2 * half + 3, 1 };
	rs[ns++] = (SDL_Rect){ x + half, y + LOOK_PILL_H, rx - x - 2 * half + 3, 1 };
	fill_rects(rb, nb, body);
	fill_rects(rl, nl, light);
	fill_rects(ru, nu, blue);
	fill_rects(rs, ns, LOOK_GREEN_LO);
}

void look_button(int x, int y, int w, int h) {
	/* (RUN!: the green inside an edge of light grey, two wide on the left, its corners cut, a dark shade under its right and foot) */
	static const SDL_Color green = { 16, 231, 41, 255 }, edge = { 206, 222, 239, 255 }, shade = { 41, 132, 148, 255 };
	span(x + 1, x + w - 2, y, edge);
	span(x + 1, x + w - 2, y + h - 1, edge);
	fill_rect(x, y + 1, 2, h - 2, edge);
	fill_rect(x + w - 1, y + 1, 1, h - 2, edge);
	fill_rect(x + 2, y + 1, w - 3, h - 2, green);
	fill_rect(x + 2, y + 1, 1, 1, edge);
	fill_rect(x + w, y + 2, 1, h - 1, shade);
	span(x + 2, x + w, y + h, shade);
}

SDL_Rect look_panel(int x, int y, int w, int h) {
	/* (SubChip's: flat, its corners rounded two pixels) */
	span(x + 2, x + w - 3, y, LOOK_GREEN_LO);
	span(x + 1, x + w - 2, y + 1, LOOK_GREEN_LO);
	fill_rect(x, y + 2, w, h - 4, LOOK_GREEN_LO);
	span(x + 1, x + w - 2, y + h - 2, LOOK_GREEN_LO);
	span(x + 2, x + w - 3, y + h - 1, LOOK_GREEN_LO);
	return (SDL_Rect){ x + 3, y + 2, w - 6, h - 4 };
}

SDL_Rect look_slot(int x, int y, int w, int h) {
	/* (STATUS's HP and MegaMan: two pixels of white round the field) */
	fill_rect(x, y, w, h, LOOK_PAGE);
	fill_rect(x + 2, y + 2, w - 4, h - 4, LOOK_SLOT);
	return (SDL_Rect){ x + 2, y + 2, w - 4, h - 4 };
}

void look_corners(int x, int y, int w, int h) {
	/* (the EQUIP corners: an L at each, three wide, its dark outline round the orange, lit along its top) */
	static const SDL_Color line = { 214, 107, 0, 255 }, orange = { 255, 173, 16, 255 }, lit = { 255, 206, 24, 255 };
	const int arm = 7;
	SDL_Rect rl[8], ro[6], rt[2];
	int nl = 0, no = 0, nt = 0;
	for (int k = 0; k < 4; ++k) {
		bool right = k & 1, low = k & 2;
		int cx = right ? x + w - arm : x, cy = low ? y + h - 3 : y, vx = right ? x + w - 3 : x, vy = low ? y + h - arm : y;
		rl[nl++] = (SDL_Rect){ cx, cy, arm, 3 };
		rl[nl++] = (SDL_Rect){ vx, vy, 3, arm };
		if (low) ro[no++] = (SDL_Rect){ cx + 1, cy + 1, arm - 2, 1 };
		else rt[nt++] = (SDL_Rect){ cx + 1, cy + 1, arm - 2, 1 };
		ro[no++] = (SDL_Rect){ vx + 1, vy + 1, 1, arm - 2 };
	}
	fill_rects(rl, nl, line);
	fill_rects(ro, no, orange);
	fill_rects(rt, nt, lit);
}

SDL_Rect look_info(int x, int y, int w, int h, const char *label) {
	span(x + 1, x + w - 2, y, LOOK_GREEN_LO);
	span(x + 1, x + w - 2, y + h - 1, LOOK_GREEN_LO);
	fill_rect(x, y + 1, 1, h - 2, LOOK_GREEN_LO);
	fill_rect(x + w - 1, y + 1, 1, h - 2, LOOK_GREEN_LO);
	fill_rect(x + 1, y + 1, w - 2, h - 2, LOOK_GREEN_HI);
	fill_rect(x + 1, y + 1, 1, 1, LOOK_GREEN_LO);
	int top = 1;
	if (label && *label) {
		look_caps(x + 4, y + 2, label, LOOK_PAGE, (SDL_Color){ 0, 0, 0, 0 });
		top = 2 + LOOK_CAPS_H + 1;
	}
	return (SDL_Rect){ x + 2, y + top, w - 4, h - top - 2 };
}

SDL_Rect look_navigator(int x, int y, int w, const char *label, int face) {
	/* (E-Mail's: the box's outline and light green, its label, the face's
	 * 40 x 48 from 3 in and 8 down, the page from the face to 2 short of
	 * the box's right, as tall as the face) */
	look_info(x, y, w, LOOK_NAV_H, label);
	return look_navigator_page(x, y + 8, w, face);
}

SDL_Rect look_navigator_page(int x, int y, int w, int face) {
	SDL_Rect page = { x + 43, y, w - 45, 48 };
	fill_rect(page.x, page.y, page.w, page.h, LOOK_PAGE);
	fill_rect(x + 3, y, 40, 48, LOOK_SLOT);
	Sprite *mug = sprite_get(SPR_MUGSHOT, face);
	/* (a mugshot's origin is its middle) */
	if (mug) sprite_draw_frame(mug, 0, 0, x + 3 + 20, y + 24, false, 0, 0);
	return page;
}

void look_tag(int x, int y, int w, int h, const char *s, SDL_Color fill) {
	fill_rect(x + 1, y, w - 2, h, fill);
	fill_rect(x, y + 1, w, h - 2, fill);
	look_caps(x + (w - look_caps_width(s)) / 2, y + (h - LOOK_CAPS_H) / 2, s, LOOK_PAGE, (SDL_Color){ 0, 0, 0, 0 });
}

void look_new(int x, int y, const char *s) { look_caps(x, y, s, LOOK_NEW, LOOK_NEW_SHADE); }

/* ---- the cursor ---- */

void look_cursor(int x, int y) {
	/* (KeyItem's, measured a frame at a time: 1, 0, 2 pixels right, six frames each) */
	static const int step[3] = { 1, 0, 2 };
	look_cursor_scaled(x + step[P.frame / 6 % 3], y, 1, 255);
}

void look_cursor_scaled(int x, int y, int k, uint8_t alpha) {
	/* (rows of 4 to 8 pixels, the point at the fifth: lit along its top
	 * and left, darker along its lower edges, a shade under them) */
	SDL_Color hi = { 255, 247, 115, alpha }, body = { 255, 173, 16, alpha }, lo = { 214, 107, 0, alpha }, under = { 16, 82, 82, alpha },
		gold = LOOK_GOLD;
	gold.a = alpha;
	SDL_Rect ru[5], rb[7], rhi[9], rlo[7], rg[4];
	int nu = 0, nb = 0, nhi = 0, nlo = 0, ng = 0;
	for (int r = 0; r < 9; ++r) {
		int len = 4 + (r <= 4 ? r : 8 - r);
		if (r >= 4) ru[nu++] = (SDL_Rect){ x + k, y + (r + 1) * k, len * k, k };
		if (r == 0) rhi[nhi++] = (SDL_Rect){ x, y, len * k, k };
		else if (r == 8) rlo[nlo++] = (SDL_Rect){ x, y + 8 * k, len * k, k };
		else rb[nb++] = (SDL_Rect){ x, y + r * k, len * k, k };
		if (r == 8) rlo[nlo++] = (SDL_Rect){ x, y + 8 * k, k, k };
		else rhi[nhi++] = (SDL_Rect){ x, y + r * k, k, k };
		if (r < 4) rg[ng++] = (SDL_Rect){ x + (len - 1) * k, y + r * k, k, k };
		else rlo[nlo++] = (SDL_Rect){ x + (len - 1) * k, y + r * k, k, k };
	}
	fill_rects(ru, nu, under);
	fill_rects(rb, nb, body);
	fill_rects(rhi, nhi, hi);
	fill_rects(rg, ng, gold);
	fill_rects(rlo, nlo, lo);
}

void look_fade_in(int x, int y, int w, int h, int t) {
	if (t < 0 || t >= LOOK_FADE_IN) return;
	/* (the GBA's brightness in its sixteen steps, from black) */
	int dark = 16 - (t + 1) * 16 / LOOK_FADE_IN;
	if (dark > 0) fill_rect(x, y, w, h, rgba(0, 0, 0, (uint8_t)(dark * 255 / 16)));
}

/* `rows` of a small picture from (x, y), mirrored when `flip`: each letter
 * a colour of `pal` ('a' its first, at most 5), '.' nothing */
static void picture(int x, int y, const char *const *rows, int n, const SDL_Color *pal, bool flip, bool vertical) {
	SDL_Rect by[5][96];
	int count[5] = { 0 };
	for (int r = 0; r < n; ++r) {
		for (int i = 0; rows[r][i]; ++i) {
			if (rows[r][i] == '.') continue;
			int ci = rows[r][i] - 'a', k = flip ? 7 - i : i;
			if ((unsigned)ci < 5u && count[ci] < 96)
				by[ci][count[ci]++] = (SDL_Rect){ x + (vertical ? r : k), y + (vertical ? k : r), 1, 1 };
		}
	}
	for (int ci = 0; ci < 5; ++ci) fill_rects(by[ci], count[ci], pal[ci]);
}

void look_choice(int x, int y) {
	/* (the Chip Trader's Yes and No: an outline, its light edge and a glint, the body, a dark shade under its right) */
	static const char *const rows[14] = { "aa", "aba", "aeba", "aecba", "abccba", "abcccba", "abccccba", "abccccadd", "abcccadd",
		"abccadd", "abcadd", "abadd", "aadd", ".dd" };
	static const SDL_Color pal[5] = { { 33, 165, 33, 255 }, { 115, 255, 74, 255 }, { 57, 255, 0, 255 }, { 49, 57, 82, 255 }, { 247, 255, 247, 255 } };
	picture(x, y, rows, 14, pal, false, false);
}

static void arrow(int x, int y, bool positive, bool vertical) {
	/* (the Library's: lit along its top and left, darker along its point's lower edges, a shade under them) */
	static const char *const rows[8] = { "aaaab", "accccb", "acccccb", "accccccd", "acccccde", "accccde", "cdddde", ".eeee" };
	static const SDL_Color pal[5] = { { 189, 231, 132, 255 }, { 140, 231, 57, 255 }, { 74, 198, 16, 255 }, { 8, 165, 0, 255 }, { 16, 74, 74, 255 } };
	picture(x, y, rows, 8, pal, !positive, vertical);
}

void look_arrow(int x, int y, bool right) { arrow(x, y, right, false); }
void look_vertical_arrow(int x, int y, bool down) { arrow(x, y, down, true); }

void look_tabs(int x, int y, int w, int count, int shown, const char *const *names) {
	int l = x + LOOK_TABS_IN, r = x + w - LOOK_TABS_IN, tw = (r - l - (count - 1) * LOOK_TAB_GAP) / count;
	for (int p = 0; p < count; ++p) {
		int tx = l + p * (tw + LOOK_TAB_GAP);
		if (p == shown) look_button(tx, y, tw - 1, LOOK_PILL_H - 1);
		else look_pill(tx, y, tw);
		look_title(tx + (tw - look_title_width(names[p])) / 2, y + 4, names[p], p == shown ? LOOK_PAGE : LOOK_TEXT);
	}
	look_caps(x + 1, y + 5, "L", LOOK_PAGE, LOOK_GREEN_LO);
	look_arrow(x + 7, y + 4, false);
	look_arrow(r + 3, y + 4, true);
	look_caps(x + w - 6, y + 5, "R", LOOK_PAGE, LOOK_GREEN_LO);
}

void look_pointer(int x, int y, int size, bool left, SDL_Color c) {
	SDL_Rect r[16];
	int n = size < 16 ? size : 16;
	for (int i = 0; i < n; ++i) r[i] = (SDL_Rect){ left ? x - i : x + i, y + 2 + i, 1, 2 * size - 2 * i };
	fill_rects(r, n, c);
}

/* ---- the capitals ---- */

int look_caps_width(const char *s) { return minifont_width_at(s, 6); }

/* `s` in minifont's letters, their outer columns two pixels wide */
static void caps_pass(int x, int y, const char *s, SDL_Color c) {
	static const int at[3] = { 0, 2, 3 }, wide[3] = { 2, 1, 2 };
	SDL_Rect px[256];
	int n = 0;
	for (int ch; (ch = text_next(&s)) != 0; x += 6) {
		if (n > 256 - PIXFONT_RECTS) { fill_rects(px, n, c); n = 0; }
		if (ch >= 128) {
			n += minifont_kana(ch, x, y, 1, px + n);
			x += pixfont_letter(ch)->w + 1 - 6;
			continue;
		}
		unsigned short g = minifont_glyph((char)ch);
		for (int row = 0; row < 5; ++row)
			for (int col = 0; col < 3; ++col)
				if (g >> ((4 - row) * 3 + (2 - col)) & 1) px[n++] = (SDL_Rect){ x + at[col], y + row, wide[col], 1 };
	}
	fill_rects(px, n, c);
}

void look_rule(int x, int y, int w, SDL_Color ink) {
	int k = P.density;
	if (!k || gfx_in_memory()) { fill_rect(x, y, w, 1, ink); return; }
	SDL_RenderSetScale(P.renderer, 1, 1);
	fill_rect(x * k, y * k + k / 2, w * k, 1, ink);
	SDL_RenderSetScale(P.renderer, (float)k, (float)k);
}

void look_caps(int x, int y, const char *s, SDL_Color c, SDL_Color shade) {
	if (P.density && pet_type_caps(x, y, s, c, shade)) return;
	if (shade.a) caps_pass(x + 1, y + 1, s, shade);
	caps_pass(x, y, s, c);
}

void look_note(int x, int y, const char *s, SDL_Color c) {
	minifont_draw(x + 1, y + 1, s, LOOK_GREEN_LO, 1);
	minifont_draw(x, y, s, c, 1);
}

/* a heavy letter: pixfont's, each pixel two wide (struck twice, a pixel
 * apart), as BN6's titles have their strokes */
/* (G's bar struck twice closed the gap after its stem, and it read as 6:
 * the heavy G keeps a column open there, issue #752) */
static const PixLetter heavy_g = { { 0x0E, 0x11, 0x01, 0x19, 0x11, 0x11, 0x1E }, 5 };

/* ... its advance */
static int heavy_letter(int ch, PixLetter *out) {
	const PixLetter *l = pixfont_letter(ch >= 'a' && ch <= 'z' ? ch - 'a' + 'A' : ch);
	*out = ch == 'G' || ch == 'g' ? heavy_g : *l;
	for (int r = 0; r < PIXFONT_H; ++r) out->row[r] = r < PIXFONT_CAP ? (uint16_t)(out->row[r] | out->row[r] << 1) : 0;
	return l == pixfont_letter(' ') ? 5 : l->w + 2;
}

int look_title_width(const char *s) {
	int w = 0;
	PixLetter l;
	for (int ch; (ch = text_next(&s)) != 0;) w += heavy_letter(ch, &l);
	return w ? w - 1 : 0;
}

void look_title(int x, int y, const char *s, SDL_Color c) {
	SDL_Rect px[256];
	int n = 0;
	PixLetter l;
	for (int ch; (ch = text_next(&s)) != 0;) {
		int step = heavy_letter(ch, &l);
		if (n > 256 - PIXFONT_RECTS) { fill_rects(px, n, c); n = 0; }
		n += pixfont_rects(&l, x, y, 1, px + n);
		x += step;
	}
	fill_rects(px, n, c);
}

/* ---- the lists' letters ---- */

/* each character's pixels as runs along its rows (the chat font's index 1
 * the letter, 3 its shade), built at the first draw */
typedef struct { uint8_t x, y, len, shade; } Run;
#define RUNS 6144
static Run runs[RUNS];
static uint16_t run_first[129];
static uint8_t run_w[128];
static bool runs_built;

static void build_runs(void) {
	runs_built = true;
	uint8_t vp[BN6_CHAT_GLYPH];
	chips_vp_mark(vp, true);
	int n = 0;
	for (int ch = 0; ch < 128; ++ch) {
		run_first[ch] = (uint16_t)n;
		int w = 8;
		const uint8_t *g = ch == CHIPS_VP_MARK ? vp : ch ? rom_chat_letter(ch, &w) : NULL;
		if (!g) continue;
		run_w[ch] = (uint8_t)w;
		for (int y = 0; y < 12; ++y)
			for (int x = 0; x < run_w[ch];) {
				int v = x & 1 ? g[y * 8 + x / 2] >> 4 : g[y * 8 + x / 2] & 15;
				int k = x + 1;
				if (v == 1 || v == 3) {
					while (k < run_w[ch] && ((k & 1 ? g[y * 8 + k / 2] >> 4 : g[y * 8 + k / 2] & 15) == v)) ++k;
					if (v == 1) pet_type_row(ch, y, x, k - x);
					if (n < RUNS) runs[n++] = (Run){ (uint8_t)x, (uint8_t)y, (uint8_t)(k - x), v == 3 };
				}
				x = k;
			}
	}
	run_first[128] = (uint16_t)n;
}

static bool have_font(void) { return R.data != NULL; }

int look_text_width(const char *s) {
	if (!have_font()) return minifont_width(s, 1);
	if (!runs_built) build_runs();
	int w = 0;
	for (int ch; (ch = text_next(&s)) != 0;) w += ch < 128 ? run_w[ch] : WIDE_LETTER_W;
	return w;
}

/* strokes gathered in the letters' colour and their shade's, drawn once full */
typedef struct { SDL_Rect r[2][384]; int n[2]; SDL_Color c, shade; } Strokes;

static void strokes_draw(Strokes *t) {
	if (t->shade.a) fill_rects(t->r[1], t->n[1], t->shade);
	fill_rects(t->r[0], t->n[0], t->c);
	t->n[0] = t->n[1] = 0;
}

static void stroke(Strokes *t, int shade, SDL_Rect r) {
	if (t->n[shade] == 384) strokes_draw(t);
	t->r[shade][t->n[shade]++] = r;
}

static void wide_strokes(Strokes *t, const WideLetter *l, int x, int y) {
	for (int row = 0; row < WIDE_LETTER_H; ++row)
		for (int k = 0; k < 2; ++k)
			for (unsigned bits = k ? l->shade[row] : l->ink[row], at = 0; bits; ) {
				unsigned len = 0;
				while (!(bits & 1)) { bits >>= 1; ++at; }
				while (bits & 1) { bits >>= 1; ++len; }
				stroke(t, k, (SDL_Rect){ x + (int)at, y + row - WIDE_LETTER_UP, (int)len, 1 });
				at += len;
			}
}

/* `s` in the chat font from (x, y), each letter its own width on, or `cell` where it is given */
static void chat_text(int x, int y, const char *s, SDL_Color c, SDL_Color shade, int cell, bool thin) {
	if (!have_font()) { minifont_draw(x, y + 4, s, c, 1); return; }
	if (!runs_built) build_runs();
	if (P.density && pet_type_text(x, y, s, c, shade, (PetSpacing){ .widths = run_w, .cell = cell, .thin = thin })) return;
	Strokes t;
	t.n[0] = t.n[1] = 0;
	t.c = c;
	t.shade = shade;
	for (int ch; (ch = text_next(&s)) != 0;) {
		const WideLetter *l = ch < 128 ? NULL : wide_letter(ch, thin);
		if (l) wide_strokes(&t, l, x, y);
		for (int k = l ? 0 : run_first[ch]; !l && k < run_first[ch + 1]; ++k)
			stroke(&t, runs[k].shade, (SDL_Rect){ x + runs[k].x, y + runs[k].y, runs[k].len, 1 });
		x += cell ? cell : l ? WIDE_LETTER_W : run_w[ch];
	}
	strokes_draw(&t);
}

void look_text(int x, int y, const char *s, SDL_Color c, SDL_Color shade, int align) {
	if (align == TEXT_CENTER) x -= look_text_width(s) / 2;
	else if (align == TEXT_RIGHT) x -= look_text_width(s);
	chat_text(x, y, s, c, shade, 0, text_running(s));
}

void look_text_cells(int x, int y, const char *s, SDL_Color c, SDL_Color shade, int cell) { chat_text(x, y, s, c, shade, cell, text_running(s)); }

static void line_draw(int y, const char *s, const LookLines *at, bool thin) {
	if (P.density && have_font() &&
		pet_type_text(at->x, y, s, at->c, at->shade, (PetSpacing){ .widths = run_w, .spare = at->w - look_text_width(s), .thin = thin })) return;
	chat_text(at->x, y, s, at->c, at->shade, 0, thin);
}

/* the bytes of `s` (`n` of them, a word's) that fit `w`: whole, or where Japanese runs on without a space, its letters to the edge */
static size_t word_fit(const char *s, size_t n, int w) {
	const char *p = s, *end = s + n;
	int x = 0;
	while (p < end) {
		const char *from = p;
		int ch = text_next(&p);
		x += ch < 128 ? run_w[ch] : WIDE_LETTER_W;
		if (x > w && ch >= 128 && from > s) return (size_t)(from - s);
	}
	return n;
}

/* the lines of `s` no wider than `at`'s width, up to its line `most`,
 * those from its line `skip` drawn where `draw`: how many */
static int wrap(const char *s, const LookLines *at, bool draw) {
	const int line = LOOK_LINE, w = at->w, skip = at->skip, most = at->most;
	const bool wide = have_font() && text_wide(s), thin = wide && text_running(s);
	char cur[96] = "";
	int n = 0, y = at->y - skip * line;
	draw = draw && skip < most;
	for (const char *p = s; n < most;) {
		while (*p == ' ') ++p;
		size_t k = strcspn(p, " |");
		if (wide) k = word_fit(p, k, w);
		char next[192];
		snprintf(next, sizeof next, "%s%s%.*s", cur, *cur && k ? " " : "", (int)(k < 95 ? k : 95), p);
		if (*cur && k && look_text_width(next) > w) {
			if (draw && n >= skip) line_draw(y + n * line, cur, at, thin);
			++n;
			snprintf(cur, sizeof cur, "%.*s", (int)(k < 95 ? k : 95), p);
		} else snprintf(cur, sizeof cur, "%.95s", next);
		p += k;
		if (*p == '|' || !*p) {
			if ((*cur || *p == '|') && n < most) {
				if (draw && n >= skip) line_draw(y + n * line, cur, at, thin);
				++n;
			}
			*cur = 0;
			if (!*p) break;
			++p;
		}
	}
	return n;
}

int look_wrapped(const char *s, int x, int y, int w, int most, SDL_Color c, SDL_Color shade) {
	LookLines at = { x, y, w, 0, most < 6 ? most : 6, c, shade };
	return y + wrap(s, &at, true) * LOOK_LINE;
}

int look_wrapped_lines(const char *s, int w) {
	LookLines at = { 0, 0, w, 0, 64, LOOK_PAGE, LOOK_PAGE };
	return wrap(s, &at, false);
}

void look_wrapped_from(const char *s, const LookLines *at) {
	LookLines from = *at;
	from.most = at->skip + at->most;
	wrap(s, &from, true);
}
