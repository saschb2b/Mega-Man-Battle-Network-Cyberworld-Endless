/* ToyRobo Comp. The upper plane carries an unbroken track above the
 * pink paths. Learn its bends separately and keep the framed landings
 * whole. See docs/world/level-design/roads.md. */
#include "toyrobo.h"

#include <stdlib.h>

#include "bn4.h"
#include "netmap_parts.h"
#include "voids.h"

enum { PLAIN, BUTTON, RIB, PINKS };
enum { DR = 1, DL = 2, UL = 4, UR = 8 };
typedef struct { uint16_t e[10][16]; } Rail;
typedef struct { uint16_t e[16][13]; } Station;
typedef struct { uint16_t e[3][4]; } Join;
struct ToyRobo {
	Join edge[PINKS][2], pair[PINKS][PINKS], through[PINKS];
	Rail rail[16];
	Station blue, red, green, upper, lower, ribs;
	bool second, ready;
};

static uint16_t tile(const AreaSrc *a, int plane, int x, int y, bool flip) {
	uint16_t e = a->tile[plane][y * a->tw + x];
	return flip && (e & 0x3FF) ? e ^ 0x400 : e;
}

/* A 32 x 16 rectangle holds two half panels and the seam between
 * them. Keep the hanging edge below the outer ones as well. */
static void join(Join *p, const AreaSrc *a, int x, int y, bool flip) {
	for (int j = 0; j < 3; ++j)
		for (int i = 0; i < 4; ++i)
			p->e[j][i] = tile(a, 0, x / 8 + (flip ? -1 - i : i), y / 8 + j, flip);
}

static void rail(Rail *p, const AreaSrc *a, int plane, int x, int y, bool flip) {
	for (int j = 0; j < 10; ++j)
		for (int i = 0; i < 16; ++i)
			p->e[j][i] = tile(a, plane, x / 8 + (flip ? 7 - i : i - 8), y / 8 + j - 4, flip);
}

/* Keep one side of the station. Reflect it to give any face either
 * the uninterrupted rim or the opening onto a path. */
static void station(Station *p, const AreaSrc *a, int plane, int x, int y, bool left) {
	for (int j = 0; j < 16; ++j)
		for (int i = 0; i < 13; ++i)
			p->e[j][i] = tile(a, plane, x / 8 + (left ? -1 - i : i), y / 8 + j - 6, left);
}

/* Source pixels on the atlas's two planes (docs/rom/bn4.md,
 * ToyRobo Comp). No map entries survive eviction of this area. */
void toyrobo_learn(ToyRobo **kit, const AreaSrc *a) {
	if (a->rom != 1 + XROM_BN4_RED_SUN_US || a->group != BN4_GROUP_TOY || a->number > 2 || a->layers != 2) return;
	if (!a->number && !*kit && a->tw == 154 && a->th == 110) {
		ToyRobo *t = *kit = calloc(1, sizeof *t);
		if (!t) return;
		join(&t->edge[PLAIN][0], a, 408, 144, false);
		join(&t->edge[PLAIN][1], a, 184, 368, true);
		join(&t->through[PLAIN], a, 408, 192, false);
		join(&t->edge[BUTTON][0], a, 312, 96, false);
		join(&t->edge[BUTTON][1], a, 312, 112, true);
		join(&t->edge[RIB][0], a, 344, 112, false);
		join(&t->edge[RIB][1], a, 344, 128, true);
		join(&t->pair[PLAIN][PLAIN], a, 376, 144, false);
		join(&t->pair[BUTTON][RIB], a, 312, 112, false);
		join(&t->pair[RIB][PLAIN], a, 344, 128, false);
		join(&t->pair[PLAIN][RIB], a, 344, 416, false);
		join(&t->pair[RIB][BUTTON], a, 312, 208, false);
		station(&t->blue, a, 0, 248, 176, true);
		station(&t->ribs, a, 0, 248, 176, false);
		station(&t->red, a, 0, 536, 224, false);
		station(&t->green, a, 1, 696, 336, false);
		station(&t->upper, a, 1, 696, 336, true);
		rail(&t->rail[DR | DL], a, 1, 728, 224, false);
		rail(&t->rail[DL | UR], a, 1, 344, 416, false);
		rail(&t->rail[DR | UL], a, 1, 344, 416, true);
	} else if (a->number == 1 && *kit && a->tw == 152 && a->th == 108) {
		ToyRobo *t = *kit;
		join(&t->pair[BUTTON][PLAIN], a, 208, 384, false);
		join(&t->through[BUTTON], a, 176, 464, true);
		join(&t->pair[PLAIN][BUTTON], a, 144, 448, false);
		rail(&t->rail[DR | UR], a, 1, 368, 208, false);
		rail(&t->rail[DL | UL], a, 1, 368, 208, true);
		station(&t->lower, a, 1, 976, 160, true);
		t->second = true;
	} else if (a->number == 2 && *kit && (*kit)->second && a->tw == 152 && a->th == 112) {
		rail(&(*kit)->rail[UL | UR], a, 0, 496, 656, false);
		(*kit)->ready = true;
	}
}

typedef struct { int u, v; } Point;
typedef struct {
	const ToyRobo *kit;
	const uint64_t *opaque;
	uint16_t *map;
	int tw, th;
	bool flat;
	uint8_t track[MAP_H][MAP_W], path[MAP_H][MAP_W], pad[MAP_H][MAP_W];
} Floor;

static Point centre(const Floor *f, int x, int y) {
	int wx, wy;
	netmap_world(x, y, &wx, &wy);
	int height = !f->flat && nm_kind(x, y) == K_RAISED ? nm_cur->rise : 0;
	return (Point){ area_px(f->tw, wx, wy) / 8, (area_py(f->th, wx, wy) + 4 - height) / 8 };
}

/* A third piece can touch an edge already shared by two others.
 * Keep the backing floor whenever the upper two leave pixels clear. */
static void put(const Floor *f, int u, int v, uint16_t e, bool over) {
	if (u < 0 || v < 0 || u >= f->tw || v >= f->th || !(e & 0x3FF)) return;
	int i = v * f->tw + u, cells = f->tw * f->th;
	if (over && f->map[i + cells]) {
		uint16_t prev = f->map[i + cells];
		if (!f->opaque || (voids_entry_px(f->opaque, prev) | voids_entry_px(f->opaque, e)) == UINT64_MAX) f->map[i] = prev;
	}
	f->map[i + (over ? cells : 0)] = e;
}

static const int dx[] = { 1, 0, -1, 0 }, dy[] = { 0, 1, 0, -1 };

static int sides(int x, int y) {
	int s = 0;
	for (int k = 0; k < 4; ++k)
		if (nm_kind(x + dx[k], y + dy[k])) s |= 1 << k;
	return s;
}

/* The blue insets mark junctions and ends. Separate consecutive ones
 * with a plain panel, and use ribs only on straight single lanes. */
static int pink(int x, int y) {
	int s = sides(x, y), n = __builtin_popcount(s);
	bool odd = (x + y) & 1;
	if (!nm_walkway(x, y)) {
		bool room = nm_cur->pad && nm_cur->pad[y * nm_cur->gw + x];
		return n == 2 && (room || !odd) ? BUTTON : PLAIN;
	}
	if (n != 2) {
		for (int k = 0; k < 4; ++k)
			if ((s & (1 << k)) && __builtin_popcount(sides(x + dx[k], y + dy[k])) != 2 && odd) return PLAIN;
		return BUTTON;
	}
	if (s != (DR | UL) && s != (DL | UR)) return PLAIN;
	return odd ? RIB : PLAIN;
}

/* A rounded cap belongs at a tip. The exposed face of a path
 * continuing past it must line up with the next panel. */
static const Join *outer(const ToyRobo *t, int kind, int x, int y, int dir) {
	if (dir < 2 && kind != RIB && nm_kind(x + dx[3 - dir], y + dy[3 - dir])) return &t->through[kind];
	return &t->edge[kind][dir < 2];
}

static void pink_piece(const Floor *f, int x, int y, int dir) {
	int nx = x + dx[dir], ny = y + dy[dir], kind = f->path[y][x];
	bool down = dir < 2, flip = dir == 1 || dir == 2;
	int near = nm_kind(nx, ny);
	if (!f->flat && near == K_STAIR) near = K_VOID;
	bool next = near && (f->flat || (near == K_RAISED) == (nm_kind(x, y) == K_RAISED));
	if (!down && next) return;
	if ((f->pad[y][x] || f->track[y][x]) && (!next || f->pad[ny][nx] || f->track[ny][nx])) return;
	const Join *p = next ? &f->kit->pair[kind][f->path[ny][nx]] : outer(f->kit, kind, x, y, dir);
	Point c = centre(f, x, y);
	for (int j = 0; j < (next || !down ? 2 : 3); ++j)
		for (int i = 0; i < 4; ++i) {
			uint16_t e = p->e[j][i];
			if (j == 2 && (i > 1 || nm_kind(x + 1, y + 1))) continue;
			put(f, c.u + (flip ? -1 - i : i), c.v + (down ? 0 : -2) + j, flip ? e ^ 0x400 : e, false);
		}
}

/* The generator keeps a station's single lanes in place, including
 * both ends of a bend. A guardian's way ends in the broad arena. */
static bool on_track(int x, int y) {
	if (!nm_cur->way || !nm_kind(x, y) || !nm_cur->way[y * nm_cur->gw + x]) return false;
	return x < nm_cur->ax || x >= nm_cur->ax + nm_cur->aw || y < nm_cur->ay || y >= nm_cur->ay + nm_cur->ah;
}

static void track_plan(Floor *f) {
	for (int y = 0; y < nm_cur->gh; ++y)
		for (int x = 0; x < nm_cur->gw; ++x) {
			if (!on_track(x, y)) continue;
			for (int d = 0; d < 4; ++d)
				if (on_track(x + dx[d], y + dy[d])) f->track[y][x] |= 1 << d;
		}
}

/* A cap joins the closed halves of two bends. */
static int rail_part(int s, bool left) {
	switch (s) {
	case DR: return left ? DR | UR : DR | DL;
	case DL: return left ? DR | DL : DL | UL;
	case UL: return left ? UL | UR : DL | UL;
	case UR: return left ? DR | UR : UL | UR;
	default: return s;
	}
}

/* Two facing ramps already span a one-panel gap. The rim of
 * another length of track would poke out from underneath them. */
static bool short_link(const Floor *f, int x, int y, int s) {
	if (s == (DR | UL) && x >= 2 && x + 2 < nm_cur->gw) return f->pad[y][x - 2] == 2 && f->pad[y][x + 2] == 2;
	if (s == (DL | UR) && y >= 2 && y + 2 < nm_cur->gh) return f->pad[y - 2][x] == 2 && f->pad[y + 2][x] == 2;
	return false;
}

/* Project tile centres onto both panel axes. At a join stop at
 * the midline (8). The last three pixels of the lower face fall
 * in tiles centred at 17, beyond the main band of the rail. */
static void draw_track(const Floor *f, int x, int y) {
	int s = f->track[y][x];
	if (!s || f->pad[y][x] || short_link(f, x, y, s) || (!f->flat && nm_kind(x, y) == K_STAIR)) return;
	Point c = centre(f, x, y);

	for (int j = -4; j < 6; ++j)
		for (int i = -8; i < 8; ++i) {
			int u = 2 * i + 1, v = 4 * j + 2;
			int a = u + v, b = v - u;
			if ((s & DR && a >= 8) || (s & DL && b >= 8) || (s & UL && a < -8) || (s & UR && b < -8)) continue;
			if (a > 17 || b > 17 || a < -11 || b < -11) continue;
			int part = rail_part(s, i < 0);
			put(f, c.u + i, c.v + j, f->kit->rail[part].e[j + 4][i + 8], true);
		}
}

/* The entire square has to stand on its own. Never float a small
 * frame on top of a larger room or the guardian's arena. */
static bool station_at(int x, int y) {
	int kind = nm_kind(x, y);
	if (!kind || kind == K_STAIR || !nm_cur->pad[y * nm_cur->gw + x]) return false;
	for (int j = -1; j <= 1; ++j)
		for (int i = -1; i <= 1; ++i) {
			if (!nm_cur->pad[(y + j) * nm_cur->gw + x + i] || nm_kind(x + i, y + j) != kind) return false;
			if (i && j && (nm_kind(x + i + i, y + j) || nm_kind(x + i, y + j + j))) return false;
		}
	return true;
}

enum { RIM, RIBS, BRIDGE, SHORT_BRIDGE };

/* Each face runs along a diagonal. The lower two carry the legs of
 * the station. At a mouth use the matching part of its original ramp
 * instead, stopping halfway across a single panel between stations.
 * At the far corners of an upper entrance (along >= 15, across >= 7)
 * leave the rail underneath intact. */
static void face(const Floor *f, Point c, const Station *pad, int d, int kind) {
	bool down = d < 2, left = d == 1 || d == 2;
	const Station *entry = down ? &f->kit->lower : &f->kit->upper;
	int reach = kind == SHORT_BRIDGE ? 14 : down ? 19 : 17;
	for (int v = 0; v < (down ? 10 : 6); ++v)
		for (int u = 0; u < 13; ++u) {
			int along = u + 2 * v, across = abs(2 * u - 4 * v - 1);
			const Station *part = pad;
			if (kind != RIM && across <= 9) {
				if (kind == RIBS) {
					if (along >= 10) part = &f->kit->ribs;
				} else if (along <= reach && (down || across < 7 || along < 15)) part = entry;
				else if (down) continue;
			}
			if (part != entry && along > (down ? 17 : 11)) continue;
			int i = left ? -1 - u : u, j = down ? v : -1 - v;
			uint16_t e = part->e[j + 6][u];
			put(f, c.u + i, c.v + j, left ? e ^ 0x400 : e, true);
		}
}

static void draw_pad(const Floor *f, int x, int y) {
	Point c = centre(f, x, y);
	int ports = 0;
	for (int d = 0; d < 4; ++d)
		if (f->track[y + dy[d]][x + dx[d]] & (1 << d)) ports |= 1 << d;
	bool green = ports || nm_kind(x, y) == K_RAISED;
	const Station *p = green ? &f->kit->green : ((x + y + nm_cur->seed) & 1) ? &f->kit->blue : &f->kit->red;
	for (int d = 0; d < 4; ++d) {
		int nx = x + 2 * dx[d], ny = y + 2 * dy[d], kind = RIM;
		if (ports & (1 << d)) {
			int px = x + 4 * dx[d], py = y + 4 * dy[d];
			kind = nm_kind(px, py) && f->pad[py][px] == 2 ? SHORT_BRIDGE : BRIDGE;
		} else if (d < 2 && nm_kind(nx, ny) == nm_kind(x, y) && nm_walkway(nx, ny)) kind = RIBS;
		face(f, c, p, d, kind);
	}
}

static void mark_stations(Floor *f) {
	for (int y = 1; y + 1 < nm_cur->gh; ++y)
		for (int x = 1; x + 1 < nm_cur->gw; ++x) {
			if (!station_at(x, y)) continue;
			for (int j = -1; j <= 1; ++j)
				for (int i = -1; i <= 1; ++i) f->pad[y + j][x + i] = 1;
			f->pad[y][x] = 2;
		}
}

bool toyrobo_draw(const ToyRobo *kit, uint16_t *map, int tw, int th, bool flat) {
	if (!kit || !kit->ready || nm_cur->gw > MAP_W || nm_cur->gh > MAP_H) return false;
	Floor *f = calloc(1, sizeof *f);
	if (!f) return false;
	f->kit = kit;
	f->opaque = voids_opaque(1 + XROM_BN4_RED_SUN_US, BN4_GROUP_TOY, 0);
	f->map = map;
	f->tw = tw;
	f->th = th;
	f->flat = flat;
	track_plan(f);
	if (nm_cur->pad) mark_stations(f);
	for (int y = 0; y < nm_cur->gh; ++y)
		for (int x = 0; x < nm_cur->gw; ++x)
			if (nm_kind(x, y) && !f->track[y][x]) f->path[y][x] = pink(x, y);
	for (int y = 0; y < nm_cur->gh; ++y)
		for (int x = 0; x < nm_cur->gw; ++x)
			if (nm_kind(x, y) && (flat || nm_kind(x, y) != K_STAIR))
				for (int k = 0; k < 4; ++k) pink_piece(f, x, y, k);
	for (int y = 0; y < nm_cur->gh; ++y)
		for (int x = 0; x < nm_cur->gw; ++x) draw_track(f, x, y);
	for (int y = 1; y + 1 < nm_cur->gh; ++y)
		for (int x = 1; x + 1 < nm_cur->gw; ++x)
			if (f->pad[y][x] == 2) draw_pad(f, x, y);
	free(f);
	return true;
}
