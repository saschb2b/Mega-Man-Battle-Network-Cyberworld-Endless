/* The rescue pack's rules, with nothing drawn and nothing of the game's
 * read: a way home of four places, the things on Tab's shelf, a pack of a
 * few squares and how whoever walks with it gets on. The scene and the
 * solver (tab_solve, tests/test_duty_tab.c) run the same tab_walk.
 * docs/game/friend-duties/rescue-pack.md */
#ifndef CW_DUTY_TAB_RULES_H
#define CW_DUTY_TAB_RULES_H

#include <stdbool.h>
#include <stdint.h>

/* The lost Navis in patrol_lines.c's order. Each turns the packing round. */
enum { LOST_CIRCLES, LOST_WHISPERS, LOST_LATE, LOST_MAP, LOST_THERE_YET, LOST_SITTER,
	LOST_CAMERA, LOST_ONE_MORE, LOST_BROTHERS, LOST_SINGER, LOST_HEEL, LOST_GUIDE, LOST_COUNT };

/* On the kid's map there's a dragon. It isn't there. */
enum { PLACE_DARK, PLACE_WIND, PLACE_STAIRS, PLACE_GAP, PLACE_COLD, PLACE_KINDS, PLACE_DRAGON = PLACE_KINDS };

enum { THING_LAMP, THING_UMBRELLA, THING_CAKE, THING_BLANKET, THING_TEA, THING_ROPE, THING_BEAR, THING_RADIO,
	THING_YARN, THING_COMIC, THING_STOOL, THING_GIFT, THINGS };

enum { PACK_W = 4, PACK_H = 3, PLACES = 4, SHELF_STOCK = 6, SHELF_MOST = 7, PACKED_MOST = 9, GLITTER = 3, SITS = 3 };

/* A thing's squares, a bit each: square x, y is bit y * PACK_W + x, from
 * the top left one a thing is held by. It can't be turned. */
uint16_t tab_shape(int thing);
int tab_squares(uint16_t mask);
int tab_wide(int thing);
int tab_tall(int thing);

typedef struct { uint8_t thing, at; } TabPut;   /* `at` its top left square */
typedef struct { int n; TabPut put[PACKED_MOST]; } TabBag;

/* A layer's job */
typedef struct {
	uint8_t navi, place[PLACES];
	uint8_t shelf[SHELF_MOST], shelves;
	uint16_t room;       /* the pack's own squares */
	uint8_t glitter;     /* bit i: something glitters on the way to place i, PLACES at the top */
	TabPut fixed;        /* the late birthday present, THINGS nothing */
} TabDeal;

uint16_t tab_taken(const TabBag *b);
/* The thing's squares at `at`, 0 where they'd stick out of the grid */
uint16_t tab_mask(int thing, int at);
/* Whether it goes in there with what's packed already */
bool tab_fits(const TabDeal *d, const TabBag *b, int thing, int at);

/* The way up, a step at a time */
enum { STEP_SHINE, STEP_NO_ROOM, STEP_SWAP, STEP_USE, STEP_SIT, STEP_FREE, STEP_AGAIN, STEP_SNACK, STEP_HOARSE, STEP_HOME, STEP_STAY };
typedef struct {
	uint8_t what;
	uint8_t place;       /* of PLACES, PLACES at the top */
	uint8_t thing;       /* what helped, what was eaten, what would have helped or had to go */
	uint8_t put;         /* where it is in the bag */
} TabStep;
enum { WALK_MOST = 32 };
typedef struct {
	TabStep step[WALK_MOST];
	int steps, sits, finds;
	bool home;
} TabWalk;
TabWalk tab_walk(const TabDeal *d, const TabBag *b);
/* How often they can sit down before they stay */
int tab_patience(const TabDeal *d);

/* Whether `thing` is any good to them at place `i`, were it all they had */
bool tab_helps(const TabDeal *d, int thing, int i);
/* The first place on their way they'd have to sit down at, PLACES none */
int tab_worry(const TabDeal *d, const TabBag *b);

/* Every set of the shelf's things that fits, walked. A good one gets them
 * home without sitting down and with two finds or more, and nothing in it
 * could stay behind. */
typedef struct {
	int packs, good, best;    /* how many fit, how many are good, the most finds without a sit */
	unsigned good_set[16];    /* the good ones as bits of the shelf's row */
	int obvious_sits, obvious_finds;   /* one thing for each place, what first comes to mind */
	bool all;                 /* the whole shelf goes in */
} TabSolved;
TabSolved tab_solve(const TabDeal *d);
/* A set of the shelf's as a bag, false where it can't be got in */
bool tab_pack_set(const TabDeal *d, unsigned set, TabBag *b);
bool tab_fair(const TabSolved *s);
/* The layer's deal: the first fair one its seed comes to */
TabDeal tab_deal(uint32_t seed, int navi);

#endif
