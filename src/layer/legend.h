/* The older Net's legends (docs/game/bosses/legends.md): the strongest of
 * the Navis moved from BN5 and BN4 (issue #1057), BN5's last boss Nebula
 * Grey, BN4's last foe Duo, and each game's Bass, met in no act's pool but
 * at one decided place each, the deep acts of the endless net, where the
 * area's dress is their game's. The fork in Lan's HP before the act offers
 * the legend's way beside the act's own: taken, he waits in the guardian's
 * place, staged as the super bosses are (super_boss.h super_grand), above
 * the act's band in a form his record and the Net choose, and his data pays
 * a GigaChip in place of a Navi chip, beside the run's form's power. Who they are,
 * where each is offered, their forms and what they pay: numbers and rules,
 * their words in legend_lines.c. */
#ifndef CW_LEGEND_H
#define CW_LEGEND_H

#include <stdbool.h>

/* The legends' navi numbers, as guardians.h numbers them (each comes once
 * his own pull request has moved him: until then none is offered) */
#define LEGEND_BN5_BASS    21   /* guardians.h GUARDIAN_BN5_BASS */
#define LEGEND_NEBULA_GREY 22   /* guardians.h GUARDIAN_NEBULA_GREY */
#define LEGEND_BN4_BASS    47   /* guardians.h GUARDIAN_BN4_BASS: BN4's seat 13 */
#define LEGEND_DUO         58   /* guardians.h GUARDIAN_BN4_DUO: BN4's seat 24 */

/* The deep acts a legend may wait at the end of, 0-based in a cycle: the
 * Undernet's (act 5) and the Graveyard's (act 6) */
#define LEGEND_UNDERNET_ACT  4
#define LEGEND_GRAVEYARD_ACT 5

/* Whether `navi` is one of the legends; his deep act (LEGEND_*_ACT) and the
 * game whose dress brings him (XROM_*), -1 for none; the legend at `k` of
 * their list, 0 past its end */
bool legend_navi(int navi);
int legend_act(int navi);
int legend_game(int navi);
int legend_at(int k);
/* The legend the fork before act `act` (0-based in its cycle) offers beside
 * the act's own way: the endless net's Undernet, where BN5 dresses it, BN5's
 * Bass, where BN4 does, BN4's; its Graveyard, where BN5 dresses it as its
 * Nebula Area, Nebula Grey, else, with BN4's ROM in, Duo. Each once moved
 * into BN6's engine, the older nets' extra on. 0 none (legend_offer.c). */
int legend_offered(int act);
/* His form at `depth` (his version, as xguardian_encounter takes it): his
 * first meeting's above the act's band, the next once MegaMan has beaten
 * him in any run, his strongest on every Net after the first */
int legend_form(int navi, int depth);
/* ... his version at `step` of that order (legend_step's) */
int legend_form_at(int navi, int step);
/* The form's place in that order (0 first, 1 beaten, 2 a later Net), for
 * his words and card */
int legend_step(int navi, int depth);
/* The GigaChip his data pays (BN6's chip id): the first of his own that
 * plays in BN6's battles here; 0 none */
int legend_chip(int navi);

#endif
