/* The tournament's bracket (docs/game/tournament.md): its draw from the
 * Navis moved of the games present (run.h's run_bracket_draw), the run's
 * record that ranks it, and its eight entrants as BN4's bracket screen,
 * moved into BN6, takes them (xbracket.h). */
#ifndef CW_BRACKET_H
#define CW_BRACKET_H

#include <stdbool.h>

#include "run.h"
#include "xbracket.h"

/* The run's record of its tournaments, in BN6's event flags, which a
 * run's state carries from layer to layer and a new game starts without
 * (docs/engine/emulation/layer.md): how many it has won, 0 to 3, two
 * flags, and the Navi the last one won ended on, seven. */
#define TOURNEY_RANK_FLAG    0x14EB   /* 0x14EB-0x14EC */
#define TOURNEY_REMATCH_FLAG 0x14ED   /* 0x14ED-0x14F3 */
/* The rank of the tournament the run finds next (0 The Den Battle
 * Tournament, 1 The Eagle Tournament, 2 The Red Sun Tournament, 3 the Free
 * Tournament): those it has won, or the dev's (run_debug_tourney_rank) */
int bracket_rank(void);
/* The Navi the last tournament won ended on, who comes back in the next
 * one's second round; 0 none */
int bracket_rematch(void);
/* A tournament won, its final `final`: the rank a step up, he the rematch */
void bracket_record_won(int final);
/* The bracket of the tournament on the layer at `depth`, at `rank` with
 * `rematch` (the run's: bracket_rank, bracket_rematch; the reports': any) */
void bracket_draw(int depth, int rank, int rematch, RunBracket *b);
/* A round's Navi chip, as his Guardian Data would give it: his chip at the
 * version fought (BN5's xguardian_chip), its code into *code; 0 none */
int bracket_chip(int navi, int version, int depth, int *code);
/* BN4's tournament whose title the screen shows at rank `rank`: The Den
 * Battle Tournament, The Eagle Tournament, The Red Sun Tournament, then
 * the Free Tournament, BN4's own four in its order; and its name */
int bracket_tournament(int rank);
const char *bracket_title(int rank);
/* The eight entrants, `won` rounds of MegaMan's settled (0 before the
 * first, 3 after the final): MegaMan first, the first round's Navi beside
 * him, the second's in the next pair, the final's in the other half; the
 * four others lose their matches. `out`: MegaMan fell in the round after
 * those won, his plate dark and that round's Navi through. */
void bracket_entrants(const RunBracket *b, int won, bool out, XbrEntrant e[BN4_ENTRANTS]);

#endif
