/* The ROUTE panel (docs/game/ways-on.md, issue #922): where the run forks,
 * its ways on are chosen on one panel over the darkened field, opened as
 * MegaMan stands on the pink pad (a layer's exit pad, Lan's HP's). BN6
 * asks for a destination in its chat box, names alone ("Where to?",
 * docs/game/ways-on.md); it has no screen that says what each way holds,
 * so this one is drawn in BN6's PET look (docs/engine/ui.md): a way a row
 * in the window, its kind in a pill, the act's layers to the guardian's
 * in STATUS's slot with the way under the cursor drawn on them, and
 * MegaMan's read of that way in the NAVIGATOR box. Its course here, its
 * picture in fork_panel_draw.c, its words in fork_panel_text.c; who opens
 * it and what a row's A does, director_fork.c (a layer) and
 * director_town.c (Lan's HP). */
#ifndef CW_FORK_PANEL_H
#define CW_FORK_PANEL_H

#include <stdbool.h>
#include <stdint.h>

/* a way's kind, its pill's word (fork_panel_text.c); WAY_LINE has none */
enum { WAY_LINE, WAY_DETOUR, WAY_GLITCH, WAY_DARK, WAY_SPECIAL, WAY_SEALED, WAY_KINDS };
#define FORK_MOST 3
#define FORK_LINES 2

typedef struct {
	uint8_t kind;               /* WAY_* */
	char name[28];              /* where it leads, as the PET names places */
	char line[FORK_LINES][36];  /* what it is worth knowing for, small capitals, "" for none */
	char read[420];             /* MegaMan's read of it, a talk's boxes ("@M ...|@M ...") */
	uint8_t steps;              /* the slot: its layers up to the guardian's, that one counted */
	int8_t mark;                /* ... the one of them marked (a dark layer's), from 0; -1 none */
	bool loop;                  /* ... a detour: one layer off the first way's line, back on it at its next */
} ForkWay;

typedef struct {
	uint8_t n;
	ForkWay w[FORK_MOST];
} ForkOffer;

/* The panel up with `o`'s ways, the cursor on the first */
void fork_panel_open(const ForkOffer *o);
bool fork_panel_up(void);
/* Once after it closed: the row A took into `*row`, -1 where B left it */
bool fork_panel_taken(int *row);

#endif
