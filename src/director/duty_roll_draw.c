/* Night on the Net. Roll and MegaMan stand at the edge of one island, the
 * caller a long way off on another, black against the bit of daylight that
 * is theirs. The voice hangs between them like a line. Everything here
 * reads the call and changes nothing of it. */
#include "duty_roll_scene.h"

#include <stdlib.h>
#include <string.h>

#include "area_src.h"
#include "backdrop.h"
#include "bn6_expression.h"
#include "bn6_forms.h"
#include "cafe_game.h"
#include "gfx.h"
#include "people.h"
#include "pet_look.h"
#include "platform.h"

enum { W = ROLL_W, H = ROLL_H };
enum { LIGHT_LOW = 13, LIGHT_MORE = 52 };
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
	static const int16_t at[][2] = { { 6, 104 }, { 38, 120 }, { -26, 120 }, { 6, 136 } };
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

/* How far it reaches. It draws in when they are about to hang up. */
static int reach(const RollCall *c) {
	int r = LIGHT_LOW + LIGHT_MORE * c->light / ROLL_WHOLE;
	r = r * (3 * ROLL_NERVE + 7 * c->nerve) / (10 * ROLL_NERVE);
	if (roll_is_home(c)) r += (290 - r) * roll_ease(c->part == ROLL_HOME ? c->age - ROLL_ARRIVES : 999, 96) / 256;
	if (c->part == ROLL_DEAD) r -= r * roll_ease(c->age, 26) / 256;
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

/* ---- the people ---- */

/* Frames since a note of the voice began, many of them in a rest */
static int note_age(const RollCall *c) {
	int now = roll_tune_grain(&c->tune, c->at), step = roll_tune_step(&c->tune, c->at);
	for (int g = now; g >= 0 && g > now - 24; --g)
		if (c->tune.loud[g] == 255) return (c->at - (c->tune.begin + g * ROLL_GRAIN) * TUNE_TICK) / step;
	return 99;
}

/* Black, with as much of their colours as there is light for */
static void shape(int face, int pose, int x, int y, int lit, int alpha) {
	static const uint8_t black[32] = { 0 };
	Sprite *s = sprite_get(SPR_NPC, face);
	if (!s || alpha <= 0) return;
	gfx_obj_alpha = alpha;
	if (lit < 256) sprite_draw_palette(s, pose, 0, x, y, false, black);
	gfx_obj_alpha = (lit > 255 ? 255 : lit) * alpha / 255;
	if (lit) sprite_draw_frame(s, pose, 0, x, y, false, people_field_palette(face), FX_NO_SHADOW);
	gfx_obj_alpha = 255;
}

/* Turned away at first, then towards the voice at the other end, and in
 * the light they look up. The brothers stand back to back all along. */
static void caller(const RollCall *c, int x, int y) {
	enum { AWAY_POSE = 6, HERE = 5, AT_US = 4, RIGHT = 3, APART = 9 };
	int face = patrol_passenger_face(c->who), lit = c->light * 100 / ROLL_WHOLE, alpha = 255, hop = 0;
	bool shown = false;
	if (roll_is_home(c)) {
		int up = c->part == ROLL_HOME ? roll_ease(c->age - ROLL_ARRIVES, 44) : 256;
		lit += (256 - lit) * up / 256;
		shown = up > 128;
		hop = up == 256 ? cafe_cheer(c->tick) : 0;
	} else if (c->part == ROLL_DEAD) alpha -= 255 * roll_ease(c->age - 6, 26) / 256;
	else if (c->part == ROLL_SINGS) hop = roll_skip(note_age(c)) / (c->who == ROLL_DIVA ? 1 : 3);
	int since;
	if (roll_speaker(c, &since) == 'N' && c->part != ROLL_DEAD) hop += roll_skip(since);
	bool shiver = c->part < ROLL_HOME && (!c->verse || c->waits || c->nerve < ROLL_NERVE / 2);
	x += FAR_X + (shiver ? c->tick / 3 % 2 : 0);
	y += FAR_Y;
	if (c->who == ROLL_BROTHERS) {
		/* (whoever has the tune keeps time with it) */
		bool second = !shown && c->part == ROLL_SINGS && roll_tune_lead(&c->tune, roll_tune_grain(&c->tune, c->at)) != roll_tune_lead(&c->tune, 0);
		shape(face, shown ? RIGHT : HERE, x - APART, y - (second ? 0 : hop), lit, alpha);
		shape(face, shown ? HERE : RIGHT, x + APART, y - (shown ? cafe_cheer(c->tick + 13) : second ? hop : 0), lit, alpha);
		return;
	}
	shape(face, shown ? AT_US : c->verse ? HERE : AWAY_POSE, x, y - hop, lit, alpha);
}

/* Roll sings: a small skip with every note of theirs. She looks round when
 * she can't hear them. MegaMan has the beat. */
static void friends(const RollCall *c, int x, int y) {
	bool home = roll_is_home(c) && !(c->part == ROLL_HOME && c->age < ROLL_ARRIVES), warm = c->warm > 128;
	bool worried = c->part == ROLL_DEAD ? c->age > 30 : c->part == ROLL_SINGS && c->off > 36;
	int since, beat = c->at / TUNE_TICK % TUNE_BEAT, tap = warm && beat < 6;
	char says = roll_speaker(c, &since);
	if (says == 'M') tap = roll_skip(since);
	if (home) sprite_draw_frame(sprite_get(SPR_NPC, BN6_OW_MEGAMAN), 0x40, c->tick / 8 % 4, x + MEGA_X, y + MEGA_Y, false, 0, 0);
	else cafe_actor(BN6_OW_MEGAMAN, worried && c->part != ROLL_DEAD ? 2 : 3, 0, x + MEGA_X, y + MEGA_Y, tap);
	int hop = home ? cafe_cheer(c->tick + 9) : (warm || c->helping) && c->part == ROLL_SINGS ? roll_skip(note_age(c)) : says == 'R' ? roll_skip(since) : 0;
	cafe_actor(FACE_ROLL, worried ? 4 : 3, 0, x + ROLL_X, y + ROLL_Y, hop);
}

/* A few go up from them after a verse that was as good as whole. At the
 * end the heart has reached them, and there are more than anybody can count. */
static void hearts(const RollCall *c, int x, int y) {
	enum { LIVES = 48, ALL = 7, A_FEW = 3 };
	static const int8_t way[ALL][2] = { { -12, -30 }, { 13, -34 }, { 1, -46 }, { -34, -10 }, { 26, -14 }, { -40, 10 }, { 28, 8 } };
	int t = c->part == ROLL_HOME ? c->age - ROLL_ARRIVES : c->part == ROLL_BREATHES && c->close ? c->age : -1;
	if (t < 0 || t >= LIVES) return;
	gfx_obj_alpha = 255 - 5 * t;
	for (int i = 0; i < (c->part == ROLL_HOME ? ALL : A_FEW); ++i) {
		int far = roll_ease(t, LIVES);
		cafe_heart(x + FAR_X + way[i][0] * far / 256, y + LIGHT_Y + way[i][1] * far / 256 + t * t / 160);
	}
	gfx_obj_alpha = 255;
}

void roll_draw(int x, int y) {
	const RollCall *c = roll_call_view();
	if (scene_ready()) sky(c);
	else fill_rect(x, y, W, H, LOOK_NAVY_LO);
	caller(c, x, y);
	friends(c, x, y);
	roll_line_draw(c, x, y);
	hearts(c, x, y);
	roll_notes_draw(c, x, y);
	roll_said_draw(c, x, y);
}
