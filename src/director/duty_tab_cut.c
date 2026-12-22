/* The way home over Tab's shop, the part of it that moves: who lives in
 * the dark, the wind, the snow and what glitters on the way. The lost Navi
 * is duty_tab_act.c's. */
#include "duty_tab.h"

#include <stdlib.h>

#include "cafe_game.h"
#include "gfx.h"
#include "pet_look.h"

enum { OBJ_METTAUR = 0x12, OBJ_WHIRL = 0x4B };

static void thing(int number, int anim, int frame, int x, int y) {
	Sprite *s = sprite_get(SPR_OBJECT, number);
	int n = sprite_frame_count(s, anim);
	if (n) sprite_draw_frame(s, anim, frame % n, x, y, false, 0, FX_NO_SHADOW);
}

static bool on_it(int place) {
	const TabLeg *l = tab_now();
	return l && l->place == place && (l->what == LEG_USE || l->what == LEG_FREE);
}

/* ---- what lives there ---- */

/* Eyes in the dark. A light shows whose they are. */
static void eyes(int x, int y, int place) {
	static const int in[] = { 9, 23, 34 }, up[] = { 1, 4, 0 };
	SDL_Point lamp;
	int far = tab_light(&lamp);
	const TabLeg *l = tab_now();
	for (int i = 0; i < 3; ++i) {
		int u = tab_place_x(place) + in[i], v = tab_ground(u) - up[i], beat = tab.tick + 53 * i;
		if (far && abs(lamp.x - u) < far) {
			int hop = on_it(place) && l->thing == THING_RADIO ? abs(tab.tick / 4 % 6 - 3) : 0;
			cafe_blob(x + u, y + v);
			thing(OBJ_METTAUR, 0, tab.tick / 10 + i, x + u, y + v - hop);
			continue;
		}
		if (beat % 150 < 6 || beat % 150 / 4 == 4) continue;
		int look = beat / 90 % 3 - 1;
		SDL_Rect e[] = { { x + u - 4, y + v - 9, 3, 4 }, { x + u + 2, y + v - 9, 3, 4 } };
		fill_rects(e, 2, rgba(255, 230, 90, 255));
		SDL_Rect p[] = { { x + u - 3 + look, y + v - 8, 1, 2 }, { x + u + 3 + look, y + v - 8, 1, 2 } };
		fill_rects(p, 2, rgba(66, 24, 8, 255));
	}
}

static void wind(int x, int y, int place) {
	int from = tab_place_x(place), t = tab.tick, low = tab_ground(from) - 6;
	SDL_Rect r[14];
	int n = 0;
	for (int i = 0; i < 7; ++i) {
		int in = PLACE_W + 10 - (t * (3 + i % 2) / 2 + 17 * i) % (PLACE_W + 22), v = 8 + (low - 8) * i / 7 + i % 3, w = 9 + i % 3 * 3;
		int a = in < 1 ? 1 : in, b = in + w > PLACE_W - 1 ? PLACE_W - 1 : in + w;
		if (b > a) r[n++] = (SDL_Rect){ x + from + a, y + v, b - a, 1 };
		if (b > a + 4) r[n++] = (SDL_Rect){ x + from + a + 2, y + v + 1, b - a - 4, 1 };
	}
	fill_rects(r, n, rgba(255, 255, 255, 190));
	int u = from + PLACE_W / 2 - 1 + abs(t / 9 % 4 - 2), was = gfx_obj_alpha;
	gfx_obj_alpha = 215;
	thing(OBJ_WHIRL, 0, t / 3, x + u, y + tab_ground(u));
	gfx_obj_alpha = was;
}

static void snow(int x, int y, int place) {
	int from = tab_place_x(place);
	SDL_Rect r[12];
	int n = 0;
	for (int i = 0; i < 12; ++i) {
		int v = (tab.tick * (2 + i % 3) / 5 + 23 * i) % 60, u = (11 * i + v / 5 + abs((v + 7 * i) / 3 % 8 - 4)) % (PLACE_W - 4) + 2;
		if (v < tab_ground(from) - 2) r[n++] = (SDL_Rect){ x + from + u, y + v, 1 + i % 2, 1 + i % 2 };
	}
	fill_rects(r, n, WHITE);
}

/* Far down there's still some light */
static void depth(int x, int y, int place) {
	int from = tab_place_x(place) + PLACE_W / 2, g = tab_ground(from);
	for (int i = 0; i < 5; ++i) {
		int k = (tab.tick / 2 + 19 * i) % 48, u = (13 * i) % 17 - 8;
		if (g + 14 - k < CUT_H && g + 14 - k > g - 22) fill_rect(x + from + u, y + g + 14 - k, 1, 3, rgba(156, 115, 255, k < 36 ? 200 : 90));
	}
}

/* ---- what glitters ---- */

/* A star that opens and closes, a small light in its middle */
void tab_glint(int x, int y, int t) {
	static const int far[] = { 1, 2, 4, 5, 4, 2, 1, 1 };
	int r = far[t / 5 % 8];
	fill_rect(x - 1, y - 1, 3, 3, rgba(255, 255, 255, 255));
	SDL_Rect arm[] = { { x - r, y, 2 * r + 1, 1 }, { x, y - r, 1, 2 * r + 1 } };
	fill_rects(arm, 2, rgba(255, 247, 173, 255));
	SDL_Rect tip[] = { { x - 2, y - 2, 1, 1 }, { x + 2, y - 2, 1, 1 }, { x - 2, y + 2, 1, 1 }, { x + 2, y + 2, 1, 1 } };
	fill_rects(tip, 4, rgba(255, 206, 24, 255));
}

static void glitter(int x, int y) {
	for (int i = 0; i <= PLACES; ++i) {
		if (!(tab.deal.glitter >> i & 1) || tab_seen(i)) continue;
		int u = tab_glitter_x(i), v = tab_ground(u);
		fill_rect(x + u - 3, y + v, 7, 1, rgba(255, 230, 90, 120));
		tab_glint(x + u, y + v - 4, tab.tick + 13 * i);
	}
}

/* The warp home: a plate with light rising from it */
static void pad(int x, int y) {
	static const int half[] = { 7, 11, 13, 13, 11, 7 };
	SDL_Rect rim[6], in[4];
	for (int i = 0; i < 6; ++i) rim[i] = (SDL_Rect){ x - half[i], y - 3 + i, 2 * half[i], 1 };
	for (int i = 0; i < 4; ++i) in[i] = (SDL_Rect){ x - half[i + 1] + 3, y - 2 + i, 2 * half[i + 1] - 6, 1 };
	fill_rects(rim, 6, LOOK_METAL_HI);
	fill_rect(x - 7, y + 3, 14, 1, LOOK_METAL_LO);
	fill_rects(in, 4, tab.tick / 12 % 2 ? LOOK_EDGE_HI : LOOK_EDGE_LO);
	for (int i = 0; i < 4; ++i) {
		int k = (tab.tick / 2 + 11 * i) % 44;
		fill_rect(x - 9 + 6 * i, y - 2 - k, 1, 5, rgba(255, 255, 255, 200 - 4 * k));
	}
}

/* The place they mean */
static void meant(int x, int y) {
	int i = tab.voice.place;
	if (i < 0 || i > PLACES || tab.part != PART_PACK) return;
	int beat = tab.tick / 8 % 2;
	if (i == PLACES) look_corners(x + tab_place_x(i) + 2 + beat, y + 3 + beat, 30 - 2 * beat, CUT_H - 6 - 2 * beat);
	else look_corners(x + tab_place_x(i) + 2 + beat, y + 3 + beat, PLACE_W - 4 - 2 * beat, CUT_H - 6 - 2 * beat);
}

void tab_cut_draw(int x, int y) {
	SDL_Rect cut = { x, y, 240, CUT_H };
	cafe_clip(&cut);
	SDL_Point lamp;
	int far = tab_light(&lamp);
	/* A round light: rows of the tunnel as it looks by day */
	for (int v = -far; far && v < far; v += 2) {
		int half = 0;
		while ((half + 1) * (half + 1) + v * v <= far * far) ++half;
		if (half) tab_paint_lit(x, y, (SDL_Rect){ lamp.x - half, lamp.y + v, 2 * half, 2 });
	}
	for (int i = 0; i < PLACES; ++i)
		switch (tab.deal.place[i]) {
		case PLACE_DARK: eyes(x, y, i); break;
		case PLACE_WIND: wind(x, y, i); break;
		case PLACE_COLD: snow(x, y, i); break;
		case PLACE_GAP: depth(x, y, i); break;
		default: break;
		}
	pad(x + EXIT_X, y + tab_ground(EXIT_X));
	glitter(x, y);
	tab_act_draw(x, y);
	meant(x, y);
	cafe_clip(NULL);
}
