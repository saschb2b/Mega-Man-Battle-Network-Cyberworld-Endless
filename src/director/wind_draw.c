/* Wind Patrol. Three bridges to hold, a Wind chip and all the time in
 * the world to plan the next gust. */
#include "cafe_game.h"
#include "bn6.h"
#include "bn6_expression.h"
#include "bn6_families.h"
#include "chatbox.h"
#include "friend_words.h"
#include "gfx.h"
#include "pet_look.h"
#include "second_art.h"

static void rows(const CafeGame *g, int x, int y) {
	if (cafe_can_shift(g->lane, -1, 3)) look_vertical_arrow(x, y - 19, false);
	if (cafe_can_shift(g->lane, 1, 3)) look_vertical_arrow(x, y - 2, true);
}

static void tank(int x, int y, int tick, bool drive) {
	Sprite *s = sprite_get(SPR_VIRUS, 7);
	if (!s) return;
	int pose = drive ? BN6_CATACK_DRIVE : 0;
	int count = sprite_frame_count(s, pose);
	if (count) sprite_draw_frame(s, pose, tick / 5 % count, x, y, true, 0, 0);
}

/* The last sparkle runs out along the empty row, then the sky is still. */
static void cleared(int x, int y, int t) {
	int u = x + 215;
	look_tag(u - 21, y - 12, 42, 14, "CLEAR", LOOK_GREEN_LO);
	Sprite *s = sprite_get(SPR_HIT, BN6_FX_SPARKLE);
	int count = sprite_frame_count(s, 8);
	for (int i = 0; i < 4; ++i) {
		int d = t - i * 9;
		if (d >= 0 && d < 21 && count) sprite_draw_frame(s, 8, d * count / 21, x + 60 + i * 40, y - 3, false, 0, 0);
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
	if (clear) cleared(x, y, g->tick - g->patrol.gone[row]);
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
	int lift = g->finish == WON ? cafe_cheer(t) / 2 : 0;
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
			else if (g->finish) cafe_mega_cheer(x + 20, v, g->age, false);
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
