#include "stereo_scene.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL.h>

#include "bn6_fields.h"
#include "cinema.h"
#include "director.h"
#include "emu.h"
#include "floor_sprites.h"
#include "forms_screen.h"
#include "gba_layers.h"
#include "jukebox.h"
#include "lcd_frame.h"
#include "library.h"
#include "looks_screen.h"
#include "options.h"
#include "platform.h"
#include "stereo.h"
#include "stereo_battle.h"
#include "voxel_scene.h"
#ifdef __3DS__
#include "present_3ds.h"
#endif

/* The eyes' parting at the deepest with the slider at its top, in the
 * frame's pixels: 15 of the 3DS's screen at its 1.5x (9 first: the owner
 * found the slider's part in it too small to see) */
#define SEP_MOST 10.0f

/* (made at the first frame in 3D: none of it where the 3D is off) */
static struct Stereo {
	uint8_t io[0x60], laid[GBA_OBJS];
	StereoFlat flat, made_flat;   /* the frame's flat parts, and those the present's spans were last made from */
	float made_sep;
	uint8_t sprites[STEREO_N];    /* field sprites, or the battle pixel owners */
	StereoBodies bodies;
	StereoBattle battle;
	uint32_t bg1_hash;
	bool bg1_dirty;
	int flakes;
	union {
		StereoSnow snow;
		uint32_t bg2_under[STEREO_W * STEREO_BATTLE_FLOOR_MAX];
	};
	uint32_t patch_abgr[STEREO_W * STEREO_BATTLE_PATCH_H];
#ifndef __3DS__
	uint32_t bg1_abgr[STEREO_BATTLE_BG_SIDE * STEREO_BATTLE_BG_SIDE];
	uint32_t floor_abgr[STEREO_W * STEREO_BATTLE_FLOOR_MAX];
#endif
	int sky_bg;         /* the moving background's BG index (3 on a net layer, 1 in a battle, -1 none) */
	bool kept;          /* the frame drawn's parts read */
	uint64_t live;      /* P.frame + 1 of the frame drawn in 3D */
} *st;

/* CYBERWORLD_STEREO_SHOT's frame and file (-1: none) */
static long shot_at = -2;
static char shot_path[512];
static const uint32_t *shot_base;  /* emu_picture_draw's buffer before the engine draws */

static bool shot_wanted(void) {
	if (shot_at == -2) {
		const char *e = getenv("CYBERWORLD_STEREO_SHOT");
		const char *colon = e ? strchr(e, ':') : NULL;
		shot_at = colon ? atol(e) : -1;
		if (colon) snprintf(shot_path, sizeof shot_path, "%s", colon + 1);
	}
	return shot_at >= 0 && (long)P.frame <= shot_at;
}

/* The 3D slider: the 3DS's, or all the way up for the shot */
static float slider(void) {
#ifdef __3DS__
	if (present3ds_slider() > 0.0f) return present3ds_slider();
#endif
	return shot_wanted() ? 1.0f : 0.0f;
}

/* Keep the clean town underneath the flakes, even as they cross Lan.
 * The effect slot still runs, including its palette, scroll and gusts. */
void stereo_scene_weather(void) {
	if (!st) return;
	bool snow = slider() > 0.0f && bn6_snowing() && voxel_scene_kind() == VOXEL_SCENE_FLAT;
	emu_video_layer(3, !snow);
}

/* Apply the town's hour and the screen's correction once per palette.
 * The renderer and our palette use ABGR, the correction takes ARGB. */
static void snow_read(const GbaVideo *video) {
	st->flakes = stereo_snow_read(video, &st->snow);
	st->io[1] &= (uint8_t)~8u;
	if (st->flakes) {
		emu_picture_tint_world(st->snow.colour, 16);
		for (int i = 0; i < 16; ++i) {
			uint32_t c = st->snow.colour[i];
			uint32_t rgb = lcd_correct_argb((c & 0xFF00FF00u) | (c & 255) << 16 | (c >> 16 & 255));
			st->snow.colour[i] = (rgb & 0xFF00FF00u) | (rgb & 255) << 16 | (rgb >> 16 & 255);
		}
	}
}

/* (after each frame the core ends, before the next begins: what of it is
 * flat, from its sprites' table and its HUD backgrounds' maps, where the
 * drawing's own reads would wait for the next frame) */
static void keep(void) {
	if (!st) return;
	st->kept = false;
	st->flakes = 0;
	st->battle.on = false;
	int kind = slider() > 0.0f ? voxel_scene_kind() : VOXEL_SCENE_NONE;
	if (kind == VOXEL_SCENE_NONE) return;
	/* (VRAM, OAM and PAL read where the core keeps them: copying 96 KB a frame cost the 3DS a millisecond) */
	const uint8_t *vram = emu_memory(0x06000000u, 0x18000), *oam = emu_memory(0x07000000u, 0x400);
	const uint8_t *pal = emu_memory(0x05000000u, 0x400);
	if (!vram || !oam) return;
	emu_read_bytes(0x04000000u, st->io, sizeof st->io);
	GbaVideo video = { vram, oam, st->io, pal, kind == VOXEL_SCENE_BATTLE ? NULL : st->laid };
	if (video.laid) floor_sprites(oam, st->io, st->laid);
	if (kind == VOXEL_SCENE_FLAT && !emu_video_layer_shown(3)) snow_read(&video);
	int hud_rows = voxel_scene_hud_rows(kind);
	bool in_battle = kind == VOXEL_SCENE_BATTLE;
	if (in_battle) stereo_battle_read(&video, &st->battle);
	stereo_analyze(&video, hud_rows, &st->flat, st->sprites, &st->bodies, st->battle.on ? &st->battle.objects : NULL);
	if (st->flat.whole) st->battle.on = false;
	if (st->battle.on) {
#ifdef __3DS__
		uint16_t *bg_buf = present3ds_bg_buf();
		if (!bg_buf) st->battle.on = false;
		else if (stereo_battle_bg1(&video, &(StereoBg1Dst){ &st->bg1_hash, bg_buf, NULL })) st->bg1_dirty = true;
#else
		stereo_battle_bg1(&video, &(StereoBg1Dst){ &st->bg1_hash, NULL, st->bg1_abgr });
#endif
	}
	if (st->battle.on) {
		stereo_battle_patch(&video, st->sprites, &st->bodies, &st->battle, st->patch_abgr, st->bg2_under);
		stereo_battle_under(&video, &st->battle, st->sprites, st->bg2_under);
	}
	st->sky_bg = in_battle ? 1 : kind == VOXEL_SCENE_LAYER ? 3 : -1;
	st->kept = true;
}

/* A pixel's part (stereo.h's STEREO_MAP, ...) by the standing/banner sprites
 * and mGBA's tag on the core's picture (`tagged`, emu_video's) */
static uint8_t part_of(uint32_t tagged, int i) {
#ifndef __3DS__
	if (st->battle.on) return st->sprites[i];
#endif
	if (st->sprites[i]) return STEREO_SPRITE;
	return stereo_sky_tag(tagged, st->sky_bg) ? STEREO_SKY : STEREO_MAP;
}

/* The two eyes side by side, at 2x */
static void shot_save(const uint32_t *px, bool layered) {
	enum { SCALE = 2, W = STEREO_W * SCALE, H = STEREO_H * SCALE };
	uint32_t *eye = malloc(sizeof *eye * W * H);
	uint8_t *part = malloc(STEREO_N);
	SDL_Surface *out = SDL_CreateRGBSurfaceWithFormat(0, W * 2, H, 32, SDL_PIXELFORMAT_ABGR8888);
	if (eye && part && out) {
		const uint32_t *tags = layered ? emu_video() : NULL;
		if (layered)
			for (int i = 0; i < STEREO_N; ++i) part[i] = part_of(tags[i], i);
		StereoPicture pic = { px, part, &st->flat, &st->bodies, st->sky_bg >= 0 };
#ifndef __3DS__
		if (layered && st->battle.on) {
			for (int i = 0; i < STEREO_N; ++i)
				if ((px[i] ^ shot_base[i]) & 0xFFFFFFu) part[i] = STEREO_BANNER;
			StereoFloorSrc fs = { shot_base, tags, st->sprites, st->bg2_under, NULL, st->floor_abgr, NULL, STEREO_W, STEREO_FMT_ABGR8888 };
			stereo_battle_floor(&st->battle, &fs);
		}
		StereoBattlePicture bpic = { &pic, &st->battle, st->bg1_abgr, st->floor_abgr, st->patch_abgr, STEREO_BATTLE_PERSP };
#endif
		for (int side = 0; side < 2; ++side) {
			int e = side ? 1 : -1;
			if (!layered) {
				for (int y = 0; y < H; ++y)
					for (int x = 0; x < W; ++x) eye[y * W + x] = px[y / SCALE * STEREO_W + x / SCALE];
			}
#ifndef __3DS__
			else if (st->battle.on) stereo_battle_compose(&bpic, e, SEP_MOST, SCALE, eye);
#endif
			else stereo_compose(&pic, e, SEP_MOST, SCALE, eye);
			if (layered && st->flakes) stereo_snow_over(&st->snow, st->flakes, &st->flat, SCALE, eye);
			for (int y = 0; y < H; ++y) memcpy((uint8_t *)out->pixels + y * out->pitch + side * W * 4, &eye[y * W], W * 4);
		}
		printf("stereo: %s, %d of the HUD's sprites flat%s\n", SDL_SaveBMP(out, shot_path) ? SDL_GetError() : shot_path, st->flat.nrects,
			!layered ? " (flat)" : st->battle.on ? " (battle perspective)" : "");
	}
	if (out) SDL_FreeSurface(out);
	free(part);
	free(eye);
}

#ifdef __3DS__
/* Whether row `y` can differ in flat spans from row `y - 1` (cell row
 * boundary or a HUD sprite rect's top/bottom edge) */
static bool row_boundary(const StereoFlat *f, int y) {
	if (!y || !(y & 7)) return true;
	for (int r = 0; r < f->nrects; ++r)
		if (f->rect[r].y0 == y || f->rect[r].y1 == y) return true;
	return false;
}

static void fill_battle(Present3dsStereo *out, float sl, float sep) {
	out->battle_on = true;
	out->y_top = st->battle.y_top;
	out->y_bot = st->battle.y_bot;
	out->y_lip = st->battle.y_lip;
	out->persp = STEREO_BATTLE_PERSP * sl;
	out->floor_far = STEREO_BATTLE_FLOOR_FAR * sep;
	out->sky_first = stereo_shift(1, sep, stereo_battle_sky_depth(0));
	out->sky_last = stereo_shift(1, sep, stereo_battle_sky_depth(STEREO_H - 1));
	out->bg_hofs = st->battle.bg_hofs;
	out->bg_vofs = st->battle.bg_vofs;
	out->bg_fade = st->battle.bg_fade;
	out->bg_evy = st->battle.bg_evy;
	out->bg_dirty = st->bg1_dirty;
	st->bg1_dirty = false;
	_Static_assert(PRESENT3DS_BODIES >= STEREO_PLACES, "battle draw capacity");
	StereoBodyPlace pl[STEREO_PLACES];
	int nb = 0;
	stereo_battle_bodies(&st->bodies, &st->battle, out->persp, sep, pl, &nb);
	out->nbodies = nb < PRESENT3DS_BODIES ? nb : PRESENT3DS_BODIES;
	_Static_assert(STEREO_BANNER == PRESENT3DS_BATTLE_FLAT, "banner mark");
	out->owners = st->sprites;
	for (int b = 0; b < out->nbodies; ++b) {
		out->box[b][0] = pl[b].x0, out->box[b][1] = pl[b].y0, out->box[b][2] = pl[b].x1, out->box[b][3] = pl[b].y1;
		out->box_dst_x[b] = pl[b].dst_x;
		out->box_dst_y[b] = pl[b].dst_y;
		out->box_scale[b] = pl[b].scale;
		out->box_shift[b] = pl[b].shift;
		out->box_mark[b] = pl[b].mark;
	}
	out->patch_on = st->battle.patches > 0;
}

/* The three tiles share eight spare rows below the canvas. */
static void fill_snow(Present3dsStereo *out) {
	_Static_assert(STEREO_FLAKES <= PRESENT3DS_FLAKES, "snow positions");
	out->flakes = 0;
	if (!st->flakes) return;
	int stride;
	uint32_t *dst = present3ds_floor_buf(&stride);
	if (!dst || st->snow.tiles * 8 > stride) return;
	for (int t = 0; t < st->snow.tiles; ++t)
		for (int j = 0; j < 64; ++j) {
			uint8_t index = st->snow.pixels[t][j];
			uint32_t c = st->snow.colour[index];
			dst[(j >> 3) * stride + t * 8 + (j & 7)] = index ?
				(c & 255u) << 24 | (c & 0xFF00u) << 8 | (c >> 8 & 0xFF00u) | 255u : 0;
		}
	for (int i = 0; i < st->flakes; ++i) {
		const StereoFlake *f = &st->snow.flake[i];
		out->flake[i][0] = f->x;
		out->flake[i][1] = f->y;
		out->flake[i][2] = (int16_t)(8 * f->tile);
	}
	out->flakes = st->flakes;
}

/* The 3DS's present asks at each frame: each row's spans and shift */
static bool make(Present3dsStereo *out) {
	/* (a screen of menus flat: the picture as it is in both eyes) */
	if (!st || st->live != P.frame + 1 || st->flat.whole) {
		if (st) st->made_sep = 0;
		return false;
	}
	float sl = slider(), sep = SEP_MOST * sl;
	bool was_battle = out->battle_on;
	out->battle_on = false;
	out->bg_dirty = false;
	out->sky_on = st->sky_bg >= 0;
	fill_snow(out);
	if (st->battle.on) fill_battle(out, sl, sep);
	else {
		out->map_first = stereo_shift(1, sep, stereo_map_depth(0));
		out->map_last = stereo_shift(1, sep, stereo_map_depth(STEREO_H - 1));
		out->sky_first = stereo_shift(1, sep, stereo_sky_depth(0));
		out->sky_last = stereo_shift(1, sep, stereo_sky_depth(STEREO_H - 1));
		out->nbodies = st->bodies.n < PRESENT3DS_BODIES ? st->bodies.n : PRESENT3DS_BODIES;
		for (int b = 0; b < out->nbodies; ++b) {
			const StereoBox *box = &st->bodies.box[b];
			out->box[b][0] = box->x0, out->box[b][1] = box->y0, out->box[b][2] = box->x1, out->box[b][3] = box->y1;
			out->box_shift[b] = stereo_shift(1, sep, stereo_body_depth(box));
		}
	}
	/* (the spans the present keeps, precomputed into bands of identical rows) */
	if (was_battle == out->battle_on && !memcmp(&st->flat, &st->made_flat, sizeof st->flat) && st->made_sep > 0) return true;
	st->made_flat = st->flat;
	st->made_sep = sep;
	out->nbands = 0;
	for (int y = 0; y < STEREO_H; ++y) {
		if (y && !row_boundary(&st->flat, y)) { ++out->band[out->nbands - 1].rows; continue; }
		StereoRow r;
		stereo_row(&st->flat, y, &r);
		Present3dsRow pr;
		memset(&pr, 0, sizeof pr);
		pr.n = r.n;
		for (int i = 0; i < r.n; ++i) {
			pr.x[i] = r.x[i];
			pr.flat[i] = r.flat[i];
		}
		if (out->nbands > 0 && !memcmp(&out->band[out->nbands - 1].row, &pr, sizeof pr)) {
			++out->band[out->nbands - 1].rows;
		} else {
			out->band[out->nbands++] = (Present3dsBand){ (uint8_t)y, 1, pr };
		}
	}
	return true;
}

const uint8_t *stereo_scene_sprites(void) { return st && st->live == P.frame + 1 ? st->sprites : NULL; }

int stereo_scene_sky(void) { return st ? st->sky_bg : -1; }

bool stereo_scene_battle(void) { return stereo_scene_sprites() && st->battle.on; }

void stereo_scene_battle_floor(const uint32_t *px, const uint32_t *tags) {
	if (!stereo_scene_battle()) return;
	int stride = 0;
	uint32_t *dst = present3ds_floor_buf(&stride);
	if (!dst) return;
	uint32_t *patch_dst = dst + (size_t)(STEREO_BATTLE_PATCH_Y - 160) * (size_t)stride;
	StereoFloorSrc fs = { px, tags, st->sprites, st->bg2_under, st->patch_abgr, dst, patch_dst, stride, STEREO_FMT_RGBA8888 };
	stereo_battle_floor(&st->battle, &fs);
}
#endif

static bool (*devtools_open_query)(void);

void stereo_scene_devtools_query(bool (*open)(void)) { devtools_open_query = open; }

void (*stereo_shot_drawn)(void);

/* The held map still has a perfectly good depth mask. A screen that
 * replaces it must never inherit that mask, even on its first frame or
 * as ROUTE parts (issue #1217). Ask at draw time, without reading RAM. */
static bool screen_over(void) {
	int dx, dy;
	cinema_offset(&dx, &dy);
	return dx || dy || director_pick_shown() || director_fork_visible() || director_requests_shown() || director_duel_shown() || director_map_over() ||
		director_den_shown() || director_spar_shown() || director_lab_shown() || director_lab_loading() || director_scene_shown() ||
		cinema_busy() || jukebox_shown() || library_shown() ||
		forms_screen_shown() || looks_screen_shown() || options_shown() || (devtools_open_query && devtools_open_query()) || P.quit_prompt;
}

/* A shot includes the screens drawn over the core picture. */
static void shot_drawn(void) {
	SDL_Rect box = { P.core_x, P.core_y, STEREO_W, STEREO_H };
	uint32_t *px = malloc(STEREO_N * sizeof *px);
	if (!px) return;
	if (SDL_RenderReadPixels(P.renderer, &box, SDL_PIXELFORMAT_ABGR8888, px, STEREO_W * 4) == 0)
		shot_save(px, st->live == P.frame + 1 && !st->flat.whole);
	free(px);
}

void stereo_scene_frame(const uint32_t *picture) {
	if (slider() <= 0.0f) {
		if (st) st->live = 0;
		return;
	}
	if (!st) {
		/* (the first frame went by unread: the next is the first in 3D) */
		st = calloc(1, sizeof *st);
		if (!st) return;
		emu_after_frame(keep);
#ifdef __3DS__
		present3ds_stereo_from(make);
#endif
		return;
	}
	if ((long)P.frame == shot_at) {
		shot_base = picture;
		stereo_shot_drawn = shot_drawn;
	}
	st->live = st->kept && !st->flat.whole && !screen_over() ? P.frame + 1 : 0;
}
