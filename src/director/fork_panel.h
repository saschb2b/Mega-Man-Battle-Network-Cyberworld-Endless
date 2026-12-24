/* The ROUTE panel (docs/game/ways-on.md, issue #922): where the run forks,
 * its ways are chosen on one screen, opened as MegaMan stands on the pink
 * pad (a layer's exit pad, Lan's HP's). BN6 asks for a destination in its
 * chat box, names alone ("Where to?", docs/game/ways-on.md); it has no
 * screen that says what each way holds, so this one is drawn in BN6's PET
 * look (docs/engine/ui.md): a way a row in the window, its kind a shape
 * before its name, its price beside it and what it holds under it, in a
 * list's letters; in Lan's HP the ways back a page of their own, L and R
 * between them; the act's layers to the guardian's in STATUS's slot with
 * the way under the cursor drawn on them, and MegaMan's read of that way
 * in the NAVIGATOR box. Its course here, its picture in
 * fork_panel_draw.c, its words in fork_panel_text.c; who opens it and
 * what a row's A does, director_fork.c (a layer) and home_fork.c (Lan's
 * HP). */
#ifndef CW_FORK_PANEL_H
#define CW_FORK_PANEL_H

#include <stdbool.h>
#include <stdint.h>

/* a way's kind: its shape on the slot and before its name (fork_panel_draw.c) */
enum { WAY_LINE, WAY_UNDERNET, WAY_GLITCH, WAY_DARK, WAY_SPECIAL, WAY_SEALED, WAY_BACK, WAY_MISSED, WAY_LEGEND, WAY_CROSSTALK, WAY_TRAIN, WAY_KINDS };
/* ... a way no A takes, shown for what would open it: the dark way sealed,
 * a dark layer's route left unfound (docs/game/ways-on.md, The teases) */
#define WAY_SHUT(kind) ((kind) == WAY_SEALED || (kind) == WAY_MISSED)
/* a guardian's signal where MegaMan cannot name him, as his read tells
 * them apart (home_words.c): a Navi's, the Cybeast's, one down a dark way */
enum { SIGNAL_NAVI, SIGNAL_BEAST, SIGNAL_DARK };
#define FORK_MOST 3    /* rows a page */
#define FORK_WAYS 6    /* ways in all, on its two pages */
/* its pages: the ways on, and in Lan's HP the ways back, a page of their own */
enum { FORK_PAGE_ON, FORK_PAGE_BACK, FORK_PAGES };

/* how a row's words are set: plain, a price (the cursor's gold), news (E-Mail's NEW) */
enum { INK_PLAIN, INK_COST, INK_NEW };

typedef struct {
	uint8_t kind;               /* WAY_* */
	char name[28];              /* where it leads, as the PET names places */
	const char *short_name;    /* the PET's short area name when a long guardian shares the line */
	char side[20];              /* beside its name, at the row's right end: its price, or its guardian; "" none */
	char fact[40];              /* under its name: what it holds or pays; "" none */
	uint8_t side_ink, fact_ink; /* INK_* */
	bool side_guardian;         /* its side note is of its guardian: the slot's diamond before it, filled where `known` */
	char read[420];             /* MegaMan's read of it, a talk's boxes ("@M ...|@M ...") */
	bool known;                 /* the slot: its guardian is one MegaMan has met */
	uint16_t boss_chip;         /* ... his Navi chip, its icon his picture there; 0 none */
	uint8_t signal;             /* ... SIGNAL_*, the wave drawn there for one not met (the Cybeast's always) */
	uint8_t steps;              /* the slot: its layers up to the guardian's, that one counted */
	bool alt;                   /* ... a layer in the place of the first way's first, back on its line at its next */
	uint8_t page;               /* FORK_PAGE_* */
} ForkWay;

typedef struct {
	uint8_t n;
	ForkWay w[FORK_WAYS];
	char note[FORK_PAGES][24];  /* over the slot, a page's, lines apart by '|': the act ahead, a trip back's price in words */
} ForkOffer;

/* The panel up with `o`'s ways, the cursor on the first */
void fork_panel_open(const ForkOffer *o);
bool fork_panel_up(void);
/* Once after it closed: the way A took into `*row`, its place in the offer, -1 where B left it */
bool fork_panel_taken(int *row);

/* The field's receiver borrows the route's lower-left diagram. */
void fork_panel_wave(int x, int y, int phase, int amp, int alpha);
void fork_panel_fit(char *s, int w);
void fork_panel_radio(int x, int y, const int chips[2], int age, int go);

#endif
