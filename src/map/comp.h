/* BN4 Comp floors learned from the area's own maps. The caller frees the
 * kit. comp_draw returns false to leave the usual picker in charge. */
#ifndef CW_COMP_H
#define CW_COMP_H

#include "tiles.h"

typedef struct CompArt CompArt;
CompArt *comp_learn(const AreaSrc *a);
void comp_more(CompArt *art, const AreaSrc *a);
/* The third Panel group supplies a continuous gold sheet. Apply
 * its coloured inlays after the ordinary picker has fitted the rim. */
bool comp_inlays(const CompArt *art);
bool comp_draw(const CompArt *art, const TileGrid *g, uint16_t *map);
const uint64_t *comp_openwork(const CompArt *art);

#endif
