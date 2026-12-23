/* A chip's power as its card shows it (docs/multirom/chips-code.md, A chip's
 * power on a card): what BN6's PET writes on the folder editor's card, a
 * number, "???" or nothing. A record's own power is none of it as it stands:
 * from 1000 on it is the number of a routine that computes one, not a damage
 * (NumbrBl's 1021), and BN6 shows none for a chip whose record says so,
 * whatever it holds (AreaGrab's 10). Every card, list and sort of the
 * engine's asks here. */
#ifndef CW_CHIP_POWER_H
#define CW_CHIP_POWER_H

#include <stddef.h>
#include <stdint.h>

#define CHIP_POWER_NONE (-1)   /* nothing on its card: AreaGrab, a recovery chip, no chip */
#define CHIP_POWER_ODD (-2)    /* "???": one BN6 works out in the battle alone, NumbrBl's and Muramasa's by MegaMan's HP */

/* The number on chip `id`'s card, CHIP_POWER_ODD or CHIP_POWER_NONE: a Navi
 * chip SP's by MegaMan's best time against the Navi (chip_power_times), the
 * last of its row where he has none, as another game's Navis' always */
int chip_power_shown(int id);
/* ... in the card's words: "220", "???" or "" */
void chip_power_words(int id, char *out, size_t n);
/* ... for a MegaMan who has deleted no Navi yet, by the ROM alone: the same
 * in every game, so what the engine's rolls may weigh a chip by */
int chip_power_fresh(int id);

/* What the running game knows of a power, given in the update after its
 * frame, since nothing drawn reads the game (docs/engine/emulation/
 * thread.md): MegaMan's best times as BN6_NAVI_TIMES has them, NULL none
 * (src/emu/xchips_shown.c); */
void chip_power_times(const uint8_t *times);
/* ... and a power the engine wrote into the game's record of chip `id`
 * over the ROM's (src/director/darkbn6.c: a DarkChip's, by the BugFrags held) */
void chip_power_written(int id, int power);

#endif
