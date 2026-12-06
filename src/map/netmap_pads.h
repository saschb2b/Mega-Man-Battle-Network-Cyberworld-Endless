/* The pads as they are drawn (netmap_pads.c), for the map's other files. */
#ifndef CW_NETMAP_PADS_H
#define CW_NETMAP_PADS_H

#include "netmap.h"
#include "rom.h"   /* NetAreaDef */

/* Layout `lay` with its pads as area `na` draws them: each piece of pad
 * cells (rooms in their pads' look, joined side by side) cut down to the
 * whole rectangle of floor in it, where the legalizer took a cell from its
 * side; the rest of it drawn as the floor round it. Not where every room
 * is a pad of a shape of the area's own (BN5's octagon hubs) or the way
 * runs one wide between them. `lay` itself where none was cut; else a
 * copy, which holds till the next call. */
const NetLayout *nm_pads_drawn(const NetLayout *lay, const NetAreaDef *na);

#endif
