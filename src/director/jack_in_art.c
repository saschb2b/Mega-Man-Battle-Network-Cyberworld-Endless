/* jack_in_art.h. MegaMan and the circuits are cels of Double Team DS's
 * opening, read from the player's cartridge; the blocks, the light and the
 * squares are drawn here. */
#include "jack_in_art.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "cel.h"
#include "look_apply.h"

/* The board of circuits, smaller the farther it lies, and shorter along the
 * way of flight than across it: what goes by that fast is a streak */
enum { SIZES = 4, WIDE = 128, LONG = 64, BOARD = WIDE * LONG * 4 / 3 };
enum { CELL = 8, CELLS_X = CEL_W / CELL, CELLS_Y = CEL_H / CELL, CELLS = CELLS_X * CELLS_Y };
enum { HALF_W = EMU_W / 2, HALF_H = EMU_H / 2, TURN = 1024, A_STEP = 16 };

/* What streaks past fills the picture: a small console draws it by blocks */
#if defined(__PSP__) || defined(CW_HEAP_PSP) || defined(__3DS__) || defined(CW_HEAP_3DS)
enum { GRAIN = 2 };
#else
enum { GRAIN = 1 };
#endif

struct JackArt {
	uint8_t cel[2][CEL_H][CEL_W];       /* he bursts in; his arm goes past */
	uint32_t hue[2][256];
	uint32_t board[BOARD];              /* its sizes one after the other, each half the last both ways */
	uint8_t shade[CELLS];               /* how light each cell of the first cel is, 0 where he is not */
	uint16_t turn[HALF_H][HALF_W];      /* a quarter of the screen: which way from its middle, and how far */
	uint8_t far[HALF_H][HALF_W];
	int rows;                           /* of that quarter, made */
};

static uint32_t from_555(uint16_t c) {
	int r = c & 31, g = c >> 5 & 31, b = c >> 10 & 31;
	return colour(r << 3 | r >> 2, g << 3 | g >> 2, b << 3 | b >> 2);
}

static inline void grain(uint32_t *px, int i, int j, uint32_t c) {
	for (int y = j; y < j + GRAIN; ++y) for (int x = i; x < i + GRAIN; ++x) px[y * EMU_W + x] = c;
}

static unsigned hash(unsigned x) {
	x ^= x >> 15; x *= 0x2C1B3C6Du;
	x ^= x >> 12; x *= 0x297A2D39u;
	return x ^ x >> 15;
}
/* 0 to 1, `k` the which of `n`'s own numbers */
static float chance(unsigned n, unsigned k) { return (float)(hash(n * 8 + k) & 0xFFFF) / 65536; }

/* ---- made once, while Lan throws the plug ---- */

/* The mean of `w` by `h` of the board's pixels from (u, v) */
static uint32_t mean(const uint8_t *px, const uint32_t *hue, int u, int v, int w, int h) {
	uint32_t r = 0, g = 0, b = 0, n = (uint32_t)(w * h);
	for (int j = v; j < v + h; ++j) for (int i = u; i < u + w; ++i) {
		uint32_t c = hue[px[j * CEL_W + i]];
		r += c & 0xFF; g += c >> 8 & 0xFF; b += c >> 16 & 0xFF;
	}
	return colour((int)(r / n), (int)(g / n), (int)(b / n));
}

/* Where the board's size `k` begins */
static int size_at(int k) { return BOARD - (BOARD >> 2 * k); }

static bool make_board(JackArt *a) {
	uint8_t *px = malloc(CEL_W * CEL_BOARD_H);
	uint16_t pal[256];
	uint32_t hue[256];
	bool ok = px && cel_read(CEL_BOARD, px, pal);
	for (int i = 0; ok && i < 256; ++i) hue[i] = from_555(pal[i]);
	for (int k = 0; ok && k < SIZES; ++k) {
		int w = CEL_W / WIDE << k, h = CEL_BOARD_H / LONG << k;
		for (int v = 0; v < LONG >> k; ++v) for (int u = 0; u < WIDE >> k; ++u) a->board[size_at(k) + v * (WIDE >> k) + u] = mean(px, hue, u * w, v * h, w, h);
	}
	free(px);
	return ok;
}

static bool make_cels(JackArt *a, const Look *worn) {
	static const CelId id[2] = { CEL_BURSTS_IN, CEL_ARM_PAST };
	for (int k = 0; k < 2; ++k) {
		uint16_t pal[256];
		if (!cel_read(id[k], a->cel[k][0], pal)) return false;
		look_picture(worn, pal, 256);
		for (int i = 0; i < 256; ++i) a->hue[k][i] = from_555(pal[i]);
	}
	for (int c = 0; c < CELLS; ++c) {
		int sum = 0, his = 0;
		for (int j = 0; j < CELL; ++j) for (int i = 0; i < CELL; ++i) {
			uint8_t p = a->cel[0][c / CELLS_X * CELL + j][c % CELLS_X * CELL + i];
			uint32_t h = a->hue[0][p];
			if (p) { ++his; sum += (int)((h & 0xFF) * 77 + (h >> 8 & 0xFF) * 151 + (h >> 16 & 0xFF) * 28) >> 8; }
		}
		a->shade[c] = (uint8_t)(his > CELL * CELL / 4 ? 1 + sum * 254 / (his * 255) : 0);
	}
	return true;
}

JackArt *jack_art_begin(const Look *worn) {
	JackArt *a = calloc(1, sizeof *a);
	if (a && make_board(a) && make_cels(a, worn)) return a;
	free(a);
	return NULL;
}

bool jack_art_step(JackArt *a) {
	for (int n = 0; n < A_STEP && a->rows < HALF_H; ++n, ++a->rows) for (int i = 0; i < HALF_W; ++i) {
		float x = (float)i + .5f, y = (float)a->rows + .5f;
		a->turn[a->rows][i] = (uint16_t)(atan2f(y, x) * (TURN / 6.2832f));
		a->far[a->rows][i] = (uint8_t)(logf(1 + .5f * sqrtf(x * x + y * y)) * 58);   /* (equal steps are equal times to one who flies there) */
	}
	return a->rows == HALF_H;
}

void jack_art_free(JackArt *a) { free(a); }

/* ---- the ride ---- */

/* The eye: how far it has come, how far aside, and where the end of the way
 * lies in the picture, turned about it */
typedef struct { float went, aside, x, y, cs, sn; } Eye;
#define FOCUS 118.f
#define FLOOR 1.f
#define ROOF 1.35f
#define A_BOARD 3.2f   /* its width and its length */
#define FAR 15.f
#define NEAR .3f

static Eye eye_at(float t) {
	float roll = .30f * sinf(t * .085f + .4f);
	return (Eye){ .30f * t + .0016f * t * t, .55f * sinf(t * .06f), HALF_W + 10 * sinf(t * .07f + 2), 74 + 9 * sinf(t * .09f), cosf(roll), sinf(roll) };
}

/* MegaMan, a point of light: aside and down from the way's middle, and how
 * far ahead: from behind the eye out to the end of the way, and at the last
 * back at it */
static void light_at(float t, float *x, float *y, float *z) {
	float out = smooth(t, 2, 26), back = smooth(t, JACK_RIDE - 13, JACK_RIDE), sway = out * (1 - back);
	*x = (.62f - .56f * out) * (1 - back) + .62f * sinf(t * .21f) * sway;
	*y = (.46f - .34f * out) * (1 - back) + .24f * sinf(t * .29f + 1) * sway;
	*z = .45f + 3.7f * out - 3.8f * back;
}

static void boards(const JackArt *a, uint32_t *px, const Eye *w) {
	enum { FINE = 4, STEPS = 200 * FINE };   /* (by quarters of a pixel from the end of the way) */
	const uint32_t glare = colour(236, 250, 255), haze = colour(70, 170, 255), night = colour(4, 8, 40);
	int white[STEPS], blue[STEPS];
	for (int k = 0; k < STEPS; ++k) {
		white[k] = (int)(256 * expf((float)k * (-.21f / FINE)));
		blue[k] = (int)(230 * expf((float)k * (-.045f / FINE)));
	}
	for (int j = 0; j < EMU_H; j += GRAIN) for (int i = 0; i < EMU_W; i += GRAIN) {
		float dx = (float)i + .5f * GRAIN - w->x, dy = (float)j + .5f * GRAIN - w->y, x = dx * w->cs + dy * w->sn, y = dy * w->cs - dx * w->sn;
		bool down = y > 0;
		float off = down ? y : -y, z = (down ? FLOOR : ROOF) * FOCUS / (off + .01f);
		int k = off > 62 ? 0 : off > 30 ? 1 : off > 14 ? 2 : 3, wide = WIDE >> k, tall = LONG >> k;
		float u = (x * z / FOCUS + w->aside) * ((float)wide / A_BOARD) + 4096, v = (z + w->went) * ((float)tall / A_BOARD);
		int iu = (int)u & (wide - 1), iv = (int)v, part = (int)((v - (float)iv) * 256);
		const uint32_t *b = a->board + size_at(k);
		uint32_t c = mix(b[(iv & (tall - 1)) * wide + iu], b[((iv + 1) & (tall - 1)) * wide + iu], part);
		int d = (int)(off * FINE);
		if (d >= STEPS) d = STEPS - 1;
		c = mix(c, night, down ? 96 : 170);
		grain(px, i, j, mix(mix(c, haze, blue[d]), glare, white[d]));
	}
}

typedef struct { float x, y; } Spot;

static Spot spot(const Eye *w, float x, float y, float z) {
	float u = x * FOCUS / z, v = y * FOCUS / z;
	return (Spot){ w->x + u * w->cs - v * w->sn, w->y + v * w->cs + u * w->sn };
}

/* Four corners, any way round, filled */
static void quad(uint32_t *px, const Spot p[4], uint32_t c, int k) {
	float top = p[0].y, foot = p[0].y;
	for (int i = 1; i < 4; ++i) { top = fminf(top, p[i].y); foot = fmaxf(foot, p[i].y); }
	int from = (int)ceilf(fmaxf(top, 0) - .5f), to = (int)ceilf(fminf(foot, EMU_H) - .5f);
	if (from < 0) from = 0;
	for (int j = from; j < to; ++j) {
		float y = (float)j + .5f, l = 1e9f, r = -1e9f;
		for (int i = 0; i < 4; ++i) {
			Spot a = p[i], b = p[(i + 1) & 3];
			if ((a.y <= y) == (b.y <= y)) continue;
			float x = a.x + (b.x - a.x) * (y - a.y) / (b.y - a.y);
			l = fminf(l, x);
			r = fmaxf(r, x);
		}
		int a = (int)ceilf(fmaxf(l, 0) - .5f), b = (int)ceilf(fminf(r, EMU_W) - .5f);
		for (int i = a < 0 ? 0 : a; i < b; ++i) px[j * EMU_W + i] = mix(px[j * EMU_W + i], c, k);
	}
}

/* A round light about (x, y), white in its middle, `c` at its edge */
static void glow(uint32_t *px, float x, float y, float r, uint32_t c, float strength) {
	int from = (int)fmaxf(y - r, 0), to = (int)fminf(y + r, EMU_H - 1), l = (int)fmaxf(x - r, 0), e = (int)fminf(x + r, EMU_W - 1);
	for (int j = from; j <= to; ++j) for (int i = l; i <= e; ++i) {
		float dx = (float)i - x, dy = (float)j - y, k = 1 - (dx * dx + dy * dy) / (r * r);
		if (k > 0) px[j * EMU_W + i] = mix(px[j * EMU_W + i], mix(c, 0xFFFFFF, (int)(256 * k * k)), (int)(256 * k * k * strength));
	}
}

/* A block of the Net's light in the way: gold in front, dark over and
 * under, the brighter the nearer MegaMan goes by it */
static void block(uint32_t *px, const Eye *w, unsigned n, float z, const float light[3]) {
	static const uint8_t lights[4][2][3] = { { { 255, 220, 56 }, { 176, 98, 30 } }, { { 236, 132, 28 }, { 104, 46, 44 } }, { { 26, 26, 92 }, { 22, 22, 84 } }, { { 228, 66, 72 }, { 84, 30, 84 } } };
	const uint32_t haze = colour(196, 236, 255);
	float wide = .16f + .95f * chance(n, 0) * chance(n, 1), tall = .035f + .05f * chance(n, 2), deep = .2f + 1.1f * chance(n, 3);
	float x = (chance(n, 4) - .5f) * 9 - w->aside, y = -1.1f + 1.95f * chance(n, 5);
	if (fabsf(x) < wide + .55f && fabsf(y) < .42f) y += y < 0 ? -.45f : .45f;   /* (never in the eye) */
	float z0 = fmaxf(z, NEAR), z1 = z + deep, l = x - wide, r = x + wide, u = y - tall, d = y + tall;
	if (z1 < NEAR) return;
	/* (what comes near loses its light and lets the way through: as bright as
	 * it was it would flash as it goes by) */
	int away = (int)(256 * smooth(z, 3, FAR)), k = (int)(256 * smooth(z1, NEAR, 1.9f)), dim = (int)(256 * (1 - smooth(z, .7f, 3.6f)));
	float dx = x - light[0], dy = y - light[1], dz = z - light[2];
	int lit = (int)(200 * expf(-(dx * dx + 2 * dy * dy + .5f * dz * dz)));
	enum { FRONT, SIDE, FLAT, EDGE };
	uint32_t shown[4];
	for (int i = 0; i < 4; ++i) {
		const uint8_t (*c)[3] = lights[i];
		shown[i] = mix(mix(mix(colour(c[0][0], c[0][1], c[0][2]), colour(c[1][0], c[1][1], c[1][2]), dim), 0xFFFFFF, lit), haze, away);
	}
	if (u > 0 || d < 0) {
		float h = u > 0 ? u : d;
		quad(px, (Spot[4]){ spot(w, l, h, z0), spot(w, r, h, z0), spot(w, r, h, z1), spot(w, l, h, z1) }, shown[FLAT], k);
		quad(px, (Spot[4]){ spot(w, l, h, z1 - .1f * deep), spot(w, r, h, z1 - .1f * deep), spot(w, r, h, z1), spot(w, l, h, z1) }, shown[EDGE], k);
	}
	if (l > 0 || r < 0) {
		float s = l > 0 ? l : r;
		quad(px, (Spot[4]){ spot(w, s, u, z0), spot(w, s, d, z0), spot(w, s, d, z1), spot(w, s, u, z1) }, shown[SIDE], k);
	}
	if (z > NEAR) quad(px, (Spot[4]){ spot(w, l, u, z), spot(w, r, u, z), spot(w, r, d, z), spot(w, l, d, z) }, shown[FRONT], k);
}

/* MegaMan's light: where he was in the frames before still glows, and the
 * board under him shines */
static void comet(uint32_t *px, const Eye *w, float t) {
	enum { TAIL = 60 };
	float x, y, z, last_x = -999, last_y = -999;
	light_at(t, &x, &y, &z);
	Spot under = spot(w, x, FLOOR, z);
	glow(px, under.x, under.y, 60 / z, colour(130, 220, 255), .55f);
	for (int k = TAIL; k >= 0; --k) {
		float ago = (float)k * .3f, then = t - ago;
		if (then < 0) continue;
		Eye was = eye_at(then);
		light_at(then, &x, &y, &z);
		z += was.went - w->went;
		x += was.aside - w->aside;
		if (z < .22f) continue;
		Spot p = spot(w, x, y, z);
		float left = 1 - (float)k / (TAIL + 1), r = fminf((.05f + .13f * left) * FOCUS / z, 60);
		if (k && fabsf(p.x - last_x) + fabsf(p.y - last_y) < r * .4f) continue;   /* (no thicker where he turns) */
		last_x = p.x;
		last_y = p.y;
		if (!k) glow(px, p.x, p.y, fminf(.55f * FOCUS / z, 110), colour(104, 176, 255), .8f);
		glow(px, p.x, p.y, k ? r : r * 1.9f, mix(colour(120, 96, 255), colour(255, 176, 240), (int)(256 * left)), .3f + .7f * left);
	}
}

void jack_art_ride(const JackArt *a, uint32_t *px, float t) {
#define APART .11f   /* from a block to the next */
	Eye w = eye_at(t);
	float light[3];
	light_at(t, &light[0], &light[1], &light[2]);
	boards(a, px, &w);
	bool flown = false;
	for (int n = (int)((w.went + FAR) / APART); n >= 0; --n) {
		float z = (float)n * APART - w.went;
		if (z < -1.4f) break;
		if (!flown && z < light[2]) { comet(px, &w, t); flown = true; }
		block(px, &w, (unsigned)n, z, light);
	}
	if (!flown) comet(px, &w, t);
	/* (and at the last he is all the light there is) */
	float all = smooth(t, JACK_RIDE - 9, JACK_RIDE);
	Spot p = spot(&w, light[0], light[1], light[2]);
	if (all > 0) glow(px, p.x + (HALF_W - p.x) * all, p.y + (HALF_H - p.y) * all, 30 + 420 * all, colour(120, 214, 255), 1);
}

/* ---- his body ---- */

/* The light behind him: rays and rings coming on out of its middle */
static void rays(const JackArt *a, uint32_t *px, float t) {
	const uint32_t near = colour(214, 246, 255), mid = colour(50, 134, 246), deep = colour(8, 18, 84);
	uint8_t ray[TURN], ring[256];
	uint32_t base[256];
	for (unsigned k = 0; k < TURN; ++k) ray[k] = (uint8_t)(chance(k >> 2, 1) > .6f ? hash(k >> 2) >> 8 & 255 : 0);
	for (int k = 0; k < 256; ++k) {
		int from = k - (int)(t * 5.5f);
		base[k] = k < 128 ? mix(near, mid, k * 2) : mix(mid, deep, (k - 128) * 2);
		ring[k] = (uint8_t)((from & 63) < 3 ? 150 : (from & 63) < 10 ? 1 : 0);
	}
	int spin = (int)(t * 1.6f);
	for (int j = 0; j < EMU_H; j += GRAIN) {
		int v = j < HALF_H ? HALF_H - 1 - j : j - HALF_H;
		for (int i = 0; i < EMU_W; i += GRAIN) {
			int u = i < HALF_W ? HALF_W - 1 - i : i - HALF_W, turn = a->turn[v][u], far = a->far[v][u];
			turn = i < HALF_W ? (j < HALF_H ? TURN / 2 + turn : TURN / 2 - turn) : (j < HALF_H ? TURN - turn : turn);
			unsigned way = (unsigned)(turn + spin) & (TURN - 1);
			int dash = (far - (int)(t * 9) + ray[way] * 3) & 127, k = ray[way] && dash < 52 ? 60 + dash * 3 : 0;
			uint32_t c = mix(base[far], 0xFFFFFF, k * far >> 8);
			if (ring[far] == 1) k = hash((unsigned)(turn >> 5) * 31 + (unsigned)((far - (int)(t * 5.5f)) >> 6)) & 1 ? 110 : 0;
			else k = ring[far];
			grain(px, i, j, mix(c, colour(190, 240, 255), k));
		}
	}
}

/* Where a cel lies: its pixel (u, v) at (x, y), `size` its pixels', turned */
typedef struct { float u, v, x, y, size, roll; } Lies;

/* The frames of the body: the squares are thrown out of the light, each in
 * its place by LANDED; the colour comes over him, then his arm */
enum { THROWN = 9, LANDED = 6, HUES_FROM = 11, HUES_TO = 20, ARM_FROM = 37 };
#define SLOPE .45f   /* the colour's edge, across for each down */

static float thrown_at(int c) {
	float x = (float)(c % CELLS_X) - 14, y = (float)(c / CELLS_X) - 10;
	return THROWN * (.35f * chance((unsigned)c, 6) + .040f * sqrtf(x * x + y * y));
}

static void squares(const JackArt *a, uint32_t *px, const Lies *l, float t) {
	for (int c = 0; c < CELLS; ++c) {
		float way = (t - thrown_at(c)) / LANDED;
		if (!a->shade[c] || way <= 0 || way >= 1) continue;
		float ease = 1 - (1 - way) * (1 - way), x = l->x + ((float)(c % CELLS_X * CELL) - l->u) * l->size, y = l->y + ((float)(c / CELLS_X * CELL) - l->v) * l->size;
		x = HALF_W + (x - HALF_W) * (.12f + .88f * ease) + 26 * (1 - ease) * sinf((float)c);
		y = HALF_H + (y - HALF_H) * (.12f + .88f * ease) + 26 * (1 - ease) * cosf((float)c * 1.7f);
		int side = (int)(2 + (CELL * l->size - 2) * ease), k = (int)(120 + 136 * way);
		uint32_t face = mix(colour(36, 116, 232), colour(176, 230, 255), a->shade[c]);
		for (int j = 0; j < side; ++j) for (int i = 0; i < side; ++i) dot(px, (int)x + i, (int)y + j, i == 0 || j == 0 ? colour(206, 244, 255) : i == side - 1 || j == side - 1 ? colour(24, 76, 176) : face, k);
	}
}

/* His pixel (u, v) at `t`: a mesh of light until the colour has come */
static uint32_t body_at(const JackArt *a, int which, int u, int v, float t) {
	uint8_t p = a->cel[which][v][u];
	uint32_t c = a->hue[which][p];
	float edge = -40 + (CEL_H + SLOPE * CEL_W + 60) * smooth(t, HUES_FROM, HUES_TO) - ((float)v + SLOPE * (float)u);
	if (which || edge > 12) return c;
	if (edge > 0) return mix(0xFFFFFF, c, (int)(edge * (256 / 12.f)));
	bool line = u % CELL == 0 || v % CELL == 0;
	int light = (int)((c & 0xFF) * 77 + (c >> 8 & 0xFF) * 151 + (c >> 16 & 0xFF) * 28) >> 8;
	uint32_t mesh = line ? colour(196, 250, 255) : mix(colour(14, 60, 168), colour(150, 236, 255), light);
	return edge > -6 ? mix(mesh, 0xFFFFFF, (int)((6 + edge) * 42)) : mesh;
}

static void cel(const JackArt *a, uint32_t *px, int which, const Lies *l, float t) {
	const uint32_t rim = colour(176, 240, 255);
	int cs = (int)(cosf(l->roll) / l->size * 65536), sn = (int)(sinf(l->roll) / l->size * 65536);
	for (int j = 0; j < EMU_H; ++j) {
		float dy = (float)j - l->y;
		int u = (int)(l->u * 65536 - l->x * (float)cs + dy * (float)sn), v = (int)(l->v * 65536 + l->x * (float)sn + dy * (float)cs);
		for (int i = 0; i < EMU_W; ++i, u += cs, v -= sn) {
			int cu = u >> 16, cv = v >> 16;
			if (cu < 1 || cv < 1 || cu >= CEL_W - 1 || cv >= CEL_H - 1) continue;
			const uint8_t *p = &a->cel[which][cv][cu];
			uint32_t *to = &px[j * EMU_W + i];
			int cell = cv / CELL * CELLS_X + cu / CELL;
			if (!which && t < THROWN + LANDED + 6 && t < thrown_at(cell) + LANDED) continue;
			if (*p) *to = body_at(a, which, cu, cv, t);
			else if (p[-1] || p[1] || p[-CEL_W] || p[CEL_W]) *to = mix(*to, rim, 200);
		}
	}
}

void jack_art_body(const JackArt *a, uint32_t *px, float t) {
	rays(a, px, t);
	if (t < ARM_FROM) {
		/* (he comes on all the time, and the air shakes him) */
		float in = smooth(t, 0, 14), on = t / ARM_FROM, shake = t > HUES_FROM ? 1.3f : 0;
		Lies l = { 128 - 6 * on, 96 - 8 * on, HALF_W + 2 - 3 * in + shake * sinf(t * 2.1f), HALF_H + 5 - 5 * in + shake * cosf(t * 2.7f), .98f + .06f * in + .16f * on * on, .05f - .08f * in };
		cel(a, px, 0, &l, t);
		squares(a, px, &l, t);
	} else {
		/* (his arm comes on at the eye until there is nothing else) */
		float on = (t - ARM_FROM) / (JACK_BODY - ARM_FROM), size = 1.2f * expf(1.6f * on * on);
		Lies l = { 122 - 62 * on, 88 - 26 * on, HALF_W, HALF_H, size, -.03f - .16f * on };
		cel(a, px, 1, &l, t);
	}
	float light = 1 - smooth(t, 0, 12);
	if (light > 0) glow(px, HALF_W, HALF_H, 80 + 380 * light, colour(150, 226, 255), light);
}
