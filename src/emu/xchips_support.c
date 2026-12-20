/* BugChain and SignlRed. The moved BN4 units handle the signals
 * and marks. See docs/rom/bn4.md, BugChain and SignlRed. */
#include "xchips_bn4.h"

#include "bn4_chips.h"
#include "bn4_chip_units.h"
#include "bn6.h"
#include "xchips_bugs.h"
#include "bn6_chips.h"
#include "emu.h"
#include "xvirus.h"

/* Arena enters BN6's battle from its PET and uses a RAM settings
 * block. Register only its two fighting cores, never the run, the
 * partner's Custom screen or a Party battle. */
static bool arena[HOOK_CORES];

bool xchips_netbattle_core(struct mCore *core, bool on) {
	int slot = hook_slot_of(core);
	if (slot < 0) return false;
	arena[slot] = on;
	return true;
}

static bool netbattle(void) {
	return arena[hook_slot()];
}

static HookAct chain_gate(HookRegs *r, void *user) {
	(void)user;
	r->r[0] = netbattle() ? 0x46 : 0;
	return HOOK_CONTINUE;
}

static HookAct chain_transfer(HookRegs *r, void *user) {
	(void)user;
	if (!netbattle() || r->r[0] > 1 || r->r[1] != (r->r[0] ^ 1u)) return HOOK_RETURN;
	uint32_t src = BN6_BATTLE_NAVI + r->r[0] * BN6_BATTLE_NAVI_SIZE;
	uint32_t dst = BN6_BATTLE_NAVI + r->r[1] * BN6_BATTLE_NAVI_SIZE;
	uint8_t bugs[BN6_BATTLE_NAVI_SIZE], other[BN6_BATTLE_NAVI_SIZE];
	for (unsigned i = 0; i < BN6_BATTLE_NAVI_SIZE; ++i) {
		bugs[i] = hook_read8(src + i);
		other[i] = hook_read8(dst + i);
	}
	xchips_bugchain(other, bugs);
	for (unsigned i = 0; i < BN6_BATTLE_NAVI_SIZE; ++i)
		if (other[i] != hook_read8(dst + i)) hook_write8(dst + i, other[i]);
	return HOOK_RETURN;
}

/* BN4 steps the signal once more while the battle is stopped. Align
 * just its opening frame. The actor clock and HP already agree. */
static HookAct signal_step(HookRegs *r, void *user) {
	(void)user;
	uint32_t at = r->r[5] + BN6_OBJ_SPRITE_TICKS;
	uint8_t ticks = hook_read8(at);
	if (ticks) hook_write8(at, ticks - 1);
	return HOOK_CONTINUE;
}

bool xchips_support_install(void) {
	bool signal = false, chain = false;
	for (int i = 0; i < xchips_bn4_count; ++i) {
		const XVirusFamily *f = &xchips_bn4[i].code;
		if (xvirus_is_code(f, BN4_SIGNAL_FIRST_STEP)) {
			uint32_t step = xvirus_code_at(f, BN4_SIGNAL_FIRST_STEP | 1u);
			signal = step && emu_hook(step & ~1u, signal_step, NULL);
		}
		if (!xvirus_is_code(f, BN4_BUGCHAIN_TRANSFER)) continue;
		uint32_t gate = xvirus_code_at(f, BN4_BUGCHAIN_GATE | 1u);
		uint32_t copy = xvirus_code_at(f, BN4_BUGCHAIN_TRANSFER | 1u);
		chain = gate && copy && emu_hook(gate & ~1u, chain_gate, NULL) && emu_hook(copy & ~1u, chain_transfer, NULL);
	}
	return signal && chain;
}
