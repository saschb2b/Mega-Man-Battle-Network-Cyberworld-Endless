/* platform_order.h */
#include "platform_order.h"

#include <stdio.h>

static Uint32 order;   /* the window's order with an alpha channel; 0: unknown */
static bool found;
static SDL_Texture *copy;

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
 * asking for one would make it) */
static void find(SDL_Renderer *r, SDL_Window *win, Uint32 canvas_format) {
	found = true;
	SDL_RendererInfo info;
	if (!win || SDL_GetRendererInfo(r, &info) != 0 || !(info.flags & SDL_RENDERER_SOFTWARE)) return;
	SDL_Surface *s = SDL_GetWindowSurface(win);
	order = s ? with_alpha(s->format->format) : 0;
	if (order == canvas_format) order = 0;
	if (order) printf("display: the canvas copied into the window's order, %s\n", SDL_GetPixelFormatName(order));
}

void platform_order_layout(SDL_Renderer *r, SDL_Window *win, Uint32 canvas_format, int w, int h) {
	if (!found) find(r, win, canvas_format);
	if (copy) SDL_DestroyTexture(copy);
	copy = NULL;
	if (!order) return;
	copy = SDL_CreateTexture(r, order, SDL_TEXTUREACCESS_TARGET, w, h);
	if (copy) SDL_SetTextureScaleMode(copy, SDL_ScaleModeNearest);
}

Uint32 platform_order_format(Uint32 canvas_format) { return copy ? order : canvas_format; }

bool platform_order_target(SDL_Renderer *r) { return copy && SDL_SetRenderTarget(r, copy) == 0; }

SDL_Texture *platform_order_copy(void) { return copy; }
