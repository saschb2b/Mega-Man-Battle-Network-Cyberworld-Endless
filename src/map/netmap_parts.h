/* What a generated map is built of (netmap.c), for its other files (netmap_learn.c, netmap_paste.c, netmap_extra.c). */
#ifndef CW_NETMAP_PARTS_H
#define CW_NETMAP_PARTS_H

#include <stdbool.h>
#include <stdint.h>

#include "bn4_net.h"
#include "breaks.h"
#include "circuit.h"
#include "comp.h"
#include "decor.h"
#include "judge_tree.h"
#include "lean.h"
#include "sides.h"
#include "netmap.h"
#include "props.h"
#include "rom.h"
#include "rim_runs.h"
#include "tiles.h"
#include "toyrobo.h"

#define MAX_BOOKS (4 * (1 + NET_MORE_MAPS))   /* maps, their mirrors, two heights each */
_Static_assert(MAX_BOOKS <= TILE_BOOKS_MOST, "a tile picked from an area's books");

typedef struct {
	bool ok;
	int ex, ey, tw, th;
	TileBook book[MAX_BOOKS]; /* each source map, then its mirror image */
	PlateProfile plates[1 + NET_MORE_MAPS];   /* each original's ground floor, once */
	int nbooks, nwalks;   /* last nwalks books alone for walkways where the main map lends only pads */
	uint8_t book_map[MAX_BOOKS];   /* which of its maps each book is of: 0 its own, 1 and up its others (NetAreaDef.more) in their order */
	TileBook road[2];         /* its roads, a second look of walkway found in its own map (netmap_learn.c, road_hues): the map and its mirror image, their roads read as the walkways */
	int nroads;
	uint16_t road_hues;       /* ... their hue buckets (0: it has none) */
	TileSeams seams;          /* the tiles the maps set side by side */
	Breaks *breaks;           /* (the tile test) the strips they show at their tiles' edges; NULL in a game */
	DecorBook decor;          /* the scenery of the area's maps */
	JudgeTree *judge;          /* the whole tree and console from Judge Tree Comp 3 */
	ToyRobo *toy;             /* ToyRobo Comp's track, pink paths and landings */
	Circuit *circuit;          /* green runs with their cyan joins and wire tufts */
	CompArt *comp;             /* BN4's Comp panels, path sections and rims */
	Bn4Net *bn4_net;          /* whole plates and rings from Red Sun's Net maps */
	SideBook sides;           /* what they hang on their floors' sides (sides.h) */
	SidePiece hole;           /* what one of them sets in a walled hole in its floor, its layers' landmark (hole_learn; ntiles 0: none) */
	uint32_t desc, coord_slot;   /* the map its layers take over (net_area.host) */
	uint32_t src_desc;        /* the learned map's, whose tile set and colours they draw in */
	bool other;               /* its maps are another game's (docs/multirom/): src_desc is that game's */
	const NetAreaDef *def;
	StairKit stairs;   /* by way and width (stairs.h) */
	PropStamp counter[2];     /* the Net Dealer's counter, facing FACES_X and FACES_Y */
	int counter_dx[2], counter_dy[2];   /* the world offset that sets its tiles on the layer's lattice */
	PropStamp ornament[3];    /* pads' centrepieces: the red gem, the link ring, the cube on its base */
	PropStamp bush[2];        /* Green's potted bushes, plain and in flower */
	PropStamp emblem;         /* the emblem its floors carry (the Graveyard's crosses) */
	PropStamp pad;            /* a whole pad of its maps, for its layers' (Central's framed pads) */
	PropStamp arrow[4];       /* an arrow panel of its maps for each of BN6's ways (0 +X, 1 +Y, 2 -X, 3 -Y; issue #43) */
	uint8_t rebank[2];        /* RomLayout.net_area[].rebank */
	uint8_t rebank_to[128];   /* the first-layer tiles its maps draw in rebank[1] (a bit each) */
	bool pads_seen;           /* its maps have pads, whose look its layers' pads take */
	HubRim rim;
	Plateau *plateau;
} Learned;

/* A learned area holds several MiB. A small handheld keeps only the
 * current one (lean.h) and learns it afresh on a return visit. The host
 * can exercise the same eviction with tools/heap3ds.py or set AREAS_KEPT
 * for another limit (docs/engine/emulation/3ds-memory.md). */
#ifndef AREAS_KEPT
#define AREAS_KEPT (LEAN_ONE_AREA ? 1 : 0)   /* (0: all) */
#endif

extern const int nm_ornament_tile[3];

/* the last tile map written, both layers (for the dev tools) */
typedef struct { uint16_t *map; uint8_t *seams; uint8_t *pasted; uint8_t *breaks; int tw, th; } LastMap;
extern LastMap nm_last;   /* seams: bit 0 right, bit 1 below; pasted: NETMAP_PASTED_*; breaks (where measured): breaks_count's */
/* the tile test's breaks in a picture, the pads' centres' left out (netmap_breaks.c) */
void nm_count_breaks(Breaks *b, const uint32_t *px, int tw, int th, int *breaks, int *nicks);

/* the current layer's placement */
typedef struct { int gx0, gy0, ex, ey; } MapPlace;
extern MapPlace nm_place;

void nm_grid_to_panel(int x, int y, int *A, int *B);
extern const NetLayout *nm_cur;

/* K_SOLID: floor drawn, walled off (a counter's aisle, net.h C_SOLID) */
enum { K_VOID, K_FLOOR, K_RAISED, K_STAIR, K_SOLID };

int nm_kind(int x, int y);
int nm_kind_at(int A, int B);
/* Whether grid cell (x, y) is a walkway: floor in no 2 x 2 block. */
bool nm_walkway(int x, int y);

#endif
