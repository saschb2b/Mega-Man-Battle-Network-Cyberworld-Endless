/* present_3ds.h. SDL's own 3DS present copied and turned every pixel of
 * the screen on the CPU, 13 ms of a frame; here the GPU's copy engine
 * moves the canvas into a texture and the GPU draws it (citro2d). */
#include "present_3ds.h"

#ifdef __3DS__
#include <stdlib.h>
#include <string.h>

#include <citro2d.h>

#include "display.h"
#include "platform.h"

/* (a part of the present timed for the frame log, where it is on: platform.h, frame_log_part) */
static uint64_t part_at;
static void part(const char *name) {
	if (!platform_frame_log) return;
	uint64_t now = SDL_GetPerformanceCounter();
	if (name) frame_log_part(name, now - part_at);
	part_at = now;
}

#define TEX 256   /* the texture's side, the canvas's rows 256 pixels apart */

static C3D_RenderTarget *top, *bottom;
static C3D_Tex tex, flakes_tex;
static Tex3DS_SubTexture sub;
static u32 *canvas_px;   /* cached RAM ARGB8888 surface drawn directly by SDL's software renderer */
static u32 *pixels[2];   /* double-buffered linear RGBA8888 memory for async GX_DisplayTransfer */
static int px_cur;
static bool px_flushed[2];
static SDL_Surface *surface;
static int cw, ch, cleared;
static int top_mode;     /* last flat-mode (fill|stretch|layered|three_d), -1 forces target clear */
/* the bottom screen's picture (issue #9): 320 x 240 in a 512 x 256 texture */
#define BOT_W 512
#define BOT_H 256
static C3D_Tex bot_tex;
static Tex3DS_SubTexture bot_sub;
static u32 *bot_pixels;
static bool bot_ready, bot_on, bot_new, bot_flushed, bot_busy;
static int bot_draws;   /* frames left to draw it in, both of the screen's buffers */
/* the 3D screen's right eye, and what says each frame's spans (docs/engine/stereo.md) */
static C3D_RenderTarget *right_eye;
static bool (*make_spans)(Present3dsStereo *out);
/* battle perspective mode's repeating 256x256 RGB565 moving background (128 KB VRAM) */
#define BG_SIDE 256
static C3D_Tex bg_tex;
static u16 *bg_pixels[2];
static int bg_cur;
static bool bg_ready;

SDL_Surface *present3ds_init(int w, int h) {
	if (w > TEX || h > TEX) return NULL;
	cw = w;
	ch = h;
	top_mode = -1;
	canvas_px = calloc((size_t)w * (size_t)h, 4);
	pixels[0] = linearAlloc(TEX * TEX * 4);
	pixels[1] = linearAlloc(TEX * TEX * 4);
	if (!canvas_px || !pixels[0] || !pixels[1]) return NULL;
	memset(pixels[0], 0, TEX * TEX * 4);
	memset(pixels[1], 0, TEX * TEX * 4);
	px_cur = 0;
	px_flushed[0] = px_flushed[1] = false;
	if (!C3D_Init(C3D_DEFAULT_CMDBUF_SIZE) || !C2D_Init(C2D_DEFAULT_MAX_OBJECTS)) return NULL;
	C2D_Prepare();
	/* (drawn in order: no depth to test or write, the targets having none) */
	C3D_DepthTest(false, GPU_ALWAYS, GPU_WRITE_COLOR);
	/* (SDL made the screens RGBA8, where citro2d's own targets write RGB8) */
	u32 out = GX_TRANSFER_FLIP_VERT(0) | GX_TRANSFER_OUT_TILED(0) | GX_TRANSFER_RAW_COPY(0) |
		GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8) | GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGBA8) |
		GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO);
	/* (no depth buffer: the picture is drawn in order, and one read and
	 * written at each pixel drawn took the GPU's time and the memory's) */
	top = C3D_RenderTargetCreate(GSP_SCREEN_WIDTH, GSP_SCREEN_HEIGHT_TOP, GPU_RB_RGBA8, -1);
	bottom = C3D_RenderTargetCreate(GSP_SCREEN_WIDTH, GSP_SCREEN_HEIGHT_BOTTOM, GPU_RB_RGBA8, -1);
	if (!top || !bottom) return NULL;
	C3D_RenderTargetSetOutput(top, GFX_TOP, GFX_LEFT, out);
	C3D_RenderTargetSetOutput(bottom, GFX_BOTTOM, GFX_LEFT, out);
	/* (the right eye's: its own target, shown where the screen is in 3D) */
	right_eye = C3D_RenderTargetCreate(GSP_SCREEN_WIDTH, GSP_SCREEN_HEIGHT_TOP, GPU_RB_RGBA8, -1);
	if (right_eye) C3D_RenderTargetSetOutput(right_eye, GFX_TOP, GFX_RIGHT, out);
	/* (in VRAM: the GPU reads it for each eye, up to three times in 3D, and
	 * read from the main memory it took the memory the GBA core and the
	 * main core work in: the frame log's GPU time doubled in a battle) */
	if (!C3D_TexInitVRAM(&tex, TEX, TEX, GPU_RGBA8)) return NULL;
	C3D_TexSetWrap(&tex, GPU_CLAMP_TO_EDGE, GPU_CLAMP_TO_EDGE);
	/* A nearest sampler over the same VRAM. A flake never picks up a
	 * neighbour's colour at the edge of a transparent tile. */
	flakes_tex = tex;
	C3D_TexSetFilter(&flakes_tex, GPU_NEAREST, GPU_NEAREST);
	/* (the canvas's first row is the texture's top as the copy leaves it:
	 * turned over by the copy, it drew upside down in the screen's foot) */
	sub = (Tex3DS_SubTexture){ (u16)w, (u16)h, 0.0f, 1.0f, (float)w / TEX, 1.0f - (float)h / TEX };
	/* (ARGB8888 directly in cached RAM: matches sprites and font, eliminating
	 * P.canvas and SDL's slow pixel-by-pixel BlitNtoN format conversion) */
	surface = SDL_CreateRGBSurfaceWithFormatFrom(canvas_px, w, h, 32, w * 4, SDL_PIXELFORMAT_ARGB8888);
	return surface;
}

uint32_t *present3ds_canvas(void) { return (uint32_t *)canvas_px; }

void *present3ds_bottom(int *pitch) {
	if (!bot_ready) {
		bot_ready = true;   /* (tried once) */
		bot_pixels = linearAlloc(BOT_W * BOT_H * 4);
		if (!bot_pixels || !C3D_TexInitVRAM(&bot_tex, BOT_W, BOT_H, GPU_RGBA8)) {
			if (bot_pixels) linearFree(bot_pixels);
			bot_pixels = NULL;
			return NULL;
		}
		memset(bot_pixels, 0, BOT_W * BOT_H * 4);
		C3D_TexSetWrap(&bot_tex, GPU_CLAMP_TO_EDGE, GPU_CLAMP_TO_EDGE);
		C3D_TexSetFilter(&bot_tex, GPU_NEAREST, GPU_NEAREST);
		bot_sub = (Tex3DS_SubTexture){ GSP_SCREEN_HEIGHT_BOTTOM, GSP_SCREEN_WIDTH, 0.0f, 1.0f,
			(float)GSP_SCREEN_HEIGHT_BOTTOM / BOT_W, 1.0f - (float)GSP_SCREEN_WIDTH / BOT_H };
	}
	/* (if last frame queued an async transfer of bot_pixels, wait before overwriting it) */
	if (bot_busy) { C3D_FrameSync(); bot_busy = false; }
	*pitch = BOT_W * 4;
	return bot_pixels;
}

void present3ds_bottom_show(bool on) {
	/* (black again: both of its buffers cleared once more) */
	if (bot_on && !on) cleared = 0;
	bot_on = on && bot_pixels;
	bot_new |= bot_on;
}

void present3ds_stereo_from(bool (*make)(Present3dsStereo *out)) { make_spans = make; }

float present3ds_slider(void) { return display_stereo() && right_eye ? osGet3DSliderState() : 0.0f; }

uint32_t *present3ds_floor_buf(int *stride) {
	if (stride) *stride = TEX;
	return pixels[px_cur] ? (uint32_t *)(pixels[px_cur] + 160 * TEX) : NULL;
}

uint16_t *present3ds_bg_buf(void) {
	if (!bg_ready) {
		bg_ready = true;
		bg_pixels[0] = linearAlloc(BG_SIDE * BG_SIDE * 2);
		bg_pixels[1] = linearAlloc(BG_SIDE * BG_SIDE * 2);
		if (!bg_pixels[0] || !bg_pixels[1] || !C3D_TexInitVRAM(&bg_tex, BG_SIDE, BG_SIDE, GPU_RGB565)) {
			for (int i = 0; i < 2; ++i) {
				if (bg_pixels[i]) linearFree(bg_pixels[i]);
				bg_pixels[i] = NULL;
			}
			return NULL;
		}
		memset(bg_pixels[0], 0, BG_SIDE * BG_SIDE * 2);
		memset(bg_pixels[1], 0, BG_SIDE * BG_SIDE * 2);
		C3D_TexSetWrap(&bg_tex, GPU_REPEAT, GPU_REPEAT);
		bg_cur = 0;
	}
	return bg_pixels[bg_cur];
}

/* Where the canvas's picture lies on the screen and at what scale */
typedef struct { float x0, y0, sx, s; } Place;

/* The canvas's columns a to b of its rows y to y + rows, at the canvas's
 * column `at`, `w` of its columns wide */
static int quads;   /* (the quads the eyes drew, for the frame log) */

static void span_draw(const Place *p, int a, int b, int y, int rows, float at, float w) {
	++quads;
	Tex3DS_SubTexture t = { (u16)(b - a), (u16)rows, (float)a / TEX, 1.0f - (float)y / TEX, (float)b / TEX, 1.0f - (float)(y + rows) / TEX };
	C2D_Image img = { &tex, &t };
	C2D_DrawImageAt(img, p->x0 + at * p->sx, p->y0 + (float)y * p->s, 0.5f, NULL, p->sx * w / (float)(b - a), p->s);
}

/* One column `col` sampled at its exact horizontal texel centre (so
 * GPU_LINEAR never bleeds an adjacent HUD border into the gap), drawn
 * `w` canvas columns wide at `at` */
static void edge_draw(const Place *p, int col, int y, int rows, float at, float w) {
	++quads;
	float u = ((float)col + 0.5f) / TEX;
	Tex3DS_SubTexture t = { 1, (u16)rows, u, 1.0f - (float)y / TEX, u, 1.0f - (float)(y + rows) / TEX };
	C2D_Image img = { &tex, &t };
	C2D_DrawImageAt(img, p->x0 + at * p->sx, p->y0 + (float)y * p->s, 0.5f, NULL, p->sx * w, p->s);
}

/* Whether a row is the world's whole */
static bool all_world(const Present3dsRow *r) { return r->n <= 1 && (!r->n || !r->flat[0]); }

enum { SPANS_WORLD, SPANS_GAPS, SPANS_FLAT };

/* A run of rows alike in their spans: world spans alone (leaving flat HUD
 * out of the sheared passes so it never ghosts beside itself), gap fills
 * on the side the shift uncovers (both beside flat spans and at the frame's
 * outer edges), or flat spans unshifted */
static void rows_draw(const Present3dsRow *r, const Place *p, int y, int rows, float wide, int mode) {
	for (int i = 0; i < r->n; ++i) {
		int a = r->x[i], b = i + 1 < r->n ? r->x[i + 1] : cw;
		if (b <= a) continue;
		if (mode == SPANS_FLAT) {
			if (r->flat[i]) span_draw(p, a, b, y, rows, (float)a, (float)(b - a));
			continue;
		}
		if (r->flat[i]) continue;
		if (mode == SPANS_WORLD) span_draw(p, a, b, y, rows, (float)a, (float)(b - a));
		else if (wide > 0) edge_draw(p, a, y, rows, (float)a - wide, wide);
		else if (wide < 0) edge_draw(p, b - 1, y, rows, (float)b, -wide);
	}
}

/* The rows' spans, precomputed into runs of identical rows in stereo_scene.c */
static void spans_draw(const Present3dsStereo *st, const Place *p, float first, int mode) {
	for (int i = 0; i < st->nbands; ++i) {
		const Present3dsBand *b = &st->band[i];
		if (mode == SPANS_FLAT && all_world(&b->row)) continue;
		float wide = mode == SPANS_GAPS
			? first * (float)(159 - b->y) / 159.0f + (first > 0 ? 0.5f : first < 0 ? -0.5f : 0.0f)
			: 0.0f;
		rows_draw(&b->row, p, b->y, b->rows, wide, mode);
	}
}

/* The view sheared so the canvas's first row moves `first` and its last `last` (the canvas's pixels) */
static void shear_to(const Place *p, float first, float last) {
	float slope = -(first - last) * p->sx / (159.0f * p->s);
	C2D_ViewReset();
	C2D_ViewTranslate(first * p->sx - slope * p->y0, 0.0f);
	C2D_ViewShear(slope, 0.0f);
}

/* A target cleared to black, as citro2d's own clear but its colour alone
 * (the targets have no depth buffer) */
static void target_clear(C3D_RenderTarget *t) {
	C2D_Flush();
	C3D_FrameSplit(0);
	C3D_RenderTargetClear(t, C3D_CLEAR_COLOR, 0, 0);
}

/* Only the pixels whose alpha passes `f` against `ref` drawn from here (citro2d's batch drawn first) */
static void alpha_test(bool on, GPU_TESTFUNC f, int ref) {
	C2D_Flush();
	C3D_AlphaTest(on, f, ref);
}

/* Perspective homography for the battle's 6x3 floor: keeps the front hinge
 * (y_bot) at depth 0 and full width, and tilts the back row (y_top) into the
 * screen with foreshortening 1/(1+k) and right-eye stereo shift floor_far/2. */
static void battle_floor_view(const Present3dsStereo *st, int eye, const Place *p) {
	float k = st->persp, y_top_s = p->y0 + (float)st->y_top * p->s, y_bot_s = p->y0 + (float)st->y_bot * p->s;
	float hs = y_bot_s - y_top_s;
	if (hs <= 1.0f) { C2D_ViewReset(); return; }
	float cx_s = p->x0 + 120.0f * p->sx;
	float d_back_s = 0.5f * (float)eye * st->floor_far * (1.0f + k) * p->sx;
	float ay = -k / hs, by = 1.0f + k * y_bot_s / hs;
	float sx_y = (cx_s * k + d_back_s) / hs, yt_y = (y_bot_s * k) / hs;
	C3D_Mtx m;
	Mtx_Zeros(&m);
	m.r[0].x = 1.0f;
	m.r[0].y = -sx_y;
	m.r[0].w = sx_y * y_bot_s;
	m.r[1].y = 1.0f - yt_y;
	m.r[1].w = yt_y * y_bot_s;
	m.r[2].y = 0.5f * ay;
	m.r[2].w = 0.5f * by;
	m.r[3].y = ay;
	m.r[3].w = by;
	C2D_ViewRestore(&m);
}

static void draw_tex_rows(int src_y, int rows, float dst_y, const Place *p) {
	if (rows <= 0) return;
	++quads;
	Tex3DS_SubTexture t = { (u16)cw, (u16)rows, 0.0f, 1.0f - (float)src_y / TEX, (float)cw / TEX, 1.0f - (float)(src_y + rows) / TEX };
	C2D_Image img = { &tex, &t };
	C2D_DrawImageAt(img, p->x0, p->y0 + dst_y * p->s, 0.5f, NULL, p->sx, p->s);
}

static void over_draw(const Place *p);

/* One eye of a battle in 3D perspective: repeating BG1 sky behind, tilted 6x3
 * floor from rows 160+ of tex, vertical front lip, projected upright bodies,
 * flat priority-0 banners, and flat HUD bands. */
static void eye_draw_battle(const Present3dsStereo *st, int eye, const Place *p) {
	float pad = 8.0f, u0 = ((float)st->bg_hofs - pad) / (float)BG_SIDE, v0 = 1.0f - (float)st->bg_vofs / (float)BG_SIDE;
	Tex3DS_SubTexture bg_sub = { (u16)(cw + 16), (u16)ch, u0, v0, u0 + (float)(cw + 16) / (float)BG_SIDE, v0 - (float)ch / (float)BG_SIDE };
	C2D_Image bg_img = { &bg_tex, &bg_sub };
	C2D_ImageTint tint, *use_tint = NULL;
	if (st->bg_fade >= 2 && st->bg_evy > 0) {
		C2D_PlainImageTint(&tint, st->bg_fade == 2 ? C2D_Color32(255, 255, 255, 255) : C2D_Color32(0, 0, 0, 255), (float)st->bg_evy / 16.0f);
		use_tint = &tint;
	}
	shear_to(p, (float)eye * st->sky_first, (float)eye * st->sky_last);
	++quads;
	C2D_DrawImageAt(bg_img, p->x0 - pad * p->sx, p->y0, 0.5f, use_tint, p->sx, p->s);
	int top_h = st->y_bot - st->y_top, lip_h = st->y_lip - st->y_bot;
	alpha_test(true, GPU_GREATER, 0x40);
	battle_floor_view(st, eye, p);
	draw_tex_rows(160, top_h, (float)st->y_top, p);
	C2D_ViewReset();
	draw_tex_rows(160 + top_h, lip_h, (float)st->y_bot, p);
	int cur_mode = -1;
	for (int b = 0; b < st->nbodies; ++b) {
		const int16_t *box = st->box[b];
		if (box[2] <= box[0] || box[3] <= box[1]) continue;
		int mode = st->box_parity[b] ? 1 : 0;
		if (mode != cur_mode) {
			alpha_test(true, mode ? GPU_GREATER : GPU_LESS, mode ? 0xC0 : 0x40);
			C2D_ViewReset();
			cur_mode = mode;
		}
		++quads;
		Tex3DS_SubTexture t = { (u16)(box[2] - box[0]), (u16)(box[3] - box[1]),
			(float)box[0] / TEX, 1.0f - (float)box[1] / TEX, (float)box[2] / TEX, 1.0f - (float)box[3] / TEX };
		C2D_Image img = { &tex, &t };
		float sc = st->box_scale[b];
		C2D_DrawImageAt(img, p->x0 + (st->box_dst_x[b] + (float)eye * st->box_shift[b]) * p->sx, p->y0 + st->box_dst_y[b] * p->s, 0.5f, NULL, p->sx * sc, p->s * sc);
	}
	if (st->patch_on && st->patch_w > 0 && st->patch_h > 0) {
		if (cur_mode != 1) { alpha_test(true, GPU_GREATER, 0xC0); C2D_ViewReset(); }
		++quads;
		Tex3DS_SubTexture t = { (u16)st->patch_w, (u16)st->patch_h,
			0.0f, 1.0f - 238.0f / TEX, (float)st->patch_w / TEX, 1.0f - (float)(238 + st->patch_h) / TEX };
		C2D_Image img = { &tex, &t };
		float sc = st->patch_scale;
		C2D_DrawImageAt(img, p->x0 + (st->patch_dst_x + (float)eye * st->patch_shift) * p->sx, p->y0 + st->patch_dst_y * p->s, 0.5f, NULL, p->sx * sc, p->s * sc);
	}
	if (st->nbanners > 0) {
		alpha_test(true, GPU_LESS, 0x40);
		C2D_ViewReset();
		for (int b = 0; b < st->nbanners; ++b) {
			const int16_t *box = st->banner[b];
			if (box[2] > box[0] && box[3] > box[1]) span_draw(p, box[0], box[2], box[1], box[3] - box[1], (float)box[0], (float)(box[2] - box[0]));
		}
	}
	/* (re-upload the view uniform before the flat pass: PICA200 hardware workaround) */
	alpha_test(false, GPU_ALWAYS, 0);
	C2D_ViewReset();
	spans_draw(st, p, 0.0f, SPANS_FLAT);
	over_draw(p);
}

/* Identical positions in both eyes, under the HUD. The bodies' alpha
 * test is still on, so the clear parts leave the world in depth. */
static void snow_draw(const Present3dsStereo *st, const Place *p) {
	for (int k = 0; k < st->flakes; ++k) {
		const int16_t *f = st->flake[k];
		Tex3DS_SubTexture t = { 8, 8, (float)f[2] / TEX, 1.0f - 160.0f / TEX,
			(float)(f[2] + 8) / TEX, 1.0f - 168.0f / TEX };
		C2D_Image img = { &flakes_tex, &t };
		C2D_DrawImageAt(img, p->x0 + f[0] * p->sx, p->y0 + f[1] * p->s, 0.5f, NULL, p->sx, p->s);
		++quads;
	}
}

/* One eye's picture, `eye` -1 the left, +1 the right: the moving
 * background at its depth (over world spans alone, first at the map's with
 * edge gap fills, then at its own), the map's gap fills and world spans
 * sheared by their rows' depth (GPU_LEQUAL / GPU_GREATER partition alpha
 * cleanly under GPU_LINEAR), each body upright at its depth, then the flat
 * HUD spans */
static void eye_draw(const Present3dsStereo *st, int eye, const Place *p) {
	if (st->battle_on && bg_pixels[0]) { eye_draw_battle(st, eye, p); return; }
	float first = (float)eye * st->map_first, last = (float)eye * st->map_last;
	if (st->sky_on) {
		alpha_test(true, GPU_LEQUAL, 0x40);
		shear_to(p, first, last);
		spans_draw(st, p, first, SPANS_GAPS);
		spans_draw(st, p, 0.0f, SPANS_WORLD);
		shear_to(p, (float)eye * st->sky_first, (float)eye * st->sky_last);
		spans_draw(st, p, 0.0f, SPANS_WORLD);
		alpha_test(true, GPU_GREATER, 0x40);
	}
	shear_to(p, first, last);
	spans_draw(st, p, first, SPANS_GAPS);
	spans_draw(st, p, 0.0f, SPANS_WORLD);
	alpha_test(true, GPU_GREATER, 0xC0);
	C2D_ViewReset();
	for (int b = 0; b < st->nbodies; ++b) {
		const int16_t *box = st->box[b];
		if (box[2] > box[0] && box[3] > box[1]) span_draw(p, box[0], box[2], box[1], box[3] - box[1], (float)box[0] + (float)eye * st->box_shift[b], (float)(box[2] - box[0]));
	}
	snow_draw(st, p);
	/* (re-upload the view uniform before the flat pass: on real PICA200
	 * hardware, toggling alpha test off right after a 3-body batch without
	 * a vertex-uniform write lets the flat HUD pass drop and expose the
	 * cleared target over HP, Layer label and chat boxes) */
	alpha_test(false, GPU_ALWAYS, 0);
	C2D_ViewReset();
	spans_draw(st, p, 0.0f, SPANS_FLAT);
}

/* The canvas drawn whole over what is there, its alpha the parts' marks
 * and no one's opacity (the default's blending, after) */
static void canvas_blend(bool replace) {
	C2D_Flush();
	if (replace) C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ONE, GPU_ZERO, GPU_ONE, GPU_ZERO);
	else C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_SRC_ALPHA, GPU_ONE_MINUS_SRC_ALPHA, GPU_SRC_ALPHA, GPU_ONE_MINUS_SRC_ALPHA);
}

/* The screen in 3D only while Options' 3D depth is on AND the slider is up
 * (at 0 the right eye is invisible, so skipping it halves GPU work) */
static bool spans_ready(Present3dsStereo *st, bool *three_d) {
	float s = display_stereo() && right_eye ? osGet3DSliderState() : 0.0f;
	*three_d = s > 0.0f;
	if (*three_d != gfxIs3D()) gfxSet3D(*three_d);
	return *three_d && make_spans && make_spans(st);
}

/* Clip an eye's draws to the game's screen rectangle in PICA200's rotated
 * framebuffer coords so shifted quads never bleed into the pillarboxes */
static void eye_scissor(const Place *p, bool on) {
	if (!on) { C3D_SetScissor(GPU_SCISSOR_DISABLE, 0, 0, 0, 0); return; }
	u32 x0 = (u32)(p->x0 > 0 ? p->x0 + 0.5f : 0.0f);
	u32 y0 = (u32)(p->y0 > 0 ? p->y0 + 0.5f : 0.0f);
	u32 x1 = (u32)(p->x0 + (float)cw * p->sx + 0.5f);
	u32 y1 = (u32)(p->y0 + (float)ch * p->s + 0.5f);
	if (x1 > GSP_SCREEN_HEIGHT_TOP) x1 = GSP_SCREEN_HEIGHT_TOP;
	if (y1 > GSP_SCREEN_WIDTH) y1 = GSP_SCREEN_WIDTH;
	C3D_SetScissor(GPU_SCISSOR_NORMAL, y0, x0, y1, x1);
}

/* ARGB8888 (0xAARRGGBB) in cached RAM to RGBA8888 (0xRRGGBBAA) in linear
 * memory: a single ARMv6K ror #24 per pixel instead of SDL's BlitNtoN */
static void canvas_upload(u32 *dst) {
	for (int y = 0; y < ch; ++y) {
		const u32 *s = canvas_px + y * cw;
		u32 *d = dst + y * TEX;
		int x = 0;
		for (; x + 4 <= cw; x += 4) {
			u32 c0 = s[x], c1 = s[x + 1], c2 = s[x + 2], c3 = s[x + 3];
			d[x] = c0 << 8 | c0 >> 24;
			d[x + 1] = c1 << 8 | c1 >> 24;
			d[x + 2] = c2 << 8 | c2 >> 24;
			d[x + 3] = c3 << 8 | c3 >> 24;
		}
		for (; x < cw; ++x) d[x] = s[x] << 8 | s[x] >> 24;
	}
}

/* What the engine drew over a battle in 3D (present_3ds.h's
 * PRESENT3DS_BATTLE_BODY): the canvas's 8x8 cells holding a pixel of an
 * alpha the battle's marks never have, drawn flat over its layers, and
 * those pixels marked as nothing to lift, so no body takes them along */
#define OVER_W (TEX / 8)
#define OVER_H (TEX / 8)
static uint8_t over[OVER_H][OVER_W];
static bool over_any;

static bool battle_mark(u32 a) { return a == 0x00u || a == 0x80u || a == PRESENT3DS_BATTLE_BODY; }

static void canvas_upload_battle(u32 *dst) {
	memset(over, 0, sizeof over);
	over_any = false;
	for (int y = 0; y < ch; ++y) {
		const u32 *s = canvas_px + y * cw;
		u32 *d = dst + y * TEX;
		uint8_t *cells = over[y >> 3];
		for (int x = 0; x < cw; ++x) {
			u32 c = s[x];
			if (battle_mark(c >> 24)) {
				d[x] = c << 8 | c >> 24;
				continue;
			}
			d[x] = c << 8 | 0x80u;
			cells[x >> 3] = 1;
			over_any = true;
		}
	}
}

/* ... drawn flat: each cell row's runs of marked cells a quad */
static void over_draw(const Place *p) {
	if (!over_any) return;
	for (int cy = 0; cy * 8 < ch; ++cy) {
		int rows = ch - cy * 8 < 8 ? ch - cy * 8 : 8;
		for (int cx = 0; cx * 8 < cw;) {
			if (!over[cy][cx]) { ++cx; continue; }
			int end = cx;
			while (end * 8 < cw && over[cy][end]) ++end;
			int a = cx * 8, b = end * 8 < cw ? end * 8 : cw;
			span_draw(p, a, b, cy * 8, rows, (float)a, (float)(b - a));
			cx = end;
		}
	}
}

/* Queue the canvas (and battle BG1 / bottom screen if updated) GX transfers
 * inside C3D_FrameBegin so citro3d appends them to the frame's command list
 * with no synchronous gspWaitForEvent stall */
static void queue_transfers(u32 *dst, u16 *bg_src) {
	const u32 flags = GX_TRANSFER_FLIP_VERT(0) | GX_TRANSFER_OUT_TILED(1) | GX_TRANSFER_RAW_COPY(0) |
		GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8) | GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGBA8) |
		GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO);
	C3D_SyncDisplayTransfer(dst, GX_BUFFER_DIM(TEX, TEX), (u32 *)tex.data, GX_BUFFER_DIM(TEX, TEX), flags);
	if (bg_src) {
		const u32 bg_flags = GX_TRANSFER_FLIP_VERT(0) | GX_TRANSFER_OUT_TILED(1) | GX_TRANSFER_RAW_COPY(0) |
			GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGB565) | GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB565) |
			GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO);
		C3D_SyncDisplayTransfer((u32 *)bg_src, GX_BUFFER_DIM(BG_SIDE, BG_SIDE), (u32 *)bg_tex.data, GX_BUFFER_DIM(BG_SIDE, BG_SIDE), bg_flags);
	}
	if (bot_on && bot_new) {
		C3D_SyncDisplayTransfer(bot_pixels, GX_BUFFER_DIM(BOT_W, BOT_H), (u32 *)bot_tex.data, GX_BUFFER_DIM(BOT_W, BOT_H), flags);
		bot_flushed = true;
		bot_new = false;
		bot_busy = true;
		bot_draws = 2;
	}
}

/* The bottom screen: a new picture, else black, in both of its buffers once */
static void bottom_draw(void) {
	if (bot_on && bot_draws > 0) {
		C2D_SceneBegin(bottom);
		canvas_blend(true);
		C2D_Image b = { &bot_tex, &bot_sub };
		C2D_DrawImageAt(b, 0, 0, 0.5f, NULL, 1.0f, 1.0f);
		canvas_blend(false);
		--bot_draws;
	} else if (!bot_on && cleared < 2) {
		target_clear(bottom);
		C2D_SceneBegin(bottom);
		++cleared;
	}
}

/* The top screen (left eye, plus right eye when 3D is active) */
static void top_draw(const Present3dsStereo *st, bool fill, bool stretch, bool layered, bool three_d) {
	float s = fill ? (float)GSP_SCREEN_WIDTH / (float)ch : 1.0f;
	float sx = stretch ? (float)GSP_SCREEN_HEIGHT_TOP / (float)cw : s;
	Place place = { ((float)GSP_SCREEN_HEIGHT_TOP - cw * sx) / 2, ((float)GSP_SCREEN_WIDTH - ch * s) / 2, sx, s };
	C2D_Image img = { &tex, &sub };
	int mode = (fill ? 1 : 0) | (stretch ? 2 : 0) | (layered ? 4 : 0) | (three_d ? 8 : 0);
	bool need_clear = layered || mode != top_mode;
	top_mode = mode;
	/* (each eye: the left's on the screen's own target, the right's on its other in 3D) */
	for (int eye = -1; eye <= (three_d ? 1 : -1); eye += 2) {
		C3D_RenderTarget *t = eye < 0 ? top : right_eye;
		if (need_clear) target_clear(t);
		C2D_SceneBegin(t);
		canvas_blend(true);
		if (layered) {
			eye_scissor(&place, true);
			eye_draw(st, eye, &place);
		} else {
			C2D_DrawImageAt(img, place.x0, place.y0, 0.5f, NULL, sx, s);
		}
		canvas_blend(false);
		if (layered) eye_scissor(&place, false);
	}
}

static u16 *flush_uploads(const Present3dsStereo *st, bool layered, u32 *dst) {
	bool first = !px_flushed[px_cur];
	u32 flush_rows = layered && st->battle_on ? (st->patch_on ? (u32)TEX : (u32)(160 + (st->y_lip - st->y_top))) : (u32)ch;
	if (layered && st->flakes) flush_rows = 168;
	if (flush_rows > TEX) flush_rows = TEX;
	GSPGPU_FlushDataCache(dst, first ? TEX * TEX * 4 : TEX * flush_rows * 4);
	px_flushed[px_cur] = true;
	u16 *bg_src = layered && st->battle_on && st->bg_dirty ? bg_pixels[bg_cur] : NULL;
	if (bg_src) GSPGPU_FlushDataCache(bg_src, BG_SIDE * BG_SIDE * 2);
	if (bot_on && bot_new) GSPGPU_FlushDataCache(bot_pixels, bot_flushed ? BOT_W * (u32)GSP_SCREEN_WIDTH * 4 : BOT_W * BOT_H * 4);
	return bg_src;
}

static void log_3d_counts(const Present3dsStereo *st) {
	static const char bodies_name[] = "3d bodies", quads_name[] = "3d quads", bg1_name[] = "3d bg1";
	frame_log_count(bodies_name, st->nbodies);
	frame_log_count(quads_name, quads);
	if (st->battle_on) frame_log_count(bg1_name, st->bg_dirty ? 1 : 0);
}

void present3ds_frame(bool fill, bool stretch, bool sync) {
	/* (none once the system asks the game to close: the HOME Menu has the
	 * GPU then, and waiting on it hung the console, a frame drawn after
	 * the close) */
	if (!surface || aptShouldClose()) return;
	static Present3dsStereo st;
	part(NULL);
	bool three_d, layered = spans_ready(&st, &three_d);
	part("3d spans");
	u32 *dst = pixels[px_cur];
	if (layered && st.battle_on) canvas_upload_battle(dst);
	else canvas_upload(dst);
	u16 *bg_src = flush_uploads(&st, layered, dst);
	part("canvas copy");
	/* (the GPU swaps the picture in at the screen's next refresh. With the
	 * GBA core on the main core, waiting for that refresh here cost a frame
	 * slower than one refresh a second; with the core on its own, since its
	 * wait for VBlank is halted, a frame takes less than a refresh, and the
	 * wait paces the frames evenly, where the main loop's clock alone had
	 * five to nine a second come early or late, issue #35) */
	C3D_FrameBegin(sync ? C3D_FRAME_SYNCDRAW : 0);
	part("frame wait");
	bot_busy = false;
	if (platform_frame_log) frame_log_gpu(C3D_GetDrawingTime());
	queue_transfers(dst, bg_src);
	px_cur ^= 1;
	if (bg_src) bg_cur ^= 1;
	GPU_TEXTURE_FILTER_PARAM f = fill ? GPU_LINEAR : GPU_NEAREST;
	C3D_TexSetFilter(&tex, f, f);
	if (bg_pixels[0]) {
		C3D_TexSetFilter(&bg_tex, f, f);
		if (bg_src) C3D_TexBind(0, &bg_tex);
	}
	/* (rebind so citro3d uploads any filter change and clears PICA200's texture
	 * cache after the GX transfer rewrote tex.data in VRAM) */
	C3D_TexBind(0, &tex);
	quads = 0;
	top_draw(&st, fill, stretch, layered, three_d);
	part(layered ? "eyes in 3d" : "eyes");
	if (layered && platform_frame_log) log_3d_counts(&st);
	bottom_draw();
	part("bottom screen");
	C3D_FrameEnd(0);
	part("frame end");
}

void present3ds_exit(void) {
	if (surface) SDL_FreeSurface(surface);
	surface = NULL;
	if (bg_pixels[0]) C3D_TexDelete(&bg_tex);
	for (int i = 0; i < 2; ++i) {
		if (bg_pixels[i]) linearFree(bg_pixels[i]);
		bg_pixels[i] = NULL;
	}
	bg_ready = false;
	if (bot_pixels) { C3D_TexDelete(&bot_tex); linearFree(bot_pixels); }
	bot_pixels = NULL;
	C3D_TexDelete(&tex);
	C2D_Fini();
	C3D_Fini();
	for (int i = 0; i < 2; ++i) {
		if (pixels[i]) linearFree(pixels[i]);
		pixels[i] = NULL;
	}
	free(canvas_px);
	canvas_px = NULL;
}
#endif
