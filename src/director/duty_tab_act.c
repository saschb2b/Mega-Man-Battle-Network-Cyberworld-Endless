/* The lost Navi on the way up, and what they do with each thing. */
#include "duty_tab.h"

#include <stdlib.h>

#include "cafe_game.h"
#include "duty.h"
#include "gfx.h"
#include "pet_look.h"
#include "text.h"

enum { RIGHT = 3, FRONT = 4, LEFT = 5, STRIDE = 8 };

static int face(void) { return patrol_passenger_face(tab.deal.navi); }

const TabLeg *tab_now(void) { return tab.part == PART_WALK && tab.now < tab.legs ? &tab.leg[tab.now] : NULL; }

int tab_lost_x(void) {
	const TabLeg *l = tab_now();
	if (l) return tab_step_x(l, tab.t);
	return tab.part == PART_TOP && tab.legs ? tab.leg[tab.legs - 1].to : SEAT_X;
}

bool tab_seen(int slot) {
	if (tab.part < PART_WALK) return false;
	for (int i = 0; i <= tab.now && i < tab.legs; ++i)
		if (tab.leg[i].what == LEG_SHINE && tab.leg[i].place == slot && (i < tab.now || tab.t >= 10)) return true;
	return false;
}

static int kind(const TabLeg *l) { return l->place < PLACES ? tab.deal.place[l->place] : PLACE_KINDS; }

int tab_light(SDL_Point *at) {
	const TabLeg *l = tab_now();
	if (!l || kind(l) != PLACE_DARK || (l->what != LEG_USE && l->what != LEG_FREE)) return 0;
	int x = tab_step_x(l, tab.t), far = tab.t < 6 ? 0 : 3 * (tab.t - 6), end = l->len - tab.t, most = 48;
	*at = (SDL_Point){ x + 10, tab_ground(x) - 14 };
	if (l->what == LEG_FREE && tab.deal.navi == LOST_CAMERA) return tab.t > 12 ? 60 : 0;
	if (l->what == LEG_FREE || l->thing != THING_LAMP) most = 20;   /* somebody to hold on to, and what's near isn't so bad */
	if (far > most) far = most;
	return end < 12 ? far * end / 12 : far;
}

/* ---- the body ---- */

static void body(int pose, int time, int x, int y) {
	Sprite *s = sprite_get(SPR_NPC, face());
	int n = sprite_frame_count(s, pose);
	if (n) sprite_draw_frame(s, pose, time % n, x, y, false, cafe_field_palette(face()), FX_NO_SHADOW);
}

/* Sat down on the floor, looking our way */
static void seated(int x, int y, int bob) {
	int f = face(), pose = f == FACE_NAVI ? 0x29 : f == 0x45 ? 0x19 : 0x2D;
	cafe_blob(x, y);
	body(pose, 0, x, y - 7 - bob);
}

static void bag(int x, int y, int pose) {
	int side = pose & 7;
	if (side == RIGHT) tab_art(ART_BACK, x - 11, y - 22, ART_PLAIN);
	else if (side == LEFT) tab_art(ART_BACK, x + 5, y - 22, ART_PLAIN);
}

static void stand(int pose, int x, int y, int lift) {
	bag(x, y - lift, pose);
	cafe_actor(face(), pose, tab.tick, x, y, lift);
}

/* ---- small signs ---- */

static void puff(int x, int y, int t, SDL_Color c) {
	if (t < 0 || t > 20) return;
	int r = 1 + t / 6;
	c.a = (Uint8)(210 - 9 * t);
	fill_rect(x - r, y - t / 2 - r + 1, 2 * r, 2 * r - 1, c);
	fill_rect(x - r + 1, y - t / 2 - r, 2 * r - 2, 2 * r + 1, c);
}

static void steam(int x, int y) {
	for (int i = 0; i < 3; ++i) puff(x + (i - 1) * 3, y, (tab.tick + 7 * i) % 21, rgba(255, 255, 255, 255));
}

static void note(int x, int y, int t) {
	int k = t % 32, u = x + k / 4 * (t / 32 % 2 ? 1 : -1) + 2, v = y - k / 2;
	SDL_Rect dark[] = { { u - 1, v - 7, 7, 4 }, { u - 1, v - 6, 3, 9 }, { u + 3, v - 6, 3, 8 }, { u - 3, v, 5, 4 }, { u + 1, v - 1, 5, 4 } };
	fill_rects(dark, 5, LOOK_EXIT);
	SDL_Rect light[] = { { u, v - 6, 5, 2 }, { u, v - 5, 1, 7 }, { u + 4, v - 5, 1, 6 }, { u - 2, v + 1, 3, 2 }, { u + 2, v, 3, 2 } };
	fill_rects(light, 5, LOOK_PANEL_GOLD);
}

static void heart(int x, int y, int t) {
	int k = t % 40;
	if (k < 30) cafe_heart(x + (k / 6 % 2), y - k / 3);
}

/* Warm light that doesn't hide what's in it */
static void glow(int x, int y, int r) {
	for (int k = 3; k; --k) {
		int w = r * k / 3;
		fill_rect(x - w, y - w * 2 / 3, 2 * w, w * 4 / 3, rgba(255, 206, 90, 34));
		fill_rect(x - w * 2 / 3, y - w, w * 4 / 3, 2 * w, rgba(255, 206, 90, 34));
	}
}

/* ---- each thing in use ---- */

typedef struct { const TabLeg *l; int t, k, way, x, y, pose; } Act;

/* What's eaten gets shorter bite by bite, at the end that's in their mouth */
static void eaten(int art, int x, int y, int bites) {
	int w = tab_art_w(art), gone = bites * w / 3;
	if (gone >= w) return;
	SDL_Rect cut = { x, y - 40, w - gone, 40 };
	cafe_clip(&cut);
	tab_art(art, x - gone, y - tab_art_h(art), ART_PLAIN);
	cafe_clip(NULL);
}

static void line(int x0, int y0, int x1, int y1, SDL_Color c) {
	int n = abs(x1 - x0) > abs(y1 - y0) ? abs(x1 - x0) : abs(y1 - y0);
	for (int i = 0; i <= n; i += 2) fill_rect(x0 + (n ? (x1 - x0) * i / n : 0), y0 + (n ? (y1 - y0) * i / n : 0), 2, 2, c);
}

static void rope(const Act *a, int ox, int oy) {
	int up = kind(a->l) == PLACE_STAIRS, far = a->l->to + 3, fy = tab_ground(far) - (up ? 2 : 0), n = a->t < 8 ? 0 : a->t < 24 ? a->t - 8 : 16;
	int hx = a->x + 8, hy = a->y - 14;
	if (a->k > 0 && !up) { hx = a->l->from + 4; hy = tab_ground(hx) - 1; }
	int ex = hx + (far - hx) * n / 16, ey = hy + (fy - hy) * n / 16 - (n < 16 ? n * (16 - n) / 3 : 0);
	if (n) {
		line(ox + hx, oy + hy + 1, ox + ex, oy + ey + 1, rgba(99, 57, 33, 255));
		line(ox + hx, oy + hy, ox + ex, oy + ey, rgba(255, 206, 123, 255));
		fill_rect(ox + ex - 2, oy + ey - 2, 5, 5, LOOK_EXIT);
		fill_rect(ox + ex - 1, oy + ey - 1, 3, 3, LOOK_METAL_HI);
	}
	if (!n) tab_art_foot(THING_ROPE, ox + a->x + 14, oy + a->y - 6);
}

/* How high it carries them, and still all of it is in the picture */
static int flight(const Act *a) {
	int k = a->k < 0 ? 0 : a->k, high = a->y - 45 < 14 ? a->y - 45 : 14;
	return a->way ? 4 * high * k * (a->way - k) / (a->way * a->way) : 0;
}

static void umbrella(const Act *a, int x, int y) {
	if (kind(a->l) == PLACE_WIND) {
		stand(a->pose, x, y, 0);
		if (a->t >= 8) tab_art_side(ART_OPEN, x + 4 - tab.tick / 3 % 2, y - 15);
		return;
	}
	int lift = flight(a);
	stand(RIGHT, x, y, lift);
	if (a->t >= 8) tab_art_foot(ART_OPEN, x + 4, y - 28 - lift);
}

static void cosy(const Act *a, int x, int y) {
	stand(a->pose, x, y, 0);
	if (a->t < 16) tab_art(THING_BLANKET, x - 13, y - 48 + a->t * 3 / 2, ART_PLAIN);
	else tab_art(ART_CLOAK, x - 9, y - 23, ART_PLAIN);
}

static void chair(const Act *a, int x, int y) {
	if (a->k > 0) { stand(a->pose, x, y, 0); return; }
	int in = a->t < 12;
	cafe_blob(x + 2, y);
	tab_art_foot(ART_STOOL, x + 2, y + 1);
	if (in) stand(RIGHT, x - 8, y, 0);
	else body(FRONT, 0, x + 2, y - 5);
	if (a->t > 24) heart(x + 12, y - 30, a->t);
}

static void held(const Act *a, int x, int y) {
	int thing = a->l->thing;
	switch (thing) {
	case THING_BEAR:
		stand(a->pose, x, y, 0);
		tab_art_foot(ART_BEAR, x + 6, y - 5);
		heart(x + 14, y - 26, a->t);
		return;
	case THING_RADIO: {
		int hop = abs(tab.tick / 3 % 6 - 3);
		stand(a->pose, x, y, hop);
		tab_art_foot(ART_RADIO, x + 9, y - 8 - hop);
		note(x + 14, y - 22, a->t);
		return;
	}
	case THING_LAMP:
		if (kind(a->l) == PLACE_COLD) glow(x + 8, y - 14, 20 + tab.tick / 8 % 2);
		stand(a->pose, x, y, 0);
		tab_art_foot(THING_LAMP, x + 13, y - 2);
		return;
	default: stand(a->pose, x, y, 0);
	}
}

static void used(const Act *a, int ox, int oy) {
	int x = ox + a->x, y = oy + a->y, bites = (a->t + 2) / 14;
	switch (a->l->thing) {
	case THING_CAKE:
		stand(a->pose, x, y, a->k < 0 && a->t > 14 ? a->t / 5 % 2 : 0);
		if (a->k < 0) eaten(THING_CAKE, x + 5, y - 13, bites);
		else for (int i = 0; i < 3; ++i) puff(x - 8 - 5 * i, y - 1, (a->t + 7 * i) % 21, rgba(255, 247, 222, 255));
		return;
	case THING_TEA:
		stand(a->pose, x, y, 0);
		if (a->k < 0) tab_art_foot(THING_TEA, x + 12, y - 2 - (a->t % 14 > 6 ? 4 : 0));
		steam(x + (a->k < 0 ? 12 : 2), y - 32);
		return;
	case THING_UMBRELLA: umbrella(a, x, y); return;
	case THING_BLANKET: cosy(a, x, y); return;
	case THING_ROPE:
		rope(a, ox, oy);
		stand(a->pose, x, y, 0);
		return;
	case THING_STOOL: chair(a, x, y); return;
	default: held(a, x, y);
	}
}

/* ---- without it ---- */

/* The first thing that would have been good there */
static int wish(int place) {
	if (place == PLACES) return THING_TEA;
	for (int pass = 0; pass < 2; ++pass)
		for (int i = 0; i < tab.items; ++i)
			if ((pass || tab.item[i].lies == ON_SHELF) && tab_helps(&tab.deal, tab.item[i].thing, place)) return tab.item[i].thing;
	return THING_CAKE;
}

static void sits(const Act *a, int ox, int oy) {
	int x = ox + a->x, y = oy + a->y, end = a->l->wait, cold = kind(a->l) == PLACE_COLD ? tab.tick / 2 % 2 : 0;
	if (a->t < 10 || a->t > end - 8) { stand(a->t < 10 ? RIGHT : FRONT, x, y, 0); return; }
	seated(x + cold, y, a->t < 14 ? 2 : 0);
	int thing = wish(a->l->place), w = tab_art_w(thing) + 6, h = tab_art_h(thing) + 4;
	if (a->t < 20 || a->t > end - 14) return;
	int bx = x + 10, by = y - 34 - h / 2;
	if (bx + w > ox + 236) bx = x - 10 - w;
	if (by < oy + 3) by = oy + 3;
	int side = bx > x ? 1 : -1;
	fill_rect(x + 6 * side - 1, y - 29, 2, 2, WHITE);
	fill_rect(x + 9 * side - 1, y - 33, 3, 3, WHITE);
	SDL_Rect cloud[] = { { bx, by + 3, w, h - 6 }, { bx + 1, by + 1, w - 2, h - 2 }, { bx + 3, by, w - 6, h } };
	fill_rects(cloud, 3, WHITE);
	tab_art(thing, bx + 3, by + 2, ART_GHOST);
}

/* Down into the gap and up on its other side, the long way round */
static int climb(const TabLeg *l, int x) {
	if (l->what != LEG_GO && l->what != LEG_BACK) return 0;
	for (int i = 0; i < PLACES; ++i) {
		int in = x - tab_place_x(i) - 7, w = PLACE_W - 14;
		if (tab.deal.place[i] == PLACE_GAP && in > 0 && in < w) return 4 * 44 * in * (w - in) / (w * w);
	}
	return 0;
}

static void picks(const Act *a, int ox, int oy) {
	int x = ox + a->x, y = oy + a->y, t = a->t;
	int full = a->l->what == LEG_FULL;
	if (full) { stand(t < 12 ? RIGHT : t < 34 ? (t / 7 % 2 ? LEFT : RIGHT) : FRONT, x, y, 0); return; }
	if (a->l->what == LEG_SWAP) {
		stand(FRONT, x, y, 0);
		if (t >= 8 && t < 34) tab_art_foot(a->l->thing, x - (t - 8), y - 14 - (t - 8) * (22 - t) / 7);
		return;
	}
	stand(FRONT, x, y, t < 8 ? 0 : cafe_cheer(t - 8));
	if (t >= 10 && t < 28) tab_glint(x + 3 - (t - 10) / 2, y - 4 - (t - 10) * 26 / 18, 14 + t / 4);
}

/* ---- the other brother ---- */

enum { BEHIND = 12, LIP = 35, OVER = PLACE_W - 4 };

/* A few steps behind, but nobody waits in mid air: over a gap he catches
 * up, and on its far side he stands till there's room again. */
static int behind(int x) {
	int b = x - BEHIND;
	for (int i = 0; i < PLACES; ++i) {
		int in = x - tab_place_x(i) - 2, lip = tab_place_x(i) + LIP;
		if (tab.deal.place[i] != PLACE_GAP || in <= 0 || b >= lip) continue;
		b = in < OVER ? b + (BEHIND - (PLACE_W - 2 - LIP)) * in / OVER : lip;
	}
	return b;
}

static void brother(const Act *a, int ox, int oy) {
	if (tab.deal.navi != LOST_BROTHERS) return;
	int b = behind(a->x), x = ox + b, y = oy + tab_ground(b) + climb(a->l, b), thing = a->l->thing, lift = 0;
	if (a->l->what == LEG_STAY || (a->l->what == LEG_SIT && a->t >= 16 && a->t <= a->l->wait - 4)) { seated(x, y, 0); return; }
	if (a->l->what == LEG_USE && thing == THING_UMBRELLA && kind(a->l) == PLACE_GAP && flight(a) > 7) lift = flight(a) - 7;   /* (he's got him by the foot) */
	bool eats = a->l->what == LEG_USE && a->k < 0 && (thing == THING_CAKE || thing == THING_TEA);
	cafe_actor(face(), eats ? LEFT : a->pose, tab.tick + 9, x, y, lift);
	if (eats) tab_art_foot(thing == THING_CAKE ? THING_TEA : ART_SLICE, x - 11, y - 8);
}

/* ---- the frames ---- */

static void walking(int ox, int oy) {
	const TabLeg *l = tab_now();
	if (!l) return;
	Act a = { .l = l, .t = tab.t, .k = tab.t - l->wait, .way = l->len - l->wait };
	a.x = tab_step_x(l, tab.t);
	a.y = tab_ground(a.x) + climb(l, a.x);
	a.pose = a.k > 0 && a.way ? (l->to < l->from ? LEFT : RIGHT) + STRIDE : RIGHT;
	for (int i = 0; i < tab.now; ++i)   /* the chair stays where it stood */
		if (tab.leg[i].what == LEG_USE && tab.leg[i].thing == THING_STOOL) tab_art_foot(ART_STOOL, ox + tab.leg[i].from + 2, oy + tab_ground(tab.leg[i].from) + 1);
	brother(&a, ox, oy);
	switch (l->what) {
	case LEG_USE: used(&a, ox, oy); break;
	case LEG_SIT: sits(&a, ox, oy); break;
	case LEG_SHINE: case LEG_FULL: case LEG_SWAP: picks(&a, ox, oy); break;
	case LEG_SNACK: case LEG_HOARSE:
		stand(FRONT, ox + a.x, oy + a.y, tab.t / 5 % 2);
		tab_art_foot(l->thing, ox + a.x + 13, oy + a.y - 4);
		break;
	case LEG_STAY: seated(ox + a.x, oy + a.y, 0); break;
	default: stand(a.pose, ox + a.x, oy + a.y, 0);
	}
	if (l->what == LEG_FREE && tab.deal.navi == LOST_SINGER && kind(l) == PLACE_DARK) note(ox + a.x + 12, oy + a.y - 24, tab.t);
}

/* ... and where nobody is walking */
static void beside(int ox, int oy, int x, int pose, int hop) {
	if (tab.deal.navi == LOST_BROTHERS) cafe_actor(face(), pose, tab.tick + 9, ox + x - BEHIND, oy + tab_ground(x - BEHIND), hop);
}

/* A small pack on a big white cloth */
static void coming(int ox, int oy) {
	int t = tab.age, g = tab_ground(SEAT_X);
	if (t < CHUTE) return;
	int k = t < LANDED ? t - CHUTE : LANDED - CHUTE, fall = LANDED - CHUTE;
	int sway = 3 - abs((k + 9) / 6 % 12 - 6), x = ox + SEAT_X + 9 + sway * (fall - k) / fall, y = oy - 12 + (g + 11) * k / fall;
	if (t < LANDED) tab_art_foot(ART_CHUTE, x, y - 7);
	else if (t < OPENS) {   /* it comes down over the pack and is folded away */
		int left = 24 * (OPENS - t) / (OPENS - LANDED);
		fill_rect(x - left / 2, y - 4, left, 3, LOOK_PAGE);
	}
	/* It stays beside them till it's swung onto their back. */
	k = t - STOWED - 8;
	if (k < 0) tab_art_foot(ART_BACK, x, y);
	else if (k < 8) tab_art_foot(ART_BACK, x + (tab_art_w(ART_BACK) / 2 - 20) * k / 8, y + (tab_art_h(ART_BACK) - 21) * k / 8 - k * (8 - k) / 2);
}

static void sending(int ox, int oy) {
	int t = tab.age, x = ox + SEAT_X, y = oy + tab_ground(SEAT_X);
	beside(ox, oy, SEAT_X, t < OPENS ? RIGHT : FRONT, t < OPENS + 4 ? 0 : cafe_cheer(t - OPENS - 4));
	coming(ox, oy);
	if (t < OPENS) { seated(x, y, t > CHUTE && t < LANDED ? t / 8 % 2 : 0); return; }
	if (t < OPENS + 10) { stand(FRONT, x, y, cafe_cheer(t - OPENS)); return; }
	if (t >= STOWED + 16) { stand(RIGHT, x, y, 0); return; }
	/* What's under the lid, and then the first thing MegaMan put in */
	int art = t < LIFTED ? tab_note() ? ART_NOTE : ART_SLICE : tab.item[tab.order[0]].thing, up = t - (t < LIFTED ? OPENS + 10 : LIFTED);
	int hop = up < 13 ? cafe_cheer(up) : 0, k = t < STOWED ? 0 : t - STOWED;   /* (and back in) */
	cafe_actor(face(), k > 7 ? RIGHT : FRONT, tab.tick, x, y, hop);
	if (k < 8) tab_art_foot(art, x + 9 * k / 8, y - 24 - (up < 9 ? up : 9) - hop + 30 * k * k / 64);
}

/* Where GutsMan can stand beside them: on a floor, and in the picture */
static int landing(int at) {
	static const int by[] = { 34, -34, -76 };
	for (int k = 0; k < 3; ++k) {
		int x = at + by[k];
		bool solid = x > 12 && x < 226;
		for (int i = 0; i < PLACES; ++i)
			if (tab.deal.place[i] == PLACE_GAP && x > tab_place_x(i) - 6 && x < tab_place_x(i) + PLACE_W + 6) solid = false;
		if (solid) return x;
	}
	return at + by[1];
}

/* They stay. Some of them have a blanket. */
static void stays(int ox, int oy, int at) {
	int t = tab.age, side = landing(at);
	if (tab.deal.navi == LOST_BROTHERS) seated(ox + behind(at), oy + tab_ground(behind(at)), 0);
	seated(ox + at, oy + tab_ground(at), 0);
	if (tab_has(THING_BLANKET) && t >= 8) tab_art(ART_CLOAK, ox + at - 10, oy + tab_ground(at) - 18 + (t < 14 ? t - 14 : 0), ART_PLAIN);
	int looks = side > at ? LEFT : RIGHT, y = oy + tab_ground(side);
	if (t >= 110) cafe_actor(FACE_GUTS, looks, t, ox + side, y, cafe_cheer(t));
	else if (t >= 60) patrol_beam_draw(FACE_GUTS, looks, ox + side, y, 28 - (t - 60), true);
}

static void up_there(int ox, int oy) {
	int t = tab.age, at = tab_lost_x(), x = ox + at, y = oy + tab_ground(at);
	if (!tab.walk.home) { stays(ox, oy, at); return; }
	if (t < TOP_WAVE) {
		beside(ox, oy, at, FRONT, cafe_cheer(t + 7));
		cafe_actor(face(), FRONT, tab.tick, x, y, cafe_cheer(t));
		return;
	}
	if (tab.deal.navi == LOST_BROTHERS) patrol_beam_draw(face(), FRONT, x - BEHIND, y, t - TOP_WAVE, false);
	patrol_beam_draw(face(), FRONT, x, y, t - TOP_WAVE, false);
}

void tab_act_draw(int ox, int oy) {
	switch (tab.part) {
	case PART_PACK:
		beside(ox, oy, SEAT_X, RIGHT, 0);
		seated(ox + SEAT_X, oy + tab_ground(SEAT_X), tab.voice.age < 8 ? tab.voice.age / 4 % 2 : 0);
		break;
	case PART_SEND: sending(ox, oy); break;
	case PART_WALK: walking(ox, oy); break;
	default: up_there(ox, oy);
	}
}
