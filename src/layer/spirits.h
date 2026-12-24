/* BN6's EvilSpirits on a layer (net_games.h's GAME_SPIRITS;
 * docs/game/field-games.md): they hover where net_spirits.c has placed
 * them, solid, and near them A opens the game's own aim with its
 * SoulWeapons. Whoever is left beside MegaMan after a strike bites. Once
 * all are gone the net is itself again. */
#ifndef CW_SPIRITS_H
#define CW_SPIRITS_H

#include <stdbool.h>
#include <stdio.h>

/* Ours, past the gone flags of the most a layer has, in the second floor's
 * place (BN6_FLAG_SPIRIT_GONE): A opens the aim, */
#define SPIRITS_NEAR_FLAG 0x0764
/* ... the field has been seen from near, and what is said of it */
#define SPIRITS_SAID_FLAG 0x0765
/* ... and it is cleared, its pay reckoned */
#define SPIRITS_DONE_FLAG 0x0766

/* Puts the layer's spirits on map (group, number), after mapslot_install:
 * true where the layer has none, false where the map has no room for them. */
bool spirits_install(int group, int number);
/* As a layer begins: all of them are out */
void spirits_begin(void);
/* A frame on the layer's map; `free` while MegaMan may be asked for a strike */
void spirits_update(bool free);
/* Whether they are out, and the layer haunted */
bool spirits_out(void);
/* MegaMan stands near one of them, for the first time on the layer */
bool spirits_met(void);
/* Whether the i-th hovers there still, and where: its panel */
bool spirits_stands(int i, int *x, int *y);
/* The strikes left, of all the weapons */
int spirits_strikes(void);
/* How far from MegaMan the nearest of them is that a strike of his could
 * take from where he stands and the way he faces, in the world's units
 * squared; 0 none */
int spirits_ahead(void);
/* The weapon MegaMan aims (net_spirits.h's SOUL_*), -1 while he doesn't */
int spirits_aims(void);
void spirits_describe(FILE *f);

#endif
