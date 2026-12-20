/* The rival's duel (director_duel.c), for the director's other parts. */
#ifndef CW_DIRECTOR_DUEL_H
#define CW_DIRECTOR_DUEL_H

#include <stdbool.h>
#include <stdio.h>

enum { DUEL_CARD_OFF, DUEL_CARD_OFFER, DUEL_CARD_RESULT };
void duel_card_frame(void);
void duel_card_describe(FILE *f);
void duel_deleted(void);
void resume_duel(void);
bool duel_fought(void);
bool duel_layer(void);
void official_sync(bool resumed);
void duel_roll(void);
/* whether Chaud has called Lan before (his first words said) */
bool duel_called_before(void);
/* the duel's end: won, or not (and `spared`: ProtoMan's deleting blow
 * ended his netbattle, battle_spare.h) */
void duel_verdict(bool won, bool spared);

#endif
