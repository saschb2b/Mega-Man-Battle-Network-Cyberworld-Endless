/* Night on the Net. Roll and MegaMan stand at the edge of one island, the
 * caller a long way off on another, black against the bit of daylight that
 * is theirs. The voice hangs between them like a line. Everything here
 * reads the call and changes nothing of it. */
#include "duty_roll.h"

#include <stdlib.h>
#include <string.h>

#include "area_src.h"
#include "backdrop.h"
#include "bn6_expression.h"
#include "bn6_forms.h"
#include "cafe_game.h"
#include "gfx.h"
#include "pet_look.h"
#include "platform.h"

enum { W = 240, H = 160 };
/* Where they stand, and the ends of the line: Roll's ear, the heart, the
 * caller's mouth */
enum { ROLL_X = 38, ROLL_Y = 128, MEGA_X = 17, MEGA_Y = 119, FAR_X = 208, FAR_Y = 113 };
enum { EAR_X = 45, EAR_Y = 103, HEART_X = 82, MOUTH_X = 201, MOUTH_Y = 91, FAN_IN = 30, FAN_OUT = 34 };
enum { LIGHT_Y = 95, LIGHT_LOW = 13, LIGHT_MORE = 52 };
enum { AHEAD = 100 };   /* frames from their mouth to the heart */
enum { NIGHT_SKY = 0x14, DAY_SKY = 0x04 };

typedef struct {
	Backdrop night;
	SDL_Texture *texture;
	int lost;
	unsigned generation;
	uint32_t pixel[W * H], day[W * H], dusk[W * H];
} Scenery;
static Scenery *scene;

/* ---- the two islands ---- */

/* One step of Sky Area with its lip. The blue and pink fields' tiles join
 * at their rims. */
static void step_at(uint32_t *to, const AreaSrc *a, int x, int y, int sx, int sy) {
	for (int v = -16; v < 24; ++v) {
		if ((unsigned)(y + v) >= H) continue;
		int wide = v < 0 ? 32 + 2 * v : v < 8 ? 32 : 32 - 2 * (v - 8);
		for (int u = -wide; u < wide; ++u) {
			uint32_t c = (unsigned)(x + u) < W ? area_src_px(a, (size_t)((sy + v) * 8 * a->tw + sx + u)) : 0;
			if (c) to[(y + v) * W + x + u] = c;
		}
	}
}

/* The same ground by night */
static uint32_t dusk(uint32_t c) {
	unsigned r = c >> 16 & 255, g = c >> 8 & 255, b = c & 255, grey = (r + 2 * g + b) / 4;
	return 0xFF000000u | (r + grey) * 5 / 32 << 16 | (g + grey) * 3 / 16 << 8 | ((b + grey) / 4 + 24);
}

static bool islands(void) {
	enum { BLUE_X = 912, BLUE_Y = 416, LONE_X = 912, LONE_Y = 64 };
	static const int8_t at[][2] = { { 6, 104 }, { 38, 120 }, { -26, 120 }, { 6, 136 } };
	AreaSrc a = { 0 };
	if (!area_src_load(0x94, 2, &a)) return false;
	uint32_t *ground = calloc(W * H, sizeof *ground);
	if (ground) {
		for (int i = 0; i < 4; ++i) step_at(ground, &a, at[i][0], at[i][1], BLUE_X, BLUE_Y);
		step_at(ground, &a, FAR_X, FAR_Y - 2, LONE_X, LONE_Y);
		for (int i = 0; i < W * H; ++i)
			if (ground[i]) {
				scene->day[i] = ground[i];
				scene->dusk[i] = dusk(ground[i]);
			}
	}
	free(ground);
	area_src_free(&a);
	return ground != NULL;
}

void roll_scene_end(void) {
	if (!scene) return;
	if (scene->texture && scene->lost == P.textures_lost) SDL_DestroyTexture(scene->texture);
	free(scene);
	scene = NULL;
}

static bool scene_ready(void) {
	if (scene && (scene->lost != P.textures_lost || scene->generation != lcd_canvas_gen())) roll_scene_end();
	if (scene) return scene->texture != NULL;
	scene = calloc(1, sizeof *scene);
	if (!scene) return false;
	scene->lost = P.textures_lost;
	scene->generation = lcd_canvas_gen();
	uint8_t dim[H];
	memset(dim, 4, sizeof dim);
	if (!backdrop_load(&scene->night, DAY_SKY)) return false;
	backdrop_draw(&scene->night, 0, 0, 24, dim, 1, scene->day);
	if (!backdrop_load(&scene->night, NIGHT_SKY) || !islands()) return false;
	scene->texture = SDL_CreateTexture(P.renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, W, H);
	return scene->texture != NULL;
}

/* ---- the light ---- */

static int ease(int t, int span) { return t <= 0 ? 0 : t >= span ? 256 : 256 * t / span * (2 * span - t) / span; }

/* How far it reaches. It draws in when they are about to hang up. */
static int reach(const RollCall *c) {
	int r = LIGHT_LOW + LIGHT_MORE * c->light / ROLL_WHOLE;
	r = r * (3 * ROLL_NERVE + 7 * c->nerve) / (10 * ROLL_NERVE);
	if (c->part == ROLL_HOME || c->part == ROLL_RESTS) {
		int t = c->part == ROLL_HOME ? c->age : 999;
		r += (290 - r) * (ease(t - 44, 90)) / 256;
	}
	if (c->part == ROLL_DEAD) r -= r * ease(c->age, 26) / 256;
	return r;
}

static void sky(const RollCall *c) {
	uint8_t dim[H];
	memset(dim, 5 - 4 * c->light / ROLL_WHOLE, sizeof dim);
	backdrop_draw(&scene->night, c->tick, 0, 0, dim, 1, scene->pixel);
	for (int i = 0; i < W * H; ++i)
		if (scene->dusk[i]) scene->pixel[i] = scene->dusk[i];
	int r = reach(c), soft = r + 4;
	for (int y = 0; y < H; ++y) {
		int d = y - LIGHT_Y, left = soft * soft - d * d, in = r * r - d * d;
		if (left <= 0 || r <= 0) continue;
		int half = 0, core = 0;
		while ((half + 1) * (half + 1) < left) ++half;
		while (in > 0 && (core + 1) * (core + 1) < in) ++core;
		for (int x = FAR_X - half; x <= FAR_X + half; ++x)
			if ((unsigned)x < W && (abs(x - FAR_X) <= core || ((x + y) & 1))) scene->pixel[y * W + x] = scene->day[y * W + x];
	}
	lcd_canvas_pixels(scene->pixel, W * H);
	SDL_UpdateTexture(scene->texture, NULL, scene->pixel, W * 4);
	SDL_Rect to = { P.core_x, P.core_y, W, H };
	SDL_RenderCopy(P.renderer, scene->texture, NULL, &to);
}

/* ---- the line ---- */

typedef struct { int y, loud; bool kept; } Column;

static int blend(int a, int b, int k, int all) { return a + (b - a) * k / all; }

/* The voice as it stands at each column, from Roll's ear to their mouth */
static void columns(const RollCall *c, Column *to) {
	int unit = roll_tune_step(&c->tune, c->at) * AHEAD / (MOUTH_X - HEART_X);
	for (int x = EAR_X; x <= MOUTH_X; ++x) {
		int at = c->at + (x - HEART_X) * unit, g = roll_tune_grain(&c->tune, at);
		int y = g < 0 ? 8 * (ROLL_TOP + ROLL_LOW) : c->tune.high[g];
		if (g >= 0 && g + 1 < c->tune.count) {
			int past = at - (c->tune.begin + g * ROLL_GRAIN) * TUNE_TICK;
			y += (c->tune.high[g + 1] - y) * past / (ROLL_GRAIN * TUNE_TICK);
		}
		int out = MOUTH_X - x, in = x - EAR_X;
		if (out < FAN_OUT) y = blend(MOUTH_Y * 16, y, out * out * (3 * FAN_OUT - 2 * out) / (FAN_OUT * FAN_OUT), FAN_OUT);
		if (in < FAN_IN) y = blend(EAR_Y * 16, y, in * in * (3 * FAN_IN - 2 * in) / (FAN_IN * FAN_IN), FAN_IN);
		to[x] = (Column){ y, g < 0 ? 0 : c->tune.loud[g], g >= 0 && c->kept[g] };
	}
}

/* What of the line is drawn in one colour, `more` above and below it */
static void strand(const Column *at, int px, int py, int more, int pick, SDL_Color ink) {
	SDL_Rect r[MOUTH_X - EAR_X + 1];
	int n = 0;
	for (int x = EAR_X; x < MOUTH_X; ++x) {
		int kind = !at[x].loud ? 0 : x >= HEART_X ? 1 : at[x].kept ? 2 : 3;
		if (kind != pick || (!kind && x % 3 == 2)) continue;
		int a = at[x].y / 16, b = at[x + 1].y / 16, top = a < b ? a : b, tall = abs(a - b);
		int fat = kind ? more + (at[x].loud > 215) + (at[x].loud > 150 && more) : more;
		if (tall) --tall;
		if (a < b) top = a; else if (a > b) top = b + 1;
		r[n++] = (SDL_Rect){ px + x, py + top - fat, 1, tall + 1 + 2 * fat };
	}
	fill_rects(r, n, ink);
}

static void line(const RollCall *c, int x, int y) {
	Column at[W];
	columns(c, at);
	strand(at, x, y, 0, 0, rgba(107, 222, 255, 90));
	strand(at, x, y, 3, 1, rgba(107, 222, 255, 44));
	strand(at, x, y, 1, 1, rgba(160, 230, 255, 190));
	strand(at, x, y, 0, 1, WHITE);
	strand(at, x, y, 4, 2, rgba(255, 120, 90, 60));
	strand(at, x, y, 1, 2, rgba(255, 173, 41, 235));
	strand(at, x, y, 0, 2, rgba(255, 246, 190, 255));
	strand(at, x, y, 1, 3, rgba(99, 132, 148, 150));
}

/* ---- the people ---- */

static void caller(const RollCall *c, int x, int y) {
	Sprite *s = sprite_get(SPR_NPC, patrol_passenger_face(c->who));
	static const uint8_t black[32] = { 0 };
	bool home = c->part == ROLL_HOME || c->part == ROLL_RESTS;
	int lit = home ? ease(c->part == ROLL_RESTS ? 999 : c->age - 60, 40) : 0;
	int pose = lit > 128 ? 4 : c->verse ? 5 : 6, shiver = !c->verse && !home ? (c->tick / 3) & 1 : 0;
	int hop = lit == 256 ? cafe_cheer(c->tick) : 0;
	if (!s) return;
	x += FAR_X + shiver;
	y += FAR_Y - hop;
	if (lit < 256) sprite_draw_palette(s, pose, 0, x, y, false, black);
	if (!lit) return;
	gfx_obj_alpha = lit > 255 ? 255 : lit;
	sprite_draw_frame(s, pose, 0, x, y, false, 0, FX_NO_SHADOW);
	gfx_obj_alpha = 255;
}

static void friends(const RollCall *c, int x, int y) {
	bool home = c->part == ROLL_HOME || c->part == ROLL_RESTS;
	int beat = c->at / TUNE_TICK % TUNE_BEAT, nod = beat < 6 && c->warm > 128;
	if (home) sprite_draw_frame(sprite_get(SPR_NPC, BN6_OW_MEGAMAN), 0x40, c->tick / 8 % 4, x + MEGA_X, y + MEGA_Y, false, 0, 0);
	else cafe_actor(BN6_OW_MEGAMAN, 3, 0, x + MEGA_X, y + MEGA_Y, nod);
	cafe_actor(FACE_ROLL, 3, 0, x + ROLL_X, y + ROLL_Y, home ? cafe_cheer(c->tick + 9) : nod);
}

void roll_draw(int x, int y) {
	const RollCall *c = roll_call_view();
	if (scene_ready()) sky(c);
	else fill_rect(x, y, W, H, LOOK_NAVY_LO);
	caller(c, x, y);
	friends(c, x, y);
	if (c->part <= ROLL_BREATHES) {
		line(c, x, y);
		cafe_heart(x + HEART_X, y + c->heart / 16);
		if (c->tick < 200 && !c->on) {
			look_vertical_arrow(x + HEART_X - LOOK_ARROW_W / 2, y + c->heart / 16 - 20 - c->tick / 8 % 3, false);
			look_vertical_arrow(x + HEART_X - LOOK_ARROW_W / 2, y + c->heart / 16 + 12 + c->tick / 8 % 3, true);
		}
	}
}
