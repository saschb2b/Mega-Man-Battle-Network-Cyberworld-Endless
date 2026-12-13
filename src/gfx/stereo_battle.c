#include "stereo_battle.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "gba_tiles.h"
#include "lcd_frame.h"

/* Max signed BG2VOFS shift accepted for battle perspective (covers battle
 * shakes up to 12 px and the Custom screen's -15 px downward shift) */
#define SHAKE_MOST 20

static int signed_scroll8(unsigned v) {
	int s = (int)(v & 255u);
	return s >= 128 ? s - 256 : s;
}

static int clamp_row(int y) { return y < 0 ? 0 : y > STEREO_H ? STEREO_H : y; }

bool stereo_battle_read(const GbaVideo *v, StereoBattle *out) {
	memset(out, 0, sizeof *out);
	if (gba_rd16(v->io, 0) & 7u) return false;
	GbaBg bg1 = gba_bg(v->io, 1), bg2 = gba_bg(v->io, 2);
	if (!bg1.on || !bg2.on || bg1.wide || bg2.wide || bg1.prio <= bg2.prio || bg1.size != 0) return false;
	int dy = signed_scroll8(bg2.vofs);
	if (abs(dy) > SHAKE_MOST) return false;
	int y_top = clamp_row(STEREO_BATTLE_TOP - dy);
	int y_bot = clamp_row(STEREO_BATTLE_BOT - dy);
	int y_lip = clamp_row(STEREO_BATTLE_LIP - dy);
	if (y_bot - y_top < 24 || y_lip - y_top > STEREO_BATTLE_FLOOR_MAX) return false;
	out->on = true;
	out->y_top = (int16_t)y_top;
	out->y_bot = (int16_t)y_bot;
	out->y_lip = (int16_t)y_lip;
	out->bg_hofs = (uint16_t)(bg1.hofs & 255u);
	out->bg_vofs = (uint16_t)(bg1.vofs & 255u);
	unsigned bld = gba_rd16(v->io, 0x50), evy = gba_rd16(v->io, 0x54) & 31u;
	if ((bld >> 1 & 1u) && (bld >> 6 & 3u) >= 2u) {
		out->bg_fade = (uint8_t)(bld >> 6 & 3u);
		out->bg_evy = (uint8_t)(evy > 16u ? 16u : evy);
	}
	return true;
}

/* Word-wise FNV-1a (4x faster than byte-wise on ARM11) */
static uint32_t fnv32(uint32_t h, const uint8_t *p, size_t bytes) {
	for (size_t i = 0; i + 4 <= bytes; i += 4) {
		uint32_t w;
		memcpy(&w, p + i, 4);
		h = (h ^ w) * 16777619u;
	}
	return h;
}

/* Convert the 256-entry GBA BG palette with optional BLDCNT fade and active
 * LCD colour correction into ABGR8888 (R in the low byte, alpha 0xFF). */
static void bg_palette(const uint8_t *pal, int fade, unsigned evy, uint32_t out[256]) {
	for (unsigned n = 0; n < 256; ++n) {
		unsigned c = gba_rd16(pal, n * 2u);
		unsigned r = c & 31u, g = c >> 5 & 31u, b = c >> 10 & 31u;
		if (fade == 2) {
			r += (31u - r) * evy / 16u;
			g += (31u - g) * evy / 16u;
			b += (31u - b) * evy / 16u;
		} else if (fade == 3) {
			r -= r * evy / 16u;
			g -= g * evy / 16u;
			b -= b * evy / 16u;
		}
		uint32_t r8 = r << 3 | r >> 2, g8 = g << 3 | g >> 2, b8 = b << 3 | b >> 2;
		out[n] = 0xFF000000u | r8 << 16 | g8 << 8 | b8;
	}
	if (lcd_colour() != LCD_COLOUR_OFF) lcd_correct_pixels(out, 256);
	for (unsigned n = 0; n < 256; ++n) {
		uint32_t c = out[n];
		out[n] = 0xFF000000u | (c & 0xFFu) << 16 | (c & 0xFF00u) | (c >> 16 & 0xFFu);
	}
}

static uint16_t abgr_to_rgb565(uint32_t c) {
	unsigned r = c & 0xFFu, g = c >> 8 & 0xFFu, b = c >> 16 & 0xFFu;
	return (uint16_t)((r >> 3) << 11 | (g >> 2) << 5 | (b >> 3));
}

static uint32_t abgr_to_rgba(uint32_t c) {
#if defined(__GNUC__) || defined(__clang__)
	return __builtin_bswap32(c);
#else
	return (c & 0xFFu) << 24 | (c >> 8 & 0xFFu) << 16 | (c >> 16 & 0xFFu) << 8 | (c >> 24 & 0xFFu);
#endif
}

/* Hash ONLY BG1's tilemap, the 16-colour palette banks BG1 actually uses, and
 * the 32-byte tiles BG1 actually references: ignores BG2 panel animations and
 * BG3's pulsing Custom bar so scroll-only frames hit the cache (~0.02 ms). */
static uint32_t bg1_hash(const GbaVideo *v, const GbaBg *bg1, const uint8_t *map) {
	uint32_t tile_used[32];
	memset(tile_used, 0, sizeof tile_used);
	uint16_t pal_mask = 1u;   /* bank 0 always needed for backdrop pal[0] */
	for (unsigned i = 0; i < 1024; ++i) {
		unsigned e = gba_rd16(map, i * 2u);
		unsigned t = e & 0x3FFu;
		tile_used[t >> 5] |= 1u << (t & 31u);
		pal_mask |= (uint16_t)(1u << (e >> 12));
	}
	uint32_t h = 2166136261u;
	h = (h ^ ((uint32_t)v->io[0x0A] | (uint32_t)v->io[0x0B] << 8 | (uint32_t)lcd_colour() << 16)) * 16777619u;
	h = fnv32(h, map, 2048);
	for (unsigned bank = 0; bank < 16; ++bank)
		if (pal_mask >> bank & 1u) h = fnv32(h, v->pal + bank * 32u, 32);
	for (unsigned w = 0; w < 32; ++w) {
		uint32_t bits = tile_used[w];
		while (bits) {
			unsigned bit = (unsigned)__builtin_ctz(bits);
			bits &= bits - 1u;
			unsigned off = (bg1->chars + (w * 32u + bit) * 32u) & 0xFFFFu;
			if (off + 32u <= 0x10000u) h = fnv32(h, v->vram + off, 32);
		}
	}
	return h;
}

/* Decode one 4bpp BG1 tile directly into the 256x256 output buffers */
static void bg1_tile_decode(const uint8_t *tile, unsigned e, const uint16_t pal565[256], const uint32_t pal32[256],
	const StereoBg1Dst *dst, int base_at) {
	unsigned bank = (e >> 12) * 16u;
	bool hflip = (e & 0x400u) != 0, vflip = (e & 0x800u) != 0;
	for (int r = 0; r < 8; ++r) {
		const uint8_t *row = tile + (vflip ? 7 - r : r) * 4;
		int at = base_at + r * STEREO_BATTLE_BG_SIDE;
		for (int i = 0; i < 4; ++i) {
			unsigned lo = row[i] & 15u, hi = (unsigned)row[i] >> 4;
			unsigned c0 = lo ? bank + lo : 0u, c1 = hi ? bank + hi : 0u;
			int x0 = hflip ? 7 - 2 * i : 2 * i, x1 = hflip ? 6 - 2 * i : 2 * i + 1;
			if (dst->rgb565) { dst->rgb565[at + x0] = pal565[c0]; dst->rgb565[at + x1] = pal565[c1]; }
			if (dst->abgr) { dst->abgr[at + x0] = pal32[c0]; dst->abgr[at + x1] = pal32[c1]; }
		}
	}
}

bool stereo_battle_bg1(const GbaVideo *v, const StereoBg1Dst *dst) {
	if (!v->pal || !dst->hash) return false;
	GbaBg bg1 = gba_bg(v->io, 1);
	if (!bg1.on || bg1.wide || bg1.size != 0) return false;
	const uint8_t *map = v->vram + (bg1.screen & 0xF800u);
	uint32_t h = bg1_hash(v, &bg1, map);
	if (h == *dst->hash) return false;
	*dst->hash = h;
	uint32_t pal_abgr[256];
	uint16_t pal_565[256];
	bg_palette(v->pal, 0, 0, pal_abgr);
	for (int i = 0; i < 256; ++i) pal_565[i] = abgr_to_rgb565(pal_abgr[i]);
	for (int ty = 0; ty < 32; ++ty)
		for (int tx = 0; tx < 32; ++tx) {
			unsigned e = gba_rd16(map, (unsigned)(ty * 32 + tx) * 2u);
			const uint8_t *tile = v->vram + ((bg1.chars + (e & 0x3FFu) * 32u) & 0xFFFFu);
			bg1_tile_decode(tile, e, pal_565, pal_abgr, dst, ty * 8 * STEREO_BATTLE_BG_SIDE + tx * 8);
		}
	return true;
}

static bool is_bg1_tag(uint32_t tagged) { return (tagged >> 24 & 0x08u) && (tagged >> 28 & 3u) == 1u; }

/* True if any of the `n` bytes at `p` is non-zero */
static bool any_nonzero(const uint8_t *p, int n) {
	for (int i = 0; i < n; ++i)
		if (p[i]) return true;
	return false;
}

void stereo_battle_under(const GbaVideo *v, const StereoBattle *b, const uint8_t *sprite_mask, uint32_t *under) {
	if (!b->on || !under) return;
	GbaBg bg2 = gba_bg(v->io, 2);
	unsigned bld = gba_rd16(v->io, 0x50), evy = gba_rd16(v->io, 0x54) & 31u;
	int fade = (bld >> 2 & 1u) && (bld >> 6 & 3u) >= 2u ? (int)(bld >> 6 & 3u) : 0;
	uint32_t pal[256];
	bool has_pal = v->pal != NULL;
	if (has_pal) bg_palette(v->pal, fade, evy > 16u ? 16u : evy, pal);
	unsigned wm = (bg2.size & 1u) ? 511u : 255u, hm = (bg2.size & 2u) ? 511u : 255u;
	for (int y = b->y_top; y < b->y_lip; ++y) {
		const uint8_t *mask = sprite_mask + (size_t)y * STEREO_W;
		if (!any_nonzero(mask, STEREO_W)) continue;
		uint32_t *dst = under + (size_t)(y - b->y_top) * STEREO_W;
		unsigned py = ((unsigned)y + bg2.vofs) & hm;
		unsigned rowat = bg2.screen + (py >> 8) * ((bg2.size & 1u) ? 2u : 1u) * 0x800u + (py >> 3 & 31u) * 64u;
		uint8_t row[8];
		for (int x = 0; x < STEREO_W; x += 8) {
			if (!any_nonzero(mask + x, 8)) continue;
			if (!has_pal) { memset(dst + x, 0, 8 * sizeof *dst); continue; }
			unsigned px0 = ((unsigned)x + bg2.hofs) & wm;
			unsigned shift = px0 & 7u;
			gba_tile_row(v->vram, &bg2, gba_rd16(v->vram, (rowat + (px0 >> 8) * 0x800u + (px0 >> 3 & 31u) * 2u) & 0xFFFEu), py & 7u, row);
			for (int k = 0; k < 8; ++k) {
				if (!mask[x + k]) continue;
				if (shift + (unsigned)k == 8u) {
					unsigned px1 = ((unsigned)(x + k) + bg2.hofs) & wm;
					gba_tile_row(v->vram, &bg2, gba_rd16(v->vram, (rowat + (px1 >> 8) * 0x800u + (px1 >> 3 & 31u) * 2u) & 0xFFFEu), py & 7u, row);
				}
				unsigned ci = row[(shift + (unsigned)k) & 7u];
				dst[x + k] = ci ? pal[ci] : 0u;
			}
		}
	}
}

void stereo_battle_floor(const StereoBattle *b, const StereoFloorSrc *src) {
	if (!b->on || !src->out) return;
	bool rgba = src->out_fmt == STEREO_FMT_RGBA8888;
	for (int y = b->y_top; y < b->y_lip; ++y) {
		uint32_t *dst = src->out + (size_t)(y - b->y_top) * (size_t)src->out_stride;
		const uint32_t *pic = src->picture + (size_t)y * STEREO_W;
		const uint32_t *tags = src->tags + (size_t)y * STEREO_W;
		const uint8_t *mask = src->sprite_mask + (size_t)y * STEREO_W;
		const uint32_t *under = src->under + (size_t)(y - b->y_top) * STEREO_W;
		for (int x = 0; x < STEREO_W; ++x) {
			uint32_t c = mask[x] ? under[x] : is_bg1_tag(tags[x]) ? 0u : (pic[x] | 0xFF000000u);
			dst[x] = rgba ? abgr_to_rgba(c) : c;
		}
	}
	if (!b->patch_on || !src->patch || !src->patch_out) return;
	int pw = b->patch_box.x1 - b->patch_box.x0, ph = b->patch_box.y1 - b->patch_box.y0;
	for (int y = 0; y < ph; ++y) {
		const uint32_t *s = src->patch + (size_t)y * STEREO_W;
		uint32_t *d = src->patch_out + (size_t)y * (size_t)src->out_stride;
		for (int x = 0; x < pw; ++x) d[x] = rgba ? abgr_to_rgba(s[x]) : s[x];
	}
}

/* Top-HUD band where Emotion Window (y=18..34) and Custom gauge (y=0..16)
 * can occlude MegaMan's top-left chip stack or a jumping enemy */
#define PATCH_Y_MAX 36

static unsigned patch_obj_px(const GbaVideo *v, unsigned a0, unsigned a2, int w, int tx, int ty, bool flat) {
	unsigned tile = a2 & 0x3FFu, cx = (unsigned)tx >> 3, cy = (unsigned)ty >> 3, ix = (unsigned)tx & 7u, iy = (unsigned)ty & 7u;
	if (a0 & 0x2000u) {
		tile += flat ? (cy * (unsigned)(w >> 3) + cx) * 2u : cy * 32u + cx * 2u;
		return v->vram[0x10000u + (tile & 0x3FFu) * 32u + iy * 8u + ix];
	}
	tile += flat ? cy * (unsigned)(w >> 3) + cx : cy * 32u + cx;
	unsigned byte = v->vram[0x10000u + (tile & 0x3FFu) * 32u + iy * 4u + (ix >> 1)];
	unsigned ci = (ix & 1u) ? byte >> 4 : byte & 15u;
	return ci ? (a2 >> 12) * 16u + ci : 0u;
}

typedef struct { uint32_t *buf; const uint32_t *pal; const StereoFlat *flat; int bounds[4]; bool flat1d; } PatchCtx;

static void patch_draw_obj(const GbaVideo *v, int n, const GbaBox *bx, PatchCtx *c) {
	unsigned at = (unsigned)n * 8u, a0 = gba_rd16(v->oam, at), a1 = gba_rd16(v->oam, at + 2u), a2 = gba_rd16(v->oam, at + 4u);
	if ((a0 & 0x100u) || (a0 >> 10 & 3u) != 0 || bx->prio == 0 || bx->prio == 3) return;
	int y0 = bx->y < 0 ? 0 : bx->y, y1 = bx->y + bx->h < PATCH_Y_MAX ? bx->y + bx->h : PATCH_Y_MAX;
	int x0 = bx->x < 0 ? 0 : bx->x, x1 = bx->x + bx->w < STEREO_W ? bx->x + bx->w : STEREO_W;
	for (int sy = y0; sy < y1; ++sy) {
		int ty = (a1 & 0x2000u) ? (int)bx->h - 1 - (sy - bx->y) : sy - bx->y;
		for (int sx = x0; sx < x1; ++sx) {
			if (c->buf[sy * STEREO_W + sx] || !stereo_flat_at(c->flat, sx, sy)) continue;
			int tx = (a1 & 0x1000u) ? (int)bx->w - 1 - (sx - bx->x) : sx - bx->x;
			unsigned ci = patch_obj_px(v, a0, a2, bx->w, tx, ty, c->flat1d);
			if (!ci) continue;
			c->buf[sy * STEREO_W + sx] = c->pal[ci];
			if (sx < c->bounds[0]) c->bounds[0] = sx;
			if (sy < c->bounds[1]) c->bounds[1] = sy;
			if (sx + 1 > c->bounds[2]) c->bounds[2] = sx + 1;
			if (sy + 1 > c->bounds[3]) c->bounds[3] = sy + 1;
		}
	}
}

void stereo_battle_patch(const GbaVideo *v, const StereoFlat *flat, const StereoBodies *bodies, int hud_rows, StereoBattle *b, uint32_t *patch_abgr) {
	b->patch_on = false;
	if (!b->on || !v->pal || !(gba_rd16(v->io, 0) & 0x1000u)) return;
	int cx0 = -1, cx1 = -1;
	for (int i = 0; i < bodies->n; ++i) {
		if (bodies->box[i].y0 > PATCH_Y_MAX) continue;
		cx0 = bodies->box[i].x0 - 16;
		cx1 = bodies->box[i].x1 + 16;
		break;
	}
	if (cx1 <= 0) return;
	GbaBox obox[GBA_OBJS];
	gba_obj_boxes(v, obox);
	uint32_t tmp[STEREO_W * PATCH_Y_MAX], pal[256];
	memset(tmp, 0, sizeof tmp);
	bg_palette(v->pal + 0x200, 0, 0, pal);
	PatchCtx ctx = { tmp, pal, flat, { STEREO_W, PATCH_Y_MAX, 0, 0 }, (gba_rd16(v->io, 0) & 0x40u) != 0 };
	for (int n = 0; n < GBA_OBJS; ++n) {
		if (!obox[n].w || obox[n].y >= PATCH_Y_MAX || obox[n].x + obox[n].w <= cx0 || obox[n].x >= cx1) continue;
		if (stereo_hud_obj(&obox[n], hud_rows, flat)) continue;
		patch_draw_obj(v, n, &obox[n], &ctx);
	}
	if (ctx.bounds[0] >= ctx.bounds[2] || ctx.bounds[1] >= ctx.bounds[3]) return;
	if (ctx.bounds[3] - ctx.bounds[1] > STEREO_BATTLE_PATCH_H) ctx.bounds[1] = ctx.bounds[3] - STEREO_BATTLE_PATCH_H;
	b->patch_on = true;
	b->patch_box = (StereoBox){ (int16_t)ctx.bounds[0], (int16_t)ctx.bounds[1], (int16_t)ctx.bounds[2], (int16_t)ctx.bounds[3] };
	int pw = ctx.bounds[2] - ctx.bounds[0], ph = ctx.bounds[3] - ctx.bounds[1];
	for (int y = 0; y < ph; ++y)
		memcpy(patch_abgr + (size_t)y * STEREO_W, tmp + (size_t)(ctx.bounds[1] + y) * STEREO_W + ctx.bounds[0], (size_t)pw * 4u);
}

/* The shadow stays on the tilted floor. Project its body at that same
 * depth, keeping the HP digits and padding below the feet in the box.
 * A chip stack over a Navi inherits the Navi's ground row, even on the
 * front row where the stack drops past y_top. */
static float body_ground_row(const StereoBodies *in, const StereoBox *box, const StereoBattle *b) {
	if (box->ground) return (float)box->ground;
	float yf = (float)(box->y1 - 1);
	int bw = box->x1 - box->x0, bh = box->y1 - box->y0;
	bool above = yf < (float)b->y_top;
	bool chip_stack = !above && bw <= 24 && bh <= 24 && box->y0 < b->y_top + 20;
	if (!above && !chip_stack) return yf > (float)b->y_bot ? (float)b->y_bot : yf;
	int best_gap = above ? 25 : 18;
	float best = above ? (float)b->y_top : yf;
	for (int j = 0; j < in->n; ++j) {
		const StereoBox *o = &in->box[j];
		if (o == box || o->y1 < b->y_top || o->x0 >= box->x1 || box->x0 >= o->x1) continue;
		if (chip_stack && (o->y1 - o->y0 < 28 || box->x0 < o->x0 - 8 || box->x1 > o->x1 + 8)) continue;
		int gap = o->y0 - box->y1;
		if (gap >= -8 && gap < best_gap) {
			best_gap = gap;
			best = o->ground ? (float)o->ground : (float)(o->y1 - 1);
		}
	}
	return best > (float)b->y_bot ? (float)b->y_bot : best < (float)b->y_top ? (float)b->y_top : best;
}

StereoBodyPlace stereo_battle_project(const StereoBodies *in, const StereoBox *box, const StereoBattle *b, float k, float sep) {
	float fh = (float)(b->y_bot - b->y_top);
	float xf = 0.5f * (float)(box->x0 + box->x1), yf = (float)(box->y1 - 1);
	float yg = body_ground_row(in, box, b);
	float u = fh > 0.0f ? ((float)b->y_bot - yg) / fh : 0.0f;
	if (u < 0.0f) u = 0.0f;
	if (u > 1.0f) u = 1.0f;
	float w = 1.0f + k * u, sc = 1.0f / w;
	float sh = 0.5f * sep * STEREO_BATTLE_FLOOR_FAR * (u * (1.0f + k) / w);
	float x_foot = 120.0f + (xf - 120.0f) / w;
	float y_foot = (float)b->y_bot - ((float)b->y_bot - yg) / w + (yf - yg) * sc;
	return (StereoBodyPlace){
		box->x0, box->y0, box->x1, box->y1,
		x_foot + ((float)box->x0 - xf) * sc,
		y_foot + ((float)box->y0 - yf) * sc,
		sc, sh, 0,
	};
}

void stereo_battle_bodies(const StereoBodies *in, const StereoBattle *b, float k, float sep, StereoBodyPlace *out, int *out_n) {
	int order[STEREO_BODIES], n = in->n < STEREO_BODIES ? in->n : STEREO_BODIES;
	for (int i = 0; i < n; ++i) order[i] = i;
	/* Sort back-to-front by feet row (y1 ascending) */
	for (int i = 1; i < n; ++i) {
		int cur = order[i], j = i - 1;
		while (j >= 0 && in->box[order[j]].y1 > in->box[cur].y1) { order[j + 1] = order[j]; --j; }
		order[j + 1] = cur;
	}
	for (int i = 0; i < n; ++i) {
		out[i] = stereo_battle_project(in, &in->box[order[i]], b, k, sep);
		out[i].parity = in->parity[order[i]];
	}
	*out_n = n;
}

float stereo_battle_sky_depth(int row) {
	return STEREO_BATTLE_SKY_NEAR + (STEREO_BATTLE_SKY_FAR - STEREO_BATTLE_SKY_NEAR) * stereo_depth(row);
}

static uint32_t apply_fade(uint32_t c, uint8_t fade, uint8_t evy) {
	if (!fade || !evy) return c;
	unsigned out = 0xFF000000u;
	for (unsigned s = 0; s < 24; s += 8) {
		unsigned v = c >> s & 0xFFu;
		if (fade == 2) v += (255u - v) * evy / 16u;
		else if (fade == 3) v -= v * evy / 16u;
		out |= v << s;
	}
	return out;
}

static void draw_sky(const StereoBattlePicture *p, int eye, float sep, int scale, uint32_t *out) {
	int w = STEREO_W * scale, h = STEREO_H * scale;
	const StereoBattle *b = p->battle;
	for (int oy = 0; oy < h; ++oy) {
		float fy = ((float)oy + 0.5f) / (float)scale;
		float sh = 0.5f * (float)eye * sep * stereo_battle_sky_depth((int)fy);
		int sy = ((int)floorf(fy) + (int)b->bg_vofs) & 255;
		const uint32_t *row = p->bg1 + (size_t)sy * STEREO_BATTLE_BG_SIDE;
		uint32_t *dst = out + (size_t)oy * (size_t)w;
		for (int ox = 0; ox < w; ++ox) {
			int sx = ((int)floorf(((float)ox + 0.5f) / (float)scale - sh) + (int)b->bg_hofs) & 255;
			dst[ox] = apply_fade(row[sx], b->bg_fade, b->bg_evy);
		}
	}
}

static void put_scaled(uint32_t *out, int w, int scale, int x, int y, uint32_t c) {
	for (int sy = 0; sy < scale; ++sy)
		for (int sx = 0; sx < scale; ++sx)
			out[(y * scale + sy) * w + x * scale + sx] = c;
}

static void draw_floor(const StereoBattlePicture *p, int eye, float sep, int scale, uint32_t *out) {
	int w = STEREO_W * scale, h = STEREO_H * scale;
	const StereoBattle *b = p->battle;
	float k = p->persp, fh = (float)(b->y_bot - b->y_top);
	int oy0 = (int)floorf(((float)b->y_bot - fh / (1.0f + k)) * (float)scale);
	int oy1 = b->y_bot * scale;
	if (oy0 < 0) oy0 = 0;
	if (oy1 > h) oy1 = h;
	for (int oy = oy0; oy < oy1; ++oy) {
		float dy_s = (float)b->y_bot - ((float)oy + 0.5f) / (float)scale;
		float denom = 1.0f - k * dy_s / fh;
		if (denom <= 0.01f) continue;
		float dy_f = dy_s / denom, fy = (float)b->y_bot - dy_f;
		int sy = (int)floorf(fy);
		if (sy < b->y_top || sy >= b->y_bot) continue;
		float u = dy_f / fh, wp = 1.0f + k * u;
		float sh = 0.5f * (float)eye * sep * STEREO_BATTLE_FLOOR_FAR * (u * (1.0f + k) / wp);
		const uint32_t *row = p->floor + (size_t)(sy - b->y_top) * STEREO_W;
		uint32_t *dst = out + (size_t)oy * (size_t)w;
		for (int ox = 0; ox < w; ++ox) {
			float fx = 120.0f + (((float)ox + 0.5f) / (float)scale - sh - 120.0f) * wp;
			int sx = (int)floorf(fx);
			if (sx < 0 || sx >= STEREO_W) continue;
			if (row[sx] >> 24 >= 0x40u) dst[ox] = row[sx];
		}
	}
	/* Vertical front panel thickness lip at depth 0 */
	for (int y = b->y_bot; y < b->y_lip; ++y) {
		const uint32_t *row = p->floor + (size_t)(y - b->y_top) * STEREO_W;
		for (int x = 0; x < STEREO_W; ++x)
			if (row[x] >> 24 >= 0x40u) put_scaled(out, w, scale, x, y, row[x]);
	}
}

static void draw_bodies(const StereoBattlePicture *p, int eye, float sep, int scale, uint32_t *out) {
	int w = STEREO_W * scale, h = STEREO_H * scale, nb = 0;
	StereoBodyPlace pl[STEREO_BODIES];
	stereo_battle_bodies(p->base->bodies, p->battle, p->persp, sep, pl, &nb);
	for (int i = 0; i < nb; ++i) {
		float dx0 = pl[i].dst_x + (float)eye * pl[i].shift, dy0 = pl[i].dst_y, sc = pl[i].scale;
		int ox0 = (int)floorf(dx0 * (float)scale), ox1 = (int)ceilf((dx0 + (float)(pl[i].x1 - pl[i].x0) * sc) * (float)scale);
		int oy0 = (int)floorf(dy0 * (float)scale), oy1 = (int)ceilf((dy0 + (float)(pl[i].y1 - pl[i].y0) * sc) * (float)scale);
		if (ox0 < 0) ox0 = 0;
		if (ox1 > w) ox1 = w;
		if (oy0 < 0) oy0 = 0;
		if (oy1 > h) oy1 = h;
		uint8_t want_part = pl[i].parity ? STEREO_SPRITE_ODD : STEREO_SPRITE;
		for (int oy = oy0; oy < oy1; ++oy) {
			int sy = pl[i].y0 + (int)floorf((((float)oy + 0.5f) / (float)scale - dy0) / sc);
			if (sy < pl[i].y0 || sy >= pl[i].y1) continue;
			const uint32_t *pic = p->base->picture + (size_t)sy * STEREO_W;
			const uint8_t *part = p->base->part + (size_t)sy * STEREO_W;
			uint32_t *dst = out + (size_t)oy * (size_t)w;
			for (int ox = ox0; ox < ox1; ++ox) {
				int sx = pl[i].x0 + (int)floorf((((float)ox + 0.5f) / (float)scale - dx0) / sc);
				if (sx >= pl[i].x0 && sx < pl[i].x1 && part[sx] == want_part) dst[ox] = pic[sx];
			}
		}
	}
}

static void draw_patch(const StereoBattlePicture *p, int eye, float sep, int scale, uint32_t *out) {
	if (!p->battle->patch_on || !p->patch) return;
	StereoBodyPlace pl = stereo_battle_project(p->base->bodies, &p->battle->patch_box, p->battle, p->persp, sep);
	int w = STEREO_W * scale, h = STEREO_H * scale, pw = pl.x1 - pl.x0, ph = pl.y1 - pl.y0;
	float dx0 = pl.dst_x + (float)eye * pl.shift, dy0 = pl.dst_y, sc = pl.scale;
	int ox0 = (int)floorf(dx0 * (float)scale), ox1 = (int)ceilf((dx0 + (float)pw * sc) * (float)scale);
	int oy0 = (int)floorf(dy0 * (float)scale), oy1 = (int)ceilf((dy0 + (float)ph * sc) * (float)scale);
	if (ox0 < 0) ox0 = 0;
	if (ox1 > w) ox1 = w;
	if (oy0 < 0) oy0 = 0;
	if (oy1 > h) oy1 = h;
	for (int oy = oy0; oy < oy1; ++oy) {
		int py = (int)floorf((((float)oy + 0.5f) / (float)scale - dy0) / sc);
		if (py < 0 || py >= ph) continue;
		const uint32_t *src = p->patch + (size_t)py * STEREO_W;
		uint32_t *dst = out + (size_t)oy * (size_t)w;
		for (int ox = ox0; ox < ox1; ++ox) {
			int px = (int)floorf((((float)ox + 0.5f) / (float)scale - dx0) / sc);
			if (px >= 0 && px < pw && (src[px] >> 24) >= 0xC0u) dst[ox] = src[px];
		}
	}
}

void stereo_battle_compose(const StereoBattlePicture *p, int eye, float sep, int scale, uint32_t *out) {
	int w = STEREO_W * scale;
	draw_sky(p, eye, sep, scale, out);
	draw_floor(p, eye, sep, scale, out);
	draw_bodies(p, eye, sep, scale, out);
	draw_patch(p, eye, sep, scale, out);
	/* Priority-0 battle banners (pixel-masked at depth 0) */
	for (int k = 0; k < p->battle->banners.n; ++k) {
		const StereoBox *b = &p->battle->banners.box[k];
		for (int y = b->y0; y < b->y1; ++y)
			for (int x = b->x0; x < b->x1; ++x)
				if (p->base->part[y * STEREO_W + x] == STEREO_BANNER)
					put_scaled(out, w, scale, x, y, p->base->picture[y * STEREO_W + x]);
	}
	/* Flat HUD spans at depth 0 */
	for (int y = 0; y < STEREO_H; ++y) {
		StereoRow r;
		stereo_row(p->base->flat, y, &r);
		for (int i = 0; i < r.n; ++i) {
			if (!r.flat[i]) continue;
			int a = r.x[i], end = i + 1 < r.n ? r.x[i + 1] : STEREO_W;
			for (int x = a; x < end; ++x)
				put_scaled(out, w, scale, x, y, p->base->picture[y * STEREO_W + x]);
		}
	}
}
