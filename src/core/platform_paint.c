/* platform_paint.h. Every step rounds down where SDL's own does
 * (SDL_blit_slow.c, SDL_stretch.c), in 255ths where it multiplies or
 * blends and 128ths where it smooths, so the picture is the same one (a
 * pixel smoothed both ways may be a 255th darker: SDL rounds it once). */
#include "platform_paint.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

/* ---- a row's loops: plain ones over bytes, each output apart from its
 * inputs, which the compiler makes 16 or 32 at a time (the Makefile's -O3),
 * and three times as slowly where a step leaves 16 bits ---- */

/* `v` times `f`, in 255ths */
static inline uint8_t times(uint8_t v, uint8_t f) {
	uint16_t p = (uint16_t)(v * f);
	return (uint8_t)(p / 255);
}
/* `m` 128ths of `b` in `a` */
static inline uint8_t mixed(uint8_t a, uint8_t b, uint8_t m) {
	uint8_t rest = (uint8_t)(128 - m);
	uint16_t sum = (uint16_t)(a * rest + b * m);
	sum = (uint16_t)(sum >> 7);
	return (uint8_t)sum;
}

static void fill(uint32_t *px, uint32_t colour, int n) {
	for (int x = 0; x < n; ++x) px[x] = colour;
}

static void copy_with(uint32_t *restrict out, const uint32_t *restrict in, uint32_t bits, int n) {
	for (int x = 0; x < n; ++x) out[x] = in[x] | bits;
}

static void pick(uint32_t *restrict out, const uint32_t *restrict row, const int *restrict at, int n) {
	for (int x = 0; x < n; ++x) out[x] = row[at[x]];
}

/* `b` in `a`, each byte by its own part `m`, or all by one */
static void mix_each(uint8_t *restrict out, const uint8_t *restrict a, const uint8_t *restrict b, const uint8_t *restrict m, int n) {
	for (int i = 0; i < n; ++i) out[i] = mixed(a[i], b[i], m[i]);
}
static void mix_all(uint8_t *restrict out, const uint8_t *restrict a, const uint8_t *restrict b, uint8_t m, int n) {
	for (int i = 0; i < n; ++i) out[i] = mixed(a[i], b[i], m);
}

/* Each pixel's alpha in all of its bytes, and `top` over `under` by it */
static void alphas(uint32_t *restrict out, const uint32_t *restrict px, int shift, int n) {
	for (int x = 0; x < n; ++x) {
		uint32_t a = px[x] >> shift & 0xFFu;
		out[x] = a | a << 8 | a << 16 | a << 24;
	}
}
static void lay(uint8_t *restrict out, const uint8_t *restrict top, const uint8_t *restrict alpha, const uint8_t *restrict under, int n) {
	for (int i = 0; i < n; ++i) out[i] = (uint8_t)(times(top[i], alpha[i]) + times(under[i], (uint8_t)~alpha[i]));
}

/* lcd3x: each colour times its column's factor, then the row's */
static void shade(uint8_t *restrict out, const uint8_t *restrict in, const uint8_t *restrict columns, uint8_t row, int n) {
	for (int i = 0; i < n; ++i) out[i] = times(times(in[i], columns[i]), row);
}

/* ---- a layer's rows across the window ---- */

/* The `i`-th of `n` pixels across a picture `size` wide: its pixel `at`,
 * and `mix` 128ths of the `next`. Smoothed, SDL_SoftStretchLinear's steps,
 * 16 bits after the point, over the picture `smooth` times as wide */
typedef struct { int at, next, mix; } Tap;
static Tap tap(int i, int n, int size, int smooth) {
	if (!smooth) return (Tap){ i * size / n, i * size / n, 0 };
	int wide = size * smooth;
	int64_t step = ((int64_t)wide << 16) / n, p = ((step * 0x8000 + 0x8000) >> 16) - 0x8000 + i * step;
	int k = p < 0 ? 0 : (int)(p >> 16);
	if (k > wide - 2) return (Tap){ size - 1, size - 1, 0 };
	Tap t = { k / smooth, (k + 1) / smooth, p < 0 ? 0 : (int)(p >> 9 & 127) };
	if (t.at == t.next) t.mix = 0;
	return t;
}

/* For each of the n columns from the window's `left`: the picture's column
 * it shows, the one after, and how much of that (in each byte); the two
 * rows of the picture last asked for, made as wide as the window; and what
 * the window's last row showed, `fresh` where that was not the row's
 * before it (a scale shows most rows several times) */
typedef struct {
	const PaintLayer *of;
	int left, n;
	int *at, *next;
	uint32_t *mix, *wide[2], *row;
	int held[2];
	Tap last;
	const uint32_t *shown;
	bool fresh;
} Lay;

/* Room for them, for a window as wide as the widest yet, and for a row of
 * the picture under the canvas, the two laid together, the canvas's alpha
 * and one to spare */
static struct {
	int n;
	int *columns;
	uint32_t *rows, *under, *laid, *alpha, *spare;
} room;
enum { LAY_COLUMNS = 2, LAY_ROWS = 4 };

static bool room_for(int n) {
	if (n <= room.n) return true;
	free(room.columns);
	free(room.rows);
	room.n = 0;
	room.columns = malloc((size_t)n * 2 * LAY_COLUMNS * sizeof *room.columns);
	room.rows = malloc((size_t)n * (2 * LAY_ROWS + 4) * sizeof *room.rows);
	if (!room.columns || !room.rows) return false;
	room.under = room.rows + (size_t)n * 2 * LAY_ROWS;
	room.laid = room.under + n;
	room.alpha = room.laid + n;
	room.spare = room.alpha + n;
	room.n = n;
	return true;
}

/* The `k`-th layer set on the window: false where none of it shows */
static bool lay_set(Lay *l, const PaintLayer *of, const PaintWindow *win, int k) {
	int right = of->x + of->across < win->w ? of->x + of->across : win->w;
	*l = (Lay){ .of = of, .left = of->x > 0 ? of->x : 0, .held = { -1, -1 }, .last = { -2, -2, 0 } };
	l->n = right - l->left;
	if (l->n <= 0 || of->down <= 0) return false;
	l->at = room.columns + (size_t)room.n * LAY_COLUMNS * (size_t)k;
	l->next = l->at + room.n;
	l->mix = room.rows + (size_t)room.n * LAY_ROWS * (size_t)k;
	l->wide[0] = l->mix + room.n;
	l->wide[1] = l->wide[0] + room.n;
	l->row = l->wide[1] + room.n;
	for (int x = 0; x < l->n; ++x) {
		Tap t = tap(l->left - of->x + x, of->across, of->w, of->smooth_x);
		l->at[x] = t.at;
		l->next[x] = t.next;
		l->mix[x] = (uint32_t)t.mix * 0x01010101u;
	}
	return true;
}

/* The picture's row `k`, as wide as the window */
static const uint32_t *wide_row(Lay *l, int k) {
	uint32_t *out = l->wide[k & 1];
	if (l->held[k & 1] == k) return out;
	l->held[k & 1] = k;
	const uint32_t *row = l->of->px + (size_t)k * (size_t)l->of->w;
	if (!l->of->smooth_x) { pick(out, row, l->at, l->n); return out; }
	pick(l->row, row, l->at, l->n);
	pick(room.spare, row, l->next, l->n);
	mix_each((uint8_t *)out, (const uint8_t *)l->row, (const uint8_t *)room.spare, (const uint8_t *)l->mix, l->n * 4);
	return out;
}

/* What the layer shows on the window's row `y`, from its column `left`;
 * NULL above and below it */
static const uint32_t *lay_row(Lay *l, int y) {
	int r = y - l->of->y;
	Tap t = r < 0 || r >= l->of->down ? (Tap){ -1, -1, 0 } : tap(r, l->of->down, l->of->h, l->of->smooth_y);
	l->fresh = t.at != l->last.at || t.mix != l->last.mix;
	if (!l->fresh) return l->shown;
	l->last = t;
	l->shown = t.at < 0 ? NULL : wide_row(l, t.at);
	if (!t.mix) return l->shown;
	const uint32_t *next = wide_row(l, t.next);
	mix_all((uint8_t *)l->row, (const uint8_t *)l->shown, (const uint8_t *)next, (uint8_t)t.mix, l->n * 4);
	return l->shown = l->row;
}

/* The canvas's row over the picture under it, within the canvas, in
 * room.laid */
static void lay_over(const Lay *c, const Lay *u, int alpha, uint32_t opaque) {
	int from = u->left > c->left ? u->left : c->left, to = u->left + u->n < c->left + c->n ? u->left + u->n : c->left + c->n;
	if (u->fresh && to > from) {
		if (u->shown) memcpy(room.under + (from - c->left), u->shown + (from - u->left), (size_t)(to - from) * sizeof *room.under);
		else fill(room.under + (from - c->left), opaque, to - from);
	}
	if (c->fresh) alphas(room.alpha, c->shown, alpha, c->n);
	lay((uint8_t *)room.laid, (const uint8_t *)c->shown, (const uint8_t *)room.alpha, (const uint8_t *)room.under, c->n * 4);
}

void platform_paint(const PaintWindow *win, const PaintLayer *under, const PaintLayer *canvas, const PaintGrid *grid) {
	const uint32_t opaque = 0xFFu << win->alpha;
	Lay c, u;
	if (!room_for(win->w) || !lay_set(&c, canvas, win, 0)) return;
	if (under && !lay_set(&u, under, win, 1)) under = NULL;
	if (under) fill(room.under, opaque, c.n);
	for (int y = 0; y < win->h; ++y) {
		uint32_t *line = win->px + (size_t)y * (size_t)win->pitch, *out = line + c.left;
		const uint32_t *row = lay_row(&c, y);
		if (!row) { fill(line, opaque, win->w); continue; }
		fill(line, opaque, c.left);
		fill(out + c.n, opaque, win->w - c.left - c.n);
		if (under) {
			lay_row(&u, y);
			if (c.fresh || u.fresh) lay_over(&c, &u, win->alpha, opaque);
			row = room.laid;
		}
		if (grid) {
			shade((uint8_t *)room.spare, (const uint8_t *)row, (const uint8_t *)(grid->columns + (c.left - canvas->x)), grid->rows[y - canvas->y], c.n * 4);
			row = room.spare;
		}
		copy_with(out, row, opaque, c.n);
	}
}
