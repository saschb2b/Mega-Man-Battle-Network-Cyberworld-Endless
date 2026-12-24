/* fork_panel.h. The panel's course: opened with its ways, its keys, the
 * way taken handed to who opened it. */
#include "fork_panel.h"

#include <stdio.h>
#include <string.h>

#include "audio.h"
#include "director.h"
#include "emu.h"
#include "fork_panel_state.h"

ForkState FK;

int fork_panel_rows(int page, int *at) {
	int n = 0;
	for (int k = 0; k < FK.o.n && n < FORK_MOST; ++k)
		if (FK.o.w[k].page == page) at[n++] = k;
	return n;
}

/* The cursor on `page`'s first way; never on a risked one where a plain
 * one stands (extra risk is a choice, docs/game/progression/structure.md,
 * Principles) */
static void page_to(int page) {
	int at[FORK_MOST], n = fork_panel_rows(page, at);
	if (!n) return;
	FK.page = page;
	FK.cursor = at[0];
	for (int i = n - 1; i >= 0; --i) if (FK.o.w[at[i]].kind == WAY_LINE) FK.cursor = at[i];
	FK.moved = FK.t;
}

void fork_panel_open(const ForkOffer *o) {
	if (!o || !o->n) return;
	memset(&FK, 0, sizeof FK);
	FK.up = true;
	FK.o = *o;
	if (FK.o.n > FORK_WAYS) FK.o.n = FORK_WAYS;
	page_to(FORK_PAGE_ON);
}

bool fork_panel_up(void) { return FK.up; }

static bool fork_panel_ready(void) { return !FK.go && FK.t + 1 >= FORK_SEEN && FK.rest >= FORK_REST && !WAY_SHUT(FK.o.w[FK.cursor].kind); }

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
	FK.closing = FORK_CLOSE;
}

void director_fork_tick(void) {
	if (FK.closing > 0) --FK.closing;
}

int fork_panel_go_frames(void) { return FK.o.w[FK.cursor].kind == WAY_LINE || FK.o.w[FK.cursor].kind == WAY_SPECIAL ? FORK_GO : FORK_GO_LONG; }

/* The way taken, shown before the screen closes: its frames counted, a
 * second A (not the one that took it) cutting them short */
static void going(uint32_t now) {
	++FK.go;
	if ((now & KEY_A) && FK.go > FORK_GO_SKIP) FK.go = fork_panel_go_frames();
	if (FK.go >= fork_panel_go_frames()) close_with(FK.cursor);
}

/* A cursor's move, a page's turn, a way taken or left: BN6's sounds for them, as Options plays them */
static void keys_sound(uint32_t now, int was, int page) {
	if (FK.go) audio_sfx(SFX_CONFIRM);
	else if (!FK.up) audio_sfx(SFX_CANCEL);
	else if (FK.page != page) audio_sfx(SFX_DESC_OPEN);
	else if (FK.cursor != was) audio_sfx(SFX_CURSOR);
	/* (a way no A takes: BN6's refusal, once the screen would take one) */
	else if ((now & KEY_A) && WAY_SHUT(FK.o.w[FK.cursor].kind) && FK.t + 1 >= FORK_SEEN) audio_sfx(SFX_ERROR);
}

bool director_fork_shown(void) { return FK.up; }
bool director_fork_visible(void) { return FK.up || FK.closing > 0; }

int director_fork_page(void) { return FK.page; }

int director_fork_row(void) {
	int at[FORK_MOST], n = fork_panel_rows(FK.page, at);
	for (int i = 0; i < n; ++i) if (at[i] == FK.cursor) return i;
	return 0;
}

void director_fork_keys(uint32_t keys) {
	if (!FK.up) return;
	/* (as the cursor showed it the frame before) */
	bool ready = fork_panel_ready();
	++FK.t;
	uint32_t now = keys & ~FK.was;
	FK.was = keys;
	FK.rest = keys & KEY_A ? 0 : FK.rest + 1;
	if (FK.go) { going(now); return; }
	if (FK.t < FORK_LOCK) return;
	int at[FORK_MOST], n = fork_panel_rows(FK.page, at), row = director_fork_row(), was = FK.cursor, page = FK.page;
	if (now & KEY_UP) FK.cursor = at[(row + n - 1) % n];
	else if (now & KEY_DOWN) FK.cursor = at[(row + 1) % n];
	else if (now & (KEY_L | KEY_R | KEY_LEFT | KEY_RIGHT)) page_to(FK.page == FORK_PAGE_ON ? FORK_PAGE_BACK : FORK_PAGE_ON);
	else if ((now & KEY_A) && ready) FK.go = 1;
	else if (now & KEY_B) close_with(-1);
	if (FK.cursor != was) FK.moved = FK.t;
	keys_sound(now, was, page);
}

void director_fork_shut(void) {
	FK.up = false;
	FK.done = false;
	FK.closing = 0;
}

/* The panel in the state's words (director_describe's; tests/scenarios
 * reads them): its page, the page's rows and each one's kind, the
 * cursor's row and whether an A would take it yet. Reads alone. */
void director_fork_describe(FILE *f) {
	static const char *const kinds[WAY_KINDS] = { "line", "undernet", "glitch", "dark", "special", "sealed", "back", "missed", "legend", "crosstalk", "train" };
	if (!FK.up) { fprintf(f, "ways none\n"); return; }
	int at[FORK_MOST], n = fork_panel_rows(FK.page, at), back[FORK_MOST];
	fprintf(f, "ways up\nwaypage %s\nwaypages %d\nwaykinds", FK.page == FORK_PAGE_BACK ? "back" : "on", 1 + (fork_panel_rows(FORK_PAGE_BACK, back) > 0));
	for (int i = 0; i < n; ++i) fprintf(f, " %s", kinds[FK.o.w[at[i]].kind % WAY_KINDS]);
	const ForkWay *w = &FK.o.w[FK.cursor];
	fprintf(f, "\nwayrows %d\nwayrow %d\nwayto %s\nwayfact %s\nwayready %s\nwaygoing %s\n", n, director_fork_row(), w->name, w->fact[0] ? w->fact : "none",
		fork_panel_ready() ? "yes" : "no", FK.go ? "yes" : "no");
}
