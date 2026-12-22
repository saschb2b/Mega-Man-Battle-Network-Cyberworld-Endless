/* Tab's shop: his two boards, the pack that's being filled, the screen
 * behind it that shows what's in it once it's gone, the hatch, and what the
 * one down there says. Changes nothing. */
#include "duty_tab.h"

#include <stdlib.h>
#include <string.h>

#include "cafe_game.h"
#include "chatbox.h"
#include "duty.h"
#include "gfx.h"
#include "pet_look.h"
#include "second_art.h"
#include "text.h"

#define CLOTH    rgba(222, 74, 49, 255)
#define CLOTH_HI rgba(255, 140, 90, 255)
#define CLOTH_LO rgba(148, 33, 49, 255)
#define INSIDE   rgba(66, 24, 41, 255)
#define INSIDE_HI rgba(107, 41, 57, 255)

enum { GRID_W = PACK_W * SQUARE, GRID_H = PACK_H * SQUARE, HATCH_X = GRID_X - 7, HATCH_W = GRID_W + 14 };

static SDL_Rect square(int x, int y, int i) { return (SDL_Rect){ x + GRID_X + SQUARE * (i % PACK_W), y + GRID_Y + SQUARE * (i / PACK_W), SQUARE, SQUARE }; }

/* ---- the pack ---- */

static void pack_body(int x, int y) {
	int l = x + GRID_X - 4, t = y + GRID_Y - 4, w = GRID_W + 8, h = GRID_H + 7;
	/* its lid folded back */
	fill_rect(l + 5, t - 7, w - 10, 9, LOOK_EXIT);
	fill_rect(l + 6, t - 6, w - 12, 8, CLOTH_LO);
	SDL_Rect pocket[] = { { l - 4, t + 17, 6, 24 }, { l + w - 2, t + 17, 6, 24 } };
	fill_rects(pocket, 2, LOOK_EXIT);
	SDL_Rect flap[] = { { l - 3, t + 18, 4, 22 }, { l + w - 1, t + 18, 4, 22 } };
	fill_rects(flap, 2, rgba(247, 173, 33, 255));
	fill_rect(l + 1, t - 1, w - 2, h + 2, LOOK_EXIT);
	fill_rect(l - 1, t + 1, w + 2, h - 2, LOOK_EXIT);
	fill_rect(l + 1, t, w - 2, h, CLOTH);
	fill_rect(l, t + 1, w, h - 2, CLOTH);
	fill_rect(l + 2, t, w - 4, 1, CLOTH_HI);
	fill_rect(l + 1, t + h - 1, w - 2, 1, CLOTH_LO);
	SDL_Rect hole[PACK_W * PACK_H], lit[2 * PACK_W * PACK_H], seam[2 * PACK_W * PACK_H];
	int n = 0, m = 0;
	for (int i = 0; i < PACK_W * PACK_H; ++i) {
		SDL_Rect s = square(x, y, i);
		if (tab.deal.room >> i & 1) hole[n++] = s;
		else {
			seam[m++] = (SDL_Rect){ s.x + 3, s.y + 6, 3, 1 };
			seam[m++] = (SDL_Rect){ s.x + 8, s.y + 6, 3, 1 };
		}
	}
	fill_rects(hole, n, INSIDE);
	for (int i = 0; i < n; ++i) {
		lit[2 * i] = (SDL_Rect){ hole[i].x, hole[i].y, SQUARE, 1 };
		lit[2 * i + 1] = (SDL_Rect){ hole[i].x, hole[i].y, 1, SQUARE };
	}
	fill_rects(lit, 2 * n, INSIDE_HI);
	fill_rects(seam, m, CLOTH_HI);
}

/* `k` of 16 of the lid over it */
static void lid(int x, int y, int k) {
	int l = x + GRID_X - 4, t = y + GRID_Y - 5, w = GRID_W + 8, h = (GRID_H + 9) * k / 16;
	if (h < 3) return;
	fill_rect(l, t, w, h, LOOK_EXIT);
	fill_rect(l + 1, t + 1, w - 2, h - 2, CLOTH);
	fill_rect(l + 1, t + 1, w - 2, 1, CLOTH_HI);
	if (h < 12) return;
	fill_rect(l + 2, t + h - 4, w - 4, 2, CLOTH_LO);
	SDL_Rect strap[] = { { l + 11, t + 1, 6, h - 2 }, { l + w - 17, t + 1, 6, h - 2 } };
	fill_rects(strap, 2, rgba(247, 173, 33, 255));
	SDL_Rect buckle[] = { { l + 10, t + h - 11, 8, 6 }, { l + w - 18, t + h - 11, 8, 6 } };
	fill_rects(buckle, 2, LOOK_METAL_HI);
}

static void packed(int x, int y) {
	for (int i = 0; i < tab.items; ++i)
		if (tab.item[i].lies == IN_BAG) tab_art(tab.item[i].thing, x + tab.item[i].x / 4, y + tab.item[i].y / 4, ART_PLAIN);
}

/* The guide goes by what went in first. */
static void order(int x, int y) {
	for (int i = 0; i < tab.packed && tab.deal.navi == LOST_GUIDE; ++i) {
		const TabItem *t = &tab.item[tab.order[i]];
		char n[2] = { (char)('1' + i % 9), 0 };
		fill_rect(x + t->x / 4, y + t->y / 4, 9, 9, LOOK_EXIT);
		fill_rect(x + t->x / 4 + 1, y + t->y / 4 + 1, 7, 7, LOOK_GOLD);
		look_caps(x + t->x / 4 + 2, y + t->y / 4 + 2, n, LOOK_EXIT, rgba(0, 0, 0, 0));
	}
}

/* What the way up may still put in there */
static void room_left(int x, int y) {
	TabBag b = tab_bag();
	uint16_t free = tab.deal.room & (uint16_t)~tab_taken(&b);
	for (int i = 0, n = 0; i < PACK_W * PACK_H; ++i) {
		if (!(free >> i & 1)) continue;
		SDL_Rect s = square(x, y, i);
		int t = tab.tick + 23 * n++;
		if (tab.zone == AT_HATCH || t % 160 < 40) tab_glint(s.x + 6, s.y + 6, t);
	}
}

/* ---- the hatch ---- */

/* `open` of 16 */
static void hatch(int x, int y, int open, bool lit) {
	int l = x + HATCH_X, t = y + HATCH_Y, half = HATCH_W / 2, shut = half * (16 - open) / 16;
	fill_rect(l - 2, t - 1, HATCH_W + 4, 13, LOOK_EXIT);
	fill_rect(l, t + 1, HATCH_W, 11, rgba(8, 16, 41, 255));
	for (int side = 0; side < 2 && shut > 0; ++side) {
		int from = side ? l + HATCH_W - shut : l;
		fill_rect(from, t + 1, shut, 10, lit ? rgba(255, 230, 90, 255) : rgba(222, 165, 41, 255));
		SDL_Rect stripe[60];
		int n = 0;
		for (int v = 0; v < 10; ++v)
			for (int u = side ? half - shut : 0; u < (side ? half : shut); ) {
				int at = (u + v + (side ? half : 0)) % 12, run = at < 6 ? 6 - at : 12 - at, end = side ? half : shut;
				if (run > end - u) run = end - u;
				if (at < 6 && n < 60) stripe[n++] = (SDL_Rect){ side ? from + u - (half - shut) : from + u, t + 1 + v, run, 1 };
				u += run;
			}
		fill_rects(stripe, n, LOOK_EXIT);
	}
	if (open) return;
	const char *s = "SEND DOWN";
	int w = look_caps_width(s);
	fill_rect(l + half - w / 2 - 4, t + 2, w + 7, 8, lit ? LOOK_GREEN : LOOK_NAVY);
	look_caps(l + half - w / 2, t + 4, s, WHITE, LOOK_EXIT);
}

/* ---- the pad's part of it ---- */

/* Its name on the board's edge, and where that ends */
static SDL_Point tag(int x, int y, const TabItem *t, bool shown) {
	const char *s = tab_name(t->thing);
	int w = look_caps_width(s), mid = x + t->home_x / 4 + SQUARE * tab_wide(t->thing) / 2, v = y + t->home_y / 4 + SQUARE * tab_tall(t->thing);
	if (shown) {
		fill_rect(mid - w / 2 - 3, v, w + 6, 7, LOOK_EXIT);
		look_caps(mid - w / 2, v + 1, s, WHITE, rgba(0, 0, 0, 0));
	}
	return (SDL_Point){ mid - w / 2 + w + 3, v + 3 };
}

static void pointed(int x, int y) {
	if (tab.part != PART_PACK || tab.held >= 0 || tab.zone == AT_HATCH) return;
	const TabItem *t = &tab.item[tab.at];
	int beat = tab.tick / 10 % 2, w = SQUARE * tab_wide(t->thing), h = SQUARE * tab_tall(t->thing);
	look_corners(x + t->x / 4 - 1 - beat, y + t->y / 4 - 1 - beat, w + 2 + 2 * beat, h + 2 + 2 * beat);
	if (t->lies == ON_SHELF) tag(x, y, t, true);
}

/* Where it would go: green, and orange over what would have to make room */
static void in_hand(int x, int y) {
	if (tab.held < 0) return;
	const TabItem *t = &tab.item[tab.held];
	TabBag b = tab_bag();
	uint16_t want = tab_mask(t->thing, t->at), taken = tab_taken(&b);
	int shake = tab.bump ? tab.bump / 2 % 2 * 2 - 1 : 0;
	for (int i = 0; i < PACK_W * PACK_H; ++i) {
		if (!(want >> i & 1)) continue;
		SDL_Rect s = square(x, y, i);
		bool over = taken >> i & 1;
		fill_rect(s.x, s.y, SQUARE, SQUARE, over ? rgba(255, 140, 24, 190) : rgba(74, 231, 115, 170));
		SDL_Rect rim[] = { { s.x, s.y, SQUARE, 1 }, { s.x, s.y, 1, SQUARE }, { s.x, s.y + SQUARE - 1, SQUARE, 1 }, { s.x + SQUARE - 1, s.y, 1, SQUARE } };
		fill_rects(rim, 4, over ? rgba(255, 206, 24, 255) : WHITE);
	}
	tab_art(t->thing, x + t->x / 4 + shake, y + t->y / 4, ART_PLAIN);
}

static void hints(int x, int y) {
	if (tab.part != PART_PACK) return;
	if (tab.held < 0 && tab.zone == AT_HATCH) { cafe_key(x + HATCH_X - 10, y + HATCH_Y + 6, tab.tick / 20 % 2); return; }
	if (tab.still < 45) return;
	const TabItem *t = &tab.item[tab.held >= 0 ? tab.held : tab.at];
	SDL_Point at = { x + t->x / 4 - 8, y + t->y / 4 + 6 };
	if (t->lies == ON_SHELF) {   /* (beside its name, and over nothing else) */
		at = tag(x, y, t, false);
		at.x += 7;
		if (at.y > y + 154) at.y = y + 154;
	}
	cafe_key(at.x, at.y, tab.tick / 20 % 2);
}

/* ---- while they walk ---- */

/* The screen on the wall shows what's in the pack */
static void screen(int x, int y) {
	const TabLeg *l = tab_now();
	for (int i = 0; i < PACK_W * PACK_H; ++i) {
		SDL_Rect s = square(x, y, i);
		if (!(tab.deal.room >> i & 1)) fill_rect(s.x + 1, s.y + 1, SQUARE - 1, SQUARE - 1, rgba(41, 99, 123, 255));
	}
	packed(x, y);
	if (l && (l->what == LEG_USE || l->what == LEG_SNACK || l->what == LEG_HOARSE) && l->put < tab.packed) {
		const TabItem *t = &tab.item[tab.order[l->put]];
		if (t->lies == IN_BAG && tab.t / 6 % 2) look_corners(x + t->x / 4, y + t->y / 4, SQUARE * tab_wide(t->thing), SQUARE * tab_tall(t->thing));
		if (tab.t >= 38 && t->thing == THING_CAKE) cafe_burst(x + t->x / 4 + SQUARE, y + t->y / 4 + 8, tab.t - 38, false);
	}
	for (int i = 0; i < tab.finds; ++i) {
		SDL_Rect s = square(x, y, tab.square[i]);
		tab_glint(s.x + 6, s.y + 6, tab.tick + 17 * i);
	}
}

/* How much of what's left on the lower board somebody at `x` hides */
static int hidden(int x) {
	int n = 0;
	for (int i = 0; i < tab.items; ++i) {
		const TabItem *t = &tab.item[i];
		int l = t->home_x / 4, r = l + SQUARE * tab_wide(t->thing);
		if (t->lies != ON_SHELF || t->home_y / 4 < SHOP_Y + 26) continue;
		if (r > x - 9 && l < x + 9) n += (r < x + 9 ? r : x + 9) - (l > x - 9 ? l : x - 9);
	}
	return n;
}

/* Room on the floor near `x`, and not where `other` stands */
static int room_near(int x, int other, int most) {
	int best = x, least = 1 << 20;
	for (int at = 12; at <= most; ++at) {
		if (abs(at - other) < 22) continue;
		int cost = 16 * hidden(at) + abs(at - x);
		if (cost < least) { least = cost; best = at; }
	}
	return best;
}

/* MegaMan and Tab's Navi come and watch from the shop floor. */
static void audience(int x, int y) {
	int t = tab.part == PART_SEND ? tab.age - 50 : 400;
	if (tab.part == PART_PACK || t < 0) return;
	int mega = room_near(72, -99, 128), navi = room_near(mega - 28, mega, 114);
	const TabLeg *l = tab_now();
	bool glad = l && (l->what == LEG_USE || l->what == LEG_SHINE || l->what == LEG_FREE) && tab.t < 26;
	bool home = tab.part == PART_TOP && tab.walk.home && tab.age > TOP_OPEN;
	for (int i = 1; i >= 0; --i) {
		int to = i ? navi : mega, at = -16 + t - 14 * i, hop = glad || home ? cafe_cheer((home ? tab.age : tab.t) + 5 * i) : 0;
		if (!i && tab.part == PART_WALK && tab.still < 14) hop = cafe_cheer(tab.still);
		bool there = at >= to;
		cafe_actor(i ? FACE_NAVI : FACE_MEGAMAN, there ? home ? 4 : 0 : 11, tab.tick, x + (there ? to : at), y + 151, hop);
	}
	if (tab.part == PART_WALK && tab.still < 26) cafe_caption(x + mega, y + 104, "GO!", true);
}

/* The hatch goes up again, and out come the finds. */
static void back_again(int x, int y) {
	int t = tab.age, open = !tab.walk.home || t < TOP_UP ? 0 : t - TOP_UP < 8 ? 2 * (t - TOP_UP) : 16;
	hatch(x, y, open, false);
	if (!tab.walk.home || t < TOP_UP + 8) { screen(x, y); return; }
	int up = t - TOP_UP - 8, rise = up < 16 ? 62 - 62 * up * (32 - up) / 256 : 0;
	pack_body(x, y + rise);
	if (rise < 40) packed(x, y + rise);
	lid(x, y + rise, t < TOP_OPEN ? 16 : t - TOP_OPEN < 8 ? 16 - 2 * (t - TOP_OPEN) : 0);
	for (int i = 0; i < 3; ++i) cafe_burst(x + GRID_X + 6 + 20 * i, y + GRID_Y + 6, t - TOP_OPEN - 4 - 7 * i, i % 2);
	for (int i = 0; i < tab.finds; ++i) {
		int k = t - TOP_OPEN - 6 - 9 * i;
		if (k < 0) continue;
		SDL_Rect s = square(x, y, tab.square[i]);
		int go = k < 24 ? k : 24, u = s.x + (x + 172 + 24 * i - 8 - s.x) * go / 24, v = s.y + (y + VOICE_Y + 2 - s.y) * go / 24 - go * (24 - go) / 20;
		if (i < tab.prize.n) second_chip_icon(tab.prize.chip[i], u, v + (k > 24 ? -cafe_cheer(k + 6 * i) / 2 : 0));
		if (k < 30 || (k + 20 * i) % 60 < 20) tab_glint(u + 14, v + 2, k);
	}
}

/* ---- the phone ---- */

static void voice(int x, int y) {
	const char *s = tab.voice.line;
	if (!s) return;
	int text = chatbox_text_width(s), w = text + 14 > 238 ? 238 : text + 14, who = tab_lost_x(), l = who - 14;
	if (l + w > 239) l = 239 - w;
	if (l < 1) l = 1;
	int pop = tab.voice.age < 3 ? 3 - tab.voice.age : 0, h = 17 - 2 * pop;
	chatbox_bubble(x + l, y + VOICE_Y + 3 + pop, w, h);
	int tail = who < l + 6 ? l + 6 : who > l + w - 8 ? l + w - 8 : who;
	for (int i = 0; i < 4; ++i) {
		fill_rect(x + tail - i - 1, y + VOICE_Y + 1 + i + pop, 2 * i + 3, 1, LOOK_EXIT);
		if (i) fill_rect(x + tail - i, y + VOICE_Y + 1 + i + pop, 2 * i + 1, 1, WHITE);
	}
	if (!pop) chatbox_text(x + l + (w - text) / 2, y + VOICE_Y + 5, s, tab.voice.age * 3 / 2);
}

void tab_draw(int x, int y) {
	if (!tab_paint(x, y)) fill_rect(x, y, 240, 160, LOOK_NAVY);
	tab_cut_draw(x, y);
	for (int i = 0; i < tab.items; ++i)
		if (tab.item[i].lies == ON_SHELF) tab_art(tab.item[i].thing, x + tab.item[i].x / 4, y + tab.item[i].y / 4, ART_PLAIN);
	int t = tab.age;
	switch (tab.part) {
	case PART_PACK:
		hatch(x, y, 0, tab.zone == AT_HATCH && tab.held < 0);
		pack_body(x, y);
		packed(x, y);
		order(x, y);
		room_left(x, y);
		pointed(x, y);
		in_hand(x, y);
		hints(x, y);
		break;
	case PART_SEND: {
		int open = t < LIDDED ? 0 : t < OPENED ? 16 * (t - LIDDED) / (OPENED - LIDDED) : t < DROPPED + 6 ? 16 : t < DROPPED + 14 ? 2 * (DROPPED + 14 - t) : 0;
		int drop = t < OPENED ? 0 : (t - OPENED) * (t - OPENED) / 5;
		screen(x, y);
		hatch(x, y, open, false);
		if (drop > 70) break;
		pack_body(x, y + drop);
		packed(x, y + drop);
		lid(x, y + drop, t < LIDDED ? 16 * t / LIDDED : 16);
		break;
	}
	case PART_WALK:
		hatch(x, y, 0, false);
		screen(x, y);
		break;
	default: back_again(x, y);
	}
	audience(x, y);
	voice(x, y);
}

void tab_draw_end(void) { tab_paint_end(); }
