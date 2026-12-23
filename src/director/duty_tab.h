/* The rescue pack's scene, shared by its parts: duty_tab.c the way through
 * a call, duty_tab_pack.c the pad over the box, duty_tab_draw.c Tab's
 * counter, duty_tab_fly.c Lan's program and where the box goes with it,
 * duty_tab_paint.c what is painted once, duty_tab_art.c the things,
 * duty_tab_words.c what everybody says, duty_tab_prize.c what comes back. */
#ifndef CW_DUTY_TAB_H
#define CW_DUTY_TAB_H

#include "duty_tab_rules.h"

#include <SDL.h>

#include "duty.h"
#include "reward_pick.h"

/* Up to three calls. Each sends one box, and each box sent is a chip more
 * to choose from. */
enum { CALLS = 3 };
/* The edge of the counter's far side, where the two behind it stand */
enum { EDGE_Y = 50, FEET_Y = 57, MEGA_X = 64, NAVI_X = 160, CASE_RIM = 6 };

/* The phone rings (from the second call on it is answered with A), they say
 * what's wrong and the things come over the counter, the pad packs, it all
 * fits, Lan jacks Beat in, he carries the box off, somebody opens it, he
 * comes back, everybody is glad. */
enum { PART_RING, PART_CALL, PART_PACK, PART_READY, PART_JACK, PART_LIFT, PART_THERE, PART_BACK, PART_GLAD };
enum { CASE_COMES = 12, CASE_LANDS = 34, TOSS = 44, TOSS_NEXT = 9, TOSSED = 20 };
enum { READY_WAVE = 26 };
enum { JACK_TYPES = 12, JACK_SHOUTS = 46, JACK_CLEAR = 74, JACK_FALLS = 80, JACK_IN = 96, JACK_BIRD = 102, JACK_LID = 126, JACK_SHUT = 138, JACK_GRIP = 156 };
enum { LIFT_PULLS = 40, LIFT_FOLLOW = 56, LIFT_GONE = 92 };
enum { THERE_DOWN = 58, THERE_OPEN = 80, THERE_SHOW = 88, SHOW_NEXT = 11, SHOWN = 40, THERE_SAYS = 98, STOW = 34 };
enum { BACK_HOME = 34, BACK_DROP = 66, BACK_GONE = 84, BACK_OVER = 104 };
enum { GLAD_SHORT = 150 };

enum { TO_COME, ON_COUNTER, IN_HAND, IN_BOX };
typedef struct {
	uint8_t lies, wait;             /* `wait` frames until it's thrown */
	int16_t x, y, from_x, from_y;   /* its carton's corner now, and where its way there began */
	uint8_t fly, len, high;         /* frames of that way left, all of them, and how high it hops */
	int16_t angle;                  /* still to turn, in degrees */
	uint8_t shake;
} TabItem;

/* Who is talking */
enum { SAYS_LOST, SAYS_NAVI, SAYS_LAN };

/* duty_tab_prize.c: the chips the boxes bring, a price for one of them and
 * what is kept of the job between runs (DutyMemory's own bytes) */
enum { TAB_WHO, TAB_SENT };
typedef struct { int n, chip[CALLS], code[CALLS], sent, price, purse; } TabPrize;

typedef struct {
	int call, navi[CALLS], sent;    /* tonight's calls, and the boxes that got there */
	TabBox box;
	TabPut way[WAYS_MOST + 1][THINGS_MOST];
	int ways;                       /* all the ways to pack it, for Tab's Navi's ideas */
	TabPut put[THINGS_MOST];        /* how each thing lies, in the box or over it */
	TabItem item[THINGS_MOST];
	int at, held;                   /* the thing the pad is on, and the one in hand (-1) */
	int mid_x, mid_y;               /* that one's middle in half squares: it turns about it */
	int still, down;                /* frames since a key, and that a way has been held */
	int idea;                       /* frames until Tab's Navi has one */
	bool offered, leaving;          /* he has said so; B was pressed once */
	TabClash clash[CLASHES];
	int clashes;
	int part, age, tick;
	struct { const char *line; int age, who, hold, hello; } voice;   /* nobody else talks for `hold` frames */
	TabPrize prize;
	int end;
} TabScene;
extern TabScene tab;

/* duty_tab.c */
void tab_say(int who, const char *line, int hold);
void tab_part(int part);
int tab_shown(void);                       /* the frame of PART_THERE the box is shut again */
int tab_run_len(void);                     /* ... and how long they run from STOW frames later */
int tab_level(void);                       /* how full it is, of 256: the song grows with it */

/* duty_tab_pack.c */
unsigned tab_in(void);                     /* a bit for each thing in the box */
bool tab_kept(int i);                      /* the present: it stays where it is */
void tab_throw(int i);                     /* over the counter with it */
void tab_things(void);                     /* a frame of everything that's on its way */
void tab_pack(uint32_t keys, uint32_t press);
void tab_idea_wait(bool first);

/* duty_tab_draw.c: the counter `x`, `y` on the screen */
void tab_draw(int x, int y);
void tab_draw_end(void);
/* The box, its first square's corner at x, y, and `lid` of 16 of its lid */
void tab_case(int x, int y, int lid);
/* ... shut, any size */
void tab_case_shut(int x, int y, int w, int h);
void tab_puff(int x, int y, int t, SDL_Color c);   /* of 20 frames */

/* duty_tab_fly.c */
int tab_follow(void);                      /* how far the picture has gone up after Beat, of 160 */
void tab_fly_draw(int x, int y);           /* him at the counter */
void tab_there_draw(int x, int y);         /* where the box goes */
void tab_lan_draw(int x, int y);
/* Where that is: a place of the game's own, the way out of the picture
 * from the seat, and a second seat, for a brother */
typedef struct { uint8_t group, map; int16_t x, y; uint8_t biome, n; SDL_Point way[6], twin; } TabPlace;
const TabPlace *tab_place(void);

/* duty_tab_paint.c: what stands still, painted once */
bool tab_paint_counter(int x, int y);
/* Thing `i` of the box in its carton, `angle` degrees off its turn */
enum { CARTON, CARTON_SHADE };
void tab_paint_carton(int i, int turn, SDL_Point at, int angle, int how);
void tab_paint_thing(int i, int x, int y);   /* without it, by its middle */
bool tab_paint_place(int x, int y);
void tab_paint_ahead(void);                  /* what the next part needs, while nothing moves */
void tab_paint_end(void);

/* duty_tab_art.c: a pixel of a thing, and of its carton turned right
 * `turn` times. 0 nothing */
uint32_t tab_picture(int thing, int x, int y);
uint32_t tab_carton(int thing, int turn, int x, int y);

/* duty_tab_prize.c */
TabPrize tab_prize(int sent);
TabPrize tab_prize_kept(void);             /* the last job's, after a CONTINUE too */
void tab_remember(void);
extern const DutyPlan tab_plan;
extern const DutyStage tab_stage;
void tab_begin(int row);
int tab_how(void);

/* duty_tab_words.c */
const char *tab_name(int thing);
const char *tab_rule(int sticker);
const char *tab_hello(int navi, int n, int voice);
const char *tab_wants(int navi, int thing);
const char *tab_one_more(void);
const char *tab_minds(const TabBox *b, const TabClash *c);
const char *tab_upright(int thing);
const char *tab_too_long(void);
const char *tab_pilot(void);
const char *tab_stays(void);
enum { IDEA_THINKS, IDEA_OFFERS, IDEA_PUTS };
const char *tab_idea(int what, int n);
const char *tab_leaving(void);
const char *tab_ready(int navi);
const char *tab_jack_in(void);
const char *tab_opens(int navi);
const char *tab_rings(int call);
const char *tab_ask(bool again);
extern const char *const tab_rows[];
const char *tab_tell(bool back, const TabPrize *z);
DutyGift tab_give(const TabPrize *z);
const char *tab_small(void);
const char *tab_bye(void);
const char *tab_news(void);
const char *tab_town(void);

#endif
