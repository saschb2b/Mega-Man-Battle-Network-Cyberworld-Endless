#include "gba_layers.h"

#include <string.h>

#include "gba_tiles.h"

#define W 240
#define H 160

/* ---- the sprites ---- */

static const uint8_t sizes[3][4][2] = { { { 8, 8 }, { 16, 16 }, { 32, 32 }, { 64, 64 } }, { { 16, 8 }, { 32, 8 }, { 32, 16 }, { 64, 32 } },
	{ { 8, 16 }, { 8, 32 }, { 16, 32 }, { 32, 64 } } };

/* The sprite data wraps at 32 KiB. In 1D an 8-bit tile can start
 * on the last 32 bytes, so wrap the row address, not just the tile.
 * In 2D each tile row wraps horizontally within its 32 slots. */
static inline const uint8_t *obj_row(const GbaVideo *v, unsigned first, unsigned cols, unsigned col, unsigned y, bool wide, bool flat) {
	unsigned slots = wide ? 2u : 1u, tile;
	if (flat) tile = first + ((y >> 3) * cols + col) * slots;
	else {
		if (wide) first &= ~1u;
		tile = (first & ~31u) + (y >> 3) * 32u + ((first + col * slots) & 31u);
	}
	return v->vram + 0x10000u + ((tile * 32u + (y & 7u) * 4u * slots) & 0x7FFFu);
}

/* The sprites' palette entry (of their 256) a sprite's tiles show at
 * (tx, ty) in it, 0 clear */
static unsigned obj_pixel(const GbaVideo *v, unsigned a0, unsigned a2, int w, int tx, int ty, bool flat) {
	bool wide = (a0 & 0x2000u) != 0;
	unsigned ix = (unsigned)tx & 7u;
	const uint8_t *row = obj_row(v, a2 & 0x3FFu, (unsigned)w >> 3, (unsigned)tx >> 3, (unsigned)ty, wide, flat);
	if (wide) return row[ix];
	unsigned byte = row[ix >> 1];
	unsigned n = (ix & 1u) ? byte >> 4 : byte & 15u;
	return n ? (a2 >> 12) * 16u + n : 0u;
}

/* A sprite's palette entry as mGBA shows it (5 bits a channel, its top
 * bits again below) */
static uint32_t obj_colour(const GbaVideo *v, unsigned n) {
	unsigned c = gba_rd16(v->pal, 0x200u + n * 2u);
	uint32_t out = 0xFF000000u;
	for (unsigned s = 0; s < 3; ++s) {
		unsigned ch = c >> (5u * s) & 31u;
		out |= (ch << 3 | ch >> 2) << (8u * s);
	}
	return out;
}

typedef struct { unsigned a0, a1, a2; int x0, y0, w, h, bw, bh, pa, pb, pc, pd; bool turned; } Obj;

/* OAM's entry `n`: false where it is off or a window's */
static bool obj_entry(const GbaVideo *v, int n, Obj *o) {
	unsigned at = (unsigned)n * 8u;
	*o = (Obj){ gba_rd16(v->oam, at), gba_rd16(v->oam, at + 2u), gba_rd16(v->oam, at + 4u), 0, 0, 0, 0, 0, 0, 256, 0, 0, 256, false };
	o->turned = (o->a0 & 0x100u) != 0;
	unsigned shape = o->a0 >> 14;
	if ((!o->turned && (o->a0 & 0x200u)) || (o->a0 >> 10 & 3u) == 2 || shape == 3) return false;
	bool twice = o->turned && (o->a0 & 0x200u);
	o->w = sizes[shape][o->a1 >> 14][0];
	o->h = sizes[shape][o->a1 >> 14][1];
	o->bw = twice ? o->w * 2 : o->w;
	o->bh = twice ? o->h * 2 : o->h;
	o->x0 = (int)(o->a1 & 0x1FFu);
	o->y0 = (int)(o->a0 & 0xFFu);
	if (o->x0 >= W) o->x0 -= 512;
	if (o->y0 >= H) o->y0 -= 256;
	if (o->turned) {
		unsigned group = (o->a1 >> 9 & 31u) * 32u;
		o->pa = (int16_t)gba_rd16(v->oam, group + 6u); o->pb = (int16_t)gba_rd16(v->oam, group + 14u);
		o->pc = (int16_t)gba_rd16(v->oam, group + 22u); o->pd = (int16_t)gba_rd16(v->oam, group + 30u);
	}
	return true;
}

/* ... and false where it is off the screen */
static bool obj_read(const GbaVideo *v, int n, Obj *o) { return obj_entry(v, n, o) && o->x0 + o->bw > 0 && o->y0 + o->bh > 0; }

/* The pixel of its tiles its box's (ix, iy) shows: false where none */
static bool obj_texel(const Obj *o, int ix, int iy, int *tx, int *ty) {
	if (!o->turned) {
		*tx = (o->a1 & 0x1000u) ? o->w - 1 - ix : ix;
		*ty = (o->a1 & 0x2000u) ? o->h - 1 - iy : iy;
		return true;
	}
	int dx = ix - o->bw / 2, dy = iy - o->bh / 2;
	*tx = ((o->pa * dx + o->pb * dy) >> 8) + o->w / 2;
	*ty = ((o->pc * dx + o->pd * dy) >> 8) + o->h / 2;
	return *tx >= 0 && *ty >= 0 && *tx < o->w && *ty < o->h;
}

/* A sprite of one colour, wider than high: the blob BN6 lays under one who
 * stands (measured: MegaMan's a 32x8 of one dark colour) */
static bool obj_blob(const GbaVideo *v, const Obj *o, bool flat) {
	unsigned first = 0;
	if (o->turned || o->w < 2 * o->h) return false;
	for (int ty = 0; ty < o->h; ++ty)
		for (int tx = 0; tx < o->w; ++tx) {
			unsigned c = obj_pixel(v, o->a0, o->a2, o->w, tx, ty, flat);
			if (c && first && c != first) return false;
			if (c) first = c;
		}
	return first != 0;
}

/* The way a sprite's entry is read: somebody (or something of the HUD's), a
 * pad said to lie on the floor, or a blob under who stands */
enum { STANDS, LAID, BLOB };
static int obj_kind(const GbaVideo *v, const Obj *o, int n, bool flat) {
	if (o->a0 >> 10 & 3u) return STANDS;
	return v->laid && v->laid[n] ? LAID : obj_blob(v, o, flat) ? BLOB : STANDS;
}

/* Entry `n`'s pixel over what of the sprites is at `i` already: of two the
 * lower priority's shows, then the earlier entry's, and the other is
 * behind it where it is somebody else's */
static void obj_over(GbaLayers *out, int i, int n, unsigned p, bool sheer) {
	int was = out->obj[i];
	bool other = was && out->bank[was - 1] != out->bank[n];
	if (was && out->prio[i] <= p) {
		if (other && !sheer && !out->behind[i]) out->behind[i] = (uint8_t)(n + 1);
		return;
	}
	if (other && !out->sheer[i]) out->behind[i] = (uint8_t)was;
	out->obj[i] = (uint8_t)(n + 1);
	out->sheer[i] = sheer;
	out->prio[i] = (uint8_t)p;
}

static void objs(const GbaVideo *v, GbaLayers *out) {
	bool flat = (gba_rd16(v->io, 0) & 0x40u) != 0;
	for (int n = 0; n < GBA_OBJS; ++n) {
		Obj o;
		out->w[n] = 0;
		if (!obj_read(v, n, &o)) continue;
		out->x[n] = (int16_t)o.x0; out->y[n] = (int16_t)o.y0;
		out->w[n] = (uint8_t)o.bw; out->h[n] = (uint8_t)o.bh;
		out->bank[n] = (uint8_t)(o.a2 >> 12);
		unsigned p = o.a2 >> 10 & 3u;
		int kind = obj_kind(v, &o, n, flat);
		out->shadow[n] = kind == BLOB;
		for (int iy = 0; iy < o.bh; ++iy)
			for (int ix = 0; ix < o.bw; ++ix) {
				int sx = o.x0 + ix, sy = o.y0 + iy, tx, ty, i = sy * W + sx;
				if (sx < 0 || sy < 0 || sx >= W || sy >= H) continue;
				unsigned c = obj_texel(&o, ix, iy, &tx, &ty) ? obj_pixel(v, o.a0, o.a2, o.w, tx, ty, flat) : 0;
				if (!c) continue;
				if (kind == STANDS) obj_over(out, i, n, p, (o.a0 >> 10 & 3u) == 1);
				else if (kind == BLOB) out->blob[i] = (uint8_t)(p + 1);
				else if (!out->pad[i] && v->pal) out->pad[i] = obj_colour(v, c);
			}
	}
}

/* The last y under the screen BN6 keeps a piece at: past it, it is over it */
#define UNDER_LAST 192

/* A piece of somebody (or, `laid`, a pad's) past the screen's edge, its pixels there */
static void past_piece(const GbaVideo *v, const Obj *o, int n, bool laid, bool flat, GbaPast *out) {
	uint32_t *to = laid ? out->pad : out->stand;
	for (int iy = 0; iy < o->bh; ++iy) {
		int y = o->y0 + iy;
		if (y < -GBA_OVER || y >= H + GBA_BELOW) continue;
		for (int ix = 0; ix < o->bw; ++ix) {
			int x = o->x0 + ix, i = gba_wide(x, y), tx, ty;
			if (x < -GBA_ASIDE || x >= W || (x >= 0 && y >= 0 && y < H) || to[i] || !obj_texel(o, ix, iy, &tx, &ty)) continue;
			unsigned c = obj_pixel(v, o->a0, o->a2, o->w, tx, ty, flat);
			if (!c) continue;
			to[i] = obj_colour(v, c);
			if (!laid) out->obj[i] = (uint8_t)(n + 1);
		}
	}
}

void gba_obj_past(const GbaVideo *v, GbaPast *out) {
	unsigned dispcnt = gba_rd16(v->io, 0);
	bool flat = (dispcnt & 0x40u) != 0;
	memset(out, 0, sizeof *out);
	if ((dispcnt & 0x1007u) != 0x1000u) return;
	for (int n = 0; n < GBA_OBJS; ++n) {
		Obj o;
		if (!obj_entry(v, n, &o)) continue;
		if (o.y0 + o.bh <= 0 && o.y0 + 256 <= UNDER_LAST) o.y0 += 256;
		unsigned p = o.a2 >> 10 & 3u;
		/* (BN6 parks the entries it has no use for at (0, 240), and their tile 0 can hold somebody's pixels) */
		if ((o.a0 == 0xF0u && !o.a1 && o.a2 == 0xC00u) || (o.a0 >> 10 & 3u) || p < 2) continue;
		/* (one whole on the screen has nothing past it) */
		if (o.x0 >= 0 && o.y0 >= 0 && o.y0 + o.bh <= H) continue;
		out->bank[n] = (uint8_t)(o.a2 >> 12);
		int kind = obj_kind(v, &o, n, flat);
		if (kind != BLOB) past_piece(v, &o, n, kind == LAID, flat, out);
	}
}

/* The grid of a pad's pieces: 32 apart across, 16 down, the first and the
 * last of them from its place */
enum { PAD_LEFT = -64, PAD_RIGHT = 32, PAD_TOP = -30, PAD_LOW = 2 };

static bool pad_piece(unsigned a0, unsigned a1, unsigned a2, int x, int y) {
	int dx = (int)(a1 & 511u) - x, dy = (int)(a0 & 255u) - y;
	if ((a1 & 511u) >= 256u) dx -= 512;
	if ((a0 & 255u) > UNDER_LAST) dy -= 256;
	/* (a plain square of 32, at people's priority) */
	return !(a0 & 0xCF00u) && a1 >> 14 == 2 && (a2 >> 10 & 3u) == 2
		&& dx >= PAD_LEFT && dx <= PAD_RIGHT && !((dx - PAD_LEFT) & 31) && dy >= PAD_TOP && dy <= PAD_LOW && !((dy - PAD_TOP) & 15);
}

void gba_obj_lay(const uint8_t *oam, int x, int y, uint8_t laid[GBA_OBJS]) {
	int bank = -1;
	for (unsigned n = GBA_OBJS; n-- > 0;) {
		unsigned a2 = gba_rd16(oam, n * 8u + 4u);
		bool its = pad_piece(gba_rd16(oam, n * 8u), gba_rd16(oam, n * 8u + 2u), a2, x, y) && (bank < 0 || (int)(a2 >> 12) == bank);
		if (its) { laid[n] = 1; bank = (int)(a2 >> 12); }
		else if (bank >= 0) return;
	}
}

void gba_obj_boxes(const GbaVideo *v, GbaBox box[GBA_OBJS]) {
	for (int n = 0; n < GBA_OBJS; ++n) {
		Obj o;
		box[n] = obj_read(v, n, &o)
			? (GbaBox){ (int16_t)o.x0, (int16_t)o.y0, (uint8_t)o.bw, (uint8_t)o.bh, (uint8_t)(o.a2 >> 10 & 3u) }
			: (GbaBox){ 0, 0, 0, 0, 0 };
	}
}

/* Bounds of opaque pixels. When recovering a hidden layer, visit
 * only the selected pixels and keep the first colour drawn there. */
static GbaBox obj_bounds(const GbaVideo *v, int n, const uint8_t *mask, const bool *covered, uint8_t *indices) {
	Obj o;
	if (!obj_read(v, n, &o)) return (GbaBox){ 0 };
	bool flat = (gba_rd16(v->io, 0) & 0x40u) != 0;
	int x0 = W, y0 = H, x1 = 0, y1 = 0;
	for (int iy = 0; iy < o.bh; ++iy) {
		int y = o.y0 + iy;
		if (y < 0 || y >= H) continue;
		for (int ix = 0; ix < o.bw; ++ix) {
			int x = o.x0 + ix, tx, ty, at = y * W + x;
			if (x < 0 || x >= W) continue;
			if (indices && (!covered[mask[at]] || indices[at])) continue;
			if (!obj_texel(&o, ix, iy, &tx, &ty)) continue;
			unsigned c = obj_pixel(v, o.a0, o.a2, o.w, tx, ty, flat);
			if (!c) continue;
			if (indices) indices[at] = (uint8_t)c;
			if (x < x0) x0 = x;
			if (y < y0) y0 = y;
			if (x >= x1) x1 = x + 1;
			if (y >= y1) y1 = y + 1;
		}
	}
	if (x0 >= x1) return (GbaBox){ 0 };
	return (GbaBox){ (int16_t)x0, (int16_t)y0, (uint8_t)(x1 - x0), (uint8_t)(y1 - y0), (uint8_t)(o.a2 >> 10 & 3u) };
}

bool gba_obj_tight(const GbaVideo *v, int n, GbaBox *out) {
	GbaBox b = obj_bounds(v, n, NULL, NULL, NULL);
	if (!b.w) return false;
	*out = b;
	return true;
}

GbaBox gba_obj_covered(const GbaVideo *v, int n, const uint8_t *mask, const bool covered[256], uint8_t *indices) {
	return obj_bounds(v, n, mask, covered, indices);
}

/* A plain (not turned) sprite's pixels marked a tile row at a time: true
 * where it has one on the screen */
static bool plain_mark(const GbaVideo *v, const Obj *o, bool flat, uint8_t val, uint8_t *mask) {
	bool any = false, wide = (o->a0 & 0x2000u) != 0, mirrored = (o->a1 & 0x1000u) != 0;
	unsigned first = o->a2 & 0x3FFu, cols = (unsigned)o->w >> 3;
	for (int iy = 0; iy < o->h; ++iy) {
		int sy = o->y0 + iy;
		if (sy < 0 || sy >= H) continue;
		unsigned ty = (unsigned)((o->a1 & 0x2000u) ? o->h - 1 - iy : iy);
		for (unsigned cx = 0; cx < cols; ++cx) {
			const uint8_t *row = obj_row(v, first, cols, cx, ty, wide, flat);
			for (unsigned k = 0; k < 8; ++k) {
				unsigned c = wide ? row[k] : (k & 1u) ? row[k >> 1] >> 4 : row[k >> 1] & 15u;
				int tx = (int)(cx * 8u + k), sx = o->x0 + (mirrored ? o->w - 1 - tx : tx);
				if (!c || sx < 0 || sx >= W) continue;
				mask[sy * W + sx] = val;
				any = true;
			}
		}
	}
	return any;
}

static bool turned_mark(const GbaVideo *v, const Obj *o, bool flat, uint8_t val, uint8_t *mask) {
	bool any = false;
	for (int iy = 0; iy < o->bh; ++iy) {
		int sy = o->y0 + iy;
		if (sy < 0 || sy >= H) continue;
		for (int ix = 0; ix < o->bw; ++ix) {
			int sx = o->x0 + ix, tx, ty;
			if (sx < 0 || sx >= W || !obj_texel(o, ix, iy, &tx, &ty) || !obj_pixel(v, o->a0, o->a2, o->w, tx, ty, flat)) continue;
			mask[sy * W + sx] = val;
			any = true;
		}
	}
	return any;
}

/* With no selection, protect every sprite in one pass. Otherwise draw
 * back to front, the first OAM entry of the foremost priority last.
 * A mark identifies a body, independent of which one won a crossing. */
static void mark_objects(const GbaVideo *v, const uint8_t *want, uint8_t *mask, uint8_t *drew) {
	bool flat = (gba_rd16(v->io, 0) & 0x40u) != 0;
	for (int prio = want ? 2 : 0; prio >= 0; --prio)
		for (int n = GBA_OBJS - 1; n >= 0; --n) {
			if (want && (!want[n] || ((v->oam[n * 8 + 5] >> 2) & 3) != prio)) continue;
			Obj o;
			if (!obj_read(v, n, &o)) continue;
			if (want && ((o.a0 >> 10 & 3u) != 0 || (v->laid && v->laid[n]))) continue;
			if (want && obj_blob(v, &o, flat)) {
				drew[n] = GBA_OBJ_BLOB;
				continue;
			}
			uint8_t value = want ? want[n] : GBA_LAYER_OBJ;
			bool any = o.turned ? turned_mark(v, &o, flat, value, mask) : plain_mark(v, &o, flat, value, mask);
			if (any && drew) drew[n] = GBA_OBJ_DRAWN;
		}
}

void gba_obj_pixels(const GbaVideo *v, const uint8_t want[GBA_OBJS], uint8_t *mask, uint8_t drew[GBA_OBJS]) {
	memset(mask, 0, W * H);
	memset(drew, 0, GBA_OBJS);
	mark_objects(v, want, mask, drew);
}

/* A mask needs only opacity. Visit each screen entry once and mark a row
 * of its tile four pixels at a time. Expanding three screens of palette
 * indices every frame cost over 10 ms in PPSSPP, a pixel at a time 1.6. */
typedef struct { uint32_t of; } __attribute__((packed, may_alias)) Four;   /* four bytes, wherever they lie */

/* Four pixels' bytes from a bit each, and from the bits of a tile turned round */
#define BYTES(n)  (((n) & 1 ? 0xFFu : 0) | ((n) & 2 ? 0xFF00u : 0) | ((n) & 4 ? 0xFF0000u : 0) | ((n) & 8 ? 0xFF000000u : 0))
#define TURNED(n) (((n) & 8 ? 0xFFu : 0) | ((n) & 4 ? 0xFF00u : 0) | ((n) & 2 ? 0xFF0000u : 0) | ((n) & 1 ? 0xFF000000u : 0))
#define SIXTEEN(of) { of(0), of(1), of(2), of(3), of(4), of(5), of(6), of(7), of(8), of(9), of(10), of(11), of(12), of(13), of(14), of(15) }
static const uint32_t opaque_bytes[2][16] = { SIXTEEN(BYTES), SIXTEEN(TURNED) };

static void mark_four(Four *to, uint32_t opaque, uint32_t four) { to->of = (to->of & ~opaque) | (four & opaque); }

/* A tile's row of eight pixels, four bits each (`bits`, not 0), its opaque ones marked */
static void mark_row(uint8_t *dst, uint32_t bits, bool turned, uint32_t four) {
	Four *to = (Four *)dst;
	bits |= bits >> 2;
	bits |= bits >> 1;
	bits &= 0x11111111u;
	if (bits == 0x11111111u) {
		to[0].of = to[1].of = four;
		return;
	}
	/* (0x1248: bits 0, 4, 8 and 12 brought together at 12 to 15) */
	mark_four(&to[turned], opaque_bytes[turned][(bits & 0x1111u) * 0x1248u >> 12 & 15u], four);
	mark_four(&to[!turned], opaque_bytes[turned][(bits >> 16) * 0x1248u >> 12 & 15u], four);
}

static void mask_tile(const uint8_t *tile, unsigned e, bool wide, int x, int y, uint8_t *mask, uint8_t value) {
	int start = x < 0 ? -x : 0, end = x + 8 > W ? W - x : 8;
	bool turned = (e & 0x400u) != 0, whole = !wide && start == 0 && end == 8;
	for (int j = y < 0 ? -y : 0; j < 8 && y + j < H; ++j) {
		const uint8_t *row = tile + ((e & 0x800u) ? 7 - j : j) * (wide ? 8 : 4);
		uint8_t *dst = mask + ((y + j) * W + x + start);
		if (!wide) {
			uint32_t bits = ((const Four *)row)->of;
			if (whole && bits) mark_row(dst, bits, turned, value * 0x01010101u);
			if (whole || !bits) continue;
		}
		for (int i = start; i < end; ++i) {
			int k = turned ? 7 - i : i;
			unsigned c = wide ? row[k] : row[k >> 1] >> (4 * (k & 1)) & 15u;
			if (c) dst[i - start] = value;
		}
	}
}

static void mask_bg(const GbaVideo *v, uint8_t *mask, unsigned n, uint8_t value) {
	GbaBg b = gba_bg(v->io, n);
	if (!b.on) return;
	unsigned bytes = b.wide ? 64 : 32;
	static const uint8_t blank[64];
	bool empty = !memcmp(v->vram + b.chars, blank, bytes);
	for (int y = -(int)(b.vofs & 7u); y < H; y += 8) {
		unsigned py = ((unsigned)y + b.vofs) & ((b.size & 2u) ? 511u : 255u);
		unsigned row = b.screen + (py >> 8) * ((b.size & 1u) ? 2u : 1u) * 0x800u + (py >> 3 & 31u) * 64u;
		for (int x = -(int)(b.hofs & 7u); x < W; x += 8) {
			unsigned px = ((unsigned)x + b.hofs) & ((b.size & 1u) ? 511u : 255u);
			unsigned e = gba_rd16(v->vram, (row + (px >> 8) * 0x800u + (px >> 3 & 31u) * 2u) & 0xFFFEu);
			unsigned index = e & 0x3FFu;
			if (!index && empty) continue;
			mask_tile(v->vram + ((b.chars + bytes * index) & 0xFFFFu), e, b.wide, x, y, mask, value);
		}
	}
}

void gba_field_mask(const GbaVideo *v, uint8_t *mask) {
	memset(mask, 3, W * H);
	mask_bg(v, mask, 1, 1);
	mask_bg(v, mask, 2, 1);
	if (gba_rd16(v->io, 0) & 0x1000u) mark_objects(v, NULL, mask, NULL);
	mask_bg(v, mask, 0, 0);
}

bool gba_bg3_front(const uint8_t *io) {
	unsigned on = gba_rd16(io, 0) >> 8, p3 = gba_rd16(io, 0x0E) & 3u;
	if (!(on & 8u)) return false;
	for (unsigned b = 1; b <= 2; ++b)
		if ((on >> b & 1u) && (gba_rd16(io, 0x08u + 2u * b) & 3u) <= p3) return false;
	return true;
}

bool gba_layers_sprites(const GbaVideo *v, GbaLayers *out) {
	unsigned dispcnt = gba_rd16(v->io, 0);
	memset(out->obj, 0, sizeof out->obj);
	memset(out->behind, 0, sizeof out->behind);
	memset(out->sheer, 0, sizeof out->sheer);
	memset(out->pad, 0, sizeof out->pad);
	memset(out->blob, 0, sizeof out->blob);
	memset(out->shadow, 0, sizeof out->shadow);
	if (dispcnt & 7u) return false;
	for (unsigned b = 0; b < 4; ++b) out->bg_prio[b] = (uint8_t)gba_bg(v->io, b).prio;
	if (dispcnt & 0x1000u) objs(v, out);
	else memset(out->w, 0, sizeof out->w);
	return true;
}

void gba_layers_rows(const GbaVideo *v, GbaLayers *out, int from, int to) {
	GbaBg bg[4];
	for (unsigned b = 0; b < 4; ++b) bg[b] = gba_bg(v->io, b);
	bool front3 = gba_bg3_front(v->io);
	uint8_t row[4][W];
	for (int y = from; y < to; ++y) {
		for (int b = 0; b < 4; ++b) gba_screen_row(v->vram, &bg[b], 0, y, W, row[b]);
		for (int x = 0; x < W; ++x) {
			int i = y * W + x, best = GBA_LAYER_NONE;
			unsigned best_p = 4;
			for (int b = 0; b < 4; ++b)
				if (row[b][x] && bg[b].prio < best_p) { best = b; best_p = bg[b].prio; }
			out->under[i] = (uint8_t)best;
			out->hud[i] = best == 0 || (best == 3 && front3);
			/* (a sprite over a background of its priority) */
			out->top[i] = out->obj[i] && out->prio[i] <= best_p ? GBA_LAYER_OBJ : (uint8_t)best;
		}
	}
}

bool gba_layers(const GbaVideo *v, GbaLayers *out) {
	if (!gba_layers_sprites(v, out)) return false;
	gba_layers_rows(v, out, 0, H);
	return true;
}
