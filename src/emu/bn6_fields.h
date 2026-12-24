/* The game's fields in the engine's units, where bn6.h's name a raw format:
 * MegaMan's (or Lan's) place on the map, in whole world units (16.16), and
 * whether the game's fade covers the screen. */
#ifndef CW_BN6_FIELDS_H
#define CW_BN6_FIELDS_H

#include "bn6.h"
#include "bn6_map.h"
#include "bn6_pet.h"
#include "emu.h"

/* An object's first byte, its flags: whether the game draws it (BN6_PLAYER's:
 * bn6f MakeOWPlayerInvisible_809e13c clears the bit, MakeOWPlayerVisible
 * sets it) */
#define BN6_OBJECT_VISIBLE 0x02

static inline int bn6_player_x(void) { return (int)emu_read32(BN6_PLAYER_X) >> 16; }
static inline int bn6_player_y(void) { return (int)emu_read32(BN6_PLAYER_Y) >> 16; }
static inline int bn6_player_z(void) { return (int)emu_read32(BN6_PLAYER_Z) >> 16; }

/* BN6's own fade of the screen under way, or the white or dark it holds
 * after one (eScreenFade's first byte): a jack-in's flash, a warp's, a
 * jack-out's, and the fade back in after each */
static inline bool bn6_screen_faded(void) { return emu_read8(BN6_SCREEN_FADE) == 1; }

/* Whether a SneakRun's walk isn't used up yet */
static inline bool bn6_sneaking(void) { return emu_read32(emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_STEPS) + BN6_STEPS_SNEAK) != 0; }

/* Central Town's storm only. Other effects can own the same slot. */
static inline bool bn6_snowing(void) {
	return emu_read8(BN6_EFFECT_SLOT + BN6_EFFECT_ARMED) && emu_read32(BN6_EFFECT_SLOT + BN6_EFFECT_FRAME) == BN6_SNOW_FRAME;
}

#endif
