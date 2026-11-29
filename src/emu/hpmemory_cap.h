/* HPMemory past 1000 max HP (issue 934). BN6's GiveItem routine counts an
 * HPMemory into MaxBaseHP (BN6_HP_MEMORY_ADD: 20 for each, the sum capped
 * at the word BN6_HP_MEMORY_CAP holds), so BN6 stops the max at 1000. The
 * core's ROM copy holds HPMEMORY_CEILING there instead: the most BN6's
 * four-digit screens draw and its 16-bit counts keep (BN6_GIVE_BUGFRAGS
 * caps at 9999 too). The player's ROM file is never written. */
#ifndef CW_HPMEMORY_CAP_H
#define CW_HPMEMORY_CAP_H

#include <stdint.h>

#define HPMEMORY_CEILING 9999u

/* The patch, once as the core starts (game_hooks.c): the word written
 * where the player's ROM holds BN6's 1000 there, and nothing where it
 * does not or the word is already the ceiling. */
void hpmemory_cap_install(void);

#endif
