/* jukebox_draw.h. */
#include "jukebox_draw.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "gfx.h"
#include "jukebox_text.h"
#include "pet_look.h"

#define W 240
#define H 160
#define LIGHT_OFF rgba(0, 90, 52, 255)
#define NONE (SDL_Color){ 0, 0, 0, 0 }

/* BN6's Library's frame: the song playing on the left in SubChip's flat
 * panel, the section's songs in the screen's one window on the right,
 * its name in the window's band between the page arrows, both to the
 * screen's foot */
#define CARD_X 7
#define BODY_Y 18
#define CARD_W 79
#define BODY_H 134
#define LIST_X 89
#define LIST_W 144
#define LIST_TOP 12   /* the section's name over the songs */
#define ROW_H 16
#define LIGHT_SEGS 6
#define LIGHT_SEG_H 3

/* a game's tag colours, the ROMs screen's cartridges' labels' feet (launcher_art.c): BN6 green, BN5 blue, BN4 red */
static SDL_Color game_color(int game) {
	static const SDL_Color c[JUKE_GAMES] = { { 0, 140, 82, 255 }, { 16, 99, 165, 255 }, { 165, 24, 16, 255 } };
	return c[game >= 0 && game < JUKE_GAMES ? game : 0];
}

static const char *game_tag(int game) { return jukebox_game_tags[game >= 0 && game < JUKE_GAMES ? game : 0]; }

/* a note, 6 x 8 from (x, y) */
void jukebox_note(int x, int y, SDL_Color c) {
	static const char *const rows[8] = { "..####", "..#..#", "..#..#", "..#..#", "..#..#", "###.##", "###.##", ".#...." };
	SDL_Rect px[30];
	int n = 0;
	for (int r = 0; r < 8; ++r)
		for (int i = 0; rows[r][i] && n < 30; ++i)
			if (rows[r][i] == '#') px[n++] = (SDL_Rect){ x + i, y + r, 1, 1 };
	fill_rects(px, n, c);
}

/* The title stands alone. The mode and its tap target stay together
 * below the player while songs are browsed and while they play. */
enum { MODE_H = 32, MODE_GAP = 3 };

SDL_Rect jukebox_mode_rect(void) {
	return (SDL_Rect){ CARD_X, BODY_Y + BODY_H - MODE_H, CARD_W, MODE_H };
}

static void mode(int x, int y, const JukeView *v) {
	SDL_Rect r = jukebox_mode_rect();
	x += r.x;
	y += r.y;
	look_panel(x, y, r.w, r.h);
	look_caps(x + 7, y + 5, "MODE", LOOK_PAGE, NONE);
	look_tag(x + 36, y + 3, 37, 10, "START", LOOK_NAVY_LO);
	look_text(x + r.w / 2, y + 15, jukebox_mode_names[v->mode], LOOK_GOLD, LOOK_PANEL_SHADE, TEXT_CENTER);
}

/* ---- the card: the song playing ---- */

/* the tracks' lights: a column of segments a track, lit to its loudness */
static void lights(int x, int y, int w, const JukeView *v) {
	int n = v->tracks ? v->tracks : JUKE_TRACKS, cw = (w - (n - 1) * 2) / n;
	for (int i = 0; i < n; ++i) {
		/* (by the loudness's root, as a level meter's decibels lean: a quiet track still shows) */
		int lit = v->playing >= 0 ? (int)lroundf(sqrtf((float)v->levels[i] / 255.0f) * LIGHT_SEGS) : 0;
		for (int s = 0; s < LIGHT_SEGS; ++s) {
			int sy = y + (LIGHT_SEGS - 1 - s) * (LIGHT_SEG_H + 1);
			SDL_Color c = s >= lit ? LIGHT_OFF : s >= LIGHT_SEGS - 2 ? LOOK_GOLD : s >= LIGHT_SEGS - 4 ? LOOK_EDGE_HI : LOOK_EDGE;
			fill_rect(x + i * (cw + 2), sy, cw, LIGHT_SEG_H, c);
		}
	}
}

/* Keep the same two lines in the narrow player panel. A word like
 * Transmission or Mr.Weather needs the smaller PET label face. */
static void track_name(int x, int y, int width, const char *name) {
	char first[JUKE_TITLE_MOST + 1];
	snprintf(first, sizeof first, "%s", name);
	char *rest = strchr(first, ' ');
	if (rest) *rest++ = '\0';
	if (look_text_width(first) <= width && (!rest || look_text_width(rest) <= width || strchr(rest, ' ')) &&
	    look_wrapped_lines(name, width) <= 2) {
		look_wrapped(name, x, y, width, 2, LOOK_TEXT, LOOK_PANEL_SHADE);
		return;
	}
	look_caps(x + (width - look_caps_width(first)) / 2, y + (rest ? 4 : 9), first, LOOK_TEXT, LOOK_PANEL_SHADE);
	if (rest) look_caps(x + (width - look_caps_width(rest)) / 2, y + 15, rest, LOOK_TEXT, LOOK_PANEL_SHADE);
}

/* A short gauge per cartridge. Keep a single game's count only once. */
static void gauge(int x, int y, int have, int total) {
	int lit = have * 69 / total;
	for (int k = 0; k < 69; k += 5) {
		fill_rect(x + k, y, 4, 3, LIGHT_OFF);
		if (lit > k) fill_rect(x + k, y, lit - k < 4 ? lit - k : 4, 3, LOOK_EDGE_HI);
	}
}

static void collection(SDL_Rect f, const JukeView *v) {
	int cx = f.x + f.w / 2, n = 0;
	for (int g = 0; g < JUKE_GAMES; ++g) n += v->available[g] != 0;
	look_caps(cx - look_caps_width(jukebox_idle_label) / 2, f.y + 4, jukebox_idle_label, LOOK_PAGE, NONE);
	char count[24];
	snprintf(count, sizeof count, "%d/%d", v->found, v->total);
	int top = f.y + (n == 1 ? f.h / 2 - 18 : 13);
	look_text(cx, top, count, LOOK_GOLD, LOOK_PANEL_SHADE, TEXT_CENTER);
	int step = (f.h - 30) / (n ? n : 1);
	int y = f.y + 30 + (step - 18) / 2;
	for (int g = 0; g < JUKE_GAMES; ++g) {
		if (!v->available[g]) continue;
		if (n == 1) {
			gauge(cx - 34, top + 18, v->found, v->total);
			look_tag(cx - 14, top + 29, 28, 11, game_tag(g), game_color(g));
			return;
		}
		snprintf(count, sizeof count, "%d/%d", v->owned[g], v->available[g]);
		look_tag(f.x + 2, y + 1, 25, 10, game_tag(g), game_color(g));
		look_text(f.x + f.w - 2, y, count, LOOK_PAGE, LOOK_PANEL_SHADE, TEXT_RIGHT);
		gauge(cx - 34, y + 14, v->owned[g], v->available[g]);
		y += step;
	}
}

static void now_playing(SDL_Rect f, const JukeView *v) {
	int x = f.x + 2, w = f.w - 4;
	char title[JUKE_TITLE_MOST + 1];
	JukeSong s = jukebox_entry(v->playing, title);
	look_caps(x, f.y + 3, jukebox_now_label, LOOK_PAGE, NONE);
	track_name(x, f.y + 11, w, s.title);
	look_tag(x, f.y + 39, 25, 10, game_tag(s.game), game_color(s.game));
	char num[16], time[16], loops[32];
	if (s.kind == JUKE_KINDS) snprintf(num, sizeof num, "%s", s.song ? jukebox_mono : jukebox_stereo);
	else jukebox_number_words(num, sizeof num, s.song);
	look_caps(x + 31, f.y + 41, num, LOOK_GOLD, NONE);
	lights(x, f.y + 53, w, v);
	snprintf(time, sizeof time, "%d:%02d", v->seconds / 60, v->seconds % 60);
	jukebox_loops_words(loops, sizeof loops, v->loops);
	look_text(x, f.y + 80, time, LOOK_PAGE, LOOK_PANEL_SHADE, TEXT_LEFT);
	look_caps(x + w - look_caps_width(loops), f.y + 84, loops, LOOK_GOLD, NONE);
}

/* ---- the list: the section's songs ---- */

static SDL_Rect list_field(void) {
	return (SDL_Rect){ LIST_X + LOOK_FRAME, BODY_Y + LOOK_FRAME + LIST_TOP, LIST_W - LOOK_FRAME - LOOK_FRAME_BAR, BODY_H - 2 * LOOK_FRAME - LIST_TOP };
}

SDL_Rect jukebox_row_rect(int i) {
	SDL_Rect f = list_field();
	return (SDL_Rect){ f.x, f.y + i * ROW_H, f.w, ROW_H };
}

SDL_Rect jukebox_turn_rect(int right) { return (SDL_Rect){ right ? LIST_X + LIST_W - 22 : LIST_X, BODY_Y, 22, LOOK_FRAME + LIST_TOP }; }

static void row(int x, int y, int w, int song, bool lit, bool playing) {
	char title[JUKE_TITLE_MOST + 1];
	JukeSong s = jukebox_entry(song, title);
	if (lit) look_cursor(x + 2, y + 4);
	if (playing && look_text_width(s.title) <= w - 24) jukebox_note(x + w - 10, y + 4, LOOK_GOLD);
	else if (playing && !lit) jukebox_note(x + 3, y + 4, LOOK_GOLD);
	look_text(x + 13, y + 1, s.title, playing ? LOOK_GOLD : LOOK_TEXT, LOOK_SHADE, TEXT_LEFT);
}

static void list_panel(int x, int y, const JukeView *v) {
	bool bar = v->n > JUKE_ROWS;
	look_window(x + LIST_X, y + BODY_Y, LIST_W, BODY_H, LIST_TOP, bar);
	/* (the Library's page arrows, where L and R turn to another section) */
	if (v->sections > 1) {
		look_arrow(x + LIST_X + 4, y + BODY_Y + 5, false);
		look_arrow(x + LIST_X + LIST_W - 12, y + BODY_Y + 5, true);
	}
	/* (the section in the band over its songs, between its arrows: its game's tag and its name) */
	if (!v->n) {
		int cx = x + LIST_X + LIST_W / 2;
		look_text(cx, y + BODY_Y + 3, "Recordings", LOOK_TEXT, LOOK_EDGE_LO, TEXT_CENTER);
		sprite_draw_frame(sprite_get(SPR_OBJECT, 2), 0, 0, cx, y + 72, false, 0, 0);
		jukebox_note(cx + 13, y + 49, LOOK_GOLD);
		look_text(cx, y + 75, jukebox_empty, LOOK_GOLD, LOOK_SHADE, TEXT_CENTER);
		for (int k = 0; k < 3; ++k)
			look_text(cx, y + 96 + k * LOOK_LINE, jukebox_find[k], LOOK_TEXT, LOOK_SHADE, TEXT_CENTER);
		return;
	}
	char name[40];
	snprintf(name, sizeof name, "%s %s", game_tag(v->game), v->section ? v->section : "");
	look_text(x + LIST_X + LIST_W / 2, y + BODY_Y + 3, name, LOOK_TEXT, LOOK_EDGE_LO, TEXT_CENTER);
	for (int i = 0; i < JUKE_ROWS && v->top + i < v->n; ++i) {
		SDL_Rect r = jukebox_row_rect(i);
		int song = v->rows[v->top + i];
		row(x + r.x, y + r.y, r.w, song, v->top + i == v->at, song == v->playing);
	}
	if (bar) look_scroll((SDL_Rect){ x + LIST_X, y + BODY_Y, LIST_W, BODY_H }, LIST_TOP, v->top, JUKE_ROWS, v->n);
}

void jukebox_draw_view(int x, int y, const JukeView *v) {
	look_screen(x, y, W, H, jukebox_title);
	bool modes = (v->n || v->playing >= 0) && !v->garden;
	int height = modes ? BODY_H - MODE_H - MODE_GAP : BODY_H;
	SDL_Rect f = look_panel(x + CARD_X, y + BODY_Y, CARD_W, height);
	if (v->playing >= 0) now_playing(f, v);
	else collection(f, v);
	if (modes) mode(x, y, v);
	list_panel(x, y, v);
}
