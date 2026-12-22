/* The layer's map: SELECT's PET screen over the picture and the second
 * screen's live map (the 3DS's bottom one, issue #9), as far as MegaMan
 * has seen the layer. Visual art, 3D panels and self-signifying pixel-art
 * icons live in director_map_art.c: no bottom text legend is needed, so
 * the full PET viewport goes to the cyberworld map itself. */
#include "director_map.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "boss.h"
#include "cinema.h"
#include "crosstalk.h"
#include "net_crosstalk.h"
#include "director.h"
#include "director_map_art.h"
#include "director_see.h"
#include "director_state.h"
#include "director_way.h"
#include "flags.h"
#include "gfx.h"
#include "guardians.h"
#include "map_divers.h"
#include "net_route.h"
#include "netmap.h"
#include "pet_look.h"
#include "platform.h"
#include "run.h"
#include "save.h"

static bool map_used;   /* the layer's map has been held (SELECT) since the game started */

void map_note_held(bool held) { map_used |= held; }
bool map_was_held(void) { return map_used; }

#define RIVAL_MARK { 255, 92, 170, 255 }

/* Panel (x, y)'s drawn y: lifted when seen on a raised room, flat while unseen. */
static int map_y(const MapView *m, int x, int y) {
	bool raised = x >= 0 && y >= 0 && x < MAP_W && y < MAP_H && D.seen[y][x] && layer.level[y][x] != 0;
	return map_y_raw(m, x, y) - map_elev(m, raised);
}

/* where the ray from MegaMan to (sx, sy) leaves the frame, pad pixels in */
static bool map_edge(const MapView *m, int sx, int sy, int pad, int *ex, int *ey) {
	float sx0 = (float)map_x(m, m->mx, m->my), sy0 = (float)map_y(m, m->mx, m->my);
	float dx = (float)sx - sx0, dy = (float)sy - sy0, t = 1e9f, hx = m->bw * 0.5f - (float)pad, hy = m->bh * 0.5f - (float)pad;
	if (dx > 0) t = fminf(t, ((float)m->ox + hx - sx0) / dx);
	if (dx < 0) t = fminf(t, ((float)m->ox - hx - sx0) / dx);
	if (dy > 0) t = fminf(t, ((float)m->oy + hy - sy0) / dy);
	if (dy < 0) t = fminf(t, ((float)m->oy - hy - sy0) / dy);
	if (!(t > 0 && t < 1e8f)) return false;
	*ex = (int)lroundf(sx0 + dx * t);
	*ey = (int)lroundf(sy0 + dy * t);
	return true;
}

static const SDL_Color map_color[MAP_KEYS] = {
	[MAP_YOU]    = { 255, 255, 255, 255 },
	[MAP_EXIT]   = { 255, 220, 48, 255 },
	[MAP_HEAL]   = { 74, 245, 118, 255 },
	[MAP_SHOP]   = { 255, 174, 36, 255 },
	[MAP_TRADER] = { 255, 126, 208, 255 },
	[MAP_BOSS]   = { 255, 62, 62, 255 },
	[MAP_EVENT]  = { 214, 110, 255, 255 },
	[MAP_RIVAL]  = RIVAL_MARK,
	[MAP_VAULT]  = { 214, 110, 255, 255 },
};

static int map_kind(int type) {
	switch (type) {
	case OBJ_EXIT: case OBJ_RETURN: return MAP_EXIT;
	case OBJ_BOSS: return MAP_BOSS;
	case OBJ_HEAL: return MAP_HEAL;
	case OBJ_SHOP: case OBJ_PROGRAMS: return MAP_SHOP;
	case OBJ_TRADER: case OBJ_BUGTRADER: return MAP_TRADER;
	case OBJ_SECRET_GATE: case OBJ_CHALLENGE: case OBJ_NAVI_GATE: case OBJ_RELAY:
		return MAP_EVENT;
	case OBJ_VAULT: case OBJ_OFFICIAL: return MAP_VAULT;
	case OBJ_DUEL: return MAP_RIVAL;
	default: return -1;
	}
}

/* a mark the map leaves out: a Server's once its battle is taken, ProtoMan's
 * once his duel is done or put off, the guardian's once he is deleted */
bool map_left_out(int type) {
	if (type == OBJ_VAULT) return seen.vault_taken;
	if (type == OBJ_OFFICIAL) return seen.official_taken;
	if (type == OBJ_BOSS) return boss_beaten() && !boss_reward_waiting();
	if (type == OBJ_EXIT || type == OBJ_RETURN) return !boss_exit_open();
	if (type == OBJ_RELAY) return flag_get(LAYER_RELAY_TAKEN_FLAG) || flag_get(LAYER_RELAY_LOST_FLAG);
	if (type != OBJ_CHALLENGE && type != OBJ_DUEL) return false;
	for (int i = 0; i < D.objs.nchoices; ++i)
		if (D.objs.choice[i].type == type && (D.chosen & (1u << i))) return true;
	return type == OBJ_DUEL && layer_objs_duel_later;
}

/* whether layer object i is a Mystery Data the map marks (seen.md_marked) */
static bool map_counted(int i) {
	for (int k = 0; k < D.objs.nmd; ++k)
		if (D.objs.md_obj[k] == i) return seen.md_marked >> k & 1;
	return false;
}

/* panel (x, y) taken into the bounds, as its u = x - y and v = x + y */
static void bounds_take(int x, int y, int *umin, int *umax, int *vmin, int *vmax) {
	int u = x - y, v = x + y;
	if (u < *umin) *umin = u;
	if (u > *umax) *umax = u;
	if (v < *vmin) *vmin = v;
	if (v > *vmax) *vmax = v;
}

/* the panels seen, and what MegaMan senses but has not reached (a reticle
 * where it stands: off the frame, a playtester read its pip on the edge
 * as standing there, session 59), a lock still shut among it; the exit and
 * the guardian stay hidden */
static void map_bounds(int *umin, int *umax, int *vmin, int *vmax) {
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x)
			if (D.seen[y][x] && layer.cell[y][x] != C_VOID) bounds_take(x, y, umin, umax, vmin, vmax);
	for (int i = 0; i < layer.nobj; ++i) {
		const NetObj *o = &layer.obj[i];
		int x = (int)o->x, y = (int)o->y;
		if (!map_counted(i) && (map_kind(o->type) < 0 || map_left_out(o->type) || o->type == OBJ_EXIT || o->type == OBJ_RETURN ||
		    o->type == OBJ_BOSS))
			continue;
		if (x < 0 || y < 0 || x >= MAP_W || y >= MAP_H || D.seen[y][x]) continue;
		bounds_take(x, y, umin, umax, vmin, vmax);
	}
	for (int k = 0; k < layer.nblocks; ++k)
		if (seen.locks >> k & 1 && !D.seen[layer.block[k].y][layer.block[k].x]) bounds_take(layer.block[k].x, layer.block[k].y, umin, umax, vmin, vmax);
}

/* the step as large as lets the floor seen so far fit (8 on the second
 * screen's larger frame, 6 over the picture, 4 at the least), on the
 * seen floor's middle, or on MegaMan when it fits at none */
static void map_view(MapView *m) {
	int umin = m->mx - m->my, umax = umin, vmin = m->mx + m->my, vmax = vmin;
	map_bounds(&umin, &umax, &vmin, &vmax);
	int s = m->bw >= 280 ? 8 : 6;
	while (s > 4 && ((umax - umin) * s + 2 * s + 8 > m->bw || (vmax - vmin) * (s / 2) + s + 14 > m->bh)) s -= 2;
	m->s = s;
	m->ox = m->bx + m->bw / 2;
	m->oy = m->by + m->bh / 2;
	m->cu = (umin + umax) / 2;
	m->cv = (vmin + vmax) / 2;
	if (s == 4 && ((umax - umin) * 4 + 14 > m->bw || (vmax - vmin) * 2 + 12 > m->bh)) {
		m->cu = m->mx - m->my;
		m->cv = m->mx + m->my;
	}
}

/* The way's legs as last worked out, panel to panel, and what they were
 * worked out from (cached so the 3DS bottom screen skips BFS each frame,
 * issue #81). */
#define WAY_LEGS 64
static struct {
	int mx, my, ex, ey, seen;
	uint32_t layer;
	uint64_t gone;
	int n;
	int16_t leg[WAY_LEGS][4];
} way = { .mx = -1 };

static int seen_count(void) {
	int n = 0;
	for (int y = 0; y < MAP_H; ++y)
		for (int x = 0; x < MAP_W; ++x) n += D.seen[y][x] != 0;
	return n;
}

static void way_legs(double wx, double wy, int mx, int my, int ex, int ey) {
	int len;
	way.n = 0;
	if (route_walk_kept(wx, wy, ex, ey, run.layer_seed, &len) < 0) return;
	int cx = mx, cy = my, k = route_walk_len - 1;
	while (k >= 0 && way.n < WAY_LEGS) {
		int x = route_walk[k] % MAP_W, y = route_walk[k] / MAP_W, far = k;
		if (!D.seen[y][x]) break;
		for (int j = k - 1; j >= 0 && j >= k - 12; --j) {
			int jx = route_walk[j] % MAP_W, jy = route_walk[j] / MAP_W;
			if (!D.seen[jy][jx]) break;
			if (route_floor_line(cx, cy, jx, jy)) far = j;
		}
		int fx = route_walk[far] % MAP_W, fy = route_walk[far] / MAP_W;
		int16_t *l = way.leg[way.n++];
		l[0] = (int16_t)cx; l[1] = (int16_t)cy; l[2] = (int16_t)fx; l[3] = (int16_t)fy;
		cx = fx; cy = fy;
		k = far - 1;
	}
}

/* the way on to the exit, or to the guardian while he stands, or as the
 * arrow leads, to the Recovery Mr. Prog first in Heal's green (session 76) */
static void map_way(const MapView *m, int px, int py) {
	int tx = D.objs.exit_x, ty = D.objs.exit_y, ex, ey;
	SDL_Color tc = map_color[MAP_EXIT];
	if (D.objs.guardian.navi && !boss_done()) {
		tx = D.objs.guardian.x;
		ty = D.objs.guardian.y;
		tc = boss_beaten() ? LOOK_EDGE_HI : map_color[MAP_BOSS];
	}
	double wx, wy;
	netmap_grid(px, py, &wx, &wy);
	if (seen.heal) { ex = seen.heal_x; ey = seen.heal_y; tc = map_color[MAP_HEAL]; }
	else if (crosstalk_goal(&ex, &ey)) tc = map_color[MAP_EVENT];
	else if (!netmap_panel(tx, ty, &ex, &ey)) return;
	int nseen = seen_count();
	if (way.mx != m->mx || way.my != m->my || way.ex != ex || way.ey != ey || way.seen != nseen || way.layer != run.layer_seed || way.gone != route_gone) {
		way_legs(wx, wy, m->mx, m->my, ex, ey);
		way.mx = m->mx; way.my = m->my; way.ex = ex; way.ey = ey;
		way.seen = nseen; way.layer = run.layer_seed; way.gone = route_gone;
	}
	map_art_way(m, way.leg, way.n, tc, D.frame);
}

/* one thing standing there, once seen; before, a scanner reticle framing a
 * holographic glyph if MegaMan senses it, or an edge arrow its way */
static void map_mark(const MapView *m, int type, int kind, int x, int y, SDL_Color c) {
	int sx = map_x(m, x, y), sy = map_y(m, x, y), ex, ey;
	if (!D.seen[y][x]) {
		if (type == OBJ_EXIT || type == OBJ_RETURN || type == OBJ_BOSS) return;
		if (map_inside(m, sx, sy, 6)) map_art_sensed(sx, sy, kind, c, D.frame);
		else if (map_edge(m, sx, sy, 4, &ex, &ey)) map_art_arrow(m, ex, ey, 3, c, false, D.frame);
		return;
	}
	if (!map_inside(m, sx, sy, 5)) return;
	if (kind == MAP_VAULT && seen.vault_locked) kind = MAP_SEALED;
	map_art_icon(sx, sy, kind, c, D.frame, true);
}

static void map_marks(const MapView *m, int *gx, int *gy, SDL_Color *gc) {
	bool goal_boss = false;
	for (int i = 0; i < layer.nobj; ++i) {
		const NetObj *o = &layer.obj[i];
		int x = (int)o->x, y = (int)o->y, kind = map_kind(o->type);
		if (kind < 0 || x < 0 || y < 0 || x >= MAP_W || y >= MAP_H || map_left_out(o->type)) continue;
		/* The guardian's red mark goes with him. The way ends on the
		 * crystal until the pick has paid and the pad opens. */
		if (o->type == OBJ_BOSS && boss_reward_waiting()) {
			*gx = x; *gy = y; *gc = LOOK_EDGE_HI; goal_boss = true;
			int sx = map_x(m, x, y), sy = map_y(m, x, y);
			if (map_inside(m, sx, sy, 4)) map_art_crystal(sx - 3, sy - 3, LOOK_EDGE_HI, false, 255, true, D.frame);
			continue;
		}
		if (o->type == OBJ_BOSS) { *gx = x; *gy = y; *gc = map_color[kind]; goal_boss = true; }
		else if (o->type == OBJ_EXIT && !goal_boss) { *gx = x; *gy = y; }
		map_mark(m, o->type, kind, x, y, map_color[kind]);
	}
	int pending = crosstalk_pending();
	for (int k = 0; k < 2; ++k) {
		if (!(pending & (1 << k))) continue;
		const Room *r = &layer.rooms[CT_WEST + k];
		SDL_Color ink = k ? rgba(255, 139, 221, 255) : rgba(86, 247, 255, 255);
		map_mark(m, -1, MAP_EVENT, r->ax, r->ay, ink);
	}
	if (crosstalk_goal(gx, gy)) *gc = map_color[MAP_EVENT];
}

/* the layer's locks still shut, and the flame of darkness while it burns */
static void map_locks(const MapView *m) {
	for (int k = 0; k < layer.nblocks; ++k)
		if (seen.locks >> k & 1) map_mark(m, -1, MAP_EVENT, layer.block[k].x, layer.block[k].y, map_color[MAP_EVENT]);
	if (seen.flame) map_mark(m, -1, MAP_EVENT, (int)layer.obj[D.objs.dark_flame_obj].x, (int)layer.obj[D.objs.dark_flame_obj].y, map_color[MAP_EVENT]);
}

/* the goal while it is unseen: pulsing arrowhead on the frame's edge */
static void map_goal(const MapView *m, int gx, int gy, SDL_Color gc) {
	int ax, ay;
	if (gx < 0 || D.seen[gy][gx] || !map_edge(m, map_x(m, gx, gy), map_y(m, gx, gy), 6, &ax, &ay)) return;
	map_art_arrow(m, ax, ay, 5, gc, true, D.frame);
}

/* The other divers on the layer (the shared dive, issue #728), as the dive
 * lends them while the map is drawn (map_divers.h) */
int (*map_divers)(MapDiver *out, int most);
static struct { MapDiver d[MAP_DIVERS]; int n; } divers;

static void divers_gather(void) { divers.n = map_divers ? map_divers(divers.d, MAP_DIVERS) : 0; }

static void map_round(int x, int y, int r, SDL_Color c) {
	static const int half[3][7] = { { 0, 1, 0 }, { 1, 2, 2, 2, 1 }, { 1, 2, 3, 3, 3, 2, 1 } };
	for (int k = 0; k <= 2 * r; ++k) fill_rect(x - half[r - 1][k], y - r + k, 2 * half[r - 1][k] + 1, 1, c);
}

/* A diver's dot on (x, y): round, keeping docs/online/shared-dive.md's
 * silhouette distinction (crewmates ringed white-in-green, others dimmer). */
static void diver_dot(int x, int y, const MapDiver *d) {
	if (d->crew) {
		map_round(x, y, 3, d->colour);
		map_round(x, y, 2, rgba(6, 14, 32, 255));
		map_round(x, y, 1, WHITE);
	} else {
		map_round(x, y, 3, rgba(6, 14, 32, 255));
		map_round(x, y, 2, d->colour);
	}
}

static void map_divers_draw(const MapView *m) {
	for (int i = 0; i < divers.n; ++i) {
		const MapDiver *d = &divers.d[i];
		int x, y, ex, ey;
		if (!netmap_panel(d->x, d->y, &x, &y)) continue;
		int sx = map_x(m, x, y), sy = map_y(m, x, y);
		if (map_inside(m, sx, sy, 4)) diver_dot(sx, sy, d);
		else if (d->crew && map_edge(m, sx, sy, 4, &ex, &ey)) map_art_arrow(m, ex, ey, 3, d->colour, false, D.frame);
	}
}

/* Mystery Data counters in BN6's crisp ROM chat font (for the map's tucked
 * HUD pill) or bold battle font (for L's gameplay corner overlay). */
static const SDL_Color md_tone[MD_COLOURS] = { { 70, 236, 114, 255 }, { 88, 186, 255, 255 }, { 210, 118, 255, 255 }, { 255, 80, 86, 255 } };

static int md_counts_rom(int x, int y, int a) {
	int w = 0;
	for (int c = 0; c < MD_COLOURS; ++c) {
		if (!seen.md_known[c]) continue;
		char t[12];
		snprintf(t, sizeof t, "%d/%d", seen.md_taken[c], seen.md_known[c]);
		bool done = seen.md_taken[c] >= seen.md_known[c];
		if (w) w += 6;
		if (a > 0) {
			map_art_crystal(x + w, y + 3, md_tone[c], done, a, false, 0);
			look_text(x + w + 9, y, t, done ? rgba(110, 146, 170, (Uint8)a) : LOOK_TEXT, rgba(10, 38, 62, (Uint8)a), TEXT_LEFT);
		}
		w += 9 + look_text_width(t);
	}
	return w;
}

static int md_counts_bold(int x, int y, int a) {
	int w = 0;
	for (int c = 0; c < MD_COLOURS; ++c) {
		if (!seen.md_known[c]) continue;
		char t[12];
		snprintf(t, sizeof t, "%d/%d", seen.md_taken[c], seen.md_known[c]);
		bool done = seen.md_taken[c] >= seen.md_known[c];
		if (w) w += 7;
		if (a > 0) {
			map_art_crystal(x + w, y + 3, md_tone[c], done, a, false, 0);
			text_draw(x + w + 9, y, t, done ? rgba(100, 120, 150, (Uint8)a) : rgba(200, 225, 255, (Uint8)a), TEXT_LEFT);
		}
		w += 9 + text_width(t);
	}
	return w;
}

/* Untaken Mystery Data on the map: faceted glowing MMBN crystals. */
static void map_mystery(const MapView *m) {
	static const SDL_Color on_floor[MD_COLOURS] = { { 74, 242, 118, 255 }, { 164, 232, 255, 255 }, { 214, 118, 255, 255 }, { 255, 80, 86, 255 } };
	for (int k = 0; k < D.objs.nmd; ++k) {
		if (!(seen.md_marked >> k & 1)) continue;
		const NetObj *o = &layer.obj[D.objs.md_obj[k]];
		int x = (int)o->x, y = (int)o->y;
		int sx = map_x(m, x, y), sy = map_y(m, x, y), ex, ey;
		SDL_Color c = on_floor[mystery_index(D.objs.md_colour[k])];
		if (!map_inside(m, sx, sy, 4)) {
			if (map_edge(m, sx, sy, 4, &ex, &ey)) map_art_arrow(m, ex, ey, 3, c, false, D.frame);
			continue;
		}
		map_art_crystal(sx - 3, sy - 3, c, false, 255, true, D.frame);
	}
}

/* L's overlay of the counters, through its words and a few seconds after
 * (seen.counts_a): opposite the HP box. */
void director_draw_counts(void) {
	int a = seen.counts_a, w = a ? md_counts_bold(0, 0, 0) : 0;
	if (!w) return;
	w += 8;
	int x = P.core_x + 240 - w - 3, y = P.core_y + 3;
	fill_rect(x, y, w, TEXT_H + 4, rgba(0, 16, 40, (Uint8)(170 * a / 255)));
	fill_rect(x, y + TEXT_H + 3, w, 1, rgba(120, 248, 255, (Uint8)(200 * a / 255)));
	md_counts_bold(x + 4, y + 2, a);
}

int director_counts_bottom(void) { return seen.counts_a && md_counts_bold(0, 0, 0) ? 3 + TEXT_H + 4 : 0; }

int director_counts_left(void) {
	int w = seen.counts_a ? md_counts_bold(0, 0, 0) : 0;
	return w ? 240 - w - 8 - 3 : 240;
}

/* The layer's place name directly in the PET header band's heavy capitals
 * (no redundant "NET MAP" word, no cramped small-caps pill). */
static void place_title(char *out, size_t n) {
	if (run.side_kind == LAYER_UNDERNET) snprintf(out, n, "UNDERNET");
	else if (run.side_kind == LAYER_SECRET) snprintf(out, n, "SECRET AREA");
	else if (run.side_kind == LAYER_CROSSTALK) snprintf(out, n, "CROSSTALK");
	else if (run.side_kind == LAYER_GLITCH) snprintf(out, n, "LAYER %d?", run.depth);
	else if (run.side_kind == LAYER_BACK) snprintf(out, n, "%s", guardian_area_short(run.biome));
	else if (run.biome == BIOME_NEST) snprintf(out, n, "CYBEAST NEST");
	else snprintf(out, n, "%s %d", guardian_area_short(run.biome), run.depth);
	for (char *p = out; *p; ++p) if (*p >= 'a' && *p <= 'z') *p = (char)(*p - 'a' + 'A');
}

/* Frame the map viewport: full BN6 PET screen on SELECT (`titled`), or the
 * whole body seamlessly inside second_frame on the second screen. */
static MapView map_chrome(int x0, int y0, int w, int h, bool titled) {
	if (!titled) return (MapView){ .bx = x0, .by = y0, .bw = w, .bh = h };
	char title[24];
	place_title(title, sizeof title);
	SDL_Rect body = look_screen(x0, y0, w, h, title);
	SDL_Rect vp = look_box(body.x + 3, body.y + 2, body.w - 6, body.h - 4, LOOK_NAVY);
	return (MapView){ .bx = vp.x, .by = vp.y, .bw = vp.w, .bh = vp.h };
}

/* Tucked BN6-style Mystery Data count pill inside the viewport's top right,
 * rendered in BN6's crisp ROM chat font. */
static void map_md_badge(const MapView *m) {
	int w = md_counts_rom(0, 0, 0);
	if (!w) return;
	int bw = w + 8, bh = 13, bx = m->bx + m->bw - bw - 3, by = m->by + 3;
	map_art_pill(bx, by, bw, bh, rgba(173, 255, 189, 210), rgba(10, 38, 62, 232));
	md_counts_rom(bx + 4, by, 255);
}

/* The layer's map in w x h from (x0, y0): SELECT's over the picture, and
 * the second screen's (the 3DS's bottom one, issue #9), whose frame names
 * the layer (`titled` false). */
static void draw_map(int x0, int y0, int w, int h, bool titled) {
	divers_gather();
	MapView m = map_chrome(x0, y0, w, h, titled);
	const MapPalette *pal = map_art_palette(run.biome, run.side_kind, layer.dark);
	bool has_md = md_counts_rom(0, 0, 0) > 0;
	int px = seen.px, py = seen.py;
	if (!netmap_panel(px, py, &m.mx, &m.my)) {
		map_art_backdrop(&m, pal, D.frame, run.side_kind == LAYER_GLITCH, has_md);
		return;
	}
	map_view(&m);
	map_art_backdrop(&m, pal, D.frame, run.side_kind == LAYER_GLITCH, has_md);
	map_art_panels(&m, pal);
	map_art_features(&m, D.frame);
	map_way(&m, px, py);
	int gx = -1, gy = -1;
	SDL_Color gc = map_color[MAP_EXIT];
	map_mystery(&m);
	map_marks(&m, &gx, &gy, &gc);
	map_locks(&m);
	map_goal(&m, gx, gy, gc);
	map_divers_draw(&m);
	int ms = map_x(&m, m.mx, m.my), mt = map_y(&m, m.mx, m.my);
	if (map_inside(&m, ms, mt, 5)) map_art_megaman(ms, mt, seen.face, D.frame);
	map_md_badge(&m);
}

bool director_map_over(void) { return D.active && !D.town && D.map_shown && seen.on_map; }

void director_draw_map(void) {
	if (!director_map_over()) return;
	draw_map(P.core_x, P.core_y, 240, 160, true);
}

void director_draw_layer_map(int x, int y, int w, int h) {
	if (director_on_layer()) draw_map(x, y, w, h, false);
}
