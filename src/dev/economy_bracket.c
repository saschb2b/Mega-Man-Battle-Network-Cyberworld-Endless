/* The tournament's rounds in the economy report (economy_report.h). */
#include "economy_report.h"

#include "bracket.h"
#include "loot.h"
#include "run.h"

int economy_tourney_prize(int depth, int chip[3], int code[3]) {
	/* (where a tournament stands on the layer, one in two entered and won,
	 * by a coin of the seed and the layer: assumed, until the statistics
	 * read how often its Yes is said and its final won,
	 * docs/game/tournament.md, Measured; at its first rank, The Den Battle
	 * Tournament, which most a run finds are: the final's Navi chip) */
	uint32_t h = (run.seed ^ 0x54524E59u ^ (uint32_t)depth * 0x9E3779B9u) * 2654435761u;   /* "TRNY" */
	if (!run_tourney_at(depth) || !(h >> 8 & 1)) return 0;
	RunBracket b;
	bracket_draw(depth, 0, 0, &b);
	chip[0] = bracket_chip(b.prize[2], b.prize_version[2], depth, &code[0]);
	return chip[0] > 0 ? 1 : 0;
}
