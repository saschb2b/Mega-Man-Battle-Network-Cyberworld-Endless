/* A guardian's title card, the tournament's question at the arena's door
 * and BN4's bracket screen between its rounds (boss_rounds.c), for the
 * guardian's sequence (boss.c; docs/game/tournament.md). */
#ifndef CW_BOSS_ROUNDS_H
#define CW_BOSS_ROUNDS_H

#include <stdbool.h>

#include "run.h"

/* Navi `navi`'s title card at `version`: "Guardian of" his area over his
 * name, or a tournament's round (0, 1, 2 the final; -1 none) */
void boss_title(int navi, int version, int round);
/* BN4's bracket screen, moved into BN6 (xbracket.h), with `won` of
 * MegaMan's rounds settled: off the map until its fade back, which brings
 * MegaMan back where he stands; random battles held from here
 * (emu_encounters_hold) */
void boss_bracket_open(const RunBracket *b, int won);
/* Whether it has come and gone, `t` the frames the staging has counted on
 * the map since it opened (frames off the map since, then a beat back on
 * it; or it never showed): the map's arrival it changed put back */
bool boss_bracket_back(int t);
/* The tournament's question at the arena's door (docs/game/tournament.md,
 * The question), the layer's flags its memory (LAYER_TOURNEY_ASKED_FLAG,
 * LAYER_TOURNEY_FLAG): what was answered, -1 not yet, 0 No, 1 Yes */
int boss_tourney_answer(void);
/* MegaMan asks whether to enter, the final `navi`, the cursor on No
 * (talk_ask); false where no talk can begin yet */
bool boss_tourney_ask(int navi);
/* ... and whether it still holds the staging: its talk open, or MegaMan
 * not yet free after it (the door's save is taken of a free MegaMan) */
bool boss_tourney_asking(void);
/* The question answered (`yes_unasked`: Yes without it, --dev tourneyyes):
 * kept in the flags and counted among the run's choices; whether Yes */
bool boss_tourney_answered(bool yes_unasked);
/* How many of the two rounds' Navi chips the Pack and folder hold (a
 * state's words: boss_bracket_describe) */
int boss_round_chips(const RunBracket *b);

#endif
