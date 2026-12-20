/* BlakBarr's recharge in Gregar's barrier routine (docs/rom/bn4.md). */
#include "xchips_bn4.h"

#include "bn4_chip_units.h"
#include "bn6.h"
#include "bn6_chips.h"
#include "emu.h"

/* Only this chip tags the parameter. Use Gregar's 150 HP barrier and
 * its own effect. Keep the recharge in the collision data's duration
 * so a replacement barrier, a rewind or another core needs no cleanup.
 * A plain kind 6 has duration 0xffff. */
#define BLACK_PARAM 0x86
#define BLACK_KIND 6
#define BLACK_HP 150
#define BLACK_WAIT 180
#define BLACK_TAG 0x8000

static HookAct barrier_set(HookRegs *r, void *user) {
	(void)user;
	if (r->r[0] != BLACK_PARAM) return HOOK_CONTINUE;
	uint32_t coll = hook_read32(r->r[5] + BN6_T1_COLLISION);
	hook_write8(coll + BN6_COLL_BARRIER_KIND, BLACK_KIND);
	hook_write8(coll + BN6_COLL_BARRIER_MARK, hook_read8(BN6_BARRIER_MARKS + BLACK_KIND));
	hook_write8(coll + BN6_COLL_BARRIER_HP, BLACK_HP);
	hook_write8(coll + BN6_COLL_BARRIER_AURA, 0);
	hook_write16(coll + BN6_COLL_BARRIER_FRAMES, BLACK_TAG);
	r->r[4] = BLACK_KIND;   /* the kind passed to the support object's animation */
	return HOOK_RETURN;
}

static bool black_barrier(uint32_t coll) {
	return hook_read8(coll + BN6_COLL_BARRIER_KIND) == BLACK_KIND &&
	       (hook_read16(coll + BN6_COLL_BARRIER_FRAMES) & 0xFF00) == BLACK_TAG;
}

static HookAct barrier_broken(HookRegs *r, void *user) {
	(void)user;
	uint32_t coll = r->r[4];
	if (!black_barrier(coll)) return HOOK_CONTINUE;
	hook_write8(coll + BN6_COLL_BARRIER_HP, 0);
	hook_write16(coll + BN6_COLL_BARRIER_FRAMES, BLACK_TAG);
	r->r[12] = BN6_BARRIER_ABSORB | 1u;
	return HOOK_JUMP;
}

static HookAct barrier_tick(HookRegs *r, void *user) {
	(void)user;
	uint32_t coll = r->r[4];
	if (!black_barrier(coll)) return HOOK_CONTINUE;
	if (hook_read8(coll + BN6_COLL_BARRIER_HP)) {
		r->r[12] = BN6_BARRIER_DAMAGE | 1u;
	} else {
		uint16_t timer = hook_read16(coll + BN6_COLL_BARRIER_FRAMES) + 1;
		hook_write16(coll + BN6_COLL_BARRIER_FRAMES, timer);
		if (timer == BLACK_TAG + BLACK_WAIT) hook_write8(coll + BN6_COLL_BARRIER_HP, BLACK_HP);
		r->r[12] = BN6_BARRIER_DONE | 1u;
	}
	return HOOK_JUMP;
}

bool xchips_barrier_install(void) {
	return emu_hook(BN6_BARRIER_SET, barrier_set, NULL) &&
	       emu_hook(BN6_BARRIER_BROKEN, barrier_broken, NULL) &&
	       emu_hook(BN6_BARRIER_TICK, barrier_tick, NULL);
}
