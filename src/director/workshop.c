/* The NaviCust vendor's workbench (docs/game/navicust.md, 4): he compresses
 * a program for MegaMan, for BugFrags, as BN6's own code entered on the
 * NaviCust screen would (docs/game/meta/compression-codes.md): the flags of
 * its four colours set. Those he offers are the ones MegaMan has whose code
 * the profile doesn't know yet; the first time teaches it, and
 * director_board.c's code_watch keeps it and has MegaMan say so. A program
 * on the board loses its blocks where it stands (navicust_shrink), and BN6
 * makes MegaMan's stats and bugs again from what is left. */
#include "director_state.h"

#include <stdio.h>
#include <string.h>

#include "bn6.h"
#include "bn6_link.h"
#include "bn6_navicust.h"
#include "bn6_trader.h"
#include "debug.h"
#include "director.h"
#include "director_board.h"
#include "emu.h"
#include "flags.h"
#include "gamecall.h"
#include "layer_objs.h"
#include "navicust.h"
#include "reward_pick.h"
#include "save.h"

#define FRAGS_A_BLOCK 3   /* his price for each block a program loses */
#define KEPT_EVERY 8      /* frames between two looks at what MegaMan has */

static PickOffer W;
static PickChoice paid;   /* the row paid for on the screen, its work still to do; price 0 none */

/* The variant of program `p` MegaMan has: the one on his board, else the
 * first in his PET; 0 for none. */
static int had(int p) {
	int v = p * 4, last = v + 4;
	while (v < last && key_item(BN6_PROGRAM_ITEMS + v) <= 0) ++v;
	if (v == last) return 0;
	for (int e = 0; e < BN6_NAVICUST_SLOTS; ++e)
		if (director_board_program(e) / 4 == p) return director_board_program(e);
	return v;
}

/* The blocks a compression takes from variant `v`; 0 where it takes none */
static int saved(int v) {
	NaviShape full, small;
	return navicust_shape(v, &full) && navicust_shape_as(v, true, &small) ? navicust_blocks(&full) - navicust_blocks(&small) : 0;
}

/* What he can compress, the most blocks first */
static void list(void) {
	memset(&W, 0, sizeof W);
	W.skip = PICK_B_LEAVES;
	for (int p = 1; p < NAVICUST_PROGRAMS; ++p) {
		char code[12];
		int v = had(p), blocks, kind, color, at = W.n;
		if (!v || !navicust_in_pool(p) || profile_code_entered(p) || flag_get(BN6_FLAG_COMPRESSED + v) || !navicust_code(p, code)) continue;
		if ((blocks = saved(v)) <= 0 || !navicust_part(v, &kind, &color)) continue;
		while (at > 0 && W.c[at - 1].price < blocks * FRAGS_A_BLOCK) --at;
		if (at == PICK_ROOM) continue;
		if (W.n < PICK_ROOM) ++W.n;
		memmove(&W.c[at + 1], &W.c[at], (size_t)(W.n - 1 - at) * sizeof W.c[0]);
		W.c[at] = (PickChoice){ .what = PICK_PROGRAM, .id = (uint16_t)p, .code = (uint8_t)color, .script = -1, .price = (uint8_t)(blocks * FRAGS_A_BLOCK) };
	}
}

/* Beside each, the program of MegaMan's that waits for room on his board
 * and fits once it is compressed, itself first */
static void what_fits(void) {
	int waits[PICK_ROOM], n = 0;
	for (int v = 4; v < NAVICUST_VARIANTS && n < PICK_ROOM; ++v) {
		int off = key_item(BN6_PROGRAM_ITEMS + v);
		for (int e = 0; off > 0 && e < BN6_NAVICUST_SLOTS; ++e) off -= director_board_program(e) == v;
		if (off > 0 && !fits_beside_placed(v)) waits[n++] = v;
	}
	for (int k = 0; k < W.n; ++k)
		for (int i = 0; i < n; ++i) {
			bool itself = waits[i] / 4 == W.c[k].id;
			if ((itself || !W.c[k].lets) && fits_beside_with(waits[i], W.c[k].id)) W.c[k].lets = (uint8_t)(waits[i] / 4);
			if (itself && W.c[k].lets == W.c[k].id) break;
		}
}

static void picked(int row) {
	if (row >= 0 && row < W.n) paid = W.c[row];
}

void workshop_open(void) {
	list();
	what_fits();
	reward_pick_open_cb(PICK_WORKSHOP, &W, picked);
}

/* Program `p` compressed: BN6's flags, and each copy on the board */
static void compress(int p) {
	for (int v = p * 4; v < p * 4 + 4; ++v) flag_set(BN6_FLAG_COMPRESSED + v);
	NaviBoard b = board_now();
	bool moved = false;
	for (int e = 0; e < b.n; ++e) {
		uint32_t at = BN6_NAVICUST_PLACED + (uint32_t)e * 8;
		NaviSpot spot = { emu_read8(at + BN6_NCP_PLACED_COLUMN), emu_read8(at + BN6_NCP_PLACED_ROW), emu_read8(at + BN6_NCP_PLACED_TURNS) };
		NaviShape small;
		if (director_board_program(e) / 4 != p || !navicust_shape_as(director_board_program(e), true, &small)) continue;
		if (!navicust_shrink(&b, e, &small, &spot)) {
			if (emu_debug_on()) fprintf(stderr, "workshop: program %d keeps its blocks till it is set again\n", p);
			continue;
		}
		emu_write8(at + BN6_NCP_PLACED_COLUMN, (uint8_t)spot.col);
		emu_write8(at + BN6_NCP_PLACED_ROW, (uint8_t)spot.row);
		moved = true;
	}
	if (!moved) return;
	emu_write(BN6_NAVICUST_GRID, b.grid, NAVICUST_GRID * NAVICUST_GRID);
	game_call(BN6_NAVICUST_RELOAD, 0, 0);
}

void workshop_frame(void) {
	static unsigned tick;
	PickChoice c = paid;
	paid.price = 0;
	if (D.town || D.objs.script_of[OBJ_PROGRAMS] < 0) return;
	uint32_t took[2];
	/* (TakeBugfrags: 0 where it took them) */
	if (c.price && game_call_ret(BN6_TAKE_BUGFRAGS, c.price, 0, 0, took) && !took[0]) compress(c.id);
	if (tick++ % KEPT_EVERY) return;
	list();
	if (W.n) flag_set(LAYER_WORKSHOP_FLAG);
	else flag_clear(LAYER_WORKSHOP_FLAG);
}

/* The state's lines: the board's slots to the last in use, each its
 * variant, the column and row BN6 has it at and its blocks on the grid (-
 * for an empty one); the variant MegaMan has that was never on it; and how
 * many compression codes the profile knows */
void workshop_describe(FILE *f) {
	int last = BN6_NAVICUST_SLOTS, off;
	while (last > 0 && !director_board_program(last - 1)) --last;
	fprintf(f, last ? "ncpboard" : "ncpboard none");
	for (int e = 0; e < last; ++e) {
		uint32_t at = BN6_NAVICUST_PLACED + (uint32_t)e * 8;
		int v = director_board_program(e), blocks = 0;
		for (uint32_t i = 0; i < NAVICUST_GRID * NAVICUST_GRID; ++i) blocks += emu_read8(BN6_NAVICUST_GRID + i) == e + 1;
		if (v) fprintf(f, " %d:%d,%d:%d", v, emu_read8(at + BN6_NCP_PLACED_COLUMN), emu_read8(at + BN6_NCP_PLACED_ROW), blocks);
		else fprintf(f, " -");
	}
	program_off_board(&off);
	fprintf(f, "\nncpoff %d\nncpcodes %d\n", off, profile_codes_entered());
}
