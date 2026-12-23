/* Walls and triggers in the game's coordinate-data format. */
#ifndef CW_COORDS_H
#define CW_COORDS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "area_src.h"   /* CoordCell */

/* A warp pad centred on world (x, y) that takes warp `index` (1-15) of the
 * map's warp list. */
typedef struct { int x, y, index; } CoordPad;

/* Cells the layer adds to each section beyond walls and pads, in world
 * units: raised floor heights, and the stairs' ramps, walls and layer
 * priorities. */
typedef struct {
	const CoordCell *cells[4];
	int n[4];
	/* walls in place of the floor's own at their cells (a prop's ring) */
	const CoordCell *over;
	int nover;
} CoordExtra;

/* Writes the layer's walls (from netmap_floor_cell, each level at its
 * height), pads and `extra`, and points the coordinate-data pointer at ROM
 * offset `slot` at them. */
bool coords_write(uint32_t slot, const CoordPad *pads, int npads, const CoordExtra *extra);

/* The same for the town (its own space): walls around the cells `floor`
 * says are walkable (8-unit world cells), and `extra` (its triggers). */
bool coords_write_town(uint32_t slot, bool (*floor)(int cx, int cy), const CoordExtra *extra);

/* Lan's HP has its own walls while the layer and town are both live, and
 * so has SciLab's hall (hall_map.h). */
bool coords_write_cafe(uint32_t slot, bool (*floor)(int cx, int cy), const CoordExtra *extra);
bool coords_write_camp(uint32_t slot, bool (*floor)(int cx, int cy));
bool coords_write_hall(uint32_t slot, bool (*floor)(int cx, int cy), const CoordExtra *extra);
bool coords_write_hp(bool den, uint32_t slot, bool (*floor)(int cx, int cy), int rise, const CoordExtra *extra);

/* ... or only `extra`: a town copied whole brings its original's own walls
 * and heights. */
bool coords_write_raw(uint32_t slot, const CoordExtra *extra);

/* The bytes the last coordinate data took, written or past its region:
 * the layer's, after coords_write (the layers' sizes,
 * src/dev/layer_sizes.c). */
size_t coords_layer_bytes(void);

/* A hash (FNV-1a) of the last coordinate data's bytes as written: the
 * atlas's report holds it, so a change to how they are made is checked to
 * leave them the same (tools/layer_bench.py). */
uint32_t coords_last_hash(void);

#endif
