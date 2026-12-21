/* A warning before the floor breaks, or a turn to plan a Wind chip.
 * The same battlefield has a very different pace with each partner. */
#include "cafe_game.h"
#include "bn6.h"
#include "rom.h"
#include "bn6_families.h"
#include "gfx.h"
#include "pet_look.h"

static void field(int x, int y, int safe) {
	for (int r = 0; r < 3; ++r)
		for (int i = 0; i < 6; ++i) {
			int type = safe < 0 || r == safe ? BN6_PANEL_PLAIN : BN6_PANEL_CRACKED;
			cafe_panel(x + i * 40, y + 64 + r * 24, type, i >= (safe < 0 ? 1 : 3), r);
		}
}

/* BN4's list 2, GutsMan. On Gregar alone he calls the moves
 * from the PET. The shockwaves and their timing are identical. */
static void hammer(const CafeGame *g, int x, int y, int t) {
	const XRom *z = &XR[XROM_BN4_RED_SUN_US];
	Sprite *s = z->data ? sprite_get_rom(z->data, z->layout->sprite_lists, SPR_NAVI, 2) : NULL;
	if (!s) {
		cafe_call(g->face, x + 213, y + 31, g->tick);
		if (t && t < SLAM) cafe_caption(x + 190, y + 95, "GUTS...", true);
		else if (t >= SLAM && t < HIT) cafe_caption(x + 190, y + 95, "HAMMER!", true);
		return;
	}
	int frame = t < 10 ? 0 : t < 17 ? 1 : t < SLAM - 3 ? 2 : t < SLAM ? 3 : t < SLAM + 6 ? 4 : 5;
	if (t && t < SLAM + 18) sprite_draw_frame(s, 6, frame, x + 193, y + 101, true, 0, 0);
	else sprite_draw_frame(s, 0, 0, x + 193, y + 101, true, 0, 0);
}

static void wave(int x, int y, int t) {
	Sprite *s = sprite_get(SPR_EFFECT, 8);
	int n = sprite_frame_count(s, 0);
	if (n) sprite_draw_frame(s, 0, t % n, x, y, true, 0, 0);
	cafe_burst(x + 5, y, t % 18, false);
}

void quake_draw(const CafeGame *g, int x, int y) {
	int safe = g->quake.safe, tick = g->tick;
	int t = g->finish ? QUAKE : g->age;
	int v = y + 80 + safe * 24;
	field(x, y, safe);
	look_corners(x + 40, v - 16, 40, 23);
	for (int i = 0; i < 3; ++i) look_arrow(x + 9 + 9 * i + tick / 4 % 5, v - 5, true);
	hammer(g, x, y, t);
	int feet = y + 80 + g->lane * 24;
	bool hit = t >= HIT && t < QUAKE && g->quake.hit;
	if (hit) cafe_mega(x + 60, feet, 1, (t - HIT) / 2, false);
	else if (g->quake.step) cafe_mega(x + 60, feet, 4, (6 - g->quake.step) / 2, false);
	else cafe_mega(x + 60, feet, 0, 0, false);
	if (t >= SLAM && t < QUAKE) {
		int u = x + 60 + (HIT - t) * 3;
		for (int i = 0; i < 3; ++i)
			if (i != safe) wave(u, y + 80 + i * 24, t - SLAM);
		if (hit) cafe_burst(x + 61, feet - 12, t - HIT, false);
	}
	char score[32];
	snprintf(score, sizeof score, "WAVE %d/%d HITS %d", g->finish ? WAVES : g->turn + 1, WAVES, g->quake.strikes);
	cafe_title(x + 44, y + 4, "Guts Quake");
	cafe_caption(x + 147, y + 11, score, false);
	cafe_controls(x, y, t ? NULL : "START");
	cafe_caption(x + 119, y + 148, g->finish ? (g->quake.strikes ? "OUCH!" : "PERFECT!") : "UP/DOWN TO SAFE ROW", true);
}

static void tank(int x, int y, int tick, bool drive) {
	Sprite *s = sprite_get(SPR_VIRUS, 7);
	if (!s) return;
	int pose = drive ? BN6_CATACK_DRIVE : 0;
	int count = sprite_frame_count(s, pose);
	if (count) sprite_draw_frame(s, pose, tick / 5 % count, x, y, true, 0, 0);
}

static void gust(int x, int y, int tick) {
	Sprite *s = sprite_get(SPR_EFFECT, 0x43);
	int n = sprite_frame_count(s, 0);
	if (n) sprite_draw_frame(s, 0, tick % n, x + 7 * tick, y + 4, false, 0, FX_HALF);
}

void patrol_draw(const CafeGame *g, int x, int y) {
	int t = g->finish ? 0 : g->age;
	int v = y + 80 + 24 * g->lane;
	field(x, y, -1);
	look_corners(x + 2, v - 17, 36, 24);
	cafe_mega(x + 19, v, t ? 12 : 0, t / 6, false);
	cafe_call(g->face, x + 214, y + 30, g->tick);
	if (t) gust(x + 30, v - 6, t);
	for (int i = 0; i < 3; ++i) {
		int a = g->patrol.at[i], b = g->patrol.to[i];
		if (a > BAYS) continue;
		int u = x + 20 + 40 * a + t * (b - a) * 40 / GUST;
		int w = y + 80 + i * 24;
		if (g->lane == i && !t && a) look_arrow(u - 17, w - 5, true);
		tank(u, w, g->tick, t != 0);
	}
	cafe_title(x + 52, y + 4, "Wind Patrol");
	cafe_caption(x + 141, y + 10, "HOLD THE LINE", true);
	cafe_controls(x, y, "WIND");
	cafe_caption(x + 120, y + 148, g->finish ? (g->finish == WON ? "ALL CLEAR!" : "BREACH!") : "PUSH 3   OTHERS MOVE 1", false);
}
