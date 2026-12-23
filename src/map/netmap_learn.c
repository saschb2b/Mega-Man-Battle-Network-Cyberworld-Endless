/* An area's original maps learned for its layers (netmap.c): their view,
 * their counters, decorations and arrows, kept per area. */
#include "netmap_learn.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn4.h"
#include "debug.h"
#include "panels.h"
#include "tiles_learn.h"

/* ---- helpers ---- */

int nm_floordiv(int a, int b) { return a >= 0 ? a / b : -((-a + b - 1) / b); }

/* Where map a's tiles fall in its panels (world units mod 32, of tile 0's
 * centre). */
static void lattice(const AreaSrc *a, int *fx, int *fy) {
	int u = 4 - a->tw * 4, v = 4 - a->th * 4;
	*fx = ((u - 2 * v) / 2 - a->ex) & 31;
	*fy = ((u + 2 * v) / 2 - a->ey) & 31;
}

/* Whether map b's tiles lie where map a's do in their panels: then a tile
 * of b drawn in a layer made on a's grid shows as it did in b. Tiles step
 * by (4, 4) and (-8, 8) world units. */
static bool aligned(const AreaSrc *a, const AreaSrc *b) {
	int ax, ay, bx, by;
	lattice(a, &ax, &ay);
	lattice(b, &bx, &by);
	for (int i = 0; i < 8; ++i)
		for (int j = 0; j < 4; ++j)
			if (((ax + 4 * i - 8 * j - bx) & 31) == 0 && ((ay + 4 * i + 8 * j - by) & 31) == 0) return true;
	return false;
}

/* A map of the area's own game, BN6's or another's (docs/multirom/). */
/* How deep under a pad's lower edges its stamp is cut: its map's side faces
 * as its first book measured them. */
static int pad_deep(const Learned *L) {
	int deep = L->nbooks ? L->book[0].face : 0;
	return deep > 12 ? deep : 12;
}

static bool load_map(const NetAreaDef *na, int group, int number, AreaSrc *a) {
	return area_src_load_as(na->xrom, group, number, na->recolour, a);
}

/* Seaside 1 draws its boardwalk on the front plane over blue fields.
 * Learn each surface and the joins on it without the other showing
 * through. Keep the original pairs too for transitions between them. */
static void learn_book(const AreaSrc *a, const TileStyle *style, bool split, Learned *L) {
	TileBook *book = &L->book[L->nbooks++];
	if (split && a->layers == 2 && a->front && a->tile[1]) {
		AreaSrc plane;
		tl_plane_begin(a, &plane);
		tiles_learn(&plane, a->stacked ? &plane : a, style, book);
		book->deck = a->stacked && a->level;
		seams_add(&L->seams, &plane, true);
		tl_plane_end(a);
	} else tiles_learn(a, a, style, book);
	seams_add(&L->seams, a, style->background);
	breaks_add(&L->breaks, a);
}

/* Learns the tiles of map `src` and its mirror image, where their tiles
 * line up with the layer's grid (`grid_of`, src itself or another's: its
 * fields alone are read). The mirror is src turned in place and back
 * (area_src_mirror_in): a copy of it took the New 3DS's heap past its size
 * (docs/engine/emulation/3ds-memory.md). */
static void learn_view(AreaSrc *src, const AreaSrc *grid_of, int area, bool own, Learned *L) {
	const NetAreaDef *na = net_area_def(area);
	/* (its own map's pads alone, TILES_PADS_ALONE: its other maps lend all) */
	uint32_t styles = (own ? na->styles : na->styles & ~TILES_PADS_ALONE) | (netmap_whole_forced || (na->lay | netmap_rules_forced) & (LAY_WHOLE | LAY_PADS_WHOLE) ? TILES_WHOLE : 0);
	TileStyle style = { styles, na->walk_styles, na->skip_styles, na->joint_hues, na->bg_in_map, na->glass_edges };
	bool split = src->stacked || (own && na->split_floors);
	if (L->nbooks < MAX_BOOKS && aligned(grid_of, src)) learn_book(src, &style, split, L);
	AreaSrc m;
	if (!area_src_mirror_in(src, &m)) return;
	if (L->nbooks < MAX_BOOKS && aligned(grid_of, &m)) learn_book(&m, &style, split, L);
	area_src_mirror_end(src, &m);
}

/* What view r stands round its raised floor (ring_learn), as it is and
 * mirrored: its maps' spikes stand in front of two of a plateau's four
 * faces, the mirror's in front of the other two. */
static void ring_learn_both(AreaSrc *r, SideBook *out) {
	ring_learn(r, out);
	AreaSrc m;
	if (!area_src_mirror_in(r, &m)) return;
	ring_learn(&m, out);
	area_src_mirror_end(r, &m);
}

/* ... at each of its floor heights: raised floors are drawn higher, so each
 * is learned in a view that brings it down to the ground (made in place,
 * as the mirror is). */
static void learn_map(AreaSrc *src, const AreaSrc *grid_of, int area, int map, Learned *L) {
	bool own = !map;
	rim_learn(&L->rim, src);
	toyrobo_learn(&L->toy, src);
	int count[256] = { 0 }, first = L->nbooks;
	for (int i = 0; src->hz && i < src->hw * src->hh; ++i) count[src->hz[i]]++;
	const NetAreaDef *na = net_area_def(area);
	if (na->plate_layout || na->shape_leads) {
		AreaSrc floor = *src;
		if (src->stacked) floor.idx = src->idx0;
		uint8_t *grid = tiles_src_panels(&floor, na->styles, na->walk_styles, na->skip_styles, na->joint_hues, na->bg_in_map);
		if (grid) {
			layer_measure_plates(&L->plates[map], grid, TILES_SRC_SPAN);
			if ((na->styles & TILES_BRANCHES) == TILES_BRANCHES)
				L->plates[map].street = (uint16_t)layer_street_span(grid, TILES_SRC_SPAN);
		}
		free(grid);
	}
	learn_view(src, grid_of, area, own, L);
	for (int z = 8; z < HEIGHT_UNEVEN; z += 8) {
		if (count[z] < NETMAP_LEVEL_MIN_CELLS) continue;
		AreaSrc r;
		if (!area_src_raise_in(src, z, &r)) continue;
		learn_view(&r, grid_of, area, own, L);
		/* (and what stands under that floor and behind it, where the area
		 * sets such: sides.h; what stands on both layers first, whose looks
		 * are few, the Aquarium's pillars under its pads being more than a
		 * book holds) */
		if (net_area_def(area)->sides & 32) stands_learn(&r, &L->sides);
		if (net_area_def(area)->sides & 2) hangs_learn(&r, &L->sides);
		if (net_area_def(area)->sides & 4) behind_learn(&r, &L->sides);
		if (net_area_def(area)->sides & SIDES_BEHIND_FRONT) sides_learn_behind(&r, &L->sides);
		if (net_area_def(area)->sides & SIDES_STANDS) ring_learn_both(&r, &L->sides);
		area_src_raise_end(src, &r);
	}
	/* (its books are one map's: the layer's lead, netmap.c) */
	for (int k = first; k < L->nbooks; ++k) L->book_map[k] = (uint8_t)map;
}

/* ---- a map's walkways by their look ---- */

#define HUES 13   /* hue buckets 0-11 and grey (tl_style_at) */

/* Where panel (A, B)'s middle at height z is drawn in map a; false off its
 * picture or where nothing is drawn there. */
static bool panel_px(const AreaSrc *a, int A, int B, int z, int *px, int *py) {
	int X = a->ex + 16 + 32 * A, Y = a->ey + 16 + 32 * B;
	*px = area_px(a->tw, X, Y);
	*py = area_py(a->th, X, Y) - z;
	return *px >= 0 && *py >= 0 && *px < a->tw * 8 && *py < a->th * 8 && a->idx[(size_t)*py * a->tw * 8 + *px] != 0;
}

/* Whether panel (A, B) of map a is floor at height z with something drawn
 * at its middle. */
static bool floor_at(const AreaSrc *a, int A, int B, int z) {
	int X = a->ex + 16 + 32 * A, Y = a->ey + 16 + 32 * B, px, py;
	return panel_px(a, A, B, z, &px, &py) && area_src_walled_floor(a, X, Y) == 1 && area_src_height(a, X, Y) == z;
}

/* ... and a walkway's: in no 2 x 2 block of such floor. Its hue bucket, -1
 * where it is none. */
static int walk_hue(const AreaSrc *a, int A, int B, int z) {
	int px, py;
	if (!floor_at(a, A, B, z)) return -1;
	for (int db = -1; db <= 0; ++db)
		for (int da = -1; da <= 0; ++da)
			if (floor_at(a, A + da, B + db, z) && floor_at(a, A + da + 1, B + db, z) && floor_at(a, A + da, B + db + 1, z) && floor_at(a, A + da + 1, B + db + 1, z)) return -1;
	panel_px(a, A, B, z, &px, &py);
	return tl_style_at(a, px, py);
}

/* Map a's walkways at height z by their hue: per bucket, how many panels
 * show it and its longest straight run. */
static void walk_hues(const AreaSrc *a, int z, int count[HUES], int run[HUES]) {
	memset(count, 0, HUES * sizeof *count);
	memset(run, 0, HUES * sizeof *run);
	for (int B = -64; B < 64; ++B)
		for (int A = -64; A < 64; ++A) {
			int h = walk_hue(a, A, B, z);
			if (h < 0) continue;
			count[h]++;
			for (int axis = 0; axis < 2; ++axis) {
				int da = !axis, db = axis, len = 1;
				if (walk_hue(a, A - da, B - db, z) == h) continue;   /* (a run is measured from its first panel) */
				while (walk_hue(a, A + len * da, B + len * db, z) == h) ++len;
				if (len > run[h]) run[h] = len;
			}
		}
}

/* The hues of map a's second look of walkway on the ground, its roads; 0
 * none. Its walkways' own hues are the area's (walk_styles), or where it
 * names none the hue most of its maps' walkways show (`more`: the other
 * maps' counts; BN4's Town Area 3 is mostly road, its walkways Town Area
 * 1's). A road is another hue, none of its platforms' and none next to its
 * walkways' (a shade of the same look: a dark area's blue beside its
 * cyan), that a dozen panels of walkway show, five of them in one straight
 * run: BN4's Park Area's orange (30 panels, a run of 11), its ACDC Area's
 * cyan (15, 8), its Town Area's yellow (20, 5). A joint's or a pattern's
 * hue (BN4's Undernet's steel joints: 42 panels, never 3 in a row; the
 * Undernet's bridges of three hues) is none. */
#define ROAD_PANELS 12
#define ROAD_RUN 5
static bool hues_apart(int h, unsigned own) {
	if (h == 12) return true;
	return !(own >> ((h + 1) % 12) & 1) && !(own >> ((h + 11) % 12) & 1);
}

static uint16_t road_hues(const AreaSrc *a, const NetAreaDef *na, const int more[HUES]) {
	int count[HUES], run[HUES], most = 0;
	walk_hues(a, 0, count, run);
	for (int h = 1; h < HUES; ++h) if (count[h] + more[h] > count[most] + more[most]) most = h;
	unsigned own = na->walk_styles & 0x1FFFu ? na->walk_styles & 0x1FFFu : 1u << most, roads = 0;
	for (int h = 0; h < HUES; ++h)
		if (!((own | na->styles) >> h & 1) && hues_apart(h, own) && count[h] >= ROAD_PANELS && run[h] >= ROAD_RUN) roads |= 1u << h;
	return (uint16_t)roads;
}

/* The walkways of the area's other maps by their hue, added up: each map
 * loaded and let go, before its own is. */
static void more_hues(const NetAreaDef *na, int total[HUES]) {
	memset(total, 0, HUES * sizeof *total);
	for (int k = 0; k < NET_MORE_MAPS && na->more[k][0]; ++k) {
		AreaSrc b;
		int count[HUES], run[HUES];
		if (!load_map(na, na->more[k][0], na->more[k][1], &b)) continue;
		walk_hues(&b, 0, count, run);
		for (int h = 0; h < HUES; ++h) total[h] += count[h];
		area_src_free(&b);
	}
}

/* The area's roads, a second look of walkway, found in its own map
 * (road_hues: BN4's Park Area's orange paths, its ACDC Area's cyan, its
 * Town Area's yellow; no area names them): the map learned again, and its
 * mirror image, with the roads' hues for its walkways' and its walkways'
 * for the floor that lends no tiles; no platform floor of theirs. */
static void learn_roads(AreaSrc *src, int area, const int more[HUES], Learned *L) {
	const NetAreaDef *na = net_area_def(area);
	L->nroads = 0;
	L->road_hues = 0;
	uint16_t roads = road_hues(src, na, more);
	if (emu_debug_on()) fprintf(stderr, "roads area %d: hues %04x\n", area, roads);
	if (!roads) return;
	/* (its panels laid whole, whatever the area's own are: a road's rim is
	 * laid with its panels alone, tilemap.c) */
	uint32_t styles = (na->styles & ~(0x1FFFu | TILES_PADS_ALONE)) | TILES_WHOLE;
	uint16_t skip = na->walk_styles & 0x1FFFu;
	TileStyle style = { styles, roads, skip, 0, na->bg_in_map, false };
	tiles_learn(src, src, &style, &L->road[L->nroads++]);
	AreaSrc m;
	if (!area_src_mirror_in(src, &m)) return;
	if (aligned(src, &m)) tiles_learn(&m, &m, &style, &L->road[L->nroads++]);
	area_src_mirror_end(src, &m);
	/* (a road is one mostly in the open: where three quarters of its
	 * panels lie beside other floor, as BN5's Oran Area's planks between
	 * its hubs, it is laid in scraps) */
	const TilePanels *p = &L->road[0].panels;
	if (p->n * 4 < p->n + p->npart) {
		for (int k = 0; k < L->nroads; ++k) tiles_free(&L->road[k]);
		L->nroads = 0;
	}
	L->road_hues = L->nroads ? roads : 0;
}

/* The Net Dealer's counter, cut from its map facing world +Y (FACES_X) and
 * from that map's mirror image facing world -X (FACES_Y). Its tiles must
 * fall on the layer's lattice (`own`'s) at some small offset (paste). */
static void learn_counter(const int16_t *c, const AreaSrc *own, Learned *L) {
	if (!c[0]) return;
	AreaSrc src, m;
	if (!area_src_load(c[0], c[1], &src)) return;
	props_learn_counter(&src, c[2], c[3], FACES_X, &L->counter[FACES_X]);
	/* (its mirror made in place, src not read again till it is let go) */
	if (area_src_mirror_in(&src, &m)) {
		props_mirror_walls(&src, &m);
		props_learn_counter(&m, -c[3], -c[2], FACES_Y, &L->counter[FACES_Y]);
	}
	/* anchored on a panel corner of the layer (whose lattice is `own`'s:
	 * the same phase whatever the corner), the least move that sets its
	 * tiles on the lattice, along its run before in its depth (its back
	 * row stays on the panel edge the aisle's walls run along) */
	for (int f = 0; f < 2; ++f) {
		PropStamp *st = &L->counter[f];
		if (!st->ok) continue;
		int best = -1;
		for (int dx = -16; dx <= 16; dx += 4)
			for (int dy = -16; dy <= 16; dy += 4) {
				int X = own->ex + dx, Y = own->ey + dy;
				int px = area_px(own->tw, X, Y) + st->tiles[0].px, py = area_py(own->th, X, Y) + st->tiles[0].py;
				if ((px & 7) || (py & 7)) continue;
				int cost = f == FACES_X ? abs(dx) + 4 * abs(dy) : 4 * abs(dx) + abs(dy);
				if (best < 0 || cost < best) { best = cost; L->counter_dx[f] = dx; L->counter_dy[f] = dy; }
			}
		if (best < 0) props_free(st);
	}
	if (emu_debug_on())
		for (int f = 0; f < 2; ++f)
			fprintf(stderr, "counter faces %d ok %d len %d tiles %d walls %d navi %d,%d\n", f, L->counter[f].ok, L->counter[f].len,
				L->counter[f].ntiles, L->counter[f].nwalls, L->counter[f].navi_x, L->counter[f].navi_y);
	if (emu_debug_on())
		for (int f = 0; f < 2; ++f) fprintf(stderr, "counter faces %d moved %d,%d onto the lattice\n", f, L->counter_dx[f], L->counter_dy[f]);
	area_src_mirror_end(&src, &m);
	area_src_free(&src);
}

/* Marks the first-layer tiles `a` draws in palette bank `to`. */
static void rebank_seen(const AreaSrc *a, int to, Learned *L) {
	if (!to) return;
	for (int i = 0; i < a->tw * a->th; ++i)
		if (a->tile[0][i] >> 12 == to && (a->tile[0][i] & 0x3FF)) L->rebank_to[(a->tile[0][i] & 0x3FF) >> 3] |= (uint8_t)(1u << (a->tile[0][i] & 7));
}

/* The area's other maps in the same tiles and colours, for the places its
 * own never shows, on its own map's grid. */
/* map m's free-standing pieces, unless the area sets none (TILES_NO_SCENERY) */
static void learn_decor(const AreaSrc *m, const NetAreaDef *na, Learned *L) {
	if (!(na->styles & TILES_NO_SCENERY)) decor_learn(m, na->bg_in_map, na->scenery_reach, &L->decor);
	/* (and, where its background is its own tiles, what its second layer
	 * draws over its floor: Mr. Weather Comp's low clouds, decor.h) */
	if (!(na->styles & TILES_NO_SCENERY) && na->bg_in_map) decor_learn_floating(m, &L->decor);
	/* (and what it hangs on its floor's sides, where the area sets such: sides.h) */
	if (na->robot_scenery) decor_learn_robot(m, &L->decor);
	if (na->sides & 1) (na->sides & 8 ? sides_learn_under : sides_learn)(m, &L->sides);
	if (na->sides & 4) behind_learn(m, &L->sides);
	if (na->sides & SIDES_BEHIND_FRONT) sides_learn_behind(m, &L->sides);
	if (na->sides & 16) hole_learn(m, &L->hole);
	if (na->sides & 64) {
		uint8_t *panels = tiles_src_panels(m, na->styles, na->walk_styles, na->skip_styles, na->joint_hues, na->bg_in_map);
		if (panels) edges_learn(m, L->book[0].face, panels, &L->sides);
		free(panels);
	}
}

/* (debug output) what area `area` learned */
static void learn_report(int area, const Learned *L) {
	for (int m = 0; (L->def->plate_layout || L->def->shape_leads) && m <= NET_MORE_MAPS; ++m) {
		const PlateProfile *p = &L->plates[m];
		if (p->street) fprintf(stderr, "streets area %d map %d: %u panels\n", area, m, p->street);
		if (p->centres) fprintf(stderr, "plates area %d map %d: %u of %u centres, runs %u %u %u\n",
			area, m, p->plates, p->centres, p->runs[0], p->runs[1], p->runs[2]);
	}
	for (int k = 0; k < L->nroads; ++k)
		fprintf(stderr, "roads area %d book %d: %d pairs, %d panels whole and %d in part, floor %d px down, faces %d px, hanging %d px\n", area, k,
			L->road[k].n, L->road[k].panels.n, L->road[k].panels.npart, L->road[k].dv, L->road[k].face, L->road[k].hang);
	fprintf(stderr, "tiles area %d floor %d px down, faces %d px, hanging %d px, %d books, %d pieces of scenery, its middle's period %dx%d, its looks %d\n",
		area, L->book[0].dv, L->book[0].face, L->book[0].hang, L->nbooks, L->decor.n, L->book[0].pa, L->book[0].pb,
		L->book[0].vary ? L->book[0].vary_first[64] : 0);
	for (int k = 0; k < L->sides.n; ++k) {
		const SidePiece *p = &L->sides.piece[k];
		fprintf(stderr, "side piece area %d look %d: %s, %d tiles, floor %03X, over %d panels, %d layer priorities\n", area, k,
			p->ring_stand ? "stands round a raised floor" : p->behind ? "behind a floor" : p->hang ? "under a raised floor" : "on a floor's side",
			p->ntiles, p->floor, p->nunder, p->nprio);
	}
	for (int d = 0; d < STAIR_DIRS; ++d)
		for (int w = 0; w < STAIR_WIDTHS; ++w) {
			const StairTemplate *t = &L->stairs[d][w];
			fprintf(stderr, "stairs area %d dir %d width %d ok %d rise %d len %d from %02X:%d ramp %d walls %d prio %d tiles %d\n", area, d, w, t->ok,
				t->rise, t->len, t->group, t->number, t->nramp, t->nwalls, t->nprio, t->ntiles);
		}
	for (int d = 0; d < 4; ++d) fprintf(stderr, "arrow panel area %d way %d ok %d tiles %d\n", area, d, L->arrow[d].ok, L->arrow[d].ntiles);
}

/* Map a's arrow panels, the ways not learned yet: BN6's, and BN5's, whose
 * maps mark theirs with the same section-3 values 0x48-0x4F (SciLab 4, End
 * Area 1-3, Oran Area 2, the Undernet 1-3 and Nebula Area 2 and 4:
 * docs/rom/bn5-world.md, Its arrow panels and ramps); the lane on a layer
 * is BN6's own ride either way, its art the area's. */
static void learn_arrows(const AreaSrc *a, Learned *L) {
	for (int d = 0; d < 4; ++d) props_learn_arrow(a, d, &L->arrow[d]);
}

static void learn_more(const AreaSrc *grid, int area, Learned *L) {
	const NetAreaDef *na = net_area_def(area);
	for (int k = 0; k < NET_MORE_MAPS && na->more[k][0]; ++k) {
		AreaSrc b;
		if (!load_map(na, na->more[k][0], na->more[k][1], &b)) continue;
		learn_map(&b, grid, area, k + 1, L);
		comp_more(L->comp, &b);
		learn_decor(&b, na, L);
		rebank_seen(&b, na->rebank[1], L);
		for (int o = 0; o < 3 && !na->xrom; ++o)
			if (!L->ornament[o].ok && aligned(grid, &b)) props_learn_ornament(&b, nm_ornament_tile[o], &L->ornament[o]);
		/* (its pads' tiles too, where its own map's all have a bridge
		 * beside them there) */
		if (na->pad_hues && aligned(grid, &b)) props_learn_pad(&b, na->pad_hues, pad_deep(L), na->pad_arcs, &L->pad);
		/* (its emblem, where its own map draws none: BN4's Undernet's
		 * plain plates, crossed in another of its maps) */
		if (na->emblem && !L->emblem.ok && aligned(grid, &b)) props_learn_floor_emblem(&b, na->emblem, &L->emblem);
		if (aligned(grid, &b)) learn_arrows(&b, L);
		/* (and its stairs of the ways and widths its own map lacks) */
		stairs_learn(&b, grid->ex, grid->ey, L->stairs, emu_debug_on());
		area_src_free(&b);
	}
	/* (and the arrow panels of its maps listed for them alone, and their
	 * stairs: Green Area 2's, in Green Area 1's tiles) */
	for (int k = 0; k < 2 && na->arrow_maps[k][0]; ++k) {
		AreaSrc b;
		if (!load_map(na, na->arrow_maps[k][0], na->arrow_maps[k][1], &b)) continue;
		if (aligned(grid, &b)) learn_arrows(&b, L);
		stairs_learn(&b, grid->ex, grid->ey, L->stairs, emu_debug_on());
		area_src_free(&b);
	}
	/* (and the side pieces of those listed for them alone, and what they
	 * set behind their floors where the area takes that: Undernet Zero's
	 * bowls behind edges are Undernet 1's and 3's) */
	for (int k = 0; k < 2 && na->sides & 1 && na->side_maps[k][0]; ++k) {
		AreaSrc b;
		if (!load_map(na, na->side_maps[k][0], na->side_maps[k][1], &b)) continue;
		sides_learn(&b, &L->sides);
		if (na->sides & SIDES_BEHIND_FRONT) sides_learn_behind(&b, &L->sides);
		/* (and their stairs: Undernet 1's two-by-two for Undernet Zero,
		 * whose own climb three panels wide) */
		stairs_learn(&b, grid->ex, grid->ey, L->stairs, emu_debug_on());
		area_src_free(&b);
	}
}

/* The books settled, once all are learned; whether its maps have pads. */
static void settle(Learned *L) {
	for (int k = 0; k < L->nbooks; ++k) panels_settle(&L->book[k].panels);
	for (int k = 0; k < L->nroads; ++k) panels_settle(&L->road[k].panels);
	L->pads_seen = false;
	for (int k = 0; k < L->nbooks; ++k)
		for (int i = 0; i < L->book[k].n && !L->pads_seen; ++i) L->pads_seen = L->book[k].cand[i].pad;
}

/* The props on the area's floors: the pads' centrepieces (BN6's tiles), the
 * emblem, the pads, the arrows, the rebanked tiles and Green's bushes. */
static void learn_props(AreaSrc *a, const NetAreaDef *na, Learned *L) {
	for (int k = 0; k < 3 && !na->xrom; ++k) props_learn_ornament(a, nm_ornament_tile[k], &L->ornament[k]);
	if (na->emblem) props_learn_floor_emblem(a, na->emblem, &L->emblem);
	if (na->pad_hues) props_learn_pad(a, na->pad_hues, pad_deep(L), na->pad_arcs, &L->pad);
	learn_arrows(a, L);
	L->rebank[0] = na->rebank[0];
	L->rebank[1] = na->rebank[1];
	rebank_seen(a, na->rebank[1], L);
	if (na->looks & (1u << LOOK_TREE) && na->looks & (1u << LOOK_GIANT_TREE))   /* (Green's) */
		for (int k = 0; k < 2; ++k) props_learn_void_art(a, k ? 0x361 : 0x292, &L->bush[k]);
}

bool nm_learn(int area, Learned *L) {
	const NetAreaDef *na = net_area_def(area);
	AreaSrc a;
	int more[HUES];
	if (!na) return false;
	more_hues(na, more);
	if (!load_map(na, na->group, na->number, &a)) return false;
	L->ex = a.ex; L->ey = a.ey; L->tw = a.tw; L->th = a.th;
	L->desc = L->src_desc = a.desc; L->coord_slot = a.coord_slot;
	/* (another game's area takes over a BN6 map: its slots are BN6's) */
	L->other = na->xrom != 0;
	L->def = na;
	if (L->other ? !area_src_slots(na->over[0], na->over[1], &L->desc, &L->coord_slot)
		: na->host && !area_src_slots(na->group, na->host - 1, &L->desc, &L->coord_slot)) { area_src_free(&a); return false; }
	L->nbooks = 0;
	learn_map(&a, &a, area, 0, L);
	L->bn4_net = bn4_net_learn(&a);
	L->circuit = circuit_learn(&a);
	L->comp = comp_learn(&a);
	L->plateau = plateau_learn(&a);
	learn_roads(&a, area, more, L);
	learn_decor(&a, na, L);
	if (!na->xrom && na->group == 0x82 && na->number == 2) L->judge = judge_tree_learn(&a);
	stairs_learn(&a, a.ex, a.ey, L->stairs, emu_debug_on());
	learn_props(&a, na, L);
	if (emu_debug_on()) fprintf(stderr, "emblem area %d ok %d tiles %d\n", area, L->emblem.ok, L->emblem.ntiles);
	/* the colours its floors show (an area's maps share its palette) */
	static uint8_t seen[TILE_COLOURS];
	memset(seen, 0, sizeof seen);
	int own = L->nbooks;
	for (int k = 0; k < own; ++k) tiles_colours(&L->book[k], seen);
	/* pads in the look of the other maps' pads alone, where the own map's
	 * small platforms are something else (Robot Control Comp 2's conveyor) */
	if (na->styles & TILES_MORE_PADS)
		for (int k = 0; k < own; ++k) tiles_drop_pads(&L->book[k]);
	/* (its own map's grid alone from here, freed before the others load: a
	 * map, its mirror and the own map at once took a New 3DS's memory) */
	AreaSrc grid = { .tw = a.tw, .th = a.th, .ex = a.ex, .ey = a.ey };
	area_src_free(&a);
	learn_counter(na->counter, &grid, L);
	learn_more(&grid, area, L);
	L->nwalks = na->styles & TILES_PADS_ALONE ? L->nbooks - own : 0;
	if (emu_debug_on()) fprintf(stderr, "pad stamp area %d ok %d tiles %d, %d panels beside its lower sides\n", area, L->pad.ok, L->pad.ntiles, L->pad.low);
	/* but not their pieces in colours this one's floors never show: another
	 * surface's (Central Area 2's raised plateau, yellow where Central's
	 * fields are green; an Undernet map's raised grey court), which fit some
	 * joins and dead ends better than the area's own tiles and stand out
	 * there, unless the area takes those colours too */
	for (int k = own; k < L->nbooks; ++k)
		if (!L->book[k].deck) tiles_other_colours(&L->book[k], seen, !(na->styles & TILES_MORE_COLOURS));
	settle(L);
	if (emu_debug_on()) learn_report(area, L);
	return true;
}

/* The stairs the area can draw: two panels wide and one (bit per
 * STAIR_UP_*), their lengths and their rise; whether its originals raise
 * every platform they can over the walkways (Green's, CopyBot Comp's: its
 * platforms drawn apart, its ladders learned). A way with a stair two wide
 * keeps to it (Sky's: its one-wide stairs stand among Sky Area 1's
 * catwalks at 32 and 64, and cut whole they came out notched where the
 * catwalks' faces hang under their foot; docs/world/level-design/heights.md). */
void nm_kit_stairs(const Learned *L, LayerKit *kit) {
	for (int d = 0; d < STAIR_DIRS; ++d)
		for (int w = 0; w < STAIR_WIDTHS; ++w) {
			const StairTemplate *t = &L->stairs[d][w];
			if (!t->ok || (w == STAIR_NARROW && L->stairs[d][STAIR_WIDE].ok)) continue;
			if (w == STAIR_WIDE) kit->stair_dirs |= 1u << d;
			else kit->stair_narrow |= 1u << d;
			kit->stair_len[d][w] = (uint8_t)t->len;
			kit->rise = t->rise;
		}
	kit->terraced = L->def->apart == NET_APART_PLATFORMS && kit->stair_narrow;
}

/* The layer's lead: one of the area's maps, by the layer's seed, whose
 * books come before the others', so its looks win where two maps' tiles
 * fit alike (the first book's panel, the first book's pair at the same
 * distance: panels_lay.c, tiles_pick.c). An area's own map led every
 * layer, and its layers all took the one look; now its own or one of those
 * its definition allows (NetAreaDef.leads: the maps that as the lead drew
 * its layers no worse, docs/world/level-design/lead-map.md). The books in
 * that order into `led`, with the bridge books last. Return the ground count. */
int netmap_lead_forced = -1;
bool netmap_whole_forced;
unsigned netmap_rules_forced;   /* (dev) every layer led by this map, whatever is allowed */

static int nm_leads(unsigned mask, int *may) {
	int n = 0;
	may[n++] = 0;
	for (int m = 1; m <= NET_MORE_MAPS; ++m)
		if (mask >> (m - 1) & 1) may[n++] = m;
	return n;
}

int nm_lead_books(const Learned *L, TileBook led[MAX_BOOKS], int *ndeck) {
	int may[1 + NET_MORE_MAPS], n = nm_leads(L->def->leads, may), nled = 0;
	int lead = netmap_lead_forced >= 0 ? netmap_lead_forced : may[nm_cur->seed % (uint32_t)n];
	for (int pass = 0; pass < 2; ++pass)
		for (int k = 0; k < L->nbooks; ++k)
			if (!L->book[k].deck && (L->book_map[k] == lead) == !pass) led[nled++] = L->book[k];
	*ndeck = 0;
	for (int k = 0; k < L->nbooks; ++k)
		if (L->book[k].deck) led[nled + (*ndeck)++] = L->book[k];
	return nled;
}

/* Town borrows streets and squares from different maps. A map with
 * no platform centres has no vote on their size. Use the base map's
 * proportion there, keeping each lead's own lengths for the side paths. */
void nm_kit_profiles(const Learned *L, LayerKit *kit) {
	_Static_assert(LAYER_LEADS == 1 + NET_MORE_MAPS, "one profile per possible lead");
	if (!L->def->plate_layout && !L->def->shape_leads) return;
	int may[LAYER_LEADS];
	uint16_t street = 0;
	kit->nleads = nm_leads(L->def->leads | L->def->shape_leads, may);
	for (int k = 0; k < kit->nleads; ++k) {
		const PlateProfile *p = &L->plates[may[k]];
		if (p->street > street) street = p->street;
	}
	for (int k = 0; k < kit->nleads; ++k) {
		PlateProfile *p = &kit->plates[k];
		*p = L->plates[may[k]];
		p->stations = L->def->xrom == 1 + XROM_BN4_RED_SUN_US && L->def->group == BN4_GROUP_TOY && !L->def->number;
		if (street && !p->centres) {
			p->centres = L->plates[0].centres;
			p->plates = L->plates[0].plates;
		}
		p->street = street;
	}
}

void nm_kit_hole(const Learned *L, LayerKit *kit) {
	/* (grid x runs along world Y, grid y against world X: the hole's lowest
	 * panel is its box's lowest x and highest y) */
	const SidePiece *h = &L->hole;
	if (!h->ntiles || !h->hole[0] || !h->hole[1]) return;
	kit->hole_w = h->hole[1];
	kit->hole_h = h->hole[0];
	for (int k = 0; k < h->nunder && kit->nhole_under < 16; ++k) {
		int8_t *u = kit->hole_under[kit->nhole_under++];
		u[0] = h->under[k][1];
		u[1] = (int8_t)-h->under[k][0];
		u[2] = h->under[k][2];
	}
}

/* What `L` learned, freed: the area is learned afresh where it is asked
 * for again */
void nm_forget(Learned *L) {
	for (int k = 0; k < MAX_BOOKS; ++k) tiles_free(&L->book[k]);
	for (int k = 0; k < 2; ++k) tiles_free(&L->road[k]);
	seams_free(&L->seams);
	breaks_add(&L->breaks, NULL);
	decor_free(&L->decor);
	free(L->judge);
	free(L->circuit);
	free(L->comp);
	free(L->plateau);
	free(L->bn4_net);
	free(L->toy);
	for (int k = 0; k < L->sides.n; ++k) { free(L->sides.piece[k].tiles); free(L->sides.piece[k].prio); }
	free(L->sides.piece);
	free(L->hole.tiles);
	free(L->hole.prio);
	stairs_free(L->stairs);
	PropStamp *stamps[] = { &L->counter[0], &L->counter[1], &L->ornament[0], &L->ornament[1], &L->ornament[2], &L->bush[0],
		&L->bush[1], &L->emblem, &L->pad, &L->arrow[0], &L->arrow[1], &L->arrow[2], &L->arrow[3] };
	for (size_t i = 0; i < sizeof stamps / sizeof *stamps; ++i) props_free(stamps[i]);
	memset(L, 0, sizeof *L);
}
