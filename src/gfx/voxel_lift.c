/* voxel.h's lift: the map's pixels sorted by what they show and placed in
 * the world, the frame's sprites joined into bodies on their feet
 * (docs/engine/voxel.md, The lift). */
#include "voxel.h"

#include <string.h>

/* The PET's icon in town, in the corner the HP has on a layer (voxel.h) and
 * a little taller; across from it what an area's game counts, a gauge or
 * the weapons left (bn6_field_games.h) */
#define PET_BOTTOM  36
#define GAME_LEFT   150
#define GAME_BOTTOM 76

/* How long a run of art under an edge is still its side (the rim and what
 * holds the slab up), in rows */
#define SIDE_MOST   28
/* ... and how near beside it, in columns, the scenery makes such a run its own */
#define BESIDE      8
/* ... how far a raised slab's side hangs over the floor behind it */
#define SLAB_THICK  8
/* ... and how far under a sprite in the air its floor is looked for */
#define HOVER_REACH 28
/* The floor whose top shows at (x, y): its ground row, -1 none. The
 * raised level's first, then a stair's ramp where it stands as high as
 * it shows, then the ground's. */
static int top_at(const VoxGround *g, int x, int y) {
	int raised = VOX_LEVELS - 1;
	if (g->z[raised] > 0 && (vox_floor(g, x, y + g->z[raised]) >> raised & 1u)) return y + g->z[raised];
	/* (of the heights a ramp could show at, the one it stands nearest to) */
	int best = -1, off = 2;
	for (int k = g->z[raised]; g->ramps && k >= 0; --k) {
		int r = vox_ramp(g, x, y + k) - 1, d = r < 0 ? 2 : r > k ? r - k : k - r;
		if (d < off) { best = y + k; off = d; }
	}
	if (best >= 0) return best;
	return vox_floor(g, x, y) & 1u ? y : -1;
}

/* A map pixel by the layer's own floor: a top, or a raised slab's side
 * over the floor behind it; false where the floor explains neither */
static bool lift_floor(const VoxGround *g, int x, int y, uint8_t *kind, int16_t *gy) {
	int raised = VOX_LEVELS - 1, t = top_at(g, x, y);
	if (t != y + g->z[raised] && g->z[raised] > SLAB_THICK)
		for (int k = 1; k <= SLAB_THICK; ++k)
			if (vox_floor(g, x, y - k + g->z[raised]) >> raised & 1u) { *kind = VOX_WALL; *gy = (int16_t)(y - k + g->z[raised] + 1); return true; }
	if (t < 0) return false;
	*kind = VOX_TOP;
	*gy = (int16_t)t;
	return true;
}

/* What of the map the layer's floor does not explain, by runs down each
 * column: 1 a top's side, 2 the scenery's */
static uint8_t run[VOX_WN];
static bool known[VOX_WN];

static int run_end(const VoxScene *s, int i, int j, int to) {
	while (j + 1 < to && s->map[(j + 1) * VOX_WW + i] && !known[(j + 1) * VOX_WW + i]) ++j;
	return j;
}

/* The lift's passes, each on bands of the span's rows or columns */
typedef struct { const VoxGround *g; VoxScene *s; VoxSpan sp; int most; } Lift;
/* each column's sides by their depth */
static int depths_of[VOX_WW][SIDE_MOST + 1];

/* Each pixel by the layer's floor */
static void lift_rows(int from, int to, void *ctx) {
	const Lift *c = ctx;
	VoxScene *s = c->s;
	VoxSpan sp = c->sp;
	for (int j = sp.y0 + from; j < sp.y0 + to; ++j) {
		memset(&run[j * VOX_WW + sp.x0], 0, (size_t)(sp.x1 - sp.x0));
		for (int i = sp.x0; i < sp.x1; ++i) {
			int at = j * VOX_WW + i;
			s->kind[at] = VOX_SKY;
			s->gy[at] = (int16_t)(j - VOX_UP);
			known[at] = s->map[at] && lift_floor(c->g, i - VOX_LEFT, j - VOX_UP, &s->kind[at], &s->gy[at]);
		}
	}
}

/* Each run by itself: a side is short, right under what the floor
 * explains, and ends in the void (a run between two floors is floor) */
static void runs_cols(int from, int to, void *ctx) {
	const Lift *c = ctx;
	const VoxScene *s = c->s;
	VoxSpan sp = c->sp;
	for (int i = sp.x0 + from; i < sp.x0 + to; ++i) {
		memset(depths_of[i], 0, sizeof depths_of[i]);
		for (int j = sp.y0; j < sp.y1; ++j) {
			int top = j;
			if (!s->map[j * VOX_WW + i] || known[j * VOX_WW + i]) continue;
			j = run_end(s, i, j, sp.y1);
			bool side = top > sp.y0 && known[(top - 1) * VOX_WW + i] && j - top < SIDE_MOST && (j + 1 >= sp.y1 || !s->map[(j + 1) * VOX_WW + i]);
			if (side) ++depths_of[i][j - top + 1];
			for (int y = top; y <= j; ++y) run[y * VOX_WW + i] = side ? 1 : 2;
		}
	}
}

/* Then the longest of those sides are the scenery's after all: an area's
 * sides are of a few depths (its rim, what holds a slab up), and a strip
 * of floor at a platform's notch is deeper than nine in ten of them */
static int sides_most(VoxSpan sp) {
	int depths[SIDE_MOST + 1] = { 0 }, sides = 0;
	for (int i = sp.x0; i < sp.x1; ++i)
		for (int d = 1; d <= SIDE_MOST; ++d) { depths[d] += depths_of[i][d]; sides += depths_of[i][d]; }
	for (int d = 1, seen = 0; d <= SIDE_MOST; ++d) {
		seen += depths[d];
		if (seen * 10 >= sides * 9) return d + 2;
	}
	return SIDE_MOST;
}

static void cut_cols(int from, int to, void *ctx) {
	const Lift *c = ctx;
	VoxSpan sp = c->sp;
	for (int i = sp.x0 + from; i < sp.x0 + to; ++i)
		for (int j = sp.y0; j < sp.y1; ++j) {
			int top = j;
			if (run[j * VOX_WW + i] != 1) continue;
			while (j + 1 < sp.y1 && run[(j + 1) * VOX_WW + i] == 1) ++j;
			for (int y = top; j - top + 1 > c->most && y <= j; ++y) run[y * VOX_WW + i] = 2;
		}
}

/* Whether the side's run from row `from` to `to` of column i has the
 * scenery beside it in its rows: then it is a strip of it too */
static bool beside_scenery(VoxSpan sp, int i, int from, int to) {
	int lo = i - BESIDE < sp.x0 ? sp.x0 : i - BESIDE, hi = i + BESIDE >= sp.x1 ? sp.x1 - 1 : i + BESIDE;
	for (int y = from; y <= to; ++y)
		for (int x = lo; x <= hi; ++x)
			if (run[y * VOX_WW + x] == 2) return true;
	return false;
}

/* The runs as what they are: a side hangs from the edge over it */
static void sides_cols(int from, int to, void *ctx) {
	const Lift *c = ctx;
	VoxScene *s = c->s;
	VoxSpan sp = c->sp;
	for (int i = sp.x0 + from; i < sp.x0 + to; ++i)
		for (int j = sp.y0; j < sp.y1; ++j) {
			int top = j, over = (j - 1) * VOX_WW + i;
			if (!run[j * VOX_WW + i]) continue;
			while (j + 1 < sp.y1 && run[(j + 1) * VOX_WW + i]) ++j;
			bool side = run[top * VOX_WW + i] == 1 && !beside_scenery(sp, i, top, j);
			for (int y = top; y <= j; ++y) {
				s->kind[y * VOX_WW + i] = side ? VOX_WALL : VOX_TOP;
				if (side) s->gy[y * VOX_WW + i] = (int16_t)(s->gy[over] + (s->kind[over] == VOX_TOP ? 1 : 0));
			}
		}
}

/* The map's pixels sorted. The layer's floor says where its tops are.
 * Art it does not explain is, down each column, either a top's side or
 * the scenery's: the platforms pasted beside the way, which the layer's
 * floor knows nothing of and which lie flat on the ground. */
static void lift_window(const VoxGround *g, VoxScene *s) {
	Lift c = { g, s, vox_span(s), SIDE_MOST };
	int rows = c.sp.y1 - c.sp.y0, cols = c.sp.x1 - c.sp.x0;
	voxel_in_bands(lift_rows, rows, &c);
	voxel_in_bands(runs_cols, cols, &c);
	c.most = sides_most(c.sp);
	voxel_in_bands(cut_cols, cols, &c);
	voxel_in_bands(sides_cols, cols, &c);
}

/* One body: the sprite pixels joined to (x, y), 8-connected */
static void body_fill(VoxScene *s, int x, int y, int id) {
	int16_t *stack = s->fill;
	VoxBody *b = &s->bodies[id];
	int n = 0;
	stack[n++] = (int16_t)x;
	stack[n++] = (int16_t)y;
	s->body[vox_sprite(x, y)] = (uint8_t)id;
	while (n) {
		y = stack[--n];
		x = stack[--n];
		if (x < b->x0) b->x0 = x;
		if (x > b->x1) b->x1 = x;
		if (y < b->y0) b->y0 = y;
		if (y > b->y1) b->y1 = y;
		for (int k = 0; k < 9; ++k) {
			int nx = x + k % 3 - 1, ny = y + k / 3 - 1, j = vox_sprite(nx, ny);
			if (nx < 0 || ny < -GBA_OVER || nx >= VOX_W || ny >= VOX_H + GBA_BELOW || !s->sprite[j] || s->body[j]) continue;
			s->body[j] = (uint8_t)id;
			stack[n++] = (int16_t)nx;
			stack[n++] = (int16_t)ny;
		}
	}
}

static void lift_bodies(const VoxGround *g, VoxScene *s) {
	s->nbodies = 0;
	memset(s->body, 0, sizeof s->body);
	for (int i = 0; i < VOX_SN; ++i) {
		if (!s->sprite[i] || s->body[i]) continue;
		/* (past the most, the rest join the last) */
		int id = VOX_BODIES;
		if (s->nbodies < VOX_BODIES) {
			id = ++s->nbodies;
			s->bodies[id] = (VoxBody){ VOX_W, VOX_H + GBA_BELOW, -1, -GBA_OVER - 1, 0, 0 };
		}
		body_fill(s, i % VOX_W, i / VOX_W - GBA_OVER, id);
	}
	for (int id = 1; id <= s->nbodies; ++id) {
		VoxBody *b = &s->bodies[id];
		/* (its feet: the floor under the middle of its lowest row; one in
		 * the air stands over the floor a little way under it) */
		int mid = (b->x0 + b->x1) / 2, t = -1, down = 0;
		for (; down <= HOVER_REACH && (t = top_at(g, mid, b->y1 + down)) < 0; ++down) {}
		b->z = t < 0 ? 0 : t - (b->y1 + down);
		b->gy = t < 0 ? b->y1 + 1 : t + 1;
	}
}

/* A sprite of the HUD: all of it in the rows from `hud_rows` down (an open
 * chat box's frame, face and arrow), or in the first -`hud_rows` (a
 * battle's gauge and numbers along the top) */
static bool hud_obj(const GbaLayers *l, int n, int hud_rows) {
	if (!l->w[n]) return false;
	return hud_rows > 0 ? l->y[n] >= hud_rows : hud_rows < 0 && l->y[n] + l->h[n] <= -hud_rows;
}

/* A sprite's pixel in one of a map's two upper corners, in front of
 * everybody there (people have priority 2 or 3): MegaMan's HP, the PET's
 * icon, an area game's gauge. As bodies they stood in the world a few pixels
 * off and threw shadows on it. Whoever walks behind them stays a body, every
 * piece of them. */
static bool in_corner(const GbaLayers *l, int i, int hud_rows) {
	int x = i % VOX_W, y = i / VOX_W;
	return hud_rows >= 0 && l->prio[i] <= 1 && (x < VOX_HP_RIGHT ? y < PET_BOTTOM : x >= GAME_LEFT && y < GAME_BOTTOM);
}

/* What lies on the floor at (x, y) is the floor's: its colour there, and
 * floor where the map has none */
static void lay(VoxScene *s, int x, int y, uint32_t c) {
	int at = (y + VOX_UP) * VOX_WW + x + VOX_LEFT;
	if (!c) return;
	if (!s->map[at] || s->kind[at] == VOX_SKY) { s->kind[at] = VOX_TOP; s->gy[at] = (int16_t)y; }
	s->map[at] = c;
}

void voxel_lift(const GbaLayers *l, const GbaPast *past, int hud_rows, const uint32_t *frame, const VoxGround *ground, VoxScene *s) {
	lift_window(ground, s);
	for (int i = 0; i < VOX_N; ++i) lay(s, i % VOX_W, i / VOX_W, l->lying[i]);
	bool hud[GBA_OBJS];
	for (int n = 0; n < GBA_OBJS; ++n) hud[n] = hud_obj(l, n, hud_rows);
	for (int i = 0; i < VOX_N; ++i) {
		bool obj = l->top[i] == GBA_LAYER_OBJ;
		/* (a sprite on BG0 sits on a window of the HUD) */
		s->hud[i] = obj ? hud[l->obj[i] - 1] || l->hud[i] || in_corner(l, i, hud_rows) : l->hud[i];
		/* (a blended sprite, a shadow or a light, is left out: the sun casts its own) */
		s->sprite[vox_sprite(0, 0) + i] = obj && !s->hud[i] && !l->sheer[i] ? frame[i] | 0xFF000000u : 0;
	}
	/* (past the frame's edge the rest of whoever it cuts, down to their feet, and who is about to come in) */
	for (int i = 0; i < VOX_W * GBA_PAST; ++i) {
		int x = i % VOX_W, y = gba_past_row(i / VOX_W);
		if (past) lay(s, x, y, past->lying[i]);
		s->sprite[vox_sprite(x, y)] = past && past->obj[i] && !hud[past->obj[i] - 1] ? past->stand[i] : 0;
	}
	lift_bodies(ground, s);
}
