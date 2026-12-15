/* Two cameras in Green Town. Gem Dig looks straight at the loose
 * earth. The rally follows lanes of light across a pond after dark. */
#include "den_game.h"

#include <stdlib.h>
#include "bn6_expression.h"
#include "controls_prompt.h"
#include "hp_tiles.h"
#include "lcd_canvas.h"
#include "pet_look.h"
#include "platform.h"

static SDL_Texture *garden(bool night) {
	static SDL_Texture *tex;
	static bool dark;
	static int lost;
	static unsigned generation;
	if (tex && lost == P.textures_lost && dark == night && generation == lcd_canvas_gen()) return tex;
	if (tex && lost == P.textures_lost) SDL_DestroyTexture(tex);
	tex = NULL;
	uint32_t *p = malloc(DEN_VIEW_W * DEN_VIEW_H * sizeof *p);
	if (p && den_playfield(p, night)) {
		if (night) {
			for (int i = 0; i < DEN_VIEW_W * DEN_VIEW_H; ++i) {
				unsigned r = p[i] >> 16 & 255, g = p[i] >> 8 & 255, b = p[i] & 255;
				p[i] = 0xFF000000u | (r / 4 + 3) << 16 | (g * 3 / 7 + b / 10) << 8 | (19 + b * 2 / 3 + g / 4);
			}
		}
		lcd_canvas_pixels(p, DEN_VIEW_W * DEN_VIEW_H);
		tex = SDL_CreateTexture(P.renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC, DEN_VIEW_W, DEN_VIEW_H);
		if (tex) SDL_UpdateTexture(tex, NULL, p, DEN_VIEW_W * 4);
		lost = P.textures_lost;
		generation = lcd_canvas_gen();
		dark = night;
	}
	free(p);
	return tex;
}

static void field(const DenGame *g, int x, int y) {
	bool night = g->ai == RALLY;
	SDL_Texture *tex = garden(night);
	int d = g->phase - BEAT;
	int bump = !night && d >= 0 && d < 6 && !g->won ? (d % 2 ? -1 : 1) * (6 - d) / 2 : 0;
	SDL_Rect src = { 8, 8 + bump, 240, 160 }, dst = { x, y, 240, 160 };
	if (tex) SDL_RenderCopy(P.renderer, tex, &src, &dst);
	else fill_rect(x, y, 240, 160, LOOK_NAVY);
	for (int i = 0; i < 21; ++i) {
		int t = (g->time + 39 * i) % 192;
		int u = x + (37 * i + t / 4) % 237;
		int v = y + 23 + (i * 41 + (night ? 192 - t : t) / 4) % 108;
		int a = 96 - abs(t - 96);
		if (night) fill_rect(u - 1, v - 1, 4, 4, rgba(43, 252, 206, a / 2));
		fill_rect(u, v, 2, night ? 2 : 1, rgba(255, 255, 159, a * 2));
	}
}

static void shine(int x, int y, int t) {
	Sprite *s = sprite_get(SPR_HIT, BN6_FX_SPARKLE);
	if (t >= 0 && t / 2 < sprite_frame_count(s, 8)) sprite_draw_frame(s, 8, t / 2, x, y, false, 0, 0);
}

/* Light travelling across the water or dust kicking up in the sun. */
static void spray(int x, int y, int age, bool water) {
	if (age < 0 || age > 22) return;
	for (int i = -7; i <= 7; ++i) {
		int h = age * (14 + (i * i * 5 % 11) - age) / 4;
		if (h < 0) continue;
		int u = x + age * i / 3, size = 1 + abs(i) % 3;
		SDL_Color c = water ? LOOK_EDGE_HI : i & 1 ? LOOK_GOLD : rgba(157, 90, 32, 255);
		fill_rect(u, y - h, size, size, c);
		fill_rect(u, y - h, 1, 1, LOOK_PAGE);
	}
}

static void oval(int x, int y, int w, SDL_Color c) {
	fill_rect(x - w, y - 1, w * 2, 3, c);
	fill_rect(x - w * 3 / 4, y - 3, w * 3 / 2, 2, c);
	fill_rect(x - w * 3 / 4, y + 2, w * 3 / 2, 2, c);
}

static void gem(const DenGame *g, int x, int y) {
	anim_draw(&g->gem, x - 1, y, false, SPRITE_WHITE, 0);
	anim_draw(&g->gem, x + 1, y, false, SPRITE_WHITE, 0);
	anim_draw(&g->gem, x, y, false, 0, 0);
}

static void prize(const DenGame *g, int x, int y) {
	if (!g->hit) return;
	int t = PRIZE - g->hit;
	int u = 126 + (88 + g->hits * 18 - 126) * t / PRIZE;
	int v = 109 - 96 * t / PRIZE - t * (PRIZE - t) / 4;
	gem(g, x + u, y + v);
	shine(x + u + 7, y + v - 5, t);
}

static void clearing(const DenGame *g, int x, int y) {
	int d = g->phase - BEAT, tx = x + 126, ty = y + 108;
	int palette = den_palette(DIG, partner_form_now(DIG));
	oval(x + 83, ty + 2, 23, rgba(22, 94, 51, 166));
	oval(tx, ty + 1, 15, rgba(201, 140, 62, 255));
	oval(tx, ty, 12, rgba(106, 65, 38, 255));
	oval(tx, ty - 1, 9, rgba(73, 42, 48, 255));
	if (!g->hit && !g->won) {
		int lift = d < -24 || d > 24 ? 0 : (576 - d * d) / 84;
		anim_draw(&g->gem, tx, ty + 2 - lift, false, 0, FX_HALF);
	}
	anim_portrait(&g->host, x + 83, y + 90, 39, palette, 255);
	if (!g->won || g->won < 24) spray(tx, ty, d, false);
	if (g->hit) shine(tx, ty - 3, PRIZE - g->hit);
	prize(g, x, y);
	if (g->won || g->close || g->time < WIPE || g->hit) return;
	bool lit = den_game_window(g);
	int k = tx - control_key_width(BTN_A) / 2;
	int offset = lit ? 0 : g->phase < 0 ? 14 : abs(d) / 2;
	int v = y + (lit ? 121 : 124);
	SDL_Color glow = lit ? LOOK_GOLD : g->miss ? LOOK_ORANGE : LOOK_PAGE;
	for (int i = -1; i <= 1; i += 2) {
		int u = tx + i * (tx - k + 6 + offset);
		fill_rect(u - 3, v + 5, 7, 3, LOOK_NAVY_LO);
		fill_rect(u - 2, v + 5, 5, 2, glow);
	}
	control_key(k, v, BTN_A, lit);
}

static void ripple(int x, int y, int t) {
	if (t < 0 || t >= 22) return;
	int w = 3 + t, h = 1 + t / 4;
	SDL_Color c = rgba(128, 233, 255, 220 - 10 * t);
	fill_rect(x - w / 2, y - h, w, 1, c);
	fill_rect(x - w / 2, y + h, w, 1, c);
	for (int i = -1; i <= 1; i += 2) {
		fill_rect(x + i * w - 1, y - 1, 2, 3, c);
		fill_rect(x + i * w * 3 / 4 - 2, y - h + 1, 5, 1, c);
		fill_rect(x + i * w * 3 / 4 - 2, y + h - 1, 5, 1, c);
	}
}

static void skip(const DenGame *g, int x, int y) {
	int t = g->phase, u = x + 23, v = y + 55 + g->target * LANE;
	int after = t - g->travel;
	if (after >= 0) spray(x + 170, v, after, true);
	if (g->miss || after >= RETURN) return;
	if (t < 0) { gem(g, u, v - abs(t % 28 - 14) / 4); return; }
	if (after >= 0) {
		u += 147 - after * 147 / RETURN;
		v -= after * (RETURN - after) / 10;
		shine(x + 170, y + 49 + g->target * LANE, after);
	} else {
		u += 147 * t / g->travel;
		int a = 3 * t % g->travel;
		int px = u - 49 * a / g->travel;
		ripple(px, v + 1, a / 3);
		v -= a * (g->travel - a) * 32 / (g->travel * g->travel);
	}
	for (int i = 1; i <= 4; ++i)
		fill_rect(u - (after < 0 ? 1 : -1) * (7 + i * 3), v - 7, 3, 2, rgba(137, 255, 236, 220 - 40 * i));
	gem(g, u, v);
}

/* Moonlight through the trees. The reflection breaks into shorter
 * strokes towards the near bank, well behind the live track. */
static void reflections(int x, int y, int time) {
	for (int i = 0; i < 80; ++i) {
		int d = time / 2 + i * 31, v = 31 + (i * 13 + time / 9) % 87;
		int w = 3 + abs(d % 24 - 12);
		int u = 67 + (i * 37 % 31 - 15) * v / 64 + abs(d % 38 - 19);
		fill_rect(x + u, y + v, w, 1, rgba(102, 207, 255, 17 + w * 4));
	}
	for (int k = 0; k < 3; ++k) {
		int t = (time + 27 * k) % 80;
		ripple(x + 36 + k * 48, y + 30 + k * 34, t / 2);
	}
}

static void pool(const DenGame *g, int x, int y) {
	reflections(x, y, g->time);
	for (int i = 0; i < 3; ++i) {
		int v = y + 55 + i * LANE;
		bool live = i == g->target && !g->won;
		if (live) fill_rect(x + 8, v - 19, 162, 26, rgba(28, 228, 246, 40));
		for (int j = 0; j < 17; ++j) {
			int u = (j * 10 + g->time / 3) % 165;
			fill_rect(x + 6 + u, v + 6, live ? 7 : 4, 1, rgba(107, 227, 255, live ? 222 : 86));
		}
		if (live) look_pointer(x + 5, v - 12, 6, false, LOOK_GOLD);
		oval(x + 198, v + 10, 23, i == g->lane ? LOOK_EDGE : rgba(16, 44, 99, 231));
		oval(x + 198, v + 8, 21, i == g->lane ? LOOK_EDGE_HI : rgba(34, 81, 137, 231));
	}
	int v = y + 55 + g->lane * LANE + g->glide;
	oval(x + 198, v + 8, 15, rgba(0, 44, 64, 144));
	anim_draw(&g->host, x + 198, v + 9, true, den_palette(RALLY, partner_form_now(RALLY)), 0);
	/* Follow the body even during its glide. At the ends, show
	 * only the direction that actually accepts an input. */
	int bob = abs(g->time % 32 - 16) / 7;
	if (den_game_move(g, -1)) look_vertical_arrow(x + 194, v - 52 - bob, false);
	if (den_game_move(g, 1)) look_vertical_arrow(x + 194, v + 18 + bob, true);
	skip(g, x, y);
}

static void score(const DenGame *g, int x, int y) {
	if (g->won >= AGAIN) {
		int done = x + 230 - control_hint_width(BTN_B, "DONE");
		int again = done - 9 - control_hint_width(BTN_A, "AGAIN");
		look_band(x, y, 240, "CLEAR!");
		control_hint(again, y + 1, BTN_A, "AGAIN");
		control_hint(done, y + 1, BTN_B, "DONE");
		return;
	}
	look_band(x, y, 240, g->ai == DIG ? "GEM DIG" : "POND RALLY");
	for (int i = 0; i < GOAL; ++i) {
		int u = x + 106 + i * 18;
		look_tag(u - 7, y + 1, 14, 12, "", LOOK_NAVY_LO);
		if (i < g->hits && (g->ai != DIG || !g->hit || i < g->hits - 1))
			anim_draw(&g->gem, u, y + 12, false, 0, FX_HALF | FX_FLASH);
		else if (i == g->hits - 1 && g->hit) fill_rect(u - 2, y + 5, 4, 4, LOOK_GOLD);
		else fill_rect(u - 2, y + 5, 4, 4, LOOK_DIM);
	}
	control_hint(x + 230 - control_hint_width(BTN_B, "QUIT"), y + 1, BTN_B, "QUIT");
}

static void celebration(const DenGame *g, int x, int y) {
	int u = x + (g->ai == DIG ? 83 : 199), v = y + (g->ai == DIG ? 63 : 49);
	Sprite *s = sprite_get(SPR_ATTACK, BN6_BATTLE_ROLL);
	for (int k = 0; k < 3; ++k) {
		int t = (g->time + k * 26) % 78;
		if (t > 59) continue;
		int dir = k == 1 ? -1 : k == 0 ? 1 : 0;
		sprite_draw_frame(s, 4, 0, u + dir * (17 + t / 4), v - t / 2, false, 0, FX_HALF);
	}
	for (int k = 0; k < 9; ++k) shine(x + 29 + k * 101 % 181, y + 34 + k * 13 % 75, (g->time + 27 * k) % 84);
}

void den_game_picture(const DenGame *g, int x, int y) {
	int n = g->close ? WIPE - g->close : g->time;
	if (n < WIPE) den_walk_draw();
	int w = n < WIPE ? 240 * n / WIPE : 240;
	if (!w) return;
	SDL_Rect box = { x, y, w, 160 };
	gfx_clip(&box);
	field(g, x, y);
	if (g->ai == DIG) clearing(g, x, y);
	else pool(g, x, y);
	score(g, x, y);
	if (g->won) celebration(g, x, y);
	if (w < 240) {
		fill_rect(x + w - 6, y, 6, 160, LOOK_EDGE);
		fill_rect(x + w - 3, y, 2, 160, LOOK_PAGE);
	}
	gfx_clip(NULL);
}
