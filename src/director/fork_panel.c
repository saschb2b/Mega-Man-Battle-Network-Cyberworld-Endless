/* fork_panel.h. The panel's course: opened with its ways, its keys, the
 * row taken handed to who opened it. */
#include "fork_panel.h"

#include <stdio.h>
#include <string.h>

#include "director.h"
#include "emu.h"
#include "fork_panel_state.h"

ForkState FK;

void fork_panel_open(const ForkOffer *o) {
	if (!o || !o->n) return;
	memset(&FK, 0, sizeof FK);
	FK.up = true;
	FK.o = *o;
	if (FK.o.n > FORK_MOST) FK.o.n = FORK_MOST;
	/* (the cursor never starts on a risked way: extra risk is a choice,
	 * docs/game/progression/structure.md, Principles) */
	for (int k = FK.o.n - 1; k >= 0; --k) if (FK.o.w[k].kind == WAY_LINE) FK.cursor = k;
}

bool fork_panel_up(void) { return FK.up; }

bool fork_panel_ready(void) { return FK.t + 1 >= FORK_SEEN && FK.rest >= FORK_REST && FK.o.w[FK.cursor].kind != WAY_SEALED; }

bool fork_panel_taken(int *row) {
	if (!FK.done) return false;
	FK.done = false;
	*row = FK.took;
	return true;
}

static void close_with(int row) {
	FK.up = false;
	FK.done = true;
	FK.took = row;
}

bool director_fork_shown(void) { return FK.up; }

int director_fork_row(void) { return FK.cursor; }

void director_fork_keys(uint32_t keys) {
	if (!FK.up) return;
	/* (as the cursor showed it the frame before) */
	bool ready = fork_panel_ready();
	++FK.t;
	uint32_t now = keys & ~FK.was;
	FK.was = keys;
	FK.rest = keys & KEY_A ? 0 : FK.rest + 1;
	if (FK.t < FORK_LOCK) return;
	int was = FK.cursor;
	if (now & KEY_UP) FK.cursor = (FK.cursor + FK.o.n - 1) % FK.o.n;
	else if (now & KEY_DOWN) FK.cursor = (FK.cursor + 1) % FK.o.n;
	else if ((now & KEY_A) && ready) close_with(FK.cursor);
	else if (now & KEY_B) close_with(-1);
	if (FK.cursor != was) FK.moved = FK.t;
}

void director_fork_shut(void) {
	FK.up = false;
	FK.done = false;
}

/* The panel in the state's words (director_describe's; tests/scenarios
 * reads them): its rows, each way's kind, the cursor's row and whether an
 * A would take it yet. Reads alone. */
void director_fork_describe(FILE *f) {
	static const char *const kinds[WAY_KINDS] = { "line", "detour", "glitch", "dark", "special", "sealed" };
	if (!FK.up) { fprintf(f, "ways none\n"); return; }
	fprintf(f, "ways up\nwaykinds");
	for (int k = 0; k < FK.o.n; ++k) fprintf(f, " %s", kinds[FK.o.w[k].kind % WAY_KINDS]);
	fprintf(f, "\nwayrows %d\nwayrow %d\nwayto %s\nwayready %s\n", FK.o.n, FK.cursor, FK.o.w[FK.cursor].name, fork_panel_ready() ? "yes" : "no");
}
