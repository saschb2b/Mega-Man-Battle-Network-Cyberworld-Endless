/* A layer's landmarks and props (docs/world/level-design/props.md): the
 * area's emblems, a shop's counter, the landmark in its best room, the rows
 * of trees, braziers and graves, the signs, as the originals stand them. */
#include "net_landmarks.h"

#include <stdlib.h>

#include "game.h"
#include "net_gen.h"
#include "net_signature.h"

/* ---- Props (docs/world/level-design/props.md) ---- */

/* An emblem on (x, y): ground floor all round, nothing standing there. */
static void emblem_at(int x, int y) {
	if (layer.nprops >= MAX_PROPS || x < 1 || y < 1 || x >= MAP_W - 1 || y >= MAP_H - 1 || ng_object_at(x, y) || ng_near_stair(x, y)) return;
	for (int dy = -1; dy <= 1; ++dy)
		for (int dx = -1; dx <= 1; ++dx)
			if (layer.cell[y + dy][x + dx] != C_PATH || layer.level[y + dy][x + dx]) return;
	/* (rooms that overlap set theirs apart) */
	for (int i = 0; i < layer.nprops; ++i)
		if (layer.props[i].kind == PROP_EMBLEM && abs(layer.props[i].x - x) <= 1 && abs(layer.props[i].y - y) <= 1) return;
	layer.props[layer.nprops++] = (NetProp){ PROP_EMBLEM, 0, x, y, 1, -1 };
}

/* The area's emblem in the floor, as the Graveyard's maps set their
 * crosses: on a small room's middle panel, and on a bigger one in two rows
 * alongside its middle line (its holes, where it has them), two panels to
 * either side, every second or third panel along, from the middle out. */
void ng_emblems(const LayerKit *kit) {
	if (!kit || !kit->emblem) return;
	for (int i = 0; i < layer.nrooms; ++i) {
		const Room *r = &layer.rooms[i];
		int cx = r->x + r->w / 2, cy = r->y + r->h / 2;
		if (r->w <= 5 && r->h <= 5) { emblem_at(cx, cy); continue; }
		bool along_x = r->w >= r->h;
		int len = along_x ? r->w : r->h, step = len <= 7 ? 2 : 3, reach = len / 2 / step;
		for (int side = -2; side <= 2; side += 4)
			for (int k = -reach; k <= reach; ++k)
				emblem_at(along_x ? cx + k * step : cx + side, along_x ? cy + side : cy + k * step);
	}
}

#define MAX_COUNTER 4   /* panels */
#define HOLE_COVERED 2  /* ng_reserved: a cell a hole's piece draws over */

/* within a cell of a stair's block: its landing stays open */
bool ng_near_stair(int x, int y) {
	for (int i = 0; i < layer.nstairs; ++i)
		if (x >= layer.stair[i].x - 1 && x <= layer.stair[i].x + stair_w(&layer.stair[i]) && y >= layer.stair[i].y - 1 && y <= layer.stair[i].y + stair_h(&layer.stair[i])) return true;
	return false;
}

bool ng_object_at(int x, int y) {
	for (int i = 0; i < layer.nobj; ++i)
		if ((int)layer.obj[i].x == x && (int)layer.obj[i].y == y) return true;
	return false;
}

/* Whether a sprite prop stands in room m or within two panels of it: its
 * landmark, set before the services (a counter beside it crowded it). */
static bool room_propped(const Room *m) {
	for (int i = 0; i < layer.nprops; ++i) {
		const NetProp *p = &layer.props[i];
		if (p->kind == PROP_SPRITE && p->x >= m->x - 2 && p->x < m->x + m->w + 2 && p->y >= m->y - 2 && p->y < m->y + m->h + 2) return true;
	}
	return false;
}

/* A counter's run: `len` panels from u0 along its edge, v0 its back edge's
 * line, facing `faces`. */
typedef struct { int faces, len, u0, v0; } CounterRun;

/* Whether the counter fits room m there: for each panel along it the void
 * behind its aisle (the rim), the aisle and the counter's own panels free
 * ground floor (into xs, ys: *nb), and the floor before it free to talk
 * from. */
static bool counter_fits(const Room *m, const CounterRun *c, int *xs, int *ys, int *nb) {
	*nb = 0;
	for (int t = 0; t < c->len; ++t)
		/* d -1 behind the aisle (void: the rim), 0 the aisle, 1 the counter, 2 before it */
		for (int d = -1; d <= 2; ++d) {
			int x = c->faces == FACES_X ? c->v0 + d : c->u0 + t, y = c->faces == FACES_X ? c->u0 + t : c->v0 + d;
			if (x < 0 || y < 0 || x >= MAP_W || y >= MAP_H) { if (d != -1) return false; continue; }
			if (d == -1) { if (layer.cell[y][x] != C_VOID) return false; continue; }
			if (layer.cell[y][x] != C_PATH || layer.level[y][x] || ng_near_stair(x, y) || ng_object_at(x, y) || (x == m->ax && y == m->ay)) return false;
			if (d == 2) { if (!ng_cell_free(x, y)) return false; continue; }
			xs[*nb] = x; ys[(*nb)++] = y;
		}
	return !ng_cuts(*nb, xs, ys);
}

/* The counter set: the aisle walled off, the counter's panels floor under
 * its own walls, the service in the aisle behind its middle; NULL (nothing
 * changed) where the map has no room for the object. */
static NetObj *counter_set(int type, const CounterRun *c, const int *xs, const int *ys, int nb) {
	for (int i = 0; i < nb; ++i) layer.cell[ys[i]][xs[i]] = (uint8_t)(i % 2 == 0 ? C_SOLID : C_PROPPED);
	int tm = (c->len - 1) / 2;
	NetObj *o = ng_add_obj(type, c->faces == FACES_X ? c->v0 : c->u0 + tm, c->faces == FACES_X ? c->u0 + tm : c->v0);
	if (!o) {
		for (int i = 0; i < nb; ++i) layer.cell[ys[i]][xs[i]] = C_PATH;
		return NULL;
	}
	layer.props[layer.nprops] = (NetProp){ PROP_COUNTER, c->faces, c->faces == FACES_X ? c->v0 + 1 : c->u0, c->faces == FACES_X ? c->u0 : c->v0 + 1, c->len, 0 };
	o->prop = layer.nprops++;
	return o;
}

/* A counter in room r for a service of `type` to stand behind, as the
 * originals set their Net Dealers' capsules and NetCafe desks: one panel in
 * from a back edge (grid -x or -y, the top of the screen), facing the
 * camera, with the aisle behind it on the platform's rim (the navi's place,
 * walled off), centred along that edge, and the floor before it free to
 * talk from; nothing it closes off may be cut from the rest, and none in
 * the room of the layer's landmark. The object stands in the aisle behind
 * the counter's middle; NULL where the room has no such place. */
NetObj *ng_counter(int r, int type, const LayerKit *kit) {
	const Room *m = &layer.rooms[r];
	if (!kit || layer.nprops >= MAX_PROPS || (kit->counter_len[0] <= 0 && kit->counter_len[1] <= 0) || room_propped(m)) return NULL;
	int first = rng_range(0, 1);
	for (int k = 0; k < 2; ++k) {
		CounterRun c = { first ^ k, kit->counter_len[first ^ k], 0, 0 };
		/* u along the run, v in depth from the back edge: FACES_X runs along y */
		int span = c.faces == FACES_X ? m->h : m->w, deep = c.faces == FACES_X ? m->w : m->h;
		if (c.len <= 0 || c.len > MAX_COUNTER || c.len > span || deep < 3) continue;
		int u_base = c.faces == FACES_X ? m->y : m->x, mid = (span - c.len) / 2;
		c.v0 = c.faces == FACES_X ? m->x : m->y;
		for (int j = 0; j <= span - c.len; ++j) {
			int off = mid + ((j & 1) ? (j + 1) / 2 : -(j / 2)), xs[2 * MAX_COUNTER], ys[2 * MAX_COUNTER], nb;   /* from the middle outwards */
			c.u0 = u_base + off;
			if (off >= 0 && off <= span - c.len && counter_fits(m, &c, xs, ys, &nb)) return counter_set(type, &c, xs, ys, nb);
		}
	}
	return NULL;
}

bool ng_prop_at_cell(int x, int y) {
	/* (and the cells a hole's piece draws over, floor or void) */
	if (x >= 0 && y >= 0 && x < MAP_W && y < MAP_H && ng_reserved[y][x] == HOLE_COVERED) return true;
	for (int i = 0; i < layer.nprops; ++i) {
		const NetProp *p = &layer.props[i];
		if (p->kind == PROP_SPRITE && p->x == x && p->y == y) return true;
	}
	return false;
}

static bool add_sprite(int look, int x, int y) {
	if (layer.nprops >= MAX_PROPS) return false;
	layer.props[layer.nprops++] = (NetProp){ PROP_SPRITE, 0, x, y, 1, look };
	return true;
}

/* A room's back edge, along its -x side (s 0) or -y side (s 1), where it is
 * the platform's rim: the longest run of its edge cells with floor on them
 * (at ground level, with no object and no counter) and void past them.
 * Cell u of it lies at edge(s, u), the void past it at past(s, u). */
typedef struct { int s, v, u0, len; } Rim;
static void edge_cell(const Room *m, int s, int u, int *x, int *y) { *x = s == 0 ? m->x : u; *y = s == 0 ? u : m->y; }
static void past_cell(const Room *m, int s, int u, int k, int *x, int *y) { *x = s == 0 ? m->x - k : u; *y = s == 0 ? u : m->y - k; }

static Rim back_rim(const Room *m, int s) {
	Rim best = { s, 0, 0, 0 };
	int span = s == 0 ? m->h : m->w, base = s == 0 ? m->y : m->x, streak = 0;
	for (int i = 0; i <= span; ++i) {
		bool ok = false;
		if (i < span) {
			int ex, ey, px, py, qx, qy;
			edge_cell(m, s, base + i, &ex, &ey);
			past_cell(m, s, base + i, 1, &px, &py);
			past_cell(m, s, base + i, 2, &qx, &qy);
			/* (void two deep: not a gap between platforms) */
			ok = ng_floor_cell(ex, ey) && !layer.level[ey][ex] && !ng_object_at(ex, ey) && ng_void_cell(px, py) && ng_void_cell(qx, qy);
		}
		if (ok) { ++streak; continue; }
		if (streak > best.len) { best.len = streak; best.u0 = base + i - streak; }
		streak = 0;
	}
	return best;
}

/* Whether a room may carry a set: no counter in it or beside it. */
static bool room_bare(const Room *m) {
	for (int y = m->y - 1; y <= m->y + m->h; ++y)
		for (int x = m->x - 1; x <= m->x + m->w; ++x)
			if (x >= 0 && y >= 0 && x < MAP_W && y < MAP_H && (layer.cell[y][x] == C_SOLID || layer.cell[y][x] == C_PROPPED)) return false;
	return true;
}

/* A walled hole of n cells in a row along the floor (grid x for dir 0, y
 * for 1) from (x, y): floor all round it (the originals' statues and
 * stones stand in the floor's middle), clear of objects, walkway mouths
 * and the way, and cutting nothing off. */
static bool anchor_at(int x, int y) {
	for (int r = 0; r < layer.nrooms; ++r)
		if (layer.rooms[r].ax == x && layer.rooms[r].ay == y) return true;
	return false;
}

static bool hole_fits(int x, int y, int n, int dir) {
	int xs[4], ys[4];
	for (int i = 0; i < n; ++i) {
		int cx = dir == 0 ? x + i : x, cy = dir == 0 ? y : y + i;
		if (!ng_floor_cell(cx, cy) || layer.level[cy][cx] || ng_near_stair(cx, cy) || !ng_cell_free(cx, cy) || ng_beside_narrow(cx, cy) ||
		    anchor_at(cx, cy) || ng_far_from_way(cx, cy) < 1) return false;
		for (int dy = -1; dy <= 1; ++dy)
			for (int dx = -1; dx <= 1; ++dx) {
				int nx = cx + dx, ny = cy + dy;
				bool in_row = dir == 0 ? (ny == cy && nx >= x && nx < x + n) : (nx == cx && ny >= y && ny < y + n);
				if (!in_row && (!ng_floor_cell(nx, ny) || layer.level[ny][nx])) return false;
			}
		xs[i] = cx; ys[i] = cy;
	}
	return !ng_cuts(n, xs, ys);
}

static void wall_off(int x, int y, int n, int dir, int look) {
	for (int i = 0; i < n; ++i) {
		int cx = dir == 0 ? x + i : x, cy = dir == 0 ? y : y + i;
		layer.cell[cy][cx] = C_SOLID;
		add_sprite(look, cx, cy);
	}
}

/* The statue's footprint (issue #1019): its pedestal, drawn 12 lower than
 * its panel and wider than one, covers that panel and the three in front
 * of it (grid +x, +y and both), so those it covers on the floor are walled
 * off and MegaMan walks round it as round a brazier. A panel of it on the
 * floor must be free, off the way, and cut nothing off. */
static const int statue_foot[4][2] = { { 0, 0 }, { 1, 0 }, { 0, 1 }, { 1, 1 } };

static bool statue_cell_ok(int x, int y) {
	return !layer.level[y][x] && !ng_near_stair(x, y) && ng_cell_free(x, y) && !ng_beside_narrow(x, y) && !anchor_at(x, y) && ng_far_from_way(x, y) >= 1;
}

/* Whether the statue fits at (x, y): each panel of its footprint void or
 * free floor; in the floor (`hole`: every panel of it floor) with floor
 * all round the footprint, as the originals' statues stand in holes. */
static bool statue_fits(int x, int y, bool hole) {
	int xs[4], ys[4], n = 0;
	if (x < 1 || y < 1 || x + 2 >= MAP_W || y + 2 >= MAP_H) return false;
	for (int k = 0; k < 4; ++k) {
		int cx = x + statue_foot[k][0], cy = y + statue_foot[k][1];
		if (!hole && ng_void_cell(cx, cy)) continue;
		if (!ng_floor_cell(cx, cy) || !statue_cell_ok(cx, cy)) return false;
		xs[n] = cx; ys[n++] = cy;
	}
	for (int dy = -1; dy <= 2 && hole; ++dy)
		for (int dx = -1; dx <= 2; ++dx)
			if (!ng_floor_cell(x + dx, y + dy) || layer.level[y + dy][x + dx]) return false;
	return !n || !ng_cuts(n, xs, ys);
}

/* The statue at (x, y), the floor of its footprint walled off. */
static void statue_at(int x, int y) {
	for (int k = 0; k < 4; ++k) {
		int cx = x + statue_foot[k][0], cy = y + statue_foot[k][1];
		if (ng_floor_cell(cx, cy)) layer.cell[cy][cx] = C_SOLID;
	}
	add_sprite(LOOK_STATUE, x, y);
}

/* The landmark's set an area's looks give: Green's giant cybertree, the
 * Undernet's statue, the Graveyard's monument; where the area has only
 * cybertrees, an avenue of them framing the layer's signature (as Green Area
 * 2's frame its giant tree); -1 none. */
enum { SET_AVENUE = LOOK_COUNT };
static int landmark_set(const LayerKit *kit) {
	if (kit->looks & (1u << LOOK_GIANT_TREE)) return LOOK_GIANT_TREE;
	if (kit->looks & (1u << LOOK_STATUE)) return LOOK_STATUE;
	if (kit->looks & (1u << LOOK_MONUMENT)) return LOOK_MONUMENT;
	/* Give Seaside's board first choice of the field's two back rims,
	 * before a counter fills one of them. */
	if (layer.waterfront && (kit->looks & (1u << LOOK_BBS))) return LOOK_BBS;
	return kit->looks & (1u << LOOK_TREE) && layer.sig_room >= 0 ? SET_AVENUE : -1;
}

/* Mirrored pairs of trees past the rim from `mid` out, up to four, where
 * they keep two panels from the way; how many pairs. */
static int avenue(const Room *m, const Rim *rim, int mid, int from) {
	int pairs = 0;
	for (int k = from; k < from + 4; ++k) {
		int a = mid - k, b = mid + k, ax, ay, bx, by;
		if (a < rim->u0 || b >= rim->u0 + rim->len) break;
		past_cell(m, rim->s, a, 1, &ax, &ay);
		past_cell(m, rim->s, b, 1, &bx, &by);
		if (ng_far_from_way(ax, ay) < 2 || ng_far_from_way(bx, by) < 2 || ng_prop_at_cell(ax, ay) || ng_prop_at_cell(bx, by)) break;
		add_sprite(LOOK_TREE, ax, ay);
		add_sprite(LOOK_TREE, bx, by);
		++pairs;
	}
	return pairs;
}

static bool board_at(int x, int y) {
	return ng_far_from_way(x, y) >= 2 && !ng_prop_at_cell(x, y) && add_sprite(LOOK_BBS, x, y);
}

/* The set at `mid` of a room's back rim, where it fits: the giant tree in
 * the floor one panel in from the rim with its avenue past it; the statue
 * past the rim between two braziers; the monument or board past it; an avenue alone
 * of two pairs or more, a panel's gap in its middle. */
static bool landmark_at(const LayerKit *kit, int set, const Room *m, const Rim *rim, int mid) {
	int px, py;
	past_cell(m, rim->s, mid, 1, &px, &py);
	if (set == LOOK_BBS) return board_at(px, py);
	if (set == SET_AVENUE) {
		int ax, ay;
		past_cell(m, rim->s, mid - 2, 1, &ax, &ay);
		if (mid - 2 < rim->u0 || mid + 2 >= rim->u0 + rim->len || ng_far_from_way(ax, ay) < 2) return false;
		return avenue(m, rim, mid, 1) > 0;
	}
	if (set == LOOK_GIANT_TREE) {
		int hx, hy;
		edge_cell(m, rim->s, mid, &hx, &hy);
		if (rim->s == 0) ++hx; else ++hy;
		if (!hole_fits(hx, hy, 1, 0)) return false;
		wall_off(hx, hy, 1, 0, LOOK_GIANT_TREE);
		avenue(m, rim, mid, 1);
		return true;
	}
	if (set != LOOK_STATUE) add_sprite(set, px, py);
	else if (statue_fits(px, py, false)) statue_at(px, py);
	else return false;
	if (set == LOOK_STATUE && kit->looks & (1u << LOOK_BRAZIER)) {
		int ax, ay, bx, by;
		past_cell(m, rim->s, mid - 2, 1, &ax, &ay);
		past_cell(m, rim->s, mid + 2, 1, &bx, &by);
		add_sprite(LOOK_BRAZIER, ax, ay);
		add_sprite(LOOK_BRAZIER, bx, by);
	}
	return true;
}

typedef struct { int r, score; Rim rim; } Spot;

/* Whether the layer's signature holds the set: the giant tree its grove
 * alone and the statue its court (Green Area 1's fields have no tree, and
 * the Undernet's crosses keep their shape plain), the monument and the
 * avenues any. */
static bool sig_takes(int set) {
	return layer.sig_room >= 0 && (set == LOOK_GIANT_TREE ? layer.sig == SIG_GROVE : set == LOOK_STATUE ? layer.sig == SIG_COURT : true);
}

/* The rooms' back rims the set may stand at, best first: the layer's
 * signature where it holds the set (docs/world/level-design/identity.md), then
 * big rooms, long rims, far from the way, but a signature that does not;
 * an avenue at the signature alone. How many. */
static int landmark_spots(int set, Spot *cand) {
	int need = set == LOOK_STATUE || set == SET_AVENUE ? 5 : 3, nc = 0;
	for (int r = 1; r < layer.nrooms; ++r) {
		const Room *m = &layer.rooms[r];
		bool sig = r == layer.sig_room;
		/* (the exit's room keeps clear of it, but the signature's: its exit
		 * stands at its middle, the set at its back) */
		if ((set == SET_AVENUE && !sig) || (sig && !sig_takes(set)) || (r == layer.exit_room && !sig) || r == layer.arena || m->kind == ROOM_PAD ||
		    m->w * m->h < 12 || !room_bare(m)) continue;
		for (int s = 0; s < 2; ++s) {
			Rim rim = back_rim(m, s);
			if (rim.len < need) continue;
			int ex, ey;
			edge_cell(m, s, rim.u0 + rim.len / 2, &ex, &ey);
			int away = ng_far_from_way(ex, ey);
			if (away < 1) continue;
			cand[nc].r = r;
			cand[nc].rim = rim;
			cand[nc++].score = sig * 10000 + m->w * m->h * 4 + rim.len * 8 + (away > 6 ? 6 : away) * 10;
		}
	}
	for (int i = 1; i < nc; ++i)
		for (int j = i; j > 0 && cand[j].score > cand[j - 1].score; --j) {
			Spot t = cand[j]; cand[j] = cand[j - 1]; cand[j - 1] = t;
		}
	return nc;
}

/* The statue in the signature's floor where no rim of it holds one: in a
 * walled hole in its back third, one or two panels in from a back edge,
 * the braziers in holes beside its footprint where they fit, as most
 * of BN6's statues stand in holes inside their platforms (docs/
 * docs/world/level-design/props.md); a court the catwalks or the lattice run close
 * round has no rim with the void two deep past it. */
static bool statue_in_floor(const LayerKit *kit, const Room *m) {
	for (int s = 0; s < 2; ++s)
		for (int k = 1; k <= 2; ++k) {
			int span = s == 0 ? m->h : m->w, base = s == 0 ? m->y : m->x;
			for (int j = 0; j < span; ++j) {
				int u = base + span / 2 + ((j & 1) ? (j + 1) / 2 : -(j / 2)), x = s == 0 ? m->x + k : u, y = s == 0 ? u : m->y + k;
				if (!statue_fits(x, y, true)) continue;
				statue_at(x, y);
				/* (mirrored about its footprint, two panels wide) */
				for (int e = -2; e <= 3 && kit->looks & (1u << LOOK_BRAZIER); e += 5) {
					int bx = s == 0 ? x : x + e, by = s == 0 ? y + e : y;
					if (hole_fits(bx, by, 1, 0)) wall_off(bx, by, 1, 0, LOOK_BRAZIER);
				}
				return true;
			}
		}
	return false;
}

/* The layer's landmark (one set piece, at the back of its signature, else
 * of its biggest room off the way): Green's giant cybertree in the floor
 * with an avenue of trees past the rim on both sides of it, mirrored; the
 * Undernet's statue past the rim between two braziers, mirrored (else in
 * the signature's floor); the Graveyard's monument or Seaside's board
 * past the rim; an avenue in Central and Sky. Returns the room it stands
 * in, or -1. */
int ng_landmark(const LayerKit *kit) {
	int set = landmark_set(kit);
	if (set < 0) return -1;
	Spot cand[MAX_ROOMS * 2];
	int nc = landmark_spots(set, cand);
	for (int c = 0; c < nc; ++c) {
		const Room *m = &layer.rooms[cand[c].r];
		const Rim *rim = &cand[c].rim;
		int mid0 = rim->u0 + rim->len / 2, half = set == LOOK_STATUE ? 2 : 1;
		/* (where the signature has no rim for the statue, its floor before
		 * another room's rim) */
		if (set == LOOK_STATUE && cand[c].r != layer.sig_room && sig_takes(set) && statue_in_floor(kit, &layer.rooms[layer.sig_room])) return layer.sig_room;
		/* the middle of the rim, else the nearest place along it the set fits */
		for (int j = 0; j < 2 * rim->len; ++j) {
			int mid = mid0 + ((j & 1) ? (j + 1) / 2 : -(j / 2));
			if (mid - half < rim->u0 || mid + half >= rim->u0 + rim->len) continue;
			if (landmark_at(kit, set, m, rim, mid)) return cand[c].r;
		}
	}
	return set == LOOK_STATUE && sig_takes(set) && statue_in_floor(kit, &layer.rooms[layer.sig_room]) ? layer.sig_room : -1;
}

/* ---- What stands in a walled hole (docs/world/level-design/side-pieces.md, What stands in a walled hole) ---- */

#define HOLE_ROOM 16   /* cells a room holds at least to take a hole's piece */

/* Whether the hole's box from (x, y) lies in room m with ground floor all
 * round it, off the way, free, cutting nothing off; its cells into xs, ys. */
static bool hole_ring_fits(const LayerKit *kit, const Room *m, int x, int y, int *xs, int *ys) {
	int w = kit->hole_w, h = kit->hole_h, n = 0;
	if (x - 1 < m->x || y - 1 < m->y || x + w >= m->x + m->w || y + h >= m->y + m->h) return false;
	for (int j = y - 1; j <= y + h; ++j)
		for (int i = x - 1; i <= x + w; ++i) {
			if (!ng_floor_cell(i, j) || layer.level[j][i] || ng_near_stair(i, j) || ng_object_at(i, j)) return false;
			if (i < x || j < y || i >= x + w || j >= y + h) continue;
			if (!ng_cell_free(i, j) || ng_beside_narrow(i, j) || anchor_at(i, j) || ng_far_from_way(i, j) < 1) return false;
			xs[n] = i; ys[n++] = j;
		}
	return !ng_cuts(n, xs, ys);
}

/* Whether cell (i, j) is what the piece needs under it: void where its
 * map is void; where floor, free ground floor or void. */
static bool hole_under_ok(int i, int j, bool floor) {
	if (i < 0 || j < 0 || i >= MAP_W || j >= MAP_H || ng_void_cell(i, j)) return true;
	return floor && layer.cell[j][i] == C_PATH && !layer.level[j][i] && !ng_object_at(i, j) && !ng_near_stair(i, j);
}

/* Whether the hole's box from (x, y) fits room m, and every cell round it
 * the piece draws over is as it is in its map (a roof that reaches over the
 * void past a rim needs that void; where it reaches over floor the map's
 * layer priorities put MegaMan behind it, and a layer's floor may end
 * there). */
static bool hole_fits_piece(const LayerKit *kit, const Room *m, int x, int y) {
	int xs[16], ys[16];
	if (!hole_ring_fits(kit, m, x, y, xs, ys)) return false;
	for (int k = 0; k < kit->nhole_under; ++k) {
		int i = x + kit->hole_under[k][0], j = y + kit->hole_h - 1 + kit->hole_under[k][1];
		bool inside = i >= x && j >= y && i < x + kit->hole_w && j < y + kit->hole_h;
		if (!inside && !hole_under_ok(i, j, kit->hole_under[k][2])) return false;
	}
	return true;
}

/* The area's piece in a walled hole as the layer's landmark, as End Area 2
 * stands its pagoda in the middle of a pad: in the best room that holds it
 * whole (the signature first, then big rooms far from the way; not the
 * arrival's, the exit's, the arena or a pad), its hole walled off and the
 * cells it draws over kept clear of objects and set pieces. Returns its
 * room, or -1. */
int ng_landmark_hole(const LayerKit *kit) {
	if (!kit || !kit->hole_w || !kit->hole_h || layer.nprops >= MAX_PROPS) return -1;
	int best = -1, bx = 0, by = 0, room = -1;
	for (int r = 1; r < layer.nrooms; ++r) {
		const Room *m = &layer.rooms[r];
		if (r == layer.exit_room || r == layer.arena || m->kind == ROOM_PAD || m->w * m->h < HOLE_ROOM || !room_bare(m)) continue;
		for (int y = m->y + 1; y + kit->hole_h < m->y + m->h; ++y)
			for (int x = m->x + 1; x + kit->hole_w < m->x + m->w; ++x) {
				if (!hole_fits_piece(kit, m, x, y)) continue;
				int away = ng_far_from_way(x, y), score = (r == layer.sig_room) * 10000 + m->w * m->h * 4 + (away > 6 ? 6 : away) * 10;
				if (score > best) { best = score; bx = x; by = y; room = r; }
			}
	}
	if (room < 0) return -1;
	for (int j = by; j < by + kit->hole_h; ++j)
		for (int i = bx; i < bx + kit->hole_w; ++i) layer.cell[j][i] = C_SOLID;
	for (int k = 0; k < kit->nhole_under; ++k) {
		int i = bx + kit->hole_under[k][0], j = by + kit->hole_h - 1 + kit->hole_under[k][1];
		if (i >= 0 && j >= 0 && i < MAP_W && j < MAP_H) ng_reserved[j][i] = HOLE_COVERED;
	}
	layer.props[layer.nprops++] = (NetProp){ PROP_HOLE, kit->hole_h, bx, by, kit->hole_w, -1 };
	return room;
}

/* Whether void panel (x, y) is a set piece's: a Rush gap's or an
 * invisible path's, which a prop past a rim must keep out of. */
static bool piece_void(int x, int y) {
	const NetGap *runs[MAX_GAPS + MAX_PATHS];
	int n = 0;
	for (int k = 0; k < layer.ngaps; ++k) runs[n++] = &layer.gap[k];
	for (int k = 0; k < layer.npaths; ++k) runs[n++] = &layer.path[k];
	for (int k = 0; k < n; ++k)
		for (int j = 0; j <= runs[k]->len + 1; ++j)
			if (abs(runs[k]->x + dir_dx[runs[k]->dir] * j - x) <= 1 && abs(runs[k]->y + dir_dy[runs[k]->dir] * j - y) <= 1) return true;
	return false;
}

bool layer_landmark_void(int *x, int *y) {
	/* (the monument's place, read off the layer as built: the best room's
	 * back rim, its middle off the way, the void a panel past it) */
	ng_route_distances();
	int best = -1, best_x = 0, best_y = 0;
	for (int r = 1; r < layer.nrooms; ++r) {
		const Room *m = &layer.rooms[r];
		if (r == layer.exit_room || r == layer.arena || m->kind == ROOM_PAD || m->w * m->h < 12 || !room_bare(m)) continue;
		for (int s = 0; s < 2; ++s) {
			Rim rim = back_rim(m, s);
			int ex, ey, px, py;
			if (rim.len < 3) continue;
			edge_cell(m, s, rim.u0 + rim.len / 2, &ex, &ey);
			past_cell(m, s, rim.u0 + rim.len / 2, 1, &px, &py);
			int away = ng_far_from_way(ex, ey), score = m->w * m->h * 4 + rim.len * 8 + (away > 6 ? 6 : away) * 10;
			if (away < 1 || piece_void(px, py) || score <= best) continue;
			best = score; best_x = px; best_y = py;
		}
	}
	*x = best_x; *y = best_y;
	return best >= 0;
}

/* Rows of three a panel apart, as the originals line up their trees past a
 * rim and their gravestones in one walled hole of three panels. */
/* A row of three trees past a room's back rim, as Green's originals line
 * theirs up. */
static bool tree_row(const Room *m) {
	int s = rng_range(0, 1);
	Rim rim = back_rim(m, s);
	if (rim.len < 3) rim = back_rim(m, s ^ 1);
	if (rim.len < 3) return false;
	int mid = rim.u0 + rim.len / 2, ok = 1, xs[3], ys[3];
	for (int k = -1; k <= 1; ++k) {
		past_cell(m, rim.s, mid + k, 1, &xs[k + 1], &ys[k + 1]);
		ok &= ng_far_from_way(xs[k + 1], ys[k + 1]) >= 2 && !ng_prop_at_cell(xs[k + 1], ys[k + 1]);
	}
	if (!ok) return false;
	for (int k = 0; k < 3; ++k) add_sprite(LOOK_TREE, xs[k], ys[k]);
	return true;
}

/* A row of two or three braziers past a room's back rim, as the Undernet's
 * originals line theirs up: the flames of hatred a number door counts
 * (issue #47). */
static bool brazier_row(const Room *m) {
	int s = rng_range(0, 1), len = 2 + rng_range(0, 1);
	Rim rim = back_rim(m, s);
	if (rim.len < len) rim = back_rim(m, s ^ 1);
	if (rim.len < len) return false;
	int first = rim.u0 + (rim.len - len) / 2, xs[3], ys[3];
	for (int k = 0; k < len; ++k) {
		past_cell(m, rim.s, first + k, 1, &xs[k], &ys[k]);
		if (ng_far_from_way(xs[k], ys[k]) < 2 || ng_prop_at_cell(xs[k], ys[k])) return false;
	}
	for (int k = 0; k < len; ++k) add_sprite(LOOK_BRAZIER, xs[k], ys[k]);
	return true;
}

void ng_rows(const LayerKit *kit, int skip, const int *order, int n) {
	int trees = 0, graves = 0, fires = 0;
	for (int i = 0; i < n; ++i) {
		int r = order[i];
		const Room *m = &layer.rooms[r];
		if (r == skip || r == 0 || r == layer.arena || !room_bare(m)) continue;
		if (!(kit->looks & (1u << LOOK_TREE)) && (kit->looks & (1u << LOOK_BRAZIER)) && fires < 3 && m->w * m->h >= 9 && brazier_row(m)) {
			++fires;
			continue;
		}
		if ((kit->looks & (1u << LOOK_TREE)) && trees < 2 && m->w * m->h >= 9 && tree_row(m)) {
			++trees;
			continue;
		}
		if ((kit->looks & (1u << LOOK_GRAVE)) && graves < 2 && m->w >= 5 && m->h >= 5) {
			int dir = rng_range(0, 1);
			for (int tries = 0; tries < 12; ++tries) {
				int x = m->x + 1 + rng_range(0, m->w - 3 - (dir == 0 ? 2 : 0)), y = m->y + 1 + rng_range(0, m->h - 3 - (dir == 1 ? 2 : 0));
				if (!hole_fits(x, y, 3, dir)) continue;
				wall_off(x, y, 3, dir, LOOK_GRAVE);
				++graves;
				break;
			}
		}
	}
}

/* The WELCOME sign past the rim beside a counter's aisle, at its end, as
 * the originals' NetCafes set theirs by the way in; the BBS past a big
 * room's rim. */
void ng_signs(const LayerKit *kit, int skip, const int *order, int n) {
	for (int i = 0; i < layer.nprops && (kit->looks & (1u << LOOK_SIGN)); ++i) {
		const NetProp *p = &layer.props[i];
		if (p->kind != PROP_COUNTER) continue;
		int cand[2][2];
		if (p->faces == FACES_X) { cand[0][0] = p->x - 2; cand[0][1] = p->y + p->len; cand[1][0] = p->x - 2; cand[1][1] = p->y - 1; }
		else { cand[0][0] = p->x + p->len; cand[0][1] = p->y - 2; cand[1][0] = p->x - 1; cand[1][1] = p->y - 2; }
		for (int k = 0; k < 2; ++k)
			if (ng_void_cell(cand[k][0], cand[k][1]) && !ng_prop_at_cell(cand[k][0], cand[k][1])) { add_sprite(LOOK_SIGN, cand[k][0], cand[k][1]); break; }
	}
	if (!(kit->looks & (1u << LOOK_BBS)) || (skip >= 0 && landmark_set(kit) == LOOK_BBS)) return;
	/* (the layer's signature's first, where it has one: Seaside's great
	 * field with its board) */
	for (int i = -1; i < n; ++i) {
		int r = i < 0 ? layer.sig_room : order[i];
		const Room *m = &layer.rooms[r < 0 ? 0 : r];
		if (r < 0 || r == skip || (i >= 0 && r == layer.sig_room) || m->w * m->h < 12 || !room_bare(m)) continue;
		Rim rim = back_rim(m, rng_range(0, 1));
		if (rim.len < 3) continue;
		int x, y;
		past_cell(m, rim.s, rim.u0 + rim.len / 2, 1, &x, &y);
		if (board_at(x, y)) return;
	}
}

/* The panel at the landmark's foot, in front of it where it can be (BN6's
 * Central Area 3 keeps its purple data beneath the statue). */
bool ng_landmark_foot(int *ox, int *oy) {
	static const int d4[4][2] = { { 1, 0 }, { 0, 1 }, { -1, 0 }, { 0, -1 } };
	/* (the statue's past its footprint, two panels wide) */
	static const int fore[4][2] = { { 2, 0 }, { 0, 2 }, { 2, 1 }, { 1, 2 } };
	for (int i = 0; i < layer.nprops; ++i) {
		const NetProp *p = &layer.props[i];
		if (p->kind != PROP_SPRITE || (p->look != LOOK_GIANT_TREE && p->look != LOOK_STATUE && p->look != LOOK_MONUMENT)) continue;
		for (int k = 0; k < 4; ++k) {
			const int *d = p->look == LOOK_STATUE ? fore[k] : d4[k];
			int x = p->x + d[0], y = p->y + d[1];
			if (x < 0 || y < 0 || x >= MAP_W || y >= MAP_H || layer.cell[y][x] != C_PATH || layer_on_way(x, y)) continue;
			if (ng_cell_free(x, y) && !ng_behind_gap(x, y) && !ng_near_talker(x, y) && !ng_cuts_way(x, y)) { *ox = x; *oy = y; return true; }
		}
	}
	return false;
}
