/* hall_map.h. The room's picture (hall_draw.h) is cut into the 256-colour
 * tiles BN6's real-world maps are made of (docs/rom/world.md): colours
 * 0-207, tiles below the chat box's own, a second plane in front of
 * whoever stands behind it. */
#include "hall_map.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "area_src.h"
#include "bn6.h"
#include "bytes.h"
#include "coords.h"
#include "debug.h"
#include "emu.h"
#include "hall_draw.h"
#include "lz.h"
#include "netmap.h"

enum { TW = HALL_TW, TH = HALL_TH, CELLS = TW * TH };
enum { TILE = 64, TILES_MAX = 760 };   /* (the chat box's own tiles start where a 256-colour map's 836th would) */
enum { SCREEN_TW = HALL_SCREEN_W / 8, SCREEN_TH = HALL_SCREEN_H / 8 };
enum { COLOURS = HALL_INKS + HALL_SCREEN_INKS, SCREEN_INK = HALL_INKS };   /* its colours, then the screen's: none past 207 (the chat box's) */

/* Where the benches' backs and the posts are in front: along each row and past its end, as deep as its seats and a step
 * before them */
enum { BEHIND_DEEP = 3, BEHIND_MAX = 2 * HALL_ROWS * BEHIND_DEEP * 30 };

typedef struct {
	HallPicture pic;
	uint8_t tiles[TILES_MAX][TILE];
	uint16_t bucket[1024], next[TILES_MAX];   /* tiles by their hash: chains of their numbers, 0 the end */
	uint16_t map[2][CELLS];
	CoordCell behind[BEHIND_MAX];
	int ntiles;
	bool full;
} Hall;

static struct { uint16_t c[HALL_INKS]; uint8_t light[HALL_INKS]; int n; } inks;   /* the room's, as it stands */

/* ---- the tiles ---- */

static void flip(const uint8_t *t, int how, uint8_t *out) {
	for (int i = 0; i < TILE; ++i) out[i] = t[i ^ (how & 1 ? 7 : 0) ^ (how & 2 ? 56 : 0)];
}

/* The map's entry for the tile `t`: one that is its turn in either way serves for it too */
static uint16_t entry(Hall *h, const uint8_t *t) {
	uint8_t best[TILE], turned[TILE];
	int how = 0;
	memcpy(best, t, TILE);
	for (int f = 1; f < 4; ++f) {
		flip(t, f, turned);
		if (memcmp(turned, best, TILE) < 0) { memcpy(best, turned, TILE); how = f; }
	}
	unsigned hash = 0;
	for (int i = 0; i < TILE; ++i) hash = hash * 31 + best[i];
	uint16_t *at = &h->bucket[hash % 1024];
	while (*at && memcmp(h->tiles[*at], best, TILE)) at = &h->next[*at];
	if (!*at) {
		if (h->ntiles >= TILES_MAX) { h->full = true; return 0; }
		memcpy(h->tiles[h->ntiles], best, TILE);
		*at = (uint16_t)h->ntiles++;
	}
	return (uint16_t)(*at | how << 10);
}

static void cut(Hall *h) {
	static const uint8_t empty[TILE];
	h->ntiles = 1 + SCREEN_TW * SCREEN_TH;   /* (tile 0 clear, then the screen's own, each its own) */
	memset(h->tiles[1], SCREEN_INK, (size_t)(h->ntiles - 1) * TILE);
	for (int i = 0; i < 2 * CELLS; ++i) {
		int cx = i % TW, cy = i % CELLS / TW, sx = cx - HALL_SCREEN_X / 8, sy = cy - HALL_SCREEN_Y / 8;
		uint8_t t[TILE];
		for (int y = 0; y < 8; ++y) memcpy(t + 8 * y, (i < CELLS ? h->pic.back : h->pic.front)[8 * cy + y] + 8 * cx, 8);
		bool screen = i < CELLS && sx >= 0 && sy >= 0 && sx < SCREEN_TW && sy < SCREEN_TH;
		h->map[i / CELLS][i % CELLS] = screen ? (uint16_t)(1 + sy * SCREEN_TW + sx) : memcmp(t, empty, TILE) ? entry(h, t) : 0;
	}
}

/* ---- in the game ---- */

#define RW_GFX_ANIMS 0x08030920u   /* per real-world group, the routine that starts a map's tile and colour animations */

/* None of the slot's own animations: each routine loads its maps' lists with `push {lr}; lsls r1, r1, #2; ldr r0, [pc, #n]` */
static bool still(uint32_t none) {
	uint32_t fn = emu_read32(RW_GFX_ANIMS + 4 * HALL_GROUP) & ~1u, load = fn + 4;
	if (fn < 0x08000000u || emu_read16(fn) != 0xB500 || emu_read16(fn + 2) != 0x0089 || (emu_read16(load) & 0xFF00) != 0x4800) return false;
	uint32_t lists = emu_read32(((load + 4) & ~3u) + (emu_read16(load) & 0xFFu) * 4);
	if (lists < 0x08000000u) return false;
	emu_write32(lists + 4 * HALL_NUMBER, none);
	return true;
}

static bool write_room(const Hall *h, uint32_t desc) {
	size_t tiles = (size_t)h->ntiles * TILE, most = 24 + LZ_LITERAL_MAX(tiles) + 4 + 2 * COLOURS + 12 + LZ_LITERAL_MAX(sizeof h->map) + 4;
	uint8_t *d = most <= HALL_WALLS ? calloc(1, most) : NULL;
	if (!d) return false;
	put32(d, (uint32_t)tiles / 4);
	put32(d + 4, 24);
	size_t pal = 24 + lz_literal(h->tiles[0], tiles, d + 24);
	put32(d + pal, 2 * COLOURS);
	for (int i = 1; i < h->pic.inks; ++i) put16(d + pal + 4 + 2 * i, h->pic.ink[i]);
	size_t tm = pal + 4 + 2 * COLOURS;
	d[tm] = TW;
	d[tm + 1] = TH;
	d[tm + 2] = 1;   /* (256 colours) */
	put32(d + tm + 4, 12);
	put32(d + tm + 8, 12 + 2 * CELLS);
	size_t none = tm + 12 + lz_literal((const uint8_t *)h->map, sizeof h->map, d + tm + 12);
	put32(d + none, 0xFFFFFFFFu);
	emu_write(FREE_KEYNOTE_HALL, d, none + 4);
	free(d);
	emu_write32(0x08000000u + desc, FREE_KEYNOTE_HALL);
	emu_write32(0x08000000u + desc + 4, FREE_KEYNOTE_HALL + (uint32_t)pal);
	emu_write32(0x08000000u + desc + 8, FREE_KEYNOTE_HALL + (uint32_t)tm);
	return still(FREE_KEYNOTE_HALL + (uint32_t)none);
}

/* The player's own few cells, out of the picture: no one else is stopped by a wall */
static bool waiting_place(int cx, int cy) { return abs(8 * cx + 4 - HALL_AWAY_X) < 24 && abs(8 * cy + 4 - HALL_AWAY_Y) < 24; }

static bool walls(CoordCell *behind, uint32_t slot) {
	int n = 0;
	for (int i = 0; i < 2 * HALL_ROWS; ++i) {
		const HallRow *r = &hall_rows[i / 2];
		for (int y = r->y & ~7; y < r->y + HALL_SEAT * r->seats + HALL_POST; y += 8)
			for (int k = 0; k < BEHIND_DEEP && n < BEHIND_MAX; ++k) {
				int x = ((r->x + 7) & ~7) + 8 * k;
				behind[n++] = i & 1 ? (CoordCell){ (int16_t)(-y - 8), (int16_t)(-x - 8), 0, 0, 8, 0x11 } : (CoordCell){ (int16_t)x, (int16_t)y, 0, 0, 8, 0x11 };
			}
	}
	return coords_write_hall(slot, waiting_place, &(CoordExtra){ { NULL, NULL, behind }, { 0, 0, n } });
}

static bool install(const NpcList *npcs) {
	uint32_t desc, coord;
	Hall *h = calloc(1, sizeof *h);
	bool ok = h && area_src_slots(HALL_GROUP, HALL_NUMBER, &desc, &coord) && hall_draw(&h->pic);
	if (ok) cut(h);
	ok = ok && !h->full && write_room(h, desc) && walls(h->behind, coord) && mapslot_install(HALL_GROUP, HALL_NUMBER, npcs, NULL, 0);
	if (ok) {
		memcpy(inks.c, h->pic.ink, sizeof inks.c);
		memcpy(inks.light, h->pic.light, sizeof inks.light);
		inks.n = h->pic.inks;
	}
	if (emu_debug_on() && h) fprintf(stderr, "hall: %d tiles, %d colours\n", h->ntiles, h->pic.inks);
	free(h);
	return ok;
}

bool hall_map_install(const NpcList *npcs) {
	if (install(npcs)) return true;
	/* (three ROMs and a layer leave a PSP 0.9 MB) */
	netmap_forget();
	if (install(npcs)) return true;
	fprintf(stderr, "hall: the room could not be made\n");
	return false;
}

/* ---- while it stands ---- */

/* A colour with `level` of its light: with none a deep blue of itself is left, as a dark house has */
static uint16_t lit(uint16_t c, int level) {
	static const int left[] = { 34, 38, 74 };
	int out = 0;
	for (int k = 0; k < 3; ++k) out |= ((c >> 5 * k & 31) * (left[k] + (256 - left[k]) * level / HALL_LIT) >> 8) << 5 * k;
	return (uint16_t)out;
}

void hall_lights(int house, int stage_light, int spot) {
	int dark = HALL_LIT - house, lamps = 96 + house * 9 / 4;
	const int level[HALL_LIGHTS] = { house, stage_light, spot, lamps < HALL_LIT ? lamps : HALL_LIT, house + dark * 2 / 5, house + dark * 4 / 5 };
	uint8_t b[2 * SCREEN_INK] = { 0 };
	for (int i = 1; i < inks.n; ++i) put16(b + 2 * i, lit(inks.c[i], level[inks.light[i]]));
	emu_write(BN6_BG_PALETTE, b, (size_t)(2 * inks.n));
}

void hall_screen(const uint8_t *pixels, const uint8_t *was, const uint16_t *of) {
	uint8_t b[2 * HALL_SCREEN_INKS];
	for (int i = 0; i < HALL_SCREEN_INKS; ++i) put16(b + 2 * i, of[i]);
	emu_write(BN6_BG_PALETTE + 2 * SCREEN_INK, b, sizeof b);
	for (int i = 0; i < SCREEN_TW * SCREEN_TH; ++i) {
		const int at = i / SCREEN_TW * 8 * HALL_SCREEN_W + i % SCREEN_TW * 8;
		uint8_t t[TILE];
		int y = 0;
		while (y < 8 && !memcmp(pixels + at + y * HALL_SCREEN_W, was + at + y * HALL_SCREEN_W, 8)) ++y;
		if (y == 8) continue;
		for (int k = 0; k < TILE; ++k) t[k] = (uint8_t)(SCREEN_INK + pixels[at + k / 8 * HALL_SCREEN_W + k % 8]);
		emu_write(0x06000000u + (uint32_t)(1 + i) * TILE, t, TILE);
	}
}
