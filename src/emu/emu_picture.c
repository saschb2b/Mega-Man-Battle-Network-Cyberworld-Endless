/* The core's picture on the canvas (emu.h's emu_picture_draw): BN6's frame
 * as emu_video has it, the town's hour and a liberation's dark panels on
 * its layers, then the GBA's screen (lcd_frame.h: mGBA's Color Correction
 * and Interframe Blending, which a frontend runs on the core's frame), at
 * the canvas's (x, y). scene_emu.c's draw puts the rest over it. */
#include "emu.h"

#include <string.h>

#include <SDL.h>

#include "chat_box.h"
#include "director.h"
#include "display.h"
#include "lcd_frame.h"
#include "online_visit.h"
#include "pet_menu.h"
#include "platform.h"
#ifdef __3DS__
#include "present_3ds.h"
#endif
#include "stereo.h"
#include "stereo_scene.h"
#include "voxel_scene.h"

/* The town's hour on its picture (docs/world/home/time-of-day.md): each colour
 * channel of the map's layers and of the sprites over it times the hour's
 * (in 256ths: afternoon a touch warm, evening orange, night a dim blue, the
 * story's first dawn cool still).
 * mGBA's top byte names a pixel's layer: a background's has 0x08 and its
 * index at bit 4 (BG0, the chat's text, kept), a sprite's none; with a chat
 * box open the sprites in its rows (its frame and face) keep theirs too. */
#define TINT_BOX_TOP 96
static uint32_t tinted(uint32_t c, int hour, bool box_row) {
	static const uint16_t by[TOWN_DAWN + 1][3] = { { 256, 256, 256 }, { 262, 246, 222 }, { 270, 196, 150 }, { 104, 124, 184 }, { 214, 176, 178 } };
	uint32_t flags = c >> 24;
	if ((flags & 0x08) ? (flags >> 4 & 3) == 0 : box_row) return c;
	uint32_t r = (c & 0xFF) * by[hour][0] >> 8, g = (c >> 8 & 0xFF) * by[hour][1] >> 8, b = (c >> 16 & 0xFF) * by[hour][2] >> 8;
	return (c & 0xFF000000u) | (b > 255 ? 255 : b) << 16 | (g > 255 ? 255 : g) << 8 | (r > 255 ? 255 : r);
}

/* The town's hour on colours of the world, as on its picture's (voxel
 * mode's, which draws the map itself) */
void emu_picture_tint_world(uint32_t *px, int n) {
	int hour = online_visit_away() ? 0 : director_town_tint(&(bool){ false });
	for (int i = 0; hour && i < n; ++i) px[i] = tinted(px[i] | 0x18000000u, hour, false) | 0xFF000000u;
}

/* (a pixel of row `y` at the hour and box of the picture being made) */
static int shade_hour;
static bool shade_box;
static uint32_t shade(uint32_t c, int y) { return tinted(c, shade_hour, shade_box && y >= TINT_BOX_TOP); }

static SDL_Texture *tex, *front;
/* on the 3DS in the canvas's order, so the copy onto it converts
 * nothing: mGBA's red and blue swapped here, where a computer's GPU
 * converts them */
#ifdef __3DS__
#define PICTURE_FORMAT SDL_PIXELFORMAT_ARGB8888
static bool as_canvas;   /* the kept frame is in that order already */
#else
#define PICTURE_FORMAT SDL_PIXELFORMAT_ABGR8888
#endif

void emu_picture_prepare(void) {
	pet_menu_label();
	stereo_scene_weather();
}

/* (a part of the picture timed for the frame log, and named while it runs: a read of the game in it that waits is told by it) */
#define PART(name, call) do { \
		uint64_t t0_ = frame_part_begin(); \
		const char *was_ = emu_draw_part; \
		emu_draw_part = name; \
		call; \
		emu_draw_part = was_; \
		frame_part_end(name, t0_); \
	} while (0)

#ifdef __3DS__
/* ABGR8888 (`src`) to ARGB8888 (`dst`), setting each pixel's 3D alpha where
 * `standing` is present; split by mode so the hot 2D path runs branch-free */
static void to_3ds_argb(const uint32_t *src, const uint32_t *tags, const uint8_t *standing, int sky_bg, bool battle, uint32_t *dst) {
	if (!standing) {
		for (int i = 0; i < EMU_W * EMU_H; i += 4) {
			uint32_t c0 = src[i], c1 = src[i + 1], c2 = src[i + 2], c3 = src[i + 3];
			dst[i] = 0xFF000000u | (c0 & 0xFF00u) | (c0 & 0xFFu) << 16 | (c0 >> 16 & 0xFFu);
			dst[i + 1] = 0xFF000000u | (c1 & 0xFF00u) | (c1 & 0xFFu) << 16 | (c1 >> 16 & 0xFFu);
			dst[i + 2] = 0xFF000000u | (c2 & 0xFF00u) | (c2 & 0xFFu) << 16 | (c2 >> 16 & 0xFFu);
			dst[i + 3] = 0xFF000000u | (c3 & 0xFF00u) | (c3 & 0xFFu) << 16 | (c3 >> 16 & 0xFFu);
		}
		return;
	}
	if (battle) {
		/* Mark the untouched canvas. The upload applies each body's
		 * mask after the engine has drawn the timers and controls. */
		for (int i = 0; i < EMU_W * EMU_H; ++i) {
			uint32_t c = src[i];
			dst[i] = PRESENT3DS_BATTLE_BASE << 24 | (c & 0xFF00u) | (c & 0xFFu) << 16 | (c >> 16 & 0xFFu);
		}
		return;
	}
	if (sky_bg >= 0) {
		for (int i = 0; i < EMU_W * EMU_H; ++i) {
			uint32_t c = src[i], a = standing[i] ? 0xFFu : stereo_sky_tag(tags[i], sky_bg) ? 0x00u : 0x80u;
			dst[i] = a << 24 | (c & 0xFF00u) | (c & 0xFFu) << 16 | (c >> 16 & 0xFFu);
		}
		return;
	}
	for (int i = 0; i < EMU_W * EMU_H; ++i) {
		uint32_t c = src[i], a = standing[i] ? 0xFFu : 0x80u;
		dst[i] = a << 24 | (c & 0xFF00u) | (c & 0xFFu) << 16 | (c >> 16 & 0xFFu);
	}
}
#endif

/* An area's game's embers or its dark, which lie over the world: over voxel
 * mode's once it is `made`, or it would lift them with whatever is there */
static void area_picture(uint32_t *px, const uint32_t *v, uint8_t *hud, bool made) {
	if (made == (display_voxel() && voxel_scene_kind() == VOXEL_SCENE_LAYER)) director_area_picture(px, v, hud);
}

void emu_picture_draw(int x, int y) {
	if (!tex) {
		tex = SDL_CreateTexture(P.renderer, PICTURE_FORMAT, SDL_TEXTUREACCESS_STREAMING, EMU_W, EMU_H);
		SDL_SetTextureScaleMode(tex, SDL_ScaleModeNearest);
		SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_NONE);
	}
	/* mGBA keeps layer flags in the top byte; GL renderers read it as alpha */
	uint32_t *px = platform_pixels();
	const uint32_t *v = emu_video();
	bool box = false;
	int hour = online_visit_away() ? 0 : director_town_tint(&box);
	/* (no hour to show, the net's every frame: the frame copied whole, not a pixel at a time asking the hour) */
	uint64_t tint_t = frame_part_begin();
	/* (the PET's menu of ours over the frame: its band's rows alone are the frame's, the rest the menu's to fill,
	 * pet_menu.h; nothing else edits the picture then, the board's, the way's and a Glitch layer's all on the map alone) */
	int rows = !online_visit_away() && pet_menu_covers() ? PET_MENU_BAND : EMU_H;
	shade_hour = hour;
	shade_box = box;
	if (!hour) memcpy(px, v, (size_t)rows * EMU_W * sizeof *px);
	else for (int i = 0; i < EMU_W * rows; ++i) px[i] = shade(v[i], i / EMU_W);
	/* (where the core names no layer, the chat box too got the hour's colours) */
	chat_box_find(v, hour && box);
	chat_box_keep(px, v);
	if (rows < EMU_H) pet_menu_under(v, hour ? shade : NULL);
	else if (!online_visit_away()) {
		director_house_tv(px);
		director_camp_picture(px, v);
		director_jack_in_picture(px);
		director_snow_steps(px, EMU_W, v);
		area_picture(px, v, NULL, false);
		director_echo_frame(px);
	}
	frame_part_end("picture: tint", tint_t);
	/* (a liberation's dark panels, docs/game/liberation/) */
	PART("picture: board", director_tint_board(px));
	/* (a Glitch layer's, docs/game/glitch-layer.md) */
	PART("picture: glitch", director_glitch_frame(px));
	PART("picture: radio", director_radio_frame(px));
	/* (the PET's start menu of ours, BN6's own menu laid out again, docs/game/pet-menu.md; not in the Net Square, whose PET is BN6's) */
	if (!online_visit_away()) PART("picture: pet menu", pet_menu_frame(px));
	/* (each picture the core made blended once, as a frontend blends each
	 * frame it is given; the game paused, the last one's frame again) */
	static uint32_t seen;
	uint32_t made = emu_pictures();
	PART("picture: lcd", lcd_frame(px, EMU_W * EMU_H, made != seen));
	seen = made;
#ifdef __3DS__
	uint32_t *out = x == 0 && y == 0 ? present3ds_canvas() : NULL;
	PART("picture: 3d", stereo_scene_frame(px));
	bool battle_3d = stereo_scene_battle();
	if (battle_3d) stereo_scene_battle_floor(px, v);
	to_3ds_argb(px, v, stereo_scene_sprites(), stereo_scene_sky(), battle_3d, out ? out : px);
	as_canvas = !out;
	if (out) return;
#elif defined(__PSP__)
	/* The PSP displays the canvas alone. Drop the unused 3D buffers. */
	for (int i = 0; i < EMU_W * EMU_H; ++i) px[i] |= 0xFF000000u;
#else
	static uint8_t hud[EMU_W * EMU_H];
	bool voxel = voxel_scene_frame(px, hud);
	area_picture(px, v, voxel ? hud : NULL, true);
	for (int i = 0; i < EMU_W * EMU_H; ++i) px[i] = voxel && !hud[i] ? 0 : px[i] | 0xFF000000u;
	/* (the 3DS's 3D depth, stereo_scene.h: the frame's rows in depth at its present) */
	PART("picture: 3d", stereo_scene_frame(px));
#endif
	SDL_Rect dst = { x, y, EMU_W, EMU_H };
	PART("picture: onto the canvas", SDL_UpdateTexture(tex, NULL, px, EMU_W * 4); SDL_RenderCopy(P.renderer, tex, NULL, &dst));
}

/* (a kept pixel of the frame as the canvas takes it, opaque: a standing
 * sprite's depth on the 3DS; clear where voxel mode drew the floor) */
static uint32_t front_pixel(uint32_t c) {
#ifdef __3DS__
	if (!as_canvas) c = (c & 0xFF00u) | (c & 0xFFu) << 16 | (c >> 16 & 0xFFu);
	return c | 0xFF000000u;
#else
	return c;
#endif
}

void emu_picture_front(int x, int y, const SDL_Rect *box, const uint8_t *mask) {
	enum { MOST = 64 };
	static uint32_t cut[MOST * MOST];
	const SDL_Rect all = { 0, 0, EMU_W, EMU_H };
	SDL_Rect b;
	if (!SDL_IntersectRect(box, &all, &b) || b.w > MOST || b.h > MOST) return;
	if (!front) {
		front = SDL_CreateTexture(P.renderer, PICTURE_FORMAT, SDL_TEXTUREACCESS_STREAMING, MOST, MOST);
		SDL_SetTextureScaleMode(front, SDL_ScaleModeNearest);
		SDL_SetTextureBlendMode(front, SDL_BLENDMODE_BLEND);
	}
	const uint32_t *px = platform_pixels();
	for (int j = 0; j < b.h; ++j)
		for (int i = 0; i < b.w; ++i) {
			int at = (b.y + j) * EMU_W + b.x + i;
			cut[j * b.w + i] = mask[at] ? front_pixel(px[at]) : 0;
		}
	SDL_Rect src = { 0, 0, b.w, b.h }, dst = { x + b.x, y + b.y, b.w, b.h };
	SDL_UpdateTexture(front, &src, cut, b.w * 4);
	SDL_RenderCopy(P.renderer, front, &src, &dst);
}
