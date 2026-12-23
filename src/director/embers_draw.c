/* Robot Control's embers over the picture (firestorm.h's Embers,
 * docs/game/field-games.md, Behind the cube): BN6's own sparks, read out of
 * the player's ROM, flying where its effect flies them, up and to the side
 * the fire goes. BN6 draws them in the second tile layer, which holds our
 * floor's upper half, so they are put into the frame instead, over the
 * floor and whoever stands on it, under the text and the HP. */
#include "area_parts.h"
#include "bn6.h"
#include "bn6_field_games.h"
#include "bytes.h"
#include "director.h"
#include "director_state.h"
#include "emu.h"
#include "firestorm.h"
#include "gba_world.h"
#include "lean.h"
#include "rom.h"

#define GBA_BG1HOFS 0x04000014u
#define GBA_BG1VOFS 0x04000016u

enum { SPARKS = 32, TILE = 8, TILE_BYTES = 32, TILES = 6, LOOKS = 8, LOOK_FRAMES = 10 };
enum { FIRST = 0xD260 };          /* the screen entry of the first tile, the empty one */
enum { HP_W = 46, HP_H = 17 };    /* MegaMan's HP, in the corner */

/* as the last frame left them, for the drawing: it reads nothing of the game's */
static struct {
	Embers e;
	int u, v;
	int frame;
} air;

void area_embers_update(void) {
	air.e = firestorm_embers();
	if (emu_read8(BN6_CHATBOX) || D.map_shown) air.e.strength = 0;
	air.u = emu_read16(GBA_BG1HOFS);
	air.v = emu_read16(GBA_BG1VOFS);
	air.frame = D.frame;
}

/* Whether the frame shows the world at a pixel, by the core's layer tags
 * (emu_picture.c); a core without them has the HP's corner alone */
static bool world(int x, int y) {
#ifndef CW_GPSP
	unsigned of = emu_video()[y * EMU_W + x] >> 24;
	if ((of & 0x08) && !(of >> 4 & 3)) return false;
#endif
	return x >= HP_W || y >= HP_H;
}

static uint32_t mix(uint32_t under, uint32_t over, int strength) {
	uint32_t out = under & 0xFF000000u;
	for (int k = 0; k < 24; k += 8) {
		int a = (int)(under >> k & 255), b = (int)(over >> k & 255);
		out |= (uint32_t)(a + (b - a) * strength / 16) << k;
	}
	return out;
}

void director_embers(uint8_t *hud) {
	if (!air.e.strength || air.frame != D.frame) return;
	PictureInk *px = emu_picture_inks();
	const uint8_t *look = R.data + rom_off(get32(R.data + rom_off(BN6_EMBERS_LOOKS) + 4 * (uint32_t)(air.e.flown / LOOK_FRAMES % LOOKS)));
	const uint8_t *tiles = R.data + rom_off(BN6_EMBERS_TILES);
	uint32_t colour[16];
	for (int i = 0; i < 16; ++i) colour[i] = gba_shown(get16(R.data + rom_off(BN6_EMBERS_COLOURS) + 2 * i));
	/* (a wind that rises: BN6 speeds them up as they go) */
	int gone = air.e.flown + air.e.flown * air.e.flown / 80, u = air.e.right * gone - air.u, v = air.e.down * gone / 2 - air.v;
	for (int k = 0; k < SPARKS * SPARKS; ++k) {
		int tile = get16(look + 2 * k) - FIRST;
		if (tile <= 0 || tile >= TILES || (LEAN_FEW_SPARKS && (k ^ k / SPARKS) & 1)) continue;
		int left = ((k % SPARKS * TILE + u + TILE) & 255) - TILE, top = ((k / SPARKS * TILE + v + TILE) & 255) - TILE;
		for (int i = 0; i < TILE * TILE; ++i) {
			int x = left + i % TILE, y = top + i / TILE, at = y * EMU_W + x;
			int c = tiles[tile * TILE_BYTES + i / 2] >> (i & 1) * 4 & 15;
			if (!c || (unsigned)x >= EMU_W || (unsigned)y >= EMU_H || !world(x, y)) continue;
			px[at] = picture_ink(mix(picture_colour(px[at]), colour[c], air.e.strength));
			if (hud) hud[at] = 1;
		}
	}
}
