/* Calls into the game's own routines (gamecall.h), through two standing
 * hooks (docs/engine/emulation/hooks.md; issue #33): at cbGameState, the game
 * mode's state update the main loop runs once a frame, a queued routine
 * runs in the update's place; where it returns, in the free ROM space, a
 * second hook keeps its r0 and r1 and goes back to the main loop, as the
 * update would have. The frame is the call's, as it was the borrowed
 * update's: the game skips one update a call, and with it the sprites
 * the update draws, so that frame shows none (issue #187); a call with
 * the update goes on into it instead, as BN6's own update calls the
 * routine partway. */
#include "gamecall.h"

#include <string.h>

#include "bn6.h"
#include "bytes.h"
#include "emu.h"

#define WARP_DATA FREE_WARP           /* a warp record and a one-entry warp list */
#define RETURN_AT FREE_CALL_RETURN    /* where a called routine returns: a hook */

/* The call: set between frames, run and answered by the hooks */
static struct {
	bool queued, done, update;
	uint32_t fn, arg[3], out[2];
	uint32_t lr, kept[8];   /* the main loop's return, and r4-r11 as the update found them */
} call;

static HookAct state_update(HookRegs *r, void *user) {
	(void)user;
	if (!call.queued) return HOOK_CONTINUE;
	call.queued = false;
	call.lr = r->lr;
	memcpy(call.kept, r->r + 4, sizeof call.kept);
	memcpy(r->r, call.arg, sizeof call.arg);
	r->lr = RETURN_AT | 1;
	r->r[12] = call.fn | 1;
	return HOOK_JUMP;
}

static HookAct returned(HookRegs *r, void *user) {
	(void)user;
	call.out[0] = r->r[0];
	call.out[1] = r->r[1];
	call.done = true;
	memcpy(r->r + 4, call.kept, sizeof call.kept);
	/* (the main loop's mov lr,pc; bx r0 left lr's Thumb bit clear; the
	 * update returns by pop {pc}, which keeps Thumb, and passes its own
	 * hook by with nothing queued) */
	if (call.update) {
		r->lr = call.lr;
		r->r[12] = BN6_OW_HOOK | 1;
	} else r->r[12] = call.lr | 1;
	return HOOK_JUMP;
}

void gamecall_install(void) {
	static bool done;
	if (done) return;
	done = true;
	emu_hook(BN6_OW_HOOK, state_update, NULL);
	emu_hook(RETURN_AT, returned, NULL);
}

static bool call_game(uint32_t fn, uint32_t r0, uint32_t r1, uint32_t r2, uint32_t out[2], bool update) {
	emu_sync();
	/* (a non-blocking queued call still waiting: finish it before starting ours) */
	if (call.queued) {
		for (int i = 0; i < 120 && !call.done; ++i) {
			emu_frame(0);
			emu_sync();
		}
		call.queued = false;
	}
	memset(&call, 0, sizeof call);
	call.update = update;
	call.fn = fn;
	call.arg[0] = r0;
	call.arg[1] = r1;
	call.arg[2] = r2;
	call.queued = true;
	/* (the update runs only in the game's own mode) */
	for (int i = 0; i < 120 && !call.done; ++i) {
		emu_frame(0);
		emu_sync();
	}
	call.queued = false;
	if (out) {
		out[0] = call.out[0];
		out[1] = call.out[1];
	}
	return call.done;
}

bool game_call_ret(uint32_t fn, uint32_t r0, uint32_t r1, uint32_t r2, uint32_t out[2]) { return call_game(fn, r0, r1, r2, out, false); }

bool game_call(uint32_t fn, uint32_t r0, uint32_t r1) { return call_game(fn, r0, r1, 0, NULL, false); }

bool game_call_then_update(uint32_t fn, uint32_t r0, uint32_t r1) { return call_game(fn, r0, r1, 0, NULL, true); }

bool game_call_queue(uint32_t fn, uint32_t r0, uint32_t r1) {
	emu_sync();
	if (call.queued) return false;
	memset(&call, 0, sizeof call);
	call.update = true;
	call.fn = fn;
	call.arg[0] = r0;
	call.arg[1] = r1;
	call.queued = true;
	return true;
}

bool game_call_queued_done(void) {
	emu_sync();
	return call.done && !call.queued;
}

void game_call_cancel(void) {
	emu_sync();
	call.queued = false;
}

/* the game starts a map's song only when it is not the one it last started:
 * after the intro, or a state whose song had stopped, forget it */
static void restart_music(void) {
	if (emu_read32(BN6_MUSIC_STATUS) & 0x80000000u) emu_write8(BN6_SONG_PLAYING, 0xFF);
}

void emu_warp(int group, int number, int x, int y, int facing) {
	emu_warp_at(group, number, x, y, 0, facing);
}

void emu_warp_at(int group, int number, int x, int y, int z, int facing) {
	restart_music();
	/* Warp2011bb0: the destination, warp index 1 of a list holding it */
	uint8_t data[32] = { (uint8_t)group, (uint8_t)number, 0, (uint8_t)facing };
	put32(data + 4, (uint32_t)x << 16);
	put32(data + 8, (uint32_t)y << 16);
	put32(data + 12, (uint32_t)z << 16);
	data[17] = 1;
	put32(data + 20, WARP_DATA);
	emu_write(WARP_DATA, data, sizeof data);
	emu_write(BN6_WARP, data, sizeof data);
	game_call(BN6_ENTER_MAP_ON_WARP, 0, 0);
}

void emu_warp_link(int entry) {
	restart_music();
	/* as the warp pad's trigger leaves it: under way, its index, same group kind */
	emu_write8(BN6_WARP_PENDING, 1);
	emu_write8(BN6_WARP_INDEX, (uint8_t)entry);
	emu_write8(BN6_WARP_GROUP_KIND, 0);
	game_call(BN6_WARP_DEPART_JACK_OUT, 0, 0);
}

void emu_warp_out(void) { emu_warp_link(1); }
