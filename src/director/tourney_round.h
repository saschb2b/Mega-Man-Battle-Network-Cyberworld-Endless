/* A tournament's round and its champion's prize (tourney_round.c), for its
 * course (tourney.c; docs/game/tournament.md). */
#ifndef CW_TOURNEY_ROUND_H
#define CW_TOURNEY_ROUND_H

#include <stdbool.h>

#include "run.h"

/* Round `round` of bracket `b` fought now, as a guardian's battle is
 * forced: its Navi's moved id at the round's version, his HP the round's;
 * the blow that would delete MegaMan taken short of it (battle_spare.c),
 * and nothing paid on its RESULT, the prize being the champion's. The HP
 * he is fought at. */
int tourney_round_fight(const RunBracket *b, int round);
/* ... and its end kept: his record with MegaMan (rivals.sav), and the
 * version beaten for the Battle Lab */
void tourney_round_record(const RunBracket *b, int round, bool won);
/* The champion's prize said and given (tourney_words.c's script): the
 * Navi chips bracket `b`'s rank pays, the final's at The Den Battle
 * Tournament, the last two rounds' at The Eagle Tournament, all three from
 * The Red Sun Tournament on, and the patch-up; false while no talk can
 * begin. How many chips a rank pays: tourney_prize_chips. */
bool tourney_prize_talk(const RunBracket *b);
int tourney_prize_chips(int rank);

#endif
