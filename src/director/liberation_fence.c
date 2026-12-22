/* A liberation's board fenced (liberation.h): MegaMan walks the board as
 * BN6 walks him, and a panel he may not walk holds him back as a wall
 * would, as BN5's board holds its Navis back (docs/game/liberation/: BN5
 * lays its walls again round every panel he walks as the board changes).
 * Every panel that is not walked when the board is made (dark, an item's,
 * a DarkHole, the Darkloid's ring and his panel), and every clean one a
 * Bladia may darken by stepping onto it, gets walls of BN6's own on its
 * cells that border another panel's floor, written with the layer's own.
 * Their value names one of two of BN6's map events (a wall whose value
 * has bit 7 set is skipped while event 0x1640 + its low bits is set; Rush's
 * gaps' walls, docs/rom/): FENCE_SHUT, never set, so the wall
 * stands, or FENCE_OPEN, set each frame (entering a map clears it), so it
 * is skipped. As panels are liberated, or darkened again, each panel's
 * walls are switched between the two in BN6's coordinate data in RAM
 * (BN6_MAP_COORDS, read in place), so no board has more fences than BN6's
 * events allow, however many panels it holds.
 *
 * Two walked panels that touch at a corner alone, the panels beside it dark
 * or none, are no way: the walls of a corner push MegaMan round it, from
 * the one panel onto the other, and he passed between two dark panels as
 * if there were none. BN5 shuts such a corner with a wall across half of
 * the walked panel's own corner cell (BN5_LIB_EDGE_TABLES' look 2), and so
 * does each of the two here. The game takes one wall a cell: a panel's wall
 * there turns from its ring's to the corner's as it is walked. */
#include "liberation.h"

#include <stdio.h>
#include <string.h>

#include "bn6_map.h"
#include "debug.h"
#include "director_state.h"
#include "emu.h"
#include "flags.h"
#include "liberation_state.h"
#include "liberation_team.h"
#include "netmap.h"

#define FENCE_EVENT   0x1640   /* BN6's map events: a wall of value 0x80 + n is off while 0x1640 + n is set */
/* (0x80 + 0-7 are the Link Navi obstacles' walls, blockers.c; 0x7E-0x7F
 * Rush's gaps', coords.c) */
#define FENCE_SHUT    0x60     /* never set: the wall stands */
#define FENCE_OPEN    0x61     /* set each frame: the wall is skipped */
#define FENCE_WALLS   4096     /* nm_extra's room for a section's cells */
#define COORD_MAX     16384    /* coords.c's walls a section at most */
#define FENCE_ROOM    1500     /* walls round panels at most, a Bladia's clean ones among them: with the layer's own and the corners' the data ends by 0x0202CB74, short of BN6's text at 0x0202DA00 */

static bool blocking(int k) { return k == LIB_DARK || k == LIB_ITEM || k == LIB_HOLE || k == LIB_RING || k == LIB_BOSS || k == LIB_BAR || k == LIB_TRAP || k == LIB_BONUS; }

/* The fence's walls as written, and where BN6's coordinate data holds each
 * once the map is entered (found: the walls' section's count and every
 * fence wall's entry, its key checked before each write) */
static struct {
	int n;                         /* walls written */
	uint16_t key[FENCE_WALLS];     /* each wall's cell, as BN6 keys it */
	uint8_t px[FENCE_WALLS], py[FENCE_WALLS];
	uint8_t ring[FENCE_WALLS];     /* its type round its panel while that is not walked, 0 none */
	uint8_t corner[FENCE_WALLS];   /* ... across its panel's corner while it is (CORNER_WALL on), 0 none */
	uint32_t count;                /* the section's count where they were found, 0 not yet */
	uint16_t at[FENCE_WALLS];      /* each one's entry in the section */
	bool held[MAP_H][MAP_W];       /* the panels not walked now: no floor, or fenced and dark */
} F;

/* The board panel a wall cell (8 world units) lies in, by its middle */
static bool cell_panel(int cx, int cy, int *x, int *y) {
	return netmap_panel(cx * 8 + 4, cy * 8 + 4, x, y) && *x >= 0 && *y >= 0 && *x < MAP_W && *y < MAP_H;
}

/* Floor of the layer in panel (px, py), or outside it */
static bool floor_of(int cx, int cy, int px, int py, bool in) {
	int x, y;
	return netmap_floor_cell(cx, cy, 0) && cell_panel(cx, cy, &x, &y) && (x == px && y == py) == in;
}
static bool floor_else(int cx, int cy, int px, int py) { return floor_of(cx, cy, px, py, false); }

/* Cell (cx, cy) of panel (px, py), where it meets another panel's floor:
 * its wall as coords.c's walls() would set it there (an edge naming the
 * floor's side, a corner where floor lies round it) */
static int fence_type(int cx, int cy, int px, int py) {
	static const int dir[8][3] = {
		{ -1, 0, 1 }, { 1, 0, 2 }, { 0, -1, 3 }, { 0, 1, 4 },
		{ -1, 1, 7 }, { -1, -1, 5 }, { 1, -1, 6 }, { 1, 1, 8 },
	};
	int m = 0;
	for (int k = 0; k < 4; ++k) if (floor_else(cx + dir[k][0], cy + dir[k][1], px, py)) m |= 1 << k;
	if ((m & 3) && (m & 3) != 3 && (m & 12) && (m & 12) != 12) {
		static const int corner[2][2] = { { 5, 7 }, { 6, 8 } };
		return corner[(m & 2) != 0][(m & 8) != 0];
	}
	for (int k = 0; k < 8; ++k)
		if (floor_else(cx + dir[k][0], cy + dir[k][1], px, py)) return dir[k][2];
	return 0;
}

/* The walls across half a cell, the first CORNER_WALL, by the corner of it
 * each fills (world x, y): the same corner of the panel whose cell it is */
#define CORNER_WALL 9
static const int corner_way[4][2] = { { 1, 1 }, { -1, 1 }, { 1, -1 }, { -1, -1 } };

/* Whether panel (x, y) has floor, the board's or not */
static bool panel_floor(int x, int y) {
	int wx, wy;
	if (x < 0 || y < 0 || x >= MAP_W || y >= MAP_H) return false;
	netmap_world(x, y, &wx, &wy);
	return netmap_floor_cell(wx >> 3, wy >> 3, 0);
}

static bool held(int x, int y) { return x < 0 || y < 0 || x >= MAP_W || y >= MAP_H || F.held[y][x]; }

/* The panel across that corner of panel (x, y) (grid x is world y, grid y
 * world -x), and whether both panels beside it are held */
static bool corner_alone(int type, int x, int y, int *ax, int *ay) {
	*ax = x + corner_way[type - CORNER_WALL][1];
	*ay = y - corner_way[type - CORNER_WALL][0];
	return held(*ax, y) && held(x, *ay);
}

/* ... and both walked, with no other way between them: its wall stands */
static bool corner_shut(int type, int x, int y) {
	int ax, ay;
	return !held(x, y) && corner_alone(type, x, y, &ax, &ay) && !held(ax, ay);
}

/* The wall that shuts panel (px, py)'s corner on its cell (cx, cy), 0 none:
 * the cell is no corner of it, or the corner never the only way (F.held as
 * the board is made: every panel that can be held) */
static int corner_type(int cx, int cy, int px, int py) {
	for (int k = 0; k < 4; ++k) {
		if (floor_of(cx + corner_way[k][0], cy, px, py, true) || floor_of(cx, cy + corner_way[k][1], px, py, true)) continue;
		int ax, ay;
		return corner_alone(CORNER_WALL + k, px, py, &ax, &ay) && panel_floor(ax, ay) ? CORNER_WALL + k : 0;
	}
	return 0;
}

/* The walls round panel (x, y) */
static int ring_walls(int x, int y) {
	int wx, wy, n = 0;
	netmap_world(x, y, &wx, &wy);
	for (int cy = (wy >> 3) - 3; cy <= (wy >> 3) + 3; ++cy)
		for (int cx = (wx >> 3) - 3; cx <= (wx >> 3) + 3; ++cx) n += floor_of(cx, cy, x, y, true) && fence_type(cx, cy, x, y);
	return n;
}

/* The clean panels a Bladia may darken, stepping onto them, fenced too: the
 * nearest one by the walk first, as many as FENCE_ROOM holds; how many */
static int fence_by_bladia(void) {
	static const int way[4][2] = { { 1, 0 }, { 0, 1 }, { -1, 0 }, { 0, -1 } };
	static uint16_t q[MAP_W * MAP_H];
	static bool seen[MAP_H][MAP_W];
	int head = 0, tail = 0, n = 0, walls = 0;
	memset(seen, 0, sizeof seen);
	for (int u = 1; u < LB.b.nunits; ++u) {
		const LibUnit *b = &LB.b.unit[u];
		if (b->kind == UNIT_BLADIA) seen[b->y][b->x] = true, q[tail++] = (uint16_t)(b->y * MAP_W + b->x);
	}
	if (!tail) return 0;
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x) walls += LB.fence[y][x] ? ring_walls(x, y) : 0;
	while (head < tail) {
		int x = q[head] % MAP_W, y = q[head] / MAP_W;
		++head;
		if (!LB.fence[y][x]) {
			if ((walls += ring_walls(x, y)) > FENCE_ROOM) break;
			LB.fence[y][x] = 1, ++n;
		}
		for (int d = 0; d < 4; ++d) {
			int nx = x + way[d][0], ny = y + way[d][1];
			if (nx < 0 || ny < 0 || nx >= MAP_W || ny >= MAP_H || seen[ny][nx] || LB.b.kind[ny][nx] == LIB_VOID) continue;
			seen[ny][nx] = true;
			q[tail++] = (uint16_t)(ny * MAP_W + nx);
		}
	}
	return n;
}

/* (the board is made on the map's floor as built, lib_layer_made: every
 * panel of it has floor) */
void lib_fence_build(void) {
	memset(LB.fence, 0, sizeof LB.fence);
	F.n = 0;
	F.count = 0;
	if (!LB.on) return;
	int n = 0, corners = 0;
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x)
			if (blocking(LB.b.kind[y][x])) LB.fence[y][x] = 1, ++n;
	int clean = fence_by_bladia();
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x) F.held[y][x] = LB.fence[y][x] || !panel_floor(x, y);
	static CoordCell walls[FENCE_WALLS];
	for (int cy = -126; cy < 126; ++cy)
		for (int cx = -126; cx < 126; ++cx) {
			int px, py;
			if (!netmap_floor_cell(cx, cy, 0) || !cell_panel(cx, cy, &px, &py) || LB.b.kind[py][px] == LIB_VOID) continue;
			int ring = LB.fence[py][px] ? fence_type(cx, cy, px, py) : 0, corner = corner_type(cx, cy, px, py);
			if ((!ring && !corner) || F.n >= FENCE_WALLS) continue;
			/* (a clean panel's off from the start: lib_fence_update) */
			int value = 0x80 | (ring && blocking(LB.b.kind[py][px]) ? FENCE_SHUT : FENCE_OPEN);
			walls[F.n] = (CoordCell){ (int16_t)(cx * 8), (int16_t)(cy * 8), 0, (uint8_t)value, 8, (uint8_t)(ring ? ring : corner) };
			F.key[F.n] = (uint16_t)((cy + 127) * BN6_COORD_KEY_SPAN + cx + 127);
			F.px[F.n] = (uint8_t)px, F.py[F.n] = (uint8_t)py;
			F.ring[F.n] = (uint8_t)ring, F.corner[F.n] = (uint8_t)corner;
			corners += corner != 0;
			++F.n;
		}
	netmap_add_walls(walls, F.n);

	if (emu_debug_on()) fprintf(stderr, "liberation: %d panels fenced, %d clean ones a Bladia may darken, %d walls, %d of them on corners\n", n, clean, F.n, corners);
}

/* The section's entry of the wall on cell `key` with a fence's value, from
 * `from` on (its keys ascend), -1 none */
static int entry_of(uint32_t count, uint16_t key, uint32_t from) {
	uint32_t shapes = BN6_COORD_ENTRIES + count * BN6_COORD_ENTRY;
	for (uint32_t i = from; i < count; ++i) {
		uint16_t k = emu_read16(BN6_COORD_ENTRIES + i * BN6_COORD_ENTRY);
		if (k > key) break;
		uint8_t v = emu_read8(shapes + i * BN6_COORD_ENTRY + BN6_COORD_VALUE);
		if (k == key && (v == (0x80 | FENCE_SHUT) || v == (0x80 | FENCE_OPEN))) return (int)i;
	}
	return -1;
}

/* Every fence wall's entry in the map's coordinate data, once it is ours
 * (all found, in the order written: keys ascending) */
static bool fence_find(void) {
	uint32_t count = emu_read32(BN6_MAP_COORDS);
	if (count < (uint32_t)F.n || count > COORD_MAX) return false;
	/* (written by cell rows, y then x: their keys ascend as the section's) */
	uint32_t from = 0;
	for (int i = 0; i < F.n; ++i) {
		int e = entry_of(count, F.key[i], from);
		if (e < 0) return false;
		F.at[i] = (uint16_t)e;
		from = (uint32_t)e + 1;
	}
	F.count = count;
	if (emu_debug_on()) fprintf(stderr, "liberation: the fence's %d walls found among %u\n", F.n, (unsigned)count);
	return true;
}

/* Whether the map's coordinate data is still the board's, as found */
static bool fence_there(void) {
	if (!F.count || emu_read32(BN6_MAP_COORDS) != F.count) return false;
	return emu_read16(BN6_COORD_ENTRIES + F.at[0] * BN6_COORD_ENTRY) == F.key[0] && emu_read16(BN6_COORD_ENTRIES + F.at[F.n - 1] * BN6_COORD_ENTRY) == F.key[F.n - 1];
}

/* The fenced panels held now: a dark one's walls stand (off once it is
 * walked, on as Bladia darkens it again), off for BombLiberation's flier in
 * play, who hovers over it; so do a unit's. None on a board won: the way to
 * the exit is open. */
static void hold_panels(void) {
	bool open = LB.step == LIB_STEP_PRIZE || LB.step == LIB_STEP_DONE || (LB.step == LIB_STEP_TALK && LB.after == LIB_STEP_DONE);
	bool flier = (LB.step == LIB_STEP_MOVE || LB.step == LIB_STEP_MENU) && lib_mate_command(lib_in_play()) == LIB_DO_BOMB;
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x)
			if (LB.fence[y][x])
				F.held[y][x] = !open && ((blocking(LB.b.kind[y][x]) && !(flier && lib_flown(&LB.b, x, y))) || lib_unit_at(x, y) >= 0);
}

/* Wall i as the panels are held: up round its own, or across its corner */
static void wall_set(int i) {
	int x = F.px[i], y = F.py[i];
	bool corner = F.corner[i] && corner_shut(F.corner[i], x, y), shut = corner || (F.ring[i] && held(x, y));
	uint8_t type = corner ? F.corner[i] : F.ring[i], want = 0x80 | (shut ? FENCE_SHUT : FENCE_OPEN);
	uint32_t entry = BN6_COORD_ENTRIES + F.at[i] * BN6_COORD_ENTRY, shape = entry + F.count * BN6_COORD_ENTRY;
	bool turn = shut && F.corner[i] && emu_read8(shape + BN6_COORD_TYPE) != type;
	if ((!turn && emu_read8(shape + BN6_COORD_VALUE) == want) || emu_read16(entry) != F.key[i]) return;
	if (turn) emu_write8(shape + BN6_COORD_TYPE, type);
	emu_write8(shape + BN6_COORD_VALUE, want);
}

void lib_fence_update(void) {
	if (!LB.on || !F.n) return;
	flag_set(FENCE_EVENT + FENCE_OPEN);
	flag_clear(FENCE_EVENT + FENCE_SHUT);
	/* (on the board's map only: elsewhere the buffer holds another's) */
	if (!on_map() || (!fence_there() && !fence_find())) return;
	hold_panels();
	for (int i = 0; i < F.n; ++i) wall_set(i);
}
