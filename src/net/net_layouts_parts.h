/* Parts of the layouts (net_layouts.c) that more than one of its files
 * builds on: the spurs and stubs off the plates, and the trail layout
 * (net_trails.c). */
#ifndef CW_NET_LAYOUTS_PARTS_H
#define CW_NET_LAYOUTS_PARTS_H

#include <stdbool.h>

#include "net_shapes.h"

/* Spurs off the plates and stubs off the walks (net_layouts.c). */
void spurs(int want, int minlen, int maxlen, const PlateProfile *plates);
void stubs(int want, bool from_platform);
/* The trail layout (net_trails.c). */
void layout_trail(int biome, int size, int sig);

#endif
