/* The older nets in the state's words (older_describe.c; docs/devtools/
 * agents-tools.md, tests/scenarios' xrom_*): BN5's and BN4's areas, Navis,
 * viruses, chips and Souls as a run with their ROMs holds them, a fact a
 * line, each line's first word its own. It reads the run, the layer and
 * the battle's RAM, and writes nothing.
 *
 * Always `claims N`, the installers' writes over another's bytes since the
 * core started (claims.h; 0 with every game's ROM). In a run: `acts` (each act's area by its game, bn6, bn5 or bn4, in the
 * run's order), `olderacts N`, `olderguards N` (acts ending at an older
 * net's Navi), `soulsheld MASK` (BN5's Souls the run holds). On a layer: `areafrom GAME`, `guardianfrom GAME`,
 * `guardianstands ANIM shown|unseen` (his NPC's animation, and whether his
 * sprite draws it; one of BN4's the diagonal it shows him in, `front-left`,
 * `front-right`, `back-left` or `back-right`), and on a Glitch layer
 * `copyform NAVI` and `copystands ANIM` (its copy's first body, its NPC's
 * animation). In a battle:
 * `enemyhp N` (the enemies' together), `enemynames A+B`,
 * `enemypanels XY+XY` (column and row from 1, in the same order),
 * `olderfoes N` (those moved in from an older net), `olderrecord ADDR|none`
 * (the older net's own record it was rolled from); on the Custom screen
 * `drawn ID+CODE ...` and `handpicks N`, after it `hand N`, `nextchip ID`,
 * `nextchipfrom GAME`, `nextpower N`; and where the Souls stand in the engine
 * `unite lit|grey|chosen|none` (UNITE under OK on the Custom screen),
 * `unitesoul N` (the Soul the last chip picked lights), `united N` (BN5's
 * Soul's number, 0 none), `unitedturns N`, `soulsused MASK`. */
#ifndef CW_OLDER_DESCRIBE_H
#define CW_OLDER_DESCRIBE_H

#include <stdio.h>

void older_describe(FILE *f);

#endif
