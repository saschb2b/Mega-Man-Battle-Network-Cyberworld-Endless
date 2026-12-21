/* A warning before the floor breaks, or a turn to plan a Wind chip.
 * The same battlefield has a very different pace with each partner. */
#include "cafe_game.h"
#include "bn6.h"
#include "bn6_expression.h"
#include "rom.h"
#include "bn6_families.h"
#include "chatbox.h"
#include "friend_words.h"
#include "gfx.h"
#include "second_art.h"
#include "pet_look.h"

/* GutsMan's home crowd. Spotlights swing past the ropes, then
 * light the floor at contact. Leave the safe lane dead steady. */
static void ringside(int x, int y, int tick, int t) {
	int swing = tick % 180;
	if (swing > 90) swing = 180 - swing;
	fill_rect(x, y, 240, 160, rgba(38, 6, 43, 160));
	SDL_Rect beam[80];
	for (int k = 0; k < 40; ++k) {
		int d = 10 + k * (34 + swing) / 40;
		beam[2 * k] = (SDL_Rect){ x + d, y + k * 2, 8 + k, 2 };
		beam[2 * k + 1] = (SDL_Rect){ x + 224 - d - k, y + k * 2, 8 + k, 2 };
	}
	fill_rects(beam, 80, rgba(243, 181, 91, 48));
	if (t >= SLAM && t < SLAM + 6) fill_rect(x, y, 240, 160, rgba(255, 202, 76, 20 * (SLAM + 6 - t)));
	for (int k = 0; k < 3; ++k) {
		int v = y + 50 + k * 11;
		SDL_Rect fans[32];
		for (int j = 0; j < 32; ++j) {
			int up = ((tick / 7 + j * 7 + k) % 8) * 3 / 5;
			fans[j] = (SDL_Rect){ x + 8 * j + k * 3 - 10, v + 4 - up, 2, 4 };
		}
		fill_rects(fans, 32, k == 1 ? LOOK_EDGE : LOOK_PANEL_GOLD);
		fill_rect(x, v + 8, 240, 3, LOOK_EXIT);
		fill_rect(x, v + 8, 240, 1, k == 1 ? LOOK_METAL_HI : rgba(227, 58, 54, 255));
	}
}

static void quake_field(int x, int y, int safe, int t) {
	fill_rect(x, y + 80, 240, 78, LOOK_EXIT);
	fill_rect(x, y + 154, 240, 2, LOOK_ORANGE);
	for (int r = 0; r < 3; ++r) {
		int kick = r != safe && t >= SLAM && t < SLAM + 8 ? (SLAM + 8 - t) / 2 : 0;
		for (int i = 0; i < 6; ++i) {
			int type = r == safe ? BN6_PANEL_PLAIN : BN6_PANEL_CRACKED;
			cafe_panel(x + i * 40, y + 81 + r * 24 - kick, type, i >= 3, r);
		}
	}
}

/* One ringside lamp per blow. Score it when the shockwave reaches MegaMan. */
static void lights(const CafeGame *g, int x, int y) {
	int done = g->turn + (!g->finish && g->age >= HIT);
	for (int i = 0; i < WAVES; ++i) {
		int u = x + 6 + 20 * i;
		bool hit = g->quake.hits & (1u << i);
		bool live = i == done;
		SDL_Color fill = hit ? rgba(201, 49, 56, 255) : i < done ? LOOK_GREEN_LO : live ? LOOK_ORANGE : LOOK_NAVY_LO;
		look_tag(u, y + 4, 17, 14, "", fill);
		if (i >= done) {
			const char *const number[] = { "1", "2", "3", "4", "5" };
			cafe_caption(u + 8, y + 8, number[i], live);
		} else {
			for (int j = 0; j < 7; ++j) {
				if (hit) fill_rect(u + 5 + j, y + 7 + j, 2, 2, LOOK_TEXT);
				else if (j < 4) fill_rect(u + 3 + j, y + 10 + j, 2, 2, LOOK_TEXT);
				fill_rect(u + 5 + j, y + 13 - j, 2, 2, LOOK_TEXT);
			}
		}
	}
}

/* In Gregar alone GutsMan runs a punch machine from the big screen. */
static void booth(const CafeGame *g, int x, int y, int t) {
	int height = t < SLAM - 4 ? t * 32 / (SLAM - 4) : t < SLAM ? (SLAM - t) * 8 : 0;
	int bounce = t >= SLAM && t < SLAM + 8 ? (SLAM + 8 - t) / 2 : 0;
	for (int i = 0; i < 2; ++i) {
		int u = x + 157 + 55 * i;
		fill_rect(u, y + 100, 13, 26, LOOK_EXIT);
		fill_rect(u + 2, y + 100, 9, 24, LOOK_METAL_LO);
		fill_rect(u + 2, y + 100, 3, 24, LOOK_METAL_HI);
	}
	look_tag(x + 164, y + 104, 67, 14, "GUTSMAN", LOOK_NAVY_LO);
	look_box(x + 143, y + 3, 92, 103, LOOK_NAVY);
	Anim face = { .spr = sprite_get(SPR_MUGSHOT, g->face) };
	sprite_draw_scaled(&face, x + 189, y + 54 + bounce, 2, false, 255);
	Anim fist = { .spr = sprite_get(SPR_ATTACK, 98) };
	sprite_draw_scaled(&fist, x + 138, y + 134 - height, 1, true, 255);
}

/* BN4's hammer windup uses the same ankle pivot as its recovery.
 * Follow through before the next punch. The gloved hand meets the
 * leading edge of the two shock waves at SLAM. */
static void hammer(const CafeGame *g, int x, int y, int t) {
	const XRom *z = &XR[XROM_BN4_RED_SUN_US];
	Sprite *s = z->data ? sprite_get_rom(z->data, z->layout->sprite_lists, SPR_NAVI, 2) : NULL;
	if (sprite_frame_count(s, 6) < 6) { booth(g, x, y, t); return; }
	Anim body = { .spr = s };
	int u = x + 171, v = y + 125;
	if (g->finish) {
		body.anim = g->quake.strikes ? 5 : 2;
		body.frame = g->quake.strikes ? 2 : 0;
		if (!g->quake.strikes) u -= 10;
		v -= g->tick / 7 % 3;
	} else if (t && t < SLAM + 23) {
		body.anim = 6;
		body.frame = t < 8 ? 0 : t < 15 ? 1 : t < SLAM - 3 ? 2 : t < SLAM ? 3 : t < SLAM + 6 ? 4 : 5;
		if (t < 15) {
			u -= t < 8 ? 24 : (16 - t) * 3;
			v += t * (15 - t) / 11;
		}
		if (t >= SLAM - 3 && t < SLAM + 2) {
			Anim echo = { .spr = s, .anim = 6, .frame = t < SLAM ? 2 : 3 };
			sprite_draw_scaled(&echo, u + 2, v - 3, 2, true, 91);
		}
		if (t >= SLAM && t < SLAM + 10) v += (SLAM + 10 - t) / 2;
	} else v += g->tick / 14 % 2;
	sprite_draw_scaled(&body, u, v, 2, true, 255);
}

static void shock(int x, int y, int t) {
	Sprite *s = sprite_get(SPR_EFFECT, 8);
	int n = sprite_frame_count(s, 0);
	if (n) sprite_draw_frame(s, 0, t % n, x, y, true, 0, 0);
	cafe_burst(x + 5, y, t % 18, false);
}

static void rows(const CafeGame *g, int x, int y) {
	if (cafe_can_shift(g->lane, -1, 3)) look_vertical_arrow(x, y - 19, false);
	if (cafe_can_shift(g->lane, 1, 3)) look_vertical_arrow(x, y - 2, true);
}

static void shout(const CafeGame *g, int x, int y, int t) {
	if (!t) { cafe_title(x + 55, y + 25, "Guts Quake"); return; }
	const char *s = g->finish ? (g->quake.strikes ? "OUCH!" : "CLEAN!") :
		t < SLAM ? "GUTS..." : t < HIT ? "BAM!!" : g->quake.hits & (1u << g->turn) ? "HIT!" : "DODGE!";
	int dy = t >= SLAM && t < SLAM + 7 ? (SLAM + 7 - t) / 2 : 0;
	text_draw_scaled(x + 56, y + 25 + dy, s, LOOK_EXIT, TEXT_CENTER, 2);
	text_draw_scaled(x + 55, y + 23 + dy, s, t < SLAM ? LOOK_PANEL_GOLD : LOOK_TEXT, TEXT_CENTER, 2);
}

void quake_draw(const CafeGame *g, int x, int y) {
	int safe = g->quake.safe;
	int t = g->finish ? QUAKE : g->age;
	bool hit = !g->finish && t >= HIT && (g->quake.hits & (1u << g->turn));
	ringside(x, y, g->tick, t);
	quake_field(x, y, safe, t);
	int v = y + 97 + safe * 24;
	look_corners(x + 40, v - 16, 40, 23);
	for (int i = 0; i < 3; ++i) look_arrow(x + 9 + 9 * i + g->tick / 4 % 5, v - 5, true);
	hammer(g, x, y, t);
	if (t >= SLAM && t < QUAKE) {
		int u = x + 60 + (HIT - t) * 2;
		for (int i = 0; i < 3; ++i)
			if (i != safe) shock(u, y + 97 + i * 24, t - SLAM);
		Sprite *spark = sprite_get(SPR_HIT, BN6_FX_SPARKLE);
		int count = sprite_frame_count(spark, 8);
		if (count && t < SLAM + 14)
			sprite_draw_frame(spark, 8, (t - SLAM) * count / 14, x + 98, y + 136, false, 0, 0);
		cafe_burst(x + 98, y + 136, t - SLAM, false);
	}
	int feet = y + 97 + g->lane * 24;
	if (hit) {
		cafe_mega(x + 60, feet, 1, (t - HIT) / 2, false);
		cafe_burst(x + 61, feet - 12, t - HIT, false);
	} else if (g->quake.step) cafe_mega(x + 60, feet, 4, (6 - g->quake.step) / 2, false);
	else cafe_mega(x + 60, feet, 0, 0, false);
	lights(g, x, y);
	shout(g, x, y, t);
	if (!t) cafe_action(x + 57, y + 49, "START");
	if (!g->finish && !g->quake.step && !hit) rows(g, x + 84, feet);
}

static void tank(int x, int y, int tick, bool drive) {
	Sprite *s = sprite_get(SPR_VIRUS, 7);
	if (!s) return;
	int pose = drive ? BN6_CATACK_DRIVE : 0;
	int count = sprite_frame_count(s, pose);
	if (count) sprite_draw_frame(s, pose, tick / 5 % count, x, y, true, 0, 0);
}

static void cleared(int x, int y, int t) {
	int u = x + 215;
	look_tag(u - 21, y - 12, 42, 14, "CLEAR", LOOK_GREEN_LO);
	Sprite *s = sprite_get(SPR_HIT, BN6_FX_SPARKLE);
	int count = sprite_frame_count(s, 8);
	for (int i = 0; i < 4; ++i) {
		int d = (t + i * 19) % 70;
		if (d < 21 && count) sprite_draw_frame(s, 8, d * count / 21, x + 60 + i * 40, y - 3, false, 0, 0);
	}
}

/* Three separate sky bridges. The gold runner follows the row
 * MegaMan is aiming down. Each untouched Catack travels toward red. */
static void bridge(const CafeGame *g, int x, int y, int row) {
	bool clear = g->patrol.at[row] > BAYS;
	bool selected = !clear && g->lane == row && !g->finish;
	bool danger = g->patrol.at[row] <= 1;
	SDL_Color trim = clear ? LOOK_GREEN_HI : selected ? LOOK_GOLD : LOOK_EDGE;
	fill_rect(x, y + 6, 240, 6, LOOK_EXIT);
	fill_rect(x, y + 8, 240, 2, trim);
	for (int c = 0; c <= BAYS; ++c) {
		int u = x + 40 * c;
		if (!clear || !c) cafe_panel(u, y - 17, BN6_PANEL_PLAIN, c != 0, row);
		fill_rect(u + 1, y + 7, 3, 4, LOOK_SLOT_EDGE);
		if (selected) fill_rect(u + 4 + (g->tick / 2 % 24), y + 8, 12, 1, LOOK_TEXT);
	}
	if (clear) cleared(x, y, g->tick + 17 * row);
	if (danger) {
		look_corners(x, y - 17, 40, 24);
		cafe_caption(x + 9, y - 8, "!", true);
	}
	if (selected && !g->age) {
		int a = g->patrol.at[row];
		look_corners(x + 40 * a, y - 28, 40, 35);
		for (int j = a + 1; j <= BAYS && j <= a + 3; ++j)
			look_arrow(x + 40 * j + 12 + g->tick / 4 % 7, y - 10, true);
	}
}

/* Glide calls the threatened gate and sends his own Wind chip.
 * His portrait settles between calls, even if the player takes
 * the afternoon to plan the next gust. */
static enum WindCall report(const CafeGame *g) {
	if (g->finish) return g->finish == WON ? WIND_WIN : WIND_LOSS;
	if (g->age) return WIND_GUST;
	int left = 0;
	for (int i = 0; i < 3; ++i) {
		if (g->patrol.at[i] == 1) return g->lane == i ? WIND_CAUTION : WIND_HIGH + i;
		if (g->patrol.at[i] <= BAYS) ++left;
	}
	if (left == 1) return WIND_LAST;
	if (g->patrol.at[g->lane] > BAYS) return WIND_CLEAR;
	return g->patrol.to[0] ? WIND_STEADY : WIND_READY;
}

static void glide_portrait(const CafeGame *g, int x, int y) {
	bool speaking = g->tick < 36 || g->age || g->turn;
	int t = g->age;
	int lift = g->finish == WON && t < 18 ? t * (18 - t) / 30 : 0;
	int jolt = g->finish == MISSED && t < 16 ? 2 * (t / 2 % 2) - 1 : 0;
	look_box(x + 3, y + 1, 38, 43, LOOK_NAVY);
	Sprite *face = sprite_get(SPR_MUGSHOT, g->face);
	int count = sprite_frame_count(face, 1);
	Anim glide = { .spr = face };
	if (speaking && count) {
		glide.anim = 1;
		glide.frame = g->tick / 5 % count;
	}
	/* Lean into the call as the chip activates. A breach catches
	 * him by surprise. Between calls he waits for MegaMan. */
	int lean = !g->finish && t ? t * (GUST - t) / 52 : 0;
	int nod = g->turn > 14 && g->turn < 30 ? (g->turn - 14) * (30 - g->turn) / 32 : 0;
	anim_portrait(&glide, x + 22 + jolt + lean, y + 22 - lift + nod, 36 + lean * 2, 0, 255);
	if (g->finish == MISSED && t < 18) {
		Sprite *burst = sprite_get(SPR_HIT, BN6_FX_BURST);
		if (burst) sprite_draw_frame(burst, 0, t / 2, x + 47, y + 14, false, 0, FX_HALF);
	}
}

static void navigator(const CafeGame *g, int x, int y) {
	enum WindCall call = report(g);
	const char *words = friend_wind(call);
	fill_rect(x, y, 240, 45, LOOK_NAVY_LO);
	fill_rect(x, y + 44, 240, 2, LOOK_GOLD);
	cafe_title(x + 110, y + 2, "Wind Patrol");
	glide_portrait(g, x, y);
	chatbox_bubble(x + 43, y + 20, 131, 23);
	chatbox_text(x + 108 - chatbox_text_width(words) / 2, y + 25, words, -1);
	int chip = x + 176;
	int v = y - 1;
	look_box(chip, v, 62, 54, LOOK_EXIT);
	second_chip_art(129, chip + 3, v + 3, 1);
	if (call == WIND_GUST) {
		int scan = v + 3 + g->age * 45 / GUST;
		fill_rect(chip + 3, scan, 56, 3, LOOK_EDGE_HI);
		fill_rect(chip + 3, scan + 1, 56, 1, LOOK_TEXT);
	}
}

/* BN6's Wind chip particle (BN6_GUST_INIT). Begin with a short
 * windup so the gust connects before the Catack leaves its tile. */
enum { WINDUP = 6 };

static void gust(int x, int y, int t, int distance) {
	Sprite *s = sprite_get(SPR_ATTACK, 0x2E);
	int n = sprite_frame_count(s, 0);
	if (!n) return;
	for (int i = 0; i < 4; ++i) {
		int d = t - i * 3;
		if (d < 1) break;
		int u = d < WINDUP ? 34 + (distance - 20 - 34) * d / WINDUP :
			distance - 20 + (d - WINDUP) * 120 / (GUST - WINDUP);
		sprite_draw_frame(s, 0, d % n, x + u, y - 4 + (i % 3 - 1) * 4, false, 0, i ? FX_GHOST : 0);
	}
}

static void attacker(const CafeGame *g, int x, int y, int row, int t) {
	int pos = g->patrol.at[row];
	if (pos > BAYS) return;
	int u = 20 + 40 * pos;
	bool hit = g->lane == row;
	if (t && hit) gust(x, y, t, u);
	int motion = t > WINDUP ? t - WINDUP : 0;
	int hop = hit ? motion * (GUST - WINDUP - motion) / (row ? 20 : 34) : 0;
	if (hit) u += motion * 120 / (GUST - WINDUP);
	else if (t) u -= 40 * t / GUST;
	if (!t && !g->finish && !hit && g->patrol.at[g->lane] <= BAYS) look_arrow(x + u - 31 - g->tick / 6 % 3, y - 7, false);
	tank(x + u, y - hop, g->tick, t != 0);
	if (!t && !g->finish && hit) cafe_key(x + u, y + 2, true);
}

void patrol_draw(const CafeGame *g, int x, int y) {
	int t = g->finish ? 0 : g->age;
	navigator(g, x, y);
	for (int i = 0; i < 3; ++i) {
		int v = y + 84 + i * 32;
		bridge(g, x, v, i);
		if (i == g->lane) {
			if (g->finish == MISSED) cafe_mega(x + 23, v + 3, 1, g->age / 5, false);
			else if (g->turn < 0) cafe_mega(x + 20, v, 4, (6 + g->turn) / 2, false);
			else cafe_mega(x + 20, v + (t ? 3 : 0), t ? 12 : 0, t / 6, false);
		}
		attacker(g, x, v, i, t);
	}
	if (!t && !g->finish && g->turn >= 0) rows(g, x + 36, y + 84 + g->lane * 32);
	if (g->finish == WON) {
		cafe_burst(x + 50, y + 93, g->age, false);
		cafe_burst(x + 129, y + 141, g->age - 7, false);
	}
}
