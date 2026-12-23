/* Lan's part of it: Beat, the bird out of BN6's own NaviCust. He goes into
 * the box's last free square, takes it by its handle and finds whoever it
 * is for, and somebody gets up again. */
#include "duty_tab.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cafe_game.h"
#include "gfx.h"
#include "people.h"
#include "pet_look.h"
#include "run.h"
#include "second_art.h"
#include "text.h"

/* His sheet's poses: claws out, and flapping with a data panel in them */
enum { BEAT = 0x4B, LANDS = 1, FLAPS = 3 };
enum { FRONT = 4, STRIDE = 8, CASE_W = 32, CASE_H = 21, BESIDE = 29, SEATED = 7, FAR_X = 150, HIGH_Y = 84 };

/* ---- where the boxes go ---- */

static const TabPlace places[CALLS] = {
	{ 0x92, 0, 60, 405, BIOME_GREEN, 5, { { 100, 100 }, { 163, 65 }, { 195, 49 }, { 227, 33 }, { 275, 9 } }, { 72, 95 } },
	{ 0x96, 1, 0, 240, BIOME_GRAVEYARD, 4, { { 112, 100 }, { 144, 112 }, { 176, 128 }, { 250, 165 } }, { 82, 95 } },
	{ 0x95, 0, 200, 630, BIOME_UNDERNET, 3, { { 124, 142 }, { 181, 105 }, { 276, 58 } }, { 104, 117 } }
};
/* Another one for each call, and the first of them by the layer */
const TabPlace *tab_place(void) { return &places[((uint32_t)tab.call + duty_here()) % CALLS]; }

/* How many sit there: two of them call together. */
static int seats(void) { return tab.box.navi == LOST_BROTHERS ? 2 : 1; }
static SDL_Point point(int who, int i) { return who && !i ? tab_place()->twin : tab_place()->way[i]; }

/* The way out in steps of a frame, a panel in ten of them. A brother is
 * right behind. */
static int stretch(int who, int i) { return abs(point(who, i + 1).x - point(who, i).x) * 5 / 9 + 1; }

int tab_run_len(void) {
	int n = 0, last = seats() - 1;
	for (int i = 0; i + 1 < tab_place()->n; ++i) n += stretch(last, i);
	return n;
}

/* `t` frames along it, and which way they look */
static SDL_Point along(int who, int t, int *pose) {
	int i = 0;
	if (t < 0) t = 0;
	while (i + 2 < tab_place()->n && t >= stretch(who, i)) t -= stretch(who, i++);
	SDL_Point a = point(who, i), b = point(who, i + 1);
	int len = stretch(who, i);
	*pose = b.x > a.x ? b.y < a.y ? 1 : 3 : b.y < a.y ? 7 : 5;
	return (SDL_Point){ a.x + (b.x - a.x) * t / len, a.y + (b.y - a.y) * t / len };
}

/* ---- him ---- */

static void beat(int x, int y, int pose, bool panel) {
	Sprite *s = sprite_get(SPR_ATTACK, BEAT);
	int n = sprite_frame_count(s, pose);
	if (!n) return;
	SDL_Rect cut = { x - 40, y - 60, 80, 58 };   /* (his panel hangs from there on down) */
	if (pose == FLAPS && !panel) cafe_clip(&cut);
	sprite_draw_frame(s, pose, tab.tick / 2 % n, x, y, false, 0, FX_NO_SHADOW);
	if (pose == FLAPS && !panel) cafe_clip(NULL);
}

/* He comes together out of coarse squares, or goes that way. `k` of 12 */
static void beat_forms(int x, int y, int k) {
	int mosaic = gfx_obj_mosaic, alpha = gfx_obj_alpha;
	if (k < 12) {
		gfx_obj_mosaic = 1 + (12 - k) / 2;
		gfx_obj_alpha = 60 + 16 * k;
	}
	beat(x, y, FLAPS, false);
	gfx_obj_mosaic = mosaic;
	gfx_obj_alpha = alpha;
}

static int bob(void) { return abs(tab.tick / 5 % 8 - 4) / 2; }

/* 0 to `of` along a soft curve, for `t` of `len` frames */
static int ease(int t, int len, int of) {
	if (t <= 0) return 0;
	return t >= len ? of : t * t * (3 * len - 2 * t) / len * of / (len * len);
}

int tab_follow(void) {
	switch (tab.part) {
	case PART_LIFT: return ease(tab.age - LIFT_FOLLOW, LIFT_GONE - LIFT_FOLLOW, 160);
	case PART_THERE: return 160;
	case PART_BACK: return 160 - ease(tab.age, BACK_HOME, 160);
	default: return 0;
	}
}

/* ---- at the counter ---- */

static SDL_Point socket(void) {
	return (SDL_Point){ tab_box_x(&tab.box) + tab.box.socket % BOX_W * SQUARE + SQUARE / 2, tab_box_y(&tab.box) + tab.box.socket / BOX_W * SQUARE + SQUARE / 2 };
}
static int case_top(void) { return tab_box_y(&tab.box) - CASE_RIM; }

/* A program of the NaviCust's, his wing on it */
static void program(int x, int y) {
	fill_rect(x - 7, y - 7, 14, 14, LOOK_EXIT);
	fill_rect(x - 6, y - 6, 12, 12, rgba(66, 132, 239, 255));
	SDL_Rect hi[] = { { x - 6, y - 6, 12, 1 }, { x - 6, y - 6, 1, 12 } };
	fill_rects(hi, 2, rgba(173, 222, 255, 255));
	SDL_Rect wing[] = { { x - 4, y - 2, 3, 2 }, { x - 2, y, 3, 2 }, { x + 1, y - 2, 3, 2 }, { x - 1, y + 2, 2, 1 } };
	fill_rects(wing, 4, WHITE);
}

static void beam(int x, int y, int to, int w) {
	if (w <= 0) return;
	fill_rect(x - w, y, 2 * w, to - y, rgba(107, 222, 255, 90));
	fill_rect(x - w / 2, y, 2 * (w / 2), to - y, rgba(198, 247, 255, 150));
	fill_rect(x - 1, y, 2, to - y, WHITE);
}

static void jacked_in(int x, int y) {
	int t = tab.age;
	SDL_Point s = socket();
	if (t < JACK_FALLS) return;
	if (t < JACK_IN) {
		int k = t - JACK_FALLS;
		beam(x + s.x, y, y + s.y, k < 5 ? k : 5);
		program(x + s.x, y - 16 + (s.y + 16) * k / (JACK_IN - JACK_FALLS));
		return;
	}
	if (t < JACK_LID) program(x + s.x, y + s.y);
	if (t < JACK_IN + 8) {
		int k = t - JACK_IN, r = 6 + 5 * k;
		beam(x + s.x, y, y + s.y, 6 - k);
		fill_rect(x + s.x - r, y + s.y - 1, 2 * r, 2, rgba(255, 255, 255, 230 - 26 * k));
		fill_rect(x + s.x - 1, y + s.y - r, 2, 2 * r, rgba(255, 255, 255, 230 - 26 * k));
	}
	cafe_burst(x + s.x, y + s.y, t - JACK_IN, true);
	if (t < JACK_BIRD) return;
	/* out of it, up over the lid, and down on the handle */
	int k = t - JACK_BIRD, up = ease(k, JACK_LID - JACK_BIRD, 256), grip = ease(t - JACK_SHUT, JACK_GRIP - JACK_SHUT, 26);
	int hover = case_top() - 30, u = s.x + (120 - s.x) * up / 256, v = s.y + 8 + (hover - s.y - 8) * up / 256 + grip;
	beat_forms(x + u, y + v - (grip ? 0 : bob()), k);
}

/* It's heavy. Then it isn't. */
static void lifted(int x, int y) {
	int t = tab.age, w = tab.box.w * SQUARE + 2 * CASE_RIM, h = tab.box.h * SQUARE + 2 * CASE_RIM, left = tab_box_x(&tab.box) - CASE_RIM;
	int k = t - LIFT_PULLS, up = k > 0 ? 3 + k * k / 7 : t / 14 + (t > 8 && t / 3 % 2), foot = case_top() + h, shade = w - up / 2;
	if (shade > 8) fill_rect(x + 120 - shade / 2, y + foot, shade, 3, rgba(82, 41, 24, 110));
	for (int i = 0; i < 6; ++i) tab_puff(x + left + i * w / 5, y + foot, k - i % 3 * 2, rgba(255, 247, 222, 200));
	tab_case_shut(x + left, y + case_top() - up, w, h);
	beat(x + 120, y + case_top() - 4 - up, FLAPS, false);
	for (int i = 0; i < 3 && k < 0; ++i) {   /* he's a small bird */
		int d = (t + 9 * i) % 26;
		if (d < 14) fill_rect(x + 120 + (i - 1) * (6 + d), y + case_top() - 32 - d + d * d / 9, 2, 3, LOOK_EDGE_HI);
	}
}

/* With something in his claws for whoever packs so well */
static void returned(int x, int y) {
	int t = tab.age, slot = 189 + 17 * tab.sent - (t >= BACK_DROP ? 17 : 0), left = BACK_DROP - t;
	SDL_Point at = { slot + 10, 34 };
	if (t < BACK_DROP) {
		int u = x + at.x - left * left * 210 / (BACK_DROP * BACK_DROP), v = y + at.y - left * 60 / BACK_DROP - bob();
		beat(u, v, FLAPS, true);
		if (tab.prize.n > tab.sent) second_chip_icon(tab.prize.chip[tab.sent], u - 10, v - 2);
	} else if (t < BACK_GONE) {
		int k = t - BACK_DROP;
		if (k > 8) beam(x + at.x, y, y + at.y, (18 - k) / 3);
		beat_forms(x + at.x, y + at.y - k, k < 7 ? 12 : 12 - (k - 7));
	}
}

void tab_fly_draw(int x, int y) {
	if (tab.part == PART_JACK) jacked_in(x, y);
	else if (tab.part == PART_LIFT) lifted(x, y);
	else if (tab.part == PART_BACK) returned(x, y);
}

/* ---- Lan ---- */

void tab_lan_draw(int x, int y) {
	int t = tab.age, h = t < 6 ? 8 * t : t > JACK_CLEAR ? 8 * (JACK_CLEAR + 6 - t) : 48, top = y + 30 - h / 2;
	if (tab.part != PART_JACK || h <= 0) return;
	fill_rect(x, top - 2, 240, h + 4, LOOK_EXIT);
	fill_rect(x, top - 1, 240, h + 2, LOOK_EDGE_LO);
	fill_rect(x, top + 1, 240, h - 2, LOOK_NAVY);
	SDL_Rect line[3 * 15];
	int n = 0;
	for (int i = 0; i < 15 && h == 48; ++i)
		for (int k = 0; k < 3; ++k) {
			int u = (i * 17 + tab.tick * 3) % 255 - 10 - 7 * k;
			line[n++] = (SDL_Rect){ x + u, top + 2 + 15 * k, 8, 14 };
		}
	SDL_Rect cut = { x, top + 1, 240, h - 2 };
	cafe_clip(&cut);
	fill_rects(line, n, LOOK_NAVY_LO);
	Sprite *s = sprite_get(SPR_MUGSHOT, FACE_LAN);
	int talks = t > JACK_TYPES && t < JACK_CLEAR && sprite_frame_count(s, 1);
	int in = t < 10 ? (10 - t) * 5 : 0;
	fill_rect(x + 4 - in, top + 1, 42, h - 2, LOOK_EDGE_HI);
	fill_rect(x + 5 - in, top + 1, 40, h - 2, LOOK_NAVY_LO);
	if (s) sprite_draw_frame(s, talks ? 1 : 0, talks ? tab.tick / 6 % sprite_frame_count(s, 1) : 0, x + 25 - in, y + 30, false, 0, 0);
	if (tab.voice.who == SAYS_LAN && tab.voice.line) {
		char typed[64];
		snprintf(typed, sizeof typed, "%s", tab.voice.line);
		int shown = t >= JACK_SHOUTS ? 63 : (t - JACK_TYPES) * 3 / 4, loud = t >= JACK_SHOUTS && t < JACK_SHOUTS + 8 ? t % 2 : 0;
		if (shown >= 0 && shown < 63) typed[shown] = 0;
		look_text(x + 60 + loud, top + 18, typed, WHITE, LOOK_EXIT, TEXT_LEFT);
	}
	cafe_clip(NULL);
}

/* ---- down there ---- */

static int face(int who) { return who ? FACE_NAVI_BROWN : patrol_passenger_face(tab.box.navi); }

/* Sat down on the floor, looking our way */
static void seated(int f, int x, int y) {
	int pose = f == FACE_HEEL ? 0x2D : f == FACE_TECH || f == FACE_TECH_GOLD ? 0x19 : 0x29;
	Sprite *s = sprite_get(SPR_NPC, f);
	cafe_blob(x, y);
	if (sprite_frame_count(s, pose)) sprite_draw_frame(s, pose, 0, x, y - SEATED, false, people_field_palette(f), FX_NO_SHADOW);
}

/* The box small, and how it stands open */
static void opened(int x, int y, int t) {
	int l = x - CASE_W / 2, top = y - CASE_H, k = t < 8 ? t : 8;
	for (int i = 0; i < 5; ++i) {   /* light out of it */
		int far = 5 * k, u = (i - 2) * (3 + far / 8);
		for (int v = 0; v < far; v += 4) fill_rect(x + u * (8 + v / 3) / 10 - 1, top - v - 4, 3, 4, rgba(255, 230, 90, 190 - 4 * v));
	}
	fill_rect(l + 1, top - 9, CASE_W - 2, 11, LOOK_EXIT);
	fill_rect(l + 2, top - 8, CASE_W - 4, 8, rgba(115, 24, 57, 255));
	fill_rect(l + 4, top - 6, CASE_W - 8, 5, rgba(49, 33, 66, 255));
	tab_case_shut(l, top + 1, CASE_W, CASE_H - 1);
	fill_rect(l + 2, top - 1, CASE_W - 4, 4, LOOK_PANEL_GOLD);
}

/* Everything that was packed jumps up once to be seen. */
static void fountain(int x, int y, int t) {
	enum { HIGH = 46 };
	for (int i = 0; i < tab.box.n; ++i) {
		int k = t - SHOW_NEXT * i;
		if (k < 0 || k >= SHOWN) continue;
		int high = 4 * k * (SHOWN - k), side = (i % 2 ? 1 : -1) * (6 + i * 7 % 18);
		SDL_Rect cut = { x - 60, y - 160, 120, 160 - CASE_H + 4 };   /* (out of it, and back in) */
		cafe_clip(&cut);
		tab_paint_thing(i, x + side * high / (SHOWN * SHOWN), y - CASE_H + 14 - HIGH * high / (SHOWN * SHOWN));
		cafe_clip(NULL);
	}
}

static void satchel(int x, int y) {
	static const char *const row[] = { ".#####.", "#rrrrr#", "#rrwrr#", "#rwwwr#", "#rrwrr#", "#rrrrr#", "#ppppp#", ".#####." };
	for (int v = 0; v < 8; ++v)
		for (int u = 0; u < 7; ++u)
			if (row[v][u] != '.') fill_rect(x + u, y + v, 1, 1, row[v][u] == '#' ? LOOK_EXIT : row[v][u] == 'w' ? WHITE : row[v][u] == 'r' ? rgba(189, 41, 66, 255) : rgba(115, 24, 57, 255));
}

/* One of them, 0 whoever has the box on their back */
static void lost(int who, int x, int y, int t) {
	SDL_Point at = point(who, 0);
	int off = tab_shown() + STOW, up = t - THERE_OPEN - 6 * who, pose;
	if (up < 0) { seated(face(who), x + at.x, y + at.y); return; }
	if (t < off) {
		cafe_actor(face(who), FRONT, tab.tick + 9 * who, x + at.x, y + at.y, t < tab_shown() + 8 ? cafe_cheer(up) : 0);
		return;
	}
	at = along(who, t - off, &pose);
	bool away = pose == 1 || pose == 7;
	if (!who && !away) satchel(x + at.x + (pose == 3 ? -9 : 3), y + at.y - 22);
	cafe_actor(face(who), pose + STRIDE, tab.tick + 5 * who, x + at.x, y + at.y, 0);
	if (!who && away) satchel(x + at.x + (pose == 1 ? -6 : 0), y + at.y - 21);
}

/* The box beside them, until it's on their back */
static void parcel(int x, int y, int t) {
	SDL_Point at = tab_place()->way[0];
	int u = x + at.x + BESIDE, v = y + at.y + 3, shown = tab_shown();
	if (t < THERE_DOWN) return;
	if (t < shown + 6) cafe_blob(u, v);
	for (int i = 0; i < 4; ++i) tab_puff(u - 18 + 12 * i, v, t - THERE_DOWN - i % 2 * 2, rgba(255, 255, 255, 190));
	if (t >= THERE_OPEN && t < shown) {
		opened(u, v, t - THERE_OPEN);
		fountain(u, v, t - THERE_SHOW);
	} else if (t < shown + 6) tab_case_shut(u - CASE_W / 2, v - CASE_H, CASE_W, CASE_H);
	else if (t < shown + 18) {   /* over their shoulder */
		int k = t - shown - 6, small = CASE_W - 2 * k;
		tab_case_shut(u - BESIDE * k / 12 - small / 2, v - CASE_H - 14 * k / 12 - k * (12 - k) / 3, small, CASE_H - k);
	}
}

/* Down in a long curve, up on his own, and then he shows them the way. */
static void bird(int x, int y, int t) {
	enum { UP = 24 };
	SDL_Point at = tab_place()->way[0];
	int u = at.x + BESIDE, v = at.y + 3 - CASE_H - 4, off = tab_shown() + STOW, pose;
	if (t < THERE_DOWN) {
		int left = THERE_DOWN - t, bx = u - left * left * FAR_X / (THERE_DOWN * THERE_DOWN), by = v - left * HIGH_Y / THERE_DOWN + 5 * abs(t / 3 % 8 - 4) * left / THERE_DOWN / 2;
		if (left < 40) cafe_blob(x + bx, y + at.y + 3);
		tab_case_shut(x + bx - CASE_W / 2, y + by + 4, CASE_W, CASE_H);
		beat(x + bx, y + by, FLAPS, false);
		return;
	}
	/* (beside it, out of the way of what jumps out) */
	int rise = ease(t - THERE_DOWN, 20, UP);
	if (t < off) { beat(x + u + rise * 5 / 4, y + v - rise - bob(), FLAPS, false); return; }
	at = along(0, t - off + 18, &pose);
	int k = t - off < 16 ? t - off : 16, from_x = u + UP * 5 / 4, from_y = v - UP;
	beat(x + from_x + (at.x - from_x) * k / 16, y + from_y + (at.y - 34 - from_y) * k / 16 - bob(), FLAPS, false);
}

void tab_there_draw(int x, int y) {
	int t = tab.part == PART_THERE ? tab.age : tab.part == PART_BACK ? tab_shown() + STOW + tab_run_len() + tab.age : 0;
	if (!tab_paint_place(x, y)) fill_rect(x, y, 240, 160, LOOK_NAVY);
	if (seats() > 1) lost(1, x, y, t);
	parcel(x, y, t);
	lost(0, x, y, t);
	bird(x, y, t);
}
