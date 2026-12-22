/* Where the camp's ending leaves it (camp.h): the one who forms on the
 * Nest's floor out of all it copied, and the endless net's name. He is the
 * other MegaMan the endless net's layers have (director_echo.h), so he
 * looks as he does there. */
#include "camp_stage.h"

#include <stdlib.h>

#include "bn6_expression.h"
#include "camp_words.h"
#include "director_echo.h"
#include "gfx.h"
#include "pet_look.h"
#include "platform.h"

#define LIGHT(a)  rgba(160, 255, 255, a)
#define DATA(a)   rgba(93, 220, 255, a)
#define VIOLET(a) rgba(172, 119, 255, a)

/* ---- he forms ---- */

enum { FLOOR_OPENS = 40, HALF = 8, TALL = 36, WIDE = 30, BITS = 14, BIT_FALLS = 22 };

/* The square he stands on opens from its middle, and breathes */
static void floor_square(int x, int y) {
	int open = HALF * camp_ease(camp.copy_t, FLOOR_OPENS) / 256, a = 120 + camp_breath(camp.copy_t) / 4;
	SDL_Rect in[2 * HALF], left[2 * HALF], right[2 * HALF];
	int n = 0;
	for (int i = -open; i < open; ++i, ++n) {
		int w = 2 * (open - abs(i)) + 1;
		in[n] = (SDL_Rect){ x - w, y + i, 2 * w, 1 };
		left[n] = (SDL_Rect){ x - w, y + i, 2, 1 };
		right[n] = (SDL_Rect){ x + w - 2, y + i, 2, 1 };
	}
	fill_rects(in, n, rgba(28, 27, 105, a));
	fill_rects(left, n, VIOLET(a + 60));
	fill_rects(right, n, LIGHT(a + 60));
}

/* What it copied comes down to the row being laid, a bit at a time */
static void data_falls(int x, int edge) {
	for (int i = 0; i < BITS; ++i) {
		int t = (camp.copy_t + i * 7) % BIT_FALLS, from = 14 + i * 5 % 23, u = x - WIDE / 2 + i * 13 % WIDE;
		int v = edge - from * (BIT_FALLS - t) * (BIT_FALLS - t) / (BIT_FALLS * BIT_FALLS);
		fill_rect(u, v - 2, 2, 2, DATA(80 + 160 * t / BIT_FALLS));
	}
}

void camp_draw_copy(void) {
	if (!camp.copy_len) return;
	Sprite *s = sprite_get(SPR_NPC, BN6_OW_MEGAMAN);
	if (!s) return;
	int x = P.core_x + CAMP_COPY_X, y = P.core_y + CAMP_COPY_Y;
	floor_square(x, y);
	int rows = TALL * (camp.copy_t - FLOOR_OPENS) / (camp.copy_len - FLOOR_OPENS);
	if (rows <= 0) return;
	EchoFigure him = { s, camp.copy_face, 0, 232, camp.copy_t % 96 };
	if (rows >= TALL) { echo_figure(&him, x, y); return; }
	int edge = y + 3 - rows;
	gfx_clip(&(SDL_Rect){ x - WIDE, edge, 2 * WIDE, rows + HALF });
	echo_figure(&him, x, y);
	gfx_clip(&(SDL_Rect){ x - WIDE, edge, 2 * WIDE, 3 });
	sprite_draw_frame(s, camp.copy_face, 0, x, y, false, SPRITE_WHITE, FX_NO_SHADOW);
	gfx_clip(NULL);
	fill_rect(x - WIDE / 2, edge, WIDE, 1, LIGHT(200));
	data_falls(x, edge);
}

/* ---- the endless net's name ---- */

/* A line down from the name into the dark, and the layers going by it,
 * faster and faster */
enum { NAME_Y = 52, RULE_Y = 74, NAME_IN = 30, RULE_FROM = 36, FALL_FROM = 60, STEP_DOWN = 11, OUT = 30 };

static void layers_go_by(int t, int a) {
	int fallen = t * t / 40, foot = CORE_H;
	int down = (foot - RULE_Y) * camp_ease(t + 24, 50) / 256;
	fill_rect(P.core_x + CORE_W / 2, P.core_y + RULE_Y, 1, down, rgba(248, 208, 88, a));
	for (int v = foot + STEP_DOWN - fallen % STEP_DOWN, n = fallen / STEP_DOWN; v > RULE_Y; v -= STEP_DOWN, --n) {
		if (n < 0 || v >= RULE_Y + down) continue;
		/* (dim as they come up to the name) */
		int k = (v - RULE_Y) * a / (foot - RULE_Y), w = 14 + abs(n * 7919 % 5) * 8, u = abs(n * 104729 % 3) * 6 - 6;
		int red = n * 6 > 160 ? 160 : n * 6;
		fill_rect(P.core_x + CORE_W / 2 + u - w / 2, P.core_y + v, w, 1, rgba(80 + red, 200 - red / 2, 255 - red / 2, k));
	}
}

void camp_draw_title(void) {
	if (!camp.title_t) return;
	int t = camp.title_t, left = camp.title_len - t, a = left >= OUT ? 255 : left > 0 ? left * 255 / OUT : 0;
	int name = t < NAME_IN ? t * 255 / NAME_IN : a, half = 88 * camp_ease(t - RULE_FROM, 30) / 256;
	if (name > a) name = a;
	text_draw(P.core_x + CORE_W / 2, P.core_y + NAME_Y, camp_word(READ_ENDLESS), rgba(255, 255, 255, name), TEXT_CENTER);
	fill_rect(P.core_x + CORE_W / 2 - half, P.core_y + RULE_Y, 2 * half + (half > 0), 1, rgba(248, 208, 88, a));
	if (t > FALL_FROM) layers_go_by(t - FALL_FROM, a);
}
