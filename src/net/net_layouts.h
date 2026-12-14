/* The layouts a layer is built in, after the shape language of each of
 * BN6's net areas (docs/world/level-design/). */
#ifndef NET_LAYOUTS_H
#define NET_LAYOUTS_H

#include <stdint.h>

#include "net.h"

enum {
	LAYOUT_ROUTE,     /* platforms in a winding chain, pads on spurs */
	LAYOUT_FIELD,     /* one big field framed by comb boardwalks */
	LAYOUT_LADDER,    /* parallel planks joined by rungs, grass blocks */
	LAYOUT_HUB,       /* a centre platform, mirrored spokes to pods */
	LAYOUT_SLABS,     /* big slabs with holes, long bridges between */
	LAYOUT_WEB,       /* scattered plateaus, crossing bridges, stubs */
	LAYOUT_CROSSES,   /* plus-shaped platforms on a lattice */
	LAYOUT_CATWALKS,  /* a maze of 1-wide turns between plazas */
	LAYOUT_COMB,      /* long parallel catwalks on a spine, pads at their ends */
	LAYOUT_TRAIL,     /* a winding path two to four wide, pads hung off it */
	LAYOUT_COUNT
};

/* The field or the stepped route on Seaside's own wide floor. */
void layout_seaside(bool route, int size, int sig);

/* One of the area's layouts, from the generator's random numbers, or
 * `layout_forced` when that is set (tools and tests; -1 otherwise). */
int layout_pick(int biome);
/* How often (percent) area `biome` builds `layout`. */
int layout_weight(int biome, int layout);
extern int layout_forced;
/* Layer `index` of an act (three layers in one area): the area's layouts in
 * an order drawn from `act_seed` by their weights, so an act does not
 * repeat one while the area has others. */
int layout_in_act(int biome, uint32_t act_seed, int index);
/* Builds `layout` into the (cleared) layer; room 0 is where MegaMan
 * arrives. `size` 0-2 grows with depth; `sig` the layer's signature
 * (SIG_*, net_signature.h), set at the layout's heart, its room in
 * layer.sig_room (-1 where it found no place). Slabs and web borrow
 * platform proportions and spur lengths from plates where supplied. */
void layout_build(int layout, int biome, int size, int sig, const PlateProfile *plates);

extern const char *const layout_names[LAYOUT_COUNT];

#endif
