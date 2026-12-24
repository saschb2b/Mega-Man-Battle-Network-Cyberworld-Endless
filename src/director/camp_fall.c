/* What his shot opened (camp.h): straight down through the endless net,
 * past one area of BN5's or BN4's after another, less of their light left
 * with each. He goes first, after what growled, until he is a point of light
 * far below; and out of that its name comes up to the eye and past it, into
 * the white the title comes out of (scene_title.c). Red in the low byte, as
 * the core's. */
#include "camp_stage.h"

#include <math.h>
#include <stdlib.h>

#include "camp_words.h"
#include "capitals.h"
#include "director_state.h"
#include "doubled.h"
#include "emu.h"
#include "jack_in_art.h"
#include "jack_in_diver.h"
#include "lean.h"
#include "net_fall.h"
#include "rom.h"

/* The floor that gave way under him, and what is under it: the older nets,
 * the lightest first, and the dark ones over and over (a small heap has one
 * of each) */
#define BN5(number, recolour) { 1 + XROM_BN5_DS_US, 0x90, number, recolour }
#define BN4(group, number) { 1 + XROM_BN4_RED_SUN_US, group, number, 0 }
#if LEAN_FEW_AREAS_SEEN
static const NetPictureOf under[] = { BN5(0, 0), BN5(13, 0) };
enum { LIGHT_ONES = 1 };
#else
static const NetPictureOf under[] = { BN5(0, 0), BN4(0x92, 0), BN5(13, 0), BN4(0x94, 4), BN5(11, 0x21) };
enum { LIGHT_ONES = 2 };
#endif
enum { AREAS = sizeof under / sizeof *under };
enum { NEST = AREAS, MAPS, FLOORS = 15, HOLE = 104 };   /* (HOLE pixels of the Nest's floor from where he stood) */

/* Its name in the title's capitals, four times as large: NOTHING, a LETTER,
 * its LIT upper edge, the dark RIM about it */
enum { NAME_NONE, NAME_LETTER, NAME_LIT, NAME_RIM };
enum { NAME_MARGIN = 6, NAME_GAP = 10, NAME_RIM_W = 3 };
#define NAME_HELD .55f   /* a pixel of it on the screen, as it stands before the eye */
/* The frames of the fall: out of the shot's white; the name on its way, and
 * there; and from its end, the name going past, into white */
enum { WHITE_OUT = 26, NAME_FROM = 158, NAME_HERE = 252, NAME_GOES = 62, WHITE_IN = 48, ALL_WHITE = 16 };
enum { X = EMU_W / 2, Y = 80 };   /* (where the eye looks) */

static struct {
	NetPicture *map[MAPS];
	int making;                 /* the map under way, MAPS none left */
	int nest_u, nest_v;         /* where he stood on the Nest's floor, */
	uint16_t *patch;            /* ... and what it was made of there */
	FallFloor floor[FLOORS];
	int floors;
	uint8_t *name;
	int w, h;
	Diver *him;
} *F;

/* ---- made, a step a frame ---- */

/* A line of the name, `times` as large as the capitals are (free it) */
static uint8_t *line(const char *s, int doublings, int *w, int *h) {
	*w = capitals_width(s);
	*h = CAPITALS_H;
	uint8_t *m = calloc((size_t)*w * CAPITALS_H, 1);
	if (m) capitals_lay(s, m, *w);
	for (; m && doublings > 0; --doublings, *w *= 2, *h *= 2) {
		uint8_t *twice = malloc((size_t)*w * (size_t)*h * 4);
		if (twice) doubled(m, *w, *h, twice);
		free(m);
		m = twice;
	}
	return m;
}

static bool letter(int u, int v) { return u >= 0 && u < F->w && v >= 0 && v < F->h && (F->name[v * F->w + u] == NAME_LETTER || F->name[v * F->w + u] == NAME_LIT); }

static void rim(void) {
	for (int v = 0; v < F->h; ++v) for (int u = 0; u < F->w; ++u) {
		uint8_t *p = &F->name[v * F->w + u];
		if (*p) { if (!letter(u, v - 2)) *p = NAME_LIT; continue; }
		for (int j = -NAME_RIM_W; j <= NAME_RIM_W && !*p; ++j) for (int i = -NAME_RIM_W; i <= NAME_RIM_W; ++i)
			if (i * i + j * j <= NAME_RIM_W * NAME_RIM_W + 1 && letter(u + i, v + j)) { *p = NAME_RIM; break; }
	}
}

/* THE over the rest, half its size */
static void name(void) {
	int w[2], h[2];
	uint8_t *part[2] = { line(camp_word(READ_THE), 1, &w[0], &h[0]), line(camp_word(READ_ENDLESS), 2, &w[1], &h[1]) };
	F->w = (w[0] > w[1] ? w[0] : w[1]) + 2 * NAME_MARGIN;
	F->h = h[0] + NAME_GAP + h[1] + 2 * NAME_MARGIN;
	F->name = part[0] && part[1] ? calloc((size_t)F->w * (size_t)F->h, 1) : NULL;
	for (int k = 0, top = NAME_MARGIN; F->name && k < 2; top += h[k++] + NAME_GAP)
		for (int v = 0; v < h[k]; ++v) for (int u = 0; u < w[k]; ++u)
			if (part[k][v * w[k] + u]) F->name[(top + v) * F->w + (F->w - w[k]) / 2 + u] = NAME_LETTER;
	free(part[0]);
	free(part[1]);
	if (F->name) rim();
}

/* The floors, each under the last: the Nest's where he stands on it, then
 * the others over and over */
static void lay(void) {
	int made[AREAS], n = 0, light = 0;
	for (int k = 0; k < AREAS; ++k) if (F->map[k]) { made[n++] = k; light += k < LIGHT_ONES; }
	float deep = 0;
	if (F->map[NEST]) {
		F->floor[F->floors++] = (FallFloor){ F->map[NEST], F->nest_u, F->nest_v, deep, 0 };
		deep += FALL_GAP;
	}
	for (int k = 0; n && F->floors < FLOORS; ++k, deep += FALL_GAP) {
		const NetPicture *map = F->map[made[k < n || light == n ? k % n : light + (k - light) % (n - light)]];
		int u, v;
		net_picture_gap(map, &u, &v);
		F->floor[F->floors++] = (FallFloor){ map, u, v, deep, .045f * (float)k };
	}
}

bool camp_fall_make(void) {
	if (!F) {
		static const Look own;   /* (he looks as MegaMan does, whatever Lan's wears) */
		F = calloc(1, sizeof *F);
		if (F) { name(); F->him = diver_begin(&own); }
		return !F;
	}
	if (F->making == MAPS) return true;
	if (F->him && !diver_step(F->him)) return false;
	NetPicture **map = &F->map[F->making];
	if (!*map) {
		NetPictureOf nest = { NET_PICTURE_INSTALLED, D.group, D.number, 0 };
		bool there = F->making != NEST || camp.place == AT_NEST;
		*map = there ? net_picture_begin(F->making == NEST ? &nest : &under[F->making]) : NULL;
		if (*map && F->making == NEST) {
			F->patch = malloc(2 * HOLE * HOLE * sizeof *F->patch);
			net_picture_at(*map, D.objs.guardian.x, D.objs.guardian.y, &F->nest_u, &F->nest_v);
			if (F->patch) net_picture_break(*map, F->nest_u, F->nest_v, HOLE, F->patch);
		}
		if (*map) return false;
	} else if (!net_picture_step(*map)) return false;
	if (++F->making == MAPS) lay();
	return F->making == MAPS;
}

void camp_fall_drop(void) {
	if (!F) return;
	for (int k = 0; k < MAPS; ++k) net_picture_free(F->map[k]);
	diver_free(F->him);
	free(F->patch);
	free(F->name);
	free(F);
	F = NULL;
}

/* ---- the fall ---- */

/* How deep the eye is, `t` frames in: over the floor that gives way, held
 * there a moment, then faster and faster, some two floors a second at last */
static float deep_at(float t) {
	enum { SLOW = 36, FAST = 290 };
	const float slow = .012f, fast = .058f;
	float k = t < FAST ? t : FAST, more = t - k;
	k = k > SLOW ? (k - SLOW) * (k - SLOW) / (2 * (FAST - SLOW)) : 0;
	return -.42f + slow * t + (fast - slow) * (k + more);
}

bool camp_fall_passes(int t) {
	const float near = -.36f;   /* (its rush is loudest as the eye is through) */
	for (int k = 0; F && k < F->floors; ++k) {
		float was = deep_at((float)t - 1) - F->floor[k].deep, is = deep_at((float)t) - F->floor[k].deep;
		if (was < near && is >= near) return true;
	}
	return false;
}

/* ---- he goes first ---- */

static DiverAt ahead(float t) {
	float near = expf(-t / 50), in = expf(-t / 10);
	DiverAt at = { .x = X + 86 * in + 12 * near * sinf(t * .09f), .y = Y - 74 * in + 7 * near * sinf(t * .13f), .size = 1.9f * near };
	at.pose = t < 7 ? DIVER_LEAPS : t < 15 ? DIVER_TUCKS : (int)t / 9 & 1 ? DIVER_KICKS : DIVER_DIVES;
	at.turn = .3f + 2.75f * smooth(t, 1, 20) + .1f * sinf(t * .19f);
	at.swing = 3 * near * sinf(t * .33f);
	return at;
}

/* The dark about him, so that his light shows on the lightest floor */
static void shade(uint32_t *px, float x, float y, float r, int most) {
	const uint32_t night = colour(4, 10, 40);
	int from = (int)fmaxf(y - r, 0), to = (int)fminf(y + r, EMU_H - 1), l = (int)fmaxf(x - r, 0), e = (int)fminf(x + r, EMU_W - 1);
	for (int j = from; j <= to; ++j) for (int i = l; i <= e; ++i) {
		float dx = ((float)i - x) / r, dy = ((float)j - y) / r, k = 1 - dx * dx - dy * dy;
		if (k > 0) px[j * EMU_W + i] = mix(px[j * EMU_W + i], night, (int)((float)most * k));
	}
}

/* What was the floor over the hole comes apart into its own tiles, the
 * middle of it first, and goes down with him, away from one another, until
 * the dark has them */
static void pieces(uint32_t *px, float t) {
	enum { WIDE = 16, TALL = 8, FALLS = 62 };
	const uint32_t night = colour(8, 12, 46);
	float over = deep_at(t);
	for (int v = 0; v < HOLE; v += TALL) for (int u = 0; u < 2 * HOLE; u += WIDE) {
		unsigned n = (unsigned)(v / TALL * 64 + u / WIDE);
		float x = (float)(u + WIDE / 2 - HOLE), y = (float)(v + TALL / 2 - HOLE / 2), fell = fmaxf(t - (fabsf(x) + 2 * fabsf(y)) * .12f - 6 * chance(n, 1), 0) * (.8f + .4f * chance(n, 2));
		if (fell >= FALLS) continue;
		float lg = over - fell * (.03f + .0004f * fell), size = expf(lg), one = 1 / size, apart = size * (1 + .04f * fell);
		int left = (int)(X + x * apart - WIDE / 2 * size), top = (int)(Y + y * apart - TALL / 2 * size);
		int dark = (int)(220 * smooth(-lg, .5f, 2)), there = (int)(256 * (1 - smooth(fell, FALLS - 22, FALLS)));
		for (int j = 0; j < (int)(TALL * size + 1); ++j) for (int i = 0; i < (int)(WIDE * size + 1); ++i) {
			int a = u + (int)((float)i * one), b = v + (int)((float)j * one);
			uint16_t c = a < 2 * HOLE && b < HOLE ? F->patch[b * 2 * HOLE + a] : 0;
			if (c) dot(px, left + i, top + j, mix(from_555(c), night, dark), there);
		}
	}
}

/* The light he is made of, what comes off him rushing up past the eye, and
 * him: a figure first, then a point, which goes out as the name begins */
static void him(uint32_t *px, float t) {
	enum { LIVES = 34, POINT = 110 };
	const uint32_t cyan = colour(96, 216, 255);
	float there = 1 - smooth(t, NAME_FROM + 4, NAME_FROM + 26);
	DiverAt at = ahead(t);
	if (there <= 0) return;
	shade(px, at.x, at.y, 24 + 40 * at.size, (int)(140 * there * fminf(1, .3f + at.size)));
	glow(px, at.x, at.y, 6 + 34 * at.size, cyan, .8f * there);
	for (int n = (int)t; n > (int)t - LIVES && n > 6; --n) {
		DiverAt was = ahead((float)n);
		float age = t - (float)n, nearer = expf(age / 26), u = was.x - X + (chance((unsigned)n, 5) - .5f) * 22 * was.size, v = was.y - Y + (chance((unsigned)n, 6) - .5f) * 22 * was.size;
		int side = 1 + (int)(was.size * nearer * 1.6f), k = (int)(220 * there * (1 - age / LIVES));
		for (int j = 0; j < side; ++j) for (int i = 0; i < side; ++i) dot(px, (int)(X + u * nearer) + i, (int)(Y + v * nearer) + j, mix(cyan, 0xFFFFFF, (int)(256 * chance((unsigned)n, 7))), k);
	}
	if (t < POINT + 40) {
		for (int k = 4; k > 0; --k) diver_draw(F->him, px, ahead(t - (float)k * .8f), 70 - 12 * k, 190);
		diver_draw(F->him, px, at, 256, (int)(170 * smooth(t, 40, POINT)));
	}
	glow(px, at.x, at.y, 7, cyan, there * smooth(t, POINT - 30, POINT + 20));
}

/* ---- the name ---- */

/* From the light at its top edge down to the endless net's own orange, the
 * title's sign for it */
static uint32_t gold(int kind, int v) {
	if (kind == NAME_RIM) return colour(44, 10, 34);
	if (kind == NAME_LIT) return colour(255, 255, 228);
	int k = v * 256 / F->h;
	return k < 128 ? mix(colour(255, 250, 190), colour(255, 216, 56), k * 2) : mix(colour(255, 216, 56), colour(255, 122, 24), (k - 128) * 2);
}

/* Which of `n` pixels of its own the `k`th of a screen's pixel's two places
 * along or down is in, `at` it, the name's middle at `middle`. (Beside the
 * name: the first of them, which is its margin and as empty.) */
static int read_at(int at, int k, float middle, float one, int n) {
	float u = ((float)at + (k ? .75f : .25f) - middle) * one + (float)n / 2;
	return u >= 0 && (int)u < n ? (int)u : 0;
}

/* `n` of its colours in one, red and blue summed in `rb` and green in `g` */
static uint32_t mean(uint32_t rb, uint32_t g, int n) {
	if (n == 3) return colour((int)(rb & 0xFFFF) / 3, (int)(g >> 8) / 3, (int)(rb >> 16) / 3);
	return (rb >> n / 2 & 0xFF00FF) | (g >> n / 2 & 0xFF00);
}

/* What one row of the screen has of it: the two rows of its own that are
 * read, their colours, and those of a pixel that is one thing all over, as
 * most of a letter's are */
typedef struct { const uint8_t *of[2]; uint32_t ink[2][NAME_RIM + 1], all[NAME_RIM + 1]; } NameRow;

/* The colour of a pixel at an edge of it, `n` of whose four places are its */
static uint32_t name_edge(const NameRow *r, const unsigned kinds[4], int *n) {
	uint32_t rb = 0, g = 0;
	*n = 0;
	for (int k = 0; k < 4; ++k) if (kinds[k]) {
		uint32_t c = r->ink[k >> 1][kinds[k]];
		rb += c & 0xFF00FF;
		g += c & 0xFF00;
		++*n;
	}
	return mean(rb, g, *n);
}

static NameRow name_row(int j, float y, float one, int white) {
	NameRow r;
	for (int k = 0; k < 2; ++k) {
		int v = read_at(j, k, y, one, F->h);
		r.of[k] = F->name + v * F->w;
		for (int kind = NAME_LETTER; kind <= NAME_RIM; ++kind) r.ink[k][kind] = gold(kind, v);
	}
	for (int kind = NAME_LETTER; kind <= NAME_RIM; ++kind) {
		uint32_t a = r.ink[0][kind], b = r.ink[1][kind];
		r.all[kind] = mix(mean(2 * ((a & 0xFF00FF) + (b & 0xFF00FF)), 2 * ((a & 0xFF00) + (b & 0xFF00)), 4), 0xFFFFFF, white);
	}
	return r;
}

/* A pixel of the screen is `one` of its own, read at four places, two of a
 * row of its; its light `white` of 256 on its way there */
static void name_draw(uint32_t *px, float x, float y, float size, int strength, int white) {
	float one = 1 / size, wide = (float)F->w * size / 2, tall = (float)F->h * size / 2;
	int left = (int)fmaxf(x - wide, 0), right = (int)fminf(x + wide + 1, EMU_W), top = (int)fmaxf(y - tall, 0), foot = (int)fminf(y + tall + 1, EMU_H);
	int16_t column[EMU_W][2];
	for (int i = left; i < right; ++i) for (int k = 0; k < 2; ++k) column[i][k] = (int16_t)read_at(i, k, x, one, F->w);
	for (int j = top; j < foot; ++j) {
		const NameRow r = name_row(j, y, one, white);
		uint32_t *to = px + j * EMU_W;
		for (int i = left; i < right; ++i) {
			const int a = column[i][0], b = column[i][1];
			const unsigned p = r.of[0][a], q = r.of[0][b], s = r.of[1][a], t = r.of[1][b];
			if (p == q && p == s && p == t) {
				if (p) to[i] = strength < 256 ? mix(to[i], r.all[p], strength) : r.all[p];
				continue;
			}
			int n;
			uint32_t c = name_edge(&r, (const unsigned[4]){ p, q, s, t }, &n);
			to[i] = mix(to[i], mix(c, 0xFFFFFF, white), strength * n / 4);
		}
	}
}

/* The dark it can be read on, an ember in it, the floors still there at the
 * picture's edge */
static void ground(uint32_t *px, float strength) {
	enum { REACH = 25000, EDGE = 84, MORE = 122 };
	Wash by[MORE + 1];
	for (int k = 0; k <= MORE; ++k) by[k] = wash_of(colour(34, 8, 22), (int)((float)(EDGE + k) * strength));
	for (int j = 0; j < EMU_H; j += GRAIN) for (int i = 0; i < EMU_W; i += GRAIN) {
		int left = REACH - (i - X) * (i - X) - 5 * (j - Y) * (j - Y);
		const Wash w = by[left > 0 ? MORE * left / REACH : 0];
		for (int v = j; v < j + GRAIN; ++v) for (int u = i; u < i + GRAIN; ++u) px[v * EMU_W + u] = washed(px[v * EMU_W + u], w);
	}
}

/* `t` frames of the fall's `len` */
void camp_fall_picture(uint32_t *px, int t, int len) {
	float time = (float)t, deep = smooth(time, 40, 300), goes = (float)(t - (len - NAME_GOES)), comes = smooth(time, NAME_FROM - 30, NAME_HERE - 20);
	int white = (int)(256 * (1 - smooth(time, 3, WHITE_OUT) + smooth(time, (float)(len - WHITE_IN), (float)(len - ALL_WHITE))));
	if (white >= 256) { for (int i = 0; i < EMU_W * EMU_H; ++i) px[i] = 0xFFFFFF; return; }
	net_fall_dark(px, X, Y, (int)(190 * (1 - .75f * deep)));
	if (F) net_fall_floors(px, F->floor, F->floors, deep_at(time), (int)(6 * sinf(time * .043f)), X, Y);
	net_fall_bits(px, X, Y, deep_at(time) * .24f, (int)(130 - 60 * deep));
	if (comes > 0) ground(px, comes);
	if (F && F->patch) pieces(px, time);
	if (F && F->him) him(px, time);
	/* (it flares, and is what the name comes out of) */
	float flares = smooth(time, NAME_FROM - 14, NAME_FROM + 6) * (1 - smooth(time, NAME_FROM + 6, NAME_FROM + 60));
	if (flares > 0) glow(px, X, Y, 10 + 46 * flares, colour(255, 150, 40), .85f * flares);
	if (F && F->name && t > NAME_FROM) {
		float left = 1 - fminf((time - NAME_FROM) / (NAME_HERE - NAME_FROM), 1);
		float size = NAME_HELD * expf(-4.6f * left * left * left + .0007f * (time - NAME_HERE)) * (goes > 0 ? expf(goes * goes * .0024f) : 1);
		name_draw(px, X, Y, size, (int)(256 * smooth(time, NAME_FROM, NAME_FROM + 40)), (int)(256 * smooth(goes, 6, 30)));
	}
	const Wash w = wash_of(0xFFFFFF, white);
	for (int i = 0; white && i < EMU_W * EMU_H; ++i) px[i] = washed(px[i], w);
}
