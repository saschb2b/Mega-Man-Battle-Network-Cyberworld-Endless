/* camp_drawing.h. A picture is a list of strokes, and the small light is
 * the pen: it goes along them one after the other, and through the air
 * between two of them. It has copied all its life and never drawn, so no
 * line of it is quite straight. From near by a picture fills the display
 * above the chat box; on the wall it is a quarter of it. The fourth
 * quarter is the grey spot's, and it draws nothing there: it goes up to it,
 * leans in, and does not go any further. */
#include "camp_drawing.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "camp_stage.h"
#include "emu.h"
#include "small_light.h"

/* ---- the pictures ---- */

/* The points of a line, one after the other, in the picture's own pixels;
 * and among them what no point has for its first number */
typedef uint8_t Point[2];
enum { LIFT = 250, DOTS, OVAL };
#define NEW            { LIFT, 0 }            /* the pen up, and down again at the next point */
#define ROUND(x, y, r) { OVAL, 0 }, { x, y }, { r, r }
#define EGG(x, y, a, b) { OVAL, 0 }, { x, y }, { a, b }
#define DOTTED         { DOTS, 1 }            /* from here on what is not there, */
#define DRAWN          { DOTS, 0 }            /* ... and what is */

/* The man in the white coat, who shouts; the woman at her keys, her hair
 * up; Dad, the largest of them; the clerk by his globe, with not a word to
 * say. Between them a place for somebody with a helmet. */
static const Point us[] = {
	ROUND(28, 34, 9), ROUND(24, 33, 3), ROUND(32, 33, 3), NEW, { 20, 27 }, { 22, 22 }, { 25, 26 }, { 28, 20 }, { 31, 26 }, { 35, 22 }, { 36, 28 }, ROUND(28, 39, 2),
	NEW, { 28, 43 }, { 17, 66 }, { 39, 66 }, { 28, 43 }, NEW, { 25, 50 }, { 14, 40 }, NEW, { 31, 50 }, { 42, 40 }, NEW, { 24, 66 }, { 23, 78 }, NEW, { 33, 66 }, { 34, 78 },
	ROUND(80, 36, 8), NEW, { 87, 31 }, { 94, 28 }, { 97, 35 }, { 93, 42 }, ROUND(77, 35, 2), ROUND(83, 35, 2), NEW, { 76, 40 }, { 78, 41 }, { 82, 41 }, { 84, 40 },
	NEW, { 80, 44 }, { 71, 66 }, { 89, 66 }, { 80, 44 }, NEW, { 78, 51 }, { 66, 55 }, NEW, { 76, 66 }, { 76, 78 }, NEW, { 84, 66 }, { 84, 78 },
	NEW, { 54, 58 }, { 70, 58 }, { 70, 64 }, { 54, 64 }, { 54, 58 }, NEW, { 57, 61 }, { 67, 61 },
	ROUND(158, 28, 13), NEW, { 145, 24 }, { 147, 14 }, { 152, 19 }, { 156, 10 }, { 161, 18 }, { 167, 11 }, { 170, 21 }, ROUND(153, 27, 4), ROUND(164, 27, 4),
	NEW, { 157, 26 }, { 160, 26 }, NEW, { 152, 34 }, { 155, 37 }, { 161, 37 }, { 164, 34 },
	NEW, { 158, 41 }, { 158, 66 }, NEW, { 158, 46 }, { 143, 74 }, { 174, 74 }, { 158, 46 }, NEW, { 157, 52 }, { 140, 58 }, NEW, { 160, 52 }, { 178, 58 },
	NEW, { 152, 74 }, { 151, 88 }, NEW, { 165, 74 }, { 166, 88 },
	ROUND(224, 38, 7), NEW, { 221, 41 }, { 227, 41 }, NEW, { 224, 45 }, { 218, 66 }, { 231, 66 }, { 224, 45 }, NEW, { 222, 66 }, { 222, 77 }, NEW, { 227, 66 }, { 227, 77 },
	ROUND(200, 60, 10), NEW, { 191, 57 }, { 209, 62 }, NEW, { 197, 51 }, { 203, 69 }, NEW, { 195, 72 }, { 205, 72 },
	DOTTED, ROUND(118, 40, 11), NEW, { 114, 29 }, { 115, 23 }, { 121, 23 }, { 122, 29 }, ROUND(104, 41, 4), ROUND(132, 41, 4),
	NEW, { 112, 53 }, { 110, 68 }, { 126, 68 }, { 124, 53 }, NEW, { 111, 56 }, { 103, 62 }, ROUND(101, 65, 3), NEW, { 125, 56 }, { 133, 62 }, ROUND(135, 65, 3),
	NEW, { 114, 69 }, { 113, 79 }, EGG(111, 83, 5, 3), NEW, { 122, 69 }, { 123, 79 }, EGG(125, 83, 5, 3),
};

/* A house as if it had no wall: Lan asleep in one bed, and in the other
 * one nobody. A letterbox nobody empties, a dog, and it is night. */
static const Point house[] = {
	NEW, { 62, 48 }, { 62, 94 }, { 182, 94 }, { 182, 48 }, NEW, { 52, 52 }, { 122, 10 }, { 192, 52 }, { 52, 52 },
	NEW, { 152, 27 }, { 152, 12 }, { 163, 12 }, { 163, 34 }, NEW, { 158, 8 }, { 154, 5 }, { 160, 2 },
	NEW, { 72, 62 }, { 72, 90 }, NEW, { 72, 80 }, { 112, 80 }, NEW, { 112, 74 }, { 112, 90 },
	ROUND(82, 73, 6), NEW, { 76, 70 }, { 75, 63 }, { 80, 67 }, { 83, 61 }, { 86, 67 }, { 90, 64 }, NEW, { 76, 72 }, { 88, 71 }, NEW, { 89, 78 }, { 96, 71 }, { 106, 73 }, { 110, 79 },
	NEW, { 93, 60 }, { 98, 60 }, { 93, 65 }, { 98, 65 }, NEW, { 101, 55 }, { 107, 55 }, { 101, 61 }, { 107, 61 },
	NEW, { 132, 62 }, { 132, 90 }, NEW, { 132, 80 }, { 172, 80 }, NEW, { 172, 74 }, { 172, 90 },
	NEW, { 34, 94 }, { 34, 72 }, NEW, { 26, 72 }, { 42, 72 }, { 42, 62 }, { 26, 62 }, { 26, 72 }, NEW, { 28, 62 }, { 30, 54 }, { 40, 56 }, { 39, 62 }, NEW, { 30, 55 }, { 35, 59 }, { 40, 57 },
	NEW, { 22, 92 }, { 30, 90 }, { 31, 95 }, { 23, 96 }, { 22, 92 },
	NEW, { 204, 92 }, { 204, 82 }, { 220, 82 }, { 220, 92 }, ROUND(225, 78, 5), NEW, { 228, 74 }, { 231, 69 }, { 230, 76 }, NEW, { 204, 82 }, { 199, 76 },
	NEW, { 22, 14 }, { 18, 20 }, { 20, 28 }, { 27, 31 }, { 22, 26 }, { 21, 20 }, { 22, 14 }, NEW, { 44, 20 }, { 44, 26 }, NEW, { 41, 23 }, { 47, 23 }, NEW, { 210, 22 }, { 210, 28 }, NEW, { 207, 25 }, { 213, 25 },
	DOTTED, ROUND(143, 71, 7), ROUND(135, 72, 2), ROUND(151, 72, 2), NEW, { 141, 64 }, { 141, 60 }, { 145, 60 }, { 145, 64 }, NEW, { 153, 78 }, { 158, 71 }, { 168, 72 }, { 171, 79 },
};

/* Itself, with a visor as the man's Navi has, one hand up; and all it
 * brought home, tied up in a sheet */
static const Point itself[] = {
	NEW, { 12, 36 }, { 30, 26 }, { 50, 35 }, { 31, 46 }, { 12, 36 }, NEW, { 46, 56 }, { 63, 47 }, { 82, 56 }, { 64, 66 }, { 46, 56 }, NEW, { 16, 66 }, { 31, 58 }, { 48, 66 }, { 32, 76 }, { 16, 66 },
	NEW, { 44, 20 }, { 58, 12 }, { 73, 20 }, { 59, 28 }, { 44, 20 }, NEW, { 32, 46 }, { 48, 54 }, NEW, { 23, 42 }, { 27, 59 }, NEW, { 48, 66 }, { 55, 62 }, NEW, { 42, 30 }, { 51, 24 }, NEW, { 60, 29 }, { 63, 46 },
	NEW, { 92, 60 }, { 88, 32 }, { 80, 5 }, { 44, 6 }, { 12, 18 }, { 4, 46 }, { 9, 78 }, { 40, 86 }, { 74, 78 }, { 92, 60 },
	ROUND(108, 52, 10), NEW, { 99, 48 }, { 117, 48 }, NEW, { 99, 55 }, { 117, 55 }, NEW, { 105, 51 }, { 105, 53 }, NEW, { 111, 51 }, { 111, 53 }, ROUND(97, 52, 2), ROUND(119, 52, 2),
	NEW, { 107, 62 }, { 103, 78 }, NEW, { 103, 78 }, { 97, 92 }, NEW, { 103, 78 }, { 111, 92 }, NEW, { 106, 67 }, { 92, 60 }, NEW, { 106, 67 }, { 122, 60 }, { 128, 44 }, ROUND(129, 41, 3),
};
/* ... it smiles, and the door is open */
static const Point open[] = {
	NEW, { 105, 58 }, { 107, 60 }, { 110, 60 }, { 112, 58 },
	NEW, { 150, 92 }, { 150, 6 }, { 222, 6 }, { 222, 90 }, NEW, { 222, 6 }, { 196, 13 }, { 196, 96 }, { 222, 90 }, ROUND(201, 54, 2),
	NEW, { 160, 40 }, { 150, 36 }, NEW, { 162, 50 }, { 150, 50 }, NEW, { 160, 60 }, { 150, 64 },
};
/* ... and somebody's hand has shut it */
static const Point shut[] = {
	NEW, { 150, 92 }, { 150, 6 }, { 222, 6 }, { 222, 92 }, NEW, { 154, 92 }, { 154, 10 }, { 218, 10 }, { 218, 92 }, ROUND(162, 54, 3),
	NEW, { 239, 58 }, { 214, 56 }, { 204, 46 }, { 198, 34 }, { 194, 35 }, { 196, 48 }, { 184, 34 }, { 180, 36 }, { 190, 52 }, { 175, 44 }, { 172, 47 }, { 188, 60 }, { 174, 58 }, { 173, 62 },
	{ 190, 70 }, { 204, 76 }, { 239, 80 },
	NEW, { 140, 34 }, { 133, 28 }, NEW, { 139, 50 }, { 131, 50 }, NEW, { 140, 66 }, { 133, 72 },
};
/* (its mouth, the one line it has still to draw there) */
static const Point mouth[] = { NEW, { 104, 59 }, { 112, 59 } };

enum { PICTURES = 4, PARTS = 3 };
#define PART(of) { of, sizeof of / sizeof *of }
static const struct { const Point *of; size_t n; } pictures[PICTURES][PARTS] = {
	{ PART(us) }, { PART(house) }, { PART(itself), PART(open) }, { PART(itself), PART(shut), PART(mouth) },
};

/* ---- its hand ---- */

/* A picture as the pen's way: a pixel a step on the paper, AIR of them
 * through the air */
enum { AIR = 4, MOST = 2000, SMALLER = 5 };   /* (and how much smaller the wall has it) */
typedef struct { uint8_t x, y, is; } Step;
enum { IN_AIR, ON_IT, PUT_DOWN };
static struct {
	Step *step[PICTURES];
	int n[PICTURES], once;   /* (the steps of the last picture that are there at once) */
} made;

typedef struct { Step *to; int n, bend, run; bool dotted, down, first; float x, y; } Pen;

/* -1 to 1, the same each time */
static float crooked(int a, int b) {
	unsigned h = (unsigned)(a * 374761393 + b * 668265263 + 12345);
	h = (h ^ h >> 13) * 1274126177u;
	return (float)((h ^ h >> 16) & 0xFFFF) / 32768 - 1;
}

static void put(Pen *p, float x, float y, int is) {
	if (p->n == MOST) return;
	int u = (int)lroundf(x), v = (int)lroundf(y);
	p->to[p->n++] = (Step){ (uint8_t)(u < 0 ? 0 : u > EMU_W - 2 ? EMU_W - 2 : u), (uint8_t)(v < 0 ? 0 : v > EMU_H - 2 ? EMU_H - 2 : v), (uint8_t)is };
}

static void over_to(Pen *p, float x, float y) {
	int n = (int)hypotf(x - p->x, y - p->y) / AIR;
	for (int i = 0; i < n; ++i) put(p, p->x + (x - p->x) * (float)i / (float)n, p->y + (y - p->y) * (float)i / (float)n, IN_AIR);
	p->x = x;
	p->y = y;
	p->down = p->first = true;
}

/* A line to there: it bows a little, and it waves */
static void line_to(Pen *p, float x, float y) {
	const float pi = 3.14159f, dx = x - p->x, dy = y - p->y, far = hypotf(dx, dy);
	int n = far < 1 ? 1 : (int)far;
	++p->bend;
	float bow = crooked(p->bend, 1) * (far < 19 ? far / 12 : 1.6f), wave = crooked(p->bend, 2) * (far < 20 ? far / 20 : 1);
	for (int i = 0; i < n; ++i) {
		float t = (float)i / (float)n, off = far < 1 ? 0 : (sinf(t * pi) * bow + sinf(2 * t * pi) * wave) / far;
		bool gap = p->dotted && ++p->run % 6 >= 4;
		put(p, p->x + dx * t - dy * off, p->y + dy * t + dx * off, gap ? IN_AIR : p->first ? PUT_DOWN : ON_IT);
		p->first = false;
	}
	p->x = x;
	p->y = y;
}

/* Round and a little further than round, and larger than it began */
static void oval(Pen *p, const Point at, const Point r) {
	int n = r[0] > 4 ? 12 : 8;
	for (int i = 0; i < n + 2; ++i) {
		float a = (float)i * 6.28318f / (float)n - 1.5708f, by = 1 + crooked(at[0] * 7 + i, at[1]) * .08f + (float)i * .008f;
		float x = (float)at[0] + (float)r[0] * by * cosf(a), y = (float)at[1] + (float)r[1] * by * sinf(a);
		if (i) line_to(p, x, y); else over_to(p, x, y);
	}
	p->down = false;
}

static void part(Pen *p, const Point *of, size_t n) {
	for (size_t k = 0; k < n; ++k) {
		if (of[k][0] == LIFT) p->down = false;
		else if (of[k][0] == DOTS) p->dotted = of[k][1];
		else if (of[k][0] == OVAL) { oval(p, of[k + 1], of[k + 2]); k += 2; }
		else if (p->down) line_to(p, of[k][0], of[k][1]);
		else over_to(p, of[k][0], of[k][1]);
	}
}

/* (it comes to a picture from where it was as it had done the last, and to
 * the first from beside its name on the wall: camp_paint.c) */
bool camp_drawing_make(void) {
	int k = 0;
	while (k < PICTURES && made.step[k]) ++k;
	if (k == PICTURES) return true;
	Pen p = { .to = calloc(MOST, sizeof *p.to), .x = (float)((CAMP_ITS_X - 1) * SMALLER), .y = (float)(CAMP_ITS_Y * SMALLER) };
	if (!p.to) return true;
	if (k) { p.x = made.step[k - 1][made.n[k - 1] - 1].x; p.y = made.step[k - 1][made.n[k - 1] - 1].y; }
	for (int i = 0; i < PARTS && pictures[k][i].of; ++i) {
		if (i == PARTS - 1) made.once = p.n;
		part(&p, pictures[k][i].of, pictures[k][i].n);
	}
	made.step[k] = p.to;
	made.n[k] = p.n;
	return k == PICTURES - 1;
}

void camp_drawing_drop(void) {
	for (int k = 0; k < PICTURES; ++k) free(made.step[k]);
	memset(&made, 0, sizeof made);
}

/* ---- as far as it has come ---- */

enum { STEPS = 5, STUNNED = 70, SLOWLY = 5 };   /* its steps a frame; the frames it does nothing after that door, and to a step then */

static int at_picture(void) { return camp.wall != WALL_DRAWS || !camp.rows ? -1 : camp.rows > PICTURES ? PICTURES - 1 : camp.rows - 1; }

/* The steps of picture `k` there `t` frames after it was begun */
static int steps(int k, int t) {
	int n = k < PICTURES - 1 ? t * STEPS : made.once + (t > STUNNED ? (t - STUNNED) / SLOWLY : 0);
	return camp.rows > PICTURES || n > made.n[k] ? made.n[k] : n;
}

bool camp_drawing_strokes(void) {
	int k = at_picture();
	if (k < 0 || !made.step[k] || (k == PICTURES - 1 && !camp.row_t)) return false;
	for (int i = camp.row_t ? steps(k, camp.row_t - 1) : 0, n = steps(k, camp.row_t); i < n; ++i) if (made.step[k][i].is == PUT_DOWN) return true;
	return false;
}

int camp_drawing_done(void) {
	int k = at_picture();
	return k < 0 || !made.step[k] ? 0 : steps(k, camp.row_t) * 100 / made.n[k];
}

/* ---- on the display ---- */

/* The wall's glass takes them so much smaller, two in a row and two under
 * each other: the last two are one, and the fourth place stays empty */
enum { HALF_W = SCI_LAB_GLASS_W / 2, HALF_H = SCI_LAB_GLASS_H / 2 };
static const uint8_t quarter[PICTURES][2] = { { 1, 0 }, { HALF_W + 1, 0 }, { 1, HALF_H }, { 1, HALF_H } };
/* Where the light stands as it looks at that place, and the other end */
enum { LOOKS_X = 60, LOOKS_Y = 30, FAR_X = 3, FAR_Y = 19, GOES_UP = 60, LEANS = 20, GOES_AWAY = 100 };

/* A line's colour, its last FRESH steps as bright as the pen (RGBA8888) */
enum { FRESH = 60 };
static uint32_t line_now(int since) {
	static const uint8_t old[3] = { 236, 190, 84 }, bright[3] = { 255, 250, 220 };
	uint32_t c = 0xFF;
	for (int i = 0; i < 3; ++i) c |= (uint32_t)(old[i] + (since < FRESH ? (bright[i] - old[i]) * (FRESH - since) / FRESH : 0)) << (24 - 8 * i);
	return c;
}

static void dab(uint32_t *to, int x, int y, uint32_t c) {
	uint32_t *p = &to[y * EMU_W + x];
	p[0] = p[1] = p[EMU_W] = p[EMU_W + 1] = c;
}

static void lines(uint32_t *to, int k, bool large) {
	bool newest = k >= 0 && k == at_picture();
	int n = steps(k, newest ? camp.row_t : MOST);
	bool now = newest && k < PICTURES - 1 && n < made.n[k];
	for (int i = 0; i < n; ++i) {
		const Step *s = &made.step[k][i];
		if (s->is == IN_AIR) continue;
		uint32_t c = line_now(now ? n - i : FRESH);
		if (large) dab(to, s->x, s->y, c);
		else to[(quarter[k][1] + s->y / SMALLER) * SCI_LAB_GLASS_W + quarter[k][0] + s->x / SMALLER] = c;
	}
}

/* Before that corner it leans in, 0-256, and back again, and in again */
static int leans(void) {
	int t = camp.rows == DRAWN_LOOKS ? camp.row_t - GOES_UP - LEANS : -1, at = t % (3 * LEANS);
	return t < 0 || at >= 2 * LEANS ? 0 : camp_ease(at, LEANS / 2) - camp_ease(at - LEANS, LEANS / 2);
}

/* The light on the wall's glass: at its pen, up to that corner, and away
 * from it */
static SDL_Point small_at(int k) {
	const Step *s = &made.step[k][made.n[k] - 1];
	SDL_Point at = { quarter[k][0] + s->x / SMALLER, quarter[k][1] + s->y / SMALLER };
	if (camp.rows <= PICTURES) {
		int n = steps(k, camp.row_t);
		s = &made.step[k][n ? n - 1 : 0];
		return (SDL_Point){ quarter[k][0] + s->x / SMALLER, quarter[k][1] + s->y / SMALLER };
	}
	int up = camp.rows == DRAWN_LOOKS ? camp_ease(camp.row_t, GOES_UP) : 256, away = camp.rows == DRAWN_AWAY ? camp_ease(camp.row_t, GOES_AWAY) : 0;
	at.x += (LOOKS_X - at.x) * up / 256 + 2 * leans() / 256;
	at.y += (LOOKS_Y - at.y) * up / 256;
	return (SDL_Point){ at.x + (FAR_X - at.x) * away / 256, at.y + (FAR_Y - at.y) * away / 256 };
}

/* That corner from near by, with the foot of the house it drew over it: how
 * far it is moved, and where the light stands, leans to, and is gone at */
enum { UNDER_X = -10, UNDER_Y = -84, STANDS_X = 84, STANDS_Y = 70, LEANS_BY = 14, GONE_X = -16, GONE_IN = 34 };
static void corner(uint32_t *to, int lit) {
	enum { OVER = DRAWN_HOUSE - 1 };
	camp_paint_spot_near(to);
	for (int i = 0; i < made.n[OVER]; ++i) {
		const Step *s = &made.step[OVER][i];
		int x = s->x + UNDER_X, y = s->y + UNDER_Y;
		if (s->is != IN_AIR && x >= 0 && y >= 0) dab(to, x, y, line_now(FRESH));
	}
	int away = camp.rows == DRAWN_AWAY ? camp_ease(camp.row_t, GONE_IN) : 0;
	small_light(STANDS_X + LEANS_BY * leans() / 256 + (GONE_X - STANDS_X) * away / 256, STANDS_Y, lit);
}

void camp_drawing_paint(uint32_t *to, bool large) {
	int k = at_picture(), lit = 190 + camp_breath(camp.time) * 66 / 256;
	if (large && camp.rows > PICTURES) { corner(to, lit); return; }
	if (large) camp_paint_spot(to, true);
	if (k < 0 || !made.step[k]) return;
	if (large) {
		int n = steps(k, camp.row_t);
		lines(to, k, true);
		small_light(made.step[k][n ? n - 1 : 0].x, made.step[k][n ? n - 1 : 0].y, lit);
		return;
	}
	for (int i = 0; i <= k; ++i) if (made.step[i] && (i != PICTURES - 2 || k == i)) lines(to, i, false);
	SDL_Point at = small_at(k);
	camp_paint_near(at.x, at.y, lit);
}
_Static_assert(2 * (EMU_W / SMALLER) + 2 <= SCI_LAB_GLASS_W && (int)DRAWN_SHUT == PICTURES, "Two of them in a row fit the glass, and each has its number");
