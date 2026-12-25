/* The pad that walks MegaMan somewhere, as a player holds it and as BN6's
 * own scenes walk him: straight on along one of its eight ways, and a turn
 * only where the way there turns. A way picked afresh each frame swings
 * between two neighbours every other frame, and his walk begins again at
 * each: he slid and shook to the guardian's place (the owner, on the Nova)
 * and in every recording the autopilot walked ("wiggly", which has to be
 * "gone for good and for future", the owner, 25 December 2026). Whoever
 * walks him asks here; src/dev/walk_watch.h tells where he wiggles. */
#ifndef CW_PAD_WALK_H
#define CW_PAD_WALK_H

#include <stdbool.h>
#include <stdint.h>

/* The ways as BN6 counts its facings, UP first and clockwise. UP moves him
 * +X -Y in the world and RIGHT +X +Y, so a diagonal runs along one axis, as
 * the net's floors do: 1 +X, 3 +Y, 5 -X, 7 -Y. */
enum { WAY_NONE = -1, WAYS = 8 };

/* A way's keys, 0 for none */
uint32_t way_keys(int way);
/* The way that goes best towards (dx, dy), in world units */
int way_best(int dx, int dy);
/* Whether (dx, dy) still lies ahead along `way` */
bool way_ahead(int way, int dx, int dy);

/* A walk: the way he holds, and the side of it he comes back from
 * (walk_panels). A frame of it gives the pad's keys. */
typedef struct { int way, aside; } PadWalk;
#define PAD_WALK_NONE { WAY_NONE, 0 }

/* Over free ground, a town's, a house's or a panel's own, to the place
 * (dx, dy) off: his way for as long as it leads there within 40 degrees,
 * else the best, which then leads there within a few. 0 once he is within
 * `near` units. */
uint32_t walk_free(PadWalk *w, int dx, int dy, int near);

/* Over the net's panels: from the panel whose middle he stands (ox, oy)
 * off, `step` (1, 3, 5 or 7) onto the next of his path. A corner is turned
 * on its panel's middle, which leaves him on the next stretch's; more than
 * `off` units beside a stretch's middle he comes back to it in one slant,
 * at its beginning. */
uint32_t walk_panels(PadWalk *w, int ox, int oy, int step, int off);

#endif
