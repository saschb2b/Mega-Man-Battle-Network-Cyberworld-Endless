/* The ROUTE panel's words (fork_panel_text.c): its name, and what a row
 * says beside and under a way's name. */
#ifndef CW_FORK_PANEL_TEXT_H
#define CW_FORK_PANEL_TEXT_H

#include <stdbool.h>
#include <stddef.h>

/* The band names the panel on either page. */
const char *fork_text_title(void);
const char *fork_text_navigator(void);
/* The two tabs in Lan's HP, where an earlier area can be revisited. */
const char *fork_text_page(int page);

/* A place MegaMan cannot read: the Glitch layer's, a route left unfound */
const char *fork_text_unknown(void);
/* What an act's area has that another has not: the game it plays (GAME_*,
 * net_games.h; docs/game/field-games.md), else its first layer's strongest
 * call (its HOLDS_* bits, net.h); "" for nothing of note */
void fork_text_first(char *out, size_t n, int game, unsigned holds);
/* An act's second layer as it is: its Net Dealer and heal, and its strongest call */
void fork_text_middle(char *out, size_t n, unsigned holds);
/* A way's guardian, beside its name: his name where MegaMan knows him, else
 * NEW, as E-Mail marks a new mail (a tournament is asked at the arena's
 * door, docs/game/tournament.md, and changes no row) */
void fork_text_guardian(char *out, size_t n, const char *name);
/* A risked layer: what it is and pays (the Undernet's, a dark layer's and
 * its name, the Glitch layer's, Crosstalk's), ChargeMan's train and where
 * it goes, and what taking either gives up, the act's second layer's
 * dealer and heal */
const char *fork_text_undernet(void);
const char *fork_text_dark(void);
const char *fork_text_dark_name(void);
const char *fork_text_glitch(void);
const char *fork_text_radio(void);
const char *fork_text_air(void);
const char *fork_text_train(void);
const char *fork_text_ride(void);
const char *fork_text_stake(unsigned holds);
const char *fork_text_sealed(void);
const char *fork_text_sealed_side(void);
/* A dark layer's route left unfound, beside its row's "???": where it stayed */
const char *fork_text_missed_side(void);
/* A way back: what the trip holds; its price beside the name, behind the
 * slot's diamond, how much every guardian ahead grows with the Net's clock
 * at `clock` after the trip; and the same in words over the slot, two lines
 * apart by '|' */
const char *fork_text_back(unsigned holds);
void fork_text_back_price(char *out, size_t n, int clock);
void fork_text_back_note(char *out, size_t n, int clock);
/* MegaMan's HP, the NAVIGATOR box's tag: the panel stands over the field's HP box */
void fork_text_hp(char *out, size_t n, int hp, int max);

#endif
