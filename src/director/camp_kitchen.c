/* The kitchen of Lan's house at six in the morning (camp.h), on the day
 * somebody else is at the stove: hardly light outside yet, the lamp over
 * the stove on, and what comes off the pan. The room is BN6's own and so
 * are the three in it (mom.h). Places are the house's own picture's, (x + y,
 * (y - x) / 2) of the world. */
#include "camp_stage.h"

#include <stdlib.h>

#include "chat_box.h"
#include "emu.h"

/* The hour's light and the lamp's, red, green and blue in 256ths, and how
 * far that one reaches, along and half as far up and down */
static const int16_t early[3] = { 122, 116, 158 }, warm[3] = { 150, 108, 34 };
enum { LAMP_U = -8, LAMP_V = -96, REACH = 150 };

static uint32_t dark;   /* what is behind the map, this frame's */

static void light_row(uint32_t *row, int y) {
	int down = 2 * (y - camp.top - LAMP_V);
	for (int x = CAMP_LIT_W / 2; x < EMU_W; x += CAMP_LIT_W) {
		int along = x - camp.left - LAMP_U, left = REACH * REACH - along * along - down * down;
		int k = left <= 0 ? 0 : left * 256 / (REACH * REACH) & -CAMP_LIT_STEP;
		*row++ = camp_light_of(early[0] + warm[0] * k / 256, early[1] + warm[1] * k / 256, early[2] + warm[2] * k / 256);
	}
}

static uint32_t look(uint32_t c, uint32_t by, int x, int y, bool *here) {
	(void)x; (void)y; (void)here;
	return camp_rgb555(c) == camp.behind ? dark : camp_lit(c, by);
}

/* ---- the pan ---- */

/* What comes off it, one puff after the other: a big round and a small one
 * at its side, lit from the lamp's side, wider as they go up and gone in
 * three steps. Once nobody looks after the pan (CB_ROWS) darker ones
 * follow, and closer to each other. */
enum { PAN_U = 1, PAN_V = -106, LIFE = 116, RISES = 44, FIRST_WIDE = 2, LAST_WIDE = 9, EVERY = 25, BURNING = 10 };
enum { TONES = 3 };

static void over(PictureInk *px, int u, int v, const uint8_t tone[3], int k) {
	int x = u + camp.left, y = v + camp.top;
	if (x < 0 || x >= EMU_W || y < 0 || y >= EMU_H) return;
	PictureInk *p = &px[y * EMU_W + x];
	if (chat_box_has(*p, x, y)) return;
	uint32_t c = picture_colour(*p), out = c & 0xFF000000u;
	for (int i = 0; i < 3; ++i) {
		int was = (int)(c >> (8 * i) & 0xFF);
		out |= (uint32_t)(was + (tone[i] - was) * k / 256) << (8 * i);
	}
	*p = picture_ink(out);
}

static inline int square(int a) { return a * a; }

/* A round of it, r wide from its middle: its light is a smaller round
 * nearer to the lamp, and what a round moved that way leaves is in shadow */
static void round_of(PictureInk *px, int u, int v, int r, const uint8_t tones[TONES][3], int k) {
	int near = (r + 1) / 3, bright = square(r * 5 / 8) + r / 2, whole = square(r) + r / 2;
	for (int j = -r; j <= r; ++j) for (int i = -r; i <= r; ++i) {
		if (square(i) + square(j) > whole) continue;
		int off = square(i + near) + square(j + near);
		over(px, u + i, v + j, tones[off <= bright ? 0 : off <= whole ? 1 : 2], k);
	}
}

static void puff(PictureInk *px, int t, int n, const uint8_t tones[TONES][3]) {
	int r = FIRST_WIDE + (LAST_WIDE - FIRST_WIDE) * t / LIFE, sway = (camp_breath(t + n * 47) - 128) * t / (LIFE * 20);
	int u = PAN_U + sway + n * 5 % 7 - 3, v = PAN_V - RISES * t / LIFE;
	int k = t < LIFE / 2 ? 230 : t < LIFE * 3 / 4 ? 170 : 96;
	round_of(px, u + (n & 1 ? r * 5 / 6 : -r * 5 / 6), v + r / 3, r * 5 / 8, tones, k);
	round_of(px, u, v, r, tones, k);
}

/* Those of a stream that has gone on for so long, the oldest first */
static void stream(PictureInk *px, int since, int every, const uint8_t tones[TONES][3]) {
	for (int k = LIFE / every; k >= 0; --k) {
		int n = since / every - k, t = since % every + k * every;
		if (n >= 0 && t < LIFE) puff(px, t, n, tones);
	}
}

static void smoke(PictureInk *px) {
	static const uint8_t light[TONES][3] = { { 232, 226, 222 }, { 190, 184, 192 }, { 140, 134, 152 } };
	static const uint8_t burned[TONES][3] = { { 132, 122, 126 }, { 88, 80, 90 }, { 54, 48, 60 } };
	if (camp.rows) stream(px, camp.time + LIFE, EVERY, light);
	if (camp.rows > 1) stream(px, camp.row_t, BURNING, burned);
}

void camp_kitchen_picture(PictureInk *px, const PictureInk *v) {
	uint32_t by = camp_light_of(early[0], early[1], early[2]);
	dark = camp_lit((uint32_t)(camp.behind & 31) << 3 | (uint32_t)(camp.behind >> 5 & 31) << 11 | (uint32_t)(camp.behind >> 10 & 31) << 19, by);
	camp_light(px, v, light_row, look);
	smoke(px);
}
