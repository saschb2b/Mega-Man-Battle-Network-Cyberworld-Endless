/* Decoding an original map: MapBGDescriptor (tile sets, palette, LZ77 tile
 * map with two layers) from the tables at 0x0329A8 (real world, groups
 * 0x00-0x06) and 0x0329C4 (internet, from 0x80), and the coordinate data
 * (LZ77 wall list) from 0x033530 and 0x03354C, whose walls give where the
 * panel edges fall in world units. */
#include "area_src.h"

#ifdef __PSP__
#include <psppower.h>
#include <pspsuspend.h>
#endif
#include <stdlib.h>
#include <string.h>

#include "area_jp.h"
#include "bn5_liberation.h"
#include "bn6_map.h"
#include "bytes.h"
#include "gfx.h"
#include "lz.h"
#include "rom.h"

#define MAP_TABLE_RW   0x0329A8u /* MapBGDescriptor lists, real-world groups 0x00-0x06 */
#define MAP_TABLE      0x0329C4u /* ... internet groups from 0x80 */
#define COORD_TABLE_RW 0x033530u /* coordinate data lists, real-world groups */
#define COORD_TABLE    0x03354Cu /* ... internet groups from 0x80 */
#define RW_GROUPS      7

/* The ROM the map being read comes from: BN6's, or an extra game's
 * (docs/multirom/), whose maps are in the same formats. */
static struct { const uint8_t *data; uint32_t map_rw, map_net, coord_rw, coord_net; int rw_groups, net_groups; } src;

static bool use_rom(int slot) {
	if (slot != SLOT_BN6) {
		if (slot < 0 || !xrom_loaded(slot - 1)) return false;
		int xrom = slot - 1;
		const XRomLayout *x = XR[xrom].layout;
		src.data = XR[xrom].data;
		src.map_rw = x->map_table_rw; src.map_net = x->map_table;
		src.coord_rw = x->coord_table_rw; src.coord_net = x->coord_table;
		src.rw_groups = x->rw_groups; src.net_groups = x->net_groups;
		return true;
	}
	src.data = R.data;
	src.map_rw = MAP_TABLE_RW; src.map_net = MAP_TABLE;
	src.coord_rw = COORD_TABLE_RW; src.coord_net = COORD_TABLE;
	src.rw_groups = RW_GROUPS; src.net_groups = 0x80;   /* (BN6's own maps: no bound kept) */
	return src.data != NULL;
}

static uint32_t su32(uint32_t off) {
	const uint8_t *d = src.data + off;
	return (uint32_t)d[0] | (uint32_t)d[1] << 8 | (uint32_t)d[2] << 16 | (uint32_t)d[3] << 24;
}
static uint16_t su16(uint32_t off) { return (uint16_t)(src.data[off] | src.data[off + 1] << 8); }

/* The group's entry in a real-world or internet table; 0 for a group the
 * ROM's tables do not hold. */
static uint32_t group_slot(uint32_t rw_table, uint32_t net_table, int group) {
	if (group < 0x80) return group < src.rw_groups ? rw_table + (uint32_t)group * 4 : 0;
	return group - 0x80 < src.net_groups ? net_table + (uint32_t)(group - 0x80) * 4 : 0;
}


static bool japanese(const AreaSrc *a) { return a->rom == SLOT_BN6 && rom_bn6_japanese(); }

/* A map's tile graphics (as the game loads them to VRAM) and colours. */
static uint8_t *map_gfx(uint32_t ts, uint32_t pal, uint32_t colors[256]) {
	uint8_t *vram = calloc(0x10000, 1);
	if (!vram) return NULL;
	for (int k = 0; k < 2; ++k) {
		uint32_t wc = su32(ts + (uint32_t)k * 12), off = su32(ts + (uint32_t)k * 12 + 4), vo = su32(ts + (uint32_t)k * 12 + 8);
		if (!wc) continue;
		size_t tn = 0;
		uint8_t *t = lz77_decompress(src.data + ts + off, ROM_SIZE - (ts + off), &tn);
		if (!t) continue;
		size_t want = (size_t)wc * 4 < tn ? (size_t)wc * 4 : tn;
		if (vo < 0x10000) memcpy(vram + vo, t, want < 0x10000 - vo ? want : 0x10000 - vo);
		free(t);
	}
	for (int i = 0; i < 256; ++i) colors[i] = bgr555(su16(pal + (uint32_t)i * 2));
	return vram;
}

/* Tile e's row y (in the map) as its eight pixels' colour indices, the
 * first in the lowest four or eight bits, of 16-colour graphics without
 * their bank; false where it draws nothing. The real world's maps use
 * 256-colour tiles (64 bytes, a colour index per pixel), the internet's
 * 16-colour ones (32 bytes, a bank per map entry). */
static inline bool tile_row(const uint8_t *t, uint16_t e, int y, bool bpp8, uint8_t row[8]) {
	if (e & 0x800) y = 7 - y;
	uint32_t four[2];
	if (bpp8) {
		memcpy(four, t + y * 8, sizeof four);
		if (!(four[0] | four[1])) return false;
		for (int x = 0; x < 8; ++x) row[e & 0x400 ? 7 - x : x] = t[y * 8 + x];
		return true;
	}
	const uint8_t *p = t + y * 4;
	uint32_t v = (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
	if (!v) return false;
	uint8_t bank = (uint8_t)(e >> 12 << 4);
	for (int x = 0; x < 8; ++x, v >>= 4) row[e & 0x400 ? 7 - x : x] = v & 15 ? (uint8_t)(bank | (v & 15)) : 0;
	return true;
}

/* Draws a tile map over px (tw * 8 x th * 8, ARGB) and over its colour
 * indices idx, and marks its pixels in front, each where given. */
typedef struct { uint32_t *px; uint8_t *front, *idx; } Drawn;   /* (what is wanted of it, NULL the rest) */
static void draw_layer(const uint8_t *vram, const uint32_t colors[256], const uint16_t *tile, int tw, int th, Drawn to, bool bpp8) {
	int W = tw * 8;
	size_t size = bpp8 ? 64 : 32;
	for (int ty = 0; ty < th; ++ty)
		for (int tx = 0; tx < tw; ++tx) {
			uint16_t e = tile[ty * tw + tx];
			if (!(e & 0x3FF) || ((e & 0x3FF) + 1) * size > 0x10000) continue;
			for (int y = 0; y < 8; ++y) {
				uint8_t row[8];
				if (!tile_row(vram + (e & 0x3FF) * size, e, y, bpp8, row)) continue;
				size_t at = (size_t)(ty * 8 + y) * W + tx * 8;
				for (int x = 0; x < 8; ++x) {
					if (!row[x]) continue;
					if (to.px) to.px[at + x] = colors[row[x]];
					if (to.idx) to.idx[at + x] = row[x];
					if (to.front) to.front[at + x] = 1;
				}
			}
		}
}

/* The map's tiles 256-colour (64 bytes a tile, a colour index a pixel):
 * the real world's, and BN4's net maps, whose tile map header's third
 * byte is 1 as the real world's are (BN6's and BN5's net maps 0, their
 * empty placeholders aside: docs/rom/bn4.md, Net maps in 256 colours) */
static bool map_bpp8(int group, uint32_t tm) { return group < RW_GROUPS || src.data[tm + BN6_TILEMAP_COLOURS] == 1; }

static bool map_desc(int group, int number, uint32_t *desc, uint32_t *ts, uint32_t *pal, uint32_t *tm) {
	uint32_t list = su32(group_slot(src.map_rw, src.map_net, group));
	if (!rom_is_ptr(list)) return false;
	*desc = rom_off(list) + (uint32_t)number * 12;
	*ts = su32(*desc); *pal = su32(*desc + 4); *tm = su32(*desc + 8);
	if (!rom_is_ptr(*ts) || !rom_is_ptr(*pal) || !rom_is_ptr(*tm)) return false;
	*ts = rom_off(*ts); *pal = rom_off(*pal) + 4; *tm = rom_off(*tm);
	return true;
}

bool area_src_slots(int group, int number, uint32_t *desc, uint32_t *coord_slot) {
	if (!use_rom(SLOT_BN6)) return false;   /* (the slots a layer takes over are BN6's) */
	uint32_t ts, pal, tm, list = su32(group_slot(src.coord_rw, src.coord_net, group));
	if (!map_desc(group, number, desc, &ts, &pal, &tm) || !rom_is_ptr(list)) return false;
	*coord_slot = rom_off(list) + (uint32_t)number * 4;
	return true;
}

/* Draws the map as the game shows it, the second layer (BG2, priority 2)
 * in front of the first (BG1, priority 3): the real world's ground under
 * what stands on it, the internet's floors under what the originals set in
 * front of them (bridges, stairs, spikes, the floors that overlap others
 * on screen); and the first layer alone (its pixels allocated, cleared). */
static bool draw_map(AreaSrc *a, uint32_t ts, uint32_t pal, uint32_t tm) {
	uint32_t colors[256];
	uint8_t *vram = map_gfx(ts, pal, colors);
	if (!vram) return false;
	bool rw = map_bpp8(a->group, tm);
	memcpy(a->colors, colors, sizeof a->colors);
	for (int i = 0; i < 256; ++i) a->gba[i] = su16(pal + (uint32_t)i * 2) & 0x7FFF;
	draw_layer(vram, colors, a->tile[0], a->tw, a->th, (Drawn){ .front = a->layers > 1 ? NULL : a->front, .idx = a->idx0 }, rw);
	memcpy(a->idx, a->idx0, (size_t)a->tw * a->th * 64);
	if (a->layers > 1) draw_layer(vram, colors, a->tile[1], a->tw, a->th, (Drawn){ .front = a->front, .idx = a->idx }, rw);
	free(vram);
	return true;
}

/* The three decoded planes are temporary. The PSP's separate 4 MiB
 * scratch bank can hold even a large map while it is being learned.
 * A second, concurrent view still has its own heap storage. */
#ifdef __PSP__
static uint8_t *scratch;

static bool scratch_planes(AreaSrc *a, size_t n) {
	void *base;
	int bytes;
	if (scratch || sceKernelVolatileMemTryLock(0, &base, &bytes) < 0) return false;
	/* Release the planes before allowing suspend to reclaim this bank. */
	if (3 * n > (size_t)bytes || scePowerLock(0) < 0) {
		sceKernelVolatileMemUnlock(0);
		return false;
	}
	scratch = memset(base, 0, 3 * n);
	a->idx = scratch;
	a->idx0 = scratch + n;
	a->front = scratch + 2 * n;
	return true;
}
#endif

static bool decode_tiles(AreaSrc *a, bool draw) {
	uint32_t ts, pal, tm;
	if (!map_desc(a->group, a->number, &a->desc, &ts, &pal, &tm)) return false;
	a->tw = src.data[tm]; a->th = src.data[tm + 1];
	size_t n = 0;
	uint8_t *m = lz77_decompress(src.data + tm + 12, ROM_SIZE - (tm + 12), &n);
	if (!m || a->tw <= 0 || a->th <= 0) { free(m); return false; }
	size_t cells = (size_t)a->tw * a->th;
	a->layers = (int)(n / (cells * 2));
	if (a->layers > 2) a->layers = 2;
	for (int l = 0; l < a->layers; ++l) {
		/* (a whole map's tiles, its pixels twice: a New 3DS ran short of
		 * memory in the Undernet, so none is written unchecked) */
		if (!(a->tile[l] = malloc(cells * 2))) { free(m); return false; }
		for (size_t i = 0; i < cells; ++i) a->tile[l][i] = (uint16_t)(m[(l * cells + i) * 2] | m[(l * cells + i) * 2 + 1] << 8);
	}
	free(m);
	if (japanese(a)) area_jp_tiles(a);
	if (!draw) return a->layers != 0;
#ifdef __PSP__
	if (scratch_planes(a, cells * 64)) return draw_map(a, ts, pal, tm);
#endif
	a->idx = calloc(cells * 64, 1);
	a->idx0 = calloc(cells * 64, 1);
	a->front = calloc(cells * 64, 1);
	if (!a->idx || !a->idx0 || !a->front) return false;
	return draw_map(a, ts, pal, tm);
}

uint32_t *area_src_render(int rom, int group, int number, const uint16_t *tiles, int tw, int th) {
	if (!use_rom(rom)) return NULL;
	uint32_t desc, ts, pal, tm, colors[256];
	if (!map_desc(group, number, &desc, &ts, &pal, &tm)) return NULL;
	uint8_t *vram = map_gfx(ts, pal, colors);
	uint32_t *px = calloc((size_t)tw * th * 64, 4);
	if (!vram || !px) { free(vram); free(px); return NULL; }
	/* as the game shows them, in the real world and the internet alike: the
	 * second layer (BG2, priority 2) over the first (BG1, priority 3) */
	for (int l = 0; l < 2; ++l) draw_layer(vram, colors, tiles + (size_t)l * tw * th, tw, th, (Drawn){ .px = px }, map_bpp8(group, tm));
	free(vram);
	return px;
}

bool area_src_opaque(int rom, int group, int number, uint64_t out[1024]) {
	if (!use_rom(rom)) return false;
	uint32_t desc, ts, pal, tm, colors[256];
	if (!map_desc(group, number, &desc, &ts, &pal, &tm)) return false;
	uint8_t *vram = map_gfx(ts, pal, colors);
	if (!vram) return false;
	bool bpp8 = map_bpp8(group, tm);
	size_t size = bpp8 ? 64 : 32;
	for (size_t t = 0; t < 1024; ++t) {
		const uint8_t *p = vram + t * size;
		uint64_t m = 0;
		for (int i = 0; i < 64 && (t + 1) * size <= 0x10000; ++i)
			if (bpp8 ? p[i] : p[i / 2] >> (i & 1 ? 4 : 0) & 15) m |= 1ull << i;
		out[t] = m;
	}
	free(vram);
	return true;
}

bool area_src_bpp8(int rom, int group, int number) {
	if (!use_rom(rom)) return false;
	uint32_t desc, ts, pal, tm;
	return map_desc(group, number, &desc, &ts, &pal, &tm) && map_bpp8(group, tm);
}

/* A Liberation map's board colours (BN5's ROM offset; 0 none): the script
 * of its mission's GFXAnim list that loads them over the map's, as BN5's
 * board does as the map is entered (BN5_LIB_MISSION_ANIMS: missions 1-5
 * one set, 6-9 another) */
static uint32_t board_colours(int number) {
	if (number < 0 || number >= BN5_LIB_MISSION_COUNT) return 0;
	uint32_t list = su32(rom_off(BN5_LIB_MISSION_ANIMS) + 4u * (uint32_t)number);
	for (uint32_t k = 0; k < 16 && rom_is_ptr(list); ++k) {
		uint32_t s = su32(rom_off(list) + 4 * k);
		if (!rom_is_ptr(s)) return 0;
		uint32_t from = su32(rom_off(s) + 12);
		if (su32(rom_off(s)) == BN5_LIB_BOARD_PAL_RAM && su32(rom_off(s) + 4) == BN5_LIB_BOARD_PAL_SIZE && rom_is_ptr(from)
			&& rom_off(from) + BN5_LIB_BOARD_PAL_SIZE <= ROM_SIZE) return rom_off(from);
	}
	return 0;
}

/* Map (group, number)'s tile set as VRAM takes it: its two blocks
 * decoded (raw[k], rn[k] bytes; wc[k] its words, vo[k] where in VRAM), and
 * where its palette lies and its size; false where it has none */
static bool gfx_blocks(int rom, int group, int number, uint8_t *raw[2], size_t rn[2], uint32_t wc[2], uint32_t vo[2], uint32_t *pal, uint32_t *psize) {
	raw[0] = raw[1] = NULL;
	rn[0] = rn[1] = 0;
	if (!use_rom(rom)) return false;
	uint32_t desc, ts, tm;
	if (!map_desc(group, number, &desc, &ts, pal, &tm)) return false;
	/* the palette as it is: its size, then the colours */
	*psize = su32(*pal - 4);
	if (*psize > 0x200 || *pal + *psize > ROM_SIZE) return false;
	for (int k = 0; k < 2; ++k) {
		wc[k] = su32(ts + (uint32_t)k * 12);
		uint32_t off = su32(ts + (uint32_t)k * 12 + 4);
		vo[k] = su32(ts + (uint32_t)k * 12 + 8);
		if (wc[k] && off < ROM_SIZE - ts) raw[k] = lz77_decompress(src.data + ts + off, ROM_SIZE - (ts + off), &rn[k]);
	}
	return true;
}

bool area_src_vram(int rom, int group, int number, AreaVram *out) {
	memset(out, 0, sizeof *out);
	uint32_t wc[2], pal, psize;
	if (!gfx_blocks(rom, group, number, out->tiles, out->n, wc, out->vram, &pal, &psize)) return false;
	out->npal = psize < sizeof out->pal ? psize : sizeof out->pal;
	memcpy(out->pal, src.data + pal, out->npal);
	for (int k = 0; k < 2; ++k)
		if (out->tiles[k] && out->n[k] > wc[k] * 4) out->n[k] = wc[k] * 4;
	return out->tiles[0] != NULL;
}

void area_vram_free(AreaVram *v) {
	free(v->tiles[0]);
	free(v->tiles[1]);
	memset(v, 0, sizeof *v);
}

bool area_src_gfx(int rom, int group, int number, uint8_t **ts_out, size_t *nts, uint8_t **pal_out, size_t *npal) {
	*ts_out = *pal_out = NULL;
	*nts = *npal = 0;
	uint8_t *raw[2];
	size_t rn[2];
	uint32_t wc[2], vo[2], pal, psize;
	if (!gfx_blocks(rom, group, number, raw, rn, wc, vo, &pal, &psize)) return false;
	/* the tile set: a header of its own, each block encoded again after it */
	uint8_t *t = malloc(24 + 2 * 16 + rn[0] + rn[0] / 8 + rn[1] + rn[1] / 8), *p = malloc(4 + psize);
	size_t at = 24;
	for (int k = 0; t && p && k < 2; ++k) {
		put32(t + k * 12, raw[k] ? wc[k] : 0);
		put32(t + k * 12 + 4, (uint32_t)at);
		put32(t + k * 12 + 8, vo[k]);
		if (raw[k]) at = (at + lz_literal(raw[k], rn[k], t + at) + 3) & ~(size_t)3;
	}
	free(raw[0]);
	free(raw[1]);
	if (!t || !p) { free(t); free(p); return false; }
	memcpy(p, src.data + pal - 4, 4 + psize);
	/* (a Liberation map in its board's colours, as BN5's board loads them
	 * over the map's: its grey frames, the looks' banks 8-12) */
	uint32_t board_pal = group == BN5_LIB_MAP_GROUP && rom == 1 + XROM_BN5_DS_US ? board_colours(number) : 0;
	if (board_pal && psize >= BN5_LIB_BOARD_PAL_FIRST * 0x20u + BN5_LIB_BOARD_PAL_SIZE)
		memcpy(p + 4 + BN5_LIB_BOARD_PAL_FIRST * 0x20u, src.data + board_pal, BN5_LIB_BOARD_PAL_SIZE);
	*ts_out = t;
	*nts = at;
	*pal_out = p;
	*npal = 4 + psize;
	return true;
}

/* The coordinate data's four sections, each a count, (key, offset)
 * entries and 4-byte shapes (see coords.c). */
static void decode_coords(AreaSrc *a) {
	uint32_t list = su32(group_slot(src.coord_rw, src.coord_net, a->group));
	if (!rom_is_ptr(list)) return;
	a->coord_slot = rom_off(list) + (uint32_t)a->number * 4;
	uint32_t c = su32(a->coord_slot);
	if (!rom_is_ptr(c)) return;
	c = rom_off(c);
	size_t n = 0;
	uint8_t *d = lz77_decompress(src.data + c + 16, ROM_SIZE - (c + 16), &n);
	if (!d) return;
	for (int s = 0; s < 4; ++s) {
		uint32_t at = su32(c + (uint32_t)s * 4);
		if (at + 4 > n) continue;
		uint32_t count = (uint32_t)(d[at] | d[at + 1] << 8 | d[at + 2] << 16 | d[at + 3] << 24);
		/* (no more than the data holds, and checked: another game's
		 * sections are read as BN6's) */
		if (count > (n - at) / 4) count = (uint32_t)((n - at) / 4);
		if (!(a->sec[s] = calloc(count + 1, sizeof(CoordCell)))) continue;
		for (uint32_t i = 0; i < count && at + 8 + i * 4 <= n; ++i) {
			uint32_t e = at + 4 + i * 4;
			int key = d[e] | d[e + 1] << 8, off = d[e + 2] | d[e + 3] << 8;
			if ((size_t)(at + 4 + off + 4) > n) continue;
			const uint8_t *sh = d + at + 4 + off;
			CoordCell *cc = &a->sec[s][a->nsec[s]++];
			cc->x = (int16_t)((key % 254 - 127) * 8);
			cc->y = (int16_t)((key / 254 - 127) * 8);
			cc->z = (int8_t)sh[0];
			cc->value = sh[1];
			cc->height = sh[2];
			cc->type = sh[3];
			if (s == 3 && japanese(a) && area_jp_lane(a, cc)) --a->nsec[s];
		}
	}
	free(d);
}

/* The most common edge position (mod 32) of the NE (type 1) and NW (type 4)
 * walls: a wall cell's centre lies on the panel edge. */
static void decode_edges(AreaSrc *a) {
	int hx[4] = { 0 }, hy[4] = { 0 };
	for (int i = 0; a->sec[0] && i < a->nsec[0]; ++i) {
		const CoordCell *c = &a->sec[0][i];
		if (c->type == 1) hx[((c->x + 4) & 31) / 8]++;
		if (c->type == 4) hy[((c->y + 4) & 31) / 8]++;
	}
	int bx = 0, by = 0;
	for (int k = 1; k < 4; ++k) { if (hx[k] > hx[bx]) bx = k; if (hy[k] > hy[by]) by = k; }
	a->ex = bx * 8 + 4;
	a->ey = by * 8 + 4;
}

static int cell_of(int w) { return w >= 0 ? w / 8 : -((-w + 7) / 8); }

/* Section 1 as a grid of heights: type 0x11 raises a cell, ramps (0x13,
 * 0x14) are uneven. */
static void decode_heights(AreaSrc *a) {
	if (!a->nsec[1] || !a->sec[1]) return;
	int x0 = 1 << 20, y0 = 1 << 20, x1 = -(1 << 20), y1 = -(1 << 20);
	for (int i = 0; i < a->nsec[1]; ++i) {
		int cx = cell_of(a->sec[1][i].x), cy = cell_of(a->sec[1][i].y);
		if (cx < x0) x0 = cx;
		if (cx > x1) x1 = cx;
		if (cy < y0) y0 = cy;
		if (cy > y1) y1 = cy;
	}
	a->hx0 = x0; a->hy0 = y0; a->hw = x1 - x0 + 1; a->hh = y1 - y0 + 1;
	if (a->hw <= 0 || a->hh <= 0) { a->hw = a->hh = 0; return; }
	if (!(a->hz = calloc((size_t)a->hw * a->hh, 1))) { a->hw = a->hh = 0; return; }
	for (int i = 0; i < a->nsec[1]; ++i) {
		const CoordCell *c = &a->sec[1][i];
		/* Nebula 4's deck spans 32..64. Its step spans 0..64.
		 * Both meet the ramp at the top of the interval (#1149). */
		int top = c->z + (a->stacked ? c->height : 0);
		uint8_t z = 0;
		if (c->type == 0x11 && top > 0) z = (uint8_t)top;
		if (c->type == 0x13 || c->type == 0x14) z = HEIGHT_UNEVEN;
		a->hz[(size_t)(cell_of(c->y) - y0) * a->hw + cell_of(c->x) - x0] = z;
	}
}

/* Rings of walls around each cell: from outside the walls' box, stepping
 * onto a wall from open cells counts one ring (a 0-1 breadth-first walk). */
/* The walls' cells' bounds, a cell of margin round them (false: none). */
static bool ring_bounds(AreaSrc *a) {
	int x0 = 1 << 20, y0 = 1 << 20, x1 = -(1 << 20), y1 = -(1 << 20);
	for (int i = 0; i < a->nsec[0]; ++i) {
		int cx = cell_of(a->sec[0][i].x), cy = cell_of(a->sec[0][i].y);
		if (cx < x0) x0 = cx;
		if (cx > x1) x1 = cx;
		if (cy < y0) y0 = cy;
		if (cy > y1) y1 = cy;
	}
	a->rx0 = x0 - 1; a->ry0 = y0 - 1; a->rw = x1 - x0 + 3; a->rh = y1 - y0 + 3;
	if (a->rw <= 0 || a->rh <= 0) { a->rw = a->rh = 0; return false; }
	return true;
}

/* Ring by ring: flood what is reachable without stepping onto a wall from
 * open cells, and start the next ring where that happens. */
static void flood_rings(AreaSrc *a, const uint8_t *wall, int *cur, int *next, int *stack) {
	int ncur = 1, ring = 0;
	cur[0] = 0;
	a->rings[0] = 0;
	while (ncur && ring < 254) {
		int nnext = 0, top = 0;
		for (int i = 0; i < ncur; ++i) stack[top++] = cur[i];
		while (top) {
			int c = stack[--top], x = c % a->rw, y = c / a->rw;
			static const int d[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
			for (int k = 0; k < 4; ++k) {
				int nx = x + d[k][0], ny = y + d[k][1];
				if (nx < 0 || ny < 0 || nx >= a->rw || ny >= a->rh) continue;
				int nc = ny * a->rw + nx;
				if (a->rings[nc] != 255) continue;
				if (wall[nc] && !wall[c]) {
					a->rings[nc] = (uint8_t)(ring + 1);
					next[nnext++] = nc;
				} else {
					a->rings[nc] = (uint8_t)ring;
					stack[top++] = nc;
				}
			}
		}
		int *t = cur; cur = next; next = t;
		ncur = nnext;
		++ring;
	}
}

static void decode_rings(AreaSrc *a) {
	if (!a->nsec[0] || !a->sec[0] || !ring_bounds(a)) return;
	size_t n = (size_t)a->rw * a->rh;
	uint8_t *wall = calloc(n, 1);
	a->rings = malloc(n);
	int *cur = malloc(sizeof(int) * n), *next = malloc(sizeof(int) * n), *stack = malloc(sizeof(int) * n);
	if (!wall || !a->rings || !cur || !next || !stack) {
		free(wall); free(a->rings); free(cur); free(next); free(stack);
		a->rings = NULL;
		a->rw = a->rh = 0;
		return;
	}
	/* The ground rings stop at the feet of the ramps. Including the
	 * bridge walls cuts holes through paths underneath. Keep the actual
	 * collision records intact for the stairs. */
	for (int i = 0; i < a->nsec[0]; ++i) {
		const CoordCell *c = &a->sec[0][i];
		if (a->stacked && c->z) continue;
		wall[(size_t)(cell_of(c->y) - a->ry0) * a->rw + cell_of(c->x) - a->rx0] = 1;
	}
	for (int i = 0; a->stacked && i < a->nsec[1]; ++i) {
		const CoordCell *c = &a->sec[1][i];
		if (c->height != 4 || (c->type != 0x13 && c->type != 0x14)) continue;
		int x = cell_of(c->x) - a->rx0, y = cell_of(c->y) - a->ry0;
		if (x >= 0 && x < a->rw && y >= 0 && y < a->rh) wall[y * a->rw + x] = 1;
	}
	memset(a->rings, 255, n);
	flood_rings(a, wall, cur, next, stack);
	free(cur);
	free(next);
	free(stack);
	/* walls themselves belong to the floor they ring */
	for (size_t i = 0; i < n; ++i) if (wall[i] && a->rings[i] != 255 && !(a->rings[i] & 1)) a->rings[i]++;
	free(wall);
}

int area_src_rings(const AreaSrc *a, int X, int Y) {
	int cx = cell_of(X) - a->rx0, cy = cell_of(Y) - a->ry0;
	if (!a->rings) return -1;
	if (cx < 0 || cy < 0 || cx >= a->rw || cy >= a->rh) return 0;
	return a->rings[(size_t)cy * a->rw + cx];
}

int area_src_walled_floor(const AreaSrc *a, int X, int Y) {
	int r = area_src_rings(a, X, Y);
	return r < 0 ? -1 : r & 1;
}

int area_src_height(const AreaSrc *a, int X, int Y) {
	int cx = cell_of(X) - a->hx0, cy = cell_of(Y) - a->hy0;
	if (!a->hz || cx < 0 || cy < 0 || cx >= a->hw || cy >= a->hh) return 0;
	return a->hz[(size_t)cy * a->hw + cx];
}

/* ---- a Liberation map of BN5's (group 0x86, docs/game/liberation/) ----
 * Its board's panels, as its mission's record lists them, are its floor,
 * whatever its walls say: the board moves its units, not the walls (a
 * panel's place: BN5_LIB_PANEL_PLACE, 32 world units a panel from 0x80,
 * less the record's +6 and +7, plus half a panel to its middle). */
static struct { int group, number; bool board; int8_t ox, oy; uint8_t on[256][32]; } board;

static int div32(int v) { return v >= 0 ? v / 32 : -((-v + 31) / 32); }

static void board_read(int group, int number) {
	board.group = group;
	board.number = number;
	board.board = false;
	memset(board.on, 0, sizeof board.on);
	if (group != BN5_LIB_MAP_GROUP || src.data != XR[XROM_BN5_DS_US].data || !src.data) return;
	for (uint32_t m = 0; m < BN5_LIB_MISSION_COUNT; ++m) {
		uint32_t rec = BN5_LIB_MISSIONS - 0x08000000u + m * BN5_LIB_MISSION_SIZE;
		if (src.data[rec] != group || src.data[rec + 1] != number) continue;
		board.ox = (int8_t)src.data[rec + 6];
		board.oy = (int8_t)src.data[rec + 7];
		uint32_t p = su32(rec + 0x0C + 4 * BN5_LIB_PTR_PANELS);
		if (!rom_is_ptr(p)) return;
		/* (its start's panels left out: they lie on its map's own lilac pad
		 * and walkways, which learned as a panel's floor drew pad pieces
		 * round a dark layer's start) */
		for (uint32_t o = rom_off(p); o + 4 <= ROM_SIZE && src.data[o] != 0xFF; o += 4)
			if (src.data[o] != BN5_LIB_PANEL_START) board.on[src.data[o + 3]][src.data[o + 2] >> 3] |= (uint8_t)(1u << (src.data[o + 2] & 7));
		board.board = true;
		return;
	}
}

int area_src_board(const AreaSrc *a, int X, int Y) {
	if (a->group != BN5_LIB_MAP_GROUP) return -1;
	if (board.group != a->group || board.number != a->number) board_read(a->group, a->number);
	if (!board.board) return -1;
	int x = div32(X + board.ox) + 0x80, y = div32(Y + board.oy) + 0x80;
	return x >= 0 && y >= 0 && x < 256 && y < 256 && (board.on[y][x >> 3] >> (x & 7) & 1);
}

static int div_floor(int a, int b) { return a / b - (a % b < 0); }

/* The map's arrow lanes' panels (AreaSrc.arrow): from each start cell's
 * panel, the one its middle lies in or on the edge before, along its way to
 * the panel an end cell of that way closes, 12 panels at most. */
static bool arrow_ends(const AreaSrc *a, int d, int X, int Y, int z) {
	static const int8_t ux[4] = { 1, 0, -1, 0 }, uy[4] = { 0, 1, 0, -1 };
	for (int i = 0; i < a->nsec[3]; ++i) {
		const CoordCell *c = &a->sec[3][i];
		if (a->stacked && c->z != z) continue;
		if (c->value == 0x4C + d && abs(c->x + 4 - 16 * ux[d] - X) <= 16 && abs(c->y + 4 - 16 * uy[d] - Y) <= 16) return true;
	}
	return false;
}

static void arrow_add(AreaSrc *a, int X, int Y, int z) {
	for (int k = 0; k < a->narrows; ++k)
		if (a->arrow[k][0] == X && a->arrow[k][1] == Y && a->arrow[k][2] == z) return;
	if (a->narrows == AREA_ARROWS) return;
	a->arrow[a->narrows][2] = (int16_t)z;
	a->arrow[a->narrows][0] = (int16_t)X;
	a->arrow[a->narrows++][1] = (int16_t)Y;
}

static bool arrow_listed(const AreaSrc *a, int z, int X, int Y) {
	for (int k = 0; k < a->narrows; ++k)
		if (a->arrow[k][0] == X && a->arrow[k][1] == Y && a->arrow[k][2] == z) return true;
	return false;
}

/* Whether arrow panel (X, Y) lies in a 2 x 2 block of them: a field of
 * currents (Seaside Area 2's and 3's, 150 and 250 panels), a floor of its
 * own, not a lane. */
static bool arrow_field(const AreaSrc *a, int z, int X, int Y) {
	for (int dy = -32; dy <= 0; dy += 32)
		for (int dx = -32; dx <= 0; dx += 32)
			if (arrow_listed(a, z, X + dx, Y + dy) && arrow_listed(a, z, X + dx + 32, Y + dy) && arrow_listed(a, z, X + dx, Y + dy + 32) &&
				arrow_listed(a, z, X + dx + 32, Y + dy + 32)) return true;
	return false;
}

static void find_arrows(AreaSrc *a) {
	static const int8_t ux[4] = { 1, 0, -1, 0 }, uy[4] = { 0, 1, 0, -1 };
	a->narrows = 0;
	for (int i = 0; a->sec[3] && i < a->nsec[3]; ++i) {
		const CoordCell *c = &a->sec[3][i];
		if (c->value < 0x48 || c->value > 0x4B) continue;
		int d = c->value - 0x48;
		/* (the panel's middle: a cell on the edge before it counts to it) */
		int X = a->ex + 16 + 32 * div_floor(c->x + 4 + 8 * ux[d] - a->ex, 32), Y = a->ey + 16 + 32 * div_floor(c->y + 4 + 8 * uy[d] - a->ey, 32);
		int len = 0;
		while (len < 12 && !arrow_ends(a, d, X + 32 * ux[d] * len, Y + 32 * uy[d] * len, c->z)) ++len;
		if (len == 12) continue;
		for (int k = 0; k <= len; ++k) arrow_add(a, X + 32 * ux[d] * k, Y + 32 * uy[d] * k, a->stacked ? c->z : 0);
	}
	/* (the lanes alone: a field's panels marked, then dropped) */
	bool field[AREA_ARROWS];
	for (int k = 0; k < a->narrows; ++k) field[k] = arrow_field(a, a->arrow[k][2], a->arrow[k][0], a->arrow[k][1]);
	int n = 0;
	for (int k = 0; k < a->narrows; ++k)
		if (!field[k]) {
			if (n != k) memcpy(a->arrow[n], a->arrow[k], sizeof a->arrow[n]);
			++n;
		}
	a->narrows = n;
}

bool area_src_arrow_at(const AreaSrc *a, int X, int Y) {
	for (int k = 0; k < a->narrows; ++k)
		if ((!a->stacked || a->arrow[k][2] == a->level) && abs(X - a->arrow[k][0]) <= 16 && abs(Y - a->arrow[k][1]) <= 16) return true;
	return false;
}

/* The map's tiles, expanded to its picture where that is asked for */
static bool tiles_of(int rom, int group, int number, bool draw, AreaSrc *a) {
	if (!use_rom(rom)) return false;
	memset(a, 0, sizeof *a);
	a->group = group;
	a->number = number;
	a->rom = (int8_t)rom;
	if (decode_tiles(a, draw)) return true;
	area_src_free(a);
	return false;
}

static bool load(int rom, int group, int number, AreaSrc *a) {
	if (!tiles_of(rom, group, number, true, a)) return false;
	a->stacked = rom == 1 + XROM_BN5_DS_US && group == 0x90 && number == 14;
	decode_coords(a);
	decode_edges(a);
	/* (a Liberation map's panels' edges, its board's: its record's origin) */
	if (area_src_board(a, 0, 0) >= 0) { a->ex = -board.ox & 31; a->ey = -board.oy & 31; }
	decode_heights(a);
	decode_rings(a);
	find_arrows(a);
	return true;
}

bool area_src_tiles_as(int rom, int group, int number, AreaSrc *a) { return tiles_of(rom, group, number, false, a); }
bool area_src_picture(int rom, int group, int number, AreaSrc *a) { return tiles_of(rom, group, number, true, a); }

bool area_src_tiles(int group, int number, AreaSrc *a) {
	return area_src_tiles_as(SLOT_BN6, group, number, a);
}

bool area_src_load(int group, int number, AreaSrc *a) {
	return load(0, group, number, a);
}

bool area_src_load_x(int xrom, int group, int number, AreaSrc *a) {
	return xrom >= 0 && xrom < XROM_COUNT && load(xrom + 1, group, number, a);
}

/* Map a's tiles in one palette bank read as another's, the map drawn again
 * (area_src_load_as). */
static bool recolour(AreaSrc *a, uint32_t pairs) {
	if (!pairs) return true;
	uint8_t to[16];
	for (int k = 0; k < 16; ++k) to[k] = (uint8_t)k;
	for (uint32_t p = pairs; p; p >>= 8) to[p >> 4 & 15] = (uint8_t)(p & 15);
	size_t cells = (size_t)a->tw * a->th;
	for (int l = 0; l < a->layers; ++l)
		for (size_t i = 0; i < cells; ++i) a->tile[l][i] = (uint16_t)((a->tile[l][i] & 0x0FFF) | to[a->tile[l][i] >> 12] << 12);
	if (!use_rom(a->rom)) return false;
	uint32_t desc, ts, pal, tm;
	if (!map_desc(a->group, a->number, &desc, &ts, &pal, &tm)) return false;
	memset(a->idx, 0, cells * 64);
	memset(a->idx0, 0, cells * 64);
	memset(a->front, 0, cells * 64);
	return draw_map(a, ts, pal, tm);
}

bool area_src_load_as(int rom, int group, int number, uint32_t pairs, AreaSrc *a) {
	if (!load(rom, group, number, a)) return false;
	if (recolour(a, pairs)) return true;
	area_src_free(a);
	return false;
}

static void release_planes(AreaSrc *a) {
#ifdef __PSP__
	if (scratch && a->idx == scratch) {
		scratch = NULL;
		sceKernelVolatileMemUnlock(0);
		scePowerUnlock(0);
		a->idx = a->idx0 = a->front = NULL;
		return;
	}
#endif
	free(a->idx);
	free(a->idx0);
	free(a->front);
	a->idx = a->idx0 = a->front = NULL;
}

bool area_src_keep_image(AreaSrc *a) {
#ifdef __PSP__
	if (scratch && a->idx == scratch) {
		size_t n = (size_t)a->tw * a->th * 64;
		uint8_t *image = malloc(n);
		if (!image) return false;
		memcpy(image, a->idx, n);
		release_planes(a);
		a->idx = image;
		return true;
	}
#endif
	free(a->idx0);
	free(a->front);
	a->idx0 = a->front = NULL;
	return true;
}

void area_src_free(AreaSrc *a) {
	for (int l = 0; l < 2; ++l) free(a->tile[l]);
	release_planes(a);
	for (int k = 0; k < 4; ++k) free(a->sec[k]);
	free(a->hz);
	free(a->rings);
	memset(a, 0, sizeof *a);
}

uint32_t *area_src_argb(const AreaSrc *a, uint32_t empty) {
	size_t n = (size_t)a->tw * a->th * 64;
	uint32_t *px = malloc(n * sizeof *px);
	for (size_t i = 0; px && i < n; ++i) px[i] = a->idx[i] ? area_src_px(a, i) : empty;
	return px;
}

/* (each copy checked: a whole map's pixels twice, and a New 3DS ran short
 * of memory in the Undernet) */
static bool copy_parts(const AreaSrc *a, AreaSrc *c, bool zeroed) {
	int W = a->tw * 8, H = a->th * 8;
	size_t cells = (size_t)a->tw * a->th, n = (size_t)W * H;
	for (int k = 0; k < 4; ++k) { c->sec[k] = NULL; c->nsec[k] = 0; }
	c->tile[0] = c->tile[1] = NULL;
	c->hz = c->rings = NULL;
	c->idx = zeroed ? calloc(n, 1) : malloc(n);
	c->idx0 = zeroed ? calloc(n, 1) : malloc(n);
	c->front = zeroed ? calloc(n, 1) : malloc(n);
	bool ok = c->idx && c->idx0 && c->front;
	for (int l = 0; l < 2 && ok; ++l)
		if (a->tile[l]) ok = (c->tile[l] = calloc(cells, 2)) != NULL;
	if (a->hz && ok) ok = (c->hz = malloc((size_t)a->hw * a->hh)) != NULL;
	if (a->rings && ok) ok = (c->rings = malloc((size_t)a->rw * a->rh)) != NULL;
	if (!ok) area_src_free(c);
	return ok;
}

/* The mirror's panel edges, heights and rings, from a's (into m's hz and
 * rings, each a's size): cell (x, y) becomes (-y - 1, -x - 1) */
static void mirror_cells(const AreaSrc *a, AreaSrc *m) {
	m->ex = (32 - a->ey) & 31;
	m->ey = (32 - a->ex) & 31;
	for (int k = 0; k < a->narrows; ++k) { m->arrow[k][0] = (int16_t)-a->arrow[k][1]; m->arrow[k][1] = (int16_t)-a->arrow[k][0]; }
	if (a->hz) {
		m->hw = a->hh; m->hh = a->hw;
		m->hx0 = -(a->hy0 + a->hh); m->hy0 = -(a->hx0 + a->hw);
		for (int y = 0; y < a->hh; ++y)
			for (int x = 0; x < a->hw; ++x)
				m->hz[(size_t)(a->hw - 1 - x) * m->hw + (a->hh - 1 - y)] = a->hz[(size_t)y * a->hw + x];
	}
	if (a->rings) {
		m->rw = a->rh; m->rh = a->rw;
		m->rx0 = -(a->ry0 + a->rh); m->ry0 = -(a->rx0 + a->rw);
		for (int y = 0; y < a->rh; ++y)
			for (int x = 0; x < a->rw; ++x)
				m->rings[(size_t)(a->rw - 1 - x) * m->rw + (a->rh - 1 - y)] = a->rings[(size_t)y * a->rw + x];
	}
}

bool area_src_mirror(const AreaSrc *a, AreaSrc *m) {
	*m = *a;
	if (!copy_parts(a, m, false)) return false;   /* (the mirror is for tiles only: no sections) */
	int W = a->tw * 8, H = a->th * 8;
	for (int l = 0; l < 2; ++l) {
		if (!a->tile[l]) continue;
		for (int ty = 0; ty < a->th; ++ty)
			for (int tx = 0; tx < a->tw; ++tx)
				m->tile[l][ty * a->tw + (a->tw - 1 - tx)] = a->tile[l][ty * a->tw + tx] ^ 0x400;
	}
	for (int y = 0; y < H; ++y)
		for (int x = 0; x < W; ++x) {
			m->idx[(size_t)y * W + (W - 1 - x)] = a->idx[(size_t)y * W + x];
			m->idx0[(size_t)y * W + (W - 1 - x)] = a->idx0[(size_t)y * W + x];
			m->front[(size_t)y * W + (W - 1 - x)] = a->front[(size_t)y * W + x];
		}
	mirror_cells(a, m);
	return true;
}

bool area_src_raise(const AreaSrc *a, int z, AreaSrc *r) {
	*r = *a;
	if (!copy_parts(a, r, true)) return false;
	int W = a->tw * 8, H = a->th * 8, rows = z / 8;
	for (int l = 0; l < 2; ++l) {
		if (!a->tile[l]) continue;
		for (int ty = rows; ty < a->th; ++ty)
			memcpy(r->tile[l] + (size_t)ty * a->tw, a->tile[l] + (size_t)(ty - rows) * a->tw, (size_t)a->tw * 2);
	}
	for (int y = z; y < H; ++y) {
		memcpy(r->idx + (size_t)y * W, a->idx + (size_t)(y - z) * W, (size_t)W);
		memcpy(r->idx0 + (size_t)y * W, a->idx0 + (size_t)(y - z) * W, (size_t)W);
		memcpy(r->front + (size_t)y * W, a->front + (size_t)(y - z) * W, (size_t)W);
	}
	if (a->hz) memcpy(r->hz, a->hz, (size_t)a->hw * a->hh);
	if (a->rings) memcpy(r->rings, a->rings, (size_t)a->rw * a->rh);
	r->level = z;
	return true;
}

/* ---- the same views made in place (docs/engine/emulation/3ds-memory.md) ----
 * A map learned and let go needs no copy of its tiles and pixels for its
 * mirror image or a raised view: they are turned in place and turned back.
 * A copy was a whole map's pixels twice, and the New 3DS's heap held a
 * map, a raised view and that view's mirror at once only just. */

/* A plane's rows turned left to right, four pixels at a time from both ends
 * (a map's rows are whole tiles; byte by byte, the planes of an area's
 * maps took a second on a PSP) */
static void flip_rows(uint8_t *plane, int W, int H) {
	for (int y = 0; y < H; ++y)
		for (uint8_t *l = plane + (size_t)y * W, *r = l + W - 4; l < r; l += 4, r -= 4) {
			uint32_t a, b;
			memcpy(&a, __builtin_assume_aligned(l, 4), 4);
			memcpy(&b, __builtin_assume_aligned(r, 4), 4);
			if (!(a | b)) continue;
			a = __builtin_bswap32(a);
			b = __builtin_bswap32(b);
			memcpy(__builtin_assume_aligned(l, 4), &b, 4);
			memcpy(__builtin_assume_aligned(r, 4), &a, 4);
		}
}

/* (a map's tiles and pixels flipped left-right, as area_src_mirror's copy
 * holds them; again, back as they were) */
static void flip_in_place(const AreaSrc *a) {
	int W = a->tw * 8, H = a->th * 8;
	for (int l = 0; l < 2; ++l) {
		if (!a->tile[l]) continue;
		for (int ty = 0; ty < a->th; ++ty) {
			uint16_t *row = a->tile[l] + (size_t)ty * a->tw;
			for (int i = 0, j = a->tw - 1; i <= j; ++i, --j) {
				uint16_t t = row[i];
				row[i] = row[j] ^ 0x400;
				row[j] = t ^ 0x400;
			}
		}
	}
	flip_rows(a->idx, W, H);
	flip_rows(a->idx0, W, H);
	flip_rows(a->front, W, H);
}

bool area_src_mirror_in(AreaSrc *a, AreaSrc *m) {
	*m = *a;
	for (int k = 0; k < 4; ++k) { m->sec[k] = NULL; m->nsec[k] = 0; }   /* (tiles only, as area_src_mirror's) */
	m->hz = m->rings = NULL;
	m->held = NULL;
	if ((a->hz && !(m->hz = malloc((size_t)a->hw * a->hh))) || (a->rings && !(m->rings = malloc((size_t)a->rw * a->rh)))) {
		free(m->hz);
		memset(m, 0, sizeof *m);
		return false;
	}
	flip_in_place(a);
	mirror_cells(a, m);
	return true;
}

void area_src_mirror_end(AreaSrc *a, AreaSrc *m) {
	if (!m->idx) return;
	flip_in_place(a);
	for (int k = 0; k < 4; ++k) free(m->sec[k]);
	free(m->hz);
	free(m->rings);
	memset(m, 0, sizeof *m);
}

/* (the rows a raised view moves past the map's foot, kept to put back:
 * each layer's tile rows, then each pixel plane's rows) */
static size_t raise_rows(const AreaSrc *a, int z, int *rows, int *zz) {
	int H = a->th * 8;
	*zz = z < H ? z : H;
	*rows = z / 8 < a->th ? z / 8 : a->th;
	return (size_t)*rows * a->tw * 2 * 2 + (size_t)*zz * a->tw * 8 * 3;
}

/* A plane's first `n` rows moved `by` rows on, the last of them first
 * (newlib's memmove goes backwards a byte at a time, on a PSP a fifteenth
 * of learning an area) */
static void rows_on(void *plane, size_t row, int n, int by) {
	uint8_t *p = plane;
	while (by && n-- > 0) memcpy(p + (size_t)(n + by) * row, p + (size_t)n * row, row);
}

bool area_src_raise_in(AreaSrc *a, int z, AreaSrc *r) {
	*r = *a;
	for (int k = 0; k < 4; ++k) { r->sec[k] = NULL; r->nsec[k] = 0; }   /* (as area_src_raise's) */
	int rows, zz, W = a->tw * 8, H = a->th * 8;
	uint8_t *held = malloc(raise_rows(a, z, &rows, &zz) + 1), *at = held;
	if (!held) { memset(r, 0, sizeof *r); return false; }
	size_t trow = (size_t)a->tw * 2;
	for (int l = 0; l < 2; ++l) {
		if (a->tile[l]) memcpy(at, a->tile[l] + (size_t)(a->th - rows) * a->tw, (size_t)rows * trow);
		at += (size_t)rows * trow;
		if (!a->tile[l]) continue;
		rows_on(a->tile[l], trow, a->th - rows, rows);
		memset(a->tile[l], 0, (size_t)rows * trow);
	}
	uint8_t *plane[3] = { a->idx, a->idx0, a->front };
	for (int k = 0; k < 3; ++k) {
		size_t row = (size_t)W;
		uint8_t *p = plane[k];
		if (p) {
			memcpy(at, p + (size_t)(H - zz) * row, (size_t)zz * row);
			rows_on(p, row, H - zz, zz);
			memset(p, 0, (size_t)zz * row);
		}
		at += (size_t)zz * row;
	}
	r->held = held;
	r->level = z;
	return true;
}

void area_src_raise_end(AreaSrc *a, AreaSrc *r) {
	uint8_t *at = r->held;
	if (!at) return;
	int rows, zz, W = a->tw * 8, H = a->th * 8;
	raise_rows(a, r->level, &rows, &zz);
	size_t trow = (size_t)a->tw * 2;
	for (int l = 0; l < 2; ++l) {
		if (a->tile[l]) {
			memmove(a->tile[l], a->tile[l] + (size_t)rows * a->tw, (size_t)(a->th - rows) * trow);
			memcpy(a->tile[l] + (size_t)(a->th - rows) * a->tw, at, (size_t)rows * trow);
		}
		at += (size_t)rows * trow;
	}
	uint8_t *plane[3] = { a->idx, a->idx0, a->front };
	for (int k = 0; k < 3; ++k) {
		size_t row = (size_t)W;
		uint8_t *p = plane[k];
		if (p) {
			memmove(p, p + (size_t)zz * row, (size_t)(H - zz) * row);
			memcpy(p + (size_t)(H - zz) * row, at, (size_t)zz * row);
		}
		at += (size_t)zz * row;
	}
	free(r->held);
	memset(r, 0, sizeof *r);
}
