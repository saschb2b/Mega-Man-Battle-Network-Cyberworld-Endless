/* The original random battles of each area's maps (docs/rom/): which
 * viruses come together, where they stand, rocks and cubes on the field,
 * and the battlefield's panels. */
#ifndef CW_FORMATIONS_H
#define CW_FORMATIONS_H

#include <stdbool.h>
#include <stdint.h>

#define FORMATION_MAX_ENTS 8
#define FORMATION_MAX_OBJS 4

typedef struct {
	uint8_t battlefield;
	uint8_t player;      /* MegaMan's panel (row << 4 | column, from 1): off the battlefield's holes */
	uint8_t n;
	struct { uint8_t panel; uint16_t id; } ent[FORMATION_MAX_ENTS];   /* panel: row << 4 | column, from 1 */
	uint8_t nobj;
	struct { uint8_t kind, panel; uint16_t id; } obj[FORMATION_MAX_OBJS];   /* the field's objects (FOE_OBJ_*), as listed */
	uint8_t weight;      /* how many of the original tables list it */
	bool navi;           /* holds a navi (the SP navis the areas hide) */
} Formation;

/* The formations of area `biome`, weighted; 0 without a ROM. */
int formations_of(int biome, const Formation **out);
/* One battle's record (a BattleSettings at `rec`, its place in BN6's ROM) as
 * a formation; false where it lists no enemy. The ROM is read. */
bool formation_read(uint32_t rec, Formation *f);

#endif
