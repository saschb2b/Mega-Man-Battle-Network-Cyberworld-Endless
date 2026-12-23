/* What MegaMan stands on in an area's random battles (floors.c;
 * docs/game/navicust.md, 2): the battlefields' panels, read from the ROMs. */
#ifndef CW_FLOORS_H
#define CW_FLOORS_H

#include <stdint.h>

/* A battlefield's panel type, its game's number, at column `col`, row `row`
 * (from 0): `table` its battlefields' address (12 bytes each, three u32
 * rows, a nibble a column, the low first) in ROM file `d`; -1 none */
int floors_panel(const uint8_t *d, uint32_t table, int field, int col, int row);

/* About how many of a hundred battles on a layer of BN6's area `biome`,
 * drawn as `tiles` (run_dress), have a panel of one of `types` (a bit a
 * BN6_PANEL_TYPE, xpanels.h's among them) in MegaMan's three columns. Half
 * of them are the area's own records', by their weight, another game's
 * where its area fights its own (loot_layer_nets), whose panels `bn6_type`
 * numbers as BN6's (xfields.h's xfield_type); half an act's beats, on any of
 * BN6's battlefields there alike (group_pool.c). 0 without a ROM. */
int floors_share(int biome, int tiles, unsigned types, int (*bn6_type)(int type));

#endif
