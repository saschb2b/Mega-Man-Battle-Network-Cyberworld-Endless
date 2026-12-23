/* BN6's camera on a layer, whose it is (issue #1016). BN6's map follows
 * MegaMan: its mode 1 copies the three words its follow pointer names,
 * BN6_PLAYER_X's, every frame (docs/rom/liberation.md, the camera's row).
 * The arena and a liberation's board each give it back. A hold never
 * let go left it still on the board's layer till its exit (BN6's warp to
 * the next sets it again), through the PET's Save, while MegaMan walked
 * out of the picture. So at a layer's checkpoint, MegaMan free and no
 * board holding it, a camera left so follows him again, and says it did. */
#include "camera.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "bn6.h"
#include "bn6_fields.h"
#include "director.h"
#include "director_state.h"
#include "emu.h"
#include "liberation.h"
#include "run.h"

static uint32_t camera_at(void) { return emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CAMERA); }

/* (a board's pan under way: the board's step one that moves it) */
static bool board_holds(void) { return lib_camera_held() && lib_on(); }

/* Only take a camera following the player. Keep its follow pointer and
 * its height. The stage is level, and a pan can give it back by
 * changing the mode alone. */
static bool focused;

void camera_focus(int x, int y, int weight) {
	if (!weight && !focused) return;
	uint32_t cam = emu_ready() ? camera_at() : 0;
	if (!cam || !on_map()) { focused = false; return; }
	if (!weight) {
		emu_write8(cam + BN6_CAMERA_MODE, 1);
		focused = false;
		return;
	}
	if (!focused) {
		if (emu_read8(cam + BN6_CAMERA_MODE) != 1 || emu_read32(cam + BN6_CAMERA_FOLLOW) != BN6_PLAYER_X) return;
		emu_write8(cam + BN6_CAMERA_MODE, 0);
		focused = true;
	}
	int px = bn6_player_x(), py = bn6_player_y();
	emu_write32(cam + BN6_CAMERA_X, (uint32_t)(px * 256 + (x - px) * weight) * 256u);
	emu_write32(cam + BN6_CAMERA_Y, (uint32_t)(py * 256 + (y - py) * weight) * 256u);
}

void camera_place(int u, int v) {
	camera_focus(0, 0, 256);
	if (!focused) return;
	uint32_t cam = camera_at();
	emu_write32(cam + BN6_CAMERA_X, (uint32_t)((u / 2 - v) * 256));
	emu_write32(cam + BN6_CAMERA_Y, (uint32_t)((u / 2 + v) * 256));
}

const char *camera_holder(void) {
	uint32_t cam = camera_at();
	if (!cam) return "other";
	if (board_holds()) return "board";
	if (focused && D.duel_pan && !D.town) return "rival";
	if (focused) return D.town ? "archive" : "arena";
	uint8_t mode = emu_read8(cam + BN6_CAMERA_MODE);
	if (mode == 0) return "still";
	return mode == 1 && emu_read32(cam + BN6_CAMERA_FOLLOW) == BN6_PLAYER_X ? "megaman" : "other";
}

void camera_settle(void) {
	uint32_t cam = camera_at();
	if (!cam || !D.active || D.town || focused || board_holds()) return;
	uint8_t mode = emu_read8(cam + BN6_CAMERA_MODE);
	uint32_t follow = emu_read32(cam + BN6_CAMERA_FOLLOW);
	/* (a board's hold left behind is let go with it: the board is done) */
	if (lib_camera_held()) lib_camera_mend();
	/* (mode 1 on another place, or 0; any other mode is BN6's own) */
	if (mode > 1 || (mode == 1 && follow == BN6_PLAYER_X)) return;
	emu_write32(cam + BN6_CAMERA_FOLLOW, BN6_PLAYER_X);
	emu_write8(cam + BN6_CAMERA_MODE, 1);
	/* (said always: a player's log.txt names it next time) */
	fprintf(stderr, "camera: mended on layer %d (mode %d, following %08x), following MegaMan again\n", run.depth, mode, follow);
}

void director_dev_camera_still(void) {
	uint32_t cam = camera_at();
	if (cam) emu_write8(cam + BN6_CAMERA_MODE, 0);
}
