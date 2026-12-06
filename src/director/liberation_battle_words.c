/* What a liberation's battle stakes, in words: the stakes box's lines, in
 * the chat font as the command window beside it, mixed case as BN6 sets
 * the information beside a list (docs/engine/ui.md, Letters). */
#include "liberation_battle_words.h"

#include <stdio.h>

void lib_stakes_words(const LibStakes *s, char *a, size_t na, char *b, size_t nb) {
	b[0] = 0;
	if (s->darkloid) {
		snprintf(a, na, "%d turns: deletes him", s->turns);
		return;
	}
	if (s->hole) {
		snprintf(a, na, "%d turns: closes it,frees %d", s->turns, s->freed);
		return;
	}
	if (s->unit) snprintf(a, na, "%d turns: deletes it", s->turns);
	else snprintf(a, na, "%d turns: frees %d", s->turns, s->freed);
	if (s->one_turn > 0) snprintf(b, nb, "1 turn: %d more", s->one_turn);
}

void lib_surrounded_words(const LibStakes *s, bool alone, char *c, size_t nc) {
	c[0] = 0;
	/* (not "turns": the line above counts the battle's turns; beside the
	 * first turn's count, BN5's own word for it alone) */
	if (s->surrounded) snprintf(c, nc, "%s", alone ? "Surrounded: L/R face back" : "Surrounded!");
}
