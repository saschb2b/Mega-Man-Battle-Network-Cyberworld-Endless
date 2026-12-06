/* A BonusPanel as BN5's (docs/game/liberation/bn5/bonus-panels.md): the
 * Liberation command on it frees it without a battle and without the
 * Navi's action; three white flashes, then BN5's roulette on the phase
 * banner's band, its five slots in BN5's order, stopped by A, and the slot
 * stopped on given as BN5 gives it (liberation_bonus.c). Its picture is
 * liberation_roulette.c's. */
#ifndef CW_LIBERATION_BONUS_H
#define CW_LIBERATION_BONUS_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

/* The roulette's slots, BN5's order (BN5_LIB_BONUS_*) */
enum { LIB_BONUS_SHIELD, LIB_BONUS_HP, LIB_BONUS_OP, LIB_BONUS_CHIP, LIB_BONUS_HIT, LIB_BONUS_SLOTS };

/* (the course's hooks: liberation_state.h's lib_bonus_begin, _update and
 * _keys) The roulette spinning, A awaited (the autopilot's) */
bool lib_bonus_spinning(void);
/* ... in the state's words (liberation_describe.c): `roulette SLOT` while
 * it spins and A is heard (shield, hp, orderpoints, chip, hit: the slot A
 * would stop on), `bonus SLOT` the last a BonusPanel gave since the game
 * began (none: none yet) */
void lib_bonus_describe(FILE *f);
/* A BonusPanel freed whose gift is still to come (its flashes, the
 * roulette, the slot stopped on): its panel at `x`,`y`, which a save keeps
 * a BonusPanel, as a CONTINUE goes on from MegaMan's move (liberation_save.c) */
bool lib_bonus_unopened(int *x, int *y);
/* Major Hit stopped on and its blow not yet struck (MegaMan's line of it,
 * the camera on its way): the unit it falls on (0 the Darkloid), -1 none;
 * a save strikes it in what it keeps, as a CONTINUE goes on from MegaMan's
 * move (liberation_save.c). Its blow on the Darkloid's board HP `hp` of
 * `max`: a fifth of his max off, never to none (BN5's) */
int lib_bonus_blow_due(void);
int lib_bonus_blow_hp(int hp, int max);

/* What its picture shows this frame: a flash's whiteness (16ths, 0 none);
 * the band's rows (0 none); the icon's slot and its x on the picture
 * (`icon` false: none); the words' animation (-1 none) */
typedef struct {
	int white;
	int band_top, band_rows;
	bool icon;
	int slot, icon_x;
	int words;
} LibBonusView;
void lib_bonus_view(LibBonusView *v);

#endif
