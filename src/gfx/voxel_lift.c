/* voxel.h's lift: each pixel of the map placed on the layer's floor, the
 * frame's sprites told apart and each set down where they stand
 * (docs/engine/voxel.md, The lift). */
#include "voxel.h"

#include <stdlib.h>
#include <string.h>

/* The PET's icon in town, in the corner the HP has on a layer (voxel.h) and
 * a little taller; across from it what an area's game counts, a gauge or
 * the weapons left (bn6_field_games.h) */
#define PET_BOTTOM  36
#define GAME_LEFT   150
#define GAME_BOTTOM 76

/* How far a raised slab's side hangs under its edge, in rows */
#define SLAB_THICK  8

/* The sprites' palettes a battle gives its own marks, whoever fights: the
 * chip's icon over MegaMan (10), his emotion window (11, 12), an HP's digits (14) */
#define MARK_FIRST  10
#define MARK_LAST   14

/* A blob is of whoever has so many columns of it under them, with their
 * lowest row from a little under its middle to so far over it: farther
 * where it is in their own palette, as BN6 gives it to who jumps or flies */
#define BLOBS       48
#define BLOB_ACROSS 4
#define BLOB_OVER   14
#define BLOB_UNDER  24
#define BLOB_FLIES  72

/* ---- the map ---- */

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

/* A pixel of the map: where it is by the layer's floor, its side's rows
 * under a raised edge among it. What the floor does not explain (the
 * scenery, a platform's rim) lies flat on the ground. */
static int place(const VoxGround *g, int x, int y, uint8_t *side) {
	int raised = VOX_LEVELS - 1, z = g->z[raised], t = top_at(g, x, y);
	*side = 0;
	if (t != y + z && z > SLAB_THICK)
		for (int k = 1; k <= SLAB_THICK; ++k)
			if (vox_floor(g, x, y - k + z) >> raised & 1u) { *side = (uint8_t)k; return y - k + z + 1; }
	return t < 0 ? y : t;
}

typedef struct { const VoxGround *g; VoxScene *s; } Lift;

static void place_rows(int from, int to, void *ctx) {
	const Lift *c = ctx;
	VoxScene *s = c->s;
	bool raised = c->g->known && (c->g->z[VOX_LEVELS - 1] > 0 || c->g->ramps);
	for (int j = from; j < to; ++j)
		for (int i = 0; i < VOX_WW; ++i) {
			int at = j * VOX_WW + i;
			s->side[at] = 0;
			s->gy[at] = (int16_t)(raised && s->map[at] ? place(c->g, i - VOX_LEFT, j - VOX_UP, &s->side[at]) : j - VOX_UP);
		}
}

/* ---- the sprites ---- */

/* The blobs BN6 lays under who stands: each one's pixels' box, and its palette bank */
typedef struct { int x0, y0, x1, y1, bank; } Blob;

static int blobs_of(const GbaLayers *l, Blob *out) {
	int n = 0;
	for (int o = 0; o < GBA_OBJS && n < BLOBS; ++o) {
		if (!l->w[o] || !l->shadow[o]) continue;
		Blob b = { VOX_W, VOX_H, -1, -1, l->bank[o] + 1 };
		for (int y = l->y[o] < 0 ? 0 : l->y[o]; y < l->y[o] + l->h[o] && y < VOX_H; ++y)
			for (int x = l->x[o] < 0 ? 0 : l->x[o]; x < l->x[o] + l->w[o] && x < VOX_W; ++x) {
				if (!l->blob[y * VOX_W + x]) continue;
				if (x < b.x0) b.x0 = x;
				if (x > b.x1) b.x1 = x;
				if (y < b.y0) b.y0 = y;
				if (y > b.y1) b.y1 = y;
			}
		if (b.x1 >= 0) out[n++] = b;
	}
	return n;
}

/* A pixel of palette `bank`, not yet anybody's, is `id`'s: the one that shows there, or the one behind it */
static bool claim(VoxScene *s, int i, int bank, int id) {
	if (s->bank[i] == bank && !s->body[i]) s->body[i] = (uint8_t)id;
	else if (s->bank2[i] == bank && !s->body2[i]) s->body2[i] = (uint8_t)id;
	else return false;
	return true;
}

/* A pixel more of `b`, at (x, y) */
static void grown(VoxBody *b, int x, int y) {
	++b->n;
	if (x < b->x0) b->x0 = x;
	if (x > b->x1) b->x1 = x;
	if (y < b->y0) b->y0 = y;
	if (y > b->y1) b->y1 = y;
}

/* ... and one with none yet */
static VoxBody nobody(void) { return (VoxBody){ .x0 = VOX_W, .y0 = VOX_H + GBA_BELOW, .x1 = -GBA_ASIDE - 1, .y1 = -GBA_OVER - 1, .there = 1 }; }

static inline bool on_lattice(int x, int y) { return x >= -GBA_ASIDE && y >= -GBA_OVER && x < VOX_W && y < VOX_H + GBA_BELOW; }

/* One body: the pixels of one palette joined to (x, y), 8-connected, behind
 * what covers them too (what BN6 draws over somebody in a palette of its
 * own, a flame about them, is another's) */
static void body_fill(VoxScene *s, int x, int y, int id) {
	int16_t *stack = s->fill;
	VoxBody *b = &s->bodies[id];
	int n = 0;
	claim(s, vox_sprite(x, y), b->bank, id);
	stack[n++] = (int16_t)x;
	stack[n++] = (int16_t)y;
	while (n) {
		y = stack[--n];
		x = stack[--n];
		grown(b, x, y);
		b->shown += s->body[vox_sprite(x, y)] == id;
		for (int k = 0; k < 9; ++k) {
			int nx = x + k % 3 - 1, ny = y + k / 3 - 1;
			if (!on_lattice(nx, ny) || !claim(s, vox_sprite(nx, ny), b->bank, id)) continue;
			stack[n++] = (int16_t)nx;
			stack[n++] = (int16_t)ny;
		}
	}
}

/* The nearest blob `b` stands on (NULL: none), of their own palette or of any */
static const Blob *blob_under(const VoxBody *b, const Blob *blobs, int n, bool own) {
	const Blob *best = NULL;
	int least = 1 << 20;
	for (int i = 0; i < n; ++i) {
		int mid = (blobs[i].y0 + blobs[i].y1) / 2, down = mid - b->y1;
		int across = (b->x1 < blobs[i].x1 ? b->x1 : blobs[i].x1) - (b->x0 > blobs[i].x0 ? b->x0 : blobs[i].x0) + 1;
		if ((own && blobs[i].bank != b->bank) || across < BLOB_ACROSS || down < -BLOB_OVER || down > (own ? BLOB_FLIES : BLOB_UNDER) || abs(down) >= least) continue;
		least = abs(down);
		best = &blobs[i];
	}
	return best;
}

/* The body that touches `id` the most and stands on a blob (0 none): what
 * is held or worn in a palette of its own stands where they do */
static int held_by(const VoxScene *s, int id) {
	int touch[VOX_BODIES + 1] = { 0 }, best = 0;
	const VoxBody *b = &s->bodies[id];
	for (int y = b->y0; y <= b->y1; ++y)
		for (int x = b->x0; x <= b->x1; ++x) {
			if (s->body[vox_sprite(x, y)] != id) continue;
			for (int k = 1; k < 9; k += 2) {
				int nx = x + k % 3 - 1, ny = y + k / 3 - 1;
				if (!on_lattice(nx, ny)) continue;
				int o = s->body[vox_sprite(nx, ny)];
				if (o && o != id && s->bodies[o].stands && ++touch[o] > touch[best]) best = o;
			}
		}
	return best;
}

/* `b` set down on the floor that shows under their middle at their lowest
 * row (none: the ground), or at the blob's: feet are drawn a little over
 * its middle, one in the air is over it */
static void stand(const VoxGround *g, VoxBody *b, const Blob *under) {
	int row = under && (under->y0 + under->y1) / 2 + 1 > b->y1 ? (under->y0 + under->y1) / 2 + 1 : b->y1;
	int t = g->known ? top_at(g, (b->x0 + b->x1) / 2, row) : -1;
	b->z = t < 0 ? 0 : t - row;
	b->gy = row + b->z + 1;
}

/* The body with a pixel at `i`, not yet anybody's, `bank` its palette */
static void lift_body(const VoxFrame *f, VoxScene *s, int i, int bank) {
	/* (past the most, the rest join the last) */
	bool more = s->nbodies < VOX_BODIES;
	int id = more ? ++s->nbodies : VOX_BODIES, x = i % VOX_SW - GBA_ASIDE, y = i / VOX_SW - GBA_OVER;
	VoxBody *b = &s->bodies[id];
	if (more) {
		*b = nobody();
		b->back = x >= 0 && y >= 0 && y < VOX_H && f->layers->prio[y * VOX_W + x] == 3;
	}
	b->bank = bank;
	body_fill(s, x, y, id);
}

static void lift_bodies(const VoxFrame *f, const VoxGround *g, VoxScene *s) {
	Blob blobs[BLOBS];
	int nblobs = blobs_of(f->layers, blobs);
	s->nbodies = 0;
	memset(s->body, 0, sizeof s->body);
	memset(s->body2, 0, sizeof s->body2);
	for (int i = 0; i < VOX_SN; ++i) {
		if (s->bank[i] && !s->body[i]) lift_body(f, s, i, s->bank[i]);
		if (s->bank2[i] && !s->body2[i]) lift_body(f, s, i, s->bank2[i]);
	}
	/* (each on their own blob; without one, where the one they are held by stands, or on the nearest) */
	for (int id = 1; id <= s->nbodies; ++id) {
		const Blob *own = blob_under(&s->bodies[id], blobs, nblobs, true);
		s->bodies[id].stands = own != NULL;
		if (own) stand(g, &s->bodies[id], own);
	}
	for (int id = 1; id <= s->nbodies; ++id) {
		VoxBody *b = &s->bodies[id];
		int by = b->stands ? 0 : held_by(s, id);
		if (by) { b->gy = s->bodies[by].gy; b->z = s->bodies[by].z; }
		else if (!b->stands) stand(g, b, blob_under(b, blobs, nblobs, false));
	}
}

/* Whether a pixel of somebody of ours at the lattice's `i` is theirs: behind
 * whoever is there, or where nobody is and nothing shows */
static bool claim_behind(VoxScene *s, int i, int id) {
	if (!s->body2[i]) s->body2[i] = (uint8_t)id;
	else if (!s->body[i] && !s->sprite[i]) s->body[i] = (uint8_t)id;
	else return false;
	return true;
}

static void blob_at(VoxScene *s, int x, int y) {
	if (x >= 0 && x < VOX_W && y >= 0 && y < VOX_H) s->blob[y * VOX_W + x] = 1;
}

/* What lies under somebody of ours: the blob BN6 would lay there, or their shape, which is one */
static void lift_blob(const VoxActor *a, VoxScene *s) {
	if (a->there < 1) return;
	for (int i = 0; a->blob < 0 && i < a->w * a->h; ++i)
		if (a->shape[i]) blob_at(s, a->x + i % a->w, a->y + i / a->w);
	for (int y = a->feet_y - 2; y <= a->feet_y + 2; ++y) {
		int half = abs(y - a->feet_y) == 2 ? a->blob / 3 : a->blob / 2;
		for (int x = a->feet_x - half; x < a->feet_x + half; ++x) blob_at(s, x, y);
	}
}

/* Somebody of ours: in the lattice for their shadow, and what lies under them */
static void lift_actor(const VoxGround *g, const VoxActor *a, VoxScene *s) {
	lift_blob(a, s);
	if (a->blob < 0 || s->nbodies >= VOX_BODIES) return;
	int id = s->nbodies + 1;
	VoxBody *b = &s->bodies[id];
	*b = nobody();
	b->there = a->there;
	for (int i = 0; i < a->w * a->h; ++i) {
		int x = a->x + i % a->w, y = a->y + i / a->w;
		if (a->shape[i] && on_lattice(x, y) && claim_behind(s, vox_sprite(x, y), id)) grown(b, x, y);
	}
	if (!b->n) return;
	s->nbodies = id;
	stand(g, b, &(Blob){ .y0 = a->feet_y, .y1 = a->feet_y });
}

/* A sprite of the HUD: all of it in the rows from `hud_rows` down (an open
 * chat box's frame, face and arrow), or in the first -`hud_rows` (a
 * battle's gauge and numbers along the top), or a battle's mark */
bool voxel_hud_obj(const VoxFrame *f, int n) {
	const GbaLayers *l = f->layers;
	if (!l->w[n]) return false;
	if (f->battle && l->bank[n] >= MARK_FIRST && l->bank[n] <= MARK_LAST) return true;
	return f->hud_rows > 0 ? l->y[n] >= f->hud_rows : f->hud_rows < 0 && l->y[n] + l->h[n] <= -f->hud_rows;
}

/* A sprite's pixel in one of a map's two upper corners, in front of
 * everybody there (people have priority 2 or 3): MegaMan's HP, the PET's
 * icon, an area game's gauge. As bodies they stood in the world and threw
 * shadows on it. Whoever walks behind them stays a body, every piece of
 * them. */
static bool in_corner(const VoxFrame *f, int i) {
	int x = i % VOX_W, y = i / VOX_W;
	return !f->battle && f->hud_rows >= 0 && f->layers->prio[i] <= 1 && (x < VOX_HP_RIGHT ? y < PET_BOTTOM : x >= GAME_LEFT && y < GAME_BOTTOM);
}

/* The palette of the sprite entry `o` - 1, plus 1, where it is somebody (0: none, or the HUD's) */
static uint8_t whose(const GbaLayers *l, const bool *hud, int o) { return o && !hud[o - 1] ? (uint8_t)(l->bank[o - 1] + 1) : 0; }

/* The frame's pixel (x, y) of the lattice: whose it is, who is behind, and what lies on the floor there */
static void sort_pixel(const VoxFrame *f, const bool *hud, int x, int y, VoxScene *s) {
	const GbaLayers *l = f->layers;
	int i = y * VOX_W + x, at = vox_at(x, y), si = vox_sprite(x, y), o = l->obj[i], bg = l->under[i], bg_prio = bg < GBA_LAYER_OBJ ? l->bg_prio[bg] : 4;
	bool obj = l->top[i] == GBA_LAYER_OBJ;
	/* (a sprite on BG0 sits on a window of the HUD) */
	s->hud[i] = obj ? hud[o - 1] || l->hud[i] || in_corner(f, i) : l->hud[i];
	s->blob[i] = l->blob[i] && l->blob[i] - 1 <= bg_prio;
	s->front[i] = bg_prio < 3;
	bool shows = obj && !s->hud[i];
	s->sprite[si] = shows ? f->shown[i] | 0xFF000000u : 0;
	/* (a blended sprite, a shadow or a light of BN6's, is shown as it is: nobody's) */
	s->bank[si] = shows && !l->sheer[i] ? whose(l, hud, o) : 0;
	s->bank2[si] = o && !s->bank[si] && !l->sheer[i] && !(obj && s->hud[i]) ? whose(l, hud, o) : whose(l, hud, l->behind[i]);
	s->pad[si] = l->pad[i];
	s->pads = s->pads || l->pad[i];
	if (l->pad[i]) s->map[at] = l->pad[i];
}

void voxel_lift(const VoxFrame *f, const VoxGround *g, VoxScene *s) {
	const GbaPast *past = f->past;
	bool hud[GBA_OBJS];
	for (int n = 0; n < GBA_OBJS; ++n) hud[n] = voxel_hud_obj(f, n);
	s->pads = false;
	s->cam_x = f->cam_x;
	s->cam_y = f->cam_y;
	s->battle = f->battle;
	s->first = f->first;
	for (int y = -GBA_OVER; y < VOX_H + GBA_BELOW; ++y)
		for (int x = -GBA_ASIDE; x < VOX_W; ++x) {
			if (x >= 0 && y >= 0 && y < VOX_H) { sort_pixel(f, hud, x, y, s); continue; }
			/* (past the frame's edge the rest of whoever it cuts, and who is about to come in) */
			int i = vox_sprite(x, y), o = past ? past->obj[i] : 0;
			s->sprite[i] = o && !hud[o - 1] ? past->stand[i] : 0;
			s->bank[i] = s->sprite[i] ? (uint8_t)(past->bank[o - 1] + 1) : 0;
			s->bank2[i] = 0;
			s->pad[i] = past ? past->pad[i] : 0;
			s->pads = s->pads || s->pad[i];
		}
	voxel_in_bands(place_rows, VOX_WH, &(Lift){ g, s });
	lift_bodies(f, g, s);
	for (int n = 0; n < f->nactors; ++n) lift_actor(g, &f->actors[n], s);
}
