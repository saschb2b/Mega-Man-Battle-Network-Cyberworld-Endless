/* The reward pick's state, shared by its course (reward_pick.c) and its
 * picture (reward_pick_draw.c). */
#ifndef CW_REWARD_PICK_STATE_H
#define CW_REWARD_PICK_STATE_H

#include <stdbool.h>

#include "gfx.h"
#include "navicust.h"
#include "reward_pick.h"

/* Keys rest this long after it opens, its fade in among them, and A counts
 * only once it has rested PICK_REST frames on it: an A pressed through the
 * lines before it took the first of three, for good, when the pick was the
 * chat box's (session 55), and a mash through Mr.Prog's lines ran on into
 * the screen past its fade. An untouched offer must have
 * been up PICK_SEEN frames, long enough to be seen: a press a second
 * through Mr.Prog's lines landed 55 frames after it opened and took the
 * gift's first choice unseen (session 76). An A held from before it opened
 * counts only once released and pressed again. The cursor shows which:
 * held still and faded while A would take nothing, bobbing from the frame
 * it would (reward_pick_ready), as a first A in that second and a half,
 * pressed at what was seen, looked like a frozen screen (session 78). */
#define PICK_LOCK 30
#define PICK_REST 20
#define PICK_SEEN 90
/* a chip's codes (BN6's records hold four), a program's colour variants */
#define PICK_VARIANTS 4

enum { ROLL_OFF, ROLL_READY, ROLL_NO, ROLL_YES, ROLL_USED };

typedef struct {
	bool up, vault, locked;
	Anim cube;           /* the capsule's Security Cube on the PET */
	int kind;            /* PICK_* */
	PickOffer o;         /* what it offers */
	int cursor;          /* a choice's row, or o.n for the skip's */
	int roll;            /* ROLL_*, No or Yes while reviewing a reroll */
	int t;               /* frames since it opened */
	int moved;           /* ... at the cursor's last move: the information's scroll starts over */
	uint32_t was;        /* the keys of the frame before */
	int rest;            /* frames since A was last held on it */
	/* what MegaMan holds of each choice, counted as it opens, as BN6's
	 * shops count it in their ITEMS box: each code a chip comes in (the
	 * Folder's and the Pack's copies) or each colour a program comes in
	 * (those on his board); and his max HP for HPMemory's */
	uint8_t nvar[PICK_MOST];
	uint8_t var[PICK_MOST][PICK_VARIANTS];        /* a chip's codes (0-25, 26 '*'), a program's colours (1-6) */
	uint8_t var_held[PICK_MOST][PICK_VARIANTS];   /* ... how many he holds in each */
	int max_hp, hp_gain, hp_room;
	int purse;           /* the workshop's: the BugFrags MegaMan has */
	int work;            /* ... frames into the work paid for, 0 before it */
} PickState;

extern PickState RP;

/* The vault's three rows double as its touch targets. */
enum { VAULT_LIST_X = 92, VAULT_LIST_Y = 24, VAULT_ROW = 16, VAULT_RELEASE = 20, VAULT_OPEN = 44 };
void vault_access(SDL_Rect room);

static inline bool roll_asking(void) { return RP.roll == ROLL_NO || RP.roll == ROLL_YES; }

/* The workshop's work on the screen, frames: the blocks a program loses go
 * one by one, and it closes */
#define PICK_WORK 48

/* The rows: the choices, and the skip's where it has one */
int reward_pick_rows(void);
/* An A pressed next would take the row under the cursor: the screen up
 * PICK_SEEN frames or a Guardian Data row changed, A let go PICK_REST */
bool reward_pick_ready(void);
/* Program `program`'s variant (program * 4 + v) of colour `color` */
int reward_pick_variant(int program, int color);
/* The information box under the window, `s` on its page, what is past its
 * lines scrolled */
void reward_pick_page(int x, int y, int h, const char *label, const char *s);
/* What the keys do now, on the band's right: `take`, what A does to the row
 * under the cursor, NULL where it can do nothing */
void reward_pick_hint(int x, int y, const char *take);
/* A program's shape as the draft's card has it, its blocks PICK_CELL apart
 * from (x + 2, y + 2), and its colour's square */
#define PICK_CELL 8
#define PICK_SHAPE_W (7 * PICK_CELL + 4)
void reward_pick_shape(const NaviShape *s, int x, int y);
void reward_pick_color(int color, int x, int y, int size);
/* The workshop's picture (workshop_draw.c), from the picture's corner */
void workshop_draw(int x, int y);

#endif
