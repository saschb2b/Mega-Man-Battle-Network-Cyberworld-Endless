/* A BN6 Navi's battle set out as BN6's own battle against him: where he and
 * MegaMan stand and what stands between them, read from its record of him
 * (docs/game/bosses/guardians.md, His field). BlastMan's alone has anything
 * on it: two metal cubes, the shelter from a hot wind that crosses the
 * whole field. */
#ifndef CW_BOSS_FIELD_H
#define CW_BOSS_FIELD_H

#include "foes.h"

/* Battle `e`'s Navi (its first foe, of BN6's own) and MegaMan put where BN6's record of him
 * at his version puts them, its objects on the field; of a version no record holds, as the
 * nearest below it. Without a ROM he stands at column 5, row 2, MegaMan where he always does */
void boss_field_set(Encounter *e);

#endif
