/* The two net maps in which a Japanese BN6 has more floor than its USA
 * build (docs/rom/japan.md), read as the USA build's. */
#ifndef CW_AREA_JP_H
#define CW_AREA_JP_H

#include <stdbool.h>

#include "area_src.h"

/* The map's tile entries as the USA build's map has them. */
void area_jp_tiles(AreaSrc *a);
/* Whether trigger cell `c` is of an arrow lane the USA build's map has not. */
bool area_jp_lane(const AreaSrc *a, const CoordCell *c);

#endif
