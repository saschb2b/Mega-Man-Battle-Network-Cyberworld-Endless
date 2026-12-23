/* Every chip's power as the engine's cards show it (src/core/chip_power.h)
 * against BN6's own word for it (power_check.c; docs/devtools/net-square.md),
 * as --input's "trade powers" asks: BN6's routine for the pack's Attack sort
 * (BN6_PACK_POWER), which reads a chip's power as the PET's card does, is run
 * in the game for each chip id, and for its Navi chips SP at every step of
 * MegaMan's best time. It takes a frame of the game a power, some 1,400. */
#ifndef CW_POWER_CHECK_H
#define CW_POWER_CHECK_H

#include <stdio.h>

void power_check(void);
/* The last check, nothing before the first: `powerschecked N` compared,
 * `powerswrong K` that said otherwise, `powerwrong ID OURS BN6'S` the first
 * of them (each on the game's output) */
void power_check_describe(FILE *f);

#endif
