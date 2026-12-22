/* The rescue pack's scene, shared by its parts: duty_tab.c the pad and the
 * way through it, duty_tab_walk.c the way up frame by frame, duty_tab_draw.c
 * Tab's shop and the pack, duty_tab_cut.c the way home above it,
 * duty_tab_art.c the things, duty_tab_words.c what everybody says. */
#ifndef CW_DUTY_TAB_H
#define CW_DUTY_TAB_H

#include "duty_tab_rules.h"

#include <SDL.h>

#include "duty.h"
#include "reward_pick.h"

/* The way home over the voice on the phone over the shop, on 240 x 160 */
enum { CUT_H = 74, VOICE_Y = 74, SHOP_Y = 94, SQUARE = 13, GRID_X = 170, GRID_Y = 104, HATCH_Y = 148 };
/* ... its four places, the ledge they start from and the pad that warps home */
enum { PLACE_X = 40, PLACE_W = 41, SEAT_X = 21, EXIT_X = PLACE_X + PLACES * PLACE_W + 18 };

enum { PART_PACK, PART_SEND, PART_WALK, PART_TOP };
/* The frames of the way down, of the warp home and of the finds' way back */
enum { LIDDED = 14, OPENED = 24, DROPPED = 44, CHUTE = 40, LANDED = 112, OPENS = 124, LIFTED = 156, STOWED = 188, OFF = 210 };
enum { TOP_WAVE = 62, TOP_GONE = 84, TOP_UP = 88, TOP_OPEN = 112, TOP_CLOSE = 250, STAY_CLOSE = 170 };
enum { AT_SHELF, AT_BAG, AT_HATCH };                     /* where the pad is */
enum { ON_SHELF, IN_HAND, IN_BAG, USED_UP };

typedef struct {
	uint8_t thing, lies;
	uint8_t at;                /* its top left square in the pack, or over it */
	int16_t x, y, home_x, home_y;   /* its picture's corner now and on the shelf, in quarter pixels */
} TabItem;

/* A stretch of the way up. They stand for `wait` frames, then go from one
 * x to the other. */
enum { LEG_GO, LEG_SHINE, LEG_FULL, LEG_SWAP, LEG_USE, LEG_SIT, LEG_FREE, LEG_BACK, LEG_SNACK, LEG_HOARSE, LEG_TOP, LEG_STAY };
typedef struct { uint8_t what, place, thing, put; int16_t from, to, wait, len; } TabLeg;
enum { LEGS = 64 };

/* duty_tab_prize.c: what their finds are, a price for one of them and what
 * is kept of the job between runs (DutyMemory's own bytes) */
enum { TAB_WHO, TAB_SITS, TAB_FINDS };
typedef struct { int n, chip[GLITTER], code[GLITTER], sits, price, purse; } TabPrize;

typedef struct {
	TabDeal deal;
	TabWalk walk;
	TabItem item[SHELF_MOST + 1];      /* the shelf's in its row, then the present */
	int items, order[SHELF_MOST + 1], packed;   /* what's in the pack, first in first */
	int part, age, tick;
	int zone, at, held, bump;          /* the item the pad is on, the one in hand (-1), a refusal's frames */
	int still, about;                  /* since the pad last did something, and what they talk about */
	struct { const char *line; int age, place, turn, beat; } voice;   /* `beat` counts what's said to one thing */
	TabLeg leg[LEGS];
	int legs, now, t;                  /* the leg they're on, frames into it */
	int finds, square[GLITTER];        /* in the pack by now, and where in it */
	TabPrize prize;                    /* what they turn out to be */
	bool asked_out;                    /* B on an empty pack once */
	int end;
} TabScene;
extern TabScene tab;

/* duty_tab.c */
TabBag tab_bag(void);                      /* what's in the pack, as the rules take it */
int tab_free(void);                        /* squares left in it */
bool tab_has(int thing);                   /* whether it went down with it */
void tab_say(const char *line, int place);
int tab_worst(void);                       /* the place that worries them next, PLACES none */

/* duty_tab_walk.c */
void tab_walk_plan(void);
bool tab_walk_tick(void);                  /* a frame of it. False: over */
int tab_ground(int x);
int tab_place_x(int place);
int tab_glitter_x(int slot);
int tab_step_x(const TabLeg *l, int t);

/* duty_tab_paint.c: what stands still, painted once for a deal. `lit`: the
 * tunnel as a lamp shows it, inside r of the picture alone. */
bool tab_paint(int x, int y);
void tab_paint_lit(int x, int y, SDL_Rect r);
void tab_paint_end(void);

/* duty_tab_cut.c, duty_tab_act.c, duty_tab_draw.c */
void tab_cut_draw(int x, int y);
void tab_act_draw(int x, int y);
int tab_lost_x(void);                      /* where the lost Navi is just now */
int tab_light(SDL_Point *at);              /* how far their light goes, 0 none, and where it is */
bool tab_note(void);                       /* there's a note under the lid, else cake */
bool tab_seen(int slot);                   /* a find that isn't lying there any more */
const TabLeg *tab_now(void);               /* the stretch they're on, NULL not on their way */
void tab_glint(int x, int y, int t);       /* what may be a chip, once it's home */
void tab_draw(int x, int y);
void tab_draw_end(void);

/* duty_tab_art.c: a thing at the pack's size from its top left corner, and
 * the small pictures by the middle of their foot */
enum { ART_OPEN = THINGS, ART_BEAR, ART_RADIO, ART_STOOL, ART_YARN, ART_COMIC, ART_CHUTE, ART_BACK, ART_CLOAK, ART_SLICE, ART_NOTE, ARTS };
enum { ART_PLAIN, ART_GHOST };
int tab_art_w(int art);
int tab_art_h(int art);
void tab_art(int art, int x, int y, int how);
void tab_art_foot(int art, int x, int y);
void tab_art_side(int art, int x, int y);   /* turned to the right, from its handle's end */

/* duty_tab_prize.c */
TabPrize tab_prize(int finds, int sits);
TabPrize tab_prize_kept(void);             /* the last job's, after a CONTINUE too */
void tab_remember(void);
extern const DutyPlan tab_plan;
extern const DutyStage tab_stage;
void tab_begin(int row);
int tab_how(void);

/* duty_tab_words.c. `n` turns between ways to say it. */
const char *tab_name(int thing);
const char *tab_hello(int navi, int n, int voice);
const char *tab_afraid(const TabDeal *d, int place, int n);
const char *tab_answer(const TabDeal *d, int thing, int place, bool alone);
const char *tab_shrug(const TabDeal *d, int thing, int n);
const char *tab_ready(const TabDeal *d, int room, int n);
const char *tab_not_the_box(void);
const char *tab_leaving(void);
const char *tab_opens(bool note);
const char *tab_cheers(const TabDeal *d, int what, int thing, int place);
const char *tab_home(const TabDeal *d);
const char *tab_stays(bool blanket);
const char *tab_ask(bool again);
extern const char *const tab_rows[];
const char *tab_tell(int how, bool back, const TabPrize *z);
DutyGift tab_give(const TabPrize *z);
const char *tab_small(int how);
const char *tab_bye(void);
const char *tab_news(void);
const char *tab_town(void);

#endif
