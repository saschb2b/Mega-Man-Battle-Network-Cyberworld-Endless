/* The Link Navi obstacles on a layer (issue #42): BN6's own map objects
 * (handler 3), which the run's Crosses clear as BN6's Link Navis do. */
#ifndef CW_BLOCKERS_H
#define CW_BLOCKERS_H

#include <stdbool.h>
#include <stdint.h>

#include "text.h"

/* The obstacles' present flags, one a slot (layer.block[]): set, the
 * obstacle stands; cleared, it opens and stays open (docs/rom/).
 * After the two pockets come the arena's cyberbarrier and another
 * game's prop. */
#define BLOCK_PRESENT_FLAG 0x1458
#define SECURITY_CUBE_SPRITE 0x01
#define CYBERBARRIER_SPRITE 0x03

/* Readies the layer's obstacles: their records (once a core) and their
 * present flags (set, never cleared here: an obstacle of the map being left
 * would open). */
void blockers_install(void);

/* Whether lock b looks a Security Cube, BN6's gold one (a P-Code's) or
 * BN5's where its area lends it, rather than BN6's striped cyberbarrier:
 * what its words call it. */
bool blocker_is_cube(int b);

/* Obstacle b's sprite (list category, index), which the map must load. */
void blocker_sprite(int b, int *category, int *index);

/* Build the map checks in their own compressed archive. Reuse the text
 * buffer once the NPCs' archive has been committed. */
void blockers_checks(int group, int number, TextArchive *scratch);

/* A P-Code cube's code (four digits from the layer's seed). */
const char *blockers_pcode(void);

/* Appends the obstacles' spawn records to `recs` from record n, `max` at
 * most; the new count. */
int blockers_objects(uint8_t *recs, int n, int max);
/* ... and another game's prop standing at world (x, y) as one of handler
 * 3's objects that never opens (BN5's dark hole, docs/multirom/: its
 * present flag the last slot's, set here), where it was copied in. */
int blockers_xprop(uint8_t *recs, int n, int max, int x, int y);

#endif
