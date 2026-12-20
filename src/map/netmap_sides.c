/* The originals' side pieces and the rings round platforms, pasted onto a
 * generated map (netmap.c): netmap_paste.c's second half. */
#include "netmap_paste.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "debug.h"
#include "net_shapes.h"
#include "netmap_learn.h"
#include "pad_art.h"
#include "tilemap.h"
#include "voids.h"

/* Whether grid panel (x, y) is ground floor nothing stands on or beside:
 * no raised floor, pad, lane or arena, no object within a panel. */
static bool side_free(int x, int y) {
	if (x < 1 || y < 1 || x >= MAP_W - 1 || y >= MAP_H - 1 || layer.cell[y][x] != C_PATH || layer.level[y][x]) return false;
	if (nm_cur->pad && nm_cur->pad[y * nm_cur->gw + x]) return false;
	if (x >= nm_cur->ax - 1 && x <= nm_cur->ax + nm_cur->aw && y >= nm_cur->ay - 1 && y <= nm_cur->ay + nm_cur->ah) return false;
	for (int i = 0; i < layer.nobj; ++i)
		if (abs((int)layer.obj[i].x - x) <= 1 && abs((int)layer.obj[i].y - y) <= 1) return false;
	for (int i = 0; i < layer.nlanes; ++i)
		for (int k = 0; k <= layer.lane[i].len + 1; ++k)
			if (abs(layer.lane[i].x + dir_dx[layer.lane[i].dir] * k - x) <= 1 && abs(layer.lane[i].y + dir_dy[layer.lane[i].dir] * k - y) <= 1) return false;
	return true;
}

/* Grid panel (x, y)'s neighbourhood as a side piece's (SidePiece.floor):
 * panel A runs against grid y, panel B along grid x. */
static unsigned side_floor(int x, int y) {
	unsigned f = 0;
	for (int k = 0; k < 9; ++k) {
		int gx = x + k / 3 - 1, gy = y - (k % 3 - 1);
		if (layer.cell[gy][gx] != C_VOID && !layer.level[gy][gx]) f |= 1u << k;
	}
	return f;
}

/* Whether the panels piece p draws over are at grid panel (x, y) what they
 * are in its map: ground floor, or none (beyond the grid is none). */
static bool side_under(const SidePiece *p, int x, int y) {
	for (int k = 0; k < p->nunder; ++k) {
		int gx = x + p->under[k][1], gy = y - p->under[k][0];
		bool in = gx >= 0 && gy >= 0 && gx < MAP_W && gy < MAP_H;
		if (p->under[k][2] ? !in || layer.cell[gy][gx] == C_VOID || layer.level[gy][gx] : in && layer.cell[gy][gx] != C_VOID) return false;
	}
	return true;
}

/* Whether grid panel (x, y) is a pad's on the ground: what stands under a
 * raised floor in its map (SidePiece.hang) stands under a layer's pads. */
static bool hang_free(int x, int y) {
	return x >= 1 && y >= 1 && x < MAP_W - 1 && y < MAP_H - 1 && layer.cell[y][x] == C_PATH && !layer.level[y][x]
		&& nm_cur->pad && nm_cur->pad[y * nm_cur->gw + x];
}

#define SIDES_A_LAYER 12   /* side pieces a layer sets at most */
#define SIDES_APART    3   /* panels between two */
#define GROWS_SKIP     3   /* what grows on a floor's edge: a panel that fits in this many takes none, */
#define GROWS_A_LAYER 64   /* ... and a layer sets this many at most */

/* The layer's tile map as the side pieces are set on it, the pixels its
 * tiles draw (voids_opaque; NULL unknown), and the tiles its area's maps
 * set side by side. */
typedef struct {
	uint16_t *map;
	int tw, th;
	const uint64_t *opaque;
	const TileSeams *seams;
	int lift;   /* pixels a piece is set higher: the raised floor's rise, for one round a raised platform */
	uint8_t *keep;   /* preserve the sides when drawing the pool walls */
} SideMap;

/* Whether the first layer shows the same round second-layer tile `e1`
 * over `was` (its map's) as over `is` (the layer's): the same entry, or
 * whatever the two draw hidden behind e1. */
static bool side_shows_same(const uint64_t *opaque, uint16_t e1, uint16_t was, uint16_t is) {
	if (was == is) return true;
	if (!opaque) return false;
	uint64_t open = ~voids_entry_px(opaque, e1);
	return !(voids_entry_px(opaque, was) & open) && !(voids_entry_px(opaque, is) & open);
}

/* A tile of the layer's map as its neighbours see it (seams.h): its first
 * layer's entry, or SEAM_VOID where neither layer draws one. */
static uint32_t seam_look(const SideMap *m, int tx, int ty) {
	size_t at = (size_t)ty * m->tw + tx;
	return m->map[at] & 0x3FF || m->map[(size_t)m->tw * m->th + at] & 0x3FF ? m->map[at] : SEAM_VOID;
}

/* Whether one of piece p's tiles, from (px0, py0), sits at tile (tx, ty) of the map. */
static bool piece_at(const SidePiece *p, int px0, int py0, int tx, int ty) {
	for (int k = 0; k < p->ntiles; ++k)
		if (px0 + p->tiles[k].px == tx * 8 && py0 + p->tiles[k].py == ty * 8) return true;
	return false;
}

/* Whether what grows on a floor's edge, its tiles from (px0, py0), meets
 * the layer's tiles round it as the area's maps set them side by side: a
 * planter's top beside a planter of the layer's wall would cut it in two. */
static bool grows_meets(const SidePiece *p, const SideMap *m, int px0, int py0) {
	static const int dir[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
	for (int k = 0; k < p->ntiles; ++k) {
		int tx = (px0 + p->tiles[k].px) / 8, ty = (py0 + p->tiles[k].py) / 8;
		for (int d = 0; d < 4; ++d) {
			int nx = tx + dir[d][0], ny = ty + dir[d][1];
			if (nx < 0 || ny < 0 || nx >= m->tw || ny >= m->th || piece_at(p, px0, py0, nx, ny)) continue;
			uint32_t near = seam_look(m, nx, ny), own = p->tiles[k].e0;
			bool after = dir[d][0] + dir[d][1] > 0;   /* (the neighbour to its right or below) */
			if (!seams_seen(m->seams, after ? own : near, after ? near : own, dir[d][1] != 0)) return false;
		}
	}
	return true;
}

/* Whether tile t of what stands behind a floor on both layers may go on
 * map cell `at`: over nothing but where its map draws its foot over the
 * floor (StairTile.foot), there over the floor's own art. */
static bool both_free(const StairTile *t, const SideMap *m, size_t at) {
	return !m->map[(size_t)m->tw * m->th + at] && (!m->map[at] || (!t->e0 && t->foot));
}

/* Whether tile k of piece p, which stands behind a floor on both layers or
 * grows on a floor's edge, may go on map cell `at` (`to`: its layer). */
static bool kept_free(const SidePiece *p, int k, const SideMap *m, const uint16_t *to, size_t at) {
	if (p->both) return both_free(&p->tiles[k], m, at);
	/* (what grows on a floor's edge goes over the floor's own art where its
	 * tile drew that too in its map, and nowhere else) */
	return !to[at] == !(p->onto >> k & 1);
}

/* Piece p's tile t on map cell `at`; a foot over the floor's art marked so
 * (NETMAP_PASTED_FOOT). */
static void side_put(const SidePiece *p, const StairTile *t, const SideMap *m, size_t at) {
	uint16_t *map = m->map;
	size_t cells = (size_t)m->tw * m->th;
	if (m->keep) m->keep[at] |= NETMAP_PASTED_SIDE;
	if (!p->both) { (p->hang ? map : map + cells)[at] = p->hang ? t->e0 : t->e1; return; }
	if (nm_last.pasted && map[at] && t->foot) nm_last.pasted[at] |= NETMAP_PASTED_FOOT;
	if (t->e0) map[at] = t->e0;
	if (t->e1) map[cells + at] = t->e1;
}

/* Whether piece p goes down whole at grid panel (x, y): on the map, on its
 * tile lattice, over nothing its layer holds (the second; the first for
 * what stands under a floor; both for what stands on both). */
static bool side_fits(const SidePiece *p, const SideMap *m, int x, int y) {
	int tw = m->tw, th = m->th;
	const uint16_t *to = p->hang ? m->map : m->map + (size_t)tw * th;
	int A, B, over = 0, top = p->tiles[0].py, foot = top;
	nm_grid_to_panel(x, y, &A, &B);
	int px0 = area_px(tw, nm_place.ex + 32 * A, nm_place.ey + 32 * B), py0 = area_py(th, nm_place.ex + 32 * A, nm_place.ey + 32 * B) - m->lift;
	for (int k = 1; k < p->ntiles; ++k) {
		if (p->tiles[k].py < top) top = p->tiles[k].py;
		if (p->tiles[k].py > foot) foot = p->tiles[k].py;
	}
	for (int k = 0; k < p->ntiles; ++k) {
		int px = px0 + p->tiles[k].px, py = py0 + p->tiles[k].py;
		if (px < 0 || py < 0 || (px & 7) || (py & 7) || px / 8 >= tw || py / 8 >= th) return false;
		size_t at = (size_t)(py / 8) * tw + px / 8;
		/* (nor over a bridge's or a pad's art, set whole: wider than the panels under it) */
		if (nm_last.pasted && nm_last.pasted[at] & (NETMAP_PASTED_PAD | NETMAP_PASTED_STAIR)) return false;
		/* (what stands on both layers or grows on a floor's edge: rules of
		 * their own, kept_free) */
		if (p->both || p->grows) {
			if (!kept_free(p, k, m, to, at)) return false;
			continue;
		}
		/* (what stands under a pad begins in its rim's own tiles, what
		 * stands behind a floor ends in them: its two rows there, a third
		 * of it at most, set over them; anywhere else a tile it would
		 * cover is another floor's, a plateau's underside over the void) */
		bool meets = p->behind ? p->tiles[k].py >= foot - 8 : p->tiles[k].py <= top + 8;
		if (to[at] && (!p->hang || !meets || ++over * 3 > p->ntiles)) return false;
		/* (and where it keeps the first layer's tiles it stood over, a rim's
		 * tab or spikes, round it the picture its map showed: over anything
		 * else it breaks at the tile's edge) */
		if (p->over && !side_shows_same(m->opaque, p->tiles[k].e1, p->tiles[k].e0, m->map[at])) return false;
	}
	return !p->grows || grows_meets(p, m, px0, py0);
}

/* Piece p set at grid panel (x, y), whole or not at all (side_fits).
 * Whether it was. */
static bool side_set(const SidePiece *p, const SideMap *m, int x, int y) {
	if (!side_fits(p, m, x, y)) return false;
	int A, B;
	nm_grid_to_panel(x, y, &A, &B);
	int px0 = area_px(m->tw, nm_place.ex + 32 * A, nm_place.ey + 32 * B), py0 = area_py(m->th, nm_place.ex + 32 * A, nm_place.ey + 32 * B) - m->lift;
	for (int k = 0; k < p->ntiles; ++k) side_put(p, &p->tiles[k], m, (size_t)((py0 + p->tiles[k].py) / 8) * m->tw + (px0 + p->tiles[k].px) / 8);
	return true;
}

/* The piece for grid panel (x, y), by hash h: one of those cut at its
 * neighbourhood, of kind `kind` (0 on a floor's side, 1 under a pad, 2
 * behind a floor), NULL none; of the looks that keep the first layer's
 * tiles (SidePiece.over), only those that fit there. */
static const SidePiece *side_for(const SideBook *b, int kind, int x, int y, unsigned h, const SideMap *m) {
	unsigned f = side_floor(x, y);
	int match[SIDES_MAX], nmatch = 0;
	for (int k = 0; k < b->n; ++k) {
		const SidePiece *p = &b->piece[k];
		/* (the second layer's pieces behind a floor stand behind any
		 * stretch of its upper edge: the panels they draw over void, as
		 * in their maps, whatever floor lies before them; so do those on
		 * both layers, which reach past the nine, as a tank does past its
		 * landing's road) */
		bool any = p->behind && (!p->hang || p->both);
		if (!p->grows && !p->ring_stand && (p->behind ? 2 : p->hang) == kind && (p->floor == f || any) && side_under(p, x, y) && (!p->over || side_fits(p, m, x, y))) match[nmatch++] = k;
	}
	return nmatch ? &b->piece[match[(h >> 4) % (unsigned)nmatch]] : NULL;
}

/* The panels a layer's pieces of what grows on a floor's edge stand on. */
typedef struct { int at[GROWS_A_LAYER][2], n; } Grown;

/* What grows on a floor's edge set at grid panel (x, y): on two panels
 * that fit in three, none a panel from another, as the maps scatter theirs
 * (on every one, a straight edge took one every other panel); the first of
 * those cut at its neighbourhood that fits, from the one the seed picks.
 * NULL none. */
static const SidePiece *grows_set(const SideBook *b, const SideMap *m, int x, int y, Grown *g) {
	unsigned h = (nm_cur->seed ^ (uint32_t)(x * 7919 + y * 104729)) * 2654435761u >> 8;
	if (g->n == GROWS_A_LAYER || (h >> 12) % GROWS_SKIP == 0) return NULL;
	for (int k = 0; k < g->n; ++k)
		if (abs(g->at[k][0] - x) < 2 && abs(g->at[k][1] - y) < 2) return NULL;
	unsigned f = side_floor(x, y);
	int match[SIDES_MAX], nmatch = 0;
	for (int k = 0; k < b->n; ++k)
		if (b->piece[k].grows && b->piece[k].floor == f && side_under(&b->piece[k], x, y)) match[nmatch++] = k;
	for (int i = 0; i < nmatch; ++i) {
		const SidePiece *p = &b->piece[match[((h >> 4) + (unsigned)i) % (unsigned)nmatch]];
		if (!side_set(p, m, x, y)) continue;
		g->at[g->n][0] = x;
		g->at[g->n++][1] = y;
		return p;
	}
	return NULL;
}

/* Piece p set at grid panel (x, y), or where there is none (and the panel
 * is no pad's), what grows on the floor's edge there; the piece set, NULL none. */
static const SidePiece *side_or_grows(const SidePiece *p, const SideBook *b, const SideMap *m, int x, int y, bool hang, Grown *g) {
	if (p) return side_set(p, m, x, y) ? p : NULL;
	return hang ? NULL : grows_set(b, m, x, y, g);
}

/* (debug output) what stands under a pad's panel or behind a floor, or
 * grows on its edge, set at grid panel (x, y) */
static void hang_said(const SidePiece *p, int x, int y) {
	if (!emu_debug_on()) return;
	int A, B;
	nm_grid_to_panel(x, y, &A, &B);
	fprintf(stderr, "  %s at world %d,%d: %d tiles\n", p->grows ? "on the floor's edge" : p->behind ? "behind the floor" : "under the pad's panel",
		nm_place.ex + 32 * A, nm_place.ey + 32 * B, p->ntiles);
}

/* (measuring) the breaks across the edges of a side piece's foot, set
 * whole over the floor's art, are none: its map stands it on a floor of
 * another look (the Aquarium's tanks behind their orange landings), so the
 * layer's floor going on under its foot shows strips no map does, as the
 * landing goes on under it there (docs/world/level-design/side-pieces.md) */
void nm_unfoot_breaks(int tw, int th) {
	uint8_t *b = nm_last.breaks;
	for (int i = 0; b && nm_last.pasted && i < tw * th; ++i) {
		if (!(nm_last.pasted[i] & NETMAP_PASTED_FOOT)) continue;
		/* (its right and lower edges, its left neighbour's right and its upper one's lower) */
		uint8_t *at[4] = { &b[i], &b[i], i % tw ? &b[i - 1] : NULL, i >= tw ? &b[i - tw] : NULL };
		const uint8_t edge[4] = { 1, 2, 1, 2 };
		for (int k = 0; k < 4; ++k) {
			if (!at[k]) continue;
			if (*at[k] & edge[k]) { *at[k] &= (uint8_t)~edge[k]; --tiles_stats.breaks; }
			if (*at[k] & edge[k] << 2) { *at[k] &= (uint8_t)~(edge[k] << 2); --tiles_stats.nicks; }
		}
	}
}

static struct { const SidePiece *p; int X, Y; } side_at[SIDES_A_LAYER + 1];   /* (and the piece in a hole) */
static int nside_at;

/* The area's piece in a walled hole where the generator stood it
 * (PROP_HOLE), whole on the second layer over the floor drawn round and
 * under it, kept with the side pieces for its layer priorities. */
static void paste_hole(const Learned *L, uint16_t *map, int tw, int th) {
	const SidePiece *h = &L->hole;
	if (!h->ntiles) return;
	size_t cells = (size_t)tw * th;
	for (int i = 0; i < nm_cur->nprops && i < MAX_PROPS; ++i) {
		const NetProp *p = &nm_cur->props[i];
		if (p->kind != PROP_HOLE) continue;
		int A, B;
		nm_grid_to_panel(p->x, p->y + p->faces - 1, &A, &B);
		int X = nm_place.ex + 32 * A, Y = nm_place.ey + 32 * B, px0 = area_px(tw, X, Y), py0 = area_py(th, X, Y);
		for (int k = 0; k < h->ntiles; ++k) {
			int px = px0 + h->tiles[k].px, py = py0 + h->tiles[k].py;
			if (px < 0 || py < 0 || (px & 7) || (py & 7) || px / 8 >= tw || py / 8 >= th) continue;
			size_t at = (size_t)(py / 8) * tw + px / 8;
			map[cells + at] = h->tiles[k].e1;
			if (nm_last.pasted) nm_last.pasted[at] |= NETMAP_PASTED_EMBLEM;
		}
		side_at[nside_at].p = h;
		side_at[nside_at].X = X;
		side_at[nside_at++].Y = Y;
		if (emu_debug_on()) fprintf(stderr, "piece in a hole at world %d,%d: %d tiles, %d layer priorities\n", X, Y, h->ntiles, h->nprio);
		return;
	}
}

int nm_sides_set(int i, const SidePiece **p, int *X, int *Y) {
	if (i >= 0 && i < nside_at) { *p = side_at[i].p; *X = side_at[i].X; *Y = side_at[i].Y; }
	return nside_at;
}

int netmap_sides(void) { return nside_at; }

/* Whether grid panel (x, y) is ground floor (side_floor's). */
static bool side_ground(int x, int y) {
	return x >= 0 && y >= 0 && x < MAP_W && y < MAP_H && layer.cell[y][x] != C_VOID && !layer.level[y][x];
}

/* Whether grid panel (x, y) is a walkway's a panel wide running along grid
 * x (dx 1) or y (dy 1): floor with none on either side across it. */
static bool side_walk(int x, int y, int dx, int dy) {
	return side_ground(x, y) && !side_ground(x - dy, y - dx) && !side_ground(x + dy, y + dx);
}

/* The walkway run grid panel (x, y) lies in, two panels long or more, as a
 * hash of its first panel and its way (*d: 0 along grid x, 1 along y); 0
 * none. */
static unsigned side_run(int x, int y, int *d) {
	for (*d = 0; *d < 2; ++*d) {
		int dx = !*d, dy = *d, sx = x, sy = y, n = 1;
		if (!side_walk(x, y, dx, dy)) continue;
		while (side_walk(sx - dx, sy - dy, dx, dy)) sx -= dx, sy -= dy, ++n;
		while (side_walk(sx + n * dx, sy + n * dy, dx, dy)) ++n;
		return n < 2 ? 0 : ((nm_cur->seed ^ (uint32_t)(sx * 7919 + sy * 104729 + *d * 15485863)) * 2654435761u >> 8) | 1;
	}
	return 0;
}

/* (SIDES_RUNS) side_for on grid panel (x, y) of a walkway run of way d,
 * its neighbourhood compared along the run and on the side the piece
 * stands (`kind` 2 behind it, the upper; 0 in front, the lower), whatever
 * lies across the run on the other (a room's corner, a joint's): every look
 * the maps cut beside a catwalk differs there alone. Bit k of a
 * neighbourhood is panel (A + k % 3 - 1, B + k / 3 - 1); a run along grid x
 * runs along B, its upper side A + 1, one along grid y along A, its upper
 * side B - 1. */
static const SidePiece *side_for_run(const SideBook *b, int kind, int x, int y, unsigned h, const SideMap *m, int d) {
	unsigned other = d ? (kind ? 0x1C0u : 0x007u) : (kind ? 0x049u : 0x124u), f = side_floor(x, y) & ~other;
	int match[SIDES_MAX], nmatch = 0;
	for (int k = 0; k < b->n; ++k) {
		const SidePiece *p = &b->piece[k];
		if (!p->ring_stand && (p->behind ? 2 : p->hang) == kind && (p->floor & ~other) == f && side_under(p, x, y) && side_fits(p, m, x, y)) match[nmatch++] = k;
	}
	return nmatch ? &b->piece[match[(h >> 4) % (unsigned)nmatch]] : NULL;
}

#define RUNS_EVERY 2   /* (SIDES_RUNS) a walkway run in this many takes a row behind it */
#define RUNS_LINED 3   /* ... and one of those in this many a row in front too */

/* (SIDES_RUNS) The piece behind free grid panel (x, y), by hash h, and in
 * `front` the one on its side (NULL none), as BN4's Undernet's maps line
 * their catwalks: every other walkway run a horn behind each panel it fits
 * on, a third of those runs one in front too; none elsewhere. */
static const SidePiece *side_pick_run(const SideBook *b, int x, int y, unsigned h, const SideMap *m, const SidePiece **front) {
	int d;
	unsigned r = side_run(x, y, &d);
	*front = NULL;
	if (!r || (r >> 4) % RUNS_EVERY) return NULL;
	if (!((r >> 12) % RUNS_LINED)) *front = side_for_run(b, 0, x, y, h, m, d);
	return side_for_run(b, 2, x, y, h, m, d);
}

/* The piece for free grid panel (x, y), by hash h, NULL none (`near`:
 * within SIDES_APART of one set): under a pad's panel whatever fits; on a
 * floor's side half, apart, or where its look keeps the first layer's
 * tiles, every one where it fits, apart; behind a floor's edge whatever
 * fits in one stretch of four panels square in three, as the maps set
 * theirs in rows (`ringed`: none, nm_paste_rings sets them round the
 * platforms). */
static const SidePiece *side_pick(const SideBook *b, int x, int y, unsigned h, bool near, const SideMap *m, bool ringed) {
	if (hang_free(x, y)) return side_for(b, 1, x, y, h, m);
	const SidePiece *p = near ? NULL : side_for(b, 0, x, y, h, m);
	if (p && !p->over && h % 2) p = NULL;
	unsigned stretch = (nm_cur->seed ^ (uint32_t)(x / 4 * 7919 + y / 4 * 104729)) * 2654435761u >> 8;
	/* (where the area rings its platforms, what stands behind a floor stands
	 * round them alone: nm_paste_rings) */
	return p || stretch % 3 || ringed ? p : side_for(b, 2, x, y, h, m);
}

/* ---- round the platforms (SIDES_STANDS: CopyBot Comp's spikes) ---- */

/* Whether grid panel (x, y) is floor at level lv. */
static bool floor_lv(int x, int y, int lv) {
	return x >= 0 && y >= 0 && x < MAP_W && y < MAP_H && layer.cell[y][x] != C_VOID && layer.level[y][x] == lv;
}

static bool ring_pad(int x, int y) {
	return nm_cur->pad && x >= 0 && y >= 0 && x < nm_cur->gw && y < nm_cur->gh && nm_cur->pad[y * nm_cur->gw + x];
}

/* Whether grid panel (x, y) is floor beside the void or a pad (8 ways): a rim. */
static bool ring_rim(int x, int y) {
	for (int dy = -1; dy <= 1; ++dy)
		for (int dx = -1; dx <= 1; ++dx)
			if (!nm_kind(x + dx, y + dy) || ring_pad(x + dx, y + dy)) return true;
	return false;
}

/* Whether grid panel (x, y) is drawn as a platform where the area tells its
 * floors by shape (TILES_BY_SHAPE, as SIDES_STANDS's CopyBot Comp does,
 * netmap.c's): no walkway's, and floor beside it that is neither a
 * walkway's nor a rim nor a pad's (a room of walkways has none). */
static bool ring_platform(int x, int y) {
	if (nm_walkway(x, y)) return false;
	for (int dy = -1; dy <= 1; ++dy)
		for (int dx = -1; dx <= 1; ++dx)
			if (nm_kind(x + dx, y + dy) && !ring_pad(x + dx, y + dy) && !nm_walkway(x + dx, y + dy) && !ring_rim(x + dx, y + dy)) return true;
	return false;
}

/* Whether grid panel (x, y) is a platform's, at any height, that what
 * stands round a raised floor may stand round: drawn as a platform
 * (no walkway's, nor a room of walkways'), no pad's. */
static bool ring_free(int x, int y) {
	if (x < 1 || y < 1 || x >= MAP_W - 1 || y >= MAP_H - 1 || layer.cell[y][x] != C_PATH || !ring_platform(x, y)) return false;
	return !nm_cur->pad || !nm_cur->pad[y * nm_cur->gw + x];
}

/* Whether the panels piece p draws over are at grid panel (x, y), of level
 * lv, what they are in its map: floor of that level, or none, where no
 * floor of any level shows either (a level drawn `s` panels up the screen
 * more: grid x - s, y - s). */
static bool ring_under(const SidePiece *p, int x, int y, int lv, int s) {
	for (int k = 0; k < p->nunder; ++k) {
		int gx = x + p->under[k][1], gy = y - p->under[k][0];
		if (p->under[k][2]) {
			if (!floor_lv(gx, gy, lv)) return false;
			continue;
		}
		for (int l = 0; l <= 1; ++l)
			if (floor_lv(gx + (l - lv) * s, gy + (l - lv) * s, l)) return false;
	}
	return true;
}

/* The piece standing round (`behind`: behind) the platform at grid panel
 * (x, y) of level lv, by hash h: one cut at its neighbourhood at that
 * level that fits; NULL none. */
static const SidePiece *ring_for(const SideBook *b, bool behind, int x, int y, int lv, unsigned h, const SideMap *m) {
	unsigned f = 0;
	for (int k = 0; k < 9; ++k)
		if (floor_lv(x + k / 3 - 1, y - (k % 3 - 1), lv)) f |= 1u << k;
	int match[SIDES_MAX], nmatch = 0, s = layer.rise >= 64 ? layer.rise / 32 : 1;
	for (int k = 0; k < b->n; ++k) {
		const SidePiece *p = &b->piece[k];
		/* (what stands round a platform where the floor it stood by is
		 * there and the panels it draws over are as in its map, whatever
		 * else lies round its own: its maps' stand by ladders and
		 * walkways' mouths, a layer's by any face) */
		bool by = behind ? p->behind && p->hang && p->floor == f : p->ring_stand && (p->floor & ~f) == 0;
		if (by && ring_under(p, x, y, lv, s) && side_fits(p, m, x, y)) match[nmatch++] = k;
	}
	return nmatch ? &b->piece[match[(h >> 4) % (unsigned)nmatch]] : NULL;
}

#define RING_APART 2   /* panels between the panels two groups stand by: the maps' stand in ones, twos and threes, gaps between */

/* Whether a group may stand by grid panel (x, y): none stands by a panel
 * within RING_APART of it. */
static bool ring_room(uint8_t stood[MAP_H][MAP_W], int x, int y) {
	for (int dy = -RING_APART + 1; dy < RING_APART; ++dy)
		for (int dx = -RING_APART + 1; dx < RING_APART; ++dx)
			if (stood[y + dy][x + dx]) return false;
	return true;
}

/* (SIDES_STANDS) Round every platform of the layer, raised or not, what
 * the maps set round their raised floors: on each of its panels whatever
 * fits there (a group standing by one no nearer than RING_APART to
 * another's), behind its upper edges and standing in front of its faces
 * and beside its corners, as the maps ring theirs (CopyBot Comp's dark
 * crystal spikes). The art alone: the panels are walked as they were. */
static void paste_rings(const Learned *L, SideMap *m) {
	int n[2] = { 0, 0 }, raised = 0;
	static uint8_t stood[MAP_H][MAP_W];
	memset(stood, 0, sizeof stood);
	for (int y = 1; y < MAP_H - 1; ++y)
		for (int x = 1; x < MAP_W - 1; ++x) {
			if (!ring_free(x, y)) continue;
			int lv = layer.level[y][x];
			unsigned h = (nm_cur->seed ^ (uint32_t)(x * 7919 + y * 104729)) * 2654435761u >> 8;
			m->lift = lv ? layer.rise : 0;
			for (int behind = !ring_room(stood, x, y); behind < 2; ++behind) {
				const SidePiece *p = ring_for(&L->sides, behind, x, y, lv, h >> behind, m);
				if (!p || !side_set(p, m, x, y)) continue;
				stood[y][x] = !behind;
				++n[behind];
				raised += lv > 0;
				int A, B;
				nm_grid_to_panel(x, y, &A, &B);
				if (emu_debug_on()) fprintf(stderr, "  %s at world %d,%d level %d: %d tiles\n", behind ? "behind a platform" : "round a platform", nm_place.ex + 32 * A, nm_place.ey + 32 * B, lv, p->ntiles);
			}
		}
	m->lift = 0;
	if (emu_debug_on()) fprintf(stderr, "rings: %d pieces stand round the platforms and %d behind them, %d of them round raised ones\n", n[0], n[1], raised);
}

void nm_paste_sides(const Learned *L, uint16_t *map, int tw, int th) {
	nside_at = 0;
	if (nm_cur->gw != MAP_W) return;
	paste_hole(L, map, tw, th);
	if (!L->sides.n) return;
	int set[SIDES_A_LAYER][2], nset = 0, nhang = 0;
	SideMap m = { map, tw, th, voids_opaque(L->def->xrom, L->def->group, L->def->number), &L->seams, .keep = L->plateau ? nm_last.pasted : NULL };
	Grown grown = { .n = 0 };
	for (int y = 1; y < MAP_H - 1 && nset < SIDES_A_LAYER; ++y)
		for (int x = 1; x < MAP_W - 1 && nset < SIDES_A_LAYER; ++x) {
			unsigned h = (nm_cur->seed ^ (uint32_t)(x * 7919 + y * 104729)) * 2654435761u >> 8;
			bool near = false;
			for (int k = 0; k < nset && !near; ++k) near = abs(set[k][0] - x) < SIDES_APART && abs(set[k][1] - y) < SIDES_APART;
			bool hang = hang_free(x, y);
			if (!hang && !side_free(x, y)) continue;
			/* (BN4's Undernet's horns in rows: the one behind, then the one in front) */
			const SidePiece *front = NULL, *p = L->def->sides & SIDES_RUNS ? side_pick_run(&L->sides, x, y, h, &m, &front) : side_pick(&L->sides, x, y, h, near, &m, L->def->sides & SIDES_STANDS);
			if (p && front && side_set(p, &m, x, y)) ++nhang;
			if (front) p = front;
			if (!(p = side_or_grows(p, &L->sides, &m, x, y, hang, &grown))) continue;
			if (p->hang || p->behind) {
				++nhang;
				hang_said(p, x, y);
				continue;
			}
			int A, B;
			nm_grid_to_panel(x, y, &A, &B);
			side_at[nside_at].p = p;
			side_at[nside_at].X = nm_place.ex + 32 * A;
			side_at[nside_at++].Y = nm_place.ey + 32 * B;
			set[nset][0] = x; set[nset++][1] = y;
		}
	if (emu_debug_on()) {
		fprintf(stderr, "side pieces: %d set and %d under pads or behind floors, of the area's %d\n", nset, nhang, L->sides.n);
		for (int k = 0; k < nside_at; ++k) fprintf(stderr, "  side piece at world %d,%d: %d tiles, %d layer priorities\n", side_at[k].X, side_at[k].Y, side_at[k].p->ntiles, side_at[k].p->nprio);
	}
}

void nm_paste_rings(const Learned *L, uint16_t *map, int tw, int th) {
	if (nm_cur->gw != MAP_W || !(L->def->sides & SIDES_STANDS)) return;
	SideMap m = { map, tw, th, voids_opaque(L->def->xrom, L->def->group, L->def->number), &L->seams, 0 };
	paste_rings(L, &m);
}

bool netmap_prop_navi(int i, int *wx, int *wy, int *tx, int *ty) {
	if (i < 0 || i >= MAX_PROPS || !nm_prop_at[i].ok) return false;
	*wx = nm_prop_at[i].X + nm_prop_at[i].st->navi_x;
	*wy = nm_prop_at[i].Y + nm_prop_at[i].st->navi_y;
	*tx = nm_prop_at[i].st->talk_x;
	*ty = nm_prop_at[i].st->talk_y;
	return true;
}

/* One shade of floor: tiles of the other bank in this one's colours, where
 * its maps draw the same tile in it. */
void nm_rebank_map(const Learned *L, uint16_t *map, size_t cells) {
	const uint8_t *rb = L->rebank;
	if (!rb[0] || !rb[1]) return;
	for (size_t i = 0; i < cells; ++i) {
		uint16_t e = map[i];
		if (e >> 12 == rb[0] && (e & 0x3FF) && L->rebank_to[(e & 0x3FF) >> 3] >> (e & 7) & 1) map[i] = (uint16_t)((e & 0x0FFF) | rb[1] << 12);
	}
}
