/* Getting the game from power-on to MegaMan standing in the net. */
#ifndef CW_BOOT_H
#define CW_BOOT_H

#include <stdbool.h>
#include <stdint.h>

/* Powers on, starts a new game and lands in Central Area 1 without the
 * story, reusing the state kept in the data directory where there is one
 * and it holds a new game (a played one's made again, issue #688).
 * `from`: that state read from another file (NULL its own), a test's. */
bool emu_boot(const char *from);

/* What a run gains, read in the game as it stands: zenny, BugFrags,
 * MegaMan's maximum and base HP, the RegUPs, SubChips and NaviCust
 * programs among the key items, the pack's chips (the folder's among
 * them). True where it is BN6 just past its NEW GAME (no zenny, 100 HP,
 * none of the items, the Standard folder's thirty chips); nothing changed. */
typedef struct {
	unsigned zenny, frags, max_hp, base_hp;
	int items, chips;
} EmuNewGame;
bool emu_new_game_seen(EmuNewGame *g);
/* The last emu_boot's kept state, where it held a played game and was made
 * again (issue #688): its readings; NULL where it was a new game's (or
 * none was kept) */
const EmuNewGame *emu_boot_remade(void);

#endif
