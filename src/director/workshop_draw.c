/* The NaviCust vendor's workbench on the reward pick's page (reward_pick.h,
 * PICK_WORKSHOP; its course workshop.c): the program under the cursor on
 * the Library's card, the blocks its compression takes drawn hollow, and
 * how many it has before and after; the programs and their prices in the
 * window, under the BugFrags MegaMan has; what the board has room for then
 * in the information box. Once paid the hollow blocks go one by one.
 * Drawing changes nothing. */
#include "reward_pick_state.h"

#include <stdio.h>

#include "data.h"
#include "gfx.h"
#include "library_draw.h"
#include "library_pages.h"
#include "navicust.h"
#include "pet_look.h"
#include "platform.h"
#include "reward_pick_text.h"
#include "text.h"

/* where it draws, from the picture's corner: the reward pick's card and
 * window (reward_pick_draw.c), the window with a row of headings */
#define CARD_X 7
#define CARD_Y 17
#define WIN_X VAULT_LIST_X
#define WIN_Y 17
#define WIN_W (CORE_W - WIN_X - 7)
#define WIN_TOP 7
#define ROW_H 13
#define ROWS 4            /* programs the window shows; more scroll */
#define WIN_H (2 * LOOK_FRAME + WIN_TOP + 4 + ROWS * ROW_H)   /* ... whatever it lists, its size keeps */
#define NAME_X 26
#define PRICE_R 7
#define CURSOR_WAITS 96   /* the cursor's alpha while A waits (reward_pick_state.h) */

/* (the cursor's row the last shown, once it is past them) */
static int first_row(void) { return RP.cursor < ROWS ? 0 : RP.cursor - ROWS + 1; }

/* ---- the card ---- */

/* The blocks `small` lacks of `full`, hollow in its colour, on the shape
 * drawn from (x, y); those the work has taken are gone, the next one white */
static void lost_blocks(const NaviShape *full, const NaviShape *small, int x, int y) {
	int lost = navicust_blocks(full) - navicust_blocks(small), gone = RP.work ? RP.work * (lost + 1) / PICK_WORK : 0;
	for (int i = 0, k = 0; i < 49; ++i) {
		if (!full->cell[i / 7][i % 7] || small->cell[i / 7][i % 7]) continue;
		int bx = x + 2 + i % 7 * PICK_CELL, by = y + 2 + i / 7 * PICK_CELL;
		if (k++ < gone) continue;
		reward_pick_color(full->color, bx, by, PICK_CELL - 1);
		fill_rect(bx + 1, by + 1, PICK_CELL - 3, PICK_CELL - 3, RP.work && k == gone + 1 ? LOOK_TEXT : LOOK_NAVY);
	}
}

/* How many blocks it has, before and after */
static void counts(int from, int to, int x, int y) {
	const char *label = reward_pick_blocks();
	char s[8];
	look_caps(x + 40 - look_caps_width(label) / 2, y, label, LOOK_CARD_INK, rgba(0, 0, 0, 0));
	SDL_Rect r = look_slot(x + 10, y + 8, 60, 17);
	snprintf(s, sizeof s, "%d", from);
	look_title(r.x + 14 - look_title_width(s) / 2, r.y + (r.h - 7) / 2, s, LOOK_TEXT);
	look_pointer(r.x + r.w / 2 - 2, r.y + r.h / 2 - 5, 4, false, LOOK_GREEN_HI);
	snprintf(s, sizeof s, "%d", to);
	look_title(r.x + r.w - 14 - look_title_width(s) / 2, r.y + (r.h - 7) / 2, s, LOOK_GOLD);
}

static void card(const PickChoice *c, int x, int y) {
	NaviShape full, small;
	int v = reward_pick_variant(c->id, c->code), sx = x + 7 + (66 - PICK_SHAPE_W) / 2, sy = y + 2 + (66 - PICK_SHAPE_W) / 2;
	library_card_blank(x, y, LIB_STD);
	if (!navicust_shape(v, &full) || !navicust_shape_as(v, true, &small)) return;
	reward_pick_shape(&small, sx, sy);
	lost_blocks(&full, &small, sx, sy);
	counts(navicust_blocks(&full), navicust_blocks(&small), x, y + 82);
}

/* ---- the list ---- */

static void row(SDL_Rect f, int r, int at) {
	const PickChoice *c = &RP.o.c[r];
	int y = f.y + 2 + at * ROW_H;
	bool dear = c->price > RP.purse;
	char name[ROM_NAME], price[8];
	program_name(c->id, name, sizeof name);
	reward_pick_color(c->code, f.x + 11, y + 3, 7);
	text_draw_cells(f.x + NAME_X, y + 1, name, dear ? LOOK_DIM : LOOK_TEXT, LOOK_SHADE);
	snprintf(price, sizeof price, "%d", c->price);
	look_title(f.x + f.w - PRICE_R - look_title_width(price), y + 4, price, dear ? LOOK_DIM : LOOK_GOLD);
	if (r != RP.cursor) return;
	if (reward_pick_ready()) look_cursor(f.x - 3, y + 2);
	else look_cursor_scaled(f.x - 3, y + 2, 1, CURSOR_WAITS);
}

/* The window, on its band the BugFrags MegaMan has, over the prices */
static void window(int x, int y) {
	int top = first_row(), left = RP.purse - (RP.work ? RP.o.c[RP.cursor].price : 0);
	bool more = RP.o.n > ROWS;
	SDL_Rect f = look_window(x, y, WIN_W, WIN_H, WIN_TOP, more);
	char purse[12];
	snprintf(purse, sizeof purse, "%d", left);
	int px = f.x + f.w - PRICE_R - look_title_width(purse);
	look_title(px, y + 3, purse, LOOK_PAGE);
	look_caps(px - 5 - look_caps_width(reward_pick_purse()), y + 4, reward_pick_purse(), LOOK_NAVY, rgba(0, 0, 0, 0));
	if (more) look_scroll((SDL_Rect){ x, y, WIN_W, WIN_H }, WIN_TOP, top, ROWS, RP.o.n);
	for (int k = 0; k < (more ? ROWS : RP.o.n); ++k) row(f, top + k, k);
}

/* What the board has room for then, else what the program does */
static void info(const PickChoice *c, int x, int y, int h) {
	char s[200], name[ROM_NAME];
	program_name(c->lets, name, sizeof name);
	if (RP.work) snprintf(s, sizeof s, "%s", reward_pick_working());
	else if (c->lets) reward_pick_room_for(s, sizeof s, c->lets == c->id ? NULL : name);
	else reward_pick_info_text(PICK_PROGRAM, c->id, s, sizeof s);
	reward_pick_page(x, y, h, reward_pick_label(), s);
}

void workshop_draw(int x, int y) {
	const PickChoice *c = &RP.o.c[RP.cursor];
	look_screen(x, y, CORE_W, CORE_H, reward_pick_title(RP.kind));
	if (!RP.work) reward_pick_hint(x, y, c->price > RP.purse ? NULL : reward_pick_compress());
	card(c, x + CARD_X, y + CARD_Y);
	window(x + WIN_X, y + WIN_Y);
	info(c, x + WIN_X, y + WIN_Y + WIN_H + 2, CORE_H - LOOK_RAIL - 1 - (WIN_Y + WIN_H + 2));
}
