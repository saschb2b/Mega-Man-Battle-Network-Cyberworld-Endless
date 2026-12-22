/* Roll's shortcut over Sky Area. Three ways across. The first step
 * can be a bluff. Watch the little hearts to see where she's going. */
#include "cafe_game.h"

#include <stdlib.h>
#include "area_src.h"
#include "bn6_expression.h"
#include "gfx.h"
#include "pet_look.h"

enum { TOP = 45, MID = 89, LOW = 133 };
/* A tag holds both of them up for this long. */
enum { GREET = 15 };
enum { BLUE, PINK, SILVER };

static int gate(int lane) { return lane == 2 ? 120 : lane ? 208 : 32; }

/* Frames into the run. After the last one both stay where it ended. */
static int running(const CafeGame *g) { return g->finish ? CHASE + g->age : g->age; }

/* The original tile rims meet on their diagonal. The lower lip
 * comes from the isolated step in the same area. */
static void tile_at(uint32_t *p, const AreaSrc *a, int x, int y, int kind) {
	static const int sx[] = { 912, 752, 912 }, sy[] = { 416, 496, 64 };
	for (int v = -16; v < 24; ++v)
		for (int u = -32; u < 32; ++u) {
			int d = (u < 0 ? -1 - u : u) / 2;
			if (v < d - 16 || v > 22 - d || (unsigned)(y + v) >= 160) continue;
			int k = v >= 16 - d ? SILVER : kind;
			int at = (sy[k] + v) * 8 * a->tw + sx[k] + u;
			uint32_t c = area_src_px(a, at);
			if (c) p[(y + v) * 240 + x + u] = c;
		}
}

bool tag_course(uint32_t *p) {
	AreaSrc a = { 0 };
	if (!area_src_load(0x94, 2, &a)) return false;
	tile_at(p, &a, 120, TOP, BLUE);
	for (int s = -1; s <= 1; s += 2) {
		tile_at(p, &a, 120 + 30 * s, TOP + 15, BLUE);
		tile_at(p, &a, 120 + 60 * s, TOP + 30, BLUE);
		tile_at(p, &a, 120 + 88 * s, MID, SILVER);
		tile_at(p, &a, 120 + 60 * s, MID + 14, PINK);
		tile_at(p, &a, 120 + 30 * s, MID + 29, PINK);
	}
	tile_at(p, &a, 120, MID, SILVER);
	tile_at(p, &a, 120, LOW, PINK);
	area_src_free(&a);
	return true;
}

void cafe_heart(int x, int y) {
	Sprite *s = sprite_get(SPR_ATTACK, BN6_BATTLE_ROLL);
	if (s) sprite_draw_frame(s, 4, 0, x, y, false, 0, FX_HALF);
}

static void mark(const CafeGame *g, int x, int y) {
	if (running(g) >= CONTACT) return;
	int u = x + gate(g->lane), v = y + MID;
	look_corners(u - 20, v - 10, 40, 20);
	if (running(g)) return;
	cafe_key(u, v, g->tick % 40 < 20);
	if (g->lane != 0) look_arrow(x + gate(0) - 5, v - 4, false);
	if (g->lane != 1) look_arrow(x + gate(1) - 4, v - 4, true);
	if (g->lane != 2) look_vertical_arrow(x + 116, v - 4, false);
}

static int direction(int side, bool down) {
	if (side == 0) return down ? 4 : 0;
	return down ? (side > 0 ? 3 : 5) : (side > 0 ? 1 : 7);
}

static void waiting(const CafeGame *g, int x, int y, bool bottom) {
	if (bottom == !!g->turn) {
		cafe_actor(BN6_OW_MEGAMAN, direction(gate(g->lane) - 120, !bottom), g->tick, x, y, 0);
		return;
	}
	int t = g->tick % 132;
	int lane = g->turn ? g->tag.watch : g->tag.route;
	bool feint = t < 43;
	int side = gate(feint ? g->tag.tell : lane) - 120;
	int h = feint ? 21 - abs(t - 21) : 33 - abs(t - 86);
	if (h < 0) h = 0;
	int step = h > 18 ? 18 : h, sign = bottom ? -1 : 1;
	int u = x + side * step / 88, v = y + sign * (side ? step / 2 : step);
	int run = h && h < 18 ? 8 : 0;
	if (!feint && h > 8) {
		int d = (t / 2) % 12;
		cafe_heart(x + side * (28 + d) / 88, y + sign * (side ? 14 + d / 2 : 22 + d / 2) - 8);
	}
	cafe_actor(g->face, direction(side, !bottom) + run, g->tick, u, v, h ? 1 : 0);
}

static int mix(int a, int b, int t, int span) { return a + (b - a) * t / span; }

static int approach(const CafeGame *g, bool roll, int lane, int *side) {
	int t = running(g);
	if (!roll || g->turn || g->tag.tell == lane) return t;
	if (t >= 12) return (t - 12) * CONTACT / (CONTACT - 12);
	*side = gate(g->tag.tell) - 120;
	return 6 - abs(6 - t);
}

/* Swap ends after the catch. On the central shortcut they jump
 * directly between three floating stepping stones. */
static void sprint(const CafeGame *g, int x, int y, bool bottom, bool caught) {
	int t = running(g);
	int face = bottom == !!g->turn ? BN6_OW_MEGAMAN : g->face;
	int lane = face == BN6_OW_MEGAMAN ? g->lane : (g->turn ? g->tag.watch : g->tag.route);
	int side = gate(lane) - 120, origin = bottom ? LOW : TOP;
	int u, v, hop = 0, pose;
	int sign = bottom ? 1 : -1;
	if (t < CONTACT) {
		int d = approach(g, face == g->face, lane, &side);
		u = mix(120, 120 + side + (caught ? sign * 8 : 0), d, CONTACT);
		v = mix(origin, MID, d, CONTACT);
		pose = 16 + direction(side, !bottom);
		if (!side) hop = d * (CONTACT - d) / 23;
	} else {
		int k = t - CONTACT;
		if (caught && k < GREET) {
			u = 120 + side + sign * 8;
			v = MID;
			hop = k * (GREET - k) / 6;
			pose = bottom ? 5 : 3;
		} else {
			int depart = caught ? GREET : 0, span = CHASE - CONTACT;
			int d = k - depart < span ? k - depart : span;
			u = mix(120 + side + (caught ? sign * 8 : 0), 120, d, span);
			v = mix(MID, bottom ? TOP : LOW, d, span);
			pose = d < span ? 16 + direction(-side, !bottom) : (bottom ? 3 : 7);
			if (!side) hop = d * (span - d) / 17;
			if (d == span && g->finish && g->finish != (face == BN6_OW_MEGAMAN ? MISSED : WON)) hop = cafe_cheer(g->age);
		}
	}
	cafe_actor(face, pose, t, x + u, y + v, hop);
}

void tag_draw(const CafeGame *g, int x, int y) {
	bool caught = g->lane == (g->turn ? g->tag.watch : g->tag.route);
	int t = running(g);
	mark(g, x, y);
	if (t) {
		sprint(g, x, y, t >= CONTACT, caught);
		sprint(g, x, y, t < CONTACT, caught);
	} else {
		waiting(g, x + 120, y + TOP, false);
		waiting(g, x + 120, y + LOW, true);
	}
	const char *hint = g->turn ? "ESCAPE!" : "CATCH ROLL!";
	if (t >= CONTACT) {
		hint = caught ? "TAG!" : "SAFE!";
		if (caught && t < CONTACT + 27) {
			int u = x + gate(g->lane), v = y + MID - 29;
			cafe_heart(u, v - (t - CONTACT) / 2);
			cafe_burst(u, v + 5, t - CONTACT, false);
		}
	}
	cafe_title(x + 42, y + 5, "Net Tag");
	if (g->finish && g->age >= GREET)
		cafe_title(x + 120, y + MID - 9, g->finish == WON ? "YOU WIN!" : g->finish == DRAWN ? "A TIE!" : "ROLL WINS!");
	cafe_caption(x + 193, y + 11, hint, true);
}
