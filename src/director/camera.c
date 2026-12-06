/* BN6's camera on a layer, whose it is (issue #1016). BN6's map follows
 * MegaMan: its mode 1 copies the three words its follow pointer names,
 * BN6_PLAYER_X's, every frame, and a map's entry keeps both as they were
 * (camera_init; docs/rom/liberation.md, the camera's row). The engine
 * takes it in one place, a liberation's board (liberation_camera.c), which
 * puts it back as it lets go; a hold never let go left it still on every
 * layer after, through the PET's Save, while MegaMan walked out of the
 * picture. So at a layer's checkpoint, MegaMan free and no board holding
 * it, a camera left so follows him again, and says it did. */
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

const char *camera_holder(void) {
	uint32_t cam = camera_at();
	if (!cam) return "other";
	if (board_holds()) return "board";
	uint8_t mode = emu_read8(cam + BN6_CAMERA_MODE);
	if (mode == 0) return "still";
	return mode == 1 && emu_read32(cam + BN6_CAMERA_FOLLOW) == BN6_PLAYER_X ? "megaman" : "other";
}

void camera_settle(void) {
	uint32_t cam = camera_at();
	if (!cam || !D.active || D.town || board_holds()) return;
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
