/* A hot lunch on the classroom counter and a climb up the aquarium
 * tank. The heat bracket and the lifebelts use the scoring bounds. */
#include "den_game.h"

#include <stdlib.h>
#include "bn6_expression.h"
#include "bn6_families.h"
#include "controls_prompt.h"
#include "pet_look.h"
#include "save.h"

#define INK rgba(29, 22, 52, 255)
#define CREAM rgba(255, 239, 177, 255)
#define COPPER rgba(174, 76, 43, 255)
#define CHERRY rgba(250, 81, 69, 255)
#define SEA rgba(11, 51, 96, 255)
#define FOAM rgba(148, 255, 241, 255)

static void label(int x, int y, const char *s, SDL_Color c) {
	look_caps(x - look_caps_width(s) / 2, y, s, c, INK);
}

static void oval(int x, int y, int w, int h, SDL_Color c) {
	fill_rect(x - w, y - h / 2, w * 2, h + 1, c);
	fill_rect(x - w + w / 6, y - h + 1, (w - w / 6) * 2, h * 2 - 1, c);
	fill_rect(x - w / 2, y - h, w, h * 2 + 1, c);
}

static void meal(int x, int y, int order, int done) {
	if (order == 0) {
		/* Sunny side up. The white sets and the yolk catches the light. */
		oval(x, y, 23, 8, done ? LOOK_PAGE : LOOK_METAL);
		oval(x - 16, y + 3, 10, 5, LOOK_PAGE);
		oval(x + 13, y - 3, 11, 6, LOOK_PAGE);
		oval(x - 2, y - 2, 10, 6, LOOK_ORANGE);
		oval(x - 2, y - 4, 8, 5, LOOK_GOLD);
		fill_rect(x - 7, y - 7, 5, 2, LOOK_PAGE);
	} else if (order == 1) {
		for (int i = 0; i < 3; ++i) {
			int u = x - 15 + i * 15;
			oval(u, y, 6, 9, COPPER);
			oval(u, y - 2, 5, 8, CHERRY);
			fill_rect(u - 3, y - 7, 2, 10, rgba(255, 169, 120, 255));
			for (int j = 0; j < done; ++j) fill_rect(u, y - 7 + 4 * j, 4, 2, COPPER);
		}
	} else {
		oval(x, y, 28, 8, COPPER);
		oval(x, y - 2, 27, 7, LOOK_ORANGE);
		for (int i = 0; i < 11; ++i)
			fill_rect(x - 21 + i * 13 % 40, y - 7 + i * 7 % 10, 5, 3, i % 2 ? LOOK_GREEN : CREAM);
	}
}

static void skillet(const DenGame *g, int x, int y) {
	const DenLunch *l = &g->lunch;
	int t = g->time;
	fill_rect(x + 27, y - 2, 40, 8, INK);
	fill_rect(x + 45, y - 1, 21, 3, CHERRY);
	oval(x, y + 8, 38, 11, INK);
	bool hot = abs(l->heat - den_heat_target(l->order[l->dish])) <= den_heat_band(g);
	oval(x, y + 4, 39, 12, hot ? LOOK_GOLD : LOOK_METAL_LO);
	oval(x, y, 40, 12, LOOK_METAL_HI);
	oval(x, y, 37, 10, INK);
	meal(x, y, l->order[l->dish], l->good / 36);
	for (int i = 0; i < l->heat / 11; ++i) {
		int d = (t + i * 7) % 22;
		int u = x - 26 + (i * 13 % 52) + abs(d - 10) / 4;
		fill_rect(u, y - 8 - d, d < 12 ? 2 : 3, 3, rgba(253, 251, 215, 187 - 8 * d));
	}
	if (l->tick < COOK) return;
	static const char *const result[] = { "MISSED", "OK", "TASTY", "PERFECT" };
	label(x, y - 18 - (l->tick - COOK) / 20, result[l->grade[l->dish]], LOOK_GOLD);
}

static void blackboard(const DenGame *g, int x, int y) {
	const DenLunch *l = &g->lunch;
	static const char *const names[] = { "EGG", "GRILL", "SOUP" };
	fill_rect(x + 10, y + 20, 220, 34, INK);
	fill_rect(x + 11, y + 21, 218, 32, COPPER);
	fill_rect(x + 13, y + 23, 214, 27, rgba(25, 77, 73, 255));
	fill_rect(x + 13, y + 50, 214, 1, CREAM);
	fill_rect(x + 22, y + 48, 9, 2, LOOK_PAGE);
	label(x + 45, y + 27, "CLASS 6-1", CREAM);
	label(x + 45, y + 39, names[l->order[l->dish]], LOOK_GOLD);
	for (int i = 0; i < DISHES; ++i) {
		int u = x + 89 + i * 16;
		bool cooking = i == l->dish && l->tick < COOK;
		oval(u, y + 35, 7, 5, cooking ? LOOK_GOLD : LOOK_METAL_HI);
		oval(u, y + 35, 5, 3, i > l->dish ? LOOK_NAVY : INK);
		if (i <= l->dish && !cooking) {
			if (l->grade[i]) oval(u, y + 34, 4, 3, LOOK_ORANGE);
			else fill_rect(u - 3, y + 34, 6, 2, CHERRY);
		}
	}
	label(x + 196, y + 27, "NEXT", LOOK_METAL_HI);
	label(x + 196, y + 39, l->dish + 1 < DISHES ? names[l->order[l->dish + 1]] : "BELL", LOOK_PAGE);
	int left = COOK - l->tick;
	if (left > 0) fill_rect(x + 81, y + 44, 80 * left / COOK, 2, left <= 45 ? CHERRY : CREAM);
}

static void burner(const DenGame *g, int x, int y) {
	const DenLunch *l = &g->lunch;
	int u = x + 144, v = y + 107;
	oval(u, v + 3, 34, 6, INK);
	for (int i = 0; i < 7; ++i) {
		int h = 2 + l->heat / 15 + abs((g->time + i * 5) % 14 - 7) / 2;
		fill_rect(u - 26 + 8 * i, v - h, 5, h, l->heat ? CHERRY : LOOK_METAL_LO);
		if (l->heat) fill_rect(u - 25 + 8 * i, v - h / 2, 3, h / 2, LOOK_GOLD);
	}
	int pal = virus_palette(LUNCH, partner_form_now(LUNCH));
	oval(x + 43, v + 3, 22, 4, rgba(63, 24, 44, 148));
	anim_draw(&g->host, x + 43, v, false, pal, FX_NO_SHADOW);
	sprite_draw_frame(g->host.spr, BN6_STOVE_SMOKE, g->time / 8 % 8, x + 43, v, false, pal, 0);
	if (l->flame) {
		int end = FLARE - l->flame;
		for (int j = 0; j <= end; ++j) {
			int a = x + 62 + j * 9;
			oval(a, v - 14 + j, 8, 4, CHERRY);
			oval(a, v - 14 + j, 6, 2, LOOK_GOLD);
		}
	} else if (den_stoke(g)) {
		bool feed = l->heat <= den_heat_target(l->order[l->dish]) - FLARE;
		if (feed) control_key(x + 84 - control_key_width(BTN_A) / 2, v - 22 - g->time / 8 % 2, BTN_A, true);
		else {
			for (int i = 0; i < 3; ++i)
				fill_rect(x + 76 + 7 * i, v - 17 - (g->time / 3 + i * 3) % 7, 3, 5, FOAM);
		}
		label(x + 84, v - 6, feed ? "TAP" : "WAIT", feed ? LOOK_GOLD : LOOK_PAGE);
	}
	skillet(g, u, y + 77);
}

static void heat(const DenGame *g, int x, int y) {
	const DenLunch *l = &g->lunch;
	int mark = den_heat_target(l->order[l->dish]), r = den_heat_band(g);
	int u = x + 60 + mark, v = y + 134;
	fill_rect(x + 52, v - 10, 136, 21, INK);
	fill_rect(x + 54, v - 8, 132, 17, COPPER);
	fill_rect(x + 57, v - 6, 126, 13, INK);
	SDL_Rect g0[8], g1[8], g2[8];
	for (int i = 0; i < 8; ++i) {
		g0[i] = (SDL_Rect){ x + 60 + 5 * i, v - 3, 4, 7 };
		g1[i] = (SDL_Rect){ x + 100 + 5 * i, v - 3, 4, 7 };
		g2[i] = (SDL_Rect){ x + 140 + 5 * i, v - 3, 4, 7 };
	}
	fill_rects(g0, 8, LOOK_EDGE);
	fill_rects(g1, 8, LOOK_ORANGE);
	fill_rects(g2, 8, CHERRY);
	fill_rect(u - r, v - 6, 2 * r + 1, 13, LOOK_GOLD);
	fill_rect(u - r + 2, v - 4, 2 * r - 3, 9, rgba(121, 67, 45, 255));
	for (int d = -1; d <= 1; d += 2) {
		fill_rect(u + d * r - 1, v - 8, 3, 17, CREAM);
		fill_rect(u + d * r - 2, v - 8, 5, 2, LOOK_PAGE);
	}
	SDL_Rect ticks[16];
	int nt = 0;
	for (int i = -r + 3; i < r - 3 && nt < 16; i += 4) ticks[nt++] = (SDL_Rect){ u + i, v - 3, 2, 7 };
	fill_rects(ticks, nt, LOOK_ORANGE);
	int needle = x + 60 + l->heat;
	fill_rect(needle - 2, v - 8, 5, 17, INK);
	fill_rect(needle - 1, v - 8, 3, 17, LOOK_PAGE);
	look_vertical_arrow(needle - 4, v - 18, true);
	label(x + 30, v - 2, "LOW", LOOK_EDGE_HI);
	label(x + 211, v - 2, "HIGH", CREAM);
	for (int k = 0; k < 3; ++k) {
		int from = den_grade_time[k];
		int w = 39 * (l->good - from) / (den_grade_time[k + 1] - from);
		fill_rect(x + 60 + k * 41, v + 14, 39, 4, INK);
		if (w > 0) fill_rect(x + 60 + k * 41, v + 14, w > 39 ? 39 : w, w >= 39 ? 4 : 2, LOOK_GOLD);
	}
}

static void kitchen(const DenGame *g, int x, int y) {
	fill_rect(x, y + 14, 240, 146, rgba(120, 33, 39, 121));
	SDL_Rect tc[4], tp[4], th[8];
	for (int i = 0; i < 8; ++i) {
		if (i & 1) tc[i >> 1] = (SDL_Rect){ x + i * 30, y + 97, 30, 63 };
		else tp[i >> 1] = (SDL_Rect){ x + i * 30, y + 97, 30, 63 };
		th[i] = (SDL_Rect){ x + i * 30, y + 97, 15, 63 };
	}
	fill_rects(tp, 4, COPPER);
	fill_rects(tc, 4, CHERRY);
	fill_rects(th, 8, rgba(255, 233, 147, 50));
	fill_rect(x, y + 98, 240, 16, rgba(255, 236, 166, 145));
	fill_rect(x, y + 114, 240, 46, rgba(66, 17, 43, 166));
	blackboard(g, x, y);
	burner(g, x, y);
	heat(g, x, y);
}

/* Life rings mark the next landing. The gold centre is eleven
 * pixels wide, exactly the part that carries a shockwave chain. */
static void ring(int x, int y, int r, bool target) {
	oval(x, y + 3, r, 5, SEA);
	oval(x, y, r, 5, target ? CHERRY : LOOK_EDGE_LO);
	oval(x, y - 2, r, 4, target ? LOOK_ORANGE : LOOK_EDGE);
	oval(x, y - 2, r - 5, 2, SEA);
	for (int d = -1; d <= 1; d += 2)
		fill_rect(x + d * (r - 5) - 2, y - 4, 5, 6, LOOK_PAGE);
	if (target) {
		fill_rect(x - 5, y - 4, 11, 6, INK);
		fill_rect(x - 5, y - 4, 11, 4, LOOK_GOLD);
		fill_rect(x - 3, y - 4, 6, 1, CREAM);
	}
}

#if defined(__3DS__) || defined(__PSP__)
/* Fold two sequential constant-colour alpha blends (dst <- a, then b) into one
 * equivalent blend so 3DS/PSP avoids three full-screen software blend passes. */
static SDL_Color fold_tint(SDL_Color a, SDL_Color b) {
	int ia = 255 - b.a, out_a = b.a + (a.a * ia + 127) / 255;
	if (!out_a) return (SDL_Color){ 0, 0, 0, 0 };
	int r = (b.r * b.a * 255 + a.r * a.a * ia) / (out_a * 255);
	int g = (b.g * b.a * 255 + a.g * a.a * ia) / (out_a * 255);
	int bl = (b.b * b.a * 255 + a.b * a.a * ia) / (out_a * 255);
	return rgba(r, g, bl, out_a);
}
#endif

static void aquarium(const DenGame *g, int x, int y) {
	int t = g->time;
	SDL_Rect shafts[39], rivets[18], waves[18];
	int ns = 0;
#if defined(__3DS__) || defined(__PSP__)
	SDL_Color base = fold_tint(rgba(7, 35, 101, 125), rgba(41, 234, 215, 8 * g->hits));
	fill_rect(x, y + 14, 240, 1, base);
	fill_rect(x, y + 158, 240, 2, base);
#else
	fill_rect(x, y + 14, 240, 146, rgba(7, 35, 101, 125));
	if (g->hits) fill_rect(x, y + 14, 240, 146, rgba(41, 234, 215, 8 * g->hits));
#endif
	for (int i = 0; i < 13; ++i) {
		int v = y + 15 + i * 11;
		SDL_Color band = rgba(0, 216, 255, 95 - i * 7);
#if defined(__3DS__) || defined(__PSP__)
		fill_rect(x, v, 240, 11, fold_tint(base, band));
#else
		fill_rect(x, v, 240, 11, band);
#endif
		for (int j = 0; j < 3; ++j) {
			int u = x + 23 + j * 82 - i * 3 + abs(t / 4 % 48 - 24);
			if (u >= x && u < x + 216) shafts[ns++] = (SDL_Rect){ u, v, 7 + i, 11 };
		}
	}
	fill_rects(shafts, ns, rgba(169, 255, 239, 30));
#if defined(__3DS__) || defined(__PSP__)
	SDL_Rect bub[14], glint[14];
	int nb = 0;
	for (int i = 0; i < 28; i += 2) {
		int age = (t / 2 + i * 33) % 126, r = 1 + i % 3;
		int u = x + 12 + i * 89 % 201 + abs(age % 24 - 12) / 2, v = y + 145 - age;
		bub[nb] = (SDL_Rect){ u - r, v - r, r * 2, r * 2 };
		glint[nb++] = (SDL_Rect){ u, v - 1, 1, 1 };
	}
	fill_rects(bub, nb, rgba(148, 237, 255, 120));
	fill_rects(glint, nb, FOAM);
#else
	SDL_Rect glint[28];
	for (int i = 0; i < 28; ++i) {
		int age = (t / 2 + i * 33) % 126;
		int u = x + 12 + i * 89 % 201 + abs(age % 24 - 12) / 2, v = y + 145 - age;
		oval(u, v, 1 + i % 3, 1 + i % 3, rgba(148, 237, 255, 90));
		glint[i] = (SDL_Rect){ u, v - 1, 1, 1 };
	}
	fill_rects(glint, 28, FOAM);
#endif
	for (int side = 0; side < 2; ++side) {
		int u = x + side * 232;
		fill_rect(u, y + 14, 8, 146, SEA);
		fill_rect(u + 2, y + 14, 3, 146, LOOK_EDGE);
		for (int i = 0; i < 9; ++i) rivets[side * 9 + i] = (SDL_Rect){ u, y + 20 + i * 16, 8, 3 };
	}
	fill_rects(rivets, 18, LOOK_METAL_HI);
	fill_rect(x, y + 143, 240, 17, rgba(9, 47, 98, 207));
	for (int k = 0; k < 18; ++k)
		waves[k] = (SDL_Rect){ x + 2 + 37 * k % 217 + abs((t / 2 + k) % 18 - 9), y + 145 + k * 7 % 14, 10, 1 };
	fill_rects(waves, 18, LOOK_EDGE_HI);
}

static void spray(const DenBounce *b, int x, int y) {
	int t = b->tick;
	if (t >= 22) return;
	for (int i = -4; i <= 4; ++i) {
		int u = x + i * t / 3, v = y - (22 - t) * t / (4 + abs(i));
		fill_rect(u, v, 2 + (t % 2), 3, i & 1 ? LOOK_EDGE : FOAM);
	}
	if (b->mode == HOP_HIT)
		for (int d = -1; d <= 1; d += 2) {
			int u = x + d * t * 5 / 4;
			fill_rect(u - 9, y - 4, 18, 3, FOAM);
			fill_rect(u - 5, y - 7, 10, 3, LOOK_EDGE_HI);
		}
}

static void diver(const DenGame *g, int x, int y) {
	const DenBounce *b = &g->bounce;
	int u = x + b->x, v = y + 134;
	bool flying = b->mode == HOP_FLY;
	if (flying) {
		v -= b->tick * (HOP_AIR - b->tick) / 23;
		oval(u, y + 134, 10, 2, INK);
		fill_rect(u - 1, y + 130, 3, 7, LOOK_PAGE);
	} else if (b->mode == HOP_MISS) v += b->tick * 2;
	int pal = virus_palette(BOUNCE, partner_form_now(BOUNCE));
	if (!g->finish && (b->mode == HOP_HIT || b->mode == HOP_MISS)) spray(b, u, y + 139);
	if (b->mode != HOP_MISS || b->tick < 35) anim_draw(&g->host, u, v, b->dx < 0, pal, FX_NO_SHADOW);
	if (den_steer(g, -1)) look_arrow(u - 35, v - 24, false);
	if (den_steer(g, 1)) look_arrow(u + 27, v - 24, true);
	if (g->finish || g->close || g->phase < 0) return;
	if (b->mode == HOP_READY) {
		control_key(u - control_key_width(BTN_A) / 2, v - 61, BTN_A, true);
		label(u, v - 47, "JUMP", LOOK_PAGE);
	}
	if (b->mode == HOP_MISS) label(u, y + 97, "SPLASH", CREAM);
	if (b->mode == HOP_HIT) {
		char s[12];
		snprintf(s, sizeof s, "+%d", b->gain);
		look_text(u, v - 70 - b->tick / 2, s, LOOK_GOLD, SEA, TEXT_CENTER);
	}
}

static void floats(const DenGame *g, int x, int y) {
	const DenBounce *b = &g->bounce;
	aquarium(g, x, y);
	for (int i = 0; i < FLOATS; ++i) {
		int u = x + 53 + i * 12;
		oval(u, y + 26, 5, 4, SEA);
		oval(u, y + 25, 4, 3, i < g->hits ? LOOK_GOLD : LOOK_EDGE);
		if (i >= g->hits) oval(u, y + 25, 2, 1, SEA);
	}
	for (int i = 0; i < b->lives; ++i)
		sprite_draw_frame(sprite_get(SPR_ATTACK, BN6_BATTLE_ROLL), 4, 0, x + 18 + i * 15, y + 32, false, 0, FX_HALF);
	if (b->mode == HOP_READY || b->mode == HOP_LIFT) ring(x + b->from, y + 142, 18, false);
	int u = x + b->target;
	ring(u, y + 139, b->radius, true);
	if (b->mode != HOP_HIT && b->mode != HOP_MISS && !g->finish) {
		int h = abs(g->time % 28 - 14) / 3;
		look_vertical_arrow(u - 4, y + 116 + h, true);
		if (b->sway) fill_rect(x + b->center - b->sway, y + 151, b->sway * 2 + 1, 2, FOAM);
	}
	diver(g, x, y);
}

void den_trip_picture(const DenGame *g, int x, int y) {
	if (g->ai == LUNCH) kitchen(g, x, y);
	else floats(g, x, y);
}

void den_trip_keepsakes(int x, int y, int dy) {
	if (profile.keepsakes & 32) {
		/* A blossom from the Judge Tree, small enough to float
		 * between the crystal and the toy. */
		int u = x - 26, v = y - 5 - dy;
		oval(u - 3, v, 3, 2, CHERRY);
		oval(u + 3, v, 3, 2, CHERRY);
		oval(u, v - 3, 2, 3, LOOK_ORANGE);
		oval(u, v + 3, 2, 3, LOOK_ORANGE);
		oval(u, v, 2, 2, CREAM);
	}
	if (profile.keepsakes & 64) {
		oval(x + 4, y + 2 + dy, 7, 4, LOOK_PAGE);
		oval(x + 4, y + 1 + dy, 3, 2, LOOK_GOLD);
	}
	if (profile.keepsakes & 128) ring(x + 49, y + 6 - dy, 10, false);
}
