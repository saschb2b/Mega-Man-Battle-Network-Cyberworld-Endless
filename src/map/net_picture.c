/* net_picture.h. Whole pixels are read through the map's own tiles, the
 * smaller sizes are pictures of their own: read a pixel in four, a map
 * from far above was a field of sparks. */
#include "net_picture.h"

#include <stdlib.h>
#include <string.h>

#include "area_src.h"
#include "bn6_map.h"
#include "emu.h"
#include "lean.h"
#include "platform.h"
#include "rom.h"

enum { VRAM = 0x10000, SIZES = 5, HALF = 1, QUARTER = 2, EIGHTH = 3, SMALLEST = 4, ROWS_A_STEP = 6, SOLID = 0x8000 };

/* A tile of a map with what lies on it, `of` its two entries, at half its
 * size and at a quarter. The last one met of each KNOWN is kept while the
 * map is taken in, which has the same few over and over. */
typedef struct { uint32_t of; uint16_t half[16], quarter[4]; } Small;
enum { KNOWN_BITS = 9, KNOWN = 1 << KNOWN_BITS };

struct NetPicture {
	int tw, th, layers;     /* its size in tiles */
	bool wide;              /* 256-colour tiles */
	uint16_t *cell[2];      /* its map entries, the second layer in front */
	uint8_t *tiles;         /* as VRAM has them */
	uint16_t colour[256];   /* BGR555 and SOLID, 0 the dark at the bottom of a hole */
	uint16_t *at[SIZES];    /* the picture 1 / 2^k its size, [0] none (the tiles), [HALF] none where memory is short */
	int rows;               /* of tiles, taken into it */
	Small *known;           /* KNOWN of them, none once it is whole */
	bool whole;
	int gap_u, gap_v;
};

static size_t across(const NetPicture *p, int k) { return (size_t)((p->tw * 8 + (1 << k) - 1) >> k); }
static size_t down(const NetPicture *p, int k) { return (size_t)((p->th * 8 + (1 << k) - 1) >> k); }

/* Central Area 3's great hole: flat dark at its bottom, in this colour,
 * through which the Net below shows, and where it is widest between the
 * blocks that hang in it */
enum { HOLE_GROUP = 0x90, HOLE_NUMBER = 2, HOLE_DARK = 0x3000, HOLE_U = 687, HOLE_V = 355 };
static bool the_hole(const NetPictureOf *of) { return of->rom == SLOT_BN6 && of->group == HOLE_GROUP && of->number == HOLE_NUMBER; }

/* ---- the map's tiles ---- */

static void take_block(uint8_t *tiles, uint32_t to, const uint8_t *from, size_t n) {
	if (from && to < VRAM) memcpy(tiles + to, from, n < VRAM - to ? n : VRAM - to);
}

static void take_colours(NetPicture *p, const uint8_t *pal, size_t n, const NetPictureOf *of) {
	bool hole = the_hole(of);
	for (size_t i = 0; i < 256; ++i) {
		int c = 2 * i + 1 < n ? (pal[2 * i] | pal[2 * i + 1] << 8) & 0x7FFF : 0;
		p->colour[i] = (uint16_t)(hole && c == HOLE_DARK ? 0 : c | SOLID);
	}
}

static bool from_rom(NetPicture *p, const NetPictureOf *of) {
	AreaSrc a;
	AreaVram v;
	if (!area_src_tiles_as(of->rom, of->group, of->number, &a)) return false;
	p->tw = a.tw; p->th = a.th; p->layers = a.layers;
	for (int l = 0; l < 2; ++l) { p->cell[l] = a.tile[l]; a.tile[l] = NULL; }
	area_src_free(&a);
	if (!area_src_vram(of->rom, of->group, of->number, &v)) return false;
	for (int k = 0; k < 2; ++k) take_block(p->tiles, v.vram[k], v.tiles[k], v.n[k]);
	take_colours(p, v.pal, v.npal, of);
	area_vram_free(&v);
	p->wide = area_src_bpp8(of->rom, of->group, of->number);
	return true;
}

/* An LZ77 block of the core's ROM copy (free it) */
static uint8_t *unpacked(uint32_t at, size_t *n) {
	size_t size = emu_read32(at) >> 8, most = 4 + size + size / 8 + 8;
	*n = 0;
	if (!size || size > 2 * VRAM) return NULL;
	uint8_t *raw = malloc(most), *out = NULL;
	if (raw) {
		emu_read_bytes(at, raw, (uint32_t)most);
		out = lz77_decompress(raw, most, n);
	}
	free(raw);
	return out;
}

static bool from_core(NetPicture *p, const NetPictureOf *of) {
	uint32_t desc, coord;
	if (!emu_ready() || !area_src_slots(of->group, of->number, &desc, &coord)) return false;
	desc += 0x08000000u;
	uint32_t set = emu_read32(desc), pal = emu_read32(desc + 4), map = emu_read32(desc + 8);
	for (uint32_t k = 0; k < 2; ++k) {
		size_t words = emu_read32(set + 12 * k), n;
		if (!words) continue;
		uint8_t *block = unpacked(set + emu_read32(set + 12 * k + 4), &n);
		take_block(p->tiles, emu_read32(set + 12 * k + 8), block, words * 4 < n ? words * 4 : n);
		free(block);
	}
	uint8_t colours[512];
	uint32_t held = emu_read32(pal);
	if (held > sizeof colours) held = sizeof colours;
	emu_read_bytes(pal + 4, colours, held);
	take_colours(p, colours, held, of);
	p->tw = emu_read8(map); p->th = emu_read8(map + 1);
	p->wide = emu_read8(map + BN6_TILEMAP_COLOURS) == 1;
	size_t n, cells = (size_t)p->tw * (size_t)p->th;
	uint8_t *entries = unpacked(map + BN6_MAP_TILEMAP_HEAD, &n);
	for (; entries && p->layers < 2 && cells && n >= (size_t)(p->layers + 1) * cells * 2; ++p->layers) {
		uint16_t *to = p->cell[p->layers] = malloc(cells * 2);
		if (!to) break;
		const uint8_t *e = entries + (size_t)p->layers * cells * 2;
		for (size_t i = 0; i < cells; ++i) to[i] = (uint16_t)(e[2 * i] | e[2 * i + 1] << 8);
	}
	free(entries);
	return p->layers > 0;
}

/* Its tiles in one palette bank read as another's (NetAreaDef.recolour) */
static void rebank(NetPicture *p, uint32_t pairs) {
	uint8_t to[16];
	for (int k = 0; k < 16; ++k) to[k] = (uint8_t)k;
	for (uint32_t q = pairs; q; q >>= 8) to[q >> 4 & 15] = (uint8_t)(q & 15);
	for (int l = 0; pairs && l < p->layers; ++l)
		for (int i = 0; i < p->tw * p->th; ++i) p->cell[l][i] = (uint16_t)((p->cell[l][i] & 0x0FFF) | to[p->cell[l][i] >> 12] << 12);
}

NetPicture *net_picture_begin(const NetPictureOf *of) {
	NetPicture *p = calloc(1, sizeof *p);
	if (!p) return NULL;
	p->tiles = calloc(VRAM, 1);
	bool ok = p->tiles && (of->rom == NET_PICTURE_INSTALLED ? from_core(p, of) : from_rom(p, of)) && p->tw > 0 && p->th > 0;
	if (ok) rebank(p, of->recolour);
	for (int k = LEAN_FEW_AREAS_SEEN ? QUARTER : HALF; ok && k < SIZES; ++k) {
		p->at[k] = calloc(across(p, k) * down(p, k), sizeof *p->at[k]);
		ok = p->at[k] || k == HALF;
	}
	if (the_hole(of)) { p->gap_u = HOLE_U; p->gap_v = HOLE_V; }
	if (ok) p->known = calloc(KNOWN, sizeof *p->known);
	if (ok) return p;
	net_picture_free(p);
	return NULL;
}

void net_picture_free(NetPicture *p) {
	if (!p) return;
	for (int l = 0; l < 2; ++l) free(p->cell[l]);
	for (int k = 0; k < SIZES; ++k) free(p->at[k]);
	free(p->known);
	free(p->tiles);
	free(p);
}

/* ---- its sizes ---- */

static inline unsigned ink(const NetPicture *p, unsigned e, int x, int y) {
	const uint8_t *t = p->tiles + (e & 0x3FF) * (p->wide ? 64 : 32);
	if (e & 0x400) x = 7 - x;
	if (e & 0x800) y = 7 - y;
	if (p->wide) return (e & 0x3FF) < VRAM / 64 ? t[y * 8 + x] : 0;
	unsigned c = t[y * 4 + x / 2] >> (x & 1 ? 4 : 0) & 15;
	return c ? (e >> 12) * 16 + c : 0;
}

/* The map's pixel (u, v), 0 where there is none */
static inline unsigned pixel(const NetPicture *p, int u, int v) {
	size_t cell = (size_t)(v >> 3) * (size_t)p->tw + (size_t)(u >> 3);
	for (int l = p->layers - 1; l >= 0; --l) {
		unsigned e = p->cell[l][cell], c = e & 0x3FF ? ink(p, e, u & 7, v & 7) : 0;
		if (c) return p->colour[c];
	}
	return 0;
}

/* Whether tile (x, y) is in a hole broken about pixel (u, v) */
static bool broken(int x, int y, int u, int v, int half) {
	unsigned rough = (unsigned)(y * 131 + x) * 2654435761u >> 26;   /* (0 to 63) */
	return abs(x * 8 + 4 - u) + 2 * abs(y * 8 + 4 - v) < half * (224 + (int)rough) / 256;
}

void net_picture_break(NetPicture *p, int u, int v, int half, uint16_t *out) {
	for (int j = 0; j < half; ++j) for (int i = 0; i < 2 * half; ++i) {
		int a = u - half + i, b = v - half / 2 + j;
		bool was = a >= 0 && b >= 0 && a < p->tw * 8 && b < p->th * 8 && broken(a >> 3, b >> 3, u, v, half);
		*out++ = was ? (uint16_t)pixel(p, a, b) : 0;
	}
	for (int l = 0; l < p->layers; ++l) for (int y = 0; y < p->th; ++y) for (int x = 0; x < p->tw; ++x)
		if (broken(x, y, u, v, half)) p->cell[l][y * p->tw + x] = 0;
}

/* A colour's red, blue and green with room between them for four to be summed */
static inline uint32_t apart(unsigned c) { return (c | (uint32_t)c << 16) & 0x3E07C1F; }

/* Four pixels as one: none where most of them are none */
static inline uint16_t blend(unsigned a, unsigned b, unsigned c, unsigned d) {
	uint32_t sum = apart(a) + apart(b) + apart(c) + apart(d);
	int by = 2;
	if (!(a && b && c && d)) {
		const int n = !!a + !!b + !!c + !!d;
		if (n < 2) return 0;
		if (n == 3) sum += apart(d ? d : c);   /* (the last of them counts twice) */
		else by = 1;
	}
	sum >>= by;
	return (uint16_t)((sum & 0x7C1F) | (sum >> 16 & 0x3E0) | SOLID);
}

/* A picture w wide, made half its size (w2 wide) */
static void halve(const uint16_t *from, int w, int h, uint16_t *to, int w2) {
	for (int y = 0; y + 1 < h; y += 2)
		for (int x = 0; x + 1 < w; x += 2) {
			const uint16_t *f = from + (size_t)y * (size_t)w + x;
			to[(size_t)(y / 2) * (size_t)w2 + x / 2] = blend(f[0], f[1], f[w], f[w + 1]);
		}
}

/* Row y of the tile in the map's `cell` as numbers of its palette, 0 where it
 * has none, the second layer over the first: as pixel() has them one by one.
 * False: there is no tile. */
static inline bool tile_row(const NetPicture *p, const uint16_t entry[2], unsigned y, uint8_t to[8]) {
	bool any = false;
	for (int l = 0; l < p->layers; ++l) {
		const unsigned e = entry[l], over = e & 0x400 ? 7 : 0, at = e & 0x800 ? 7 - y : y;
		if (!(e & 0x3FF)) continue;
		if (!any) memset(to, 0, 8);
		any = true;
		if (p->wide) {
			const uint8_t *row = p->tiles + (e & 0x3FF) * 64 + at * 8;
			for (unsigned x = 0; x < 8; ++x) if (row[x]) to[x ^ over] = row[x];
			continue;
		}
		const uint8_t *row = p->tiles + (e & 0x3FF) * 32 + at * 4;
		const unsigned bank = e >> 12 << 4;
		uint32_t eight = (uint32_t)row[0] | (uint32_t)row[1] << 8 | (uint32_t)row[2] << 16 | (uint32_t)row[3] << 24;
		for (unsigned x = over; eight; eight >>= 4, x = over ? x - 1 : x + 1) if (eight & 15) to[x] = (uint8_t)(bank | (eight & 15));
	}
	return any;
}

static void make_small(const NetPicture *p, uint32_t of, Small *s) {
	const uint16_t entry[2] = { (uint16_t)of, (uint16_t)(of >> 16) };
	uint16_t full[64] = { 0 };
	uint8_t eight[8] = { 0 };
	for (unsigned y = 0; y < 8 && tile_row(p, entry, y, eight); ++y) for (unsigned x = 0; x < 8; ++x) full[y * 8 + x] = eight[x] ? p->colour[eight[x]] : 0;
	s->of = of;
	halve(full, 8, 8, s->half, 4);
	halve(s->half, 4, 4, s->quarter, 2);
}

/* A tile of the map taken into its half and its quarter */
static void take_cell(NetPicture *p, int tx, int ty) {
	const size_t cell = (size_t)ty * (size_t)p->tw + (size_t)tx, w = (size_t)p->tw;
	const uint32_t of = p->cell[0][cell] | (p->layers > 1 ? (uint32_t)p->cell[1][cell] << 16 : 0);
	Small one, *s = p->known ? &p->known[of * 0x9E3779B1u >> (32 - KNOWN_BITS)] : &one;
	if (!(of & 0x3FF03FF)) return;   /* (neither entry has a tile) */
	if (s == &one || s->of != of) make_small(p, of, s);
	for (size_t y = 0; p->at[HALF] && y < 4; ++y) memcpy(p->at[HALF] + ((size_t)ty * 4 + y) * w * 4 + tx * 4, s->half + y * 4, 4 * sizeof *s->half);
	for (size_t y = 0; y < 2; ++y) memcpy(p->at[QUARTER] + ((size_t)ty * 2 + y) * w * 2 + tx * 2, s->quarter + y * 2, 2 * sizeof *s->quarter);
}

/* Whether nothing stands on the ring `r` tiles round tile (x, y) */
static bool ring_clear(const NetPicture *p, int x, int y, int r) {
	for (int j = y - r; j <= y + r; ++j)
		for (int i = x - r; i <= x + r; i += j == y - r || j == y + r || !r ? 1 : 2 * r)
			if (i >= 0 && j >= 0 && i < p->tw && j < p->th && p->at[EIGHTH][(size_t)j * (size_t)p->tw + i]) return false;
	return true;
}

/* How far round tile (x, y) nothing stands, WIDEST rings at most: `far`'s
 * answer where the tile is one of the map's */
enum { WIDEST = 7, NARROWEST = 2 };
static int opening(const NetPicture *p, const uint8_t *far, int x, int y) {
	int r = 0;
	if (far && x >= 0 && y >= 0 && x < p->tw && y < p->th) return far[y * p->tw + x];
	while (r < WIDEST && ring_clear(p, x, y, r)) ++r;
	return r;
}

/* ... for every tile of the map at once: a ring more than the nearest of the
 * tiles round it, met from both of the map's ends */
static uint8_t *openings(const NetPicture *p) {
	const int w = p->tw, h = p->th;
	uint8_t *far = malloc((size_t)w * (size_t)h);
	if (!far) return NULL;
	for (int i = 0; i < w * h; ++i) far[i] = p->at[EIGHTH][i] ? 0 : WIDEST;
	for (int back = 0; back < 2; ++back) for (int m = 0; m < h; ++m) for (int n = 0; n < w; ++n) {
		const int d = back ? 1 : -1, x = back ? w - 1 - n : n;
		uint8_t *at = far + (back ? h - 1 - m : m) * w + x;
		int r = *at;
		if (r && n && at[d] < r) r = at[d] + 1;
		for (int k = -1; r && m && k <= 1; ++k) if (x + k >= 0 && x + k < w && at[d * w + k] < r) r = at[d * w + k] + 1;
		*at = (uint8_t)r;
	}
	return far;
}

/* From the middle outward, a wider opening worth some way to it: a floor
 * without one is passed at its edge, where nothing stands any more */
static void find_gap(NetPicture *p) {
	enum { WORTH = 8 };
	uint8_t *far = openings(p);
	int best = -10000, mx = p->tw / 2, my = p->th / 2;
	for (int off = 0; off < p->tw / 2 + p->th && WIDEST * WORTH - off > best; ++off)
		for (int dy = -off / 2; dy <= off / 2; ++dy)
			for (int side = -1; side <= 1; side += 2) {
				int x = mx + side * (off - 2 * abs(dy)), y = my + dy, r = opening(p, far, x, y);
				if (r < NARROWEST || r * WORTH - off <= best) continue;
				best = r * WORTH - off;
				p->gap_u = x * 8 + 4;
				p->gap_v = y * 8 + 4;
			}
	free(far);
}

bool net_picture_step(NetPicture *p) {
	if (p->whole) return true;
	if (p->rows < p->th) {
		for (int to = p->rows + ROWS_A_STEP; p->rows < to && p->rows < p->th; ++p->rows)
			for (int x = 0; x < p->tw; ++x) take_cell(p, x, p->rows);
		return false;
	}
	halve(p->at[QUARTER], p->tw * 2, p->th * 2, p->at[EIGHTH], p->tw);
	halve(p->at[EIGHTH], p->tw, p->th, p->at[SMALLEST], (int)across(p, SMALLEST));
	if (!p->gap_u) find_gap(p);
	free(p->known);
	p->known = NULL;
	return p->whole = true;
}

void net_picture_gap(const NetPicture *p, int *u, int *v) { *u = p->gap_u; *v = p->gap_v; }
void net_picture_at(const NetPicture *p, int x, int y, int *u, int *v) { *u = area_px(p->tw, x, y); *v = area_py(p->th, x, y); }

/* ---- looked down on ---- */

/* A floor as this picture has it: which of its sizes, its place in 65536ths
 * of its pixel at the picture's corner and a pixel on, the columns it can
 * reach, and its colours as far as the dark has them: at its whole size those
 * of its palette, SEEN and 0 where nothing is, else a table for each channel.
 * (Within the map its place holds in 32 bits, in which a handheld counts.) */
enum { SEEN = 1 << 24 };
typedef struct {
	const NetPicture *map;
	int size, step, left, right;
	int64_t u, v;
	union { uint32_t ink[256]; struct { uint32_t red[32], green[32], blue[32]; } of; } in;
	int past;
} View;

static void colours_of(View *w, const NetFloor *f) {
	static const int deep[3] = { 8, 12, 46 };
	uint32_t in[3][32];
	for (int i = 0; i < 32; ++i) for (int k = 0; k < 3; ++k) {
		int c = i << 3 | i >> 2;
		in[k][i] = (uint32_t)(c + (deep[k] - c) * f->dark / 256) << (8 * k);
	}
	if (w->size) { memcpy(&w->in.of, in, sizeof in); return; }
	for (unsigned i = 0; i < 256; ++i) {
		const unsigned c = i ? f->map->colour[i] : 0;
		w->in.ink[i] = c ? SEEN | in[0][c & 31] | in[1][c >> 5 & 31] | in[2][c >> 10 & 31] : 0;
	}
}

static void view_of(View *w, const NetFloor *f, int x, int y) {
	*w = (View){ .map = f->map, .step = (int)(((int64_t)1 << 32) / f->size), .past = f->past };
	/* (the size nearest the one asked for: from three quarters of its own to half as large again) */
	for (int size = f->size; size < 49152 && w->size < SMALLEST; size *= 2) ++w->size;
	if (w->size == HALF && !f->map->at[HALF]) w->size = 0;
	w->u = ((int64_t)f->u << 16) - (int64_t)w->step * x + w->step / 2;
	w->v = ((int64_t)f->v << 16) - (int64_t)w->step * y + w->step / 2;
	int64_t wide = (int64_t)(f->map->tw * 8) << 16, from = w->u < 0 ? (-w->u + w->step - 1) / w->step : 0;
	int64_t to = w->u < wide ? (wide - w->u + w->step - 1) / w->step : 0;
	w->left = from < CORE_W ? (int)from : CORE_W;
	w->right = to < CORE_W ? (int)to : CORE_W;
	colours_of(w, f);
}

/* Its row of the map at the picture's `row`, -1 none */
static int row_at(const View *w, int row) {
	const int64_t v = (w->v + (int64_t)w->step * row) >> 16;
	return v < 0 || v >= w->map->th * 8 ? -1 : (int)v;
}

/* What is nearer goes over what is under it as it goes past */
static uint32_t over(uint32_t under, uint32_t nearer, int past) {
	uint32_t k = (uint32_t)past, n = 256 - k;
	return (((nearer & 0xFF00FF) * n + (under & 0xFF00FF) * k) >> 8 & 0xFF00FF) | (((nearer & 0xFF00) * n + (under & 0xFF00) * k) >> 8 & 0xFF00);
}

/* The columns of a row with nothing in them yet, in stretches from `from` to
 * before `to`; there is one with something between any two of them */
typedef struct { int n; struct { uint8_t from, to; } at[CORE_W / 2 + 1]; } Open;

static inline void leave(Open *o, int from, int to) {
	if (from >= to) return;
	o->at[o->n].from = (uint8_t)from;
	o->at[o->n++].to = (uint8_t)to;
}

/* A floor's whole tiles along row `v` of it, from column `i` to before `to`:
 * into what is open, noting what is left so from `from` on, which is
 * returned; or, `left` none, over what is there as it goes past. (Near the
 * eye half of a floor is the gap in it, passed a tile at a time.) */
static int lay_tiles(const View *w, int v, uint32_t *px, int i, int to, int from, Open *left) {
	const NetPicture *p = w->map;
	const uint32_t step = (uint32_t)w->step;
	const size_t cells = (size_t)(v >> 3) * (size_t)p->tw;
	uint8_t eight[8] = { 0 };
	for (uint32_t u = (uint32_t)w->u + step * (uint32_t)i; i < to;) {
		const uint32_t tile = u >> 19;
		const uint16_t entry[2] = { p->cell[0][cells + tile], p->layers > 1 ? p->cell[1][cells + tile] : 0 };
		const bool any = tile_row(p, entry, (unsigned)v & 7, eight);
		for (; i < to && u >> 19 == tile; ++i, u += step) {
			const uint32_t c = any ? w->in.ink[eight[u >> 16 & 7]] : 0;
			if (!c) continue;
			px[i] = left ? c & (SEEN - 1) : over(px[i], c, w->past);
			if (left) leave(left, from, i);
			from = i + 1;
		}
	}
	return from;
}

/* ... a floor's smaller picture's */
static int lay_line(const View *w, int v, uint32_t *px, int i, int to, int from, Open *left) {
	const uint16_t *line = w->map->at[w->size] + (size_t)(v >> w->size) * across(w->map, w->size);
	const uint32_t step = (uint32_t)w->step;
	const int by = 16 + w->size;
	for (uint32_t u = (uint32_t)w->u + step * (uint32_t)i; i < to; ++i, u += step) {
		const unsigned c = line[u >> by];
		if (!c) continue;
		px[i] = w->in.of.red[c & 31] | w->in.of.green[c >> 5 & 31] | w->in.of.blue[c >> 10 & 31];
		leave(left, from, i);
		from = i + 1;
	}
	return from;
}

/* A row of a floor into what is `open` of it, and what it leaves open then.
 * False: the floor has no such row. */
static bool lay_row(const View *w, int row, uint32_t *px, const Open *open, Open *left) {
	const int v = row_at(w, row);
	if (v < 0) return false;
	left->n = 0;
	for (int k = 0; k < open->n; ++k) {
		const int from = open->at[k].from, end = open->at[k].to, i = from > w->left ? from : w->left, to = end < w->right ? end : w->right;
		leave(left, (w->size ? lay_line : lay_tiles)(w, v, px, i, to, from, left), end);
	}
	return true;
}

void net_picture_draw(uint32_t *px, const NetFloor *floor, int n, int x, int y) {
	enum { MOST = 8, ROWS = LEAN_COARSE_LIGHT ? 2 : 1 };   /* (rows of the picture to one of a floor) */
	View view[MOST];
	if (n < 1) return;
	if (n > MOST) n = MOST;
	for (int k = 0; k < n; ++k) view_of(&view[k], &floor[k], x, y);
	const View *w = &view[0];
	const int first = w->past > 0 && !w->size;
	for (int row = 0; row < CORE_H; row += ROWS, px += ROWS * CORE_W) {
		Open open[2];   /* (before a floor and after it, by turns) */
		open[0].n = 0;
		leave(&open[0], 0, CORE_W);
		for (int k = first, now = 0; k < n && open[now].n; ++k) if (lay_row(&view[k], row, px, &open[now], &open[!now])) now = !now;
		const int v = first && w->past < 256 ? row_at(w, row) : -1;
		if (v >= 0) lay_tiles(w, v, px, w->left, w->right, 0, NULL);
		if (ROWS > 1) memcpy(px + CORE_W, px, CORE_W * sizeof *px);
	}
}
