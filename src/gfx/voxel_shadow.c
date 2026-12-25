/* voxel.h's shadows: what each body and the raised floor keep of the sun
 * from what lies behind them (docs/engine/voxel.md, The shadows). */
#include "voxel.h"

#include <stdlib.h>
#include <string.h>

/* A body is a card as thick as this many of itself, each THICK_STEP half
 * rows of the ground behind the last, its first a few rows behind its
 * feet's lowest: they are drawn from in front */
#define THICK       3
#define THICK_STEP  3
#define FEET        3
/* Fewer pixels than this (a spark, a mote) throw none, nor does what shines by half */
#define SMALL       24
#define SHINES      0.5f
/* How much wider a shadow's edge is with each row of the height it comes from */
#define SOFT_ROW    0.05f
/* How much of a shadow one who stands in it takes: they are the eye's mark */
#define ON_BODY     0.5f
/* A raised slab's thickness in rows, and how much of the sun it keeps */
#define SLAB        8
#define SLAB_KEEPS  0.85f

#define ROOM        (96 * 1024)   /* the shadows' own pixels, all of them */
#define WIDEST      (VOX_SW + VOX_SH)
#define DEEPEST     (VOX_SH + 2)  /* half rows of the ground */

/* A body's shadow on the floor it stands on, the ground seen from above: its
 * pixel (i, r) is column x0 + i and ground row g0 + r, 255 no sun at all */
typedef struct { int id, z, x0, g0, w, h; const uint8_t *px; } Cast;

static struct Shadows {
	Cast cast[VOX_BODIES];
	int n, used;
	uint8_t room[ROOM];
	float half[DEEPEST][WIDEST], line[WIDEST];
	float slab[VOX_N], across[VOX_N];
} *sh;

static inline float unit(float v) { return v < 0 ? 0.0f : v > 1 ? 1.0f : v; }

/* The body's row at height `h` over its floor, thrown `h` heights along the sun's way, added to `out` (its column 0 the body's left) */
static void thrown(const VoxScene *s, const VoxLook *k, int id, float h, float part, float *out) {
	const VoxBody *b = &s->bodies[id];
	int y = (int)((float)(b->gy - b->z) - h);
	if (y < b->y0 || y > b->y1) return;
	float over = k->sun_x * h, more = over - (float)(int)over;
	const uint8_t *row = &s->body[vox_sprite(b->x0, y)], *row2 = &s->body2[vox_sprite(b->x0, y)];
	out += (int)over;
	for (int i = 0; i <= b->x1 - b->x0; ++i) {
		if (row[i] != id && row2[i] != id) continue;
		out[i] += part * (1.0f - more);
		out[i + 1] += part * more;
	}
}

/* `n` values each the mean of those `r` about it */
static void softened(float *v, int n, int r) {
	if (r < 1) return;
	float *line = sh->line, sum = 0, by = 1.0f / (float)(2 * r + 1);
	for (int i = -r; i < n; ++i) {
		if (i + r < n) sum += v[i + r];
		if (i - r - 1 >= 0) sum -= v[i - r - 1];
		if (i >= 0) line[i] = sum * by;
	}
	memcpy(v, line, sizeof *v * (size_t)n);
}

/* Body `id`'s shadow, half a row of the ground at a time, then in whole
 * rows as thick as the body; none where there is no room for it */
static void cast_body(const VoxScene *s, const VoxLook *k, int id) {
	const VoxBody *b = &s->bodies[id];
	float high = (float)(b->gy - b->z - b->y0);
	if (high > k->reach) high = k->reach;
	int soft = (int)(high * SOFT_ROW) + 1, halves = (int)(high * k->sun_g * 2.0f) + 1, wide = b->x1 - b->x0 + 1 + (int)(high * k->sun_x) + 2 + 2 * soft;
	int back = THICK_STEP * (THICK - 1) / 2, rows = back + halves / 2 + 1;
	if (halves > DEEPEST || wide > WIDEST || wide * rows > ROOM - sh->used) return;
	for (int i = 0; i < halves; ++i) {
		float *row = sh->half[i], h = ((float)i + 0.5f) / (2.0f * k->sun_g), step = 0.25f / k->sun_g, left = unit(1.0f - h / k->reach);
		memset(row, 0, sizeof *row * (size_t)wide);
		thrown(s, k, id, h - step * 0.5f, left * 0.5f, row + soft);
		thrown(s, k, id, h + step * 0.5f, left * 0.5f, row + soft);
		softened(row, wide, (int)(h * SOFT_ROW + 0.3f));
	}
	uint8_t *px = sh->room + sh->used;
	for (int r = 0; r < rows; ++r)
		for (int i = 0; i < wide; ++i) {
			float most = 0;
			for (int t = 0; t < THICK; ++t) {
				int at = 2 * (r - back) + THICK_STEP * t;
				float v = 0;
				if (at >= 0 && at < halves) v += sh->half[at][i];
				if (at + 1 >= 0 && at + 1 < halves) v += sh->half[at + 1][i];
				if (v * 0.5f > most) most = v * 0.5f;
			}
			px[r * wide + i] = (uint8_t)(unit(most) * 255.0f + 0.5f);
		}
	sh->used += wide * rows;
	sh->cast[sh->n++] = (Cast){ id, b->z, b->x0 - soft, b->gy - FEET - back, wide, rows, px };
}

/* What the shadow keeps from the ground's (x, g) */
static float kept(const Cast *c, float x, float g) {
	x -= (float)c->x0;
	g -= (float)c->g0;
	int i = (int)x, r = (int)g;
	if (x < 0 || g < 0 || i + 1 >= c->w || r + 1 >= c->h) return 0;
	float fx = x - (float)i, fg = g - (float)r;
	const uint8_t *p = &c->px[r * c->w + i];
	return ((float)p[0] * (1 - fx) * (1 - fg) + (float)p[1] * fx * (1 - fg) + (float)p[c->w] * (1 - fx) * fg + (float)p[c->w + 1] * fx * fg) / 255.0f;
}

typedef struct { const VoxScene *s; const VoxGround *g; const VoxLook *k; float *lost; int top; } Pass;

static inline int most_of(int a, int b) { return a > b ? a : b; }
static inline int least_of(int a, int b) { return a < b ? a : b; }

/* On the map in the frame's rows `from` to `to`. A point `up` over the
 * shadow's floor meets it as far back along the sun's way as it is up. */
static void on_map(const Pass *p, const Cast *c, int from, int to) {
	const VoxScene *s = p->s;
	int up0 = -c->z, up1 = p->top - c->z;
	float a = p->k->sun_x, b = p->k->sun_g;
	int x0 = most_of(0, c->x0 - (int)(a * (float)up1) - 1), x1 = least_of(VOX_W, c->x0 + c->w - (int)(a * (float)up0) + 1);
	int y0 = most_of(from, c->g0 - (int)(b * (float)up1) - p->top - 1), y1 = least_of(to, c->g0 + c->h - (int)(b * (float)up0) + 1);
	for (int y = y0; y < y1; ++y)
		for (int x = x0; x < x1; ++x) {
			int at = vox_at(x, y), i = y * VOX_W + x, up = s->gy[at] - y - c->z;
			/* (what stands in front of who is behind it has none of theirs) */
			if (!s->map[at] || s->body[vox_sprite(x, y)] || (s->bodies[c->id].back && s->front[i])) continue;
			float v;
			if (up) v = kept(c, (float)x + a * (float)up, (float)s->gy[at] + b * (float)up);
			else {
				int cx = x - c->x0, cg = s->gy[at] - c->g0;
				v = cx < 0 || cg < 0 || cx >= c->w || cg >= c->h ? 0 : (float)c->px[cg * c->w + cx] / 255.0f;
			}
			if (v > p->lost[i]) p->lost[i] = v;
		}
}

/* ... and on who stands before the one it is of */
static void on_body(const Pass *p, const Cast *c, int id, int from, int to) {
	const VoxScene *s = p->s;
	const VoxBody *b = &s->bodies[id];
	if (id == c->id || b->gy <= c->g0 + THICK_STEP || b->gy + (int)((float)(b->z - c->z) * p->k->sun_g) >= c->g0 + c->h || b->x0 > c->x0 + c->w || b->x1 + (int)((float)(b->gy - b->y0) * p->k->sun_x) < c->x0)
		return;
	for (int y = most_of(from, b->y0); y < to && y <= b->y1; ++y) {
		float up = (float)(b->gy - y - c->z), over = p->k->sun_x * up, g = (float)b->gy + p->k->sun_g * up;
		for (int x = most_of(0, b->x0); x < VOX_W && x <= b->x1; ++x) {
			if (s->body[vox_sprite(x, y)] != id) continue;
			float v = ON_BODY * kept(c, (float)x + over, g);
			if (v > p->lost[y * VOX_W + x]) p->lost[y * VOX_W + x] = v;
		}
	}
}

static void cast_rows(int from, int to, void *ctx) {
	const Pass *p = ctx;
	memset(p->lost + from * VOX_W, 0, sizeof *p->lost * (size_t)((to - from) * VOX_W));
	for (int n = 0; n < sh->n; ++n) {
		on_map(p, &sh->cast[n], from, to);
		for (int id = 1; id <= p->s->nbodies; ++id) on_body(p, &sh->cast[n], id, from, to);
	}
}

/* ---- the raised floor's ---- */

/* Whether the slab is on the sun's way to the point `h` high over the ground's (x, g) */
static bool under_slab(const Pass *p, int x, int g, float h) {
	int l = VOX_LEVELS - 1;
	for (int d = SLAB; d >= 0; d -= SLAB / 2) {
		float way = (float)(p->g->z[l] - d) - h;
		if (way > 0 && (vox_floor(p->g, x - (int)(p->k->sun_x * way + 0.5f), g - (int)(p->k->sun_g * way + 0.5f)) >> l & 1u)) return true;
	}
	return false;
}

static void slab_rows(int from, int to, void *ctx) {
	const Pass *p = ctx;
	const VoxScene *s = p->s;
	for (int y = from; y < to; ++y)
		for (int x = 0; x < VOX_W; ++x) {
			int at = vox_at(x, y), id = s->body[vox_sprite(x, y)], g = id ? s->bodies[id].gy : s->gy[at];
			bool there = id || (s->map[at] && !s->side[at]);
			sh->slab[y * VOX_W + x] = there && under_slab(p, x, g, (float)(g - y)) ? id ? ON_BODY : 1.0f : 0.0f;
		}
}

/* Its edge spread over the pixels beside it, across then down */
static void slab_across(int from, int to, void *ctx) {
	(void)ctx;
	for (int y = from; y < to; ++y) {
		const float *v = &sh->slab[y * VOX_W];
		for (int x = 0; x < VOX_W; ++x) sh->across[y * VOX_W + x] = (v[x ? x - 1 : 0] + 2.0f * v[x] + v[x + 1 < VOX_W ? x + 1 : x]) * 0.25f;
	}
}

static void slab_down(int from, int to, void *ctx) {
	const Pass *p = ctx;
	for (int y = from; y < to; ++y) {
		const float *v = &sh->across[y * VOX_W], *u = y ? v - VOX_W : v, *d = y + 1 < VOX_H ? v + VOX_W : v;
		for (int x = 0; x < VOX_W; ++x) {
			float dark = (u[x] + 2.0f * v[x] + d[x]) * 0.25f * SLAB_KEEPS;
			if (dark > p->lost[y * VOX_W + x]) p->lost[y * VOX_W + x] = dark;
		}
	}
}

bool voxel_shadows(const VoxScene *s, const VoxGround *g, const VoxLook *k, float lost[VOX_N]) {
	if (!sh) sh = malloc(sizeof *sh);
	if (!sh) return false;
	sh->n = sh->used = 0;
	for (int id = 1; id <= s->nbodies; ++id)
		if (s->bodies[id].n >= SMALL && s->bodies[id].shine < SHINES) cast_body(s, k, id);
	Pass p = { s, g, k, lost, g->known ? g->z[VOX_LEVELS - 1] : 0 };
	voxel_in_bands(cast_rows, VOX_H, &p);
	if (p.top <= 0) return true;
	voxel_in_bands(slab_rows, VOX_H, &p);
	voxel_in_bands(slab_across, VOX_H, &p);
	voxel_in_bands(slab_down, VOX_H, &p);
	return true;
}
