/* A foe's facing after it moves, on a Surrounded field, as BN5's (issue
 * #987; docs/rom/battle.md, A foe's facing after a move).
 *
 * BN5 ends a virus's move (0x08104B96, the shared code's step after a
 * teleport and the families' own moves) by setting its facing from the
 * field: on a Surrounded field (pattern 0x31-0x33) one in columns 1-3
 * faces right, else left. BN6's twin (BN6_MOVE_END) dropped the facing,
 * as BN6 has no such field; the facing a foe spawned with is kept
 * (BN6_SIDES_FACING). A foe that moves to the other pair of columns then
 * faces off the field, and BN6's families' walks along its row ahead of
 * it never end: Shrubby's (AI 21) runs from its column the way it faces
 * and stops only at column 0 or 7, so from column 1 facing left it walked
 * on through -1, -2, ... and the game stood still.
 *
 * A hook at the routine's entry sets the facing as BN5's does, on a field
 * none of BN6's three plain ones only: every plain battle runs as BN6's. */
#ifndef CW_MOVED_FACING_H
#define CW_MOVED_FACING_H

#include <stdbool.h>

#include "bn6_panels.h"

/* The facing (BN6_T1_FLIP) BN5 gives an object of `alliance` that has
 * moved to column `col` (1-6) on a field of pattern `sides`; -1 where it
 * is left as it stands (BN6's plain fields) */
static inline int moved_facing_flip(int sides, int alliance, int col) {
	if (sides == BN6_SIDES_PLAIN || sides == BN6_SIDES_WIDE || sides == BN6_SIDES_NARROW) return -1;
	bool surrounded = sides >= 0x31 && sides <= BN6_SIDES_SURROUNDED;
	return (alliance ^ (surrounded && col < 4 ? 0 : 1)) & 1;
}

/* The hook, once (with the liberation battle's: liberation_battle.c) */
void moved_facing_install(void);

#endif
