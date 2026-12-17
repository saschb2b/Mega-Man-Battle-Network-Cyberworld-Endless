/* Two cameras in Green Town. Gem Dig looks straight at the loose
 * earth. The rally follows lanes of light across a pond after dark. */
#include "den_game.h"

#include <stdlib.h>
#include "bn6_expression.h"
#include "bn6_panels.h"
#include "save.h"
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

void den_garden_view(SDL_Rect src, SDL_Rect dst, bool night) {
	SDL_Texture *tex = garden(night);
	if (tex) SDL_RenderCopy(P.renderer, tex, &src, &dst);
	else fill_rect(dst.x, dst.y, dst.w, dst.h, LOOK_NAVY);
}

static void field(const DenGame *g, int x, int y) {
	bool night = g->ai == RALLY;
	int d = g->phase - BEAT;
	int bump = !night && d >= 0 && d < 6 && !g->finish ? (d % 2 ? -1 : 1) * (6 - d) / 2 : 0;
	SDL_Rect src = { 8, 8 + bump, 240, 160 }, dst = { x, y, 240, 160 };
	den_garden_view(src, dst, night);
#if defined(__3DS__) || defined(__PSP__)
	const int fstep = 2;
#else
	const int fstep = 1;
#endif
	for (int i = 0; i < 21; i += fstep) {
		int t = (g->time + 39 * i) % 192;
		int u = x + (37 * i + t / 4) % 237;
		int v = y + 23 + (i * 41 + (night ? 192 - t : t) / 4) % 108;
		int a = 96 - abs(t - 96);
#if !defined(__3DS__) && !defined(__PSP__)
		if (night) fill_rect(u - 1, v - 1, 4, 4, rgba(43, 252, 206, a / 2));
#endif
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

/* A cut through the soil beside the clearing. Every metre advances
 * three pixels. The rare deposit stays put as the cursor digs down. */
static void vein(const DenGame *g, int x, int y) {
	look_panel(x, y, 42, 137);
	Sprite *rock = sprite_get(SPR_EFFECT, BN6_DEBRIS_ART);
	int left = g->dust * g->gain / 29;
	int depth = (g->points - left) * 3;
	const SDL_Color clay[] = { rgba(184, 116, 56, 255), rgba(138, 72, 47, 255),
		rgba(92, 56, 66, 255), rgba(62, 40, 84, 255), rgba(40, 28, 72, 255) };
	SDL_Rect specks[55], ticks[11];
	int ns = 0;
	for (int i = 0; i < 5; ++i) {
		int v = y + 8 + i * 24;
		fill_rect(x + 5, v, 32, 24, clay[i]);
		for (int j = 0; j < 11; ++j)
			specks[ns++] = (SDL_Rect){ x + 5 + (j * 17 + 3 * i) % 29, v + (i + j * 7) % 22, 3, 2 };
	}
	fill_rects(specks, ns, rgba(10, 17, 47, 49));
	for (int i = 0; i < 5; ++i)
		if (i != 3) sprite_draw_frame(rock, 1, 0, x + 24, y + 8 + i * 24 + 13, i % 2, 0, FX_HALF);
	fill_rect(x + 5, y + 5, 32, 3, LOOK_GREEN);
	fill_rect(x + 8, y + 8, 4, 121, LOOK_NAVY_LO);
	fill_rect(x + 9, y + 8, 2, depth, LOOK_GOLD);
	for (int i = 0; i <= 40; i += 4) ticks[i / 4] = (SDL_Rect){ x + 12, y + 8 + 3 * i, i % 8 ? 2 : 4, 1 };
	fill_rects(ticks, 11, LOOK_METAL_HI);
	int v = y + 8 + RARE_DEPTH * 3;
	if (depth < RARE_DEPTH * 3) {
		gem(g, x + 25, v + 12);
		shine(x + 29, v, g->time % 50);
	} else {
		look_caps(x + 14, v + 2, "GET", LOOK_GOLD, LOOK_NAVY_LO);
	}
	look_arrow(x - 5, y + 4 + depth, true);
}

static void strata(const DenGame *g, int x, int y) {
	int level = g->points >= 16 ? 2 : g->points >= 8 ? 1 : 0;
	if (!level) return;
	fill_rect(x, y, 240, 160, level == 1 ? rgba(100, 34, 3, 80) : rgba(18, 8, 70, 145));
	Sprite *rock = sprite_get(SPR_EFFECT, BN6_DEBRIS_ART);
	for (int i = 0; i < 9; ++i) {
		int u = i * 22, v = 12 + (i * 13 % 15);
		sprite_draw_frame(rock, 0, 0, x + u, y + v, i % 2, 0, 0);
		if (level == 2) sprite_draw_frame(rock, 0, 0, x + u, y + 163 - i % 3, i % 2, 0, 0);
	}
	for (int j = 0; j < level * 4; ++j)
		sprite_draw_frame(rock, j % 2, 0, x + 5 + j % 3 * 5, y + 49 + j * 14, j % 2, 0, 0);
}

static void dig_wave(const DenGame *g, int x, int y) {
	if (!g->dust || !g->gain) return;
	int t = 29 - g->dust;
	if (g->chain > 1 && t < 18) {
		int h = 2 + t * (18 - t) / 6;
		for (int k = 0; k < h; ++k) {
			int u = x + 3 * t - k / 3;
			fill_rect(u, y - k, 5, 1, LOOK_GOLD);
			fill_rect(u + 3, y - k, 2, 1, LOOK_PAGE);
		}
	}
	char text[12];
	snprintf(text, sizeof text, "+%dm", g->gain);
	look_text(x + 16, y - 28 - t, text, g->chain ? LOOK_GOLD : LOOK_PAGE, LOOK_NAVY_LO, TEXT_CENTER);
	shine(x, y - 7, t);
}

static void dig_key(const DenGame *g, int x, int y) {
	if (g->finish || g->close || g->phase < 0 || g->phase > BEAT + GRACE || g->tapped) return;
	bool lit = den_game_window(g);
	int k = x - control_key_width(BTN_A) / 2;
	int offset = lit ? 0 : abs(g->phase - BEAT) / 2;
	int v = y + (lit ? 121 : 124);
	for (int i = -1; i <= 1; i += 2) {
		int u = x + i * (x - k + 6 + offset);
		fill_rect(u - 3, v + 5, 7, 3, LOOK_NAVY_LO);
		fill_rect(u - 2, v + 5, 5, 2, lit ? LOOK_GOLD : LOOK_PAGE);
	}
	control_key(k, v, BTN_A, lit);
}

static void clearing(const DenGame *g, int x, int y) {
	int d = g->phase - BEAT, tx = x + 126, ty = y + 108;
	strata(g, x, y);
	oval(x + 83, ty + 2, 23, rgba(22, 94, 51, 166));
	oval(tx, ty + 1, 15, rgba(201, 140, 62, 255));
	oval(tx, ty, 12, rgba(106, 65, 38, 255));
	oval(tx, ty - 1, 9, rgba(73, 42, 48, 255));
	sprite_draw_frame(sprite_get(SPR_EFFECT, BN6_DEBRIS_ART), 1, 0, tx, ty - 2, false, 0, 0);
	anim_portrait(&g->host, x + 83, y + 90, 39, virus_palette(DIG, partner_form_now(DIG)), 255);
	if (!g->finish || g->finish < 13) spray(tx, ty, d + g->finish, false);
	dig_wave(g, tx, ty);
	dig_key(g, tx, y);
	vein(g, x + 188, y + 19);
}

static void ripple(int x, int y, int t) {
	if (t < 0 || t >= 22) return;
	int w = 3 + t, h = 1 + t / 4;
	SDL_Color c = rgba(128, 233, 255, 220 - 10 * t);
	SDL_Rect r[8] = {
		{ x - w / 2, y - h, w, 1 },
		{ x - w / 2, y + h, w, 1 },
		{ x - w - 1, y - 1, 2, 3 },
		{ x - w * 3 / 4 - 2, y - h + 1, 5, 1 },
		{ x - w * 3 / 4 - 2, y + h - 1, 5, 1 },
		{ x + w - 1, y - 1, 2, 3 },
		{ x + w * 3 / 4 - 2, y - h + 1, 5, 1 },
		{ x + w * 3 / 4 - 2, y + h - 1, 5, 1 },
	};
	fill_rects(r, 8, c);
}

static void shots(const DenGame *g, int x, int v, int tx, int ty) {
	if (g->shot < 1 || g->shot > g->flight + 6) return;
	int start = x + MUZZLE;
	shine(start, v - 13, g->shot);
	for (int k = 0; k < 3; ++k) {
		int age = g->shot - 1 - k * 3;
		if (age < 0 || age > g->flight) continue;
		int u = start - age * (start - tx) / g->flight;
		int y = v - 13 + age * (ty - v + 13) / g->flight;
		fill_rect(u + 1, y - 1, 13, 3, rgba(246, 99, 32, 175));
		fill_rect(u - 3, y - 2, 9, 5, LOOK_ORANGE);
		fill_rect(u - 2, y - 3, 5, 7, LOOK_GOLD);
		fill_rect(u - 2, y - 1, 8, 3, LOOK_PAGE);
	}
}

static void crystal(const DenGame *g, int lane, int x, int v) {
	const DenCrystal *c = &g->row[lane];
	if (!c->travel || g->finish) return;
	int a = 3 * c->age % c->travel;
	int u = x + 23 + CHANNEL * c->age / c->travel;
	int y = v - a * (c->travel - a) * 32 / (c->travel * c->travel);
	if (c->splash) {
		spray(u, v, c->splash, true);
		if (c->broken) shine(u, y - 12, c->splash);
		if (c->broken && c->pair) shine(u - 17, y - 8, c->splash);
	} else {
		ripple(u - 36 * a / c->travel, v + 1, a / 5);
		if (c->pair) {
			anim_draw(&g->gem, u - 16, y, false, 0, FX_FLASH);
			fill_rect(u - 10, y - 13, 6, 2, LOOK_GOLD);
		}
		gem(g, u, y);
	}
	if (lane == g->lane) shots(g, x, v, u, y - 12);
}

/* Moonlight through the trees. The reflection breaks into shorter
 * strokes towards the near bank, well behind the live track. */
static void reflections(int x, int y, int time) {
#if defined(__3DS__) || defined(__PSP__)
	SDL_Rect lo[32], hi[32];
	int nlo = 0, nhi = 0;
	for (int i = 0; i < 80; i += 3) {
		int d = time / 2 + i * 31, v = 31 + (i * 13 + time / 9) % 87;
		int w = 3 + abs(d % 24 - 12);
		int u = 67 + (i * 37 % 31 - 15) * v / 64 + abs(d % 38 - 19);
		SDL_Rect r = { x + u, y + v, w, 1 };
		if (w < 9) lo[nlo++] = r;
		else hi[nhi++] = r;
	}
	fill_rects(lo, nlo, rgba(102, 207, 255, 42));
	fill_rects(hi, nhi, rgba(102, 207, 255, 68));
#else
	for (int i = 0; i < 80; ++i) {
		int d = time / 2 + i * 31, v = 31 + (i * 13 + time / 9) % 87;
		int w = 3 + abs(d % 24 - 12);
		int u = 67 + (i * 37 % 31 - 15) * v / 64 + abs(d % 38 - 19);
		fill_rect(x + u, y + v, w, 1, rgba(102, 207, 255, 17 + w * 4));
	}
#endif
	for (int k = 0; k < 3; ++k) {
		int t = (time + 27 * k) % 80;
		ripple(x + 36 + k * 48, y + 30 + k * 34, t / 2);
	}
}

static void pool(const DenGame *g, int x, int y) {
	reflections(x, y, g->time);
	for (int i = 0; i < 3; ++i) {
		int v = y + 55 + i * LANE;
		bool live = g->row[i].travel && !g->row[i].splash && !g->finish;
		if (live) fill_rect(x + 8, v - 19, 162, 26, rgba(28, 228, 246, 40));
		SDL_Rect shim[17];
		for (int j = 0; j < 17; ++j) {
			int u = (j * 10 + g->time / 3) % 165;
			shim[j] = (SDL_Rect){ x + 6 + u, v + 6, live ? 7 : 4, 1 };
		}
		fill_rects(shim, 17, rgba(107, 227, 255, live ? 222 : 86));
		if (live) look_pointer(x + 3, v - 12, 6, false, LOOK_GOLD);
		crystal(g, i, x, v);
		oval(x + 198, v + 10, 23, i == g->lane ? LOOK_EDGE : rgba(16, 44, 99, 231));
		oval(x + 198, v + 8, 21, i == g->lane ? LOOK_EDGE_HI : rgba(34, 81, 137, 231));
	}
	int v = y + 55 + g->lane * LANE + g->glide;
	oval(x + 198, v + 8, 15, rgba(0, 44, 64, 144));
	anim_draw(&g->host, x + 198, v + 9, true, virus_palette(RALLY, partner_form_now(RALLY)), 0);
	/* Follow the body even during its glide. At the ends, show
	 * only the direction that actually accepts an input. */
	int bob = abs(g->time % 32 - 16) / 7;
	if (den_game_move(g, -1)) look_vertical_arrow(x + 194, v - 52 - bob, false);
	if (den_game_move(g, 1)) look_vertical_arrow(x + 194, v + 18 + bob, true);
	if (den_game_fire(g)) {
		int w = control_key_width(BTN_A);
		control_key(x + 168 - w, v - (w > 24 ? 38 : 20), BTN_A, true);
	}
}

static void score(const DenGame *g, int x, int y) {
	if (g->finish >= AGAIN) {
		int done = x + 230 - control_hint_width(BTN_B, "DONE");
		int again = done - 9 - control_hint_width(BTN_A, "AGAIN");
		const char *title = g->record ? "NEW BEST" : "RESULT";
		look_band(x, y, 240, again - x > 20 + look_title_width(title) ? title : "END");
		control_hint(again, y + 1, BTN_A, "AGAIN");
		control_hint(done, y + 1, BTN_B, "DONE");
		return;
	}
	if (g->ai != DIG && g->ai != RALLY) return;
	bool dig = g->ai == DIG;
	look_band(x, y, 240, den_game_name(g->ai));
	char line[16];
	int quit = x + 230 - control_hint_width(BTN_B, "QUIT");
	control_hint(quit, y + 1, BTN_B, "QUIT");
	snprintf(line, sizeof line, "%d%s", g->points, dig ? "m" : "");
	look_text(x + (dig ? 83 : 98), y + 1, line, LOOK_GOLD, LOOK_GREEN_LO, TEXT_LEFT);
	if (dig) {
		fill_rect(quit - 53, y + 1, 46, 12, LOOK_BAND);
		for (int k = 0; k < SWINGS; ++k)
			fill_rect(quit - 50 + k * 7, y + 4, 5, 6, k < SWINGS - g->swings ? LOOK_PAGE : LOOK_GREEN_LO);
	} else {
		int left = (RALLY_TIME - g->elapsed + 59) / 60;
		snprintf(line, sizeof line, "%ds", left);
		fill_rect(quit - 36, y + 1, 34, 13, LOOK_BAND);
		look_text(quit - 6, y + 1, line, left <= 5 ? LOOK_GOLD : LOOK_PAGE, LOOK_GREEN_LO, TEXT_RIGHT);
		if (g->chain >= 3) {
			snprintf(line, sizeof line, "x%d", den_game_multiplier(g));
			look_text(x + 14, y + 135, line, LOOK_GOLD, LOOK_NAVY_LO, TEXT_LEFT);
		}
	}
}

static void result(const DenGame *g, int x, int y) {
	bool dig = g->ai == DIG;
	int cx = x + (dig ? 135 : 85);
	int best = dig ? profile.dig_best : profile.rally_best;
	const char *unit = dig ? "m" : "";
	char line[24];
	snprintf(line, sizeof line, "%d%s", g->points, unit);
	int top = y + (dig ? 40 : 52);
	look_text(cx, top, line, LOOK_GOLD, LOOK_NAVY_LO, TEXT_CENTER);
	snprintf(line, sizeof line, "BEST %d%s", best, unit);
	look_caps(cx - look_caps_width(line) / 2, top + 16, line, LOOK_PAGE, LOOK_NAVY_LO);
	if (dig && g->points >= RARE_DEPTH) {
		look_caps(cx - look_caps_width("RARE FIND") / 2, top - 10, "RARE FIND", LOOK_GOLD, LOOK_NAVY_LO);
		gem(g, x + 126, y + 93 - abs(g->time % 48 - 24) / 6);
		shine(x + 138, y + 78, g->time % 44);
	}
}

static void celebration(const DenGame *g, int x, int y) {
	int u = x + (g->ai == DIG ? 83 : 199), v = y + (g->ai == DIG ? 66 : 44 + g->lane * LANE);
	Sprite *s = sprite_get(SPR_ATTACK, BN6_BATTLE_ROLL);
	for (int k = 0; k < 3; ++k) {
		int t = (g->time + k * 26) % 78;
		if (t > 59) continue;
		int dir = g->ai == DIG ? k - 2 : k - 1;
		sprite_draw_frame(s, 4, 0, u + dir * (17 + t / 4), v - t / 2, false, 0, FX_HALF);
	}
	for (int k = 0; k < 9; ++k) shine(x + 29 + k * 101 % 181, y + 34 + k * 13 % 75, (g->time + 27 * k) % 84);
	if (g->finish >= AGAIN) result(g, x, y);
}

void den_game_picture(const DenGame *g, int x, int y) {
	int n = g->close ? WIPE - g->close : g->time;
	if (n < WIPE) den_walk_draw();
	int w = n < WIPE ? 240 * n / WIPE : 240;
	if (!w) return;
	SDL_Rect box = { x, y, w, 160 };
	gfx_clip(&box);
	if (g->ai == DIG || g->ai == RALLY) {
		field(g, x, y);
		if (g->ai == DIG) clearing(g, x, y);
		else pool(g, x, y);
		if (g->finish) celebration(g, x, y);
	} else den_story_picture(g, x, y);
	score(g, x, y);
	if (w < 240) {
		fill_rect(x + w - 6, y, 6, 160, LOOK_EDGE);
		fill_rect(x + w - 3, y, 2, 160, LOOK_PAGE);
	}
	gfx_clip(NULL);
}
