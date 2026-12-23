/* Sky's dark over the picture (blackout.h; docs/game/field-games.md, Lights
 * out): black but for the light MegaMan carries and whatever shines by
 * itself. BN6 draws its own as one circle round MegaMan, and this one has a
 * light for each lantern, battery and pad, so it is put into the frame,
 * under the text, the HP and BN6's own gauge of it, a bulb and five cells. */
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "area_parts.h"
#include "blackout.h"
#include "bn6.h"
#include "bn6_fields.h"
#include "chat_box.h"
#include "director_see.h"
#include "director_state.h"
#include "emu.h"
#include "net.h"

#define GBA_BG1HOFS 0x04000014u
#define GBA_BG1VOFS 0x04000016u
#define GBA_MOSAIC  0x0400004Cu

enum { DARK, EDGE, LIT };                      /* a pixel's light */
enum { RIM = 4, GROWS = 2, CHEST = 9 };        /* the edge's width; how fast MegaMan's light changes, in pixels a frame; its middle over his feet */
enum { INK = 0x0C63 };                         /* the gauge's outline (picture_five_bits) */

/* as the last frame left it, for the drawing: it reads nothing of the game's */
static struct {
	Lamp lamp[BLACKOUT_LAMPS];
	int n;
	int u, v;        /* the camera's place */
	int x, y;        /* MegaMan's light on the screen, */
	int reach;       /* ... as wide as it is by now */
	int white;       /* BN6's fade to white, 0 to 256, */
	int block;       /* ... and the size of its blocks */
	bool on, chat, fades;
} dark;
static int power, since;   /* the power as it was last seen, and the frames since it changed */

void area_dark_begin(void) {
	power = -1;
	dark.reach = 0;
	dark.on = false;
}

int area_dark_since(void) { return power == blackout_power() ? since : -1; }

/* A change of the power as BN6's class has it: there and gone twice before
 * it stays, `settled` where the light is as it will be */
static const uint8_t turns[] = { 0, 4, 8, 12, 42 };

bool area_dark_turns(int frame) {
	for (int i = 0; i < (int)sizeof turns; ++i) if (turns[i] == frame) return true;
	return false;
}

static bool settled(void) {
	int n = 0;
	for (int i = 0; i < (int)sizeof turns; ++i) n += since >= turns[i];
	return n & 1;
}

/* A value of 0 to 255 brought within half a turn of `near` */
static int unwrap(int v, int near) { return near + ((v - near) % 256 + 256 + 128) % 256 - 128; }

static void see_lights(void) {
	int px = seen.px, py = seen.py, pz = bn6_player_z(), to = blackout_reach();
	dark.u = unwrap(emu_read16(GBA_BG1HOFS), px + py);
	dark.v = unwrap(emu_read16(GBA_BG1VOFS), (py - px) / 2 - pz);
	dark.x = EMU_W / 2 + px + py - dark.u;
	dark.y = EMU_H / 2 + (py - px) / 2 - pz - dark.v - CHEST;
	if (!dark.reach || abs(to - dark.reach) <= GROWS) dark.reach = to;
	else dark.reach += to > dark.reach ? GROWS : -GROWS;
	dark.n = blackout_lamps(dark.lamp);
	/* (into a battle or through a pad BN6 breaks its picture up and fades it to white: the dark goes with it) */
	int gone = emu_read16(BN6_FADE_LEVEL);
	dark.fades = gone > 0;
	dark.white = emu_read16(BN6_FADE_TO) != BN6_FADE_WHITE ? 0 : gone > 256 ? 256 : gone;
	dark.block = (emu_read8(GBA_MOSAIC) & 15) + 1;
	dark.chat = seen.chat;
}

/* Whether the picture has the layer's floor in it: the map, the PET's menu
 * over it, or the way from it into a battle */
static bool floor_shown(void) {
	int sub = emu_read8(BN6_GAMESTATE);
	return seen.on_map || (main_mode() == BN6_MODE_GAME && (sub == BN6_SUB_PET || sub == BN6_SUB_BATTLE_INIT));
}

void area_dark_see(void) {
	dark.on = false;
	if (!D.active || D.town || layer.game.kind != GAME_BLACKOUT || !floor_shown()) return;
	int now = blackout_power();
	since = power < 0 ? 99 : power != now ? 0 : since < 99 ? since + 1 : since;
	power = now;
	dark.on = now == BLACKOUT_OUT ? settled() && blackout_dark() : now == BLACKOUT_BACK && !settled();
	if (dark.on) see_lights();
	dark.on = dark.on && !D.map_shown;
}

/* A light `reach` wide about (x, y), over row `at` of the picture */
static void shine(uint8_t *row, int at, int x, int y, int reach) {
	int off = at - y;
	for (int k = EDGE; k <= LIT; ++k) {
		int r = k == EDGE ? reach : reach - RIM, in = r * r - off * off;
		if (r <= 0 || in <= 0) return;
		int w = (int)sqrtf((float)in);
		for (int i = x - w < 0 ? 0 : x - w; i < x + w && i < EMU_W; ++i)
			if (row[i] < k) row[i] = (uint8_t)k;
	}
}

/* BN6's gauge in the other corner: a row's first pixel and its last from
 * GAUGE_Y on, and whether the picture has it (it goes with the HP while a
 * scene or a box is up) */
enum { GAUGE_Y = 2, GAUGE_ROWS = 22 };
static const uint8_t gauge[GAUGE_ROWS][2] = {
	{ 181, 184 }, { 179, 186 }, { 177, 188 }, { 177, 188 }, { 176, 189 }, { 176, 189 }, { 175, 190 }, { 175, 190 },
	{ 175, 234 }, { 175, 234 }, { 176, 237 }, { 176, 237 }, { 177, 237 }, { 177, 237 }, { 179, 237 }, { 179, 237 },
	{ 179, 237 }, { 179, 237 }, { 179, 237 }, { 179, 237 }, { 180, 234 }, { 181, 234 },
};

static bool gauge_shown(const uint32_t *v) {
	static const uint8_t ink[4][2] = { { 182, 2 }, { 210, 10 }, { 237, 16 }, { 210, 23 } };
	for (int i = 0; i < 4; ++i) if (picture_five_bits(v[ink[i][1] * EMU_W + ink[i][0]]) != INK) return false;
	return true;
}

static bool on_gauge(int x, int y) {
	return (unsigned)(y - GAUGE_Y) < GAUGE_ROWS && x >= gauge[y - GAUGE_Y][0] && x <= gauge[y - GAUGE_Y][1];
}

/* A pixel of the world as dark as `light` leaves it, under BN6's fade */
static uint32_t dimmed(uint32_t c, int light) {
	uint32_t out = c & 0xFF000000u;
	for (int k = 0; k < 24; k += 8) {
		int from = light == EDGE ? (int)(c >> k & 255) / 2 : 0;
		out |= (uint32_t)(from + (light == EDGE ? 127 : 255) * dark.white / 256) << k;
	}
	return out;
}

void area_dark_draw(uint32_t *px, const uint32_t *tags, uint8_t *hud) {
	if (!dark.on) return;
	chat_box_find(tags, dark.chat);
	bool gauged = dark.fades || gauge_shown(tags);
	for (int y = 0; y < EMU_H; ++y) {
		uint8_t row[EMU_W];
		memset(row, DARK, sizeof row);
		int of = y - y % dark.block;
		shine(row, of, dark.x, dark.y, dark.reach);
		for (int i = 0; i < dark.n; ++i) {
			const Lamp *l = &dark.lamp[i];
			shine(row, of, EMU_W / 2 + l->x + l->y - dark.u + l->aside, EMU_H / 2 + (l->y - l->x) / 2 - l->z - dark.v - l->up, l->reach);
		}
		bool boxed = chat_box_row(y);
		for (int x = 0; x < EMU_W; ++x) {
			int at = y * EMU_W + x, light = row[x - x % dark.block];
			if (light == LIT || !area_world_at(tags[at], x, y) || (gauged && on_gauge(x, y)) || (boxed && chat_box_has(tags[at], x, y))) continue;
			px[at] = dimmed(px[at], light);
			/* (voxel mode's world has no half: every other pixel of the edge) */
			if (hud && (light == DARK || ((x ^ y) & 1))) hud[at] = 1;
		}
	}
}
