/* The dev economy report: what a run hands out, layer by layer and act by
 * act, against its bands, without the game (economy_report.c,
 * docs/game/economy/, docs/devtools/). */
#ifndef CW_ECONOMY_REPORT_H
#define CW_ECONOMY_REPORT_H

#include "foes.h"

/* Writes the report to `spec`'s path (PATH[:RUNS]); 0 when written. */
int economy_report_run(const char *spec);
/* The prize of the tournament on the layer at `depth`, where one stands
 * and the measured run enters and wins it (docs/game/tournament.md): its
 * champion's Navi chips and their codes (economy_bracket.c); how many, 0
 * none */
int economy_tourney_prize(int depth, int chip[3], int code[3]);

#endif
