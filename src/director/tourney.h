/* A tournament on a layer from its Mr.Prog's question to its champion's
 * prize (tourney.c; docs/game/tournament.md): an event off the way, as the
 * rival's duel is. Entered once: BN4's bracket, three rounds in a row with
 * MegaMan's HP carried, and the prize its champion's alone. A round lost
 * is not the run's end: the blow that would delete MegaMan is taken short
 * of it, and he is out. */
#ifndef CW_TOURNEY_H
#define CW_TOURNEY_H

#include <stdbool.h>
#include <stdio.h>

/* (Its course's hooks for the director's frame, a layer's begin and a
 * CONTINUE are director_state.h's: tourney_begin_layer, tourney_resume,
 * tourney_asked, tourney_update, tourney_fighting, tourney_battle_over.) */
/* Its course holds the layer (from the Yes to its end): no warp, no other
 * staging. */
bool tourney_busy(void);
/* This layer's tournament won (MegaMan's Tournament colors:
 * docs/game/looks-earning.md, Earning). */
bool tourney_won(void);
/* The Navi of the round under way (a battle's foe, for its record). */
int tourney_foe(void);
/* The tournament in a state's words (director_describe; tests/scenarios'
 * extras_tourney): `bracket none` on a layer without one; else waiting
 * (its Mr.Prog stands, not entered), asking (his question open), entered
 * (the Yes, before BN4's screen), screen (BN4's, off the map), round (one
 * under way: its card, its battle), won or lost; `round N` (1 to 3, 4 all
 * won), `roundfoe NAME`, `rank N` (0 The Den Battle Tournament to 3 the
 * Free Tournament) and `tourneyswon N`, the run's. */
void tourney_describe(FILE *f);

#endif
