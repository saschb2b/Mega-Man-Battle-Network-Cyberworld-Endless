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

/* LZ77 with one previous 3-byte prefix per bucket. The den is mostly
 * foliage and repeated turf. A literal-only map would need twice its room.
 * Output never exceeds LZ_LITERAL_MAX (the staging buffer above). */
static size_t compact(const uint8_t *src, size_t n, uint8_t *out) {
	static uint16_t last[4096];
	memset(last, 0, sizeof last);
	put32(out, (uint32_t)(n << 8) | 0x10u);
	size_t at = 4;
	for (size_t i = 0; i < n;) {
		size_t flag = at++;
		out[flag] = 0;
		for (unsigned bit = 128; bit && i < n; bit >>= 1) {
			size_t len = 0, back = 0;
			if (n - i >= 3) {
				unsigned key = (src[i] * 521u + src[i + 1] * 31u + src[i + 2]) & 4095;
				back = i - last[key];
				if (back >= 2) last[key] = (uint16_t)i;
				if (back >= 2 && back <= 4096)
					while (len < 18 && i + len < n && src[i + len] == src[i + len - back]) ++len;
			}
			if (len < 3) { out[at++] = src[i++]; continue; }
			out[flag] |= (uint8_t)bit;
			out[at++] = (uint8_t)(((len - 3) << 4) | ((back - 1) >> 8));
			out[at++] = (uint8_t)(back - 1);
			i += len;
		}
	}
	while (at & 3) out[at++] = 0;
	return at;
}

static bool install(uint32_t desc, uint8_t *data, const HpTiles *art, uint32_t where, uint32_t end) {
	size_t (*pack)(const uint8_t *, size_t, uint8_t *) = where == FREE_HP_GARDEN ? lz_literal : compact;
	/* One contiguous block from tile zero. The second header stays empty. */
	put32(data, (uint32_t)art->count * 8);
	put32(data + 4, 24);
	size_t pal = 24 + pack(art->tiles[0], (size_t)art->count * 32, data + 24);
	put32(data + pal, sizeof art->pal);
	memcpy(data + pal + 4, art->pal, sizeof art->pal);
	size_t tm = pal + 4 + sizeof art->pal;
	data[tm] = HP_TW;
	data[tm + 1] = HP_TH;
	put32(data + tm + 4, 12);
	put32(data + tm + 8, 12 + HP_CELLS * 2);
	size_t n = tm + 12 + pack((const uint8_t *)art->map, sizeof art->map, data + tm + 12);
	if (n > end - where) return false;
	emu_write(where, data, n);
	emu_write32(0x08000000u + desc, where);
	emu_write32(0x08000000u + desc + 4, where + (uint32_t)pal);
	emu_write32(0x08000000u + desc + 8, where + (uint32_t)tm);
	return true;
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

static bool build(const HpVisit *visit, const CoordExtra *pads, bool den) {
	uint32_t desc, coord;
	int number = den ? lanhp_den_number() : LANHP_NUMBER;
	if (!area_src_slots(LANHP_GROUP, number, &desc, &coord)) return false;
	HpTiles *art = malloc(sizeof *art);
	uint8_t *data = calloc(1, GARDEN_BYTES + (den ? LZ_LITERAL_MAX((DEN_TILES - HP_TILES) * 32) : 0));
	StairKit kit = { 0 };
	CoordExtra extra = den ? (CoordExtra){ 0 } : *pads;
	CoordCell *floor = malloc(HEIGHT_CELLS * sizeof *floor);
	bool ok = art && data && floor && hp_tiles(art, den ? NULL : visit, kit) && (den || heights(&extra, floor, &kit[STAIR_UP_NX][STAIR_NARROW]));
	stairs_free(kit);
	if (ok) {
		claims_begin("Lan's HP (hp_map.c)");
		ok = coords_write_hp(den, coord, den ? den_floor : hp_floor, den ? 0 : HP_RISE, &extra);
		if (ok) ok = install(desc, data, art, den ? FREE_DEN_GARDEN : FREE_HP_GARDEN, den ? FREE_DEN_GARDEN_END : FREE_HP_GARDEN_END);
		if (ok) xbackdrop_home(LANHP_GROUP, number, den ? 5 : 6);
		claims_end();
	}
	if (!ok) fprintf(stderr, "Lan's HP: cannot fit the garden or its walls\n");
	free(floor);
	free(data);
	free(art);
	return ok;
}

/* Only one side of the door can be live. BN6 has already decompressed
 * its map and walls before the next room reuses their source buffers.
 * Both lists of people and warps stay installed through the handoff. */
bool hp_map_cafe(bool wash) {
	uint32_t desc, coord;
	int number = wash ? lanhp_wash_number() : lanhp_cafe_number();
	if (number < 0 || !area_src_slots(LANHP_GROUP, number, &desc, &coord)) return false;
	HpTiles *art = malloc(sizeof *art);
	uint8_t *data = calloc(1, GARDEN_BYTES + LZ_LITERAL_MAX((DEN_TILES - HP_TILES) * 32));
	bool ok = art && data && (wash ? cafe_wash(art) : cafe_tiles(art));
	if (ok) {
		claims_begin("NetCafe (hp_map.c)");
		CoordCell behind = { CAFE_HOST_X & ~7, CAFE_HOST_Y & ~7, 0, 0, 8, 0x11 };
		CoordExtra extra = { { NULL, NULL, &behind }, { 0, 0, 1 } };
		if (wash) extra = (CoordExtra){ 0 };
		ok = coords_write_cafe(coord, wash ? cafe_wash_floor : cafe_floor, &extra) &&
			install(desc, data, art, FREE_CAFE_GARDEN, FREE_CAFE_GARDEN_END);
		if (ok) ok = cafe_sky(LANHP_GROUP, number);
		claims_end();
	}
	free(art);
	free(data);
	if (!ok) fprintf(stderr, "NetCafe: could not install the room\n");
	return ok;
}

bool hp_map_install(const HpVisit *visit, const CoordExtra *pads) {
	return build(visit, pads, false) && (!visit->spar || build(visit, NULL, true)) && (!visit->cafe || hp_map_cafe(false));
}
