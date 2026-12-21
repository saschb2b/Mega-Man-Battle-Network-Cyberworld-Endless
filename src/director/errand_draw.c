/* Two Cyber City errands. Put out the fire around the Bot or
 * remember the customer's order at AsterLand. */
#include "cafe_game.h"
#include "bn6.h"
#include "bn6_expression.h"
#include "chips.h"
#include "gfx.h"
#include "pet_look.h"
#include "second_art.h"

static void obstacles(const CafeGame *g, int x, int y, int row) {
	Sprite *flame = sprite_get(SPR_OBJECT, 0x0E);
	Sprite *block = sprite_get(SPR_EFFECT, BN6_DEBRIS_ART);
	int frames = flame ? sprite_frame_count(flame, 0) : 0;
	for (int c = 0; c < BAYS; ++c) {
		int i = row * BAYS + c;
		int u = x + 40 + c * 40, v = y + 80 + row * 24;
		if (crew_crate(c, row) && block) sprite_draw_frame(block, 0, 0, u, v, false, 0, FX_NO_SHADOW);
		if (!(g->crew.fire & (1u << i))) continue;
		if (frames && (i != g->crew.last || g->age < 16))
			sprite_draw_frame(flame, 0, (g->tick / 4 + i) % frames, u, v, false, 0, FX_NO_SHADOW | FX_HALF);
	}
}

/* A short tap sets the aim even if the fire blocks that step.
 * Show the same line of sight that the shot will use. */
static void aim(const CafeGame *g, int x, int y) {
	int dx = g->crew.dx, dy = g->crew.dy;
	int u = x + 40 + g->crew.col * 40, v = y + 80 + g->lane * 24;
	int target;
	int range = crew_ray(g, &target);
	for (int i = 1; i <= range; ++i) {
		u += dx * 40;
		v += dy * 24;
		if (i == range && target >= 0) look_corners(u - 19, v - 18, 38, 24);
		else if (dx) look_arrow(u, v - 4, dx > 0);
		else look_vertical_arrow(u, v - 6, dy > 0);
	}
}

static void water(const CafeGame *g, int x, int y) {
	int t = g->age, dx = g->crew.dx, dy = g->crew.dy;
	int length = g->crew.range * (dx ? 40 : 24);
	if (!length) { cafe_caption(x, y - 18, "BLOCKED", true); return; }
	Sprite *bubble = sprite_get(SPR_EFFECT, 0x78);
	Sprite *splash = sprite_get(SPR_EFFECT, 0x2C);
	Sprite *gun = sprite_get(SPR_ATTACK, 0x18);
	if (gun && dx && t < 14) sprite_draw_frame(gun, 0, 0, x + dx * 18, y - 25, dx < 0, 0, FX_HALF);
	for (int i = 0; i < 10; i += 2) {
		int k = t - i;
		if (k < 1 || k > 12) continue;
		/* Throw from the hand, including shots to the row above or below. */
		int start = dx < 0 ? -23 : 23;
		int u = x + start + (length * dx - start) * k / 12;
		int v = y - 23 + (length * dy + 17) * k / 12 - k * (12 - k) / 6;
		if (bubble) sprite_draw_frame(bubble, 0, 0, u, v, false, 0, FX_HALF);
	}
	if (t >= 12) {
		int n = sprite_frame_count(splash, 0);
		if (n) sprite_draw_frame(splash, 0, (t - 12) * n / 12, x + length * dx, y + length * dy, false, 0, FX_HALF);
		cafe_burst(x + length * dx, y + length * dy - 5, t - 11, true);
	}
}

void crew_draw(const CafeGame *g, int x, int y) {
	for (int j = 0; j < 3; ++j)
		for (int i = 0; i < BAYS; ++i)
			cafe_panel(x + 20 + i * 40, y + 64 + 24 * j, BN6_PANEL_PLAIN, i >= 2, j);
	int dx = g->crew.dx, dy = g->crew.dy;
	int u = x + 40 + g->crew.col * 40, v = y + 80 + g->lane * 24;
	cafe_call(g->face, x + 214, y + 30, g->tick);
	int saved = 3;
	for (int i = 0; i < 3; ++i) {
		obstacles(g, x, y, i);
		if (i != g->lane) continue;
		if (g->crew.step) cafe_mega(u, v, 4, (6 - g->crew.step) / 2, dx < 0);
		else if (g->age && !g->finish) cafe_mega(u, v, 12, 1, dx < 0);
		else cafe_mega(u, v, 0, 0, dx < 0);
	}
	for (unsigned f = g->crew.fire; f; f &= f - 1) --saved;
	if (!g->finish) {
		if (g->age) water(g, u, v);
		else aim(g, x, y);
	}
	char score[24];
	snprintf(score, sizeof score, "FIRES OUT %d/3", saved);
	cafe_title(x + 48, y + 4, "Fire Crew");
	cafe_caption(x + 139, y + 9, g->finish ? "BOT SAFE!" : score, true);
	cafe_controls(x, y, "SPRAY");
	cafe_caption(x + 121, y + 148, dx ? (dx > 0 ? "AIM RIGHT" : "AIM LEFT") : (dy > 0 ? "AIM DOWN" : "AIM UP"), false);
}

/* Only the catalog pictures and names are used. No chips change hands. */
static const int chips[SHELF] = { BN6_CHIP_CANNON, 0x50, 0x1C };

static void receipt(const CafeGame *g, int x, int y) {
	look_panel(x + 68, y + 24, 104, 35);
	for (int i = 0; i < SHELF; ++i) {
		int u = x + 82 + 30 * i;
		bool done = i < g->shop.packed;
		fill_rect(u - 2, y + 31, 20, 20, done ? LOOK_GREEN : LOOK_NAVY_LO);
		if (done || !g->shop.covered || g->finish) second_chip_icon(chips[g->shop.order[i]], u, y + 33);
		else cafe_caption(u + 8, y + 37, "?", true);
		if (i == g->shop.packed && g->shop.covered) look_corners(u - 4, y + 29, 24, 24);
	}
}

void shop_draw(const CafeGame *g, int x, int y) {
	cafe_title(x + 52, y + 4, "Rush Order");
	cafe_caption(x + 175, y + 9, g->shop.covered ? "PACK IN ORDER" : "REMEMBER THESE", true);
	cafe_actor(BN6_OW_MEGAMAN, 3, g->tick, x + 42, y + 60, 0);
	cafe_actor(g->face, 5, g->tick, x + 198, y + 60, 0);
	receipt(g, x, y);
	for (int i = 0; i < SHELF; ++i) {
		int u = x + 18 + i * 74;
		char name[16];
		chips_name(chips[i], name, sizeof name);
		look_panel(u - 6, y + 65, 68, 74);
		second_chip_art(chips[i], u, y + 71, 1);
		cafe_caption(u + 28, y + 124, name, i == g->shop.choice);
		if (i == g->shop.choice) look_corners(u - 5, y + 66, 66, 71);
	}
	if (g->age && !g->finish) {
		int u = x + 38 + 74 * g->shop.choice;
		int dest = x + 82 + 30 * g->shop.packed;
		second_chip_icon(chips[g->shop.choice], u + (dest - u) * g->age / PACK, y + 87 - 54 * g->age / PACK);
	}
	cafe_controls(x, y, g->shop.covered ? "PACK" : "COVER");
	cafe_caption(x + 126, y + 148, g->finish ? (g->finish == WON ? "ALL PACKED!" : "WRONG CHIP!") : "ASTERLAND", true);
}
