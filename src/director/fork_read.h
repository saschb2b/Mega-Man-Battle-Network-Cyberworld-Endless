/* MegaMan's read on the ROUTE screen's NAVIGATOR box, laid out
 * (docs/game/ways-on.md, The NAVIGATOR box): a talk's boxes ("@M ...|@M
 * ..."), each wrapped at the box's page, shown three lines a page as BN6's
 * information box holds them (docs/engine/ui.md). A box longer than three
 * lines turns pages as BN6's chat box does, its lines shared between them
 * evenly. ROM-free: the font's widths come in as a function, so
 * tests/test_core.c lays out every read the screen can show. */
#ifndef CW_FORK_READ_H
#define CW_FORK_READ_H

/* the page's text width: look_navigator's page (the box less 45), 4 in
 * from either side, the box from the slot to the screen's rail
 * (fork_panel_draw.c holds it to that) */
#define FORK_READ_W 113
#define FORK_READ_LINES 3    /* a page's lines: the information box's three */
#define FORK_READ_LINE 64    /* a line's letters, at most */

typedef struct {
	char line[FORK_READ_LINES][FORK_READ_LINE];
	int n;                   /* its lines */
} ForkReadPage;

/* a line's width in pixels, as the font draws it */
typedef int (*ForkReadWidth)(const char *s);

/* How many pages `read` takes wrapped at `w` by `width`: page `k` of them
 * (counted round, any k) into `out` */
int fork_read_page(const char *read, int k, int w, ForkReadWidth width, ForkReadPage *out);

#endif
