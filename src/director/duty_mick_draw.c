/* The corner as the player sees it (duty_mick.h): a stretch of the
 * Graveyard's floor under the night, one pool of light from MegaMan's
 * lamp, and eyes. What stands there covers whoever is behind it. */
#include "duty_mick_draw.h"

#include <stdlib.h>

#include "area_src.h"
#include "cafe_game.h"
#include "gfx.h"
#include "pet_look.h"
#include "platform.h"

/* A corner of the Graveyard's biggest plate */
enum { GRAVE_GROUP = 0x96, GRAVE_MAP = 1, GRAVE_X = 720, GRAVE_Y = 604 };

/* ---- the floor ---- */

static struct { SDL_Texture *texture; int lost; unsigned generation; bool tried; } F;

static void floor_drop(void) {
	if (F.texture && F.lost == P.textures_lost) SDL_DestroyTexture(F.texture);
	F = (__typeof__(F)){ 0 };
}

void mick_draw_shut(void) {
	floor_drop();
	mick_props_shut();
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
	if (F.tried && (F.lost != P.textures_lost || F.generation != lcd_canvas_gen())) floor_drop();
	if (!F.tried) floor_make();
	SDL_Rect dst = { x, y, 240, 160 };
	if (F.texture) SDL_RenderCopy(P.renderer, F.texture, NULL, &dst);
	else fill_rect(x, y, 240, 160, LOOK_NAVY);
}

/* ---- the night ---- */

enum { NIGHT = 160, DAWN = 12, ON = 34, WEAK = 1200 };

int mick_won(const MickRoom *m) { return m->over && m->out >= m->wanted ? m->over : 0; }

static int wide(int r, int v) {
	/* half the width of an oval `r` across, two thirds as high, `v` rows off its middle */
	int h = r * 2 / 3, q = h * h - v * v;
	if (q <= 0) return 0;
	int w = 0;
	while ((w + 1) * (w + 1) <= q * 9 / 4) ++w;
	return w;
}

/* It opens like an eye, and at the end the battery is low: smaller, and it
 * goes out twice for a moment. */
int mick_pool(const MickRoom *m) {
	int left = MICK_LENGTH - m->tick;
	if (m->tick < ON) return m->tick < 12 ? 0 : MICK_POOL * (m->tick - 11) / (ON - 11);
	if (mick_won(m)) return m->over < 2 * DAWN ? MICK_POOL : 0;
	if (left <= 0 || (left < 420 && left > 412) || (left < 404 && left > 399) || (left < 90 && left > 85)) return 0;
	int r = left >= WEAK ? MICK_POOL : 19 + 9 * left / WEAK;
	return m->off < 8 ? r : m->off >= MICK_OFF ? 0 : r * (MICK_OFF + 8 - m->off) / MICK_OFF;   /* (a thumb on the switch) */
}

typedef struct { SDL_Rect r[340]; int n; } Rows;
static void row(Rows *q, int x, int y, int w) {
	if (w > 0 && q->n < (int)(sizeof q->r / sizeof *q->r)) q->r[q->n++] = (SDL_Rect){ x, y, w, 1 };
}

/* How dark it is: darker round somebody who is about to come, so that
 * there is nothing but the light and them, and day once all are out */
static int gloom(const MickRoom *m) {
	int won = mick_won(m), alpha = NIGHT;
	if (won) return won / DAWN < 5 ? NIGHT * (4 - won / DAWN) / 5 + (won < DAWN ? NIGHT / 5 : 0) : 0;
	if (m->over) return NIGHT + SDL_min(m->over / 10, 4) * 10;
	if (m->flash > 12) return NIGHT / 5;
	if (m->closest >= 0) {
		const MickShy *s = &m->shy[m->closest];
		if (s->doing == SHY_HIDING && s->nerve > MICK_PEEK && m->still) alpha += SDL_min((s->nerve - MICK_PEEK) / 50, 8) * 3;
	}
	return alpha;
}

/* The dark over everything, in four steps down to the light: the last of
 * them is what falls on whoever is beside it */
static void night(const MickRoom *m, int x, int y, int alpha) {
	enum { STEPS = 4 };
	static const uint8_t out[STEPS] = { 0, 4, 11, 28 }, of16[STEPS] = { 5, 9, 13, 16 };
	static Rows q[STEPS];
	int r = mick_pool(m), lx = m->x / MICK_PX, ly = m->y / MICK_PX, most = r + out[STEPS - 1];
	int top = SDL_max(ly - most * 2 / 3, 0), foot = SDL_min(ly + most * 2 / 3, 160);
	if (r <= 0) top = foot = 0;
	for (int k = 0; k < STEPS; ++k) q[k].n = 0;
	Rows *dark = &q[STEPS - 1];
	if (top > 0) dark->r[dark->n++] = (SDL_Rect){ x, y, 240, top };
	if (foot < 160) dark->r[dark->n++] = (SDL_Rect){ x, y + foot, 240, 160 - foot };
	for (int v = top; v < foot; ++v) {
		int in = wide(r, v - ly);
		for (int k = 0; k < STEPS; ++k) {
			int edge = k + 1 < STEPS ? wide(r + out[k + 1], v - ly) : 240 + abs(lx);
			int l = SDL_max(lx - edge, 0), e = SDL_min(lx + edge, 240);
			row(&q[k], x + l, y + v, lx - in - l);
			row(&q[k], x + lx + in, y + v, e - lx - in);
			in = edge;
		}
	}
	for (int k = 0; k < STEPS; ++k) fill_rects(q[k].r, q[k].n, rgba(6, 10, 48, alpha * of16[k] / 16));
}

/* From the lamp to the pool, and the pool's own warmth, redder as the
 * battery goes */
static void beam(const MickRoom *m, int x, int y) {
	static Rows q;
	int r = mick_pool(m), lx = m->x / MICK_PX, ly = m->y / MICK_PX, left = SDL_max(MICK_LENGTH - m->tick, 0);
	int green = left < WEAK ? 150 + 50 * left / WEAK : 200, blue = left < WEAK ? 60 + 40 * left / WEAK : 100;
	int from = MICK_MEGA_X + (lx < MICK_MEGA_X - 8 ? -9 : 9), span = MICK_FRONT - 19 - ly;
	q.n = 0;
	if (r <= 0) return;
	for (int v = -r; v <= r; ++v) {
		int w = wide(r, v);
		row(&q, x + lx - w, y + ly + v, 2 * w);
	}
	fill_rects(q.r, q.n, rgba(255, green, blue, 66));
	q.n = 0;
	for (int v = -r / 4; span > 0 && v < span; ++v) {
		int k = v < 0 ? 0 : v, c = lx + (from - lx) * k / span, w = 1 + (r - 2) * (span - k) / span, in = wide(r, v);
		int l = c - w, e = c + w;
		if (in) {
			if (v < 0) continue;
			row(&q, x + l, y + ly + v, lx - in - l);
			row(&q, x + lx + in, y + ly + v, e - lx - in);
		} else row(&q, x + l, y + ly + v, e - l);
	}
	fill_rects(q.r, q.n, rgba(255, green, blue, 42));
}

/* Until the pad has been touched the light says how it moves. */
static void ways(const MickRoom *m, int x, int y) {
	int away = m->tick / 16 % 2, lx = x + m->x / MICK_PX, ly = y + m->y / MICK_PX;
	if (m->moved || m->tick < 2 * ON || m->over) return;
	look_arrow(lx - MICK_POOL - 14 - away, ly - 4, false);
	look_arrow(lx + MICK_POOL + 6 + away, ly - 4, true);
	look_vertical_arrow(lx - 4, ly - MICK_POOL * 2 / 3 - 13 - away, false);
}

/* ---- everything, back to front ---- */

enum { A_THING, A_SHY, A_SIGN, A_PROGRAM };
typedef struct { int feet, what, i; } Actor;

static int cast(const MickRoom *m, Actor *a) {
	int n = 0;
	for (int k = 0; k < MICK_SPOTS; ++k) a[n++] = (Actor){ m->spot[k].at.y * 4, A_THING, k };
	for (int i = 0; i < m->people; ++i) {
		const MickShy *s = &m->shy[i];
		bool behind = s->doing == SHY_HIDING && s->spot < MICK_SPOTS;
		a[n++] = (Actor){ behind ? m->spot[s->spot].at.y * 4 - 1 : s->y * 4 / MICK_PX, A_SHY, i };
		if (s->put.y) a[n++] = (Actor){ s->put.y * 4, A_PROGRAM, i };
	}
	if (m->sign.y) a[n++] = (Actor){ m->sign.y * 4 + (m->lift ? 5 : -1), A_SIGN, 0 };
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
	Actor a[MICK_SPOTS + 2 * MICK_MOST + 1];
	int n = cast(m, a), dark = gloom(m);
	fill_rect(x, y, 240, 160, LOOK_EXIT);
	if (m->shake) x += m->shake / 2 % 2 ? 2 : -2;
	ground(x, y);
	bool front = false;
	for (int i = 0; i < n; ++i) {
		if (!front && a[i].feet > MICK_FRONT * 4) { mick_front(m, x, y); front = true; }
		if (a[i].what == A_THING) mick_thing(m, a[i].i, x + m->spot[a[i].i].at.x, y + m->spot[a[i].i].at.y);
		else if (a[i].what == A_SHY) mick_somebody(m, &m->shy[a[i].i], x, y);
		else if (a[i].what == A_PROGRAM) mick_laid(m, &m->shy[a[i].i], x, y);
		else mick_sign(m, x, y);
	}
	if (!front) mick_front(m, x, y);
	if (dark) night(m, x, y, dark);
	if (m->flash > 12) fill_rect(x, y, 240, 160, rgba(247, 255, 247, 14 * (m->flash - 12)));
	beam(m, x, y);
	ways(m, x, y);
	mick_eyes(m, x, y);
	mick_words_draw(m, x, y);
}
