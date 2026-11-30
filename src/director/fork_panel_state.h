/* The ROUTE panel's state, shared by its course (fork_panel.c) and its
 * picture (fork_panel_draw.c). */
#ifndef CW_FORK_PANEL_STATE_H
#define CW_FORK_PANEL_STATE_H

#include <stdbool.h>
#include <stdint.h>

#include "fork_panel.h"

/* Keys rest FORK_LOCK frames as it opens; an A takes a way only once the
 * panel has been up FORK_SEEN frames and A let go FORK_REST, as the reward
 * pick's (reward_pick_state.h: an A pressed through the lines before it
 * took the first row unseen). The cursor shows which: still and faded
 * while A would take nothing. A way is the run's course, so a held A never
 * takes one. */
#define FORK_LOCK 20
#define FORK_REST 15
#define FORK_SEEN 50
/* A way taken (docs/game/ways-on.md, The way taken): the frames its row
 * blinks and a light runs its trace before the screen closes, a risked
 * way's and a way back's a few more; a second A cuts them short. Then the
 * frames the screen's halves take to part over the game, BN6's warp
 * already playing under them. */
#define FORK_GO 34
#define FORK_GO_LONG 44
#define FORK_GO_SKIP 6
#define FORK_CLOSE 14
/* MegaMan's read, a box at a time, each this long */
#define FORK_BOX 170

typedef struct {
	bool up;
	ForkOffer o;
	int page;        /* FORK_PAGE_* */
	int cursor;      /* the way under it, its place in the offer */
	int t;           /* frames since it opened */
	int moved;       /* ... at the cursor's last move: his read starts over */
	uint32_t was;    /* the keys of the frame before */
	int rest;        /* frames since A was last held */
	int go;          /* frames since A took the cursor's way, 0 before; the game still held */
	int closing;     /* frames its halves still take to part, the game running under them */
	bool done;       /* closed, its answer not yet asked for */
	int took;        /* ... the row, -1 for B */
} ForkState;

extern ForkState FK;

/* The frames the way taken shows before the screen closes (FORK_GO, FORK_GO_LONG) */
int fork_panel_go_frames(void);
/* The page's ways, their places in the offer into `at` (FORK_MOST): how many */
int fork_panel_rows(int page, int *at);

#endif
