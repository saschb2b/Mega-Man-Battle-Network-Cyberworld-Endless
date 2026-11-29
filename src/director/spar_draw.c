/* The sparring HeelNavi's screen (spar.c), in BN6's PET look
 * (docs/engine/ui.md): the screen's name on its band; one window, the
 * list, its band naming the series shown between the Library's page
 * arrows (L and R, or Left and Right, turn it), a round a row (its number,
 * its pair, its mark this visit), a scroll track where the series runs
 * past the rows; under it his NAVIGATOR box, his face and his word.
 * Drawing changes nothing. */
#include "director.h"

#include <stdio.h>

#include "battler.h"
#include "gfx.h"
#include "pet_look.h"
#include "platform.h"
#include "spar_state.h"
#include "spar_words.h"
#include "text.h"

#define WIN_X 7
#define WIN_Y 17
#define WIN_W (CORE_W - 2 * WIN_X)
#define WIN_TOP 10          /* the series' name over its rounds */
#define ROW_H 13
#define WIN_H (2 * LOOK_FRAME + 4 + WIN_TOP + SPAR_ROWS * ROW_H)
#define NAV_Y (WIN_Y + WIN_H + 2)
#define NUM_X 14            /* a row's number, in from the field's left */
#define PAIR_X 32           /* ... its pair */
#define MARK_IN 4           /* ... its mark, in from the field's right */

static void row(SDL_Rect f, int i) {
	int k = SS.page, r = SS.top[k] + i, y = f.y + 2 + i * ROW_H;
	char num[12];
	snprintf(num, sizeof num, "%d", r + 1);
	look_text(f.x + NUM_X + 9, y, num, LOOK_TEXT, LOOK_SHADE, TEXT_RIGHT);
	look_text(f.x + PAIR_X, y, SS.pair[k][r], LOOK_TEXT, LOOK_SHADE, TEXT_LEFT);
	const char *mark = spar_mark(SS.mark[k][r]);
	if (*mark) look_caps(f.x + f.w - MARK_IN - look_caps_width(mark), y + 4, mark, SS.mark[k][r] == BN6_RESULT_WON ? LOOK_GOLD : LOOK_DIM, LOOK_SHADE);
	if (r == SS.at[k] && spar_ready()) look_cursor(f.x + 1, y + 1);
	else if (r == SS.at[k]) look_cursor_scaled(f.x + 1, y + 1, 1, 128);
}

static void list(int x, int y) {
	int k = SS.page, n = battler_rounds(k + 1);
	look_window(x, y, WIN_W, WIN_H, WIN_TOP, true);
	look_text(x + WIN_W / 2, y + 3, spar_page(k, n), LOOK_TEXT, LOOK_EDGE_LO, TEXT_CENTER);
	look_arrow(x + 4, y + 5, false);
	look_arrow(x + WIN_W - 12, y + 5, true);
	SDL_Rect f = { x + LOOK_FRAME, y + LOOK_FRAME + WIN_TOP, WIN_W - LOOK_FRAME - LOOK_FRAME_BAR, WIN_H - 2 * LOOK_FRAME - WIN_TOP };
	for (int i = 0; i < SPAR_ROWS && SS.top[k] + i < n; ++i) row(f, i);
	look_scroll((SDL_Rect){ x, y, WIN_W, WIN_H }, WIN_TOP, SS.top[k], SPAR_ROWS, n);
}

void director_draw_spar(void) {
	if (!SS.up) return;
	int x0 = P.core_x, y0 = P.core_y;
	look_screen(x0, y0, CORE_W, CORE_H, spar_title());
	list(x0 + WIN_X, y0 + WIN_Y);
	SDL_Rect page = look_navigator(x0 + WIN_X, y0 + NAV_Y, WIN_W, spar_label(), FACE_HEEL);
	look_wrapped(spar_says(SS.say, SS.said_round, battler_rounds(SS.page + 1)), page.x + 4, page.y + 2, page.w - 8, 3, LOOK_INK, LOOK_INK_SHADE);
	look_fade_in(x0, y0, CORE_W, CORE_H, SS.t);
}
