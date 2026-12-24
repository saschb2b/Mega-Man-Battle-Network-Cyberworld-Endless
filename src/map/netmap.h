/* Generated net layers in the game's own map formats (docs/engine/emulation/). */
#ifndef CW_NETMAP_H
#define CW_NETMAP_H

#include <stdbool.h>
#include <stdint.h>

#include "area_src.h"
#include "coords.h"
#include "legal.h"
#include "net.h"

/* A layer: panels on a gw x gh grid (1 = floor). Grid x runs down-right on
 * screen, y down-left, as in the layer generator. */
typedef struct {
	int gw, gh;
	uint8_t *cell;          /* made drawable where `locked` allows (legal.c) */
	const uint8_t *locked;  /* 1 where the floor must stay (NULL: all of it) */
	const uint8_t *level;   /* 1: raised by `rise` (NULL: all flat) */
	int rise;
	const Stair *stairs;
	int nstairs;
	int ax, ay, aw, ah;     /* the guardian's arena, drawn in the walkway floor (aw 0: none) */
	uint32_t seed;          /* where the scenery goes */
	const uint8_t *pad;     /* 1 on the cells of pads (NULL: none) */
	const NetProp *props;   /* the props set on its floor (net.h) */
	int nprops;
	/* warp pads of BN6's gem (the Net Square's): each panel the middle of
	 * a 3 x 3 pad of floor, drawn as the area's pads and its gem on it (a
	 * layer's are its teleport pair, layer.teleport_*) */
	const int (*gems)[2];
	int ngems;
	const uint8_t *way;     /* 1 on the cells of the way from its arrival to its exit (NULL: none marked): its walkways there are roads where the area's map has that look (netmap_learn.c, road_hues) */
	const uint8_t *inlay;   /* panels drawn in the walkway material inside a platform (the Square) */
} NetLayout;

/* How many wall cells of floor (nine panels) a map has at a height for its
 * tiles there to be learned, in a view that brings it down to the ground. */
#define NETMAP_LEVEL_MIN_CELLS 144

/* Builds the layer from biome `area`'s original map (RomLayout.net_area),
 * writes its tile map and walls into the free ROM space and points that map
 * at them. The map is (group, number) of the area, entered with emu_warp. */
bool netmap_build(int area, const NetLayout *lay);
/* netmap_build for the current layer (net.h), its scenery placed by `seed`. */
bool netmap_build_layer(int area, uint32_t seed);
/* Another look of the last layer built (docs/game/glitch-layer.md): its
 * floor's tile map picked in area `area`'s tiles, both layers at the
 * layer's own size and place (its props left out, their stamps the
 * layer's own area's), and that area's tile set and colours as VRAM takes
 * them; nothing written to the game. False where the area cannot draw it
 * (none learned, or 256-colour tiles). Free with netmap_look_free. */
typedef struct {
	uint16_t *map;
	int tw, th;
	AreaVram gfx;
	int scenery, sides;   /* the scenery and side pieces its pick set (netmap_scenery, netmap_sides) */
	bool level;           /* its area cannot draw the layer's stairs: its raised floor and stairs drawn level with the ground */
	bool overlay_only;    /* a 256-colour base can show this look through tears, never in its own VRAM */
} NetmapLook;
bool netmap_look(int area, NetmapLook *out);
void netmap_look_free(NetmapLook *l);
/* The side pieces the last pick set on the floor (beside it, under pads
 * and behind floors not counted): the layer's, or a look's just made */
int netmap_sides(void);
/* What was learned of the areas' maps, given back where memory is short:
 * the next layer learns its area again, which takes a PSP 20 seconds */
void netmap_forget(void);
/* (dev) The hue buckets of area `area`'s roads, the second look of walkway
 * found in its own map (a bit each, 0-11 and 12 grey); 0 where it has none. */
unsigned netmap_road_hues(int area);
/* (dev) Every layer led by the area's map of this number (0 its own, 1
 * and up its others), whatever its definition allows; -1 as it allows. */
extern int netmap_lead_forced;
/* (dev) Every area's maps' panels laid whole (TILES_WHOLE), whatever its
 * definition says: to measure an area with them. */
extern bool netmap_whole_forced;
/* (dev) ... and the thin books' rules of laying (LAY_*, tiles.h) on every
 * area's own floor. */
extern unsigned netmap_rules_forced;
/* The pieces of scenery the last layer got. */
extern int netmap_scenery;
/* The floor cells the last layer's floor changed to be drawable, and the
 * panels still not drawn exactly. */
extern LegalStats netmap_legal;
/* The last tile map written: tw x th entries of layer 0, then layer 1. */
const uint16_t *netmap_last_tiles(int *tw, int *th);
/* ... and the bytes it took in the ROM copy (the layers' sizes,
 * src/dev/layer_sizes.c). */
size_t netmap_tilemap_bytes(void);
/* ... and where its tiles meet as no original map shows (per tile: bit 0
 * with the one to the right, bit 1 with the one below), in bits 2-3 how far
 * its pair was seen from its own neighbourhood (tiles_pick_off), in bits 4-6
 * why (tiles_pick_why). */
const uint8_t *netmap_last_seams(void);
/* ... and the tiles set whole over what the classes picked (a bit each). */
enum { NETMAP_PASTED_PAD = 1, NETMAP_PASTED_EMBLEM = 2, NETMAP_PASTED_STAIR = 4, NETMAP_PASTED_ARROW = 8,
       NETMAP_PASTED_FOOT = 16, NETMAP_PASTED_CENTRE = 32, NETMAP_PASTED_SIDE = 64 };   /* (foot: a side piece's set over the floor's art, sides.h; centre: a pad's lit centre alone, its breaks left out of the count: netmap_paste.c) */
const uint8_t *netmap_last_pasted(void);
/* ... and, where they are measured (breaks_measure), the breaks in its
 * picture (per tile: bit 0 across its right edge, bit 1 its lower edge,
 * bits 2 and 3 a nick there; breaks.h); NULL none. */
const uint8_t *netmap_last_breaks(void);
/* (dev) The last layer's floor as text, a row per grid y: '.' void, 'a'
 * platform floor, 'b' walkway floor, 's' walkway floor across a platform
 * (TILES_CROSSING), 'p' a pad; upper case (a void panel '*') where a tile
 * centred on the panel was seen with other floors where it shows them. */
void netmap_last_cells(char out[MAP_H][MAP_W + 1]);
/* What area `area`'s layers can draw (net.h). False if learning the source map failed. */
bool netmap_kit(int area, LayerKit *kit);
/* Where the navi of the last layer's prop `i` stands (world units), and its
 * talk centre from there; false for a prop not drawn. */
bool netmap_prop_navi(int i, int *wx, int *wy, int *tx, int *ty);

/* World position of the centre of grid panel (x, y) in the last layer. */
void netmap_world(int x, int y, int *wx, int *wy);
/* The grid panel under world (wx, wy), or false outside the grid. */
bool netmap_panel(int wx, int wy, int *x, int *y);
/* The same point on the grid, not rounded to a panel (a panel's centre at
 * whole numbers). */
void netmap_grid(int wx, int wy, double *x, double *y);
/* Whether wall cell (cx, cy) (8x8 world units) lies on the last layer's
 * floor at `level` (0 ground, 1 raised); stairs belong to both. */
bool netmap_floor_cell(int cx, int cy, int level);
/* Whether the point at half units (wx2, wy2), twice its world place, lies
 * on a panel the last layer draws as floor at `level`, walkable or walled
 * off (voxel mode's ground, docs/engine/voxel.md). */
bool netmap_floor_at(int wx2, int wy2, int level);
/* How high a stair's ramp stands at that point, from its foot (0) to the
 * layer's rise, taken as even over its length; -1 off every stair. */
int netmap_stair_height(int wx2, int wy2);
/* Whether wall cell (cx, cy) lies on a stair. */
bool netmap_stair_cell(int cx, int cy);
/* Rush's gaps (issue #14): for the walls a walkway, whose panels count as
 * floor unless `shut`; the gap a wall cell lies in or on the edge of, 1
 * the layer's first, 0 none. */
void netmap_gaps_shut(bool shut);
int netmap_gap_at(int cx, int cy);
bool netmap_gap_any(void);
/* A Link Navi obstacle's place in the world (issue #42): BN6's direction
 * from the room into its walkway (0 +X, 1 +Y, 2 -X, 3 -Y), the edge along
 * it where the walkway leaves the room, and the walkway's lower edge
 * across. */
void netmap_block_edges(const NetBlock *b, int *dir, int *edge, int *side);
/* The raised floor's world z, 0 when the layer is flat. */
int netmap_rise(void);
/* How many stairs the layer has */
int netmap_stairs(void);
/* A number each layer built has anew: what depth lighting keeps of a
 * layer's floor between frames is the layer's of that number */
unsigned netmap_serial(void);
/* Each frame: a layer in another game's 256-colour tiles (BN4's) has BG1
 * and BG2 shown in 256 colours while BN6 shows the net's map, which sets
 * them 16-colour as it enters one (docs/rom/bn4.md, Net maps in 256
 * colours), and in 16 again in BN6's menus (the PET's screens, a shop,
 * the Chip Trader, E-Mail), which keep or set the map's own controls for
 * their 16-colour tiles; nothing on any other. */
void netmap_colours(void);
/* Whether the backdrop of the map area `area`'s layers take over, as set
 * now (xbackdrop_map), loads its tiles over those of the layer last built,
 * as its tile set's header places them; where, in VRAM [*lo, *hi). BN6
 * draws such a backdrop's tiles and turns them over the layer's floor
 * (docs/rom/bn4.md, Net maps in 256 colours). */
bool netmap_backdrop_over(int area, uint32_t *lo, uint32_t *hi);
/* Walls of the caller's beside the floor's own (a liberation's fence,
 * docs/game/liberation/), after netmap_build_layer: written with the pads. */
void netmap_add_walls(const CoordCell *c, int n);
/* The layer's warp pads (the walls are written again with them). */
bool netmap_set_pads(const CoordPad *pads, int n);

/* Whether area `area`'s maps are learned already, the longest part of its
 * first layer (true too where it has none to learn) */
bool netmap_known(int area);
/* Around a layer's making, its other areas' looks with it: its parts timed
 * from the first on, and what they ask of their maps' tiles alike kept from
 * one to the next (tiles_keep_begin). */
void netmap_make_begin(void);
void netmap_make_end(void);
/* How long the parts of making a layer took since netmap_make_begin, in
 * milliseconds: its area's maps learned (only where they were not kept),
 * the floor made drawable, the tiles picked, the coordinate data written.
 * log.txt's "net:" line and the atlas's report show them
 * (docs/devtools/profiling.md; netmap_extra.c). */
typedef struct { double learn, fix, pick, coords; } NetmapTimes;
extern NetmapTimes netmap_times;

#endif
