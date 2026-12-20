/* A PET page can use finer strokes than the field underneath it. Copy
 * the completed field once, then keep drawing in order, at the same
 * logical coordinates. A frame without a page pays no copy or clear.
 * Use the sharp-fill target where it is already the right size. */
#include "platform.h"

static SDL_Texture *extra;
static int density;  /* 0 untried, -1 keep the native canvas until a relayout */

void platform_detail_reset(void) {
	if (extra) SDL_DestroyTexture(extra);
	extra = NULL;
	P.detail = NULL;
	P.density = 0;
	density = 0;
}

/* Aim for whole texels on a whole display. Cap the additional target
 * at one megapixel even on a tall phone with controls under the field. */
static int choose_scale(void) {
#if defined(__3DS__) || defined(__PSP__)
	return 0;
#else
	if (!P.canvas || P.w <= 0 || P.h <= 0) return 0;
	int n = P.scale;
	if (P.fill > 0) {
		float k = P.fill < P.fill_y ? P.fill : P.fill_y;
		if (k < 2) return 0;
		n = (int)k + 1;
	}
	if (n < 2) return 0;
	SDL_RendererInfo info;
	if (SDL_GetRendererInfo(P.renderer, &info) || (!P.headless && !(info.flags & SDL_RENDERER_ACCELERATED))) return 0;
	int k = n > 4 ? 4 : n;
	while (k >= 2 && ((int64_t)P.w * P.h * k * k > 1024 * 1024 || (!P.fill && n % k))) --k;
	if (k < 2 && (int64_t)P.w * P.h * 4 <= 1024 * 1024) k = 2;
	return k >= 2 ? k : 0;
#endif
}

void platform_detail_begin(void) {
	if (P.detail || density < 0 || P.blend || !P.canvas) return;
	SDL_Renderer *r = P.renderer;
	if (SDL_GetRenderTarget(r) != P.canvas || SDL_RenderIsClipEnabled(r)) return;
	if (!density) {
		density = choose_scale();
		if (!density) { density = -1; return; }
		int w = 0, h = 0;
		if (P.sharp) SDL_QueryTexture(P.sharp, NULL, NULL, &w, &h);
		if (w != P.w * density || h != P.h * density) {
			extra = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET, P.w * density, P.h * density);
			if (!extra) { density = -1; return; }
			SDL_SetTextureScaleMode(extra, SDL_ScaleModeNearest);
		}
	}
	SDL_Texture *t = extra ? extra : P.sharp;
	if (SDL_SetRenderTarget(r, t) < 0) { density = -1; return; }
	SDL_BlendMode mode;
	SDL_GetTextureBlendMode(P.canvas, &mode);
	SDL_SetTextureBlendMode(P.canvas, SDL_BLENDMODE_NONE);
	int ok = SDL_RenderCopy(r, P.canvas, NULL, NULL);
	SDL_SetTextureBlendMode(P.canvas, mode);
	if (ok < 0 || SDL_RenderSetScale(r, (float)density, (float)density) < 0) {
		SDL_SetRenderTarget(r, P.canvas);
		density = -1;
		return;
	}
	P.detail = t;
	P.density = density;
}

/* Native screenshots and the still under a loading notice stay at
 * logical size. Do not lose the screen-resolution picture on capture. */
void platform_detail_snapshot(void) {
	if (!P.detail) return;
	SDL_SetRenderTarget(P.renderer, P.canvas);
	SDL_SetTextureBlendMode(P.detail, SDL_BLENDMODE_NONE);
	SDL_RenderCopy(P.renderer, P.detail, NULL, NULL);
}
