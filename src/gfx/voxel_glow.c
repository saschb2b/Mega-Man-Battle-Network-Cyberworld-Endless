/* voxel.h's lamps: what of the sprites shines, the light it throws on the
 * floor about it and the glow over it (docs/engine/voxel.md, What shines). */
#include "voxel.h"

#include <stdlib.h>
#include <string.h>

/* The ground's light is kept in cells, as wide on the ground as they are
 * deep, which stay on the world as the camera goes (eased from frame to
 * frame on the picture, the light trailed behind what threw it) */
#define CELL_X   4
#define CELL_G   2
#define COLS     (VOX_GW / CELL_X + 1)
#define ROWS     (VOX_GH / CELL_G + 1)
#define CELLS    (COLS * ROWS)
#define SPREAD   5        /* how far a light reaches, in cells, TIMES over: it ends softly */
#define TIMES    3
/* A shining pixel's light on the ground; what all of a body's come to at the most; a pad's, whose every pixel shines a little */
#define PIXEL    2.4f
#define BODY     700.0f
#define PAD      0.45f
/* A body hit flashes white in the last palette, a few times a second: the floor is spared the most of it */
#define FLASH    16
#define FLASHES  0.25f
/* How much of the way to a frame's light the ground goes in one: what flickers lights it steadily */
#define RISES    0.40f
#define FALLS    0.16f
/* How many cells of light count as none */
#define NOTHING  0.004f
/* What tells a light from somebody drawn with an outline: the share of its
 * pixels that are dark, at which it is one wholly and not at all, and the
 * share that are bright, at which it is none and one wholly */
#define DARK     0.33f
#define DARK_ALL 0.10f
#define DARK_NOT 0.25f
#define LIT_NOT  0.12f
#define LIT_ALL  0.30f
/* ... who stands on a blob of their own and is as large as this is somebody, however bright */
#define SOMEBODY 400
/* ... but not a flame, which is all from white over yellow to red: the least share of those, of white and of red */
#define FLAME    0.95f
#define CORE     0.12f
#define RED      0.15f
/* The glow's reach in pixels, TWICE over */
#define HALO     3
#define TWICE    2

struct VoxLamps {
	float now[3][CELLS], next[3][CELLS], line[ROWS > VOX_W ? ROWS : VOX_W], halo[3][VOX_N];
	/* the camera's place, the world's cell the first one is, and `now`'s */
	int cam_x, cam_y, at_x, at_y, now_x, now_y;
	/* the cells and the frame's pixels something shines in */
	int cx0, cy0, cx1, cy1, x0, y0, x1, y1;
	bool any, lit;
};
static struct VoxLamps *lamps;

static inline float unit(float v) { return v < 0 ? 0.0f : v > 1 ? 1.0f : v; }
static inline int cell(int v, int size) { return v >= 0 ? v / size : -((size - 1 - v) / size); }

typedef struct { float c[3], veil[3]; } Shown;

/* A colour of 1 a channel, less the veil over it */
static void seen(Shown *p, uint32_t px) {
	for (int k = 0; k < 3; ++k) p->c[k] = (float)(px >> (8 * k) & 0xFF) / 255.0f - p->veil[k];
}

/* How much it shines: a bright one that is near white, or a full colour */
static float bright(const float c[3]) {
	float hi = c[0] > c[1] ? c[0] : c[1], lo = c[0] < c[1] ? c[0] : c[1];
	if (c[2] > hi) hi = c[2];
	if (c[2] < lo) lo = c[2];
	float white = unit((lo - 0.72f) / 0.15f), full = hi > 0 ? unit((1.0f - lo / hi - 0.35f) / 0.2f) : 0;
	return unit((hi - 0.86f) / 0.10f) * (white > full ? white : full);
}

/* `share` of the colour, fuller than it is, as light on the ground's (x, g) */
static void lay_light(const float c[3], float share, float full, int x, int g) {
	int i = cell(x + lamps->cam_x, CELL_X) - lamps->at_x, j = cell(g + lamps->cam_y, CELL_G) - lamps->at_y;
	if (i < 0 || j < 0 || i >= COLS || j >= ROWS) return;
	float grey = (c[0] + c[1] + c[2]) / 3.0f;
	for (int k = 0; k < 3; ++k) lamps->next[k][j * COLS + i] += share * unit(grey + (c[k] - grey) * full);
	if (i < lamps->cx0) lamps->cx0 = i;
	if (i > lamps->cx1) lamps->cx1 = i;
	if (j < lamps->cy0) lamps->cy0 = j;
	if (j > lamps->cy1) lamps->cy1 = j;
	lamps->lit = true;
}

/* ... and as glow about the frame's (x, y) */
static void lay_halo(const float c[3], float share, int x, int y) {
	if (x < 0 || y < 0 || y >= VOX_H) return;
	for (int k = 0; k < 3; ++k) lamps->halo[k][y * VOX_W + x] = share * c[k];
	if (x < lamps->x0) lamps->x0 = x;
	if (x > lamps->x1) lamps->x1 = x;
	if (y < lamps->y0) lamps->y0 = y;
	if (y > lamps->y1) lamps->y1 = y;
}

/* What the pixels of a body are */
typedef struct { int dark, warm, white, red; float bright; } Colours;

static Colours colours(const VoxScene *s, Shown *p, int id) {
	const VoxBody *b = &s->bodies[id];
	const float *c = p->c;
	Colours n = { 0 };
	for (int y = b->y0; y <= b->y1; ++y)
		for (int x = b->x0; x <= b->x1; ++x) {
			int i = vox_sprite(x, y);
			if (s->body[i] != id) continue;
			seen(p, s->sprite[i]);
			n.dark += 0.30f * c[0] + 0.59f * c[1] + 0.11f * c[2] < DARK;
			n.warm += c[0] > DARK && c[0] >= c[1] - 0.04f && c[1] >= c[2] - 0.04f;
			n.white += c[0] > 0.9f && c[1] > 0.8f && c[2] > 0.8f;
			n.red += c[0] > 0.45f && c[1] < 0.75f * c[0] && c[2] < 0.6f * c[0];
			n.bright += bright(c);
		}
	return n;
}

/* How much of a light a body of those is */
static float lit_share(const VoxBody *b, const Colours *n) {
	float all = (float)b->shown;
	if ((float)n->warm > FLAME * all && (float)n->white > CORE * all && (float)n->red > RED * all) return 1;
	if (b->stands && b->n >= SOMEBODY) return 0;
	return unit((DARK_NOT - (float)n->dark / all) / (DARK_NOT - DARK_ALL)) * unit((n->bright / all - LIT_NOT) / (LIT_ALL - LIT_NOT));
}

static void body_shines(VoxScene *s, Shown *p, int id) {
	VoxBody *b = &s->bodies[id];
	bool flash = s->battle && b->bank == FLASH;
	b->shine = 0;
	if (!b->shown) return;
	Colours of = colours(s, p, id);
	if (!flash) b->shine = lit_share(b, &of);
	float part = flash ? FLASHES : b->shine;
	if (part <= 0) return;
	/* (a large one lights the floor farther about it, not so much more) */
	float each = PIXEL * part / (1.0f + of.bright * PIXEL / BODY);
	for (int y = b->y0; y <= b->y1; ++y)
		for (int x = b->x0; x <= b->x1; ++x) {
			int i = vox_sprite(x, y);
			if (s->body[i] != id) continue;
			seen(p, s->sprite[i]);
			float share = bright(p->c);
			if (share <= 0) continue;
			lay_light(p->c, share * each, 1.6f, x, b->gy - 2);
			lay_halo(p->c, share * part, x, y);
		}
}

static void pads_shine(const VoxScene *s, Shown *p) {
	for (int i = 0; s->pads && i < VOX_SN; ++i) {
		if (!s->pad[i]) continue;
		int x = i % VOX_SW - GBA_ASIDE, y = i / VOX_SW - GBA_OVER;
		bool in = x >= 0 && y >= 0 && y < VOX_H;
		seen(p, s->pad[i]);
		lay_light(p->c, PAD, 2.4f, x, in ? s->gy[vox_at(x, y)] : y);
		if (in && !s->sprite[i]) lay_halo(p->c, bright(p->c), x, y);
	}
}

/* The part [x0, x1) x [y0, y1) of a lattice `w` wide, each cell the mean of
 * those `r` about it, across and down, `times` over */
typedef struct { int w, x0, y0, x1, y1, r, times; } Part;

static void spread(float *v, const Part *p) {
	float *line = lamps->line, by = 1.0f / (float)(2 * p->r + 1);
	for (int pass = 0; pass < 2 * p->times; ++pass) {
		bool down = pass & 1;
		int from = down ? p->y0 : p->x0, to = down ? p->y1 : p->x1, step = down ? p->w : 1;
		for (int o = down ? p->x0 : p->y0; o < (down ? p->x1 : p->y1); ++o) {
			float *at = down ? v + o : v + o * p->w, sum = 0;
			for (int i = from - p->r; i < to; ++i) {
				if (i + p->r < to) sum += at[(i + p->r) * step];
				if (i - p->r - 1 >= from) sum -= at[(i - p->r - 1) * step];
				if (i >= from) line[i - from] = sum * by;
			}
			for (int i = from; i < to; ++i) at[i * step] = line[i - from] > 0 ? line[i - from] : 0.0f;
		}
	}
}

/* A part and as far about it as it reaches, in a lattice of so many rows */
static Part about(Part p, int rows) {
	int far = p.r * p.times;
	return (Part){ p.w, p.x0 < far ? 0 : p.x0 - far, p.y0 < far ? 0 : p.y0 - far, p.x1 + far + 1 > p.w ? p.w : p.x1 + far + 1, p.y1 + far + 1 > rows ? rows : p.y1 + far + 1, p.r, p.times };
}

/* A lattice under a camera that moved by (dx, dy) cells: each takes the
 * one it is now at, and what comes in has no light yet */
static void moved(float *v, int dx, int dy) {
	for (int n = 0; n < CELLS; ++n) {
		int m = dy > 0 || (dy == 0 && dx > 0) ? n : CELLS - 1 - n, i = m % COLS + dx, j = m / COLS + dy;
		v[m] = i < 0 || j < 0 || i >= COLS || j >= ROWS ? 0.0f : v[j * COLS + i];
	}
}

/* The ground's light on its way from the last frame's to this one's */
static void settle(bool first) {
	int dx = lamps->at_x - lamps->now_x, dy = lamps->at_y - lamps->now_y;
	float most = 0;
	for (int k = 0; k < 3 && !first && (dx || dy); ++k) moved(lamps->now[k], dx, dy);
	lamps->now_x = lamps->at_x;
	lamps->now_y = lamps->at_y;
	for (int k = 0; k < 3; ++k)
		for (int i = 0; i < CELLS; ++i) {
			float *now = &lamps->now[k][i], to = lamps->next[k][i];
			*now = first ? to : *now + (to - *now) * (to > *now ? RISES : FALLS);
			if (*now > most) most = *now;
		}
	lamps->any = most > NOTHING;
}

static void halo_out(const VoxLook *k, VoxPicture *out) {
	out->glows = lamps->x1 >= lamps->x0 && k->glow > 0;
	if (!out->glows) return;
	Part p = about((Part){ VOX_W, lamps->x0, lamps->y0, lamps->x1, lamps->y1, HALO, TWICE }, VOX_H);
	memset(out->glow, 0, sizeof out->glow);
	for (int c = 0; c < 3; ++c) {
		spread(lamps->halo[c], &p);
		for (int y = p.y0; y < p.y1; ++y)
			for (int x = p.x0; x < p.x1; ++x) out->glow[y * VOX_W + x] |= (uint32_t)(unit(lamps->halo[c][y * VOX_W + x] * k->glow) * 255.0f + 0.5f) << (8 * c);
	}
}

const VoxLamps *voxel_lamps(VoxScene *s, const VoxLook *k, VoxPicture *out) {
	bool first = s->first || !lamps;
	out->glows = false;
	if (!lamps) lamps = calloc(1, sizeof *lamps);
	if (!lamps) return NULL;
	Shown p = { { 0 }, { (float)(k->veil & 0xFF) / 255.0f, (float)(k->veil >> 8 & 0xFF) / 255.0f, (float)(k->veil >> 16 & 0xFF) / 255.0f } };
	memset(lamps->next, 0, sizeof lamps->next);
	memset(lamps->halo, 0, sizeof lamps->halo);
	lamps->cx0 = lamps->cy0 = lamps->x0 = lamps->y0 = 1 << 20;
	lamps->cx1 = lamps->cy1 = lamps->x1 = lamps->y1 = -1;
	lamps->lit = false;
	lamps->cam_x = s->cam_x;
	lamps->cam_y = s->cam_y;
	lamps->at_x = cell(s->cam_x - VOX_GL, CELL_X);
	lamps->at_y = cell(s->cam_y - VOX_GU, CELL_G);
	for (int id = 1; id <= s->nbodies; ++id) body_shines(s, &p, id);
	pads_shine(s, &p);
	if (lamps->lit) {
		Part cells = about((Part){ COLS, lamps->cx0, lamps->cy0, lamps->cx1, lamps->cy1, SPREAD, TIMES }, ROWS);
		for (int c = 0; c < 3; ++c) spread(lamps->next[c], &cells);
	}
	halo_out(k, out);
	if (!lamps->lit && !lamps->any) return NULL;
	settle(first);
	return lamps->any ? lamps : NULL;
}

void voxel_lamp_at(const VoxLamps *l, float x, float gy, float rgb[3]) {
	rgb[0] = rgb[1] = rgb[2] = 0;
	if (!l) return;
	float u = (x + 0.5f + (float)(l->cam_x - l->at_x * CELL_X)) / (float)CELL_X - 0.5f, v = (gy + 0.5f + (float)(l->cam_y - l->at_y * CELL_G)) / (float)CELL_G - 0.5f;
	int i = (int)u, j = (int)v;
	if (u < 0 || v < 0 || i + 1 >= COLS || j + 1 >= ROWS) return;
	float fu = u - (float)i, fv = v - (float)j, hi = 0;
	for (int k = 0; k < 3; ++k) {
		const float *p = &l->now[k][j * COLS + i];
		rgb[k] = (p[0] * (1 - fu) + p[1] * fu) * (1 - fv) + (p[COLS] * (1 - fu) + p[COLS + 1] * fu) * fv;
		if (rgb[k] > hi) hi = rgb[k];
	}
	/* (however much shines, no more than all of it; the hue kept) */
	for (int k = 0; k < 3; ++k) rgb[k] /= 1.0f + hi;
}
