/* The rescue pack's rules, with nothing drawn and nothing of the game's
 * read: things in cartons of a few squares, the stickers that say what
 * each puts up with, a box they fill to the last square and a solver that
 * knows every way they go in. The scene and tests/test_duty_tab.c use the
 * same ones. docs/game/friend-duties/rescue-pack.md */
#ifndef CW_DUTY_TAB_RULES_H
#define CW_DUTY_TAB_RULES_H

#include <stdbool.h>
#include <stdint.h>

/* The lost Navis in patrol_lines.c's order */
enum { LOST_CIRCLES, LOST_WHISPERS, LOST_LATE, LOST_MAP, LOST_THERE_YET, LOST_SITTER,
	LOST_CAMERA, LOST_ONE_MORE, LOST_BROTHERS, LOST_SINGER, LOST_HEEL, LOST_GUIDE, LOST_COUNT };

enum { THING_RICE, THING_YARN, THING_COMIC, THING_COMPASS, THING_FISH,
	THING_TEA, THING_LAMP, THING_FLOWER, THING_CAKE, THING_ICE, THING_RADIO, THING_CAMERA, THING_SLIPPERS,
	THING_UMBRELLA, THING_CHAIR, THING_TEDDY,
	THING_BLANKET, THING_SOUP, THING_COOLER, THING_PRESENT, THING_ROPE, THING_LIGHTS,
	THING_SWEATER, THING_SIGN, THING_SOCK, THING_FLAG, THING_SCARF, THING_PAN, THINGS };

/* The stickers: hot and cold can't touch, this way up can't be turned,
 * nothing goes on top of glass. The last is only on a HeelNavi's teddy:
 * nobody may see it, so something has to lie on it. */
enum { STICK_HOT = 1, STICK_COLD = 2, STICK_UP = 4, STICK_GLASS = 8, STICK_SECRET = 16 };
int tab_stickers(int thing);

/* A square of the box is y * BOX_W + x, and a bit each in a mask. */
enum { BOX_W = 6, BOX_H = 4, SQUARES = BOX_W * BOX_H, THINGS_MOST = 8, FORM_MOST = 5 };

/* A carton's squares, from its top left corner, turned right `turn` times */
typedef struct {
	uint8_t w, h, n, x[FORM_MOST], y[FORM_MOST];
	bool again;         /* the same squares as with fewer turns */
	uint32_t mask;      /* with its corner in the box's */
} TabForm;
const TabForm *tab_form(int thing, int turn);

typedef struct { uint8_t thing, turn, at; } TabPut;   /* `at` its top left corner's square */

typedef struct {
	uint8_t navi, w, h;
	uint8_t socket;               /* the square Beat's program goes in */
	uint8_t n, thing[THINGS_MOST];
	bool packed;                  /* the first of them is in there already, and it stays: the late present */
	bool one_more;                /* the last of them is only asked for once the others are in */
	TabPut way[THINGS_MOST];      /* a way to pack it, in the things' order */
	uint8_t ways;                 /* how many there are, counted to one more than there should be */
	/* Where each lies on the counter, its carton's corner in pixels */
	int16_t x[THINGS_MOST], y[THINGS_MOST];
} TabBox;

/* The box on the 240 x 160 picture and the counter to its left and right */
enum { SQUARE = 16, BOX_FOOT = 132, BOX_RIM = 5, COUNTER_TOP = 55, COUNTER_FOOT = 158 };
int tab_box_x(const TabBox *b);
int tab_box_y(const TabBox *b);

/* The squares of a carton at `at`, 0 where it sticks out of the box */
uint32_t tab_mask(const TabBox *b, const TabPut *p);
/* The squares things can go in: all but the socket */
uint32_t tab_room(const TabBox *b);

/* What's wrong with a box: two of its things that can't lie like that. `a`
 * is the one that minds. */
enum { CLASH_HEAT, CLASH_TOP, CLASH_SEEN };
typedef struct { uint8_t what, a, b, square; bool below; } TabClash;   /* at the edge right of the square, or under it */
enum { CLASHES = 12 };
/* `in`: a bit for each of `put` that is in the box. Until it's `full`
 * something may still be put over what nobody may see. */
int tab_clashes(const TabBox *b, const TabPut *put, unsigned in, bool full, TabClash out[CLASHES]);

/* Every way to fill the box, `most` at most, into `out` (or NULL) in the
 * things' order; `free` without a look at the stickers. How many */
int tab_ways(const TabBox *b, bool free, TabPut (*out)[THINGS_MOST], int most);

/* The box for one of them. `size` from 0 (four things) to 3 (seven): the
 * bigger, the fewer ways */
enum { BOX_SIZES = 4, WAYS_MOST = 24 };
TabBox tab_deal(uint32_t seed, int navi, int size);

#endif
