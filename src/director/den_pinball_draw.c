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
	if (!n || n >= 48) return;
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
	SDL_Rect m[4], h[4];
	for (int i = 0; i < 4; ++i) {
		int u = x + dir * 2 * i;
		m[i] = (SDL_Rect){ u, y - i * 2, 3, 5 };
		h[i] = (SDL_Rect){ u + (i < 3 && dir < 0 ? 1 : 0), y - i * 2, i < 3 ? 2 : 3, 2 };
	}
	fill_rects(m, 4, MOSS);
	fill_rects(h, 4, hi);
}

static void branch(int x, int y, int dir, int t) {
	int edge = x - dir * (120 - PIN_LEFT);
	int lean = dir * (PIN_HINGE - PIN_LEFT);
	wood(edge + dir * 20, y + PIN_TOP, dir * 30, 0);
	wood(edge, y + PIN_TOP + 20, dir * 20, -20);
	for (int v = PIN_TOP + 20; v < PIN_SLOPE; v += 40) {
		wood(edge, y + v, 0, PIN_SLOPE - v < 40 ? PIN_SLOPE - v : 40);
		fill_rect(edge - 3, y + v, 7, 4, BARK);
		fill_rect(edge - 2, y + v, 5, 2, SUN);
		leaf(edge + dir * 3, y + v + 3, dir, LIME);
	}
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
	DenPinPoint tip = den_pin_tip(side, lift);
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
	if (play && lift >= 0) {
		uint32_t key = side ? BTN_R : BTN_L;
		control_key(u + (side ? 9 : -9 - control_key_width(key)), v + 9, key, lift > 0);
	}
}

static void jewel(int x, int y, int r, SDL_Color c) {
	/* One span per row, so the translucent trail blends only once. */
	SDL_Rect rows[2 * (PIN_POST + 3) + 1];
	if (r > PIN_POST + 3) r = PIN_POST + 3;
	int half = r;
	for (int i = 0; i <= r; ++i) {
		while (half * half + i * i > r * (r + 1)) --half;
		rows[r - i] = (SDL_Rect){ x - half, y - i, 2 * half + 1, 1 };
		rows[r + i] = (SDL_Rect){ x - half, y + i, 2 * half + 1, 1 };
	}
	fill_rects(rows, 2 * r + 1, c);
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
		if (i < p->balls) sprite_draw_frame(g->host.spr, BN6_ARMADILL_ROLL, 0, x + 16, v + 8, false, pal, FX_HALF | FX_NO_SHADOW);
	}
	for (int i = 0; i < PIN_COURTS; ++i) {
		int v = y + 51 + i * 17;
		jewel(x + 223, v, 7, PINE);
		if (i < p->gates) jewel(x + 223, v, 5, SAP);
		else if (i == p->gates) jewel(x + 223, v, 5, MOSS);
		leaf(x + 220, v + 1, 1, i < p->gates ? SUN : MOSS);
	}
	/* A miniature of the four switches stays with the gate count
	 * when the camera leaves either pair behind. */
	fill_rect(x + 222, y + 123, 2, 27, MOSS);
	for (int i = 0; i < PETALS; ++i) {
		int u = x + (i & 1 ? 230 : 216), v = y + (i < 2 ? 145 : 129);
		fill_rect(u - (i & 1 ? 7 : 0), v, 8, 2, MOSS);
		jewel(u, v, 5, BARK);
		jewel(u, v, 4, p->lit & (1 << i) ? LOOK_GOLD : MOSS);
		if (p->lit & (1 << i)) jewel(u - 1, v - 1, 2, SUN);
	}
}

static void spring(const DenPinball *p, int x, int y, int side) {
	DenPinPoint pos = den_pin_post(side);
	int u = x + (int)pos.x, v = y + (int)pos.y;
	int kick = p->kick[side], r = PIN_POST + kick / 6;
	jewel(u, v + 2, r + 1, PINE);
	jewel(u, v, r, BARK);
	jewel(u, v - 1, r - 1, kick ? SUN : LOOK_EDGE_HI);
	jewel(u, v, r - 3, kick ? SAP : LOOK_EDGE_LO);
	jewel(u, v, r - 5, PINE);
	for (int d = -1; d <= 1; d += 2) {
		int dir = side ? -1 : 1;
		strip(u - 2 * dir, v + d * 4, 5 * dir, -d * 4, 1, kick ? SUN : LOOK_EDGE_HI);
		fill_rect(u - 2, v + d * (r - 2) - 1, 5, 2, LOOK_PAGE);
	}
}

/* Roots run up the centre into the four switches. The small
 * sparks trace the open shot all the way to the crown. */
static void roots(const DenGame *g, int x, int y) {
	const DenPinball *p = &g->pin;
	int u = x + 120;
	bool open = p->lit == (1 << PETALS) - 1;
	SDL_Color trunk = rgba(9, 69, 64, 255), gloss = rgba(34, 114, 78, 255);
	for (int i = 0; i < 2; ++i) {
		int d = i ? 1 : -1;
		strip(u + 3 * d, y + PIN_AXIS - 21, d * 22, 16, 3, trunk);
		strip(u + 3 * d, y + PIN_AXIS - 22, d * 22, 16, 0, gloss);
		for (int n = i; n < PETALS; n += 2) {
			DenPinPoint pt = den_pin_flower(g, n);
			int v = y + (int)pt.y;
			SDL_Color light = p->lit & (1 << n) ? rgba(98, 155, 70, 255) : gloss;
			strip(u, v + 16, d * 21, -16, 3, trunk);
			strip(u, v + 16, d * 21, -16, 0, light);
			int dx = (int)pt.x - 120 - d * 21;
			strip(u + d * 21, v, dx, -4, 2, trunk);
			strip(u + d * 21, v, dx, -4, 0, light);
		}
	}
	for (int v = y + PIN_TOP + 4; v < y + PIN_AXIS - 26; v += 32) {
		strip(u, v, 0, 32, 6, trunk);
		strip(u - 4, v, 0, 32, 1, gloss);
		strip(u + 3, v, 0, 32, 1, gloss);
		if (open) look_vertical_arrow(u - 4, v + 17 - g->time / 3 % 16, false);
	}
	SDL_Rect sparks[11];
	for (int j = 0; j < 11; ++j) {
		int a = (g->time + j * 17) % 187;
		sparks[j] = (SDL_Rect){ u + abs(a % 20 - 10) - 5, y + PIN_AXIS - 24 - a, 2, 2 };
	}
	fill_rects(sparks, 11, open ? SUN : LIME);
}

/* The scales are inlaid in the wood. Each pan fills as the two
 * switches on that side light. The four live lights stay on the HUD. */
static void scales(const DenPinball *p, int x, int y) {
	int u = x + 120, v = y + 116;
	SDL_Color trim = rgba(133, 153, 85, 255);
	SDL_Color shadow = rgba(24, 74, 57, 255);
	for (int side = 0; side < 2; ++side) {
		int d = side ? 1 : -1;
		int a = u + d * 25;
		strip(u, v - 4, d * 25, 4, 2, shadow);
		strip(u, v - 5, d * 25, 4, 1, trim);
		jewel(a, v, 3, trim);
		for (int r = -1; r <= 1; r += 2)
			strip(a, v, r * 9, 15, 0, trim);
		fill_rect(a - 10, v + 15, 21, 3, shadow);
		fill_rect(a - 10, v + 15, 21, 1, trim);
		for (int row = 0; row < 2; ++row) {
			bool lit = p->lit & (1 << (side + row * 2));
			fill_rect(a - 8 + row, v + 18 - 2 * row, 17 - row * 2, 2, lit ? SAP : trim);
		}
	}
	jewel(u, v - 4, 6, shadow);
	jewel(u, v - 4, 4, trim);
	jewel(u, v - 4, 2, p->lit == (1 << PETALS) - 1 ? SUN : shadow);
}

static void field(const DenGame *g, int x, int y) {
	const DenPinball *p = &g->pin;
	int top = y + (int)p->scroll, bot = top + 160;
	/* Full height in world space. A bright canopy, cool shade at
	 * the roots and drifting motes give the climb a direction. */
	for (int i = 0; i < 16; ++i) {
		int v = y + 14 + i * 17;
		if (v + 17 <= top || v >= bot) continue;
		fill_rect(x, v, 240, 17, rgba(20 - i, 86 - i * 4, 62, 202));
	}
	roots(g, x, y);
	scales(p, x, y);
#if defined(__3DS__) || defined(__PSP__)
	fill_rect(x + 46, y + 35, 148, PIN_RISE + 76, rgba(48, 212, 161, 24));
	fill_rect(x + 58, y + 47, 124, PIN_RISE + 64, rgba(48, 212, 161, 32));
#else
	for (int i = 0; i < 8; ++i) {
		int h = i * 3;
		fill_rect(x + 46 + h, y + 35 + h, 148 - 2 * h, PIN_RISE + 76 - h, rgba(48, 212, 161, 8));
	}
#endif
	for (int side = 0; side < 2; ++side) {
		fill_rect(x + side * 205, y + 14, 35, PIN_RISE + 146, rgba(7, 29, 41, 207));
		branch(x + 120, y, side ? -1 : 1, g->time);
		spring(p, x, y, side);
	}
	SDL_Rect motes[30];
	int nm = 0;
#if defined(__3DS__) || defined(__PSP__)
	const int mstep = 2;
#else
	const int mstep = 1;
#endif
	for (int k = 0; k < 30; k += mstep) {
		int t = (g->time / 2 + 19 * k) % (120 + PIN_RISE);
		int u = x + 45 + k * 71 % 144, v = y + 31 + t;
		if (v >= top && v < bot) motes[nm++] = (SDL_Rect){ u + abs(t % 27 - 13), v, 2, 1 };
	}
	fill_rects(motes, nm, rgba(212, 255, 126, 112));
	gate(p, x, y, g->time);
	for (int i = 0; i < PETALS; ++i) {
		DenPinPoint pt = den_pin_flower(g, i);
		blossom(x + (int)pt.x, y + (int)pt.y, p->lit & (1 << i), p->flash[i], g->time + i * 12);
	}
}

static void launch(const DenGame *g, int x, int y, bool live) {
	const DenPinball *p = &g->pin;
	for (int i = 1; i <= 5; ++i) {
		int t = i * 2 + 2;
		int u = x + 120 + p->aim * 7 * t / 80;
		int v = y + PIN_SHOOT - 6 * t + 3 * t * (t + 1) / 80;
		jewel(u, v, 2, PINE);
		fill_rect(u - 1, v - 1, 3, 3, g->time / 3 % 5 == i - 1 ? LOOK_PAGE : LOOK_GOLD);
	}
	fill_rect(x + 106, y + PIN_SHOOT + 9, 28, 4, BARK);
	fill_rect(x + 107, y + PIN_SHOOT + 9, 26, 2, SAP);
	if (!live || p->mode == PIN_CURL) return;
	control_key(x + 120 - control_key_width(BTN_A) / 2, y + PIN_SHOOT + 14, BTN_A, true);
	const char *hint = p->lit == (1 << PETALS) - 1 ? "SHOOT THE GATE" : "LIGHT ALL FOUR";
	look_caps(x + 120 - look_caps_width(hint) / 2, y + PIN_RISE + 149, hint, SUN, PINE);
}

void den_pin_picture(const DenGame *g, int x, int screen) {
	const DenPinball *p = &g->pin;
	bool live = g->phase >= 0 && !g->close && !g->finish;
	bool play = live && p->mode <= PIN_FREE;
	int y = screen - (int)(p->scroll + .5f);
	field(g, x, y);
	score_posts(g, x, screen);
	for (int i = 0; i < 2; ++i) bat(p, x, y, i, play);
	int u = x + (int)p->pos.x, v = y + (int)p->pos.y;
	if (p->mode == PIN_DRAIN) {
		int t = p->tick;
		if (t < 9) anim_draw(&g->host, u, v + 8 + 4 * t, false, virus_palette(PINBALL, partner_form_now(PINBALL)), FX_HALF | FX_NO_SHADOW);
		if (t >= 9) look_caps(x + 97, screen + 130, "BALL OUT", SUN, PINE);
		return;
	}
	if (p->mode == PIN_GATE) {
		u = x + 120;
		v = y + 42;
		if (!g->finish && p->tick <= PIN_BLOOM / 2) look_caps(x + 94, screen + 90, "GATE +200", SUN, PINE);
	} else if (p->mode == PIN_FREE) {
		for (int i = 1; i < 5 && i < p->tick; ++i)
			jewel(x + (int)p->trail[i].x, y + (int)p->trail[i].y, 6 - i, rgba(255, 221, 88, 125 - 22 * i));
	} else if (!g->finish) launch(g, x, y, live);
	jewel(u, v + 2, PIN_RADIUS, rgba(5, 21, 43, 190));
	if (p->mode == PIN_FREE) {
		jewel(u, v, PIN_RADIUS + 1, rgba(255, 244, 180, 193));
		if (p->lit == (1 << PETALS) - 1 && p->scroll == PIN_RISE && v < screen + 137)
			look_caps(x + 79, screen + 149, "SHOOT THE GATE", SUN, PINE);
	}
	int dy = g->host.anim == BN6_ARMADILL_BOUNCE ? 4 : g->host.anim ? 9 : 6;
	anim_draw(&g->host, u, v + dy, p->speed.x < 0, virus_palette(PINBALL, partner_form_now(PINBALL)), FX_HALF | FX_NO_SHADOW);
}
