/* Sky's dark over the picture (blackout.h; docs/game/field-games.md, Lights
 * out): black but for the light MegaMan carries and whatever shines by
 * itself. BN6 draws its own as one circle round MegaMan, and this one has a
 * light for each lantern, battery and pad, so it is put into the frame,
 * under the text, the HP and BN6's own gauge of it (area_picture.c). */
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "area_parts.h"
#include "blackout.h"
#include "bn6.h"
#include "bn6_fields.h"
#include "director_see.h"
#include "director_state.h"
#include "emu.h"
#include "map_label.h"
#include "net.h"

#define GBA_BG1HOFS 0x04000014u
#define GBA_BG1VOFS 0x04000016u
#define GBA_MOSAIC  0x0400004Cu

enum { DARK, EDGE, LIT };                      /* a pixel's light */
enum { RIM = 4, GROWS = 2, CHEST = 11 };       /* the edge's width; how fast MegaMan's light changes, in pixels a frame; its middle over his feet */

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
	int to = blackout_reach(), eye[3] = { seen.px, seen.py, bn6_player_z() };
	/* (MegaMan's by the camera BN6 has now. The floor in the picture is a
	 * frame behind both, so whatever stands on it goes by the scroll it was drawn with.) */
	map_label_camera(eye);
	map_label_floor(seen.px, seen.py, bn6_player_z(), eye, &dark.x, &dark.y);
	dark.y -= CHEST;
	dark.u = unwrap(emu_read16(GBA_BG1HOFS), eye[0] + eye[1]);
	dark.v = unwrap(emu_read16(GBA_BG1VOFS), (eye[1] - eye[0]) / 2 - eye[2]);
	if (!dark.reach || abs(to - dark.reach) <= GROWS) dark.reach = to;
	else dark.reach += to > dark.reach ? GROWS : -GROWS;
	dark.n = blackout_lamps(dark.lamp);
	/* (into a battle or through a pad BN6 breaks its picture up and fades it to white: the dark goes with it) */
	int gone = emu_read16(BN6_FADE_LEVEL);
	dark.fades = gone > 0;
	dark.white = emu_read16(BN6_FADE_TO) != BN6_FADE_WHITE ? 0 : gone > 256 ? 256 : gone;
	dark.block = (emu_read8(GBA_MOSAIC) & 15) + 1;
	dark.chat = seen.chat;
	area_world_see();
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

void area_dark_draw(uint8_t *hud) {
	if (!dark.on) return;
	PictureInk *px = emu_picture_inks();
	area_world_find(dark.chat, dark.fades);
	/* (a picture that fades to white has a dark as white as the rest) */
	const uint32_t veil = 0x010101u * (uint32_t)(255 * dark.white / 256), half = 0x010101u * (uint32_t)(127 * dark.white / 256);
	for (int y = 0; y < EMU_H; ++y) {
		uint8_t row[EMU_W], over[EMU_W];
		memset(row, DARK, sizeof row);
		int of = y - y % dark.block;
		shine(row, of, dark.x, dark.y, dark.reach);
		for (int i = 0; i < dark.n; ++i) {
			const Lamp *l = &dark.lamp[i];
			shine(row, of, EMU_W / 2 + l->x + l->y - dark.u + l->aside, EMU_H / 2 + (l->y - l->x) / 2 - l->z - dark.v - l->up, l->reach);
		}
		for (int x = 0; dark.block > 1 && x < EMU_W; ++x) row[x] = row[x - x % dark.block];
		area_world_row(y, 0, EMU_W, over);
		for (int x = 0, at = y * EMU_W; x < EMU_W; ++x, ++at) {
			if (row[x] == LIT || over[x]) continue;
			px[at] = picture_ink((px[at] & 0xFF000000u) | (row[x] == EDGE ? (picture_colour(px[at]) >> 1 & 0x7F7F7Fu) + half : veil));
			/* (voxel mode's world has no half: every other pixel of the edge) */
			if (hud && (row[x] == DARK || ((x ^ y) & 1))) hud[at] = 1;
		}
	}
}
