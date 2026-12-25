/* floor_sprites.h: the pads' sprites, by their objects. */
#include "floor_sprites.h"

#include <string.h>

#include "bn6.h"
#include "bn6_fields.h"
#include "emu.h"
#include "gba_tiles.h"
#include "npc.h"

#define IN_USE_SHOWN 3   /* BN6_NPC_IN_USE's bits: in use, drawn */
#define CAM_X        120
#define CAM_Y        80

/* The camera's place: of those BG1's scroll can mean, 256 apart, the one nearest MegaMan's */
static int camera(unsigned scroll, int near) { return near + (((int)scroll - near) % 256 + 384) % 256 - 128; }

static bool lies(uint32_t npc) {
	return (emu_read8(npc + BN6_NPC_IN_USE) & IN_USE_SHOWN) == IN_USE_SHOWN && (int8_t)emu_read8(npc + BN6_NPC_CENTER_X) == -NPC_FLOOR_BACK
		&& (int8_t)emu_read8(npc + BN6_NPC_CENTER_Y) == NPC_FLOOR_BACK;
}

void floor_sprites(const uint8_t *oam, const uint8_t *io, uint8_t laid[GBA_OBJS]) {
	int px = bn6_player_x(), py = bn6_player_y();
	int u = camera(gba_rd16(io, 0x14), px + py), v = camera(gba_rd16(io, 0x16), (py - px) / 2);
	memset(laid, 0, GBA_OBJS);
	for (uint32_t i = 0; i < BN6_NPC_COUNT; ++i) {
		uint32_t npc = BN6_NPC_OBJECTS + i * BN6_NPC_SIZE;
		if (!lies(npc)) continue;
		int x = (int16_t)emu_read16(npc + BN6_NPC_X16), y = (int16_t)emu_read16(npc + BN6_NPC_Y16), z = (int16_t)emu_read16(npc + BN6_NPC_Z16);
		gba_obj_lay(oam, CAM_X + x + y - u, CAM_Y + (y - x) / 2 - z - v, laid);
	}
}
