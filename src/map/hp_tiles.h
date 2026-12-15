/* Lan's HP from the player's own net maps. A selection of their 8x8
 * tiles, with the original flips, in their original palette banks. */
#ifndef CW_HP_TILES_H
#define CW_HP_TILES_H

#include <stdbool.h>
#include <stdint.h>

#include "hp_garden.h"
#include "stairs.h"

enum { HP_TW = 108, HP_TH = 68, HP_TILES = 384, HP_BANKS = 13, HP_CELLS = HP_TW * HP_TH };
typedef struct {
	uint8_t tiles[HP_TILES][32];
	uint16_t map[2][HP_CELLS];
	uint8_t pal[HP_BANKS][32];
	int count, banks;
} HpTiles;

bool hp_tiles(HpTiles *art, const HpVisit *visit, StairKit kit);

#endif
