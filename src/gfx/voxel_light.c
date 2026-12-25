/* voxel.h's light: each pixel of the scene under the sun
 * (docs/engine/voxel.md, The light). */
#include "voxel.h"

#include <math.h>
#include <stdlib.h>

#define SLAB_THICK   8      /* a slab's body under its top, in rows: what it shades */
#define SUN_STEPS    48
#define BODY_REACH   90.0f  /* how far a sprite's shadow is looked for, in ground rows */
#define BODY_DEEP    3      /* a body's depth: its outline again this many rows behind */
#define FADE_WAY     120.0f /* the way along which a shadow fades to nothing, in steps toward the sun */
#define SOFT         2      /* a shadow's edge: the rows and columns it is spread over, each way */

VoxLook voxel_look_default(void) {
	return (VoxLook){ .sun_x = 0.40f, .sun_g = 0.46f, .sun_h = 0.95f, .ambient = 0.62f, .wall = 0.86f, .bloom = 0.20f,
		.focus = 0.0045f, .sky = 0.80f, .bevel = 0.045f, .debug = 0 };
}

/* What is left of a shadow after `t` steps of its way */
static float left_after(float t) {
	float left = 1.0f - t / FADE_WAY;
	return left < 0.25f ? 0.25f : left;
}

/* How much of the sun the point (x, gy, h) loses to a sprite on its way
 * there: all of it right behind the body, less the farther its shadow
 * has travelled (the sky's light fills a long shadow in) */
static float body_shade(const VoxScene *s, const VoxLook *k, float x, float gy, float h, int self) {
	float most = 0;
	for (int id = 1; id <= s->nbodies; ++id) {
		const VoxBody *b = &s->bodies[id];
		if (id == self || gy >= (float)b->gy || gy < (float)(b->gy - BODY_DEEP + 1) - BODY_REACH) continue;
		/* (where its shadow can reach from this row at all: most of the window is far from every body) */
		float tmax = ((float)b->gy - gy) / k->sun_g, tmin = ((float)b->gy - gy - (float)(BODY_DEEP - 1)) / k->sun_g, sw = k->sun_x * tmax;
		if (tmin < 0) tmin = 0;
		if (x < (float)b->x0 + (sw < 0 ? sw : 0) - 1.0f || x > (float)b->x1 + (sw > 0 ? sw : 0) + 1.0f) continue;
		if (h + k->sun_h * tmin > (float)(b->gy - b->y0 + 1) || h + k->sun_h * tmax < (float)(b->gy - b->y1 - 1)) continue;
		for (int deep = 0; deep < BODY_DEEP; ++deep) {
			float d = (float)(b->gy - deep) - gy;
			if (d <= 0.25f || d > BODY_REACH) continue;
			float t = d / k->sun_g;
			int px = (int)floorf(x - k->sun_x * t + 0.5f), py = (int)floorf((float)b->gy - (h + k->sun_h * t));
			if (px < b->x0 || px > b->x1 || py < b->y0 || py > b->y1 || s->body[vox_sprite(px, py)] != id) continue;
			if (left_after(t) > most) most = left_after(t);
		}
	}
	return most;
}

/* ... and to a raised slab's body or a stair's */
static float floor_shade(const VoxGround *g, const VoxLook *k, float x, float gy, float h) {
	/* (a stair casts on what lies beside it, not on its own steps) */
	bool on_stair = vox_ramp(g, (int)floorf(x + 0.5f), (int)floorf(gy)) != 0;
	for (int l = 1; l < VOX_LEVELS; ++l) {
		if (g->z[l] <= 0 || h >= (float)g->z[l]) continue;
		for (int n = 1; n <= SUN_STEPS; ++n) {
			float t = (float)n, hh = h + k->sun_h * t;
			if (hh >= (float)g->z[l]) break;
			int cx = (int)floorf(x - k->sun_x * t + 0.5f), cg = (int)floorf(gy + k->sun_g * t), ramp = vox_ramp(g, cx, cg) - 1;
			bool slab = hh > (float)(g->z[l] - SLAB_THICK) && (vox_floor(g, cx, cg) >> l & 1u);
			if (slab || (!on_stair && ramp > 2 && hh < (float)(ramp - 2) && hh > (float)(ramp - SLAB_THICK))) return left_after(t);
		}
	}
	return 0;
}

static float shade_at(const VoxScene *s, const VoxGround *g, const VoxLook *k, float x, float gy, float h, int self) {
	float a = body_shade(s, k, x, gy, h, self), b = floor_shade(g, k, x, gy, h);
	return a > b ? a : b;
}

/* The floor a little darker where a body stands on it */
static float contact(const VoxScene *s, int x, float gy) {
	float dark = 0;
	for (int id = 1; id <= s->nbodies; ++id) {
		const VoxBody *b = &s->bodies[id];
		float r = (float)(b->x1 - b->x0 + 1) * 0.55f, dx = (float)x - (float)(b->x0 + b->x1) * 0.5f, dg = 2.0f * (gy - (float)b->gy + 1.0f);
		if (dx >= r || dx <= -r || dg >= r || dg <= -r) continue;
		float d = (dx * dx + dg * dg) / (r * r);
		if (d < 1.0f && 1.0f - d > dark) dark = 1.0f - d;
	}
	return 1.0f - 0.22f * dark * dark;
}

static inline uint32_t byte(float v) {
	int i = (int)(v + 0.5f);
	return i > 255 ? 255u : i < 0 ? 0u : (uint32_t)i;
}

/* `c` in so much light and sun, the veil over it (VoxLook's) left as it is */
static uint32_t shaded(uint32_t c, float light, float sun, uint32_t veil) {
	/* (a shadow is the sky's light: a little blue) */
	float cool = 1.0f - sun, vr = (float)(veil & 0xFF), vg = (float)(veil >> 8 & 0xFF), vb = (float)(veil >> 16 & 0xFF);
	float r = ((float)(c & 0xFF) - vr) * light * (1.0f - 0.05f * cool) + vr, g = ((float)(c >> 8 & 0xFF) - vg) * light * (1.0f - 0.02f * cool) + vg;
	float b = ((float)(c >> 16 & 0xFF) - vb) * light * (1.0f + 0.05f * cool) + vb;
	return 0xFF000000u | byte(b) << 16 | byte(g) << 8 | byte(r);
}

static const uint32_t kinds[3] = { 0xFF4D1F1Au, 0xFF59D940u, 0xFF2673E6u };

typedef struct { const VoxScene *s; const VoxGround *g; const VoxLook *k; uint32_t *map; VoxSpan sp; } Light;

/* The window's shadow, each pixel's share of the sun lost, and its spread */
static float *lost, *spread;

static void lost_rows(int from, int to, void *ctx) {
	const Light *c = ctx;
	const VoxScene *s = c->s;
	for (int j = c->sp.y0 + from; j < c->sp.y0 + to; ++j)
		for (int i = c->sp.x0; i < c->sp.x1; ++i) {
			int at = j * VOX_WW + i, kind = s->kind[at];
			lost[at] = 0;
			if (!s->map[at] || kind == VOX_SKY || c->k->debug) continue;
			float h = (float)(s->gy[at] - (j - VOX_UP));
			lost[at] = shade_at(s, c->g, c->k, (float)(i - VOX_LEFT), (float)s->gy[at] + (kind == VOX_TOP ? 0.5f : 0.0f), h + 0.5f, 0);
		}
}

/* A shadow's soft edge: each pixel the mean of those about it, across
 * then down (the span's edge held at its last). The rows' middles summed
 * straight, the edges apart, and down five rows at a time: clamped at
 * every look, the two passes took a quarter millisecond. */
static float soft_tap(const float *row, int i, VoxSpan sp) { return row[i < sp.x0 ? sp.x0 : i >= sp.x1 ? sp.x1 - 1 : i]; }

static void soften_across(int from, int to, void *ctx) {
	VoxSpan sp = ((const Light *)ctx)->sp;
	float norm = 1.0f / (float)(2 * SOFT + 1);
	for (int j = sp.y0 + from; j < sp.y0 + to; ++j) {
		const float *row = &lost[j * VOX_WW];
		float *out = &spread[j * VOX_WW];
		for (int i = sp.x0; i < sp.x1; ++i) {
			if (i == sp.x0 + SOFT && sp.x1 - sp.x0 > 2 * SOFT) {
				for (; i < sp.x1 - SOFT; ++i) out[i] = (row[i - 2] + row[i - 1] + row[i] + row[i + 1] + row[i + 2]) * norm;
				if (i >= sp.x1) break;
			}
			float sum = 0;
			for (int d = -SOFT; d <= SOFT; ++d) sum += soft_tap(row, i + d, sp);
			out[i] = sum * norm;
		}
	}
}

static void soften_down(int from, int to, void *ctx) {
	VoxSpan sp = ((const Light *)ctx)->sp;
	float norm = 1.0f / (float)(2 * SOFT + 1);
	for (int j = sp.y0 + from; j < sp.y0 + to; ++j) {
		const float *r[2 * SOFT + 1];
		for (int d = -SOFT; d <= SOFT; ++d) r[d + SOFT] = &spread[(j + d < sp.y0 ? sp.y0 : j + d >= sp.y1 ? sp.y1 - 1 : j + d) * VOX_WW];
		float *out = &lost[j * VOX_WW];
		for (int i = sp.x0; i < sp.x1; ++i) out[i] = (r[0][i] + r[1][i] + r[2][i] + r[3][i] + r[4][i]) * norm;
	}
}

static void light_rows(int from, int to, void *ctx) {
	const Light *c = ctx;
	const VoxScene *s = c->s;
	const VoxLook *k = c->k;
	for (int j = c->sp.y0 + from; j < c->sp.y0 + to; ++j)
		for (int i = c->sp.x0; i < c->sp.x1; ++i) {
			int at = j * VOX_WW + i, kind = s->kind[at], x = i - VOX_LEFT, y = j - VOX_UP;
			uint32_t px = s->map[at];
			if (!px || kind == VOX_SKY) { c->map[at] = k->debug && px ? kinds[0] : px; continue; }
			if (k->debug) { c->map[at] = shaded(kinds[kind], (float)(0.4 + 0.6 * ((px & 0xFF) + (px >> 8 & 0xFF)) / 510.0), 1.0f, 0); continue; }
			float h = (float)(s->gy[at] - y), face = 1.0f, sun = 1.0f - lost[at];
			if (kind == VOX_TOP) {
				face = contact(s, x, (float)s->gy[at]);
				/* (the edge that catches the light) */
				if (j + 1 < c->sp.y1 && s->map[at + VOX_WW] && s->kind[at + VOX_WW] == VOX_WALL) face *= 1.10f;
			} else {
				/* (a side: less of the sun, and less of the sky's light the deeper under its edge) */
				float under = h < 0 ? -h : 0;
				sun *= 0.9f;
				face = k->wall * (1.0f - 0.011f * (under > 30.0f ? 30.0f : under));
			}
			c->map[at] = shaded(px, face * (k->ambient + (1.0f - k->ambient) * sun), sun, k->veil);
		}
}

void voxel_light(const VoxScene *s, const VoxGround *g, const VoxLook *k, uint32_t *map, uint32_t *sprite) {
	if (!lost) {
		lost = malloc(sizeof *lost * VOX_WN * 2);
		if (!lost) return;
		spread = lost + VOX_WN;
	}
	Light light = { s, g, k, map, vox_span(s) };
	int rows = light.sp.y1 - light.sp.y0;
	voxel_in_bands(lost_rows, rows, &light);
	voxel_in_bands(soften_across, rows, &light);
	voxel_in_bands(soften_down, rows, &light);
	voxel_in_bands(light_rows, rows, &light);
	for (int i = 0; i < VOX_SN; ++i) {
		uint32_t c = s->sprite[i];
		if (!c) { sprite[i] = 0; continue; }
		if (k->debug) { sprite[i] = 0xFF40E6F2u; continue; }
		const VoxBody *b = &s->bodies[s->body[i]];
		float sun = 1.0f - shade_at(s, g, k, (float)(i % VOX_W), (float)b->gy, (float)(b->gy - (i / VOX_W - GBA_OVER)) + 0.5f, s->body[i]);
		/* (one who stands in a shadow keeps more of its light than the floor: it is the eye's mark) */
		sprite[i] = shaded(c, 0.80f + 0.20f * sun, sun, k->veil);
	}
}
