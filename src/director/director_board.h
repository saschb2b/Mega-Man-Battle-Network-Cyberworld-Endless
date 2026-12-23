/* The NaviCust's board watched (director_board.c), for the director's other parts. */
#ifndef CW_DIRECTOR_BOARD_H
#define CW_DIRECTOR_BOARD_H

#include <stdbool.h>
#include <stdint.h>

#include "navicust.h"

bool off_board_explained(int v);
void off_board_explain(int v);
void off_board_forget(void);
void off_board_save(void);
void off_board_load(void);
const char *program_off_board(int *variant);
int board_programs(uint8_t *out, int max);
/* Variant `v` beside the programs placed, by any laying out: as the PET has them; `program`'s compressed besides (0 none) */
bool fits_beside_placed(int v);
bool fits_beside_with(int v, int program);
void grant_spins(void);
void spins_sync(void);
/* board_drafts.c: what the profile knows, for the drafts' packing: the Spins found and the compression codes (navicust_set_spins, navicust_set_codes) */
void drafts_sync(void);
/* SoulT+1 open to the layer's draft and vendor, or not (navicust_set_soul): once its objects are known, before their scripts */
void soult_sync(void);
/* ... and the floor of the act to come open to its guardian's draft (navicust_set_floor) */
void floor_sync(void);
void item_given(int item);
void spin_watch(void);
void reg_watch(void);
void code_watch(void);
void codes_bring(void);
NaviBoard board_now(void);
const char *bug_cause(void);
bool fits_as_it_stands(int v);
/* A guardian's draft left for its BugFrags, counted among the run's choices */
void draft_skip_watch(void);
void bug_watch(void);
/* A battle over, `won` or not: a win with bugs on the board earns BugFrags. */
void bug_pay_battle(bool won);
void dev_programs(void);

#endif
