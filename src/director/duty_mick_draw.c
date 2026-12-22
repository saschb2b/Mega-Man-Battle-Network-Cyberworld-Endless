/* The corner as the player sees it (duty_mick.h): a stretch of the
 * Graveyard's floor under the night, one pool of light from MegaMan's
 * lamp, and eyes. What stands there covers whoever is behind it. */
#include "duty_mick.h"

#include <stdlib.h>
#include <string.h>

#include "area_src.h"
#include "bn6_expression.h"
#include "cafe_game.h"
#include "duty_mick_draw.h"
#include "gfx.h"
#include "pet_look.h"
#include "platform.h"
#include "text.h"

/* A corner of the Graveyard's biggest plate */
enum { GRAVE_GROUP = 0x96, GRAVE_MAP = 1, GRAVE_X = 720, GRAVE_Y = 604 };
enum { FRONT = 150, HAND = 134, MEGA_X = 120, MICK_X = 94 };

/* ---- the floor ---- */

static struct { SDL_Texture *texture; int lost; unsigned generation; bool tried; } F;

void mick_draw_shut(void) {
	if (F.texture && F.lost == P.textures_lost) SDL_DestroyTexture(F.texture);
	F = (__typeof__(F)){ 0 };
}

static void floor_make(void) {
	static uint32_t px[240 * 160];
	AreaSrc a = { 0 };
	F.tried = true;
	F.lost = P.textures_lost;
	F.generation = lcd_canvas_gen();
	if (!area_src_load(GRAVE_GROUP, GRAVE_MAP, &a)) return;
	for (int y = 0; y < 160; ++y)
		for (int x = 0; x < 240; ++x) {
			uint32_t c = area_src_px(&a, (size_t)((GRAVE_Y + y) * 8 * a.tw + GRAVE_X + x));
			px[y * 240 + x] = c ? c : 0xFF141A3Cu + (uint32_t)(y / 6) * 0x000103u;
		}
	area_src_free(&a);
	lcd_canvas_pixels(px, 240 * 160);
	F.texture = SDL_CreateTexture(P.renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, 240, 160);
	if (F.texture) SDL_UpdateTexture(F.texture, NULL, px, 240 * 4);
}

static void ground(int x, int y) {
	if (F.tried && (F.lost != P.textures_lost || F.generation != lcd_canvas_gen())) mick_draw_shut();
	if (!F.tried) floor_make();
	SDL_Rect dst = { x, y, 240, 160 };
	if (F.texture) SDL_RenderCopy(P.renderer, F.texture, NULL, &dst);
	else fill_rect(x, y, 240, 160, LOOK_NAVY);
}

/* ---- the night ---- */

static int wide(int r, int v) {
	/* half the width of an oval `r` across, two thirds as high, `v` rows off its middle */
	int h = r * 2 / 3, q = h * h - v * v;
	if (q <= 0) return 0;
	int w = 0;
	while ((w + 1) * (w + 1) <= q * 9 / 4) ++w;
	return w;
}

int mick_pool(const MickRoom *m) {
	int left = MICK_LENGTH - m->tick;
	if (left >= 1200) return MICK_POOL;
	return left < 0 ? 0 : 20 + 8 * left / 1200;
}

typedef struct { SDL_Rect r[340]; int n; } Rows;
static void row(Rows *q, int x, int y, int w) {
	if (w > 0 && q->n < (int)(sizeof q->r / sizeof *q->r)) q->r[q->n++] = (SDL_Rect){ x, y, w, 1 };
}

/* The dark over everything, in three steps down to the light */
static void night(const MickRoom *m, int x, int y, int alpha) {
	static Rows dark, dusk, dim;
	int r = mick_pool(m), lx = m->x / MICK_PX, ly = m->y / MICK_PX;
	dark.n = dusk.n = dim.n = 0;
	int top = ly - (r + 9) * 2 / 3, foot = ly + (r + 9) * 2 / 3;
	if (r <= 0) top = foot = 0;
	if (top > 0) dark.r[dark.n++] = (SDL_Rect){ x, y, 240, top };
	if (foot < 160) dark.r[dark.n++] = (SDL_Rect){ x, y + foot, 240, 160 - foot };
	for (int v = top < 0 ? 0 : top; v < foot && v < 160; ++v) {
		int a = wide(r + 9, v - ly), b = wide(r + 4, v - ly), c = wide(r, v - ly);
		row(&dark, x, y + v, lx - a);
		row(&dark, x + lx + a, y + v, 240 - lx - a);
		row(&dusk, x + lx - a, y + v, a - b);
		row(&dusk, x + lx + b, y + v, a - b);
		row(&dim, x + lx - b, y + v, b - c);
		row(&dim, x + lx + c, y + v, b - c);
	}
	fill_rects(dark.r, dark.n, rgba(6, 10, 48, alpha));
	fill_rects(dusk.r, dusk.n, rgba(6, 10, 48, alpha * 5 / 8));
	fill_rects(dim.r, dim.n, rgba(6, 10, 48, alpha * 5 / 16));
}

/* From his hand to the pool, and the pool's own warmth */
static void beam(const MickRoom *m, int x, int y) {
	static Rows q;
	int r = mick_pool(m), lx = m->x / MICK_PX, ly = m->y / MICK_PX;
	q.n = 0;
	if (r <= 0) return;
	for (int v = -r; v <= r; ++v) {
		int w = wide(r, v);
		row(&q, x + lx - w, y + ly + v, 2 * w);
	}
	fill_rects(q.r, q.n, rgba(255, 224, 140, 34));
	q.n = 0;
	int span = HAND - ly;
	for (int v = 1; span > 0 && v < span; ++v) {
		int c = lx + (MEGA_X - lx) * v / span, w = r * (span - v) / span, in = wide(r, v);
		int left = c - w, right = c + w;
		if (in) {
			row(&q, x + left, y + ly + v, lx - in - left);
			row(&q, x + lx + in, y + ly + v, right - lx - in);
		} else row(&q, x + left, y + ly + v, right - left);
	}
	fill_rects(q.r, q.n, rgba(255, 224, 140, 24));
}

/* ---- the people ---- */

int mick_colour(const MickShy *s) {
	static const uint8_t bank[] = { 4, 6, 0, 2 };
	return SPRITE_PAL_GROUP + bank[s->colour % 4];
}

void mick_navi(int face, int pal, int pose, int frame, int x, int y) {
	Sprite *s = sprite_get(SPR_NPC, face);
	int n = s ? sprite_frame_count(s, pose) : 0;
	if (n) sprite_draw_frame(s, pose, frame % n, x, y, false, pal, FX_NO_SHADOW);
}

static int face_of(const MickShy *s) { return s->way == WAY_HEEL ? FACE_HEEL : s->way == WAY_PHOTO || s->way == WAY_SINGER ? FACE_TECH : FACE_NAVI; }

static void walker(const MickShy *s, int x, int y) {
	int u = x + s->x / MICK_PX, v = y + s->y / MICK_PX, jump = 0, pose = 8 + s->face, frame = s->step / (5 * MICK_PX);
	if (s->doing == SHY_RUNNING && s->age < 14) { jump = s->age * (14 - s->age) / 4; pose = 4; }
	if (s->doing == SHY_SAFE) { pose = 4; jump = cafe_cheer(s->age); }
	if (s->doing == SHY_SEATED) pose = 4;
	cafe_blob(u, v);
	mick_navi(face_of(s), mick_colour(s), pose, frame, u, v - jump);
}

/* Somebody behind something: how high over it and how far beside it they
 * dare, by what they feel */
static void hider(const MickRoom *m, const MickShy *s, int x, int y) {
	const MickPoint at = m->spot[s->spot].at;
	int top = mick_thing_top(m->spot[s->spot].thing), up = 0, out = 0;
	bool look = s->left && s->clue == CLUE_EYES;
	if (look) up = 10;
	if (s->nerve > MICK_PEEK) up = SDL_min((s->nerve - MICK_PEEK) / 12, 12);
	if (s->nerve > MICK_TOE) out = (s->nerve - MICK_TOE) * 18 / (MICK_NERVE - MICK_TOE);
	if (s->left && s->clue == CLUE_TOE) out = 7;
	if (!up && !out) return;
	int feet = y + at.y - 9, sink = out > 4 || top + up > 40 ? 0 : 40 - (top + up);
	int pose = s->nerve > MICK_TOE ? 8 + (s->side > 0 ? 2 : 6) : 4;
	if (s->nerve > MICK_LOOK && s->nerve <= MICK_TOE) pose = (s->nerve - MICK_LOOK) / 80 == 0 ? 5 : (s->nerve - MICK_LOOK) / 80 == 1 ? 3 : 4;
	SDL_Rect clip = { x, y, 240, at.y - 3 };
	if (!out) cafe_clip(&clip);
	mick_navi(face_of(s), mick_colour(s), pose, out / 5, x + at.x + s->side * out, feet + sink);
	cafe_clip(NULL);
}

static void somebody(const MickRoom *m, const MickShy *s, int x, int y) {
	if (s->doing == SHY_HIDING && s->spot < MICK_SPOTS) hider(m, s, x, y);
	else walker(s, x, y);
}

/* ---- eyes ---- */

enum { SHUT, THIN, ROUND, BIG };
static void eyes(int x, int y, int how, int px, int py) {
	for (int i = -1; i <= 1; i += 2) {
		int u = x + (i < 0 ? -5 : 1);
		if (how == SHUT) {
			fill_rect(u, y, 4, 1, LOOK_METAL_LO);
			fill_rect(i < 0 ? u + 2 : u, y - 1, 2, 1, LOOK_METAL_LO);
		} else if (how == THIN) {
			fill_rect(u, y - 1, 4, 2, LOOK_TEXT);
			fill_rect(u + 1 + px, y - 1, 2, 2, LOOK_EXIT);
		} else {
			int h = how == BIG ? 6 : 4;
			fill_rect(u, y - h / 2 + 1, 4, h - 2, LOOK_TEXT);
			fill_rect(u + 1, y - h / 2, 2, h, LOOK_TEXT);
			fill_rect(u + 1 + px, y - 1 + py, 2, how == BIG ? 3 : 2, LOOK_EXIT);
		}
	}
}

static void glance(const MickRoom *m, const MickShy *s, int x, int y) {
	if (s->doing > SHY_RUNNING) return;
	int u = s->x / MICK_PX, v = s->y / MICK_PX - 22, how = ROUND;
	int px = m->x > s->x + 20 * MICK_PX ? 1 : m->x < s->x - 20 * MICK_PX ? -1 : 0, py = m->y / MICK_PX > v + 34 ? 1 : 0;
	if (s->doing == SHY_RUNNING) { eyes(x + u, y + v - (s->age < 14 ? s->age * (14 - s->age) / 4 : s->age / 4 % 2), BIG, 0, 0); return; }
	bool look = s->left && s->clue == CLUE_EYES;
	if (s->spot < MICK_SPOTS) {
		int top = mick_thing_top(m->spot[s->spot].thing), out = s->nerve > MICK_TOE ? (s->nerve - MICK_TOE) * 18 / (MICK_NERVE - MICK_TOE) : 0;
		v = m->spot[s->spot].at.y - top - 3;
		if (out > 4) { v = s->y / MICK_PX - 22; u += s->side * out; }
	}
	if (s->wince) how = SHUT;
	else if (s->nerve > MICK_LOOK) how = BIG;
	else if (s->nerve > MICK_PEEK) how = ROUND;
	else if (s->nerve > 90) how = THIN;
	else if (look) { if (s->left % 34 < 5) return; how = ROUND; }
	else return;
	if (s->nerve > MICK_LOOK && s->nerve < MICK_TOE) px = (s->nerve - MICK_LOOK) / 80 == 0 ? -1 : (s->nerve - MICK_LOOK) / 80 == 1 ? 1 : px;
	eyes(x + u, y + v, how, px, py);
}

/* ---- everything, back to front ---- */

enum { A_THING, A_SHY, A_SIGN, A_MEGA, A_MICK };
typedef struct { int feet, what, i; } Actor;

static int cast(const MickRoom *m, Actor *a) {
	int n = 0;
	for (int k = 0; k < MICK_SPOTS; ++k) a[n++] = (Actor){ m->spot[k].at.y * 4, A_THING, k };
	for (int i = 0; i < m->people; ++i) {
		const MickShy *s = &m->shy[i];
		bool behind = s->doing == SHY_HIDING && s->spot < MICK_SPOTS;
		a[n++] = (Actor){ behind ? m->spot[s->spot].at.y * 4 - 1 : s->y * 4 / MICK_PX, A_SHY, i };
	}
	a[n++] = (Actor){ FRONT * 4, A_MEGA, 0 };
	a[n++] = (Actor){ FRONT * 4 - 1, A_MICK, 0 };
	for (int i = 1; i < n; ++i) {
		Actor t = a[i];
		int j = i;
		for (; j && a[j - 1].feet > t.feet; --j) a[j] = a[j - 1];
		a[j] = t;
	}
	return n;
}

void mick_draw(int x, int y) {
	const MickRoom *m = mick_room();
	Actor a[24];
	int n = cast(m, a), aim = m->x / MICK_PX - MEGA_X;
	ground(x, y);
	for (int i = 0; i < n; ++i) {
		if (a[i].what == A_THING) {
			const MickPoint at = m->spot[a[i].i].at;
			mick_thing(m->spot[a[i].i].thing, x + at.x, y + at.y, m->tick);
		} else if (a[i].what == A_SHY) somebody(m, &m->shy[a[i].i], x, y);
		else if (a[i].what == A_MEGA) cafe_actor(FACE_MEGAMAN, aim > 24 ? 1 : aim < -24 ? 7 : 0, 0, x + MEGA_X, y + FRONT, 0);
		else cafe_actor(FACE_MICK_NAVI, 4, 0, x + MICK_X, y + FRONT, 0);
	}
	night(m, x, y, 160);
	beam(m, x, y);
	for (int i = 0; i < m->people; ++i) glance(m, &m->shy[i], x, y);
	mick_words_draw(m, x, y);
}
