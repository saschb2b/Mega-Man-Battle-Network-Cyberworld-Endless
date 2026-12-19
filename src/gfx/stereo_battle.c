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
				if (shift + (unsigned)k == 8u) {
					unsigned px1 = ((unsigned)(x + k) + bg2.hofs) & wm;
					gba_tile_row(v->vram, &bg2, gba_rd16(v->vram, (rowat + (px1 >> 8) * 0x800u + (px1 >> 3 & 31u) * 2u) & 0xFFFEu), py & 7u, row);
				}
				if (!mask[x + k]) continue;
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
			uint32_t c = mask[x] ? under[x] : stereo_sky_tag(tags[x], 1) ? 0u : (pic[x] | 0xFF000000u);
			dst[x] = rgba ? abgr_to_rgba(c) : c;
		}
	}
	if (!b->patches || !src->patch || !src->patch_out) return;
	for (int y = 0; y < STEREO_BATTLE_PATCH_H; ++y) {
		const uint32_t *s = src->patch + (size_t)y * STEREO_W;
		uint32_t *d = src->patch_out + (size_t)y * (size_t)src->out_stride;
		for (int x = 0; x < b->patch_w; ++x) d[x] = rgba ? abgr_to_rgba(s[x]) : s[x];
	}
}

/* If two bodies move together (like a charge and its Navi), neither
 * can uncover the other. The top HUD can cover a hovering chip stack. */
static bool can_uncover(const StereoBattle *b, const StereoBodies *bodies, int i, bool covered[256]) {
	const StereoBox *a = &bodies->box[i];
	covered[STEREO_BANNER] = b->objects.banner;
	covered[STEREO_HUD] = a->y0 <= 36;
	bool any = covered[STEREO_HUD] || covered[STEREO_BANNER];
	for (int j = 0; j < bodies->n; ++j) {
		const StereoBox *c = &bodies->box[j];
		if (i == j || (a->ground && a->ground == c->ground)) continue;
		if (a->x1 <= c->x0 || a->x0 >= c->x1 || a->y1 <= c->y0 || a->y0 >= c->y1) continue;
		covered[bodies->mark[j]] = covered[bodies->mark[j] | STEREO_PLATE_BIT] = true;
		any = true;
	}
	return any;
}

/* A displaced HP digit, a banner or another actor leaves a hole in the
 * original picture. Only recover pixels actually covered by one of them.
 * Keep the winning sprite of each group at a crossing. */
static StereoBox hidden_pixels(const GbaVideo *v, const StereoObjects *objects, uint8_t mark, const uint8_t *mask,
	const bool covered[256], uint8_t *indices) {
	StereoBox box = { STEREO_W, STEREO_H, 0, 0 };
	for (int prio = 1; prio <= 2; ++prio)
		for (int n = 0; n < GBA_OBJS; ++n) {
			if (objects->owner[n] != mark || ((v->oam[n * 8 + 5] >> 2) & 3) != prio) continue;
			GbaBox r = gba_obj_covered(v, n, mask, covered, indices);
			if (!r.w) continue;
			if (r.x < box.x0) box.x0 = r.x;
			if (r.y < box.y0) box.y0 = r.y;
			if (r.x + r.w > box.x1) box.x1 = (int16_t)(r.x + r.w);
			if (r.y + r.h > box.y1) box.y1 = (int16_t)(r.y + r.h);
		}
	return box;
}

/* Pack short slices side by side in the same 18 spare texture rows
 * the top-left chip stack used. Leave the live picture alone when full. */
static void pack_hidden(StereoBattle *b, const StereoBox *box, uint8_t mark, uint8_t *indices, const uint32_t *pal, uint32_t *patch) {
	for (int y = box->y0; y < box->y1; y += STEREO_BATTLE_PATCH_H) {
		int end = y + STEREO_BATTLE_PATCH_H < box->y1 ? y + STEREO_BATTLE_PATCH_H : box->y1;
		int x0 = box->x1, x1 = box->x0;
		for (int sy = y; sy < end; ++sy)
			for (int x = box->x0; x < box->x1; ++x) {
				if (!indices[sy * STEREO_W + x]) continue;
				if (x < x0) x0 = x;
				if (x >= x1) x1 = x + 1;
			}
		if (x0 >= x1) continue;
		if (b->patches < STEREO_PATCHES && b->patch_w + x1 - x0 <= STEREO_W) {
			StereoBox rect = { (int16_t)x0, (int16_t)y, (int16_t)x1, (int16_t)end };
			b->patch[b->patches++] = (StereoPatch){ rect, mark, (uint8_t)b->patch_w };
			for (int sy = y; sy < end; ++sy) {
				uint32_t *dst = patch + (sy - y) * STEREO_W + b->patch_w;
				for (int x = x0; x < x1; ++x) dst[x - x0] = pal[indices[sy * STEREO_W + x]];
			}
			b->patch_w += x1 - x0;
		}
		for (int sy = y; sy < end; ++sy) memset(indices + sy * STEREO_W + x0, 0, (size_t)(x1 - x0));
	}
}

void stereo_battle_patch(const GbaVideo *v, const uint8_t *mask, const StereoBodies *bodies, StereoBattle *b, uint32_t *patch, uint32_t *under) {
	b->patches = b->patch_w = 0;
	if (!b->on || !v->pal) return;
	_Static_assert(STEREO_W * STEREO_BATTLE_FLOOR_MAX * sizeof *under >= STEREO_N, "floor staging holds sprite indices");
	uint8_t *indices = (uint8_t *)under;
	uint32_t pal[256];
	bool cleared = false;
	for (int i = 0; i < bodies->n && b->patches < STEREO_PATCHES; ++i) {
		bool covered[256] = { false };
		if (!can_uncover(b, bodies, i, covered)) continue;
		if (!cleared) { memset(indices, 0, STEREO_N); cleared = true; }
		uint8_t mark = bodies->mark[i];
		StereoBox box = hidden_pixels(v, &b->objects, mark, mask, covered, indices);
		if (box.x0 >= box.x1) continue;
		if (!b->patches) {
			unsigned bld = gba_rd16(v->io, 0x50), evy = gba_rd16(v->io, 0x54) & 31u;
			int fade = (bld & 0x10u) ? (int)(bld >> 6 & 3u) : 0;
			bg_palette(v->pal + 0x200, fade, evy > 16u ? 16u : evy, pal);
			pal[0] = 0;
		}
		pack_hidden(b, &box, mark, indices, pal, patch);
	}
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

/* Draw a restored slice or the HP digits with exactly the same
 * transform as their parent. Only the source texture rectangle changes. */
static StereoBodyPlace place_slice(StereoBodyPlace p, const StereoBox *box, int x, int y, uint8_t mark) {
	p.dst_x += (float)(box->x0 - p.x0) * p.scale;
	p.dst_y += (float)(box->y0 - p.y0) * p.scale;
	p.x0 = (int16_t)x;
	p.y0 = (int16_t)y;
	p.x1 = (int16_t)(x + box->x1 - box->x0);
	p.y1 = (int16_t)(y + box->y1 - box->y0);
	p.mark = mark;
	return p;
}

void stereo_battle_bodies(const StereoBodies *in, const StereoBattle *b, float k, float sep, StereoBodyPlace out[STEREO_PLACES], int *out_n) {
	int n = in->n < STEREO_BODIES ? in->n : STEREO_BODIES;
	/* Back to front by the actual point of contact, including the
	 * inherited depth of chip stacks. */
	StereoBodyPlace body[STEREO_BODIES] = { 0 };
	for (int i = 0; i < n; ++i) {
		StereoBodyPlace p = stereo_battle_project(in, &in->box[i], b, k, sep);
		p.mark = in->mark[i];
		int j = i;
		while (j > 0 && body[j - 1].scale > p.scale) { body[j] = body[j - 1]; --j; }
		body[j] = p;
	}
	int count = 0;
	for (int i = 0; i < n; ++i) {
		out[count++] = body[i];
		for (int j = 0; j < b->patches; ++j) {
			const StereoPatch *a = &b->patch[j];
			if (a->mark == body[i].mark) out[count++] = place_slice(body[i], &a->box, a->left, STEREO_BATTLE_PATCH_Y, 255);
		}
	}
	for (int j = 0; j < b->objects.plates; ++j) {
		const StereoPlate *a = &b->objects.plate[j];
		for (int i = 0; i < n; ++i)
			if ((body[i].mark | STEREO_PLATE_BIT) == a->mark) {
				out[count++] = place_slice(body[i], &a->box, a->box.x0, a->box.y0, a->mark);
				break;
			}
	}
	*out_n = count;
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
	StereoBodyPlace pl[STEREO_PLACES];
	stereo_battle_bodies(p->base->bodies, p->battle, p->persp, sep, pl, &nb);
	for (int i = 0; i < nb; ++i) {
		float dx0 = pl[i].dst_x + (float)eye * pl[i].shift, dy0 = pl[i].dst_y, sc = pl[i].scale;
		int ox0 = (int)floorf(dx0 * (float)scale), ox1 = (int)ceilf((dx0 + (float)(pl[i].x1 - pl[i].x0) * sc) * (float)scale);
		int oy0 = (int)floorf(dy0 * (float)scale), oy1 = (int)ceilf((dy0 + (float)(pl[i].y1 - pl[i].y0) * sc) * (float)scale);
		if (ox0 < 0) ox0 = 0;
		if (ox1 > w) ox1 = w;
		if (oy0 < 0) oy0 = 0;
		if (oy1 > h) oy1 = h;
		uint8_t want_part = pl[i].mark;
		bool patch = pl[i].y0 >= STEREO_BATTLE_PATCH_Y;
		if (patch && !p->patch) continue;
		for (int oy = oy0; oy < oy1; ++oy) {
			int sy = pl[i].y0 + (int)floorf((((float)oy + 0.5f) / (float)scale - dy0) / sc);
			if (sy < pl[i].y0 || sy >= pl[i].y1) continue;
			const uint32_t *pic = patch ? p->patch + (sy - STEREO_BATTLE_PATCH_Y) * STEREO_W : p->base->picture + sy * STEREO_W;
			const uint8_t *part = patch ? NULL : p->base->part + sy * STEREO_W;
			uint32_t *dst = out + (size_t)oy * (size_t)w;
			for (int ox = ox0; ox < ox1; ++ox) {
				int sx = pl[i].x0 + (int)floorf((((float)ox + 0.5f) / (float)scale - dx0) / sc);
				if (sx >= pl[i].x0 && sx < pl[i].x1 && (patch ? pic[sx] >> 24 : part[sx]) == want_part) dst[ox] = pic[sx];
			}
		}
	}
}

void stereo_battle_compose(const StereoBattlePicture *p, int eye, float sep, int scale, uint32_t *out) {
	int w = STEREO_W * scale;
	draw_sky(p, eye, sep, scale, out);
	draw_floor(p, eye, sep, scale, out);
	draw_bodies(p, eye, sep, scale, out);
	/* Priority-0 banners and the engine's own drawing. */
	for (int i = 0; i < STEREO_N; ++i)
		if (p->base->part[i] == STEREO_BANNER)
			put_scaled(out, w, scale, i % STEREO_W, i / STEREO_W, p->base->picture[i]);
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
