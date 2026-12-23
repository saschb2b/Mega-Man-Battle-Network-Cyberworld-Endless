/* Mayl and Roll's job on a dive (docs/game/friend-duties/stay-on-the-line.md).
 * Somebody lost is on the night phone and can only hum. The voice is a song
 * of the player's own cartridge, and Roll's heart follows it up and down.
 * duty_roll.c is the way round it, duty_roll_call.c the call's rules,
 * duty_roll_tune.c the twelve songs, duty_roll_draw.c the picture and
 * duty_roll_words.c everything anybody says. */
#ifndef CW_DUTY_ROLL_H
#define CW_DUTY_ROLL_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "duty.h"
#include "mp2k_tune.h"

/* ---- the voice ---- */

/* It is kept a grain of two ticks at a time, from the tick the call opens
 * on. Heights are 16ths of a pixel down from the picture's top. */
enum { ROLL_GRAIN = 2, ROLL_GRAINS = 1600, ROLL_VERSES = 5, ROLL_PARTS = 7, ROLL_MARKS = 6, ROLL_TEMPOS = 8 };
enum { ROLL_TOP = 30, ROLL_LOW = 98, ROLL_HER = 90 };   /* the heights it is sung between, and Roll's own */
enum { ROLL_NEVER = 9 };                 /* a part that sits this one out */
enum { ROLL_CARTRIDGE = 0 };             /* every song is BN6's (duty.h, DutyStage), so nobody misses a caller */

/* What makes a caller that caller */
typedef enum { ROLL_ROUND, ROLL_WHISPER, ROLL_HURRY, ROLL_CRAYON, ROLL_STOPS, ROLL_SINKS,
	ROLL_FLASH, ROLL_ONE_MORE, ROLL_BROTHERS, ROLL_DIVA, ROLL_GROWL, ROLL_GUIDE } RollQuirk;

typedef struct {
	int song;                               /* BN6's */
	int begin, end;                         /* the ticks it comes in on and comes to rest on */
	int verses, from[ROLL_VERSES], to[ROLL_VERSES];   /* what of it is sung */
	int pace[ROLL_VERSES];                  /* ... and how fast, in 256ths of its own tempo */
	int marks, mark[ROLL_MARKS];            /* ticks where a caller stops, takes a picture or passes on */
	uint8_t join[ROLL_PARTS];               /* the verse each track joins in on, 0 as the line opens */
	TuneTempo tempo[ROLL_TEMPOS];
	int tempos;
	int count;                              /* grains */
	int16_t high[ROLL_GRAINS];
	uint8_t loud[ROLL_GRAINS];              /* 0 no voice, 255 where a note begins */
	int16_t twin[ROLL_GRAINS];              /* a brother's line beside it */
	uint8_t hush[ROLL_GRAINS], second[ROLL_GRAINS];   /* ... how loud, and where he is the one who sings */
} RollTune;

/* Caller `who`'s song read from the ROM */
void roll_tune_read(int who, RollTune *t);
/* The tempo each frame adds at place `at` (mp2k_tune.h) */
int roll_tune_step(const RollTune *t, int at);
/* The grain sung at place `at`, -1 before the first and after the last */
int roll_tune_grain(const RollTune *t, int at);
/* The song's track that sings there */
int roll_tune_lead(const RollTune *t, int g);

/* ---- the call ---- */

/* It opens, they sing a verse and take a breath in turn, and the line goes
 * dead or the whole song brings them home */
typedef enum { ROLL_OPENS, ROLL_SINGS, ROLL_BREATHES, ROLL_HOME, ROLL_RESTS, ROLL_DEAD } RollPart;
enum { ROLL_WHOLE = 256, ROLL_NERVE = 540, ROLL_EDGE = 136, ROLL_WAIT = 54 };
enum { ROLL_ARRIVES = 46 };   /* frames the heart takes over to them once the last verse is sung */

typedef struct {
	int who;
	RollTune tune;
	int at, pace;           /* the song's place (mp2k_tune.h), and how fast it goes in 256ths */
	RollPart part;
	int verse;              /* the one they sing, or sing next */
	int tick, age;          /* frames of the scene, and of this part */
	int heart, run, hold;   /* its height in 16ths of a pixel, how fast it goes, how long it has leant on a still voice */
	int on, off;            /* frames with the voice, and without it */
	int warm;               /* 0 to ROLL_WHOLE: how close the two of them are */
	int nerve;              /* 0 to ROLL_NERVE: how long they still stay on alone */
	int heard, sung;        /* grains of the voice gone by, and how many of them together */
	int before[2];          /* ... of both, as this verse began */
	bool close;             /* the last verse was as good as whole */
	int light;              /* 0 to ROLL_WHOLE: the pool of light round the caller */
	int helping;            /* the place up to which Roll hums it for them, 0 not */
	bool helped;
	int marked, waits;      /* marks behind them, and frames he has stopped at one */
	const char *words;      /* the boxes somebody is saying, NULL none */
	int said, span;         /* frames into them, and how many they have */
	int end;                /* DUTY_NEVER until it is over */
	uint8_t kept[ROLL_GRAINS];   /* which of it was sung together */
} RollCall;

/* Whose call it is: the caller, how many there were before, whether they
 * hung up last time, and what MegaMan did for the first one of all */
typedef struct { int who, calls; bool again, sang; } RollRing;

const RollCall *roll_call_view(void);
void roll_call_start(const RollRing *ring);
void roll_call_play(uint32_t keys, uint32_t press);
void roll_call_describe(FILE *f);
/* The whole call, wherever it stands: what of it they sang together, in percent */
int roll_call_percent(void);
enum { ROLL_FLAWLESS = 97 };   /* ... and from here on they missed no note */

/* ---- what they say (duty_roll_words.c) ---- */

/* On 1 Roll comes along instead of the Dive Gift. Further down she comes,
 * or patches MegaMan up on the spot, whichever he asked for. */
typedef enum { ROLL_COMES, ROLL_COMES_LATE, ROLL_PATCHES } RollPrize;

/* In a call: boxes with `|` between them, each with its speaker's mark */
const char *roll_words_hello(int calls, bool again);
const char *roll_words_breath(int who, int n);
const char *roll_words_home(int who);
const char *roll_words_help(bool sang);
const char *roll_words_stop(void);
const char *roll_words_dead(void);
/* Beside the phone, `asked` when he has said no before, `again` somebody
 * who hung up last time, `known` a song they have heard whole */
const char *roll_words_ask(bool asked, int calls, bool again, bool known, RollPrize prize);
const char *const *roll_words_rows(RollPrize prize);
const char *roll_words_tell(int who, int how, int light, bool back);
DutyGift roll_words_gift(RollPrize prize);
const char *roll_words_patch(bool after);
const char *roll_words_small(int how, bool after);
const char *roll_words_news(int how, int times);
const char *roll_words_town(int how, int times);

/* ---- the picture ---- */

void roll_draw(int x, int y);
void roll_scene_end(void);

#endif
