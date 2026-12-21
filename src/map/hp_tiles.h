/* Lan's HP from the player's own net maps. A selection of their 8x8
 * tiles, with the original flips, in their original palette banks. */
#ifndef CW_HP_TILES_H
#define CW_HP_TILES_H

#include <stdbool.h>
#include <stdint.h>

#include "hp_garden.h"
#include "stairs.h"

enum { HP_TW = 108, HP_TH = 68, HP_TILES = 384, DEN_TILES = 704, HP_BANKS = 13, HP_CELLS = HP_TW * HP_TH };
typedef struct {
	uint8_t tiles[DEN_TILES][32];
	uint16_t map[2][HP_CELLS];
	uint8_t pal[HP_BANKS][32];
	int count, banks;
} HpTiles;

bool den_meadow(HpTiles *art);
/* A close view of each host's patch of Green Town. */
enum { DEN_VIEW_W = 256, DEN_VIEW_H = 176 };
bool den_playfield(uint32_t *pixels, bool pool);
/* Ground and cut counters, with their real barriers and foreground. */
enum { CAFE_CELLS = 160 };
typedef struct {
	CoordCell walls[CAFE_CELLS], priority[CAFE_CELLS];
	int nwall, nprio;
} CafeDesks;
bool cafe_tiles(HpTiles *art, CafeDesks *desks);
bool hp_tiles(HpTiles *art, const HpVisit *visit, StairKit kit);
/* Recut the exit's core in the installed map at the centre of its rim. */
bool hp_link_build(HpTiles *art, int u, int v);
/* The same rings for a layer's smaller floor sprite. */
bool hp_ring_tiles(HpTiles *art);
int hp_link_ink(double x, double y, bool compact);
enum { HP_LINK_STEPS = 6 };
void hp_link_colours(uint8_t *pal, unsigned phase);

#endif
