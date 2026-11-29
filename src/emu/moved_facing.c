/* moved_facing.h: a foe's facing after it moves, on a Surrounded field. */
#include "moved_facing.h"

#include <stdio.h>

#include "bn6.h"
#include "bn6_forms.h"
#include "debug.h"
#include "emu.h"
#include "hook.h"

/* (r5 the object that moved; the routine then turns its sprite by +0x17) */
static HookAct moved(HookRegs *r, void *user) {
	(void)user;
	uint32_t settings = hook_read32(BN6_BATTLE_SETTINGS), o = r->r[5];
	if (!settings) return HOOK_CONTINUE;
	int flip = moved_facing_flip(hook_read8(settings + BN6_SETTINGS_SIDES), hook_read8(o + BN6_T1_ALLIANCE), hook_read8(o + BN6_T1_PANEL_X));
	if (flip < 0 || flip == (hook_read8(o + BN6_T1_FLIP) & 1)) return HOOK_CONTINUE;
	if (emu_debug_on()) fprintf(stderr, "moved: the object at %08x on column %u turned to face %s\n", (unsigned)o, hook_read8(o + BN6_T1_PANEL_X), flip ? "right" : "left");
	hook_write8(o + BN6_T1_FLIP, (uint8_t)flip);
	return HOOK_CONTINUE;
}

void moved_facing_install(void) {
	if (!emu_hook(BN6_MOVE_END, moved, NULL)) fprintf(stderr, "moved: no hook at %08x: a foe that crosses a Surrounded field keeps its facing\n", (unsigned)BN6_MOVE_END);
}
