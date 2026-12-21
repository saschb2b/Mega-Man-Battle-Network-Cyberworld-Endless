/* The dev economy report: what a run hands out, layer by layer and act by
 * act, against its bands, without the game (economy_report.c,
 * docs/game/economy/, docs/devtools/). */
#ifndef CW_ECONOMY_REPORT_H
#define CW_ECONOMY_REPORT_H

#include <stdio.h>

#include "foes.h"

#define ECON_RUNS_MAX 1000

/* One layer of the spending simulation. The offers are alternatives.
 * Stock is the dealer's chips alone, including all copies of the answer. */
typedef struct {
	int field, battles, guardian, memories;
	int cash, capped_cash;
	int stock, answer, extra, memory;
} EconLayer;

void economy_start_run(int r, int threat);
EconLayer economy_layer(int depth, int *fragments);
int economy_spending(FILE *out, int runs);

/* Writes the report to `spec`'s path (PATH[:RUNS]); nonzero on an error or failed guard. */
int economy_report_run(const char *spec);
/* The prize of the tournament on the layer at `depth`, where one stands
 * and the measured run enters and wins it (docs/game/tournament.md): its
 * champion's Navi chips and their codes (economy_bracket.c); how many, 0
 * none */
int economy_tourney_prize(int depth, int chip[3], int code[3]);

#endif
