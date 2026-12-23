/* director_map_art.h */
#include "director_map_art.h"

#include <stdlib.h>

#include "director_state.h"
#include "mapslot.h"
#include "net.h"
#include "net_shapes.h"
#include "pet_look.h"
#include "run.h"

#define MAP_OUTLINE rgba(6, 14, 32, 255)
#define BATCH_CAP 512

typedef struct {
	SDL_Rect r[BATCH_CAP];
	int n;
	SDL_Color c;
} Batch;

static void batch_flush(Batch *b) {
	if (b->n > 0) fill_rects(b->r, b->n, b->c);
	b->n = 0;
}

static void batch_put(Batch *b, const MapView *m, int x, int y, int w, int h) {
	int x0 = x < m->bx ? m->bx : x, y0 = y < m->by ? m->by : y;
	int x1 = x + w > m->bx + m->bw ? m->bx + m->bw : x + w;
	int y1 = y + h > m->by + m->bh ? m->by + m->bh : y + h;
	if (x0 >= x1 || y0 >= y1) return;
	if (b->n == BATCH_CAP) batch_flush(b);
	b->r[b->n++] = (SDL_Rect){ x0, y0, x1 - x0, y1 - y0 };
}

static void clip_fill(const MapView *m, int x, int y, int w, int h, SDL_Color c) {
	int x0 = x < m->bx ? m->bx : x, y0 = y < m->by ? m->by : y;
	int x1 = x + w > m->bx + m->bw ? m->bx + m->bw : x + w;
	int y1 = y + h > m->by + m->bh ? m->by + m->bh : y + h;
	if (x0 < x1 && y0 < y1) fill_rect(x0, y0, x1 - x0, y1 - y0, c);
}

/* ---- biome-tuned cyberworld palettes ---- */

enum { PAL_CYBER, PAL_AQUA, PAL_SKY, PAL_GREEN, PAL_DARK, PAL_NEST, PAL_COUNT };

static const MapPalette palettes[PAL_COUNT] = {
	[PAL_CYBER] = {
		.void_bg    = { 6, 16, 36, 255 },    .grid_line  = { 11, 27, 54, 255 },   .grid_node  = { 20, 50, 92, 255 },
		.floor_top  = { 36, 118, 206, 255 }, .floor_hi   = { 62, 148, 230, 255 }, .floor_seam = { 28, 98, 178, 255 },
		.floor_rim  = { 164, 232, 255, 255 }, .floor_side = { 18, 60, 126, 255 }, .floor_dark = { 10, 32, 76, 255 },
		.raise_top  = { 104, 190, 246, 255 }, .raise_hi  = { 148, 218, 255, 255 }, .raise_seam = { 82, 166, 228, 255 },
		.raise_rim  = { 232, 250, 255, 255 }, .raise_side = { 42, 102, 172, 255 }, .raise_dark = { 22, 58, 114, 255 },
		.counter_col = { 88, 168, 190, 255 },
	},
	[PAL_AQUA] = {
		.void_bg    = { 4, 18, 36, 255 },    .grid_line  = { 9, 34, 58, 255 },    .grid_node  = { 18, 64, 102, 255 },
		.floor_top  = { 26, 130, 192, 255 }, .floor_hi   = { 52, 162, 218, 255 }, .floor_seam = { 20, 108, 166, 255 },
		.floor_rim  = { 156, 242, 255, 255 }, .floor_side = { 14, 68, 114, 255 }, .floor_dark = { 8, 36, 68, 255 },
		.raise_top  = { 92, 198, 236, 255 }, .raise_hi   = { 140, 226, 252, 255 }, .raise_seam = { 72, 174, 214, 255 },
		.raise_rim  = { 226, 252, 255, 255 }, .raise_side = { 34, 106, 152, 255 }, .raise_dark = { 18, 62, 102, 255 },
		.counter_col = { 96, 184, 194, 255 },
	},
	[PAL_SKY] = {
		.void_bg    = { 6, 18, 42, 255 },    .grid_line  = { 13, 33, 66, 255 },   .grid_node  = { 26, 62, 114, 255 },
		.floor_top  = { 46, 132, 218, 255 }, .floor_hi   = { 76, 164, 242, 255 }, .floor_seam = { 36, 110, 190, 255 },
		.floor_rim  = { 190, 240, 255, 255 }, .floor_side = { 24, 66, 136, 255 }, .floor_dark = { 14, 36, 84, 255 },
		.raise_top  = { 122, 202, 250, 255 }, .raise_hi  = { 168, 228, 255, 255 }, .raise_seam = { 96, 178, 234, 255 },
		.raise_rim  = { 240, 252, 255, 255 }, .raise_side = { 50, 112, 182, 255 }, .raise_dark = { 26, 66, 124, 255 },
		.counter_col = { 114, 182, 208, 255 },
	},
	[PAL_GREEN] = {
		.void_bg    = { 4, 20, 28, 255 },    .grid_line  = { 8, 36, 44, 255 },    .grid_node  = { 18, 68, 76, 255 },
		.floor_top  = { 24, 122, 144, 255 }, .floor_hi   = { 44, 152, 170, 255 }, .floor_seam = { 18, 102, 124, 255 },
		.floor_rim  = { 142, 238, 224, 255 }, .floor_side = { 12, 62, 82, 255 },  .floor_dark = { 6, 34, 50, 255 },
		.raise_top  = { 84, 186, 198, 255 }, .raise_hi   = { 130, 218, 226, 255 }, .raise_seam = { 64, 162, 176, 255 },
		.raise_rim  = { 216, 252, 246, 255 }, .raise_side = { 28, 96, 114, 255 }, .raise_dark = { 16, 56, 74, 255 },
		.counter_col = { 96, 176, 170, 255 },
	},
	[PAL_DARK] = {
		.void_bg    = { 12, 9, 30, 255 },    .grid_line  = { 22, 17, 52, 255 },   .grid_node  = { 44, 34, 92, 255 },
		.floor_top  = { 64, 78, 156, 255 },  .floor_hi   = { 90, 108, 188, 255 }, .floor_seam = { 52, 64, 134, 255 },
		.floor_rim  = { 180, 190, 248, 255 }, .floor_side = { 34, 40, 94, 255 },  .floor_dark = { 18, 20, 56, 255 },
		.raise_top  = { 120, 136, 212, 255 }, .raise_hi  = { 158, 174, 238, 255 }, .raise_seam = { 98, 114, 188, 255 },
		.raise_rim  = { 228, 232, 255, 255 }, .raise_side = { 54, 62, 128, 255 }, .raise_dark = { 30, 34, 82, 255 },
		.counter_col = { 112, 128, 182, 255 },
	},
	[PAL_NEST] = {
		.void_bg    = { 18, 8, 20, 255 },    .grid_line  = { 34, 16, 36, 255 },   .grid_node  = { 64, 32, 58, 255 },
		.floor_top  = { 70, 84, 128, 255 },  .floor_hi   = { 96, 112, 160, 255 }, .floor_seam = { 56, 68, 108, 255 },
		.floor_rim  = { 236, 168, 148, 255 }, .floor_side = { 38, 42, 74, 255 },  .floor_dark = { 20, 20, 44, 255 },
		.raise_top  = { 124, 138, 184, 255 }, .raise_hi  = { 164, 178, 218, 255 }, .raise_seam = { 102, 114, 158, 255 },
		.raise_rim  = { 248, 214, 196, 255 }, .raise_side = { 60, 66, 104, 255 }, .raise_dark = { 34, 36, 66, 255 },
		.counter_col = { 124, 134, 166, 255 },
	},
};

const MapPalette *map_art_palette(int biome, int side_kind, bool dark) {
	if (dark || side_kind == LAYER_UNDERNET || side_kind == LAYER_SECRET) return &palettes[PAL_DARK];
	switch (biome) {
	case BIOME_SEASIDE: case BIOME_AQUARIUM_COMP: return &palettes[PAL_AQUA];
	case BIOME_SKY: case BIOME_SKY_HP: case BIOME_WEATHER_COMP: return &palettes[PAL_SKY];
	case BIOME_GREEN: case BIOME_GREEN_HP: case BIOME_JUDGE_COMP: return &palettes[PAL_GREEN];
	case BIOME_GRAVEYARD: case BIOME_UNDERNET: case BIOME_SECRET: return &palettes[PAL_DARK];
	case BIOME_NEST: return &palettes[PAL_NEST];
	default: return &palettes[PAL_CYBER];
	}
}

/* ---- cyberworld backdrop: world-locked grid, data pulses, scanner ticks ---- */

void map_art_backdrop(const MapView *m, const MapPalette *pal, int frame, bool glitch, bool has_md) {
	fill_rect(m->bx, m->by, m->bw, m->bh, pal->void_bg);
	const int step = 16;
	int gx0 = m->bx + (((m->ox - m->cu * m->s - m->bx) % step) + step) % step;
	int gy0 = m->by + (((m->oy - m->cv * (m->s / 2) - m->by) % step) + step) % step;
	Batch lines = { .c = pal->grid_line }, nodes = { .c = pal->grid_node };
	for (int x = gx0; x < m->bx + m->bw; x += step) batch_put(&lines, m, x, m->by, 1, m->bh);
	for (int y = gy0; y < m->by + m->bh; y += step) batch_put(&lines, m, m->bx, y, m->bw, 1);
	for (int y = gy0; y < m->by + m->bh; y += step)
		for (int x = gx0; x < m->bx + m->bw; x += step)
			batch_put(&nodes, m, x, y, 1, 1);
	batch_flush(&lines);
	batch_flush(&nodes);
	/* two subtle cyber data-packets gliding along grid lines */
	int rows = (m->bh + step - 1) / step, cols = (m->bw + step - 1) / step;
	if (rows > 1 && cols > 1) {
		int hy = gy0 + ((frame / 180) % rows) * step;
		int hx = m->bx + (frame * 2) % (m->bw + 24) - 12;
		clip_fill(m, hx - 5, hy, 5, 1, pal->grid_node);
		clip_fill(m, hx, hy, 2, 1, pal->floor_rim);
		int vx = gx0 + (((frame / 150) * 3 + 1) % cols) * step;
		int vy = m->by + ((frame * 2 + 40) % (m->bh + 24)) - 12;
		clip_fill(m, vx, vy - 4, 1, 4, pal->grid_node);
		clip_fill(m, vx, vy, 1, 2, pal->floor_rim);
	}
	if (glitch && (frame % 78) < 4) {
		int gy = m->by + ((frame * 19) % (m->bh > 8 ? m->bh - 4 : 4));
		clip_fill(m, m->bx, gy, m->bw, 1, rgba(168, 112, 255, 110));
		clip_fill(m, m->bx + (frame % 7) * 5, gy + 2, m->bw / 2, 1, rgba(107, 222, 255, 90));
	}
	/* crisp PET scanner corner ticks inside the viewport (skip top-right when MD badge sits there) */
	SDL_Color tick = rgba(pal->floor_rim.r, pal->floor_rim.g, pal->floor_rim.b, 85);
	int x0 = m->bx + 1, y0 = m->by + 1, x1 = m->bx + m->bw - 2, y1 = m->by + m->bh - 2;
	SDL_Rect ticks[8] = {
		{ x0, y0, 4, 1 }, { x0, y0, 1, 4 }, { x0, y1, 4, 1 }, { x0, y1 - 3, 1, 4 },
		{ x1 - 3, y1, 4, 1 }, { x1, y1 - 3, 1, 4 }, { x1 - 3, y0, 4, 1 }, { x1, y0, 1, 4 },
	};
	fill_rects(ticks, has_md ? 6 : 8, tick);
}

/* ---- 3D extruded isometric cyberworld panels ---- */

static bool in_grid(int x, int y) { return x >= 0 && y >= 0 && x < MAP_W && y < MAP_H; }

/* Never peeks at unseen floor: an unseen neighbor is treated as scanner frontier, not a cliff. */
static bool seen_void(int x, int y) {
	if (!in_grid(x, y)) return true;
	return D.seen[y][x] && layer.cell[y][x] == C_VOID;
}

static bool seen_drop(int x, int y, int my_lvl) {
	if (!in_grid(x, y)) return true;
	if (!D.seen[y][x]) return false;
	return layer.cell[y][x] == C_VOID || (int)layer.level[y][x] < my_lvl;
}

static bool on_stair(int x, int y) {
	for (int i = 0; i < layer.nstairs; ++i)
		if (stair_covers(&layer.stair[i], x, y)) return true;
	return false;
}

typedef struct {
	Batch side_l, side_r, seam, face, hi, rim, prop;
	int elev, base_wh, lvl;
} LevelDraw;

static void cell_walls(LevelDraw *d, const MapView *m, int x, int y, int sx, int sy) {
	int s = m->s, h = s / 2;
	if (seen_drop(x, y + 1, d->lvl) && !on_stair(x, y + 1)) {
		int wh = d->lvl ? (seen_void(x, y + 1) ? d->elev + d->base_wh - 1 : d->elev + 1) : d->base_wh;
		for (int k = 0; k < h; ++k) {
			batch_put(&d->side_l, m, sx - s + 1 + 2 * k, sy + k + 1, 2, wh);
			batch_put(&d->side_r, m, sx - s + 1 + 2 * k, sy + k + wh, 2, 1);
		}
	}
	if (seen_drop(x + 1, y, d->lvl) && !on_stair(x + 1, y)) {
		int wh = d->lvl ? (seen_void(x + 1, y) ? d->elev + d->base_wh - 1 : d->elev + 1) : d->base_wh;
		for (int k = 0; k < h; ++k) batch_put(&d->side_r, m, sx + 2 * k, sy + h - k, 2, wh);
	}
}

static void cell_surface(LevelDraw *d, const MapView *m, int cell, int sx, int sy) {
	int s = m->s, h = s / 2;
	for (int r = -h; r <= h; ++r) {
		int hw = s - 2 * abs(r);
		if (hw > 0) batch_put(&d->seam, m, sx - hw, sy + r, 2 * hw, 1);
	}
	Batch *top = cell == C_SOLID ? &d->prop : &d->face;
	for (int r = -(h - 1); r <= h - 1; ++r) {
		int hw = s - 1 - 2 * abs(r);
		if (hw > 0) batch_put(top, m, sx - hw + 1, sy + r, 2 * hw - 1, 1);
	}
	if (s < 6 || cell == C_SOLID) return;
	for (int k = 0; k < h - 1; ++k) batch_put(&d->hi, m, sx - s + 3 + 2 * k, sy - k, 2, 1);
	if (s >= 8) batch_put(&d->hi, m, sx - 2, sy, 4, 1);
}

static void cell_rims(LevelDraw *d, const MapView *m, int x, int y, int sx, int sy) {
	int s = m->s, h = s / 2;
	if (seen_drop(x - 1, y, d->lvl) && !on_stair(x - 1, y))
		for (int k = 0; k < h; ++k) batch_put(&d->rim, m, sx - s + 1 + 2 * k, sy - k, 2, 1);
	if (seen_drop(x, y - 1, d->lvl) && !on_stair(x, y - 1))
		for (int k = 0; k < h; ++k) batch_put(&d->rim, m, sx + 2 * k, sy - h + k + 1, 2, 1);
}

/* Emit one elevation level's panels (0 ground, 1 raised) in batched passes:
 * 3D front cliff walls (lit left + shaded right), seamless tile seam diamond,
 * bright panel face, inner bevel facet (at s >= 6), and glowing outer top curb. */
static void draw_level(const MapView *m, const MapPalette *pal, int lvl) {
	static LevelDraw d;
	d = (LevelDraw){
		.side_l = { .c = lvl ? pal->raise_side : pal->floor_side },
		.side_r = { .c = lvl ? pal->raise_dark : pal->floor_dark },
		.seam   = { .c = lvl ? pal->raise_seam : pal->floor_seam },
		.face   = { .c = lvl ? pal->raise_top  : pal->floor_top },
		.hi     = { .c = lvl ? pal->raise_hi   : pal->floor_hi },
		.rim    = { .c = lvl ? pal->raise_rim  : pal->floor_rim },
		.prop   = { .c = pal->counter_col },
		.elev   = map_elev(m, lvl != 0),
		.base_wh = m->s >= 8 ? 4 : m->s >= 6 ? 3 : 2,
		.lvl    = lvl,
	};
	int s = m->s, h = s / 2, margin = h + d.base_wh + d.elev;
	for (int v = 0; v <= MAP_W + MAP_H - 2; ++v) {
		int x0 = v < MAP_H ? 0 : v - (MAP_H - 1), x1 = v < MAP_W ? v : MAP_W - 1;
		for (int x = x0; x <= x1; ++x) {
			int y = v - x;
			if (!D.seen[y][x] || layer.cell[y][x] == C_VOID || (layer.level[y][x] != 0) != lvl) continue;
			int sx = map_x(m, x, y), sy = map_y_raw(m, x, y) - d.elev;
			if (sx + s < m->bx || sx - s >= m->bx + m->bw || sy + margin < m->by || sy - h >= m->by + m->bh) continue;
			cell_walls(&d, m, x, y, sx, sy);
			cell_surface(&d, m, layer.cell[y][x], sx, sy);
			cell_rims(&d, m, x, y, sx, sy);
		}
	}
	batch_flush(&d.side_l);
	batch_flush(&d.side_r);
	batch_flush(&d.seam);
	batch_flush(&d.face);
	batch_flush(&d.prop);
	batch_flush(&d.hi);
	batch_flush(&d.rim);
}

void map_art_panels(const MapView *m, const MapPalette *pal) {
	draw_level(m, pal, 0);
	draw_level(m, pal, 1);
}

/* ---- floor features: stairs, arrow lanes, teleporters, arrival pad ---- */

static void draw_stairs(const MapView *m) {
	SDL_Color step_hi = rgba(214, 244, 255, 255), step_lo = rgba(28, 74, 134, 255);
	int elev = map_elev(m, true), h = m->s / 2;
	for (int i = 0; i < layer.nstairs; ++i) {
		const Stair *st = &layer.stair[i];
		int sw = stair_w(st), sh = stair_h(st), len = stair_len(st);
		for (int dy = 0; dy < sh; ++dy)
			for (int dx = 0; dx < sw; ++dx) {
				int x = st->x + dx, y = st->y + dy;
				if (!in_grid(x, y) || !D.seen[y][x]) continue;
				int along = st->dir == STAIR_UP_NX ? (len - 1 - dx) : (len - 1 - dy);
				int lift = (along + 1) * elev / (len + 1);
				int sx = map_x(m, x, y), sy = map_y_raw(m, x, y) - lift;
				if (!map_inside(m, sx, sy, 2)) continue;
				int w = m->s >= 6 ? m->s - 2 : 3;
				clip_fill(m, sx - w / 2, sy - 1, w, 1, step_hi);
				clip_fill(m, sx - w / 2, sy, w, 1, step_lo);
				if (h >= 3) clip_fill(m, sx - w / 2 + 1, sy + 1, w - 2, 1, step_hi);
			}
	}
}

static void draw_lanes(const MapView *m, int frame) {
	SDL_Color glow = rgba(255, 214, 68, 235), hi = rgba(255, 248, 190, 255);
	int pulse = (frame / 10) % 3;
	for (int i = 0; i < layer.nlanes; ++i) {
		const NetLane *ln = &layer.lane[i];
		for (int k = 0; k < ln->len; ++k) {
			int x = ln->x + dir_dx[ln->dir] * k, y = ln->y + dir_dy[ln->dir] * k;
			if (!in_grid(x, y) || !D.seen[y][x]) continue;
			int sx = map_x(m, x, y), sy = map_y_raw(m, x, y) - map_elev(m, layer.level[y][x] != 0);
			if (!map_inside(m, sx, sy, 2)) continue;
			bool lit = (k % 3) == pulse;
			clip_fill(m, sx - 2, sy, 5, 1, lit ? hi : glow);
			clip_fill(m, sx - 1, sy - 1, 3, 1, lit ? glow : MAP_OUTLINE);
		}
	}
}

static void draw_pad_ring(const MapView *m, int x, int y, SDL_Color rim, SDL_Color core) {
	if (!in_grid(x, y) || !D.seen[y][x]) return;
	int sx = map_x(m, x, y), sy = map_y_raw(m, x, y) - map_elev(m, layer.level[y][x] != 0);
	if (!map_inside(m, sx, sy, 3)) return;
	clip_fill(m, sx - 3, sy, 7, 1, rim);
	clip_fill(m, sx - 2, sy - 1, 5, 3, rim);
	clip_fill(m, sx - 1, sy, 3, 1, core);
}

void map_art_features(const MapView *m, int frame) {
	draw_stairs(m);
	draw_lanes(m, frame);
	/* seen teleport pads: glowing cyan/violet ring embedded in the floor */
	for (int i = 0; i < layer.nteleports && i < 2; ++i)
		for (int k = 0; k < 2; ++k) {
			int tx = layer.teleport_x[k], ty = layer.teleport_y[k];
			if (in_grid(tx, ty)) draw_pad_ring(m, tx, ty, rgba(130, 248, 255, 255), rgba(204, 114, 255, 255));
		}
	/* arrival jack-in pad: subtle sky-cyan ring on the floor */
	for (int i = 0; i < layer.nobj; ++i)
		if (layer.obj[i].type == OBJ_WARP_IN)
			draw_pad_ring(m, (int)layer.obj[i].x, (int)layer.obj[i].y, rgba(114, 228, 255, 220), rgba(16, 82, 160, 255));
}

/* ---- animated energy-trace way-on path ---- */

void map_art_way(const MapView *m, const int16_t (*legs)[4], int nlegs, SDL_Color c, int frame) {
	SDL_Color hi = rgba(c.r + (255 - c.r) * 2 / 3, c.g + (255 - c.g) * 2 / 3, c.b + (255 - c.b) * 2 / 3, 255);
	int phase = (frame / 3) % 12, acc = 0;
	for (int i = 0; i < nlegs; ++i) {
		int x0 = legs[i][0], y0 = legs[i][1], x1 = legs[i][2], y1 = legs[i][3];
		int ax = map_x(m, x0, y0), ay = map_y_raw(m, x0, y0) - map_elev(m, in_grid(x0, y0) && layer.level[y0][x0] != 0);
		int bx = map_x(m, x1, y1), by = map_y_raw(m, x1, y1) - map_elev(m, in_grid(x1, y1) && layer.level[y1][x1] != 0);
		int dx = abs(bx - ax), dy = abs(by - ay), steps = dx > dy ? dx : dy;
		if (steps <= 0) continue;
		for (int t = 2; t <= steps; t += 3) {
			int lx = ax + (bx - ax) * t / steps, ly = ay + (by - ay) * t / steps;
			if (!map_inside(m, lx, ly, 2)) { ++acc; continue; }
			bool beat = (acc % 12) == phase;
			fill_rect(lx - 1, ly + 1, 2, 1, MAP_OUTLINE);
			fill_rect(lx - 1, ly - 1, 2, 2, beat ? hi : c);
			++acc;
		}
	}
}

/* ---- bordered off-frame directional arrowhead ---- */

void map_art_arrow(const MapView *m, int ex, int ey, int size, SDL_Color c, bool pulse, int frame) {
	int dl = ex - m->bx, dr = m->bx + m->bw - 1 - ex, dt = ey - m->by, db = m->by + m->bh - 1 - ey;
	int least = dl < dr ? dl : dr, vert = dt < db ? dt : db, h = size / 2;
	int shift = pulse && ((frame / 14) % 2) ? 1 : 0;
	SDL_Color lit = pulse && shift ? rgba(c.r + (255 - c.r) / 2, c.g + (255 - c.g) / 2, c.b + (255 - c.b) / 2, 255) : c;
	if (vert <= least) ey += dt < db ? -shift : shift;
	else ex += dl < dr ? -shift : shift;
	for (int k = 0; k <= size; ++k) {
		if (vert <= least) fill_rect(ex - k, dt < db ? ey - h - 1 + k : ey + h + 1 - k, 2 * k + 1, 1, MAP_OUTLINE);
		else fill_rect(dl < dr ? ex - h - 1 + k : ex + h + 1 - k, ey - k, 1, 2 * k + 1, MAP_OUTLINE);
	}
	for (int k = 0; k < size; ++k) {
		if (vert <= least) fill_rect(ex - k, dt < db ? ey - h + k : ey + h - k, 2 * k + 1, 1, lit);
		else fill_rect(dl < dr ? ex - h + k : ex + h - k, ey - k, 1, 2 * k + 1, lit);
	}
}

/* ---- MMBN pixel-art map icons (each distinct by shape as well as colour) ---- */

static void icon_exit(int x, int y, SDL_Color c, int frame, bool on_map) {
	bool bright = on_map && ((frame / 16) % 2 == 0);
	SDL_Color core = bright ? WHITE : rgba(255, 246, 168, 255);
	for (int r = -3; r <= 3; ++r) fill_rect(x - (3 - abs(r)), y + r, 2 * (3 - abs(r)) + 1, 1, MAP_OUTLINE);
	for (int r = -2; r <= 2; ++r) fill_rect(x - (2 - abs(r)), y + r, 2 * (2 - abs(r)) + 1, 1, c);
	fill_rect(x - 1, y, 3, 1, core);
	fill_rect(x, y - 1, 1, 3, core);
}

static void icon_heal(int x, int y, SDL_Color c) {
	fill_rect(x - 1, y - 3, 3, 7, MAP_OUTLINE);
	fill_rect(x - 3, y - 1, 7, 3, MAP_OUTLINE);
	fill_rect(x, y - 2, 1, 5, c);
	fill_rect(x - 2, y, 5, 1, c);
	fill_rect(x, y, 1, 1, rgba(224, 255, 234, 255));
}

/* Shop (Net Dealer / Program Vendor): bold Zenny 'Z' emblem. */
static void icon_shop(int x, int y, SDL_Color c) {
	fill_rect(x - 3, y - 3, 7, 7, MAP_OUTLINE);
	fill_rect(x - 2, y - 2, 5, 1, c);
	fill_rect(x + 1, y - 1, 1, 1, c);
	fill_rect(x, y, 1, 1, rgba(255, 232, 164, 255));
	fill_rect(x - 1, y + 1, 1, 1, c);
	fill_rect(x - 2, y + 2, 5, 1, c);
}

/* Trader (Chip / BugFrag Trader): miniature Battle Chip card silhouette
 * with cut top-left corner, dark screen window and gold bottom contacts. */
static void icon_trader(int x, int y, SDL_Color c) {
	fill_rect(x - 2, y - 3, 6, 7, MAP_OUTLINE);
	fill_rect(x - 3, y - 2, 7, 6, MAP_OUTLINE);
	fill_rect(x - 1, y - 2, 4, 5, c);
	fill_rect(x - 2, y - 1, 5, 4, c);
	fill_rect(x - 1, y - 1, 3, 2, MAP_OUTLINE);
	fill_rect(x, y - 1, 1, 1, rgba(255, 214, 240, 255));
	fill_rect(x - 1, y + 2, 1, 1, LOOK_GOLD);
	fill_rect(x + 1, y + 2, 1, 1, LOOK_GOLD);
}

static void icon_boss(int x, int y, SDL_Color c, int frame, bool on_map) {
	bool beat = on_map && ((frame / 14) % 2 == 0);
	fill_rect(x - 4, y - 3, 3, 3, MAP_OUTLINE);
	fill_rect(x + 2, y - 3, 3, 3, MAP_OUTLINE);
	fill_rect(x - 3, y - 2, 7, 5, MAP_OUTLINE);
	fill_rect(x - 1, y + 3, 3, 1, MAP_OUTLINE);
	fill_rect(x - 3, y - 2, 2, 2, c);
	fill_rect(x + 2, y - 2, 2, 2, c);
	fill_rect(x - 2, y - 1, 5, 3, c);
	fill_rect(x - 1, y + 2, 3, 1, c);
	fill_rect(x - 1, y, 3, 1, beat ? WHITE : rgba(255, 200, 110, 255));
}

static void icon_event(int x, int y, SDL_Color c) {
	fill_rect(x - 2, y - 3, 5, 7, MAP_OUTLINE);
	fill_rect(x - 3, y - 1, 7, 3, MAP_OUTLINE);
	fill_rect(x - 1, y - 2, 3, 5, c);
	fill_rect(x - 2, y, 5, 1, c);
	fill_rect(x, y - 2, 1, 2, WHITE);
	fill_rect(x, y + 1, 1, 1, WHITE);
}

static void icon_rival(int x, int y, SDL_Color c) {
	fill_rect(x - 1, y - 4, 3, 2, MAP_OUTLINE);
	fill_rect(x - 3, y - 3, 7, 6, MAP_OUTLINE);
	fill_rect(x - 2, y + 3, 5, 1, MAP_OUTLINE);
	fill_rect(x, y - 3, 1, 1, rgba(255, 206, 230, 255));
	fill_rect(x - 2, y - 2, 5, 4, c);
	fill_rect(x - 1, y + 2, 3, 1, c);
	fill_rect(x - 2, y - 1, 5, 1, WHITE);
}

void map_art_icon(int x, int y, int kind, SDL_Color c, int frame, bool on_map) {
	switch (kind) {
	case MAP_YOU:
		for (int r = -3; r <= 3; ++r) fill_rect(x - (3 - abs(r)), y + r, 2 * (3 - abs(r)) + 1, 1, MAP_OUTLINE);
		for (int r = -2; r <= 2; ++r) fill_rect(x - (2 - abs(r)), y + r, 2 * (2 - abs(r)) + 1, 1, LOOK_EDGE_HI);
		fill_rect(x - 1, y - 1, 3, 3, WHITE);
		break;
	case MAP_EXIT: icon_exit(x, y, c, frame, on_map); break;
	case MAP_HEAL: icon_heal(x, y, c); break;
	case MAP_SHOP: icon_shop(x, y, c); break;
	case MAP_TRADER: icon_trader(x, y, c); break;
	case MAP_BOSS: icon_boss(x, y, c, frame, on_map); break;
	case MAP_SEALED:
		fill_rect(x - 4, y - 3, 9, 7, MAP_OUTLINE);
		fill_rect(x - 3, y - 4, 7, 9, MAP_OUTLINE);
		fill_rect(x - 3, y - 3, 7, 7, c);
		for (int i = -2; i <= 2; ++i) {
			fill_rect(x + i, y + i, 1, 1, MAP_OUTLINE);
			fill_rect(x - i, y + i, 1, 1, MAP_OUTLINE);
		}
		break;
	case MAP_VAULT:
		fill_rect(x - 3, y - 4, 7, 9, MAP_OUTLINE);
		fill_rect(x - 2, y - 3, 5, 5, c);
		fill_rect(x - 1, y - 2, 3, 2, WHITE);
		for (int i = -2; i <= 2; i += 2) fill_rect(x + i, y + 2, 1, 2, WHITE);
		break;
	case MAP_EVENT: icon_event(x, y, c); break;
	case MAP_RIVAL: icon_rival(x, y, c); break;
	default: break;
	}
}

/* Compact 3x3..5x5 holographic inner glyph for sensed-but-unseen signals so
 * radar reticles never rely on colour alone to distinguish services. */
static void sensed_glyph(int x, int y, int kind, SDL_Color c) {
	switch (kind) {
	case MAP_HEAL:
		fill_rect(x, y - 1, 1, 3, c);
		fill_rect(x - 1, y, 3, 1, c);
		break;
	case MAP_SHOP:
		fill_rect(x - 1, y - 2, 3, 1, c);
		fill_rect(x + 1, y - 1, 1, 1, c);
		fill_rect(x, y, 1, 1, c);
		fill_rect(x - 1, y + 1, 1, 1, c);
		fill_rect(x - 1, y + 2, 3, 1, c);
		break;
	case MAP_TRADER:
		fill_rect(x, y - 1, 2, 3, c);
		fill_rect(x - 1, y, 3, 2, c);
		break;
	case MAP_RIVAL:
		fill_rect(x - 1, y - 1, 3, 1, WHITE);
		fill_rect(x - 1, y, 3, 2, c);
		break;
	case MAP_VAULT:
		fill_rect(x - 1, y - 2, 3, 3, c);
		fill_rect(x - 1, y + 1, 1, 1, WHITE);
		fill_rect(x + 1, y + 1, 1, 1, WHITE);
		break;
	case MAP_EVENT:
		fill_rect(x, y - 2, 1, 2, c);
		fill_rect(x, y + 1, 1, 1, c);
		break;
	default:
		fill_rect(x, y, 1, 1, c);
		break;
	}
}

/* Sensed-but-unseen object: animated PET scanner target reticle framing a
 * holographic silhouette of what MegaMan senses in the fog of war. */
void map_art_sensed(int x, int y, int kind, SDL_Color c, int frame) {
	int r = 4 + ((frame / 20) % 2);
	SDL_Color dim = rgba(c.r, c.g, c.b, 185);
	SDL_Rect back[8] = {
		{ x - r - 1, y - r - 1, 4, 2 }, { x - r - 1, y - r - 1, 2, 4 },
		{ x + r - 2, y - r - 1, 4, 2 }, { x + r, y - r - 1, 2, 4 },
		{ x - r - 1, y + r, 4, 2 },     { x - r - 1, y + r - 2, 2, 4 },
		{ x + r - 2, y + r, 4, 2 },     { x + r, y + r - 2, 2, 4 },
	};
	fill_rects(back, 8, MAP_OUTLINE);
	SDL_Rect arms[8] = {
		{ x - r, y - r, 2, 1 },     { x - r, y - r, 1, 2 },
		{ x + r - 1, y - r, 2, 1 }, { x + r, y - r, 1, 2 },
		{ x - r, y + r, 2, 1 },     { x - r, y + r - 1, 1, 2 },
		{ x + r - 1, y + r, 2, 1 }, { x + r, y + r - 1, 1, 2 },
	};
	fill_rects(arms, 8, c);
	sensed_glyph(x, y, kind, dim);
}

/* MegaMan's Navi beacon: breathing cyan diamond radar pulse, crisp white/cyan
 * crest, and a tiny gold directional pip along BN6_PLAYER_FACING (0..7). */
void map_art_megaman(int x, int y, int face, int frame) {
	static const int8_t fx[8] = { 0, 2, 3, 2, 0, -2, -3, -2 };
	static const int8_t fy[8] = { -3, -2, 0, 2, 3, 2, 0, -2 };
	int phase = (frame / 12) % 3;
	if (phase > 0) {
		int r = 3 + phase;
		SDL_Color halo = rgba(107, 222, 255, (Uint8)(phase == 1 ? 165 : 80));
		SDL_Rect d[24];
		int n = 0;
		for (int k = -r; k <= r; ++k) {
			int w = r - abs(k);
			d[n++] = (SDL_Rect){ x - w, y + k, 1, 1 };
			if (w > 0) d[n++] = (SDL_Rect){ x + w, y + k, 1, 1 };
		}
		fill_rects(d, n, halo);
	}
	map_art_icon(x, y, MAP_YOU, WHITE, frame, true);
	if (face >= 0 && face < 8) {
		int px = x + fx[face], py = y + fy[face];
		fill_rect(px - 1, py - 1, 3, 3, MAP_OUTLINE);
		fill_rect(px, py, 1, 1, LOOK_GOLD);
	}
}

SDL_Color map_art_mystery(int colour) {
	static const SDL_Color on_floor[MD_COLOURS] = { { 74, 242, 118, 255 }, { 164, 232, 255, 255 }, { 214, 118, 255, 255 }, { 255, 80, 86, 255 } };
	return on_floor[mystery_index(colour)];
}

/* Faceted MMBN Mystery Data crystal, 7 x 7 from top-left (x, y). */
void map_art_crystal(int x, int y, SDL_Color c, bool done, int a, bool sparkle, int frame) {
	static const int half[7] = { 0, 1, 2, 3, 2, 1, 0 };
	SDL_Color out = rgba(6, 14, 32, (Uint8)a);
	SDL_Color base = done ? rgba(c.r / 3, c.g / 3, c.b / 3, (Uint8)a) : rgba(c.r, c.g, c.b, (Uint8)a);
	SDL_Color lit = done ? base : rgba(c.r + (255 - c.r) * 3 / 5, c.g + (255 - c.g) * 3 / 5, c.b + (255 - c.b) * 3 / 5, (Uint8)a);
	for (int r = 0; r < 7; ++r) {
		fill_rect(x + 3 - half[r] - 1, y + r, 2 * half[r] + 3, 1, out);
		fill_rect(x + 3 - half[r], y + r, 2 * half[r] + 1, 1, base);
		if (r > 0 && r < 4) fill_rect(x + 3 - half[r], y + r, half[r], 1, lit);
	}
	if (sparkle && !done && (frame / 18) % 2 == 0) fill_rect(x + 2, y + 2, 1, 1, rgba(255, 255, 255, (Uint8)a));
}

/* BN6 FOLDER EDIT-style pill (rounded 1px corners, bright outline, navy fill). */
void map_art_pill(int x, int y, int w, int h, SDL_Color edge, SDL_Color fill) {
	fill_rect(x + 1, y, w - 2, h, edge);
	fill_rect(x, y + 1, w, h - 2, edge);
	fill_rect(x + 1, y + 1, w - 2, h - 2, fill);
}
