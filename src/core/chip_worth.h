/* How useful a chip is to a run beside the others (docs/game/progression/
 * chip-worth.md): what a Server and Tab's boxes choose the best of a few by.
 * A chip's power alone made nothing of the chips that help: FullCust,
 * AreaGrab and Invisibl lost to any Cannon, and two Servers in three
 * offered three chips that hit. By the ROMs alone, never a save, so a seed
 * makes the same picks in every game. */
#ifndef CW_CHIP_WORTH_H
#define CW_CHIP_WORTH_H

#include <stdbool.h>

/* True for a chip that hits, a number or "???" on its card or not; false for
 * one that helps, and for none */
bool chip_attacks(int id);
/* Chip `id`'s worth on the scale of BN6's MB, 1 to 99: the MB its game gives
 * it (BN5's and BN4's brought to BN6's), or where a run sees it otherwise a
 * value of the project's own. 0 for none */
int chip_worth(int id);

#endif
