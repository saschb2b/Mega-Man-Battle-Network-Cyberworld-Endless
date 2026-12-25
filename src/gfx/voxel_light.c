/* voxel.h's light: each pixel of the frame under the sun, the lamps and
 * the sky (docs/engine/voxel.md, The light). */
#include "voxel.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

/* So many rows of sky under the map (or over it) are a hole in a grating,
 * so many its edge over the void; between them, where two platforms meet,
 * it is one in part */
#define VOID_HOLE  3
#define VOID_ALL   14
/* A platform's side: its last rows over the void, this many at the most and
 * none of the floor's, which falls away from the light toward the edge (an
 * area's art goes on past its floor by some rows, and nothing tells the one
 * from the other: all of it as dark, a line ran along the tops) */
#define SIDE_MOST  14
/* How far under a pixel its edge is looked for, and how far beside it for
 * the way it faces; how much deeper than those there an edge is of
 * something that hangs under the platform, not its own */
#define EDGE_MOST  28
#define BESIDE     5
#define HANGS      3
/* ... and how much of its dark a colour's full channel is spared: a yellow
 * side goes to orange, not to olive (a plain product leaves its hue, which
 * looks greyer the darker it is) */
#define FULL_KEEPS 0.45f
/* What the outline's light adds to a dark body, and how much of a lamp's reaches one who stands in it */
#define RIM_WHITE  18.0f
#define ON_BODY    0.7f
/* How much of a colour's light past white goes to its neighbours: the hue is kept, not all of the light */
#define TINTS      0.70f

VoxLook voxel_look_default(void) {
	return (VoxLook){ .sun_x = 0.56f, .sun_g = 0.34f, .reach = 95.0f, .sun = { 1.03f, 1.02f, 0.99f }, .shade = { 0.58f, 0.62f, 0.74f },
		.contact = 0.42f, .under = { 0.10f, 0.28f, 0.48f }, .edge = 0.10f, .rim = 0.45f, .key = 0.08f, .warm = 0.04f, .lamp = 0.9f, .glow = 0.85f, .sky = 1.0f, .white = 0xFFFFFFu };
}

static inline float unit(float v) { return v < 0 ? 0.0f : v > 1 ? 1.0f : v; }

/* What a frame's light is worked out in (made with the first) */
static struct Light {
	float lost[VOX_N], blob[VOX_N], tone[VOX_N];   /* the sun lost; the blobs; how much lighter or darker a pixel is by the way it faces */
	int16_t low[VOX_WN];              /* the row of the platform's last pixel under this one (-1: not within reach) */
	uint16_t sky[2][3 * VOX_WN];      /* the sky's light, its colours squared */
} *w;

/* A fade of BN6's to white over a colour, and what it leaves of any light under it */
typedef struct { float over[3], left[3]; } Veil;

/* (`veil` the bodies', `field` the map's and the sky's) */
typedef struct { VoxScene *s; const VoxGround *g; const VoxLook *k; const VoxLamps *lamps; VoxPicture *out; Veil veil, field; } Pass;

/* ---- the map's edges ---- */

/* Whether the layer's floor is at the map's pixel (else its rim is, a platform's side, or scenery) */
static bool on_floor(const Pass *p, int x, int y) {
	if (y < -VOX_UP) return false;
	int gy = p->s->gy[vox_at(x, y)];
	return gy != y || (vox_floor(p->g, x, y) & 1u) || vox_ramp(p->g, x, y);
}

/* How much of an edge so many rows of sky make */
static inline float void_part(int rows) { return unit((float)(rows - VOID_HOLE) / (float)(VOID_ALL - VOID_HOLE)); }

/* Each column's edges over the void, from below: `low` (what is under the
 * window is taken for more of the same) */
static void low_cols(int from, int to, void *ctx) {
	const VoxScene *s = ((const Pass *)ctx)->s;
	for (int i = from; i < to; ++i)
		for (int j = VOX_WH - 1, sky = VOID_ALL, last = -1; j >= 0; --j) {
			int at = j * VOX_WW + i;
			w->low[at] = -1;
			if (!s->map[at]) { ++sky; continue; }
			if (sky > VOID_HOLE) last = j;
			sky = 0;
			if (last >= 0 && last - j < EDGE_MOST) w->low[at] = (int16_t)last;
		}
}

/* The edge's row so many columns beside column i, asked for at row `at` (-1 none) */
static inline int beside(int i, int at, int by) { return i + by < 0 || i + by >= VOX_WW ? -1 : w->low[at * VOX_WW + i + by]; }

/* The way the edge at (i, here) faces, from its rows `by` columns to either
 * side: 0 to the left, 1 to the front, 2 to the right */
static float facing(int i, int at, int here, int by) {
	int l = beside(i, at, -by), r = beside(i, at, by);
	if (l < 0) l = r < 0 ? here : 2 * here - r;
	if (r < 0) r = 2 * here - l;
	/* (1 down to the right, which faces left; -1 the other way) */
	float down = (float)(r - l) / (float)by;
	return 1.0f - (down > 1 ? 1.0f : down < -1 ? -1.0f : down);
}

/* The side whose last pixel is the window's (i, last): the row it ends at,
 * and how dark it is there by the way it faces and by the void under it */
typedef struct { int last; float dark; } Side;

static Side side_of(const Pass *p, int i, int last) {
	const float *under = p->k->under;
	int at = last < SIDE_MOST / 2 ? 0 : last - SIDE_MOST / 2, here = last, rows = 0, l = beside(i, at, -BESIDE), r = beside(i, at, BESIDE);
	if (l >= 0 && r >= 0 && here - (l + r) / 2 > HANGS) here = (l + r) / 2;
	/* (a mean over nearer and farther columns: by one distance alone, what hangs from the edge left a band as dark beside it) */
	float face = 0;
	for (int by = BESIDE - 2; by <= BESIDE + 4; ++by) face += facing(i, at, here, by) / 7.0f;
	while (rows < VOID_ALL && last + rows + 1 < VOX_WH && !p->s->map[(last + rows + 1) * VOX_WW + i]) ++rows;
	if (last + rows + 1 >= VOX_WH) rows = VOID_ALL;
	return (Side){ here, void_part(rows) * (face < 1 ? under[0] + (under[1] - under[0]) * face : under[1] + (under[2] - under[1]) * (face - 1)) };
}

/* A column's sides and edges: `tone` */
static void tone_cols(int from, int to, void *ctx) {
	const Pass *p = ctx;
	const VoxScene *s = p->s;
	for (int x = from; x < to; ++x) {
		int sky = VOID_ALL, top = 0, low = -1;
		Side side = { 0, 0 };
		for (int y = -VOX_UP; y < 0; ++y) sky = s->map[vox_at(x, y)] ? 0 : sky + 1;
		for (int y = 0; y < VOX_H; ++y) {
			int at = vox_at(x, y);
			float *tone = &w->tone[y * VOX_W + x];
			*tone = 0;
			if (!s->map[at]) { ++sky; continue; }
			if (sky) *tone += p->k->edge * void_part(sky);
			sky = 0;
			if (s->side[at]) { *tone -= p->k->under[1]; continue; }
			if (w->low[at] < 0) continue;
			/* (this edge's side, once: up from its last row to the last of the floor's) */
			if (low != w->low[at]) {
				low = w->low[at];
				side = side_of(p, x + VOX_LEFT, low);
				side.last -= VOX_UP;
				for (top = side.last; side.last - top < SIDE_MOST && !(p->g->known && on_floor(p, x, top)); --top) {}
			}
			if (y <= top || y > side.last) continue;
			float deep = (float)(y - top) / (float)(side.last - top);
			*tone -= side.dark * deep * sqrtf(deep);
		}
	}
}

/* ---- the blobs ---- */

/* BN6's blobs, their edge spread over a pixel each way */
static void blob_rows(int from, int to, void *ctx) {
	const uint8_t *b = ((const Pass *)ctx)->s->blob;
	for (int y = from; y < to; ++y)
		for (int x = 0; x < VOX_W; ++x) {
			int sum = 0;
			for (int k = 0; k < 9; ++k) {
				int bx = x + k % 3 - 1, by = y + k / 3 - 1;
				if (bx >= 0 && by >= 0 && bx < VOX_W && by < VOX_H) sum += b[by * VOX_W + bx] * (k == 4 ? 4 : k & 1 ? 2 : 1);
			}
			w->blob[y * VOX_W + x] = (float)sum / 16.0f;
		}
}

/* ---- the picture ---- */

static Veil veil_of(uint32_t c) {
	Veil v;
	for (int i = 0; i < 3; ++i) {
		v.over[i] = (float)(c >> (8 * i) & 0xFF);
		v.left[i] = 1.0f - v.over[i] / 255.0f;
	}
	return v;
}

/* What lies over the map and the sky: the fade over everything, or a flash
 * over them alone, by the darkest of their pixels where all are next to
 * white (Beast Out's whitens their palettes, and whoever stands there stays
 * as they are). Any other scene has a dark pixel soon. */
static uint32_t over_field(const VoxScene *s, const VoxLook *k) {
	uint32_t least = k->white;
	for (int i = 0; i < VOX_N && !k->veil; ++i) {
		int at = vox_at(i % VOX_W, i / VOX_W);
		uint32_t c = s->map[at] ? s->map[at] : s->sky[at];
		for (int b = 0; b < 24; b += 8) {
			uint32_t v = c >> b & 0xFF;
			if (4 * v < 3 * (k->white >> b & 0xFF)) return 0;
			if (v < (least >> b & 0xFF)) least = (least & ~(0xFFu << b)) | v << b;
		}
	}
	return k->veil ? k->veil : least;
}

static inline void seen(const Veil *v, uint32_t px, float c[3]) {
	c[0] = (float)(px & 0xFF) - v->over[0];
	c[1] = (float)(px >> 8 & 0xFF) - v->over[1];
	c[2] = (float)(px >> 16 & 0xFF) - v->over[2];
}

/* The colour as it shows, the veil over it: light past white goes over to its other channels in part, so that a white floor by a lamp takes its hue */
static inline uint32_t shown(const Veil *v, float r, float g, float b) {
	float hi = r > g ? r : g;
	if (b > hi) hi = b;
	if (hi > 255.0f) {
		float by = 1.0f - TINTS * (1.0f - 255.0f / hi);
		r *= by; g *= by; b *= by;
	}
	r += v->over[0]; g += v->over[1]; b += v->over[2];
	uint32_t ir = r > 255.0f ? 255u : r < 0 ? 0u : (uint32_t)(r + 0.5f), ig = g > 255.0f ? 255u : g < 0 ? 0u : (uint32_t)(g + 0.5f), ib = b > 255.0f ? 255u : b < 0 ? 0u : (uint32_t)(b + 0.5f);
	return 0xFF000000u | ib << 16 | ig << 8 | ir;
}

/* Whether body `id` ends at its neighbour `o`: nobody, or who stands farther back */
static inline bool ends(const VoxScene *s, int id, int o) { return s->body[o] != id && (!s->body[o] || s->bodies[s->body[o]].gy < s->bodies[id].gy - 1); }

/* A body's pixel at the way it faces: inside its outline, which stays as
 * dark as it is drawn, the ones toward the sun catch it and those away
 * from it fall a little behind */
static float rimmed(const Pass *p, int id, int x, int si) {
	const VoxScene *s = p->s;
	bool r1 = x + 1 < VOX_W, r2 = x + 2 < VOX_W;
	if (ends(s, id, si - 1) || ends(s, id, si - VOX_SW) || (r1 && ends(s, id, si + 1)) || ends(s, id, si + VOX_SW)) return 1.0f;
	bool l = ends(s, id, si - 2), u = ends(s, id, si - 2 * VOX_SW);
	if (l || u) return 1.0f + p->k->rim * (l && u ? 1.0f : l ? 0.8f : 0.7f);
	return (r2 && ends(s, id, si + 2)) || ends(s, id, si + 2 * VOX_SW) ? 1.0f - 0.4f * p->k->rim : 1.0f;
}

static uint32_t body_pixel(const Pass *p, int x, int y, const float key[3]) {
	const VoxScene *s = p->s;
	int si = vox_sprite(x, y), id = s->body[si];
	const VoxBody *b = &s->bodies[id];
	float c[3], lamp[3], dark = w->lost[y * VOX_W + x];
	seen(&p->veil, s->sprite[si], c);
	/* (what shines is a light itself, and a blended one BN6's) */
	if (!id || b->shine >= 0.5f) return shown(&p->veil, c[0], c[1], c[2]);
	float rim = rimmed(p, id, x, si), more = rim > 1 ? (rim - 1) * RIM_WHITE : 0;
	voxel_lamp_at(p->lamps, (float)x, (float)b->gy, lamp);
	for (int i = 0; i < 3; ++i) c[i] = c[i] * (key[i] * rim * (1.0f - dark + p->k->shade[i] * dark) + p->k->lamp * ON_BODY * lamp[i]) + more * p->k->sun[i] * p->veil.left[i];
	return shown(&p->veil, c[0], c[1], c[2]);
}

static uint32_t map_pixel(const Pass *p, int x, int y, const float key[3]) {
	const VoxScene *s = p->s;
	int i = y * VOX_W + x, at = vox_at(x, y);
	float c[3], lamp[3], dark = w->lost[i], face = w->tone[i], tone = 1.0f - p->k->contact * w->blob[i];
	seen(&p->field, s->map[at], c);
	voxel_lamp_at(p->lamps, (float)x, (float)s->gy[at], lamp);
	for (int k = 0; k < 3; ++k) {
		float turned = 1.0f + (face < 0 ? face * (1.0f - FULL_KEEPS * c[k] / 255.0f) : face);
		c[k] *= key[k] * tone * turned * (p->k->sun[k] * (1.0f - dark) + p->k->shade[k] * dark) + p->k->lamp * lamp[k];
	}
	return shown(&p->field, c[0], c[1], c[2]);
}

/* What a pixel was taken for (VoxLook's debug): the sky blue, the ground
 * green, a raised floor or a stair yellow, a side orange, what no floor of
 * ours explains grey, a body its own colour, the lamps' light over them */
static uint32_t taken_for(const Pass *p, int x, int y) {
	static const uint32_t bodies[6] = { 0xFFE640F2u, 0xFFF2E640u, 0xFF4066F2u, 0xFFF29040u, 0xFF80F2F2u, 0xFFB0A0F0u };
	const VoxScene *s = p->s;
	int at = vox_at(x, y), id = s->body[vox_sprite(x, y)], i = y * VOX_W + x;
	uint32_t c = id ? bodies[id % 6] : !s->map[at] ? 0xFF4D1F1Au : s->side[at] ? 0xFF2673E6u : s->gy[at] != y ? 0xFF33CCE6u : !p->g->known || on_floor(p, x, y) ? 0xFF46B03Cu : 0xFF707070u;
	float v[3], lamp[3], lit = id ? 1.0f : (1.0f + w->tone[i]) * (1.0f - 0.5f * w->lost[i]) * (1.0f - 0.5f * w->blob[i]);
	voxel_lamp_at(p->lamps, (float)x, (float)(id ? s->bodies[id].gy : s->gy[at]), lamp);
	seen(&p->veil, c, v);
	return shown(&p->veil, v[0] * lit + 90.0f * lamp[0], v[1] * lit + 90.0f * lamp[1], v[2] * lit + 90.0f * lamp[2]);
}

static void light_rows(int from, int to, void *ctx) {
	const Pass *p = ctx;
	const VoxScene *s = p->s;
	for (int y = from; y < to; ++y)
		for (int x = 0; x < VOX_W; ++x) {
			uint32_t *out = &p->out->lit[y * VOX_W + x];
			/* (from the corner at the sun, light and warm, to the one across from it) */
			float at = 1.0f - (float)x / (float)VOX_W - (float)y / (float)VOX_H, light = 1.0f + p->k->key * at, warm = p->k->warm * at;
			float key[3] = { light * (1.0f + warm), light * (1.0f + 0.35f * warm), light * (1.0f - warm) };
			if (p->k->debug) *out = taken_for(p, x, y);
			else if (s->sprite[vox_sprite(x, y)]) *out = body_pixel(p, x, y, key);
			else *out = s->map[vox_at(x, y)] ? map_pixel(p, x, y, key) : 0;
		}
}

/* ---- the sky ---- */

/* Its colours as light (their squares: spread as they are, a pattern's
 * bright lines went grey). Past the frame its last ones: what BN6 keeps
 * there is not the sky's */
static void sky_rows(int from, int to, void *ctx) {
	const VoxScene *s = ((const Pass *)ctx)->s;
	for (int j = from; j < to; ++j)
		for (int i = 0; i < VOX_WW; ++i) {
			int x = i - VOX_LEFT, y = j - VOX_UP;
			uint32_t c = s->sky[vox_at(x < 0 ? 0 : x >= VOX_W ? VOX_W - 1 : x, y < 0 ? 0 : y >= VOX_H ? VOX_H - 1 : y)];
			for (int k = 0; k < 3; ++k) {
				unsigned v = c >> (8 * k) & 0xFFu;
				w->sky[0][(j * VOX_WW + i) * 3 + k] = (uint16_t)(v * v);
			}
		}
}

/* ... each pixel a mean of the five about it, 1 4 6 4 1, across */
static void sky_across(int from, int to, void *ctx) {
	(void)ctx;
	for (int j = from; j < to; ++j)
		for (int i = 3 * VOX_LEFT, end = 3 * (VOX_LEFT + VOX_W); i < end; ++i) {
			const uint16_t *v = &w->sky[0][j * VOX_WW * 3 + i];
			w->sky[1][j * VOX_WW * 3 + i] = (uint16_t)((v[-6] + 4u * v[-3] + 6u * v[0] + 4u * v[3] + v[6]) >> 4);
		}
}

/* ... and down, and its light */
static void sky_down(int from, int to, void *ctx) {
	const Pass *p = ctx;
	enum { ROW = VOX_WW * 3 };
	for (int y = from; y < to; ++y)
		for (int x = 0; x < VOX_W; ++x) {
			const uint16_t *v = &w->sky[1][vox_at(x, y) * 3];
			float c[3];
			for (int k = 0; k < 3; ++k, ++v) c[k] = sqrtf((float)(v[-2 * ROW] + 4u * v[-ROW] + 6u * v[0] + 4u * v[ROW] + v[2 * ROW]) / 16.0f) - p->field.over[k];
			p->out->sky[y * VOX_W + x] = shown(&p->field, c[0] * p->k->sky, c[1] * p->k->sky, c[2] * p->k->sky);
		}
}

static void sky_sharp(int from, int to, void *ctx) {
	const Pass *p = ctx;
	for (int y = from; y < to; ++y)
		for (int x = 0; x < VOX_W; ++x) {
			float c[3];
			seen(&p->field, p->s->sky[vox_at(x, y)], c);
			p->out->sky[y * VOX_W + x] = shown(&p->field, c[0] * p->k->sky, c[1] * p->k->sky, c[2] * p->k->sky);
		}
}

static bool sky_shows(const VoxPicture *out) {
	for (int i = 0; i < VOX_N; ++i)
		if (!out->lit[i]) return true;
	return false;
}

bool voxel_light(VoxScene *s, const VoxGround *g, const VoxLook *k, VoxPicture *out) {
	if (!w) w = malloc(sizeof *w);
	Pass p = { s, g, k, NULL, out, veil_of(k->veil), veil_of(over_field(s, k)) };
	if (!w) return false;
	p.lamps = voxel_lamps(s, k, out);
	if (!voxel_shadows(s, g, k, w->lost)) return false;
	voxel_in_bands(low_cols, VOX_WW, &p);
	voxel_in_bands(tone_cols, VOX_W, &p);
	voxel_in_bands(blob_rows, VOX_H, &p);
	voxel_in_bands(light_rows, VOX_H, &p);
	out->skies = sky_shows(out);
	if (!out->skies) return true;
	if (k->sharp) { voxel_in_bands(sky_sharp, VOX_H, &p); return true; }
	voxel_in_bands(sky_rows, VOX_WH, &p);
	voxel_in_bands(sky_across, VOX_WH, &p);
	voxel_in_bands(sky_down, VOX_H, &p);
	return true;
}
