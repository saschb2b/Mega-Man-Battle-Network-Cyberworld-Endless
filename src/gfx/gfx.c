#include "gfx.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn6_chips.h"
#include "bn6_expression.h"
#include "chips.h"
#include "gfx_raw.h"
#include "lean.h"
#include "platform.h"
#include "rom.h"
#include "sprite_frame.h"

/* ------------------------------------------------------------------ */
/* Sprites
 *
 * Layout (after a 4-byte header): u32 offsets to animations. An animation
 * is a run of 20-byte frames: tileset, palette, sub-animation and object
 * list offsets, then delay and flags (0x80 last frame, 0x40 loop). Each
 * object is 5 bytes: tile, x, y, size|hflip<<6|vflip<<7, shape|bank<<4.
 * Compressed sprites (pointer bit 31) are LZ77 with a 4-byte prefix. */

struct Sprite {
	const uint8_t *base; /* points at the animation table */
	size_t size;
	uint8_t *owned;
	int anims;
	uint8_t hides;       /* the pieces of its frames left out, bit 7 the first: other people's heads */
	CachedFrame *cache;
};

static Sprite *sprite_table[10][256];
/* (other games' sprites, kept once read: a liberation's board's pieces and its
 * team's faces, the guest guardians' bodies, the MegaMan who falls into the
 * net; past this many none is read, and what asks for one shows nothing) */
#define KEPT 96
static struct { const uint8_t *rom; int cat, idx; Sprite *s; } kept[KEPT];

static inline uint32_t le32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }

/* Sprite `idx` of list `cat` in ROM `rom`, whose list table is at `lists` */
static Sprite *sprite_load(const uint8_t *rom, uint32_t lists, int cat, int idx) {
	uint32_t at = lists + (uint32_t)cat * 4;
	if (!rom || at + 4 > ROM_SIZE || !rom_is_ptr(le32(rom + at))) return NULL;
	uint32_t list = rom_off(le32(rom + at)) + (uint32_t)idx * 4;
	if (list + 4 > ROM_SIZE) return NULL;
	uint32_t ptr = le32(rom + list);
	Sprite *s = calloc(1, sizeof *s);
	if (!s) return NULL;
	if (ptr & 0x80000000u && rom_is_ptr(ptr & 0x7FFFFFFFu)) {
		uint32_t off = rom_off(ptr & 0x7FFFFFFFu);
		size_t n;
		uint8_t *d = lz77_decompress(rom + off, ROM_SIZE - off, &n);
		if (!d || n < 12) { free(d); free(s); return NULL; }
		s->owned = d;
		s->base = d + 8; /* 4-byte size prefix + 4-byte header */
		s->size = n - 8;
	} else if (rom_is_ptr(ptr)) {
		s->base = rom + rom_off(ptr) + 4;
		s->size = ROM_SIZE - rom_off(ptr) - 4;
	} else {
		free(s);
		return NULL;
	}
	s->anims = (int)(le32(s->base) / 4);
	if (s->anims <= 0 || s->anims > 256) s->anims = 0;
	return s;
}

/* One of BN6's sprites can be several people, a head a piece of it. What it
 * leaves out of person `idx`'s as its NPCs are dressed (npc_sprite_bytes) */
static uint8_t other_heads(int idx) {
	const uint8_t *d = R.data + rom_off(BN6_NPC_DRESS);
	for (int i = 0; i < BN6_NPC_DRESS_MOST && d[0] != 0xFF; ++i, d += BN6_NPC_DRESS_SIZE)
		if (d[0] == idx) return d[1];
	return 0;
}

Sprite *sprite_get(int cat, int idx) {
	if (cat < 0 || cat >= 10 || idx < 0 || idx >= 256 || !R.layout) return NULL;
	Sprite **s = &sprite_table[cat][idx];
	if (!*s) {
		*s = sprite_load(R.data, R.layout->sprite_lists, cat, idx);
		if (*s && cat == SPR_NPC) (*s)->hides = other_heads(idx);
	}
	return *s;
}

Sprite *sprite_get_rom(const uint8_t *rom, uint32_t lists, int cat, int idx) {
	if (!rom || cat < 0 || cat >= 10 || idx < 0 || idx >= 256) return NULL;
	if (rom == R.data) return sprite_get(cat, idx);
	for (int i = 0; i < KEPT; ++i)
		if (kept[i].s && kept[i].rom == rom && kept[i].cat == cat && kept[i].idx == idx) return kept[i].s;
	for (int i = 0; i < KEPT; ++i)
		if (!kept[i].s) {
			kept[i].s = sprite_load(rom, lists, cat, idx);
			kept[i].rom = rom;
			kept[i].cat = cat;
			kept[i].idx = idx;
			return kept[i].s;
		}
	return NULL;
}

int sprite_anim_count(const Sprite *s) { return s ? s->anims : 0; }

static const uint8_t *frame_ptr(const Sprite *s, int anim, int frame) {
	if (!s || anim < 0 || anim >= s->anims) return NULL;
	const uint8_t *f = s->base + le32(s->base + anim * 4);
	for (int i = 0; i < frame; ++i) {
		if (f[18] & 0x80) return NULL;
		f += 20;
	}
	return f;
}

int sprite_frame_count(const Sprite *s, int anim) {
	const uint8_t *f = frame_ptr(s, anim, 0);
	if (!f) return 0;
	int n = 1;
	while (!(f[18] & 0x80) && n < 256) { f += 20; ++n; }
	return n;
}

static const uint8_t obj_dims[3][4][2] = {
	{ { 8, 8 }, { 16, 16 }, { 32, 32 }, { 64, 64 } },
	{ { 16, 8 }, { 32, 8 }, { 32, 16 }, { 64, 32 } },
	{ { 8, 16 }, { 8, 32 }, { 16, 32 }, { 32, 64 } },
};

/* One OBJ's tiles into a frame's pixels (W wide) at (x, y), turned as it
 * says, in palette pl (NULL: white). */
static void blit_obj(uint32_t *px, int W, const uint8_t *o, int x, int y, const uint8_t *tiles, uint32_t tiles_len, const uint8_t *pl) {
	int shape = o[4] & 3, size = o[3] & 3;
	int w = obj_dims[shape][size][0], h = obj_dims[shape][size][1];
	bool hf = o[3] & 0x40, vf = o[3] & 0x80;
	int tw = w / 8;
	for (int ty = 0; ty < h / 8; ++ty) {
		for (int tx = 0; tx < tw; ++tx) {
			uint32_t t = o[0] + ty * tw + tx;
			if ((t + 1) * 32 > tiles_len) continue;
			const uint8_t *td = tiles + t * 32;
			for (int py = 0; py < 8; ++py) {
				for (int pxl = 0; pxl < 8; ++pxl) {
					uint8_t v = td[py * 4 + pxl / 2];
					int ci = (pxl & 1) ? v >> 4 : v & 15;
					if (!ci) continue;
					int X = tx * 8 + pxl, Y = ty * 8 + py;
					if (hf) X = w - 1 - X;
					if (vf) Y = h - 1 - Y;
					px[(y + Y) * W + x + X] = !pl ? 0xFFFFFFFFu : bgr555((uint16_t)(pl[ci * 2] | pl[ci * 2 + 1] << 8));
				}
			}
		}
	}
}

/* Whether a frame's object `k` is drawn: object part - 1 alone where
 * part > 0, else all but those of `hides` */
static bool obj_drawn(const uint8_t *o, int k, int part, uint8_t hides) {
	if ((o[4] & 3) > 2) return false;
	return part > 0 ? k == part - 1 : !(k < 8 && hides & 0x80 >> k);
}

/* The bounds of a frame's drawn objects: how many it has */
static int frame_bounds(const uint8_t *obj, int part, uint8_t hides, int *minx, int *miny, int *maxx, int *maxy) {
	int count = 0, seen = 0;
	*minx = *miny = 1 << 20;
	*maxx = *maxy = -(1 << 20);
	for (const uint8_t *o = obj; !(o[0] == 0xFF && o[1] == 0xFF) && seen < 128; o += 5, ++seen) {
		if (!obj_drawn(o, seen, part, hides)) continue;
		int shape = o[4] & 3, size = o[3] & 3;
		++count;
		int x = (int8_t)o[1], y = (int8_t)o[2];
		int w = obj_dims[shape][size][0], h = obj_dims[shape][size][1];
		if (x < *minx) *minx = x;
		if (y < *miny) *miny = y;
		if (x + w > *maxx) *maxx = x + w;
		if (y + h > *maxy) *maxy = y + h;
	}
	return count;
}

/* (sprite_draw_palette's: the palette a frame is built in, its key) */
#define OWN_PAL 0x4000000
static const uint8_t *own_pal;

static const uint8_t *frame_palette(const Sprite *s, const uint8_t *pals, int banks, int index, int pal) {
	if (pal == OWN_PAL) return own_pal;
	if (pal == SPRITE_WHITE) return NULL;
	if (pal >= SPRITE_PAL_GROUP) {
		size_t off = 32u * (unsigned)(index + pal - SPRITE_PAL_GROUP);
		return (size_t)(pals - s->base) + off + 32 <= s->size ? pals + off : pals;
	}
	if (pal >= SPRITE_PAL_PAST) return pals + (pal - SPRITE_PAL_PAST) * 32;
	if (pal >= SPRITE_ROM_PAL) return R.data + (pal - SPRITE_ROM_PAL);
	return pals + (index + pal) % banks * 32;
}

static CachedFrame *build_frame(Sprite *s, const uint8_t *f, int pal, int part) {
	const uint8_t *b = s->base;
	const uint8_t *tiles = b + le32(f);
	uint32_t tiles_len = le32(tiles);
	tiles += 4;
	const uint8_t *pals = b + le32(f + 4);
	uint32_t pal_len = le32(pals);
	pals += 4;
	const uint8_t *mini = b + le32(f + 8);
	int list = (mini + le32(mini))[0]; /* object list of the first sub-animation entry */
	const uint8_t *objtab = b + le32(f + 12);
	const uint8_t *obj = objtab + le32(objtab + list * 4);

	int minx, miny, maxx, maxy, count = frame_bounds(obj, part, s->hides, &minx, &miny, &maxx, &maxy);
	CachedFrame *cf = calloc(1, sizeof *cf);
	if (!cf) return NULL;
	cf->frame_off = (uint32_t)(f - b);
	cf->pal = pal;
	cf->part = part;
	if (!count || maxx <= minx) { cf->w = cf->h = 0; return cf; }
	int W = maxx - minx, H = maxy - miny;
	uint32_t *px = calloc((size_t)W * H, 4);
	if (!px) { cf->w = cf->h = 0; return cf; }   /* (drawn as nothing, as an empty frame) */
	int banks = (int)(pal_len / 32);
	if (banks < 1) banks = 1;
	int k = 0;
	bool no_shadow = part == SHADOWLESS_PART || part == SHAPE_PART || (part <= VARIANT_BASE && VARIANT_NO_SHADOW(part));
	for (const uint8_t *o = obj; !(o[0] == 0xFF && o[1] == 0xFF); o += 5, ++k) {
		if (!obj_drawn(o, k, part, s->hides)) continue;
		const uint8_t *dim = obj_dims[o[4] & 3][o[3] & 3];
		if (no_shadow && k < 2 && virus_shadow(o, tiles, tiles_len, dim[0], dim[1])) continue;
		const uint8_t *pl = frame_palette(s, pals, banks, o[4] >> 4, pal);
		blit_obj(px, W, o, (int8_t)o[1] - minx, (int8_t)o[2] - miny, tiles, tiles_len, pl);
	}
	cf->ox = minx; cf->oy = miny; cf->w = W; cf->h = H;
	/* (kept as pixels for memory: ARGB to RGBA, colour 0 left 0) */
	if (PART_IS_RAW(part)) {
		for (int i = 0; i < W * H; ++i)
			if (px[i]) px[i] = px[i] << 8 | 0xFF;
		cf->raw = px;
		return cf;
	}
	lcd_canvas_pixels(px, W * H);
	if (part <= VARIANT_BASE) cf->tex = sprite_variant_texture(px, W, H, VARIANT_HALF(part), VARIANT_FLIP(part));
	else {
		SDL_Surface *surf = SDL_CreateRGBSurfaceWithFormatFrom(px, W, H, 32, W * 4, SDL_PIXELFORMAT_ARGB8888);
		cf->tex = SDL_CreateTextureFromSurface(P.renderer, surf);
		SDL_SetTextureBlendMode(cf->tex, SDL_BLENDMODE_BLEND);
		SDL_FreeSurface(surf);
	}
	free(px);
	return cf;
}

CachedFrame *gfx_frame_part(Sprite *s, int anim, int frame, int pal, int part) {
	if (!PART_IS_RAW(part)) gfx_colours_follow();
	const uint8_t *f = frame_ptr(s, anim, frame);
	if (!f) return NULL;
	uint32_t off = (uint32_t)(f - s->base);
	for (CachedFrame *c = s->cache; c; c = c->next)
		if (c->frame_off == off && c->pal == pal && c->part == part) return c;
	CachedFrame *c = build_frame(s, f, pal, part);
	if (!c) return NULL;
	c->next = s->cache;
	s->cache = c;
	return c;
}

void anim_play(Anim *a, Sprite *s, int anim) {
	a->spr = s;
	a->anim = anim;
	a->frame = 0;
	a->done = false;
	a->fresh = false;
	const uint8_t *f = frame_ptr(s, anim, 0);
	a->timer = f ? f[16] : 1;
}

void anim_update(Anim *a) {
	if (a->fresh) { a->fresh = false; return; }
	const uint8_t *f = frame_ptr(a->spr, a->anim, a->frame);
	if (!f) return;
	if (--a->timer > 0) return;
	if (f[18] & 0x80) {
		if (f[18] & 0x40) { anim_play(a, a->spr, a->anim); return; }
		a->done = true;
		a->timer = 1;
		return;
	}
	a->frame++;
	a->timer = f[20 + 16];
	if (a->timer <= 0) a->timer = 1;
}

int gfx_obj_mosaic;
int gfx_obj_alpha = 255;

static void draw_cached(CachedFrame *c, int x, int y, bool flip, int fx) {
	if (!c || !c->tex) return;
	SDL_Rect dst = { flip ? x - c->ox - c->w : x + c->ox, y + c->oy, c->w, c->h };
	if (fx & FX_HALF) {
		dst.x = x + (dst.x - x) / 2;
		dst.y = y + (dst.y - y) / 2;
		dst.w /= 2;
		dst.h /= 2;
	}
	Uint8 alpha = (Uint8)((fx & FX_GHOST) ? gfx_obj_alpha / 2 : gfx_obj_alpha);
	SDL_SetTextureAlphaMod(c->tex, alpha);
	if (fx & FX_DARK) SDL_SetTextureColorMod(c->tex, 90, 90, 120);
	else SDL_SetTextureColorMod(c->tex, 255, 255, 255);
	SDL_SetTextureBlendMode(c->tex, SDL_BLENDMODE_BLEND);
	if (gfx_obj_mosaic > 1) { sprite_draw_mosaic(c->tex, c->w, dst, flip, gfx_obj_mosaic); return; }
	bool baked = c->part <= VARIANT_BASE;
	if (!flip || baked) SDL_RenderCopy(P.renderer, c->tex, NULL, &dst);
	else SDL_RenderCopyEx(P.renderer, c->tex, NULL, &dst, 0, NULL, SDL_FLIP_HORIZONTAL);
	if (fx & FX_FLASH) {
		SDL_SetTextureBlendMode(c->tex, SDL_BLENDMODE_ADD);
		for (int i = 0; i < 2; ++i)
			if (!flip || baked) SDL_RenderCopy(P.renderer, c->tex, NULL, &dst);
			else SDL_RenderCopyEx(P.renderer, c->tex, NULL, &dst, 0, NULL, SDL_FLIP_HORIZONTAL);
		SDL_SetTextureBlendMode(c->tex, SDL_BLENDMODE_BLEND);
	}
}

void sprite_draw_frame(Sprite *s, int anim, int frame, int x, int y, bool flip, int pal, int fx) {
	int part = fx & FX_NO_SHADOW ? SHADOWLESS_PART : 0;
#ifdef __3DS__
	if (gfx_obj_mosaic <= 1 && (flip || (fx & FX_HALF))) part = VARIANT_PART(fx & FX_NO_SHADOW, fx & FX_HALF, flip);
#endif
	draw_cached(gfx_frame_part(s, anim, frame, pal, part), x, y, flip, fx);
}

void sprite_draw_palette(Sprite *s, int anim, int frame, int x, int y, bool flip, const uint8_t pal[32]) {
	/* (a few frames kept, the oldest built again where the frame, the
	 * palette or the canvas's colours changed: two sprites drawn a frame
	 * each keep theirs) */
	enum { OWN_KEPT = 4 };
	static struct { CachedFrame *f; const Sprite *of; uint8_t pal[32]; unsigned gen; } kept_own[OWN_KEPT];
	static int next;
	const uint8_t *f = s ? frame_ptr(s, anim, frame) : NULL;
	if (!f) return;
	uint32_t off = (uint32_t)(f - s->base);
	unsigned gen = lcd_canvas_gen();
	for (int i = 0; i < OWN_KEPT; ++i)
		if (kept_own[i].f && kept_own[i].of == s && kept_own[i].f->frame_off == off && kept_own[i].gen == gen && !memcmp(kept_own[i].pal, pal, 32)) {
			draw_cached(kept_own[i].f, x, y, flip, 0);
			return;
		}
	int k = next;
	next = (next + 1) % OWN_KEPT;
	if (kept_own[k].f) {
		if (kept_own[k].f->tex) SDL_DestroyTexture(kept_own[k].f->tex);
		free(kept_own[k].f);
	}
	memcpy(kept_own[k].pal, pal, 32);
	own_pal = kept_own[k].pal;
	kept_own[k].f = build_frame(s, f, OWN_PAL, 0);
	kept_own[k].of = s;
	kept_own[k].gen = gen;
	draw_cached(kept_own[k].f, x, y, flip, 0);
}

void anim_draw(const Anim *a, int x, int y, bool flip, int pal, int fx) {
	if (!a->spr) return;
	sprite_draw_frame(a->spr, a->anim, a->frame, x, y, flip, pal, fx);
}

/* ------------------------------------------------------------------ */
/* Tiles to textures */

static void blit_tile(uint32_t *dst, int stride, int dx, int dy, const uint8_t *tile, const uint8_t *pal, bool hf, bool vf) {
	for (int py = 0; py < 8; ++py) {
		for (int px = 0; px < 8; ++px) {
			uint8_t v = tile[py * 4 + px / 2];
			int ci = (px & 1) ? v >> 4 : v & 15;
			if (!ci) continue;
			int X = hf ? 7 - px : px, Y = vf ? 7 - py : py;
			dst[(dy + Y) * stride + dx + X] = bgr555((uint16_t)(pal[ci * 2] | pal[ci * 2 + 1] << 8));
		}
	}
}

static SDL_Texture *texture_from_pixels(uint32_t *px, int w, int h) {
	SDL_Surface *s = SDL_CreateRGBSurfaceWithFormatFrom(px, w, h, 32, w * 4, SDL_PIXELFORMAT_ARGB8888);
	SDL_Texture *t = SDL_CreateTextureFromSurface(P.renderer, s);
	SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND);
	SDL_FreeSurface(s);
	return t;
}

/* ------------------------------------------------------------------ */
/* Single ROM tiles, cached by (tile, palette, flip) */

/* A tile is a ROM offset, or 0x80000000 | block << 24 | offset into one of
 * the LZ77 blocks registered with gfx_lz_ref. */
static uint32_t extra_lz[8]; /* blocks registered with gfx_lz_ref */
static int extra_n;

uint32_t gfx_lz_ref(uint32_t lz) {
	int i = 0;
	while (i < extra_n && extra_lz[i] != lz) ++i;
	if (i == extra_n) {
		if (extra_n >= 8) return 0;
		extra_lz[extra_n++] = lz;
	}
	return 0x80000000u | (uint32_t)i << 24;
}

static const uint8_t *tile_data(uint32_t tile) {
	static uint8_t *blocks[8];
	static size_t block_len[8];
	/* (a ROM offset: the player's ROM, or past it the chips' place in the
	 * core's copy, a chip of BN5's icon and picture: src/core/chips.h) */
	if (!(tile & 0x80000000u)) return chips_offset_bytes(tile, 32);
	int b = (int)((tile >> 24) & 0x7F);
	uint32_t off = tile & 0xFFFFFF;
	if (b >= extra_n) return NULL;
	uint32_t src = extra_lz[b];
	if (!blocks[b]) blocks[b] = lz77_decompress(R.data + src, ROM_SIZE - src, &block_len[b]);
	return blocks[b] && off + 32 <= block_len[b] ? blocks[b] + off : NULL;
}

const uint8_t *gfx_tile_bytes(uint32_t tile) { return tile_data(tile); }

typedef struct { uint32_t key_tile, key_pal; uint8_t flip, used; SDL_Texture *tex; } TileEntry;

#define TILE_CACHE 4096
static const uint8_t *pal_bytes(uint32_t pal) { return chips_offset_bytes(pal, 32); }
static TileEntry tile_cache[TILE_CACHE];
static int tile_cache_used, tile_cache_drops;

int gfx_tile_drops(void) { return tile_cache_drops; }

static void tile_cache_clear(void) {
	for (int i = 0; i < TILE_CACHE; ++i)
		if (tile_cache[i].used && tile_cache[i].tex) SDL_DestroyTexture(tile_cache[i].tex);
	memset(tile_cache, 0, sizeof tile_cache);
	tile_cache_used = 0;
}

static SDL_Texture *tile_texture(uint32_t tile, uint32_t pal, int flip) {
	gfx_colours_follow();
	uint32_t h = (tile * 2654435761u ^ pal * 40503u ^ (uint32_t)flip) & (TILE_CACHE - 1);
	for (int probe = 0; probe < TILE_CACHE; ++probe, h = (h + 1) & (TILE_CACHE - 1)) {
		TileEntry *e = &tile_cache[h];
		if (e->used && e->key_tile == tile && e->key_pal == pal && e->flip == flip) return e->tex;
		if (!e->used) break;
	}
	/* (full past three quarters: begun again, as raw_tiles does — scrolling
	 * the Library's 46 tiles a chip filled all 4096 slots and left every
	 * further icon and card blank, issue #1098) */
	if (tile_cache_used >= TILE_CACHE * 3 / 4) {
		tile_cache_clear();
		h = (tile * 2654435761u ^ pal * 40503u ^ (uint32_t)flip) & (TILE_CACHE - 1);
	}
	TileEntry *e = &tile_cache[h];
	if (e->used) { ++tile_cache_drops; return NULL; }
	uint32_t px[64] = { 0 };
	const uint8_t *pb = pal_bytes(pal), *td = tile_data(tile);
	if (td && pb) blit_tile(px, 8, 0, 0, td, pb, flip & 1, flip & 2);
	lcd_canvas_pixels(px, 64);
	e->used = 1;
	e->key_tile = tile;
	e->key_pal = pal;
	e->flip = (uint8_t)flip;
	e->tex = texture_from_pixels(px, 8, 8);
	++tile_cache_used;
	return e->tex;
}

static void raw_tile(uint32_t tile, uint32_t pal, int x, int y, int flip);

/* One 8x8 ROM tile with a ROM palette. flip: bit 0 horizontal, bit 1 vertical. */
static void rom_tile(uint32_t tile, uint32_t pal, int x, int y, int flip) {
	if (gfx_in_memory()) {
		raw_tile(tile, pal, x, y, flip);
		return;
	}
	SDL_Texture *t = tile_texture(tile, pal, flip);
	if (!t) return;
	SDL_Rect d = { x, y, 8, 8 };
	SDL_RenderCopy(P.renderer, t, NULL, &d);
}

void rom_tiles(uint32_t first, uint32_t pal, int x, int y, int w, int h, int flip) {
	for (int ty = 0; ty < h; ++ty)
		for (int tx = 0; tx < w; ++tx) {
			int dx = (flip & 1) ? w - 1 - tx : tx, dy = (flip & 2) ? h - 1 - ty : ty;
			rom_tile(first + (uint32_t)(ty * w + tx) * 32, pal, x + dx * 8, y + dy * 8, flip);
		}
}

static void raw_tile_scaled(uint32_t tile, uint32_t pal, int x, int y, int scale);

void rom_tiles_scaled(uint32_t first, uint32_t pal, int x, int y, int w, int h, int scale) {
	for (int ty = 0; ty < h; ++ty)
		for (int tx = 0; tx < w; ++tx) {
			uint32_t tile = first + (uint32_t)(ty * w + tx) * 32;
			int dx = x + tx * 8 * scale, dy = y + ty * 8 * scale;
			if (gfx_in_memory()) {
				raw_tile_scaled(tile, pal, dx, dy, scale);
				continue;
			}
			SDL_Texture *t = tile_texture(tile, pal, 0);
			SDL_Rect d = { dx, dy, 8 * scale, 8 * scale };
			if (t) SDL_RenderCopy(P.renderer, t, NULL, &d);
		}
}

/* ------------------------------------------------------------------ */
/* Drawing into memory (gfx_draw_into): RGBA8888 pixels, blended as SDL's
 * software renderer blends them, so the picture is its own to the pixel. */

GfxRaw gfx_raw;
/* sprites drawn into memory kept to this (gfx_clip), w 0 none */
static SDL_Rect raw_clip;

void gfx_clip(const SDL_Rect *r) {
	raw_clip = r ? *r : (SDL_Rect){ 0, 0, 0, 0 };
	if (!gfx_raw.px) SDL_RenderSetClipRect(P.renderer, r);
}

bool gfx_clip_within(const SDL_Rect *r, SDL_Rect *was) {
	SDL_Rect in = *r;
	*was = raw_clip;
	if (was->w && !SDL_IntersectRect(was, r, &in)) return false;
	gfx_clip(&in);
	return true;
}

/* ROM tiles as drawn into memory, decoded once: RGBA8888, 0 for colour 0
 * (a second screen's thirty chip icons decoded at each draw were 2 ms of a
 * New 3DS's) */
#define RAW_TILES (LEAN_SMALL_TABLES ? 256 : 1024)
static struct { uint32_t tile, pal; int flip; bool used; uint32_t px[64]; } raw_tiles[RAW_TILES];
static int raw_tiles_used;

static const uint32_t *raw_tile_px(uint32_t tile, uint32_t pal, int flip) {
	uint32_t h = (tile * 2654435761u ^ pal * 40503u ^ (uint32_t)flip) & (RAW_TILES - 1);
	for (;; h = (h + 1) & (RAW_TILES - 1)) {
		if (raw_tiles[h].used && raw_tiles[h].tile == tile && raw_tiles[h].pal == pal && raw_tiles[h].flip == flip) return raw_tiles[h].px;
		if (!raw_tiles[h].used) break;
	}
	/* (full past three quarters: begun again) */
	if (raw_tiles_used >= RAW_TILES * 3 / 4) {
		memset(raw_tiles, 0, sizeof raw_tiles);
		raw_tiles_used = 0;
		h = (tile * 2654435761u ^ pal * 40503u ^ (uint32_t)flip) & (RAW_TILES - 1);
	}
	const uint8_t *pb = pal_bytes(pal), *td = tile_data(tile);
	if (!td || !pb) return NULL;
	uint32_t *px = raw_tiles[h].px;
	memset(px, 0, sizeof raw_tiles[h].px);
	blit_tile(px, 8, 0, 0, td, pb, flip & 1, flip & 2);
	for (int i = 0; i < 64; ++i)
		if (px[i]) px[i] = px[i] << 8 | 0xFF;
	raw_tiles[h].tile = tile;
	raw_tiles[h].pal = pal;
	raw_tiles[h].flip = flip;
	raw_tiles[h].used = true;
	++raw_tiles_used;
	return px;
}

/* ... `scale` times as large, a block of pixels each */
static void raw_tile_scaled(uint32_t tile, uint32_t pal, int x, int y, int scale) {
	const uint32_t *px = raw_tile_px(tile, pal, 0);
	if (!px) return;
	for (int j = 0; j < 8 * scale; ++j) {
		int qy = y + j;
		if (qy < 0 || qy >= gfx_raw.h) continue;
		for (int i = 0; i < 8 * scale; ++i) {
			int qx = x + i;
			uint32_t c = px[(j / scale) * 8 + i / scale];
			if (c && qx >= 0 && qx < gfx_raw.w) gfx_raw.px[qy * gfx_raw.stride + qx] = c;
		}
	}
}

/* A ROM tile into memory: its colours in RGBA8888, colour 0 left as it was */
static void raw_tile(uint32_t tile, uint32_t pal, int x, int y, int flip) {
	const uint32_t *px = raw_tile_px(tile, pal, flip);
	if (!px) return;
	for (int j = 0; j < 8; ++j)
		for (int i = 0; i < 8; ++i) {
			int qx = x + i, qy = y + j;
			uint32_t c = px[j * 8 + i];
			if (c && qx >= 0 && qy >= 0 && qx < gfx_raw.w && qy < gfx_raw.h) gfx_raw.px[qy * gfx_raw.stride + qx] = c;
		}
}


/* A frame's kept pixels into memory */
static void raw_frame(const CachedFrame *c, int x, int y, int scale) {
	x += c->ox * scale;
	y += c->oy * scale;
	int x0 = 0, y0 = 0, x1 = gfx_raw.w, y1 = gfx_raw.h;
	if (raw_clip.w) {
		x0 = SDL_max(0, raw_clip.x); y0 = SDL_max(0, raw_clip.y);
		x1 = SDL_min(gfx_raw.w, raw_clip.x + raw_clip.w); y1 = SDL_min(gfx_raw.h, raw_clip.y + raw_clip.h);
	}
	for (int j = 0; j < c->h * scale; ++j) {
		int qy = y + j;
		if (qy < y0 || qy >= y1) continue;
		for (int i = 0; i < c->w * scale; ++i) {
			int qx = x + i;
			uint32_t v = c->raw[(j / scale) * c->w + i / scale];
			if (v && qx >= x0 && qx < x1) gfx_raw.px[qy * gfx_raw.stride + qx] = v;
		}
	}
}

void sprite_draw_into(Sprite *s, int anim, int frame, int x, int y, int pal, int scale) {
	const CachedFrame *c = gfx_raw.px ? gfx_frame_part(s, anim, frame, pal, RAW_PART) : NULL;
	if (c && c->raw) raw_frame(c, x, y, scale);
}

void sprite_draw_into_as(Sprite *s, int anim, int frame, int x, int y, const uint8_t pal[32]) {
	const uint8_t *f = s && gfx_raw.px ? frame_ptr(s, anim, frame) : NULL;
	if (!f) return;
	own_pal = pal;
	CachedFrame *c = build_frame(s, f, OWN_PAL, RAW_PART);
	if (c && c->raw) raw_frame(c, x, y, 1);
	if (c) free(c->raw);
	free(c);
}

bool gfx_in_memory(void) { return gfx_raw.px != NULL; }

void gfx_draw_into(uint32_t *px, int w, int h, int pitch) {
	gfx_raw.px = px;
	gfx_raw.w = w;
	gfx_raw.h = h;
	gfx_raw.stride = pitch / 4;
}

static void raw_fill(int x, int y, int w, int h, SDL_Color c) {
	int x1 = x + w, y1 = y + h;
	if (x < 0) x = 0;
	if (y < 0) y = 0;
	if (x1 > gfx_raw.w) x1 = gfx_raw.w;
	if (y1 > gfx_raw.h) y1 = gfx_raw.h;
	if (x >= x1 || y >= y1) return;
	unsigned a = c.a, r = c.r * a / 255, g = c.g * a / 255, b = c.b * a / 255;
	uint32_t solid = (uint32_t)c.r << 24 | (uint32_t)c.g << 16 | (uint32_t)c.b << 8 | a;
	if (a == 255) {
		for (int j = y; j < y1; ++j)
			for (uint32_t *p = gfx_raw.px + j * gfx_raw.stride + x, *e = p + (x1 - x); p < e; ++p) *p = solid;
		return;
	}
	/* (the last pixel's blend kept: a fill mostly lies on one colour) */
	uint32_t in = gfx_raw.px[y * gfx_raw.stride + x], out = gfx_raw_blend(in, r, g, b, a);
	for (int j = y; j < y1; ++j)
		for (uint32_t *p = gfx_raw.px + j * gfx_raw.stride + x, *e = p + (x1 - x); p < e; ++p) {
			if (*p != in) { in = *p; out = gfx_raw_blend(in, r, g, b, a); }
			*p = out;
		}
}

/* ------------------------------------------------------------------ */

void fill_rect(int x, int y, int w, int h, SDL_Color c) {
	if (gfx_raw.px) { raw_fill(x, y, w, h, c); return; }
	c = lcd_canvas_colour(c);
	SDL_SetRenderDrawBlendMode(P.renderer, c.a < 255 ? SDL_BLENDMODE_BLEND : SDL_BLENDMODE_NONE);
	SDL_SetRenderDrawColor(P.renderer, c.r, c.g, c.b, c.a);
	SDL_Rect r = { x, y, w, h };
	SDL_RenderFillRect(P.renderer, &r);
}

void fill_rects(const SDL_Rect *r, int n, SDL_Color c) {
	if (n <= 0) return;
	if (gfx_raw.px) {
		for (int i = 0; i < n; ++i) raw_fill(r[i].x, r[i].y, r[i].w, r[i].h, c);
		return;
	}
	c = lcd_canvas_colour(c);
	SDL_SetRenderDrawBlendMode(P.renderer, c.a < 255 ? SDL_BLENDMODE_BLEND : SDL_BLENDMODE_NONE);
	SDL_SetRenderDrawColor(P.renderer, c.r, c.g, c.b, c.a);
	SDL_RenderFillRects(P.renderer, r, n);
}

bool gfx_init(void) {
	/* (once: the launcher reads it as BN6 goes in, the game's start again) */
	gfx_text_init();
	return true;
}

/* ------------------------------------------------------------------ */

/* a sprite's frames made as textures let go (those kept as pixels, for
 * memory, stay: lcd_canvas.h leaves them as they are) */
static void frames_forget(Sprite *s) {
	if (!s) return;
	for (CachedFrame **c = &s->cache; *c;) {
		CachedFrame *f = *c;
		if (PART_IS_RAW(f->part)) { c = &f->next; continue; }
		*c = f->next;
		if (f->tex) SDL_DestroyTexture(f->tex);
		free(f);
	}
}

void gfx_colours_follow(void) {
	static unsigned made;
	static int made_lost;
	unsigned now = lcd_canvas_gen();
	if (now == made && P.textures_lost == made_lost) return;
	made = now;
	made_lost = P.textures_lost;
	for (int c = 0; c < 10; ++c)
		for (int i = 0; i < 256; ++i) frames_forget(sprite_table[c][i]);
	for (int i = 0; i < KEPT; ++i) frames_forget(kept[i].s);
	tile_cache_clear();
	gfx_text_forget();
}
