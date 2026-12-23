/* platform_window.h */
#include "platform_window.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef CW_DESKTOP
#include "app_icon.h"
#endif
#include "display.h"
#include "platform_paint.h"

void platform_window_icon(SDL_Window *win) {
#ifdef CW_DESKTOP
	/* (SDL takes the pixels as void *, and only reads them) */
	union { const void *c; void *v; } pixels = { app_icon_rgba };
	SDL_Surface *icon = SDL_CreateRGBSurfaceWithFormatFrom(pixels.v, APP_ICON_SIZE, APP_ICON_SIZE, 32,
		APP_ICON_SIZE * 4, SDL_PIXELFORMAT_RGBA32);
	if (icon) { SDL_SetWindowIcon(win, icon); SDL_FreeSurface(icon); }
#else
	(void)win;
#endif
}

static int refresh = -1;   /* (-1: to be asked) */

void platform_refresh_forget(void) { refresh = -1; }

int platform_refresh(void) {
	if (refresh >= 0) return refresh;
	refresh = 0;
#ifndef __EMSCRIPTEN__   /* (a page is not told its screen's) */
	SDL_DisplayMode m;
	int at = P.window ? SDL_GetWindowDisplayIndex(P.window) : -1;
	if (at >= 0 && SDL_GetCurrentDisplayMode(at, &m) == 0 && m.refresh_rate > 0) refresh = m.refresh_rate;
	static int said = -1;
	if (said != refresh && !P.headless) printf("display: %d Hz\n", refresh);
	said = refresh;
#endif
	return refresh;
}

static Uint32 order;   /* the window's pixel order, with its alpha; 0: a GPU's, or none of ours */
static int alpha;      /* ... that channel's place in it */
static SDL_Texture *copy;
static uint32_t *pixels;

/* (the 32-bit orders a window surface comes in, each with its alpha: the
 * canvas's own is clear where a picture under it shows; 0 another) */
static Uint32 with_alpha(Uint32 f) {
	switch (f) {
	case SDL_PIXELFORMAT_RGB888: return SDL_PIXELFORMAT_ARGB8888;
	case SDL_PIXELFORMAT_BGR888: return SDL_PIXELFORMAT_ABGR8888;
	case SDL_PIXELFORMAT_RGBX8888: return SDL_PIXELFORMAT_RGBA8888;
	case SDL_PIXELFORMAT_BGRX8888: return SDL_PIXELFORMAT_BGRA8888;
	case SDL_PIXELFORMAT_ARGB8888: case SDL_PIXELFORMAT_ABGR8888:
	case SDL_PIXELFORMAT_RGBA8888: case SDL_PIXELFORMAT_BGRA8888: return f;
	default: return 0;
	}
}

/* (a software renderer's window surface: a GPU's renderer has none, and
 * asking for one would make it; nor has the 3DS's, which draws into memory
 * its GPU reads, present_3ds.c) */
static void find(void) {
#ifndef __3DS__
	SDL_RendererInfo info;
	if (SDL_GetRendererInfo(P.renderer, &info) != 0 || !(info.flags & SDL_RENDERER_SOFTWARE)) return;
	SDL_Surface *s = SDL_GetWindowSurface(P.window);
	order = s ? with_alpha(s->format->format) : 0;
	alpha = order == SDL_PIXELFORMAT_ARGB8888 || order == SDL_PIXELFORMAT_ABGR8888 ? 24 : 0;
	if (order && !P.headless) printf("display: no GPU, the canvas painted into the window's %s\n", SDL_GetPixelFormatName(s->format->format));
#endif
}

void platform_window_layout(void) {
	static bool found;
	if (!found) find();
	found = true;
	if (copy) SDL_DestroyTexture(copy);
	free(pixels);
	copy = NULL;
	pixels = NULL;
	if (!order) return;
	pixels = malloc((size_t)P.w * (size_t)P.h * sizeof *pixels);
	if (pixels) copy = SDL_CreateTexture(P.renderer, order, SDL_TEXTUREACCESS_TARGET, P.w, P.h);
}

bool platform_window_target(void) { return copy && SDL_SetRenderTarget(P.renderer, copy) == 0; }

/* lcd3x's factors for the canvas over `dst`, kept until either changes */
static const PaintGrid *grid_over(const SDL_Rect *dst, const SDL_PixelFormat *f) {
	static uint32_t *columns;
	static uint8_t *rows;
	static PaintGrid grid;
	static int made[4];
	const int now[4] = { dst->w, dst->h, P.w, P.h };
	if (grid.rows && !memcmp(made, now, sizeof made)) return &grid;
	free(columns);
	free(rows);
	columns = malloc((size_t)dst->w * sizeof *columns);
	rows = malloc((size_t)dst->h);
	grid = (PaintGrid){ columns, rows };
	if (!columns || !rows) { grid.rows = NULL; return NULL; }
	lcd_grid_factors(f, dst, P.w, P.h, columns, rows);
	memcpy(made, now, sizeof made);
	return &grid;
}

/* The picture under the canvas (platform.h) as a layer, its pixels in the
 * window's order */
static bool layer_under(const PlatformPicture *p, PaintLayer *out) {
	static uint32_t *turned;
	static int room;
	/* (nearest at a whole scale, else smooth: as platform.c draws it) */
	int smooth = p->at.w % p->w != 0, n = p->w * p->h;
	*out = (PaintLayer){ p->px, p->w, p->h, p->at.x, p->at.y, p->at.w, p->at.h, smooth, smooth };
	if (order == SDL_PIXELFORMAT_ABGR8888) return true;
	if (n > room) {
		free(turned);
		turned = malloc((size_t)n * sizeof *turned);
		room = turned ? n : 0;
	}
	out->px = turned;
	return turned && SDL_ConvertPixels(p->w, p->h, SDL_PIXELFORMAT_ABGR8888, p->px, p->w * 4, order, turned, p->w * 4) == 0;
}

void platform_window_paint(const SDL_Rect *dst, const PlatformPicture *under, bool grid) {
	SDL_SetRenderTarget(P.renderer, copy);
	int read = SDL_RenderReadPixels(P.renderer, NULL, order, pixels, P.w * 4);
	SDL_SetRenderTarget(P.renderer, NULL);
	SDL_Surface *s = SDL_GetWindowSurface(P.window);
	if (read != 0 || !s || with_alpha(s->format->format) != order || SDL_LockSurface(s) != 0) return;
	const PaintWindow win = { s->pixels, s->pitch / 4, s->w, s->h, alpha };
	/* (filling the screen: smoothed down from the whole scale P.sharp has) */
	const PaintLayer canvas = { pixels, P.w, P.h, dst->x, dst->y, dst->w, dst->h, P.fill > 0 ? (int)P.fill + 1 : 0, P.fill > 0 ? (int)P.fill_y + 1 : 0 };
	PaintLayer low;
	platform_paint(&win, under && layer_under(under, &low) ? &low : NULL, &canvas, grid ? grid_over(dst, s->format) : NULL);
	SDL_UnlockSurface(s);
}
