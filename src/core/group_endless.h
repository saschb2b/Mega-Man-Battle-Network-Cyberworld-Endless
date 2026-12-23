/* Ordinary fights after the Nest. The caller supplies the pool and any
 * enemies the act card or the other MegaMan already promised. */
#ifndef CW_GROUP_ENDLESS_H
#define CW_GROUP_ENDLESS_H

#include "groups.h"

typedef struct {
	uint32_t seed;
	int depth, index, signature;  /* battle within its layer, pool index or -1 */
	unsigned nets;
	FamilyMask last, before;    /* most recent two fights, in that order */
	const GroupFill *promised;    /* both opponents of the signal's pair, if any */
	const Foe *rare;             /* an area's native rare roll, if any */
	int elem;                    /* the element a program lures (loot.h's loot_lure), 0 none: before any other group, one that holds it */
} EndlessFight;

GroupLimits group_endless_limits(int depth, unsigned nets);
bool group_endless_pick(const GroupFam *pool, int n, const EndlessFight *fight, GroupFill *out);

#endif
