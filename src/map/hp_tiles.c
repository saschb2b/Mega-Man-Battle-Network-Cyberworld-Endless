/* hp_tiles.h. Set pieces from the player's own maps. Read tile entries
 * directly, one map at a time. docs/rom/net-maps.md and docs/world/home/lans-hp.md. */
#include "hp_tiles.h"

#include <stdlib.h>
#include <string.h>

#include "area_src.h"
#include "bn6_map.h"
#include "props.h"
#include "lanhp.h"

typedef struct {
	HpTiles *art;
	AreaSrc map;
	AreaVram gfx;
	int tile[1024], bank[16];   /* original number -> room in the HP */
	bool bad, den;
} Source;

static void close_map(Source *s) {
	area_src_free(&s->map);
	area_vram_free(&s->gfx);
}

static bool open_map(Source *s, int group, int number, bool stairs) {
	close_map(s);
	memset(s->tile, 0, sizeof s->tile);
	memset(s->bank, 0, sizeof s->bank);
	if (s->bad) return false;
	bool read = stairs ? area_src_load(group, number, &s->map) : area_src_tiles(group, number, &s->map);
	if (read && area_src_vram(0, group, number, &s->gfx)) return true;
	s->bad = true;
	return false;
}

/* The two rings share their top and bottom rim tiles with the cyan
 * tracks on the old floor. Drop just the two track inks from bank 8
 * in this copy. The rim crosses both tracks, so keep its outline. */
static void trim_tracks(uint8_t *data) {
	for (int i = 0; i < 32; ++i) {
		int lo = data[i] & 15, hi = data[i] >> 4;
		if (lo == BN6_HP_TRACK_EDGE || lo == BN6_HP_TRACK_CENTRE) data[i] &= 0xF0;
		if (hi == BN6_HP_TRACK_EDGE || hi == BN6_HP_TRACK_CENTRE) data[i] &= 0x0F;
	}
}

/* Reserve tile zero for empty space and bank zero for the backdrop. */
static int tile(Source *s, int e) {
	int from = e & 1023;
	HpTiles *a = s->art;
	if (s->tile[from]) return s->tile[from];
	uint32_t at = (uint32_t)from * 32;
	for (int k = 0; k < 2; ++k) {
		if (at < s->gfx.vram[k]) continue;
		size_t off = at - s->gfx.vram[k];
		if (off + 32 > s->gfx.n[k] || a->count >= (s->den ? DEN_TILES : HP_TILES)) continue;
		memcpy(a->tiles[a->count], s->gfx.tiles[k] + off, 32);
		if (s->map.group == LANHP_GROUP && e >> 12 == BN6_HP_RIM_BANK) trim_tracks(a->tiles[a->count]);
		s->tile[from] = a->count++;
		return s->tile[from];
	}
	s->bad = true;
	return 0;
}

static int bank(Source *s, int from) {
	if (s->bank[from]) return s->bank[from];
	HpTiles *a = s->art;
	if ((size_t)(from + 1) * 32 > s->gfx.npal) {
		s->bad = true;
		return 0;
	}
	if (s->map.group == LANHP_GROUP && (from == BN6_HP_BLUE_BANK || from == BN6_HP_EXIT_BANK)) {
		memcpy(a->pal[from], s->gfx.pal + 32 * from, 32);
		s->bank[from] = from;
		return from;
	}
	for (int i = 1; i < a->banks; ++i)
		if (!memcmp(a->pal[i], s->gfx.pal + 32 * from, 32)) return s->bank[from] = i;
	if (a->banks >= 11) {
		s->bad = true;
		return 0;
	}
	memcpy(a->pal[a->banks], s->gfx.pal + 32 * from, 32);
	s->bank[from] = a->banks++;
	return s->bank[from];
}

/* Source pixels are measured from a map's top left. Destination pixels
 * are relative to the centre, as in area_px and area_py. The second
 * plane keeps the transparent overlaps of a foreground stamp intact. */
static void put_entry(Source *s, int u, int v, int e) {
	int k = e >> 12, col = u / 8 + HP_TW / 2, row = v / 8 + HP_TH / 2;
	if (col < 0 || row < 0 || col >= HP_TW || row >= HP_TH) { s->bad = true; return; }
	int d = row * HP_TW + col;
	uint16_t *below = &s->art->map[0][d], *above = &s->art->map[1][d];
	if (*above) *below = *above;
	uint16_t out = (uint16_t)(tile(s, e) | (e & 0xC00) | bank(s, k) << 12);
	if (*below) *above = out;
	else *below = out;
}

static int entry(Source *s, int x, int y, int plane) {
	int i = x / 8, j = y / 8;
	if (i < 0 || j < 0 || i >= s->map.tw || j >= s->map.th || plane >= s->map.layers) {
		s->bad = true;
		return 0;
	}
	return s->map.tile[plane][j * s->map.tw + i];
}

static void place(Source *s, int u, int v, int x, int y, int plane, int keep) {
	int e = entry(s, x, y, plane);
	if ((e & 1023) && (keep & (1 << (e >> 12)))) put_entry(s, u, v, e);
}

typedef struct { int x, y, w, h, plane, banks; } Cut;

static void stamp(Source *s, int u, int v, Cut c) {
	for (int y = 0; y < c.h; y += 8)
		for (int x = 0; x < c.w; x += 8)
			place(s, u + x, v + y, c.x + x, c.y + y, c.plane, c.banks);
}

/* Sky Area 3's floating courts. Keep the outside edges whole and shorten only the middle
 * courses. The rows of the practice floor change sides across the net. */
static void field(Source *s, const HpBay *b) {
	bool green = b->kind == HP_LAWN || b->kind == HP_MAIL || b->kind == HP_TERRACE;
	int z = hp_raised(b) ? HP_RISE : 0;
	int cx = b->x * 32 + b->w * 16, cy = b->y * 32 + b->h * 16;
	for (int v = -128; v < 128; v += 8)
		for (int u = -144; u < 144; u += 8) {
			int x = u / 2 - v - 2, y = u / 2 + v + 6;
			if (abs(x) > b->w * 16 + 12 || abs(y) > b->h * 16 + 12) continue;
			int a = (x < 0 ? -1 : 1) * (4 - b->w) * 16, d = (y < 0 ? -1 : 1) * (4 - b->h) * 16;
			bool pink = b->kind == HP_RING && y < 0;
			int sx = green ? 720 : pink ? 752 : 912;
			int sy = green ? 304 : pink ? 544 : 464;
			int k = green ? 5 : pink ? 3 : 2;
			int du = u + a + d, sv = sy + v + (d - a) / 2;
			int e = entry(s, sx + du, sv, 0);
			/* The source has a bridge at the right. Complete its rim
			 * from the intact left edge, using the game's H flip. */
			if (e >> 12 != k && du >= 0) e = entry(s, sx - du - 8, sv, 0) ^ 0x400;
			if ((e & 1023) && e >> 12 == k) put_entry(s, cx + cy + u, (cy - cx) / 2 + v - z, e);
		}
}

/* The long run of planks in Green Area 1. Two alternating panels,
 * already joined, run up-right. Each repeat begins 64 across, 32 up.
 * Both ends run under the rims of the two home pads. */
static void planks(Source *s, int start, int end, bool branch, int offset, int z) {
	for (int u = start; u < end; u += 8) {
		int col = (u + 256) % 64;
		int row = 416 - (col + 8) / 16 * 8;
		for (int j = -24; j <= 24; j += 8) {
			int v = row - 432 + (col - u) / 2 + j;
			int e = entry(s, 1152 + col, row + j, 0);
			if (!(e & 1023) || e >> 12 != 1) continue;
			if (branch) put_entry(s, offset - u - 8, v - offset / 2, e ^ 0x400);
			else put_entry(s, u + offset, v + offset / 2 - z, e);
		}
	}
}

static void planted(Source *s, int x, int y, bool flower) {
	Cut pot = flower ? (Cut){ 976, 256, 32, 32, 1, 1 << 11 } : (Cut){ 1008, 240, 32, 32, 1, 1 << 11 };
	stamp(s, x + y - 16, (y - x) / 2 - 16, pot);
}

static void garden(Source *s) {
	planks(s, -256, 280, false, 0, 0);
	/* Green Area 1's framed landings. The bank mask leaves the plank
	 * that joins the source map behind. */
	for (int i = 0; i < hp_bay_count; ++i) {
		const HpBay *b = hp_bay(i);
		if (b->kind == HP_CROSSING) {
			int u = 32 * b->x;
			planks(s, -32 * (b->y + b->h + 1), -32 * b->y, true, u, 0);
			/* Only the centre. The next row has the rail of a turn. */
			stamp(s, u - 32, -40 - u / 2, (Cut){ 416, 616, 64, 56, 0, 1 << 1 });
		}
		if (b->kind == HP_BRIDGE) planks(s, 32 * (b->x - 1), 32 * (b->x + b->w) + 16, false, 32 * (b->y + 1), HP_RISE);
		if (b->kind != HP_ARRIVAL && b->kind != HP_ROUTE && b->kind != HP_FILES) continue;
		int x = b->x * 32 + 48, y = b->y * 32 + 48;
		stamp(s, x + y - 96, (y - x) / 2 - 48, (Cut){ 832, 64, 192, 64, 0, 1 << 4 });
		stamp(s, x + y - 96, (y - x) / 2 + 16, (Cut){ 64, 512, 192, 40, 0, 1 << 4 });
	}
}

static void courtyard(Source *s) {
	for (int i = 0; i < hp_bay_count; ++i) {
		const HpBay *b = hp_bay(i);
		if (b->kind == HP_CAFE || b->kind == HP_LAWN || b->kind == HP_MAIL || b->kind == HP_ONLINE || (hp_raised(b) && b->kind != HP_BRIDGE))
			field(s, b);
	}
}

static void flowers(Source *s, const HpVisit *visit) {
	/* The two bookends have a clear approach between the planters. */
	planted(s, -272, -80, true);
	planted(s, -240, 48, true);
	planted(s, 272, -80, true);
	planted(s, 304, 48, true);
	/* Leave the plank and the guide's side open. */
	if (visit->spar) {
		planted(s, 80, 80, true);
		if (!visit->cafe) planted(s, 208, 48, true);
	}
	/* A pot flowers for each guardian passed. */
	static const int pots[][2] = { { -80, -48 }, { -80, 16 }, { -16, -48 }, { -16, 16 }, { 112, -48 }, { 112, 16 } };
	for (int i = 0; i < 6; ++i) planted(s, pots[i][0], pots[i][1], i < visit->acts);
	for (int i = 0; i < 3 && visit->pack >= 0; ++i) planted(s, -208, 80 + i * 32, i < visit->pack);
}

static void blue_pad(Source *s, int u, int v) {
	stamp(s, u - 40, v - 24, (Cut){ 88, 264, 80, 48, 1, (1 << BN6_HP_BLUE_BANK) | (1 << BN6_HP_RIM_BANK) });
}

/* A layer uses this same rim and the same four core inks. On a
 * bare sheet they land on plane zero. */
bool hp_ring_tiles(HpTiles *art) {
	Source *s = calloc(1, sizeof *s);
	if (!s) return false;
	s->art = art;
	art->count = art->banks = 1;
	if (open_map(s, LANHP_GROUP, LANHP_NUMBER, false)) blue_pad(s, 0, 0);
	close_map(s);
	bool ok = !s->bad;
	free(s);
	return ok;
}

static void home(Source *s, const HpVisit *visit) {
	/* The PC and route move with their native rings and rims. */
	blue_pad(s, -192 + HP_BLUE_DX, 80 - HP_BLUE_DX / 2);
	if (visit->cafe) blue_pad(s, HP_CAFE_X + HP_CAFE_Y, (HP_CAFE_Y - HP_CAFE_X) / 2);
	if (visit->spar) blue_pad(s, HP_DEN_X + HP_DEN_Y, (HP_DEN_Y - HP_DEN_X) / 2);
	int u = 192 + HP_PINK_DX, v = -112 - HP_PINK_DX / 2;
	stamp(s, u - 40, v - 24, (Cut){ 472, 72, 80, 48, 1, (1 << BN6_HP_EXIT_BANK) | (1 << BN6_HP_RIM_BANK) });
	if (!s->bad && !hp_link_build(s->art, u, v)) s->bad = true;
}

/* The two entrances to the garden are the same Green Area stair.
 * Its treads and ramp come from the same template, as on a layer. */
static void steps(Source *s, StairKit kit) {
	stairs_learn(&s->map, s->map.ex, s->map.ey, kit, false);
	const StairTemplate *t = &kit[STAIR_UP_NX][STAIR_NARROW];
	if (!t->ok || !t->front || t->len != 2 || t->rise != HP_RISE) { s->bad = true; return; }
	for (int i = 0; i < hp_bay_count; ++i) {
		const HpBay *b = hp_bay(i);
		if (b->kind != HP_STAIR) continue;
		for (int k = 0; k < t->ntiles; ++k) {
			const StairTile *p = &t->tiles[k];
			if (!(p->e1 & 1023)) continue;
			int u = 32 * (b->x + b->y) + p->px;
			int v = 16 * (b->y - b->x) + p->py;
			put_entry(s, u, v, p->e1);
		}
	}
}

bool hp_tiles(HpTiles *art, const HpVisit *visit, StairKit kit) {
	Source *s = calloc(1, sizeof *s);
	if (!s) return false;
	memset(art, 0, sizeof *art);
	s->art = art;
	art->count = art->banks = 1;
	if (!visit) {
		s->den = true;
		s->bad = !den_meadow(art);
		if (open_map(s, LANHP_GROUP, LANHP_NUMBER, false))
			blue_pad(s, DEN_EXIT_X + DEN_EXIT_Y, (DEN_EXIT_Y - DEN_EXIT_X) / 2);
	} else if (open_map(s, 0x92, 0, true)) {
		garden(s);
		steps(s, kit);
		if (open_map(s, 0x94, 2, false)) courtyard(s);
		if (open_map(s, 0x92, 0, false)) flowers(s, visit);
		if (open_map(s, LANHP_GROUP, LANHP_NUMBER, false)) home(s, visit);
	}
	close_map(s);
	bool ok = !s->bad;
	free(s);
	return ok;
}

/* Each table keeps the NetCafe counter's own second layer, collision
 * ring and occlusion cells. Co-locate the host with its native centre. */
static void desk_cells(CoordCell *out, const CoordCell *src, int n, int x, int y) {
	for (int i = 0; i < n; ++i) {
		out[i] = src[i];
		out[i].x += x;
		out[i].y += y;
	}
}

static void cafe_desk(Source *s, CafeDesks *d, const PropStamp *p, int x, int y) {
	if (d->nwall + p->nwalls > CAFE_CELLS || d->nprio + p->nprio > CAFE_CELLS) { s->bad = true; return; }
	desk_cells(d->walls + d->nwall, p->walls, p->nwalls, x, y);
	desk_cells(d->priority + d->nprio, p->prio, p->nprio, x, y);
	d->nwall += p->nwalls;
	d->nprio += p->nprio;
	for (int i = 0; i < p->ntiles; ++i) {
		const StairTile *t = &p->tiles[i];
		int u = x + y + t->px, v = (y - x) / 2 + t->py;
		put_entry(s, (u + 4) & ~7, (v + 4) & ~7, t->e1);
	}
}

bool cafe_tiles(HpTiles *art, CafeDesks *desks) {
	Source *s = calloc(1, sizeof *s);
	if (!s) return false;
	memset(art, 0, sizeof *art);
	s->art = art;
	art->count = art->banks = 1;
	if (open_map(s, 0x94, 2, false)) {
		field(s, &(HpBay){ -5, -2, 3, 4, HP_ONLINE });
		field(s, &(HpBay){ -2, -2, 4, 4, HP_LAWN });
		field(s, &(HpBay){ 2, -2, 3, 4, HP_ONLINE });
	}
	if (open_map(s, 0x92, 0, false)) {
		planted(s, -48, -48, true);
		planted(s, 48, 48, true);
		planted(s, 144, 48, true);
		planted(s, -144, -48, true);
	}
	if (open_map(s, 0x92, 1, true)) {
		PropStamp p = { 0 };
		if (props_learn_counter(&s->map, -28, -468, FACES_X, &p)) {
			cafe_desk(s, desks, &p, -16, -32);
			cafe_desk(s, desks, &p, 80, 0);
		} else s->bad = true;
		props_free(&p);
	}
	if (open_map(s, LANHP_GROUP, LANHP_NUMBER, false))
		blue_pad(s, CAFE_EXIT_X + CAFE_EXIT_Y, (CAFE_EXIT_Y - CAFE_EXIT_X) / 2);
	close_map(s);
	bool ok = !s->bad;
	free(s);
	return ok;
}
