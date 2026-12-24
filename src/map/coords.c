/* A layer's coordinate data (bn6f decompressCoordEventData): a 16-byte
 * header of four section offsets, then LZ77 data. Sections 0 (walls) and 3
 * (triggers) hold a count, (key, offset) entries sorted by key and 4-byte
 * shapes (lowest z, value, height, type); key = (y / 8 + 127) * 254 +
 * x / 8 + 127. Walls: types 1 NE, 2 SW, 3 SE, 4 NW edges and 5 E, 6 S, 7 N,
 * 8 W outer corners. Triggers: an original warp pad is 3x3 cells, types 9-C
 * at the corners and 0x11 elsewhere, the value its warp index (see
 * docs/rom/); a layer's covers the pad's square whole. */
#include "coords.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bytes.h"
#include "debug.h"
#include "emu.h"
#include "hall_map.h"
#include "lz.h"
#include "netmap.h"

#define COORD_AT FREE_COORDS          /* generated coordinate data */
#define TOWN_COORD_AT FREE_TOWN_COORDS      /* the town's */

/* (the bytes the last coordinate data took, a layer's or the town's: the
 * layers' sizes) */
static size_t layer_bytes;

/* One cell's shape: key, then lowest z, value, height, type. */
typedef struct { uint16_t key; uint8_t shape[4]; } Cell;

static int cmp_cell(const void *a, const void *b) {
	const Cell *x = a, *y = b;
	return x->key != y->key ? (x->key < y->key ? -1 : 1) : x->shape[3] - y->shape[3];
}

static uint16_t key_of(int cx, int cy) { return (uint16_t)((cy + 127) * 254 + (cx + 127)); }

static Cell cell(int cx, int cy, int z, int value, int height, int type) {
	Cell c = { key_of(cx, cy), { (uint8_t)z, (uint8_t)value, (uint8_t)height, (uint8_t)type } };
	return c;
}

static Cell from(const CoordCell *c) {
	Cell o = { key_of(c->x >> 3, c->y >> 3), { (uint8_t)c->z, c->value, c->height, c->type } };
	return o;
}

/* The floor the walls ring: a layer by level, the town, or Lan's HP. */
/* The HP never crosses under itself. One outside wall can span the
 * walk and terrace, including the full length of a ramp. */
static int fixed_rise;
static bool (*fixed_floor)(int cx, int cy);
static bool floor_at(int cx, int cy, int level) { return fixed_floor ? fixed_floor(cx, cy) : netmap_floor_cell(cx, cy, level); }

/* What walls() asks of the cells it looks at, -127 to 126 each way (the
 * ring round its -126 to 125): floor of the level, the ground's floor
 * raised over it where the layer rises, a stair; asked once a cell rather
 * than up to fourteen times, which was 0.2 billion instructions a layer
 * (docs/devtools/profiling.md). */
#define SPAN 254
enum { G_FLOOR = 1, G_RAISED = 2, G_STAIR = 4 };
static uint8_t ground[SPAN * SPAN];
#define G(x, y) ground[((y) + 127) * SPAN + (x) + 127]

/* (*x0 to *x1 and *y0 to *y1: the cells that have any of it, x1 < x0 none) */
static void ground_fill(int level, int rise, int *x0, int *x1, int *y0, int *y1) {
	*x0 = *y0 = 127;
	*x1 = *y1 = -128;
	for (int cy = -127; cy < 127; ++cy)
		for (int cx = -127; cx < 127; ++cx) {
			uint8_t is = (uint8_t)((floor_at(cx, cy, level) ? G_FLOOR : 0) | (!level && rise && floor_at(cx, cy, 1) ? G_RAISED : 0) |
				(rise && netmap_stair_cell(cx, cy) ? G_STAIR : 0));
			G(cx, cy) = is;
			if (!is) continue;
			if (cx < *x0) *x0 = cx;
			if (cx > *x1) *x1 = cx;
			if (cy < *y0) *y0 = cy;
			*y1 = cy;
		}
}

/* A cell with floor on two sides round a corner (a walkway's mouth; `m` the
 * sides with floor: -X, +X, -Y, +Y) has the corner's type, as the originals
 * have it there: two edges in one cell, the game took either, and the
 * mouth's side pushed MegaMan out sideways or held him. 0 where it is none. */
static int mouth(int m) {
	static const int corner[2][2] = { { 5, 7 }, { 6, 8 } };   /* [+X][+Y] */
	if (!(m & 3) || (m & 3) == 3 || !(m & 12) || (m & 12) == 12) return 0;
	return corner[(m & 2) != 0][(m & 8) != 0];
}

/* The wall cells around the floor of `level`, 8 high from z. Walls beside
 * a stair rise with it from the ground (the original's are 10 higher than
 * the climb), and the ground has none where a stair's top meets the raised
 * floor. */
static int walls(Cell *w, int cap, int level, int z, int rise) {
	/* edges (types 1-4), else the first outer corner (7, 5, 6, 8) */
	static const int dir[8][3] = {
		{ -1, 0, 1 }, { 1, 0, 2 }, { 0, -1, 3 }, { 0, 1, 4 },
		{ -1, 1, 7 }, { -1, -1, 5 }, { 1, -1, 6 }, { 1, 1, 8 },
	};
	int x0, x1, y0, y1;
	ground_fill(level, rise, &x0, &x1, &y0, &y1);
	int height = fixed_rise ? fixed_rise + 10 : 8;
	int n = 0;
	for (int cy = y0 > -126 ? y0 - 1 : -126; cy <= y1 + 1 && cy < 126; ++cy)
		for (int cx = x0 > -126 ? x0 - 1 : -126; cx <= x1 + 1 && cx < 126; ++cx) {
			if (G(cx, cy) & (G_FLOOR | G_RAISED)) continue;
			int m = 0;
			for (int k = 0; k < 4; ++k)
				if ((G(cx + dir[k][0], cy + dir[k][1]) & (G_FLOOR | G_STAIR)) == G_FLOOR) m |= 1 << k;
			if (mouth(m) && n < cap) {
				w[n++] = cell(cx, cy, z, 0, height, mouth(m));
				continue;
			}
			bool edge = false;
			for (int k = 0; k < 8 && n < cap; ++k) {
				if (k >= 4 && edge) break;
				int nx = cx + dir[k][0], ny = cy + dir[k][1];
				if (!(G(nx, ny) & G_FLOOR)) continue;
				if (k < 4) edge = true;
				bool by_stair = G(nx, ny) & G_STAIR;
				if (by_stair && level) { if (k >= 4) break; continue; }   /* the ground's wall covers it */
				w[n++] = by_stair ? cell(cx, cy, 0, 0, rise + 10, dir[k][2]) : cell(cx, cy, z, 0, height, dir[k][2]);
				if (k >= 4) break;
			}
		}
	return n;
}

/* A warp pad's trigger cells: every cell whose middle lies within 26
 * units of the pad's (37 round a centre in a cell's middle), round like
 * the drawn ring, which reaches some 18. The originals' 3x3 reaches 12
 * units and cuts the ring's top, bottom and sides on screen: MegaMan
 * stood on the pad's rim, the sprite over its middle, and stayed. A
 * square reaching less on some sides left a playtester standing on the
 * drawn ring: below it (world -X and +Y), his sprite over its lower rim;
 * walking right onto it, on its left rim; coming down from the screen's
 * top right, his feet on its upper rim 24 units out. */
#define PAD_CELLS 49
#define PAD_REACH 26
static int pad(Cell *t, const CoordPad *p) {
	int n = 0;
	for (int cy = (p->y - 32) >> 3; cy <= (p->y + 32) >> 3; ++cy)   /* (arithmetic shift: floor) */
		for (int cx = (p->x - 32) >> 3; cx <= (p->x + 32) >> 3 && n < PAD_CELLS; ++cx) {
			int dx = cx * 8 + 4 - p->x, dy = cy * 8 + 4 - p->y;
			if (dx * dx + dy * dy <= PAD_REACH * PAD_REACH) t[n++] = cell(cx, cy, 0, p->index, 8, 0x11);
		}
	return n;
}

/* count, (key, offset) entries sorted by key, then the shapes; offsets
 * count from just past the count */
static size_t section(uint8_t *d, Cell *c, int n) {
	qsort(c, (size_t)n, sizeof *c, cmp_cell);
	put32(d, (uint32_t)n);
	for (int i = 0; i < n; ++i) {
		put16(d + 4 + i * 4, c[i].key);
		put16(d + 6 + i * 4, (uint32_t)(n * 4 + i * 4));
		for (int k = 0; k < 4; ++k) d[4 + n * 4 + i * 4 + k] = c[i].shape[k];
	}
	return 4 + (size_t)n * 8;
}

static void debug_print(const Cell *w, int n) {
	for (int cy = -20; cy < 36; ++cy) {
		char line[57];
		for (int cx = -20; cx < 36; ++cx) {
			char c = netmap_floor_cell(cx, cy, 0) ? '.' : netmap_floor_cell(cx, cy, 1) ? ':' : ' ';
			for (int i = 0; i < n; ++i) if (w[i].key == key_of(cx, cy)) c = (char)('0' + w[i].shape[3]);
			line[cx + 20] = c;
		}
		line[56] = 0;
		fprintf(stderr, "%4d %s\n", cy * 8, line);
	}
}

/* Rush's gaps' mouths (issue #14): the floor's edges as they stand with
 * each gap shut, within the gap's panels, flagged 0xFF less the gap's
 * index so the wall is off while its event (0x1640 + flag & 0x7F) is set,
 * which Rush lying in the gap sets each frame (bn6f's wall test, Gregar
 * 0x08030BD0). A cell walled with the gap open too, at a mouth's corner,
 * keeps that wall alone: of two in one cell the game takes either. */
static int gap_mouths(Cell *w, int cap, int rise, const Cell *open, int nopen) {
	enum { SHUT_MAX = 16384 };
	static Cell shut[SHUT_MAX];
	static uint8_t walled[254 * 254];
	if (!netmap_gap_any()) return 0;
	memset(walled, 0, sizeof walled);
	for (int i = 0; i < nopen; ++i) walled[open[i].key] = 1;
	netmap_gaps_shut(true);
	int ns = walls(shut, SHUT_MAX, 0, 0, rise), n = 0;
	netmap_gaps_shut(false);
	for (int i = 0; i < ns && n < cap; ++i) {
		int cx = (int)(shut[i].key % 254) - 127, cy = (int)(shut[i].key / 254) - 127, g = netmap_gap_at(cx, cy);
		if (!g || walled[shut[i].key]) continue;
		w[n] = shut[i];
		w[n++].shape[1] = (uint8_t)(0x100 - g);
	}
	return n;
}

static bool write_at(uint32_t at, uint32_t end, uint32_t slot, const CoordPad *pads, int npads, const CoordExtra *extra);

bool coords_write(uint32_t slot, const CoordPad *pads, int npads, const CoordExtra *extra) {
	fixed_floor = NULL;
	return write_at(COORD_AT, FREE_COORDS_END, slot, pads, npads, extra);
}

size_t coords_layer_bytes(void) { return layer_bytes; }

static uint32_t last_hash;

uint32_t coords_last_hash(void) { return last_hash; }

static uint32_t fnv1a(const uint8_t *p, size_t n) {
	uint32_t h = 2166136261u;
	for (size_t i = 0; i < n; ++i) h = (h ^ p[i]) * 16777619u;
	return h;
}

bool coords_write_town(uint32_t slot, bool (*floor)(int cx, int cy), const CoordExtra *extra) {
	fixed_floor = floor;
	bool ok = write_at(TOWN_COORD_AT, FREE_TOWN_COORDS_END, slot, NULL, 0, extra);
	fixed_floor = NULL;
	return ok;
}

bool coords_write_cafe(uint32_t slot, bool (*floor)(int cx, int cy), const CoordExtra *extra) {
	fixed_floor = floor;
	bool ok = write_at(FREE_CAFE_WALLS, FREE_CAFE_WALLS_END, slot, NULL, 0, extra);
	fixed_floor = NULL;
	return ok;
}

bool coords_write_camp(uint32_t slot, bool (*floor)(int cx, int cy)) {
	fixed_floor = floor;
	bool ok = write_at(FREE_CAMP_WALLS, FREE_CAMP_WALLS_END, slot, NULL, 0, NULL);
	fixed_floor = NULL;
	return ok;
}

bool coords_write_hall(uint32_t slot, bool (*floor)(int cx, int cy), const CoordExtra *extra) {
	fixed_floor = floor;
	bool ok = write_at(FREE_KEYNOTE_HALL + HALL_WALLS, FREE_KEYNOTE_HALL + HALL_FOLK, slot, NULL, 0, extra);
	fixed_floor = NULL;
	return ok;
}

bool coords_write_hp(bool den, uint32_t slot, bool (*floor)(int cx, int cy), int rise, const CoordExtra *extra) {
	fixed_floor = floor;
	fixed_rise = rise;
	bool ok = write_at(den ? FREE_DEN_WALLS : FREE_HP_WALLS, den ? FREE_DEN_WALLS_END : FREE_HP_WALLS_END, slot, NULL, 0, extra);
	fixed_rise = 0;
	fixed_floor = NULL;
	return ok;
}

static bool raw_only;

bool coords_write_raw(uint32_t slot, const CoordExtra *extra) {
	raw_only = true;
	bool ok = write_at(TOWN_COORD_AT, FREE_TOWN_COORDS_END, slot, NULL, 0, extra);
	raw_only = false;
	return ok;
}

/* The data written and the map's pointer at it, within its region; told
 * always where it is not: the layers' region is sized by the largest layer
 * over 300 seeds, and one past it is not built
 * (docs/engine/emulation/free-space.md, Fail loudly). */
static bool put(uint32_t at_bus, uint32_t end_bus, uint32_t slot, const uint8_t *data, size_t n) {
	if (n > end_bus - at_bus) {
		fprintf(stderr, "coords: %u bytes of coordinate data, past their region's %u at %08x: not written\n", (unsigned)n,
			(unsigned)(end_bus - at_bus), (unsigned)at_bus);
		return false;
	}
	emu_write(at_bus, data, n);
	emu_write32(0x08000000u + slot, at_bus);
	return true;
}

enum { WALLS_MAX = 16384, TRIGGERS_MAX = PAD_CELLS * 16 };

static int wall_cells(Cell *sec, const CoordExtra *extra) {
	int n = 0;
	int rise = fixed_floor || raw_only ? 0 : netmap_rise();
	if (!raw_only) n = walls(sec, WALLS_MAX, 0, 0, rise);
	if (!fixed_floor && !raw_only) n += gap_mouths(sec + n, WALLS_MAX - n, rise, sec, n);
	if (rise) n += walls(sec + n, WALLS_MAX - n, 1, rise, rise);
	/* a prop's walls in place of the floor's own at their cells */
	if (extra && extra->nover) {
		static uint8_t taken[254 * 254];
		memset(taken, 0, sizeof taken);
		for (int i = 0; i < extra->nover; ++i) taken[from(&extra->over[i]).key] = 1;
		int k = 0;
		for (int i = 0; i < n; ++i)
			if (!taken[sec[i].key]) sec[k++] = sec[i];
		n = k;
		for (int i = 0; i < extra->nover && n < WALLS_MAX; ++i) sec[n++] = from(&extra->over[i]);
	}
	return n;
}

static bool write_at(uint32_t at_bus, uint32_t end_bus, uint32_t slot, const CoordPad *pads, int npads, const CoordExtra *extra) {
	/* Serialize each section before reusing its sorting space. */
	static Cell sec[WALLS_MAX];
	int n = wall_cells(sec, extra);
	size_t cells = (size_t)n + (npads ? TRIGGERS_MAX : 0);
	if (extra) for (int s = 0; s < 4; ++s) cells += (size_t)extra->n[s];
	uint8_t *d = calloc(32 + cells * 8, 1);
	if (!d) return false;
	size_t at[4], len = 0;
	for (int s = 0; s < 4; ++s) {
		if (s == 3)
			for (int i = 0; i < npads && n + PAD_CELLS <= TRIGGERS_MAX; ++i) n += pad(sec + n, &pads[i]);
		/* raised floor heights, stairs' ramps, walls and layer priorities */
		if (extra)
			for (int i = 0; i < extra->n[s] && n < WALLS_MAX; ++i) sec[n++] = from(&extra->cells[s][i]);
		if (!s && emu_debug_on() && !fixed_floor && !raw_only) debug_print(sec, n);
		at[s] = len;
		len += section(d + len, sec, n);
		n = 0;
	}
	uint8_t *out = malloc(16 + len + len / 8 + 16);
	if (!out) { free(d); return false; }
	for (int s = 0; s < 4; ++s) put32(out + s * 4, (uint32_t)at[s]);
	size_t lz = lz_literal(d, len, out + 16);
	layer_bytes = 16 + lz;
	last_hash = fnv1a(out, layer_bytes);
	bool fits = put(at_bus, end_bus, slot, out, 16 + lz);
	free(out);
	free(d);
	return fits;
}
