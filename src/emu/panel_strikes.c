/* A strike off the panels with the object it was of, and the strikes left
 * on them counted (panel_strikes.h). */
#include "panel_strikes.h"

#include "bn6.h"
#include "bn6_families.h"
#include "bn6_navis.h"
#include "bn6_panels.h"
#include "emu.h"
#include "hook.h"

void panel_strikes_end(uint32_t o) {
	uint32_t c = hook_read32(o + BN6_T1_COLLISION);
	if (c >= BN6_EWRAM && c < BN6_EWRAM_END && hook_read32(c + BN6_COLL_OBJECT) == o) {   /* (none its own: DiveMan's launcher) */
		uint32_t bit = hook_read32(c + BN6_COLL_INDEX_BIT);
		for (uint32_t k = 0; k < BN6_PANEL_STRIKES_COUNT; ++k) {
			uint32_t at = BN6_PANEL_STRIKES + 4 * k, on = hook_read32(at);
			if (on & bit) hook_write32(at, on & ~bit);
		}
		hook_write8(c + BN6_COLL_REGION, 0);
	}
	hook_write32(o + BN6_T1_STATE, BN6_STATE_DESTROYED);
}

/* the panels that collision data's own bit stands on */
static int struck_by(uint32_t coll) {
	uint32_t bit = emu_read32(coll + BN6_COLL_INDEX_BIT);
	int on = 0;
	for (uint32_t k = 0; k < BN6_PANEL_STRIKES_COUNT; ++k) on += (emu_read32(BN6_PANEL_STRIKES + 4 * k) & bit) != 0;
	return on;
}

/* the collision data's pool, 0 where no battle has made it */
static uint32_t pool(void) {
	uint32_t at = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_COLLISION);
	return at >= BN6_EWRAM && at < BN6_EWRAM_END ? at : 0;
}

int panel_strikes_by(uint32_t parent) {
	uint32_t at = pool();
	int on = 0;
	for (uint32_t c = at; at && c < at + BN6_COLL_COUNT * BN6_COLL_SIZE; c += BN6_COLL_SIZE)
		if (emu_read8(c) && emu_read32(emu_read32(c + BN6_COLL_OBJECT) + BN6_T1_PARENT) == parent) on += struck_by(c);
	return on;
}

int panel_strikes_stray(void) {
	uint32_t at = pool();
	int on = 0;
	for (uint32_t c = at; at && c < at + BN6_COLL_COUNT * BN6_COLL_SIZE; c += BN6_COLL_SIZE)
		if (!emu_read8(c)) on += struck_by(c);
	return on;
}
