/* A's reach held to what MegaMan could walk (issue #1018). The Net's
 * widened probes and the director's turn to what A means reach 52 units
 * and more, which took Mystery Data and talked to navis across a gap, off
 * a ledge or onto another walkway, where BN6 makes him walk there. The
 * line from MegaMan towards the object is read against the walls the
 * game itself holds him back with: the map's coordinate data in RAM
 * (BN6_MAP_COORDS, docs/rom/net-maps.md, Map buffers), a layer's as it
 * was installed and a liberated fence's as it stands. Read only: nothing
 * of a layer's making depends on it. */
#include "talk_line.h"

#include <math.h>
#include <stdint.h>

#include "bn6_map.h"
#include "emu.h"
#include "flags.h"

/* The walls' section's entries the buffer can hold: past it, a count that
 * is not one (nothing read, the line taken as clear). */
#define WALLS_MOST 12000
/* Wall types (section 0, src/map/coords.c): edges 1-4, corners 5-8, the
 * originals' 9-12 beside counters. */
#define WALL_TYPE_MOST 12
/* The step along the line, in world units: a cell is 8. */
#define LINE_STEP 2

/* Whether a wall of cell `key` stands at height z: its shape's lowest z
 * to that plus its height, MegaMan's foot up to 4 units under it (a wall
 * beside a stair starts at the ground, the ground's walls at 0, a raised
 * floor's at its rise). A wall a gap's Rush switched off (value bit 7,
 * BN6_WALL_EVENTS + the rest set, as the game's wall test skips it) is none. */
static bool wall_at(uint32_t count, uint16_t key, int z) {
	uint32_t lo = 0, hi = count;
	while (lo < hi) {
		uint32_t mid = (lo + hi) / 2;
		if (emu_read16(BN6_COORD_ENTRIES + mid * BN6_COORD_ENTRY) < key) lo = mid + 1;
		else hi = mid;
	}
	for (uint32_t i = lo; i < count && emu_read16(BN6_COORD_ENTRIES + i * BN6_COORD_ENTRY) == key; ++i) {
		uint32_t shape = BN6_COORD_ENTRIES + emu_read16(BN6_COORD_ENTRIES + i * BN6_COORD_ENTRY + BN6_COORD_OFFSET);
		int wz = emu_read8(shape + BN6_COORD_Z), value = emu_read8(shape + BN6_COORD_VALUE);
		int h = emu_read8(shape + BN6_COORD_HEIGHT), type = emu_read8(shape + BN6_COORD_TYPE);
		if (type < 1 || type > WALL_TYPE_MOST) continue;
		if ((value & 0x80) && flag_get(BN6_WALL_EVENTS + (value & 0x7F))) continue;
		if (wz <= z + 4 && z < wz + h) return true;
	}
	return false;
}

static uint16_t cell_key(int x, int y) {
	int cx = x >> 3, cy = y >> 3;   /* (arithmetic: floor) */
	return (uint16_t)((cy + 127) * BN6_COORD_KEY_SPAN + cx + 127);
}

bool talk_line_clear(int x0, int y0, int z, int x1, int y1, int ring) {
	uint32_t count = emu_read32(BN6_MAP_COORDS);
	if (!count || count > WALLS_MOST) return true;
	double dx = x1 - x0, dy = y1 - y0, d = sqrt(dx * dx + dy * dy);
	double walk = d - TALK_LINE_BN6_REACH - ring;
	if (walk <= 0) return true;
	uint16_t own = cell_key(x0, y0), last = own;
	/* (his own cell is his: a wall he stands in holds him from its other
	 * side alone) */
	for (double t = LINE_STEP; t < walk + LINE_STEP; t += LINE_STEP) {
		double s = (t < walk ? t : walk) / d;
		uint16_t key = cell_key(x0 + (int)lround(dx * s), y0 + (int)lround(dy * s));
		if (key == last) continue;
		last = key;
		if (key != own && wall_at(count, key, z)) return false;
	}
	return true;
}
