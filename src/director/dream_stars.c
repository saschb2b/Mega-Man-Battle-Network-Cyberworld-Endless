/* dream_stars.h. A figure is the pen's way (its_pen.h) in a box of its own,
 * DREAM_FIGURE_W by DREAM_FIGURE_H, and a thing of its scene's: its corners
 * are the stars. */
#include "dream_stars.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "camp_dreamt.h"
#include "emu.h"
#include "friends.h"
#include "its_pen.h"
#include "story.h"

static const PenPoint five_more[] = {   /* his clock, and what it says */
	ROUND_AT(52, 30, 17), NEW, { 52, 30 }, { 61, 35 }, NEW, { 52, 30 }, { 64, 25 }, NEW, { 34, 17 }, { 38, 9 }, { 46, 11 }, NEW, { 70, 17 }, { 66, 9 }, { 58, 11 },
	NEW, { 40, 43 }, { 35, 49 }, NEW, { 64, 43 }, { 69, 49 },
};
static const PenPoint no_signal[] = {   /* MegaMan's heart, and then a line */
	NEW, { 4, 28 }, { 24, 28 }, { 30, 18 }, { 37, 42 }, { 44, 6 }, { 51, 36 }, { 56, 28 }, { 100, 28 },
};
static const PenPoint one_again[] = {   /* a floor of the Net */
	NEW, { 52, 6 }, { 86, 23 }, { 52, 40 }, { 18, 23 }, { 52, 6 }, NEW, { 18, 23 }, { 18, 31 }, { 52, 48 }, { 86, 31 }, { 86, 23 }, NEW, { 52, 40 }, { 52, 48 },
};
static const PenPoint late_again[] = {   /* a phone */
	NEW, { 30, 48 }, { 38, 28 }, { 66, 28 }, { 74, 48 }, { 30, 48 }, ROUND_AT(52, 38, 6), NEW, { 26, 22 }, { 24, 13 }, { 34, 8 }, { 70, 8 }, { 80, 13 }, { 78, 22 },
	{ 68, 22 }, { 66, 16 }, { 38, 16 }, { 36, 22 }, { 26, 22 },
};
static const PenPoint at_window[] = {   /* that window */
	NEW, { 30, 4 }, { 74, 4 }, { 74, 42 }, { 30, 42 }, { 30, 4 }, NEW, { 52, 4 }, { 52, 42 }, NEW, { 30, 23 }, { 74, 23 }, NEW, { 22, 47 }, { 82, 47 },
};
static const PenPoint third_time[] = {   /* checked, checked, checked */
	NEW, { 12, 28 }, { 20, 40 }, { 34, 12 }, NEW, { 40, 28 }, { 48, 40 }, { 62, 12 }, NEW, { 68, 28 }, { 76, 40 }, { 90, 12 },
};
static const PenPoint whos_that[] = {   /* a question */
	NEW, { 36, 16 }, { 40, 6 }, { 52, 2 }, { 64, 6 }, { 67, 16 }, { 60, 24 }, { 52, 29 }, { 52, 37 }, ROUND_AT(52, 46, 2),
};
static const PenPoint dust[] = {   /* a broom, and what it doesn't get */
	NEW, { 84, 2 }, { 50, 28 }, NEW, { 43, 22 }, { 57, 35 }, NEW, { 43, 22 }, { 22, 36 }, { 38, 50 }, { 57, 35 }, NEW, { 50, 28 }, { 30, 43 }, ROUND_AT(74, 42, 2),
	ROUND_AT(84, 36, 1), ROUND_AT(82, 47, 1),
};
static const PenPoint wholl_wait[] = {   /* a heart */
	NEW, { 52, 48 }, { 26, 22 }, { 29, 9 }, { 41, 4 }, { 52, 14 }, { 63, 4 }, { 75, 9 }, { 78, 22 }, { 52, 48 },
};
static const PenPoint a_club[] = {   /* a club, of the other kind */
	NEW, { 18, 44 }, { 24, 50 }, { 58, 34 }, { 84, 20 }, { 88, 9 }, { 78, 2 }, { 66, 5 }, { 48, 23 }, { 18, 44 }, NEW, { 70, 12 }, { 74, 15 }, NEW, { 62, 20 },
	{ 66, 23 },
};
static const PenPoint that_map[] = {   /* a map */
	NEW, { 16, 10 }, { 40, 4 }, { 64, 10 }, { 88, 4 }, { 88, 41 }, { 64, 47 }, { 40, 41 }, { 16, 47 }, { 16, 10 }, NEW, { 40, 4 }, { 40, 41 }, NEW, { 64, 10 },
	{ 64, 47 }, NEW, { 71, 19 }, { 80, 27 }, NEW, { 80, 18 }, { 71, 28 },
};
static const PenPoint to_help[] = {   /* a megaphone */
	NEW, { 20, 20 }, { 32, 18 }, { 66, 4 }, { 66, 44 }, { 32, 31 }, { 20, 29 }, { 20, 20 }, NEW, { 32, 18 }, { 32, 31 }, NEW, { 37, 34 }, { 41, 47 }, { 49, 47 },
	{ 46, 37 }, NEW, { 74, 14 }, { 84, 8 }, NEW, { 76, 24 }, { 90, 24 }, NEW, { 74, 34 }, { 84, 40 },
};
static const PenPoint almost_home[] = {   /* a boot */
	NEW, { 36, 3 }, { 60, 3 }, { 60, 26 }, { 80, 32 }, { 86, 42 }, { 86, 47 }, { 36, 47 }, { 36, 3 }, NEW, { 36, 40 }, { 85, 40 }, NEW, { 60, 11 }, { 51, 11 }, NEW,
	{ 60, 19 }, { 51, 19 },
};
static const PenPoint two_signals[] = {   /* two, hand in hand */
	ROUND_AT(34, 9, 6), NEW, { 34, 16 }, { 34, 32 }, { 26, 48 }, NEW, { 34, 32 }, { 42, 48 }, NEW, { 34, 21 }, { 22, 29 }, NEW, { 34, 21 }, { 52, 28 }, { 70, 21 },
	ROUND_AT(70, 9, 6), NEW, { 70, 16 }, { 70, 32 }, { 62, 48 }, NEW, { 70, 32 }, { 78, 48 }, NEW, { 70, 21 }, { 82, 29 },
};
static const PenPoint second_one[] = {   /* one who runs */
	ROUND_AT(66, 8, 6), NEW, { 62, 14 }, { 52, 31 }, { 66, 37 }, { 62, 49 }, NEW, { 52, 31 }, { 42, 41 }, { 28, 38 }, NEW, { 60, 18 }, { 72, 26 }, { 82, 20 }, NEW,
	{ 60, 18 }, { 46, 16 }, { 39, 25 }, NEW, { 14, 14 }, { 30, 14 }, NEW, { 8, 26 }, { 26, 26 },
};
static const PenPoint calling[] = {   /* a bell */
	NEW, { 28, 40 }, { 36, 31 }, { 39, 15 }, { 52, 5 }, { 65, 15 }, { 68, 31 }, { 76, 40 }, { 28, 40 }, ROUND_AT(52, 45, 4), NEW, { 24, 10 }, { 18, 20 },
	{ 20, 29 }, NEW, { 80, 10 }, { 86, 20 }, { 84, 29 },
};
static const PenPoint hes_home[] = {   /* a house */
	NEW, { 22, 25 }, { 52, 4 }, { 82, 25 }, NEW, { 30, 20 }, { 30, 47 }, { 74, 47 }, { 74, 20 }, NEW, { 45, 47 }, { 45, 31 }, { 58, 31 }, { 58, 47 }, NEW,
	{ 66, 14 }, { 66, 5 }, { 73, 5 }, { 73, 19 },
};
static const PenPoint told_it[] = {   /* what he says */
	NEW, { 16, 4 }, { 88, 4 }, { 88, 35 }, { 44, 35 }, { 30, 48 }, { 33, 35 }, { 16, 35 }, { 16, 4 }, NEW, { 26, 12 }, { 78, 12 }, NEW, { 26, 20 }, { 72, 20 }, NEW,
	{ 26, 28 }, { 46, 28 },
};
static const PenPoint everywhere[] = {   /* a book */
	NEW, { 52, 13 }, { 34, 6 }, { 12, 10 }, { 12, 42 }, { 34, 38 }, { 52, 45 }, { 70, 38 }, { 92, 42 }, { 92, 10 }, { 70, 6 }, { 52, 13 }, { 52, 45 }, NEW,
	{ 20, 19 }, { 34, 15 }, { 44, 19 }, NEW, { 60, 19 }, { 70, 15 }, { 84, 19 },
};
static const PenPoint coming_up[] = {   /* a ladder */
	NEW, { 36, 49 }, { 45, 3 }, NEW, { 68, 49 }, { 59, 3 }, NEW, { 38, 40 }, { 66, 40 }, NEW, { 40, 30 }, { 64, 30 }, NEW, { 42, 20 }, { 62, 20 }, NEW, { 44, 11 },
	{ 60, 11 },
};
static const PenPoint five_oclock[] = {   /* the sun, not up yet */
	NEW, { 6, 42 }, { 98, 42 }, NEW, { 30, 42 }, { 33, 29 }, { 42, 21 }, { 52, 18 }, { 62, 21 }, { 71, 29 }, { 74, 42 }, NEW, { 52, 11 }, { 52, 2 }, NEW,
	{ 34, 15 }, { 28, 7 }, NEW, { 70, 15 }, { 76, 7 }, NEW, { 22, 27 }, { 12, 22 }, NEW, { 82, 27 }, { 92, 22 },
};
static const PenPoint at_door[] = {   /* a door, open */
	NEW, { 42, 48 }, { 42, 4 }, { 80, 4 }, { 80, 48 }, NEW, { 42, 4 }, { 22, 9 }, { 22, 50 }, { 42, 48 }, ROUND_AT(27, 30, 2), NEW, { 48, 47 }, { 56, 38 }, NEW,
	{ 61, 47 }, { 64, 38 }, NEW, { 74, 47 }, { 72, 38 },
};
static const PenPoint it_drew[] = {   /* a duck, as anyone draws one */
	EGG(46, 35, 23, 11), ROUND_AT(74, 18, 9), NEW, { 82, 14 }, { 95, 19 }, { 83, 22 }, ROUND_AT(76, 16, 1), NEW, { 25, 29 }, { 15, 20 }, { 31, 26 }, NEW,
	{ 34, 33 }, { 46, 40 }, { 58, 32 },
};
static const PenPoint breakfast[] = {   /* a pan */
	EGG(40, 28, 27, 17), EGG(39, 28, 15, 9), ROUND_AT(37, 27, 4), NEW, { 66, 22 }, { 97, 10 }, { 99, 15 }, { 67, 30 },
};
static const PenPoint which_one[] = {   /* a bed */
	NEW, { 12, 8 }, { 12, 48 }, NEW, { 12, 38 }, { 94, 38 }, { 94, 48 }, NEW, { 94, 38 }, { 94, 28 }, EGG(25, 32, 9, 5), NEW, { 36, 37 }, { 42, 25 }, { 84, 26 },
	{ 92, 37 },
};

#define FIGURE(of) { of, sizeof of / sizeof *of }
static const struct { const PenPoint *of; size_t n; } figures[CAMP_SCENES] = {
	[CAMP_OPENING] = FIGURE(five_more), [CAMP_FELL] = FIGURE(no_signal), [CAMP_FIRST_HOME] = FIGURE(one_again), [CAMP_LATE] = FIGURE(late_again),
	[CAMP_WINDOW] = FIGURE(at_window), [CAMP_LAST_NIGHT] = FIGURE(third_time), [CAMP_ENDING] = FIGURE(whos_that), [CAMP_DUST] = FIGURE(dust),
	[CAMP_FOR_FRIEND + FRIEND_ROLL] = FIGURE(wholl_wait), [CAMP_FOR_FRIEND + FRIEND_GUTS] = FIGURE(a_club),
	[CAMP_FOR_FRIEND + FRIEND_GLIDE] = FIGURE(that_map), [CAMP_FOR_FRIEND + FRIEND_MICK] = FIGURE(to_help),
	[CAMP_FOR_FRIEND + FRIEND_TAB] = FIGURE(almost_home), [CAMP_TWO_SIGNALS] = FIGURE(two_signals), [CAMP_ONE_MOVES] = FIGURE(second_one),
	[CAMP_CALLING] = FIGURE(calling), [CAMP_HE_IS_HOME] = FIGURE(hes_home), [CAMP_TYPED] = FIGURE(told_it), [CAMP_ALBUM] = FIGURE(everywhere),
	[CAMP_RISES] = FIGURE(coming_up), [CAMP_STOPPED] = FIGURE(five_oclock), [CAMP_DOOR] = FIGURE(at_door), [CAMP_DREW] = FIGURE(it_drew),
	[CAMP_BREAKFAST] = FIGURE(breakfast), [CAMP_SHH] = FIGURE(which_one),
};

/* ---- its lines ---- */

/* The ways of the ones in the picture: one or two of them, three as it
 * goes fast */
enum { KEPT = 3, MOST = 460 };
static struct { int scene, n; bool straight; PenStep step[MOST]; } kept[KEPT];
static int next;

static const PenStep *lines_of(int scene, bool straight, int *n) {
	int k = 0;
	while (k < KEPT && (kept[k].scene != scene || kept[k].straight != straight)) ++k;
	if (k == KEPT) {
		k = next = (next + 1) % KEPT;
		const PenPoint *from = figures[scene].of + 1;   /* (its first is no point) */
		Pen p = { .to = kept[k].step, .most = MOST, .straight = straight, .x = (*from)[0], .y = (*from)[1] };
		pen_along(&p, figures[scene].of, figures[scene].n);
		kept[k].scene = scene;
		kept[k].straight = straight;
		kept[k].n = p.n;
	}
	*n = kept[k].n;
	return kept[k].step;
}

int dream_stars_steps(int scene) {
	int n;
	lines_of(scene, !camp_knew(CAMP_DREW), &n);
	return n;
}

SDL_Point dream_stars_pen(int scene, int steps) {
	int n;
	const PenStep *s = lines_of(scene, !camp_knew(CAMP_DREW), &n);
	s += steps < n ? steps : n - 1;
	return (SDL_Point){ s->x, s->y };
}

/* ---- in the picture ---- */

typedef struct { uint32_t *px; int x, y, lit; } Sky;

static void dot(const Sky *s, int x, int y, const uint8_t c[3], int k) {
	x += s->x;
	y += s->y;
	if (x < 0 || x >= EMU_W || y < 0 || y >= EMU_H) return;
	uint32_t *p = &s->px[y * EMU_W + x], out = 0xFF000000u;
	k = k * s->lit / 256;
	for (int i = 0; i < 3; ++i) {
		int was = (int)(*p >> (8 * i) & 0xFF);
		out |= (uint32_t)(was + (c[i] - was) * k / 256) << (8 * i);
	}
	*p = out;
}

/* It twinkles, each in its own time: how bright its rays are */
static void star(const Sky *s, int x, int y, int t, bool own) {
	static const uint8_t white[3] = { 255, 255, 255 }, ray[2][3] = { { 176, 196, 255 }, { 255, 228, 150 } };
	int k = (t + x * 37 + y * 61) % 160, rays = k < 40 ? 256 - abs(k - 20) * 6 : 130;
	dot(s, x, y, white, 256);
	for (int i = 0; i < 4; ++i) dot(s, x + (i == 0) - (i == 1), y + (i == 2) - (i == 3), ray[own], rays);
}

/* A star at each corner, a round thing's every few points of its own way
 * round, a small one's nowhere */
static void corners(const Sky *s, int scene, int t, bool own) {
	const PenPoint *of = figures[scene].of;
	for (size_t i = 0; i < figures[scene].n; ++i) {
		if (of[i][0] < PEN_LIFT) { star(s, of[i][0], of[i][1], t, own); continue; }
		if (of[i][0] != PEN_OVAL) continue;
		int x = of[i + 1][0], y = of[i + 1][1], a = of[i + 2][0], b = of[i + 2][1], n = a > 4 ? 12 : 8, each = a > 6 ? 3 : 4;
		for (int k = 0; a > 2 && k < n; k += each) {
			float turn = (float)k * 6.28318f / (float)n - 1.5708f;
			star(s, x + (int)lroundf((float)a * cosf(turn)), y + (int)lroundf((float)b * sinf(turn)), t, own);
		}
		i += 2;
	}
}

void dream_stars_draw(uint32_t *px, int scene, int x, int y, int steps, int lit, int t) {
	static const uint8_t line[2][3] = { { 92, 110, 184 }, { 240, 188, 76 } };
	bool own = camp_knew(CAMP_DREW);
	Sky s = { px, x, y, lit };
	int n;
	const PenStep *step = lines_of(scene, !own, &n);
	if (steps > n) steps = n;
	for (int i = 0; i < steps; ++i) if (step[i].is) dot(&s, step[i].x, step[i].y, line[own], own ? 220 : 200);
	corners(&s, scene, t, own);
}
