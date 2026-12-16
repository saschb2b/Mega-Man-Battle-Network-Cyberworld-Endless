#include "stereo.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "gba_tiles.h"
#include "gba_world.h"

/* Where BN6 keeps its corner HUD (priority 0-1): the net's HP box
 * (0..48, 0..16) and town's PET icon (2..34, 3..35); world sprites carry
 * priority 2 so they are not caught when scrolling behind it */
#define HP_RIGHT  48
#define HP_BOTTOM 36
#define CELLS_X   (STEREO_W / 8)
#define CELLS_Y   (STEREO_H / 8)

/* Clipped cell range of pixel box `b`: false if wholly off-screen */
static bool cell_range(const StereoBox *b, StereoBox *out) {
	int x0 = b->x0 < 0 ? 0 : b->x0, y0 = b->y0 < 0 ? 0 : b->y0;
	int x1 = b->x1 > STEREO_W ? STEREO_W : b->x1, y1 = b->y1 > STEREO_H ? STEREO_H : b->y1;
	if (x0 >= x1 || y0 >= y1) return false;
	*out = (StereoBox){ (int16_t)(x0 >> 3), (int16_t)(y0 >> 3), (int16_t)((x1 - 1) >> 3), (int16_t)((y1 - 1) >> 3) };
	return true;
}

/* Whether any cell overlapping `b` is a flat HUD cell */
static bool cells_touch(const StereoFlat *f, const StereoBox *b) {
	StereoBox c;
	if (!f || !cell_range(b, &c)) return false;
	for (int cy = c.y0; cy <= c.y1; ++cy)
		for (int cx = c.x0; cx <= c.x1; ++cx)
			if (f->cell[cy][cx]) return true;
	return false;
}

/* Whether every cell overlapping `b` is already a flat HUD cell */
static bool cells_cover(const StereoFlat *f, const StereoBox *b) {
	StereoBox c;
	if (!f || !cell_range(b, &c)) return true;
	for (int cy = c.y0; cy <= c.y1; ++cy)
		for (int cx = c.x0; cx <= c.x1; ++cx)
			if (!f->cell[cy][cx]) return false;
	return true;
}

static StereoBox box_of(const GbaBox *b) {
	return (StereoBox){ b->x, b->y, (int16_t)(b->x + b->w), (int16_t)(b->y + b->h) };
}

/* Battle's Emotion Window (prio 2, y=18..34 under MegaMan's HP box:
 * at x=0..48 in combat, sliding right beside the Custom screen when open) */
static bool battle_emotion(const GbaBox *b, const StereoFlat *f) {
	if (b->x < 0 || b->y < 16 || b->y + b->h > 34) return false;
	if (b->x + b->w <= HP_RIGHT) return true;
	if (!f || !f->cell[10][0]) return false;
	StereoBox above = { b->x, 8, (int16_t)(b->x + b->w), 16 };
	return cells_touch(f, &above);
}

bool stereo_hud_obj(const GbaBox *b, int hud_rows, const StereoFlat *f) {
	if (!b->w) return false;
	if (b->prio <= 1 && b->x + b->w <= HP_RIGHT && b->y + b->h <= HP_BOTTOM) return true;
	if (hud_rows > 0 && b->y >= hud_rows) return true;
	if (hud_rows < 0 && b->y + b->h <= -hud_rows && (b->prio <= 1 || battle_emotion(b, f))) return true;
	StereoBox sb = box_of(b);
	return b->prio <= 1 && cells_touch(f, &sb);
}

/* Whether a tile of a background's has a pixel (`seen`: each tile's answer
 * so far, 0 not asked, 1 empty, 2 not) */
static bool tile_drawn(const uint8_t *vram, const GbaBg *b, unsigned tile, uint8_t *seen) {
	tile &= 0x3FFu;
	if (!seen[tile]) {
		unsigned size = b->wide ? 64u : 32u, at = (b->chars + tile * size) & 0xFFFFu;
		seen[tile] = 1;
		for (unsigned i = 0; i + 4u <= size && at + i + 4u <= 0x10000u; i += 4u) {
			if (vram[at + i] | vram[at + i + 1u] | vram[at + i + 2u] | vram[at + i + 3u]) {
				seen[tile] = 2;
				break;
			}
		}
	}
	return seen[tile] == 2;
}

/* The screen entry a background's own map has at its pixel (px, py) */
static unsigned entry_at(const uint8_t *vram, const GbaBg *b, unsigned px, unsigned py) {
	px &= (b->size & 1u) ? 511u : 255u;
	py &= (b->size & 2u) ? 511u : 255u;
	unsigned block = (px >> 8) + (py >> 8) * ((b->size & 1u) ? 2u : 1u);
	return gba_rd16(vram, (b->screen + block * 0x800u + ((py >> 3 & 31u) * 32u + (px >> 3 & 31u)) * 2u) & 0xFFFEu);
}

/* Follow the actual scroll, including a partial tile at either edge.
 * Transparent pixels never take the pavement or a piece of a body with
 * them. Only the local IO snapshot loses BG3 for the HUD scan. */
int stereo_snow_read(const GbaVideo *v, StereoSnow *snow) {
	GbaBg bg = gba_bg(v->io, 3);
	if (!bg.on || bg.wide || bg.size || !v->pal) return 0;
	unsigned entries[STEREO_SNOW_TILES], bank = 0;
	snow->tiles = 0;
	uint8_t seen[1024] = { 0 };
	int n = 0;
	for (int y = -(int)(bg.vofs & 7u); y < STEREO_H; y += 8)
		for (int x = -(int)(bg.hofs & 7u); x < STEREO_W; x += 8) {
			unsigned e = entry_at(v->vram, &bg, (unsigned)x + bg.hofs, (unsigned)y + bg.vofs);
			if (!tile_drawn(v->vram, &bg, e, seen)) continue;
			if (!n) bank = e >> 12;
			if (n == STEREO_FLAKES || e >> 12 != bank) return 0;
			e &= 0xFFFu;
			int k = 0;
			while (k < snow->tiles && entries[k] != e) ++k;
			if (k == snow->tiles) {
				if (k == STEREO_SNOW_TILES) return 0;
				entries[snow->tiles++] = e;
				for (unsigned r = 0; r < 8; ++r) gba_tile_row(v->vram, &bg, e, r, snow->pixels[k] + 8 * r);
			}
			snow->flake[n++] = (StereoFlake){ (int16_t)x, (int16_t)y, (uint8_t)k };
		}
	for (unsigned i = 0; i < 16; ++i) snow->colour[i] = gba_shown(gba_rd16(v->pal, bank * 32 + i * 2));
	return n;
}

/* The frame's cells a HUD background has a pixel in: each cell asks the
 * map's tiles under its corners (a scrolled background's cell lies over
 * up to four; whole-tile scroll asks one) */
static void hud_cells(const GbaVideo *v, const GbaBg *b, StereoFlat *out) {
	uint8_t seen[1024];
	memset(seen, 0, sizeof seen);
	if (!((b->hofs | b->vofs) & 7u)) {
		unsigned xm = (b->size & 1u) ? 511u : 255u, ym = (b->size & 2u) ? 511u : 255u;
		unsigned yblocks = (b->size & 1u) ? 2u : 1u;
		for (int cy = 0; cy < CELLS_Y; ++cy) {
			unsigned py = ((unsigned)(cy * 8) + b->vofs) & ym;
			unsigned row = b->screen + (py >> 8) * yblocks * 0x800u + (py >> 3 & 31u) * 64u;
			for (int cx = 0; cx < CELLS_X; ++cx) {
				if (out->cell[cy][cx]) continue;
				unsigned px = ((unsigned)(cx * 8) + b->hofs) & xm;
				unsigned e = gba_rd16(v->vram, (row + (px >> 8) * 0x800u + (px >> 3 & 31u) * 2u) & 0xFFFEu);
				if (tile_drawn(v->vram, b, e, seen)) out->cell[cy][cx] = 1;
			}
		}
		return;
	}
	for (int cy = 0; cy < CELLS_Y; ++cy)
		for (int cx = 0; cx < CELLS_X; ++cx)
			for (int k = 0; k < 4 && !out->cell[cy][cx]; ++k) {
				unsigned px = (unsigned)(cx * 8 + (k & 1) * 7) + b->hofs, py = (unsigned)(cy * 8 + (k >> 1) * 7) + b->vofs;
				if (tile_drawn(v->vram, b, entry_at(v->vram, b, px, py), seen)) out->cell[cy][cx] = 1;
			}
}

/* Merge adjacent or overlapping HUD sprite rects that share the same row
 * band (BN6's six HP sprites collapse into one stable rect, invariant to
 * OAM slot order) */
static void rects_merge(StereoFlat *out) {
	for (int i = 0; i < out->nrects; ++i)
		for (int j = i + 1; j < out->nrects; ++j) {
			if (out->rect[i].y0 != out->rect[j].y0 || out->rect[i].y1 != out->rect[j].y1) continue;
			if (out->rect[i].x0 > out->rect[j].x1 || out->rect[j].x0 > out->rect[i].x1) continue;
			if (out->rect[j].x0 < out->rect[i].x0) out->rect[i].x0 = out->rect[j].x0;
			if (out->rect[j].x1 > out->rect[i].x1) out->rect[i].x1 = out->rect[j].x1;
			out->rect[j] = out->rect[--out->nrects];
			j = i;
		}
}

static void flat_objs(const GbaVideo *v, int hud_rows, const GbaBox box[GBA_OBJS], StereoFlat *out) {
	for (int n = 0; n < GBA_OBJS && out->nrects < STEREO_RECTS; ++n) {
		if (!stereo_hud_obj(&box[n], hud_rows, out)) continue;
		StereoBox sb = box_of(&box[n]);
		if (cells_cover(out, &sb)) continue;
		GbaBox r = box[n], tight;
		if (gba_obj_tight(v, n, &tight)) r = tight;
		sb = box_of(&r);
		if (cells_cover(out, &sb)) continue;
		int k = out->nrects++;
		out->rect[k].x0 = sb.x0;
		out->rect[k].y0 = sb.y0;
		out->rect[k].x1 = sb.x1;
		out->rect[k].y1 = sb.y1;
	}
	rects_merge(out);
}

static void flat_bgs(const GbaVideo *v, StereoFlat *out, bool battle) {
	memset(out, 0, sizeof *out);
	GbaBg bg0 = gba_bg(v->io, 0), bg3 = gba_bg(v->io, 3);
	if (bg0.on) hud_cells(v, &bg0, out);
	if (bg3.on && gba_bg3_front(v->io)) hud_cells(v, &bg3, out);
	int cells = 0;
	for (int cy = 0; cy < CELLS_Y; ++cy)
		for (int cx = 0; cx < CELLS_X; ++cx) cells += out->cell[cy][cx];
	/* (in battle perspective mode, overlays like the Result window leave the
	 * 3D stage visible around their borders: only go whole-flat past 90%) */
	out->whole = battle ? cells * 10 >= CELLS_X * CELLS_Y * 9 : cells * 3 >= CELLS_X * CELLS_Y * 2;
}

void stereo_flat(const GbaVideo *v, int hud_rows, StereoFlat *out) {
	flat_bgs(v, out, false);
	if (out->whole || !(gba_rd16(v->io, 0) & 0x1000u)) return;
	GbaBox box[GBA_OBJS];
	gba_obj_boxes(v, box);
	flat_objs(v, hud_rows, box, out);
}

/* Append a span transition at `x` with flatness `is_flat` to `out` */
static void span_push(StereoRow *out, int x, uint8_t is_flat) {
	if (out->n == STEREO_SPANS) return;
	bool last = out->n == STEREO_SPANS - 1;
	if (last && !is_flat && out->n && out->flat[out->n - 1]) return;
	out->x[out->n] = (int16_t)x;
	out->flat[out->n++] = (uint8_t)(is_flat || last);
}

void stereo_row(const StereoFlat *f, int y, StereoRow *out) {
	memset(out, 0, sizeof *out);
	if (f->whole) {
		out->n = 1;
		out->flat[0] = 1;
		return;
	}
	bool has_rect = false;
	for (int r = 0; !has_rect && r < f->nrects; ++r) has_rect = y >= f->rect[r].y0 && y < f->rect[r].y1;
	const uint8_t *row_cells = f->cell[y / 8];
	if (!has_rect) {
		for (int cx = 0; cx < CELLS_X; ++cx) {
			if (cx && row_cells[cx] == row_cells[cx - 1]) continue;
			span_push(out, cx * 8, row_cells[cx]);
		}
		if (!out->n) out->n = 1;
		return;
	}
	uint8_t flat[STEREO_W];
	for (int cx = 0; cx < CELLS_X; ++cx) memset(&flat[cx * 8], row_cells[cx], 8);
	for (int r = 0; r < f->nrects; ++r) {
		if (y < f->rect[r].y0 || y >= f->rect[r].y1) continue;
		int x0 = f->rect[r].x0 < 0 ? 0 : f->rect[r].x0, x1 = f->rect[r].x1 > STEREO_W ? STEREO_W : f->rect[r].x1;
		if (x1 > x0) memset(&flat[x0], 1, (size_t)(x1 - x0));
	}
	for (int x = 0; x < STEREO_W; ++x) {
		if (x && flat[x] == flat[x - 1]) continue;
		span_push(out, x, flat[x]);
	}
}

bool stereo_flat_at(const StereoFlat *f, int x, int y) {
	if (f->cell[y >> 3][x >> 3]) return true;
	for (int r = 0; r < f->nrects; ++r)
		if (x >= f->rect[r].x0 && x < f->rect[r].x1 && y >= f->rect[r].y0 && y < f->rect[r].y1) return true;
	return false;
}

/* Whether a box overlaps any flat HUD cell or rect */
static bool flat_overlaps(const StereoFlat *f, const StereoBox *b) {
	if (cells_touch(f, b)) return true;
	for (int r = 0; r < f->nrects; ++r)
		if (b->x0 < f->rect[r].x1 && f->rect[r].x0 < b->x1 && b->y0 < f->rect[r].y1 && f->rect[r].y0 < b->y1) return true;
	return false;
}

/* Clear any mask pixels of `val` occluded by `f` inside `b` and tighten `b`
 * to the remaining visible pixels; false if nothing of `b` remains */
static bool clip_to_visible(const StereoFlat *f, uint8_t *mask, uint8_t val, StereoBox *b) {
	int x0 = STEREO_W, y0 = STEREO_H, x1 = 0, y1 = 0;
	for (int y = b->y0; y < b->y1; ++y) {
		uint8_t *row = &mask[y * STEREO_W];
		for (int x = b->x0; x < b->x1; ++x) {
			if (row[x] != val) continue;
			if (stereo_flat_at(f, x, y)) { row[x] = 0; continue; }
			if (x < x0) x0 = x;
			if (y < y0) y0 = y;
			if (x + 1 > x1) x1 = x + 1;
			if (y + 1 > y1) y1 = y + 1;
		}
	}
	if (x0 >= x1) return false;
	*b = (StereoBox){ (int16_t)x0, (int16_t)y0, (int16_t)x1, (int16_t)y1 };
	return true;
}

/* Two boxes that touch or overlap (a pixel apart counts) */
static bool touch(const StereoBox *a, const StereoBox *b) {
	return a->x0 <= b->x1 && b->x0 <= a->x1 && a->y0 <= b->y1 && b->y0 <= a->y1;
}

/* Bodies joined while any two touch */
static void bodies_join(StereoBodies *out) {
	for (int i = 0; i < out->n; ++i)
		for (int j = i + 1; j < out->n; ++j) {
			StereoBox *a = &out->box[i], *b = &out->box[j];
			if (!touch(a, b)) continue;
			if (b->x0 < a->x0) a->x0 = b->x0;
			if (b->y0 < a->y0) a->y0 = b->y0;
			if (b->x1 > a->x1) a->x1 = b->x1;
			if (b->y1 > a->y1) a->y1 = b->y1;
			out->box[j] = out->box[--out->n];
			j = i;   /* (the grown box asked of them all again) */
		}
}

static void body_push(StereoBodies *out, StereoBox b, uint8_t mark) {
	if (out->n < STEREO_BODIES) {
		out->mark[out->n] = mark;
		out->box[out->n++] = b;
		return;
	}
	StereoBox *l = &out->box[STEREO_BODIES - 1];
	if (b.x0 < l->x0) l->x0 = b.x0;
	if (b.y0 < l->y0) l->y0 = b.y0;
	if (b.x1 > l->x1) l->x1 = b.x1;
	if (b.y1 > l->y1) l->y1 = b.y1;
}

typedef struct { uint8_t *mask; StereoBodies *bodies; StereoObjects *objects; } SpriteOut;

static StereoBox box_clamp(const GbaBox *b) {
	StereoBox r = { b->x < 0 ? 0 : b->x, b->y < 0 ? 0 : b->y, (int16_t)(b->x + b->w), (int16_t)(b->y + b->h) };
	if (r.x1 > STEREO_W) r.x1 = STEREO_W;
	if (r.y1 > STEREO_H) r.y1 = STEREO_H;
	return r;
}

static void box_grow(StereoBox *a, const StereoBox *b) {
	if (b->x0 < a->x0) a->x0 = b->x0;
	if (b->y0 < a->y0) a->y0 = b->y0;
	if (b->x1 > a->x1) a->x1 = b->x1;
	if (b->y1 > a->y1) a->y1 = b->y1;
}

static int uf_find(uint8_t *p, int x) {
	while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; }
	return x;
}

/* BN6's HP plate under an enemy: its digits in palette bank 14, at most 16
 * rows (the plate of every enemy in OAM dumps of three battles: CircusMan
 * with a Mettaur2, three Mettaurs in one column, Champy, Gunner and a
 * Mettaur2; docs/engine/stereo.md, Battle floor perspective tilt) */
#define HP_PLATE_PAL 14

/* A battle's sprites grouped: each group's box and palette bank by its
 * first object (`grp` its root) */
typedef struct {
	const uint8_t *want;
	uint8_t grp[GBA_OBJS];
	StereoBox box[GBA_OBJS];
	uint8_t pal[GBA_OBJS], row[GBA_OBJS];
} BattleGroups;

static bool hp_plate(unsigned pal, int height) { return pal == HP_PLATE_PAL && height <= 16; }

static bool is_plate(const BattleGroups *g, int n) { return hp_plate(g->pal[n], g->box[n].y1 - g->box[n].y0); }

/* A repeated pose one or two panels away in the same column. A tall
 * Gunner's head overlaps the next one's feet, so a plate test alone
 * cannot tell which pieces go together (#1218). A match needs the same
 * tiles, bank, dimensions and column. Keep the row on the group even
 * after a non-repeated piece (another pose, a shadow) joins it. */
static void repeated_rows(BattleGroups *g, const GbaVideo *v, const GbaBox *box) {
	memset(g->row, 0, sizeof g->row);
	for (int n = 0; n < GBA_OBJS; ++n) {
		if (g->want[n] != 1 || is_plate(g, n)) continue;
		int first = box[n].y;
		bool repeated = false;
		for (int j = 0; j < GBA_OBJS; ++j) {
			if (g->want[j] != 1 || box[j].x != box[n].x || box[j].w != box[n].w || box[j].h != box[n].h) continue;
			int dy = abs(box[n].y - box[j].y);
			if (dy != 24 && dy != 48) continue;
			if (gba_rd16(v->oam, (unsigned)n * 8 + 4) != gba_rd16(v->oam, (unsigned)j * 8 + 4)) continue;
			repeated = true;
			if (box[j].y < first) first = box[j].y;
		}
		if (repeated) g->row[n] = (uint8_t)(1 + (box[n].y - first) / 24);
	}
}

/* The HP plate whose last row lies at group `n`'s feet (6 above to 8
 * below its last row, its middle within the group's columns): the object,
 * or -1. An enemy stands on its plate; a part of one (a Navi's head, his
 * arm) ends above it */
static int plate_at_feet(const BattleGroups *g, int n) {
	const StereoBox *b = &g->box[n];
	int best = -1, best_d = 99;
	for (int p = 0; p < GBA_OBJS; ++p) {
		if (g->want[p] != 1 || g->grp[p] != p || p == n || !is_plate(g, p)) continue;
		int mid = (g->box[p].x0 + g->box[p].x1) / 2, d = g->box[p].y1 - b->y1;
		if (mid < b->x0 - 8 || mid > b->x1 + 8 || d < -6 || d > 8) continue;
		if (abs(d) < best_d) best_d = abs(d), best = p;
	}
	return best;
}

/* For pieces without a repeated pose, separate neighbours when
 * they end a row apart and each stands on a plate of its own
 * (two of a virus family in one column). A Navi is drawn in stacked
 * sprites of one bank, his head's ending a panel's height over his feet:
 * the old rule, two tall groups ending 16 rows apart kept apart, cut
 * CircusMan in two and Gunner's head off (issue #1122) */
static bool battle_same_body(const BattleGroups *g, int a, int b) {
	if (g->pal[a] != g->pal[b] || !touch(&g->box[a], &g->box[b])) return false;
	if (g->row[a] && g->row[b]) return g->row[a] == g->row[b];
	if (abs(g->box[a].y1 - g->box[b].y1) < 16) return true;
	int pa = plate_at_feet(g, a), pb = plate_at_feet(g, b);
	return pa < 0 || pb < 0 || pa == pb;
}

/* A short sprite under a tall body: an HP plate by its columns ending
 * up to 20 rows below it, a gap of 4 rows between (Champy's plate ended 18
 * below him, 2 rows apart), or another short one at its feet (a chip
 * stack, HP digits) */
static int battle_under(const BattleGroups *g, int s, int t) {
	const StereoBox *a = &g->box[s], *b = &g->box[t];
	int hs = a->y1 - a->y0, ht = b->y1 - b->y0, d = a->y1 - b->y1;
	if (hs > 16 || ht < 24) return -1;
	if (is_plate(g, s)) {
		/* The digits sit at the right of their 32-pixel box. Prefer
		 * the body centred over them to a neighbour reaching across. */
		int mid = (a->x0 + 3 * a->x1) / 4;
		bool near = mid >= b->x0 - 8 && mid <= b->x1 + 8 && a->y0 <= b->y1 + 4 && b->y0 <= a->y1;
		return near && d >= -10 && d <= 20 ? abs(d) + abs(mid - (b->x0 + b->x1) / 2) : -1;
	}
	return touch(a, b) && abs(d) <= 10 ? abs(d) : -1;
}

static void group_join(BattleGroups *g, int into, int from) {
	box_grow(&g->box[into], &g->box[from]);
	g->grp[from] = (uint8_t)into;
	if (!g->row[into]) g->row[into] = g->row[from];
}

/* Pass 1: the groups of one palette bank joined while any two are one body */
static bool battle_join_banks(BattleGroups *g) {
	bool merged = false;
	for (int i = 0; i < GBA_OBJS; ++i) {
		if (g->want[i] != 1 || g->grp[i] != i) continue;
		for (int j = i + 1; j < GBA_OBJS; ++j) {
			if (g->want[j] != 1 || g->grp[j] != j || !battle_same_body(g, i, j)) continue;
			group_join(g, i, j);
			merged = true;
		}
	}
	return merged;
}

/* Pass 2: each short group joined to the nearest tall body it lies under */
static void battle_join_short(BattleGroups *g) {
	for (int s = 0; s < GBA_OBJS; ++s) {
		if (g->want[s] != 1 || g->grp[s] != s) continue;
		int best = -1, best_d = 99;
		for (int t = 0; t < GBA_OBJS; ++t) {
			if (t == s || g->want[t] != 1 || g->grp[t] != t) continue;
			int d = battle_under(g, s, t);
			if (d >= 0 && d < best_d) best_d = d, best = t;
		}
		if (best >= 0) group_join(g, best, s);
	}
}

/* Group battle standing OAM sprites into per-object clusters (pass 1: one
 * palette bank's touching sprites, two enemies on plates of their own a row
 * apart kept apart; pass 2: an HP plate or a chip stack at a taller body's
 * feet). Give every group a distinct texture mark. Two row marks let a
 * charge's transparent centre lift a second MegaMan, and a passing attack
 * lift part of an enemy on the same row (issues #1216 and #1218). */
static void battle_groups(const GbaVideo *v, const GbaBox box[GBA_OBJS], uint8_t want[GBA_OBJS], uint8_t grp[GBA_OBJS]) {
	BattleGroups g;
	g.want = want;
	for (int n = 0; n < GBA_OBJS; ++n) {
		g.grp[n] = (uint8_t)n;
		if (want[n] != 1) continue;
		g.box[n] = box_clamp(&box[n]);
		g.pal[n] = (uint8_t)(gba_rd16(v->oam, (unsigned)n * 8u + 4u) >> 12);
	}
	repeated_rows(&g, v, box);
	while (battle_join_banks(&g)) {}
	battle_join_short(&g);
	uint8_t marks[GBA_OBJS] = { 0 };
	int count = 0, last = 0;
	for (int n = 0; n < GBA_OBJS; ++n) {
		if (want[n] != 1) continue;
		int r = uf_find(g.grp, n);
		if (!marks[r]) {
			/* As for body_push, spill into the last box at capacity. */
			if (count < STEREO_BODIES) {
				marks[r] = (uint8_t)(STEREO_SPRITE + count++);
				last = r;
			} else r = last;
		}
		grp[n] = (uint8_t)r;
		want[n] = marks[r];
	}
}

/* A battle shadow lies at the top of its enemy's HP plate. Find it by
 * position: in a column of one family it can touch the next body's sprites
 * of the same bank and be grouped with them instead (issue #1158). */
static int16_t plate_shadow(const GbaBox *plate, const GbaBox box[GBA_OBJS], const uint8_t drew[GBA_OBJS]) {
	int row = 0, nearest = plate->h / 2 + 1;
	for (int n = 0; n < GBA_OBJS; ++n) {
		if (drew[n] != GBA_OBJ_BLOB) continue;
		int x = box[n].x + box[n].w / 2, y = box[n].y + box[n].h / 2;
		if (x < plate->x || x >= plate->x + plate->w || abs(y - plate->y) >= nearest) continue;
		row = y;
		nearest = abs(y - plate->y);
	}
	return (int16_t)row;
}

/* MegaMan has no HP plate at his feet, and enemies appear before their
 * digits. Use a shadow grouped with the body when its centre lies at the
 * feet. A plate match takes precedence in a crowded column. */
static void unplated_shadows(StereoBodies *bodies, const GbaBox *box, const uint8_t *drew,
	const uint8_t *grp, const int *slot) {
	for (int n = 0; n < GBA_OBJS; ++n) {
		if (drew[n] != GBA_OBJ_BLOB || box[n].prio == 0) continue;
		int i = slot[grp[n]];
		if (i < 0) continue;
		StereoBox *b = &bodies->box[i];
		int x = box[n].x + box[n].w / 2, y = box[n].y + box[n].h / 2;
		if (b->ground || x < b->x0 || x >= b->x1 || y < b->y0 || y > b->y1 || b->y1 - y > 20) continue;
		b->ground = (int16_t)y;
	}
}

/* The buster's sparks occupy four 32x32 quadrants centred on the
 * chest, in a different bank from the Navi. Use the shadow below their
 * centre even on a blink frame. The left edge can clip a quadrant. */
static void charge_ground(StereoBodies *bodies, const GbaBox *box, const uint8_t *drew) {
	for (int i = 0; i < bodies->n; ++i) {
		StereoBox *b = &bodies->box[i];
		int w = b->x1 - b->x0;
		if (b->ground || b->y1 - b->y0 != 64 || (w != 64 && !(b->x0 == 0 && w >= 48 && w < 64))) continue;
		int cx = b->x1 - 32, cy = b->y1 - 32;
		for (int n = 0; n < GBA_OBJS; ++n) {
			if (drew[n] != GBA_OBJ_BLOB) continue;
			int x = box[n].x + box[n].w / 2, y = box[n].y + box[n].h / 2;
			if (abs(cx - x) > 10 || y - cy < 12 || y - cy > 24) continue;
			b->ground = (int16_t)y;
			break;
		}
	}
}

/* Draw the digits after all the bodies, at the same depth as the
 * enemy. Otherwise a taller enemy in front can hide half a number. */
static void plate_marks(const GbaVideo *v, const GbaBox *box, uint8_t *want, StereoObjects *objects) {
	_Static_assert(STEREO_SPRITE + STEREO_BODIES <= STEREO_PLATE_BIT, "battle marks fit below the plate bit");
	for (int n = 0; n < GBA_OBJS && objects->plates < STEREO_PLATES; ++n) {
		if (want[n] < STEREO_SPRITE || !hp_plate(gba_rd16(v->oam, (unsigned)n * 8u + 4u) >> 12, box[n].h)) continue;
		want[n] |= STEREO_PLATE_BIT;
		objects->plate[objects->plates++] = (StereoPlate){ box_clamp(&box[n]), want[n] };
	}
}

static void battle_boxes(const GbaBox *box, const uint8_t *drew, const uint8_t *grp, const uint8_t *want,
	const StereoFlat *flat, const SpriteOut *out) {
	int slot[GBA_OBJS];
	memset(slot, -1, sizeof slot);
	for (int n = 0; n < GBA_OBJS; ++n) {
		if (drew[n] != GBA_OBJ_DRAWN) continue;
		StereoBox b = box_clamp(&box[n]);
		if (want[n] == STEREO_BANNER) { out->objects->banner = true; continue; }
		bool plate = (want[n] & STEREO_PLATE_BIT) != 0;
		if (!plate) out->objects->owner[n] = want[n];
		if (flat_overlaps(flat, &b) && !clip_to_visible(flat, out->mask, want[n], &b)) continue;
		int r = grp[n];
		if (slot[r] < 0) {
			slot[r] = out->bodies->n < STEREO_BODIES ? out->bodies->n : STEREO_BODIES - 1;
			body_push(out->bodies, b, (uint8_t)(want[n] & ~STEREO_PLATE_BIT));
		} else box_grow(&out->bodies->box[slot[r]], &b);
		if (plate) out->bodies->box[slot[r]].ground = plate_shadow(&box[n], box, drew);
	}
	unplated_shadows(out->bodies, box, drew, grp, slot);
	charge_ground(out->bodies, box, drew);
}

static void sprites_from(const GbaVideo *v, int hud_rows, const StereoFlat *flat, const GbaBox box[GBA_OBJS], const SpriteOut *out) {
	uint8_t want[GBA_OBJS], drew[GBA_OBJS], grp[GBA_OBJS];
	for (int n = 0; n < GBA_OBJS; ++n) {
		StereoBox sb = box_of(&box[n]);
		bool ok = box[n].w && !stereo_hud_obj(&box[n], hud_rows, flat) && (!flat || !cells_cover(flat, &sb));
		want[n] = !ok ? 0 : (out->objects && box[n].prio == 0 ? STEREO_BANNER : 1);
	}
	if (out->objects) {
		battle_groups(v, box, want, grp);
		plate_marks(v, box, want, out->objects);
	}
	gba_obj_pixels(v, want, out->mask, drew);
	if (out->objects) {
		battle_boxes(box, drew, grp, want, flat, out);
		return;
	}
	for (int n = 0; n < GBA_OBJS; ++n) {
		if (drew[n] != GBA_OBJ_DRAWN) continue;
		StereoBox b = box_clamp(&box[n]);
		if (flat && flat_overlaps(flat, &b) && !clip_to_visible(flat, out->mask, want[n], &b)) continue;
		body_push(out->bodies, b, 0);
	}
	bodies_join(out->bodies);
}

void stereo_sprites(const GbaVideo *v, int hud_rows, const StereoFlat *flat, uint8_t *mask, StereoBodies *out) {
	out->n = 0;
	if (!(gba_rd16(v->io, 0) & 0x1000u)) { memset(mask, 0, STEREO_N); return; }
	GbaBox box[GBA_OBJS];
	gba_obj_boxes(v, box);
	sprites_from(v, hud_rows, flat, box, &(SpriteOut){ mask, out, NULL });
}

/* A HUD cell contains the already composited picture. It cannot
 * supply the surface of a panel that tilts out from behind it. */
static void mask_hud(const StereoFlat *flat, uint8_t *mask) {
	for (int cy = 0; cy < CELLS_Y; ++cy)
		for (int x = 0; x < CELLS_X; ) {
			if (!flat->cell[cy][x]) { ++x; continue; }
			int start = x;
			while (x < CELLS_X && flat->cell[cy][x]) ++x;
			for (int y = cy * 8; y < (cy + 1) * 8; ++y)
				memset(mask + y * STEREO_W + start * 8, STEREO_HUD, (size_t)(x - start) * 8);
		}
	for (int i = 0; i < flat->nrects; ++i) {
		int x0 = flat->rect[i].x0 < 0 ? 0 : flat->rect[i].x0;
		int x1 = flat->rect[i].x1 > STEREO_W ? STEREO_W : flat->rect[i].x1;
		int y0 = flat->rect[i].y0 < 0 ? 0 : flat->rect[i].y0;
		for (int y = y0; y < flat->rect[i].y1 && y < STEREO_H; ++y)
			memset(mask + y * STEREO_W + x0, STEREO_HUD, (size_t)(x1 - x0));
	}
}

void stereo_analyze(const GbaVideo *v, int hud_rows, StereoFlat *flat, uint8_t *mask, StereoBodies *bodies, StereoObjects *objects) {
	flat_bgs(v, flat, objects != NULL);
	if (objects) memset(objects, 0, sizeof *objects);
	if (flat->whole) return;
	bodies->n = 0;
	if (gba_rd16(v->io, 0) & 0x1000u) {
		GbaBox box[GBA_OBJS];
		gba_obj_boxes(v, box);
		flat_objs(v, hud_rows, box, flat);
		sprites_from(v, hud_rows, flat, box, &(SpriteOut){ mask, bodies, objects });
	} else memset(mask, 0, STEREO_N);
	if (objects) mask_hud(flat, mask);
}

float stereo_depth(int row) {
	float d = (float)(STEREO_H - 1 - row) / (float)(STEREO_H - 1);
	return d < 0 ? 0 : d > 1 ? 1 : d;
}

/* (the floor tilted from the screen at the frame's last row to three
 * quarters of the depth at its first, and the moving background tilted
 * behind it, from half to all of it: a floor tilted from 0.15 to 0.6 and
 * the background a wall at 1, the owner saw it flat, 2026-11-15) */
#define MAP_NEAR 0.0f
#define MAP_FAR  0.75f
#define SKY_NEAR 0.5f
#define SKY_FAR  1.0f
float stereo_map_depth(int row) { return MAP_NEAR + (MAP_FAR - MAP_NEAR) * stereo_depth(row); }
float stereo_sky_depth(int row) { return SKY_NEAR + (SKY_FAR - SKY_NEAR) * stereo_depth(row); }

float stereo_body_depth(const StereoBox *b) { return stereo_map_depth(b->y1 - 1); }

float stereo_shift(int eye, float sep, float depth) { return 0.5f * (float)eye * sep * depth; }

/* An eye's picture being drawn: its row (in its pixels) and scale */
typedef struct { uint32_t *out; int w, oy, scale; } Eye;

/* A colour over the frame's columns `from` to `to` (fractions rounded to the eye's pixels) */
static void paint(const Eye *e, float from, float to, uint32_t c) {
	int o0 = (int)floorf(from * (float)e->scale + 0.5f), o1 = (int)floorf(to * (float)e->scale + 0.5f);
	for (int sy = 0; sy < e->scale; ++sy)
		for (int ox = o0 < 0 ? 0 : o0; ox < o1 && ox < e->w; ++ox) e->out[(e->oy + sy) * e->w + ox] = c;
}

/* The row's pixels of the parts `parts` (a bit each) from column `a` to
 * `b`, moved by `s` */
static void row_pass(const uint32_t *line, const uint8_t *part, int parts, int a, int b, float s, const Eye *e) {
	for (int x = a; x < b; ++x)
		if (parts >> part[x] & 1) paint(e, (float)x + s, (float)x + 1 + s, line[x]);
}

/* One row's world spans drawn for `parts`, with edge gap fills on the side
 * the shift `s` uncovers (both beside flat spans and at the frame's outer
 * edges) */
static void world_row(const uint32_t *line, const uint8_t *part, const StereoRow *r, int parts, float s, const Eye *e) {
	for (int i = 0; i < r->n; ++i) {
		int a = r->x[i], b = i + 1 < r->n ? r->x[i + 1] : STEREO_W;
		if (r->flat[i] || b <= a) continue;
		if (s > 0 && (parts >> part[a] & 1)) paint(e, (float)a, (float)a + s, line[a]);
		if (s < 0 && (parts >> part[b - 1] & 1)) paint(e, (float)b + s, (float)b, line[b - 1]);
		row_pass(line, part, parts, a, b, s, e);
	}
}

void stereo_snow_over(const StereoSnow *snow, int n, const StereoFlat *flat, int scale, uint32_t *eye) {
	for (int k = 0; k < n; ++k) {
		const StereoFlake *t = &snow->flake[k];
		const uint8_t *pixels = snow->pixels[t->tile];
		for (int j = 0; j < 64; ++j) {
			int x = t->x + (j & 7), y = t->y + (j >> 3);
			if (!pixels[j] || x < 0 || x >= STEREO_W || y < 0 || y >= STEREO_H || stereo_flat_at(flat, x, y)) continue;
			paint(&(Eye){ eye, STEREO_W * scale, y * scale, scale }, (float)x, (float)x + 1, snow->colour[pixels[j]]);
		}
	}
}

void stereo_compose(const StereoPicture *p, int eye, float sep, int scale, uint32_t *out) {
	int w = STEREO_W * scale, all = 1 << STEREO_MAP | 1 << STEREO_SKY | 1 << STEREO_SPRITE;
	StereoRow rows[STEREO_H];
	memset(out, 0, sizeof *out * (size_t)w * (size_t)(STEREO_H * scale));
	for (int y = 0; y < STEREO_H; ++y) {
		float sky = stereo_shift(eye, sep, stereo_sky_depth(y));
		float map = stereo_shift(eye, sep, stereo_map_depth(y));
		const uint32_t *line = &p->picture[y * STEREO_W];
		const uint8_t *part = &p->part[y * STEREO_W];
		Eye e = { out, w, y * scale, scale };
		stereo_row(p->flat, y, &rows[y]);
		/* (the background at the map's depth first: where it is moved deep, the gap beside the map's edge is its own) */
		if (p->sky) {
			world_row(line, part, &rows[y], 1 << STEREO_SKY, map, &e);
			for (int i = 0; i < rows[y].n; ++i) {
				int a = rows[y].x[i], b = i + 1 < rows[y].n ? rows[y].x[i + 1] : STEREO_W;
				if (!rows[y].flat[i] && b > a) row_pass(line, part, 1 << STEREO_SKY, a, b, sky, &e);
			}
		}
		world_row(line, part, &rows[y], p->sky ? all & ~(1 << STEREO_SKY) : all, map, &e);
	}
	for (int k = 0; k < p->bodies->n; ++k) {
		const StereoBox *b = &p->bodies->box[k];
		float s = stereo_shift(eye, sep, stereo_body_depth(b));
		for (int y = b->y0; y < b->y1; ++y)
			row_pass(&p->picture[y * STEREO_W], &p->part[y * STEREO_W], 1 << STEREO_SPRITE, b->x0, b->x1, s, &(Eye){ out, w, y * scale, scale });
	}
	for (int y = 0; y < STEREO_H; ++y) {
		const StereoRow *r = &rows[y];
		for (int i = 0; i < r->n; ++i)
			if (r->flat[i]) row_pass(&p->picture[y * STEREO_W], &p->part[y * STEREO_W], all, r->x[i], i + 1 < r->n ? r->x[i + 1] : STEREO_W, 0.0f, &(Eye){ out, w, y * scale, scale });
	}
}
