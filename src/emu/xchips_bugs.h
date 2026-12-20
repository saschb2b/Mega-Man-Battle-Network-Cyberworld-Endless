/* BugChain on Gregar's battle NaviStats. See docs/rom/bn4.md, BugChain
 * and SignlRed. The attack leaves both players' other fields intact. */
#ifndef CW_XCHIPS_BUGS_H
#define CW_XCHIPS_BUGS_H

#include <stdint.h>

#include "bn6_link.h"

/* A stronger bug brings its dependent field with it. Gregar represents
 * HP loss by severity. Only the Custom delay uses a period directly. */
static inline void xchips_bugchain(uint8_t *dst, const uint8_t *src) {
	static const uint8_t bug[][2] = {
		{ BN6_NS_PROCESS_BUG, 0 }, { BN6_NS_EMOTION_BUG, 0 },
		{ BN6_NS_HP_BUG, 0 }, { BN6_NS_CUST_HP_BUG, 0 },
		{ BN6_NS_PANEL_BUG, BN6_NS_PANEL_CHANGE }, { BN6_NS_BUSTER_BUG, BN6_NS_BUSTER_LEVEL },
	};
	for (unsigned i = 0; i < sizeof bug / sizeof bug[0]; ++i) {
		unsigned field = bug[i][0], other = bug[i][1];
		if (src[field] <= dst[field]) continue;
		dst[field] = src[field];
		if (other) dst[other] = src[other];
	}
	uint8_t delay = src[BN6_NS_CUST_DELAY];
	if (delay && (!dst[BN6_NS_CUST_DELAY] || delay < dst[BN6_NS_CUST_DELAY])) dst[BN6_NS_CUST_DELAY] = delay;
}

#endif
