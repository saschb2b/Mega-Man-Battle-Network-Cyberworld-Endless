/* Each visit has its own camera. In the manor the whole wall is a
 * puzzle. In the castle the spacing of the posts shows the two cuts.
 * The aquarium is a ring of callers around a shared target. */
#include "den_game.h"

#include <stdlib.h>
#include "backdrop.h"
#include "bn6.h"
#include "bn6_expression.h"
#include "bn6_families.h"
#include "bn6_panels.h"
#include "controls_prompt.h"
#include "pet_look.h"
#include "platform.h"
#include "run.h"

#define INK rgba(19, 13, 51, 255)
#define BRASS rgba(208, 124, 54, 255)

static void scenery(const DenGame *g, int x, int y) {
	static Backdrop b = { .id = -1 };
	static SDL_Texture *tex;
	static int lost, last_id = -1, last_step = -1, last_pan = -1, last_d = -1;
	static unsigned last_gen;
	int area = g->ai == MANOR ? BIOME_GRAVEYARD : g->ai == CASTLE ? BIOME_SKY : BIOME_AQUARIUM_COMP;
	if (g->ai == PINBALL) area = BIOME_JUDGE_COMP;
	if (g->ai == LUNCH) area = BIOME_ROBOT_COMP;
	int id = biome_backdrop(area, 0);
	if (b.id != id) backdrop_load(&b, id);
	if (!tex || lost != P.textures_lost) {
		lost = P.textures_lost;
		tex = SDL_CreateTexture(P.renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, 240, 160);
		last_id = -1;
	}
	if (!tex || b.id < 0) { fill_rect(x, y, 240, 160, INK); return; }
	int d = g->ai == MANOR ? 4 : g->ai == CASTLE ? 2 : 7;
	int pan = g->ai == PINBALL ? (int)g->pin.scroll / 3 : 0;
#if defined(__3DS__) || defined(__PSP__)
	int step = (g->time / 4) * 2;
#else
	int step = g->time / 2;
#endif
	unsigned gen = lcd_canvas_gen();
	if (id != last_id || step != last_step || pan != last_pan || d != last_d || gen != last_gen) {
		void *px;
		int pitch;
		if (SDL_LockTexture(tex, NULL, &px, &pitch)) { fill_rect(x, y, 240, 160, INK); return; }
		uint8_t dim[160];
		for (int v = 0; v < 160; ++v) dim[v] = (uint8_t)(d + v / 24);
		backdrop_draw(&b, step, 0, pan, dim, 1, px);
		lcd_canvas_pixels(px, 240 * 160);
		/* A padded SDL row needs the same expansion as a packed image,
		 * working upwards so no unread row is overwritten. */
		int row = 240 * (int)sizeof(uint32_t);
		if (pitch != row) {
			uint8_t *p = px;
			for (int v = 159; v > 0; --v) SDL_memmove(p + pitch * v, p + row * v, row);
		}
		SDL_UnlockTexture(tex);
		last_id = id; last_step = step; last_pan = pan; last_d = d; last_gen = gen;
	}
	SDL_Rect dst = { x, y, 240, 160 };
	SDL_RenderCopy(P.renderer, tex, NULL, &dst);
}

static void caption(int x, int y, const char *s, SDL_Color c) {
	look_caps(x - look_caps_width(s) / 2, y, s, c, INK);
}

static void glint(int x, int y, int age) {
	Sprite *a = sprite_get(SPR_HIT, BN6_FX_SPARKLE);
	if (age >= 0 && age / 2 < sprite_frame_count(a, 8)) sprite_draw_frame(a, 8, age / 2, x, y, false, 0, 0);
}

static bool live(const DenGame *g) { return !g->close && !g->finish && g->phase >= 0; }

static int palette(const DenGame *g) {
	return virus_palette(g->ai, partner_form_now(g->ai));
}

static void spark(int x, int y, int age) {
	sprite_draw_frame(sprite_get(SPR_OBJECT, BN6_FLAME_SPRITE), 0, age / 4 % 4, x, y, false, 0, FX_HALF);
}

static void lamp(int x, int y, bool lit, bool marked, int t) {
	SDL_Color rim = marked ? LOOK_GOLD : rgba(121, 92, 173, 255);
	SDL_Color pane = lit ? rgba(255, 195 + abs(t % 30 - 15) * 3, 83, 255) : rgba(51, 45, 99, 255);
	fill_rect(x - 13, y + 10, 26, 3, INK);
	fill_rect(x - 12, y - 7, 24, 18, rim);
	fill_rect(x - 9, y - 10, 18, 5, rim);
	fill_rect(x - 5, y - 12, 10, 3, rim);
	fill_rect(x - 10, y - 6, 20, 16, INK);
	fill_rect(x - 8, y - 8, 16, 5, INK);
	fill_rect(x - 8, y - 5, 16, 14, pane);
	fill_rect(x - 5, y - 7, 10, 3, pane);
	if (lit) {
		fill_rect(x - 7, y + 2, 14, 7, LOOK_PAGE);
		spark(x, y + 6, t);
	} else {
		fill_rect(x - 1, y - 7, 2, 17, INK);
		fill_rect(x - 9, y, 18, 2, INK);
	}
	fill_rect(x - 13, y + 10, 26, 1, lit ? LOOK_GOLD : rim);
}

static void selection(int x, int y, bool move, const DenManor *m) {
	for (int d = -1; d <= 1; d += 2) {
		for (int v = -1; v <= 1; v += 2) {
			int u = x + d * 30, w = y + v * 29;
			fill_rect(u - (d > 0 ? 8 : 0), w - 1, 9, 3, LOOK_PAGE);
			fill_rect(u - 1, w - (v > 0 ? 8 : 0), 3, 9, LOOK_PAGE);
		}
	}
	if (!move) return;
	if (m->col) look_arrow(x - 39, y - 4, false);
	if (m->col < 2) look_arrow(x + 30, y - 4, true);
	if (m->row) look_vertical_arrow(x - 4, y - 38, false);
	if (m->row < 2) look_vertical_arrow(x - 4, y + 29, true);
}

static void manor(const DenGame *g, int x, int y) {
	const DenManor *m = &g->manor;
	fill_rect(x, y + 14, 240, 146, rgba(38, 6, 77, 95));
	fill_rect(x + 85, y + 20, 144, 135, rgba(25, 16, 54, 210));
	for (int k = 0; k < 16; ++k) {
		int u = x + 109 + (k % 4) * 32, v = y + 42 + (k / 4) * 30;
		bool on = m->lights & (1u << k);
		bool pick = (unsigned)(k % 4 - m->col) < 2 && (unsigned)(k / 4 - m->row) < 2;
		lamp(u, v, on, pick && !g->finish, g->time + k * 7);
		if (pick && m->cast >= 16) glint(u, v, m->cast - 16);
	}
	bool ready = live(g) && !m->cast;
	int u = x + 125 + 32 * m->col, v = y + 57 + 30 * m->row;
	if (!g->finish) selection(u, v, ready, m);
	anim_draw(&g->host, x + 40, y + 96, false, palette(g), 0);
	for (int i = 0; i < WICKS && !g->finish; ++i) {
		int a = x + 11 + i * 9;
		fill_rect(a, y + 136, 6, 10, INK);
		if (i >= WICKS - m->moves) continue;
		fill_rect(a, y + 137, 5, 8, LOOK_PAGE);
		fill_rect(a + 1, y + 133 - (g->time / 8 + i) % 2, 3, 5, LOOK_ORANGE);
	}
	if (g->finish) return;
	caption(x + 41, y + 30, "LIGHT ALL", LOOK_GOLD);
	if (ready) {
		control_key(x + 39 - control_key_width(BTN_A) / 2, y + 107, BTN_A, true);
		caption(x + 39, y + 122, "FLIP FOUR", LOOK_PAGE);
	}
	if (m->cast && m->cast < 16) {
		int t = m->cast;
		spark(x + 56 + (u - x - 56) * t / 16, y + 80 + (v - y - 80) * t / 16 - t * (16 - t) / 4, t);
	}
}

/* The posts hang from a lacquered gate. The sword hand and blade
 * share a pivot through the entire lift and follow-through. */
static void gate(const DenGame *g, int x, int y) {
	/* Roll the clouds through sunset. */
	for (int i = 0; i < 16; ++i)
		fill_rect(x, y + 14 + i * 8, 240, 8, rgba(143 + 7 * i, 34 + 6 * i, 18, 192 - 5 * i));
	SDL_Rect c1[15], c2[15];
	for (int k = 0; k < 15; ++k) {
		int u = x + (g->time / 2 + k * 83) % 238, t = g->time / 3 + k * 17;
		int v = y + 27 + (t + abs(t % 18 - 9)) % 113;
		c1[k] = (SDL_Rect){ u, v, 3, 1 };
		c2[k] = (SDL_Rect){ u + t / 7 % 2, v + 1, 2, 1 };
	}
	fill_rects(c1, 15, rgba(255, 207, 183, 162));
	fill_rects(c2, 15, rgba(255, 154, 148, 159));
	SDL_Rect brass[36];
	int nb = 0;
	for (int i = 0; i < 2; ++i) {
		int u = x + (i ? 224 : 7);
		fill_rect(u - 2, y + 20, 12, 123, INK);
		fill_rect(u, y + 20, 8, 120, rgba(182, 38, 33, 255));
		fill_rect(u, y + 20, 2, 120, rgba(255, 103, 47, 255));
		for (int j = 0; j < 3; ++j) brass[nb++] = (SDL_Rect){ u - 1, y + 33 + 45 * j, 10, 3 };
	}
	fill_rect(x, y + 17, 240, 12, INK);
	fill_rect(x, y + 20, 240, 7, rgba(169, 31, 33, 255));
	fill_rect(x, y + 21, 240, 1, LOOK_ORANGE);
	for (int k = 0; k < 17; ++k) brass[nb++] = (SDL_Rect){ x + k * 15, y + 26, 5, 4 };
	fill_rect(x, y + 142, 240, 18, INK);
	for (int i = 0; i < 13; ++i) brass[nb++] = (SDL_Rect){ x + i * 20, y + 143, 19, 3 };
	fill_rects(brass, nb, BRASS);
	fill_rect(x + 16, y + 150, 208, 5, rgba(83, 56, 83, 255));
	const DenCastle *c = &g->castle;
	int left = c->limit - c->tick;
	if (left > 0 && !g->finish)
		fill_rect(x + 16, y + 150, 208 * left / c->limit, 5, left < 23 ? LOOK_ORANGE : LOOK_GOLD);
}

static void post(const DenGame *g, int x, int y, int i) {
	const DenCastle *c = &g->castle;
	int n = c->gem[i];
	int t = c->swing - 16;
	bool cut = t >= 0 && (!i || (i == 3 ? c->cut == LONG_CUT : c->cut == WIDE));
	fill_rect(x - 12, y + 9, 24, 5, INK);
	fill_rect(x - 10, y + 10, 20, 2, BRASS);
	if (!n) return;
	if (cut) {
		glint(x, y - 4, t);
		if (t < 14) {
			for (int k = -2; k <= 2; ++k)
				fill_rect(x + k * t, y + t * (t - 13 - k) / 4, 3, 2, k & 1 ? LOOK_GOLD : LOOK_PAGE);
		}
		return;
	}
	int bounce = abs((g->time + 14 * i) % 40 - 20) / 7;
	for (int j = 0; j < n; ++j) {
		int u = x + 17 * j - (n - 1) * 8;
		anim_draw(&g->gem, u, y + 10 - bounce, false, 0, c->tick >= c->limit ? FX_GHOST : 0);
	}
}

static void castle(const DenGame *g, int x, int y) {
	const DenCastle *c = &g->castle;
	gate(g, x, y);
	int dx = c->swing >= 12 && c->swing < 32 ? 16 - abs(19 - c->swing) : 0;
	fill_rect(x + 21, y + 119, 60, 6, INK);
	fill_rect(x + 23, y + 119, 56, 2, BRASS);
	anim_draw(&g->host, x + 50 + dx, y + 115, false, palette(g), 0);
	anim_draw(&c->blade, x + 50 + dx, y + 115, false, palette(g), 0);
	if (g->finish) return;
	SDL_Color line = rgba(255, 230, 154, 147);
	fill_rect(x + 118, y + 48, 2, 78, line);
	fill_rect(x + 119, y + 86, 75, 2, line);
	for (int i = 0; i < 4; ++i) {
		static const int h[] = { 0, -37, 37, 0 };
		post(g, x + 119 + (i == 3 ? 57 : 0), y + 87 + h[i], i);
	}
	if (live(g) && !c->cut && c->tick < c->limit) {
		look_vertical_arrow(x + 88, y + 43, false);
		caption(x + 91, y + 55, "WIDE", LOOK_PAGE);
		look_arrow(x + 202, y + 82, true);
		caption(x + 207, y + 95, "LONG", LOOK_PAGE);
	}
	int t = c->swing - 16;
	if (t >= 0 && t < 8) {
		if (c->cut == WIDE) fill_rect(x + 116 + t, y + 38, 8 - t, 98, LOOK_PAGE);
		else fill_rect(x + 96, y + 84 + t, 104, 8 - t, LOOK_PAGE);
	}
	char s[24];
	if (c->gain) {
		snprintf(s, sizeof s, "+%d", c->gain);
		look_text(x + 157, y + 61 - t / 2, s, LOOK_PAGE, INK, TEXT_CENTER);
	} else if (c->tick >= c->limit) caption(x + 157, y + 56, "MISS", LOOK_GOLD);
	if (g->chain > 1) {
		snprintf(s, sizeof s, "%d CHAIN", g->chain);
		caption(x + 49, y + 130, s, LOOK_GOLD);
	}
}

static void water(int x, int y, int time) {
	fill_rect(x, y + 14, 240, 146, rgba(6, 68, 127, 114));
	SDL_Rect shafts[210], b1[37], b2[16];
	int ns = 0, n1 = 0, n2 = 0;
#if defined(__3DS__) || defined(__PSP__)
	const int jstep = 2, sh = 8, bstep = 2;
#else
	const int jstep = 1, sh = 4, bstep = 1;
#endif
	for (int i = 0; i < 6; ++i) {
		int u = x + i * 51 - 10 + abs((time / 4 + 19 * i) % 68 - 34);
		for (int j = 0; j < 35; j += jstep) shafts[ns++] = (SDL_Rect){ u - j, y + 16 + j * 4, 9 + j / 3, sh };
	}
	fill_rects(shafts, ns, rgba(176, 255, 255, 22));
	for (int i = 0; i < 37; i += bstep) {
		int a = (i * 41 + time / (2 + i % 4)) % 150;
		int u = x + (13 + i * 59 + abs(a % 34 - 17) / 3) % 237, v = y + 162 - a;
		b1[n1++] = (SDL_Rect){ u, v, 2, 2 };
		if (i % 3 == 2) b2[n2++] = (SDL_Rect){ u + 1, v + 1, 3, 3 };
	}
	fill_rects(b1, n1, rgba(184, 255, 244, 138));
	fill_rects(b2, n2, rgba(161, 244, 255, 98));
}

static void shoal_target(const DenGame *g, int x, int y, int dx, int dy) {
	int t = g->school.age;
	if (g->school.mode != ECHO_DONE || t < 7 || t >= 24 || g->finish) return;
	int r = 24 - t;
	sprite_draw_frame(g->host.spr, BN6_FISH_SIGHT, t / 5 % 2, x + 120 + dx * 3 * r, y + 85 + dy * r, false, 0, 0);
}

static void caller(const DenGame *g, int x, int y, int d) {
	const DenSchool *s = &g->school;
	int dx = d == 1 ? 1 : d == 3 ? -1 : 0, dy = d == 2 ? 1 : d == 0 ? -1 : 0;
	int u = x + 120 + dx * 77, v = y + 89 + dy * 41;
	bool lit = !g->finish && (s->mode == ECHO_DONE || (s->flash && s->last == d));
	int h = abs((g->time + 12 * d) % 54 - 27) / 7;
	int t = s->mode == ECHO_DONE ? s->age : 25 - s->flash;
	if (lit) {
		SDL_Color c = s->mode == ECHO_MISS ? LOOK_ORANGE : LOOK_GOLD;
		for (int side = -1; side <= 1; side += 2) {
			fill_rect(u - 25, v + 24 * side, 50, 2, c);
			fill_rect(u + side * 27, v - 21, 2, 43, c);
		}
	}
	int jump = lit && t >= 0 && t < 24 ? t * (24 - t) / 16 : 0;
	anim_draw(g->finish ? &g->host : &s->fish[d], u - dx * jump, v + 19 - h - dy * (jump / 4), dx > 0, palette(g), 0);
	if (lit && t >= 16 && t < 35) glint(u - dx * 29, v - dy * 25, t - 16);
	shoal_target(g, x, y, dx, dy);
	if (live(g) && s->mode == ECHO_REPLY) {
		if (dy) look_vertical_arrow(u - 42, v - 4, dy > 0);
		else look_arrow(u - dx * 37 - 4, v - 4, dx > 0);
	}
}

static void school(const DenGame *g, int x, int y) {
	const DenSchool *s = &g->school;
	water(x, y, g->time);
	for (int d = 0; d < 4; ++d) caller(g, x, y, d);
	if (g->finish) return;
	Sprite *heart = sprite_get(SPR_ATTACK, BN6_BATTLE_ROLL);
	for (int j = 0; j < s->lives; ++j) sprite_draw_frame(heart, 4, 0, x + 16 + j * 16, y + 34, false, 0, FX_HALF);
	if (s->mode == ECHO_DONE && s->age >= 7 && s->age < 32) {
		glint(x + 120, y + 85, s->age - 15);
		return;
	}
	static const char *const prompts[] = { "LISTEN", "WATCH", "ECHO", "MISSED", "IN SYNC" };
	caption(x + 120, y + 77, prompts[s->mode], s->mode == ECHO_REPLY ? LOOK_GOLD : LOOK_PAGE);
	if (s->mode == ECHO_READY) {
		if (live(g)) control_key(x + 120 - control_key_width(BTN_A) / 2, y + 87, BTN_A, true);
	} else {
		int n = s->mode == ECHO_DONE ? s->length : s->index + (s->mode == ECHO_WATCH);
		for (int i = 0; i < s->length; ++i) {
			int u = x + 120 - 4 * s->length + i * 8;
			fill_rect(u, y + 89, 7, 7, INK);
			fill_rect(u + 1, y + 90, 5, 5, i < n ? LOOK_GOLD : LOOK_DIM);
		}
	}
}

static void tally(const DenGame *g, int x, int y) {
	look_band(x, y, 240, den_game_name(g->ai));
	int quit = x + 230 - control_hint_width(BTN_B, "QUIT");
	control_hint(quit, y + 1, BTN_B, "QUIT");
	char s[20];
	if (g->ai == MANOR) snprintf(s, sizeof s, "%d/16", den_window_count(g));
	else snprintf(s, sizeof s, "%d", g->points);
	fill_rect(x + 107, y + 1, 50, 13, LOOK_BAND);
	look_text(x + 111, y + 1, s, LOOK_GOLD, LOOK_GREEN_LO, TEXT_LEFT);
	if (g->ai == CASTLE && !g->finish) {
		snprintf(s, sizeof s, "%d/%d", g->castle.wave + 1, GUARDS);
		caption(x + 198, y + 38, s, LOOK_PAGE);
	}
}

static void award(const DenGame *g, int x, int y) {
	int u = x + (g->ai == MANOR ? 157 : g->ai == CASTLE ? 154 : 120);
	int v = y + (g->ai == SCHOOL ? 86 : 83);
	for (int i = 0; i < 9; ++i) glint(x + 23 + i * 77 % 211, y + 38 + i * 17 % 105, (g->time + i * 34) % 86);
	if (g->finish < AGAIN) return;
	char score[24];
	if (g->ai == MANOR) {
		u = x + 42;
		v = y + 118;
		caption(u, y + 31, g->hits == 16 ? "ALL LIT" : "WICK OUT", LOOK_GOLD);
	} else if (g->ai == PINBALL || g->ai == LUNCH || g->ai == BOUNCE) {
		if (g->ai == PINBALL) snprintf(score, sizeof score, "%d/%d GATES", g->pin.gates, PIN_COURTS);
		else if (g->ai == LUNCH) snprintf(score, sizeof score, "%d PERFECT", g->hits);
		else snprintf(score, sizeof score, "%d/%d HOPS", g->hits, FLOATS);
		if (g->ai == LUNCH) { u = x + 143; v = y + 86; }
		caption(u, v - 26, score, LOOK_PAGE);
	} else if (g->ai == CASTLE) {
		snprintf(score, sizeof score, "%d/%d CLEAN", g->hits, GUARDS);
		caption(u, v - 28, score, LOOK_PAGE);
	}
	look_box(u - 38, v - 16, 76, 35, LOOK_NAVY_LO);
	snprintf(score, sizeof score, "%d", g->points);
	look_text(u, v - 11, score, LOOK_GOLD, INK, TEXT_CENTER);
	snprintf(score, sizeof score, "BEST %d", den_game_best(g->ai));
	caption(u, v + 6, score, LOOK_PAGE);
}

void den_story_picture(const DenGame *g, int x, int y) {
	scenery(g, x, y);
	if (g->ai == MANOR) manor(g, x, y);
	else if (g->ai == CASTLE) castle(g, x, y);
	else if (g->ai == SCHOOL) school(g, x, y);
	else if (g->ai == PINBALL) den_pin_picture(g, x, y);
	else den_trip_picture(g, x, y);
	if (g->finish < AGAIN) tally(g, x, y);
	if (g->finish) award(g, x, y);
}
