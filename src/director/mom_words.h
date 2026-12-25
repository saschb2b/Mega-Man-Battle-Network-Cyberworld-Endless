/* What is said at home by Lan's mother, and by his father on the night he
 * is there (home_mom.c, docs/world/home/mom.md). */
#ifndef CW_MOM_WORDS_H
#define CW_MOM_WORDS_H

#include <stdbool.h>

#include "mom.h"

/* What she knows as she speaks. */
typedef struct {
	int hour;                /* MOM_MORNING to MOM_BREAKFAST */
	int runs;                /* the dives that ended before this one: which of her words come round */
	bool won;                /* ... and the last of them brought the Nest down */
	bool december;
	const char *guardian;    /* the last whose copy fell on this one, NULL none */
	int beaten;              /* ... and how many did */
	bool seen, mailed;       /* her husband's keynote: watched, or its mail at least there */
	bool recorded;           /* ... and the TV plays it */
	int call;                /* his father's, where the base camp's story has one (town.h's TOWN_CALL_*) */
	bool five;               /* the other MegaMan is at the lab (other_mega.h), and she has not laid his plate yet */
	bool copies, rang;       /* and of what calls down there (docs/game/unknown-caller.md): they have seen all it copied; it has rung at the lab, and it rang her, too; each till she has said so */
	bool six;                /* it has a name and a home, and she has not laid its plate yet */
	bool letter, moved;      /* ... and it has drawn them the house they lived in: one of those came to this one, till she has said so; and Dad has the address */
	bool nap;                /* he has something to dream of (docs/game/dream-land.md), till she has told him to lie down */
} MomKnows;

/* What is on her mind at this visit, the `k`th from 0; NULL past the last. */
const char *mom_mind(const MomKnows *m, int k);
extern const char mom_copies[], mom_rang[], mom_letter[], mom_nap[];   /* (four of them, said once each) */
/* Of what she is at, or, walking, of anything; asked the `nth` time from 0. */
const char *mom_chore_words(const MomKnows *m, MomChore chore, int nth);
const char *mom_walking_words(int nth);
/* The night he is home: the three of them and MegaMan (`first`: as it is
 * the first such night of all), then she alone, then he. */
const char *mom_dinner_words(const MomKnows *m, bool first);
const char *mom_late_words(int nth);
const char *mom_husband_words(int nth);
/* ... and he on the one morning he has made breakfast */
const char *mom_breakfast_words(int nth);

/* Unasked: his keynote watched, up the stairs and then face to face; the
 * table laid; Lan running about; at her fridge, at her pan. */
extern const char mom_calls[], mom_keynote[], mom_dinner_calls[], mom_running[], mom_fridge[], mom_pan[];
/* Lan and MegaMan at the TV that recorded it. */
extern const char mom_recording[];

#endif
