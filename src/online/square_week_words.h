/* What is said of the week's net in the Square (square_week_words.c,
 * docs/online/weekly-net.md; docs/voice/rules.md): the greeter Mr.Prog's
 * post and question beside the Board, and the Board's dives. Nobody says
 * seed, run or ranking: the net shifted, Navis dive it, the Board lists
 * how deep they say they got. */
#ifndef CW_SQUARE_WEEK_WORDS_H
#define CW_SQUARE_WEEK_WORDS_H

#include <stdbool.h>
#include <stdint.h>

#include "dive_wire.h"
#include "online_week.h"

/* What the greeter offers (square_week.c) */
typedef enum {
	WEEK_OFFER_NONE,       /* nothing: no week from this server */
	WEEK_OFFER_NEW,        /* this week's net, a dive to begin */
	WEEK_OFFER_AGAIN,      /* MegaMan's unfinished dive, to keep on with or begin again */
	WEEK_OFFER_ON,         /* MegaMan is on his dive now */
	WEEK_OFFER_TRADE,      /* a trade waits to go home first */
} WeekOffer;

enum { WEEK_AGAIN_OPTIONS = 3 };
extern const char *const square_week_again_options[WEEK_AGAIN_OPTIONS];

/* The portal's post on the week's net (pages, '|' between boxes);
 * `posted` the layer of MegaMan's dive the Board just took (0 none);
 * `first` no dive of this week's yet: a new dive's dates said once (else
 * a new dive's nothing but its question, issue #779). */
const char *square_week_post(WeekOffer offer, uint16_t week, int posted, bool first);
/* ... a new dive's question, one box (its end a '\n'): the week's net and,
 * `known` (the server's DIVERS heard), how many dive now; two lines */
const char *square_week_question(bool known, unsigned diving);
/* ... and the one page before it a player's first dive has: a dive is its
 * own, and what is found on it stays there (23 December 2026: a player
 * took one for their run, and their BtlrCard's viruses for lost); `den`
 * they have a Virus Den, which stays home as well */
const char *square_week_rule(bool den);
/* The portal's words where the server names no week. */
const char *square_week_closed(void);
/* The Board's posts of the week's net: its dates, its deepest dives as
 * reported (a "+" by a dive whose guardian fell to a party), MegaMan's
 * own, who dives now and where (`d`, NULL none), the week's fastest
 * guardian busts alone and by party size (`w`, NULL none), last week's
 * three. */
const char *square_week_board(const WeekBoard *b, uint16_t week, const DiveDivers *d, const WeekSplits *w);

#endif
