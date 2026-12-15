/* hp_map.h. The map and its walls outlive the next layer and the town
 * installed alongside it. Only the core's in-memory copy changes.
 * docs/rom/net-maps.md, Net maps and Map buffers. */
#include "hp_map.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn6.h"
#include "bytes.h"
#include "claims.h"
#include "emu.h"
#include "hp_tiles.h"
#include "lanhp.h"
#include "lz.h"
#include "xbackdrop.h"

#define GARDEN_BYTES (FREE_HP_GARDEN_END - FREE_HP_GARDEN)
_Static_assert(HP_CELLS * 4 <= BN6_TILEMAP_MAX, "Lan's HP past the map buffer");
_Static_assert(24 + LZ_LITERAL_MAX(HP_TILES * 32) + 4 + HP_BANKS * 32 + 12 +
	LZ_LITERAL_MAX(HP_CELLS * 4) <= GARDEN_BYTES, "Lan's HP past its region");

static void install(uint32_t desc, uint8_t *data, const HpTiles *art) {
	/* One contiguous block from tile zero. The second header stays empty. */
	put32(data, (uint32_t)art->count * 8);
	put32(data + 4, 24);
	size_t pal = 24 + lz_literal(art->tiles[0], (size_t)art->count * 32, data + 24);
	put32(data + pal, sizeof art->pal);
	memcpy(data + pal + 4, art->pal, sizeof art->pal);
	size_t tm = pal + 4 + sizeof art->pal;
	data[tm] = HP_TW;
	data[tm + 1] = HP_TH;
	put32(data + tm + 4, 12);
	put32(data + tm + 8, 12 + HP_CELLS * 2);
	size_t n = tm + 12 + lz_literal((const uint8_t *)art->map, sizeof art->map, data + tm + 12);
	emu_write(FREE_HP_GARDEN, data, n);
	emu_write32(0x08000000u + desc, FREE_HP_GARDEN);
	emu_write32(0x08000000u + desc + 4, FREE_HP_GARDEN + (uint32_t)pal);
	emu_write32(0x08000000u + desc + 8, FREE_HP_GARDEN + (uint32_t)tm);
}

/* The whole width of the one-panel flight uses the middle column of
 * the native ramp. It includes the step past the top, at y -4. The
 * landing's flat cells must leave that row to the stair (#22). */
enum { HEIGHT_CELLS = 512 };

static bool stair_lip(int x, int y) {
	for (int i = 0; i < hp_bay_count; ++i) {
		const HpBay *b = hp_bay(i);
		if (b->kind == HP_STAIR && y + 8 == b->y * 32 && x >= b->x * 32 && x < (b->x + b->w) * 32) return true;
	}
	return false;
}

static bool heights(CoordExtra *extra, CoordCell *out, const StairTemplate *t) {
	int n = 0;
	for (int i = 0; i < hp_bay_count; ++i) {
		const HpBay *b = hp_bay(i);
		if (b->kind == HP_STAIR) {
			for (int k = 0; k < t->nramp; ++k) {
				CoordCell c = t->ramp[k];
				if (c.x < 8 || c.x >= 16) continue;
				c.y = (int16_t)(32 * b->y + (c.y & ~7));
				for (int j = 0; j < 32; j += 8) {
					if (n >= HEIGHT_CELLS) return false;
					c.x = (int16_t)(32 * b->x + j);
					out[n++] = c;
				}
			}
		}
		if (!hp_raised(b)) continue;
		for (int y = 32 * b->y; y < 32 * (b->y + b->h); y += 8)
			for (int x = 32 * b->x; x < 32 * (b->x + b->w); x += 8) {
				if (stair_lip(x, y)) continue;
				if (n >= HEIGHT_CELLS) return false;
				out[n++] = (CoordCell){ (int16_t)x, (int16_t)y, HP_RISE, 0, 0, 0x11 };
			}
	}
	extra->cells[1] = out;
	extra->n[1] = n;
	return true;
}

bool hp_map_install(const HpVisit *visit, const CoordExtra *pads) {
	uint32_t desc, coord;
	if (!area_src_slots(LANHP_GROUP, LANHP_NUMBER, &desc, &coord)) return false;
	HpTiles *art = malloc(sizeof *art);
	uint8_t *data = calloc(1, GARDEN_BYTES);
	StairKit kit = { 0 };
	CoordExtra extra = *pads;
	CoordCell *floor = malloc(HEIGHT_CELLS * sizeof *floor);
	bool ok = art && data && floor && hp_tiles(art, visit, kit) && heights(&extra, floor, &kit[STAIR_UP_NX][STAIR_NARROW]);
	stairs_free(kit);
	if (ok) {
		claims_begin("Lan's HP (hp_map.c)");
		ok = coords_write_hp(coord, hp_floor, HP_RISE, &extra);
		if (ok) install(desc, data, art);
		if (ok) xbackdrop_home(LANHP_GROUP, LANHP_NUMBER, 6);
		claims_end();
	}
	if (!ok) fprintf(stderr, "Lan's HP: cannot fit the garden or its walls\n");
	free(floor);
	free(data);
	free(art);
	return ok;
}
