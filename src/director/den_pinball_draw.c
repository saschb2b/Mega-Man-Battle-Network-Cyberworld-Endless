/* A brass and heartwood table under the Judge Tree. Four floor
 * switches flower, opening a shot through the centre of its roots. */
#include "den_game.h"

#include <stdlib.h>
#include "bn6_expression.h"
#include "bn6_families.h"
#include "controls_prompt.h"
#include "pet_look.h"

#define BARK rgba(67, 33, 47, 255)
#define OAK rgba(159, 78, 40, 255)
#define SAP rgba(254, 172, 58, 255)
#define SUN rgba(255, 242, 153, 255)
#define PINE rgba(5, 37, 46, 255)
#define MOSS rgba(15, 103, 71, 255)
#define LIME rgba(170, 239, 79, 255)

/* Rounded ends on the oblique rails and flippers. Draw each strip
 * in one batch, with exactly the endpoints used for collisions. */
static void strip(int x, int y, int dx, int dy, int r, SDL_Color ink) {
	SDL_Rect dots[48];
	int n = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
	for (int i = 0; i <= n; ++i)
		dots[i] = (SDL_Rect){ x + dx * i / n - r, y + dy * i / n - r, 2 * r + 1, 2 * r + 1 };
	fill_rects(dots, n + 1, ink);
}

static void wood(int x, int y, int dx, int dy) {
	strip(x, y, dx, dy, 4, BARK);
	strip(x, y, dx, dy, 3, OAK);
	strip(x, y - 1, dx, dy, 2, SAP);
	strip(x, y - 2, dx, dy, 0, SUN);
}

static void leaf(int x, int y, int dir, SDL_Color hi) {
	for (int i = 0; i < 4; ++i) {
		int u = x + dir * 2 * i;
		fill_rect(u, y - i * 2, 3, 5, MOSS);
		fill_rect(u, y - i * 2, 3, 2, hi);
	}
}

static void branch(int x, int y, int dir, int t) {
	int edge = x - dir * (120 - PIN_LEFT);
	int lean = dir * (PIN_HINGE - PIN_LEFT);
	wood(edge + dir * 20, y + PIN_TOP, dir * 30, 0);
	wood(edge, y + PIN_TOP + 20, dir * 20, -20);
	wood(edge, y + PIN_TOP + 20, 0, 27);
	wood(edge, y + PIN_TOP + 47, 0, PIN_SLOPE - PIN_TOP - 47);
	wood(edge, y + PIN_SLOPE, lean, PIN_AXIS - PIN_SLOPE);
	for (int i = 0; i < 4; ++i) {
		int u = edge + i * dir * 7, v = y + PIN_SLOPE + 9 + i * 5;
		leaf(u - dir * 6, v + 3, -dir, (t / 7 + i) % 4 ? LOOK_GREEN : LIME);
		fill_rect(u - 1, v, 3, 3, SUN);
	}
	for (int i = 0; i < 6; ++i) {
		int u = edge + dir * (i * 11 - 6);
		leaf(u, y + 22 + (i & 1) * 2, dir, i & 1 ? LIME : LOOK_GREEN);
	}
}

static void bat(const DenPinball *p, int x, int y, int side, bool play) {
	int lift = p->flip[side];
	DenPoint tip = den_pin_tip(side, lift);
	int a = side ? 240 - PIN_HINGE : PIN_HINGE;
	int dx = (int)tip.x - a, dy = (int)tip.y - PIN_AXIS;
	int u = x + a, v = y + PIN_AXIS;
	strip(u, v + 1, dx, dy, 4, PINE);
	strip(u, v, dx, dy, 3, lift > 0 ? SAP : LOOK_EDGE_LO);
	strip(u, v - 1, dx, dy, 2, lift > 0 ? SUN : LOOK_EDGE_HI);
	strip(u, v - 2, dx, dy, 0, LOOK_PAGE);
	fill_rect(u - 5, v - 4, 11, 9, BARK);
	fill_rect(u - 4, v - 5, 9, 11, BARK);
	fill_rect(u - 3, v - 3, 7, 7, SAP);
	fill_rect(u - 2, v - 2, 4, 3, SUN);
	if (play) {
		uint32_t key = side ? BTN_R : BTN_L;
		control_key(u + (side ? 9 : -9 - control_key_width(key)), v + 9, key, lift > 0);
	}
}

static void jewel(int x, int y, int r, SDL_Color c) {
	fill_rect(x - r + 2, y - r, 2 * r - 3, 2 * r + 1, c);
	fill_rect(x - r, y - r + 2, 2 * r + 1, 2 * r - 3, c);
}

static void blossom(int x, int y, bool lit, int flash, int age) {
	int r = PIN_BUD + flash / 6;
	jewel(x, y + 2, r + 1, PINE);
	jewel(x, y, r, lit ? OAK : LOOK_NAVY_LO);
	jewel(x, y - 1, r - 1, lit ? SAP : LOOK_EDGE);
	jewel(x, y, r - 3, lit ? BARK : PINE);
	if (lit) {
		for (int d = -1; d <= 1; d += 2) {
			jewel(x + d * 6, y, 4, rgba(255, 116, 117, 255));
			jewel(x, y + d * 6, 4, rgba(255, 155, 141, 255));
		}
		jewel(x, y, 4, LOOK_GOLD);
		fill_rect(x - 2, y - 3, 4, 4, SUN);
	} else {
		leaf(x - 1, y + 1, -1, LIME);
		leaf(x, y + 1, 1, LOOK_GREEN_HI);
		fill_rect(x - 1, y, 3, 5, LIME);
		int pulse = abs(age % 48 - 24) / 8;
		fill_rect(x - 2 - pulse, y - r, 5 + pulse, 2, LOOK_PAGE);
	}
	if (flash) {
		Sprite *a = sprite_get(SPR_HIT, BN6_FX_SPARKLE);
		sprite_draw_frame(a, 8, (14 - flash) / 2, x, y, false, 0, 0);
	}
}

static void gate(const DenPinball *p, int x, int y, int time) {
	bool open = p->lit == (1 << PETALS) - 1;
	int u = x + 120, v = y + PIN_TOP;
	fill_rect(u - 34, v - 5, 68, 11, BARK);
	fill_rect(u - 33, v - 4, 66, 6, OAK);
	fill_rect(u - 33, v - 4, 66, 2, SAP);
	for (int d = -1; d <= 1; d += 2) {
		jewel(u + d * 20, v, 6, BARK);
		jewel(u + d * 20, v, 4, SAP);
		fill_rect(u + d * 20 - 1, v - 2, 3, 3, SUN);
	}
	fill_rect(u - 14, v - 6, 29, 12, PINE);
	if (!open) {
		for (int i = 0; i < PETALS; ++i)
			jewel(u - 10 + 7 * i, v, 3, p->lit & (1 << i) ? LOOK_GOLD : MOSS);
		return;
	}
	for (int i = 0; i < 5; ++i) {
		int h = (time + i * 12) % 60;
		fill_rect(u - 11, v - 4 + h, 23, 12, rgba(255, 246, 94, 120 - 2 * h));
	}
	for (int i = 0; i < 3; ++i) look_vertical_arrow(u - 4, v + 5 + i * 13 - time / 3 % 9, false);
}

static void score_posts(const DenGame *g, int x, int y) {
	const DenPinball *p = &g->pin;
	int pal = virus_palette(PINBALL, partner_form_now(PINBALL));
	look_caps(x + 5, y + 35, "BALL", SUN, PINE);
	look_caps(x + 212, y + 35, "GATE", SUN, PINE);
	for (int i = 0; i < PIN_BALLS; ++i) {
		int v = y + 55 + i * 22;
		jewel(x + 16, v, 10, PINE);
		if (i < p->balls) sprite_draw_frame(g->host.spr, BN6_ARMADILL_ROLL, 0, x + 16, v + 8, false, pal, FX_HALF);
	}
	for (int i = 0; i < PIN_COURTS; ++i) {
		int v = y + 51 + i * 17;
		jewel(x + 223, v, 7, PINE);
		if (i < p->gates) jewel(x + 223, v, 5, SAP);
		leaf(x + 220, v + 1, 1, i < p->gates ? SUN : MOSS);
	}
}

static void field(const DenGame *g, int x, int y) {
	const DenPinball *p = &g->pin;
	fill_rect(x, y + 14, 240, 146, rgba(3, 47, 46, 145));
	for (int side = 0; side < 2; ++side) {
		fill_rect(x + side * 205, y + 14, 35, 146, rgba(7, 29, 41, 177));
		branch(x + 120, y, side ? -1 : 1, g->time);
	}
	for (int k = 0; k < 18; ++k) {
		int t = (g->time / 2 + 19 * k) % 120;
		int u = x + 45 + k * 71 % 144, v = y + 31 + t;
		fill_rect(u + abs(t % 27 - 13), v, 2, 1, rgba(212, 255, 126, 112));
	}
	score_posts(g, x, y);
	gate(p, x, y, g->time);
	for (int i = 0; i < PETALS; ++i) {
		DenPoint pt = den_pin_flower(g, i);
		blossom(x + (int)pt.x, y + (int)pt.y, p->lit & (1 << i), p->flash[i], g->time + i * 12);
	}
}

static void launch(const DenGame *g, int x, int y, bool live) {
	const DenPinball *p = &g->pin;
	for (int i = 1; i <= 5; ++i) {
		int t = i * 2 + 2;
		int u = x + 120 + p->aim * 7 * t / 80;
		int v = y + 118 - 53 * t / 10 + t * (t + 1) / 16;
		jewel(u, v, 2, PINE);
		fill_rect(u - 1, v - 1, 3, 3, g->time / 3 % 5 == i - 1 ? LOOK_PAGE : LOOK_GOLD);
	}
	fill_rect(x + 106, y + 127, 28, 4, BARK);
	fill_rect(x + 107, y + 127, 26, 2, SAP);
	if (!live || p->mode == PIN_CURL) return;
	control_key(x + 120 - control_key_width(BTN_A) / 2, y + 132, BTN_A, true);
	const char *hint = p->lit == (1 << PETALS) - 1 ? "SHOOT THE GATE" : "LIGHT ALL FOUR";
	look_caps(x + 120 - look_caps_width(hint) / 2, y + 149, hint, SUN, PINE);
}

void den_pin_picture(const DenGame *g, int x, int y) {
	const DenPinball *p = &g->pin;
	bool live = g->phase >= 0 && !g->close && !g->finish;
	bool play = live && p->mode == PIN_FREE;
	field(g, x, y);
	for (int i = 0; i < 2; ++i) bat(p, x, y, i, play);
	int u = x + (int)p->pos.x, v = y + (int)p->pos.y;
	if (p->mode == PIN_DRAIN) {
		int t = p->tick;
		if (t < 9) anim_draw(&g->host, u, v + 8 + 4 * t, false, virus_palette(PINBALL, partner_form_now(PINBALL)), FX_HALF);
		if (t >= 9) look_caps(x + 97, y + 130, "BALL OUT", SUN, PINE);
		return;
	}
	if (p->mode == PIN_GATE) {
		u = x + 120;
		v = y + 42;
		if (!g->finish) look_caps(x + 85, y + 90, "GATE +200", SUN, PINE);
	} else if (p->mode == PIN_FREE) {
		for (int i = 1; i < 5 && i < p->tick; ++i)
			jewel(x + (int)p->trail[i].x, y + (int)p->trail[i].y, 6 - i, rgba(255, 221, 88, 125 - 22 * i));
	} else if (!g->finish) launch(g, x, y, live);
	jewel(u, v + 2, PIN_RADIUS, rgba(5, 21, 43, 149));
	int dy = g->host.anim == BN6_ARMADILL_REBOUND ? 4 : g->host.anim ? 9 : 6;
	anim_draw(&g->host, u, v + dy, p->speed.x < 0, virus_palette(PINBALL, partner_form_now(PINBALL)), FX_HALF);
}
