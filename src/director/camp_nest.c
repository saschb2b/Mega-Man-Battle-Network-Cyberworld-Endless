/* Where the camp's ending leaves it (camp.h): the one who forms on the
 * Nest's floor out of all it copied, and what is there beside him. He is
 * the other MegaMan the endless net's layers have (director_echo.h), so he
 * looks as he does there. */
#include "camp_stage.h"

#include <math.h>
#include <stdlib.h>

#include "bn6_expression.h"
#include "director_echo.h"
#include "gfx.h"
#include "platform.h"

#define LIGHT(a)  rgba(160, 255, 255, a)
#define DATA(a)   rgba(93, 220, 255, a)
#define VIOLET(a) rgba(172, 119, 255, a)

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

/* A place on the floor: grey, no edge to it, one beat. It was there before
 * him (docs/game/unknown-caller.md, What nobody knows). */
enum { SPOT_X = -54, SPOT_Y = -4, SPOT_WIDE = 19, SPOT_HIGH = 9, SPOT_STEPS = 9 };
static void floor_spot(int x, int y) {
	SDL_Color c = rgba(112, 116, 124, 12 + camp_breath(camp.time) * 12 / 256);
	for (int k = 1; k <= SPOT_STEPS; ++k) {
		SDL_Rect row[2 * SPOT_HIGH + 1];
		int n = 0, high = SPOT_HIGH * k / SPOT_STEPS;
		for (int v = -high; v <= high; ++v) {
			int w = (int)((float)(SPOT_WIDE * k) / SPOT_STEPS * sqrtf(1 - (float)(v * v) / (float)((high + 1) * (high + 1))));
			row[n++] = (SDL_Rect){ x - w, y + v, 2 * w + 1, 1 };
		}
		fill_rects(row, n, c);
	}
}

void camp_draw_copy(void) {
	Sprite *s = sprite_get(SPR_NPC, BN6_OW_MEGAMAN);
	if (!s || camp.shot || (camp.place != AT_NEST && camp.place != AT_DARK)) return;
	int x = P.core_x + CAMP_COPY_X, y = P.core_y + CAMP_COPY_Y;
	floor_spot(x + SPOT_X, y + SPOT_Y);
	if (!camp.copy_len) return;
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
