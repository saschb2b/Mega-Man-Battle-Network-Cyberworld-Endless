/* capsule.h: the capsule's picture, its shape, the song's line and the lines
 * of news. The player it opens to is capsule_player.c's. */
#include "capsule_state.h"

#include <string.h>

#include "capsule_text.h"
#include "controls.h"
#include "controls_glyph.h"
#include "controls_prompt.h"
#include "display.h"
#include "emu.h"
#include "gfx.h"
#include "jukebox_draw.h"
#include "pet_look.h"
#include "pet_player.h"
#include "pixfont.h"
#include "platform.h"
#include "run_music.h"
#include "touch.h"

#define NONE (SDL_Color){ 0, 0, 0, 0 }
#define ROUND 5          /* a corner's rows that stand in */
#define EDGE 6           /* what it holds stands in from its round ends */
#define GAP 5
#define NOTE_W 6
#define BARS_W (3 * CAPSULE_BARS - 1)
#define TEXT_Y 4         /* a line's capitals, down from its top */
#define WORDS_X (CAPSULE_ICON_X + 23 + GAP)   /* an alert's, beside its icon */

/* ---- its shape ---- */

/* A box with round corners, `in` how far each of a corner's rows stands in */
static void rounded(SDL_Rect r, const uint8_t in[ROUND], SDL_Color c) {
	SDL_Rect rows[2 * ROUND + 1];
	int n = 0, tall = r.h / 2 < ROUND ? r.h / 2 : ROUND;
	for (int i = 0; i < tall; ++i) {
		rows[n++] = (SDL_Rect){ r.x + in[i], r.y + i, r.w - 2 * in[i], 1 };
		rows[n++] = (SDL_Rect){ r.x + in[i], r.y + r.h - 1 - i, r.w - 2 * in[i], 1 };
	}
	rows[n++] = (SDL_Rect){ r.x, r.y + tall, r.w, r.h - 2 * tall };
	fill_rects(rows, n, c);
}

static SDL_Rect inside(SDL_Rect r, int by) { return (SDL_Rect){ r.x + by, r.y + by, r.w - 2 * by, r.h - 2 * by }; }

void capsule_shape(SDL_Rect r, SDL_Color rim) {
	static const uint8_t edge[ROUND] = { 5, 3, 2, 1, 1 }, line[ROUND] = { 4, 2, 1, 1, 0 }, ground[ROUND] = { 3, 1, 1, 0, 0 };
	rounded(r, edge, LOOK_CARD_DARK);
	rounded(inside(r, 1), line, rim);
	rounded(inside(r, 2), ground, LOOK_NAVY_LO);
}

static SDL_Color faded(SDL_Color c, int alpha) { c.a = (Uint8)alpha; return c; }

void capsule_veil(SDL_Rect r, int up) {
	if (up < 255) rounded(inside(r, 2), (const uint8_t[ROUND]){ 0 }, faded(LOOK_NAVY_LO, 255 - up));
}

/* ---- its button ---- */

/* Small, on a line: the button's glyph or name, a tap's word under the
 * touch controls, nothing where it has none; its width */
static int key_small(int x, int y, bool draw, int alpha) {
	int style;
	const char *name = touch_shown() ? capsule_tap : controls_binding(BTN_CAPSULE, &style);
	int glyph = touch_shown() ? 0 : controls_glyph(style, name);
	if (glyph && draw && alpha > 200) controls_glyph_draw(x, y, glyph, name, true, false);
	else if (!glyph && draw) look_caps(x, y + 1, name, faded(LOOK_EDGE_HI, alpha), NONE);
	return glyph ? GLYPH_SMALL : look_caps_width(name);
}

/* ---- the song's line ---- */

int capsule_song_width(bool title) {
	int song = pet_player()->song;
	if (!title || song < 0) return CAPSULE_REST_W;
	int w = 2 * EDGE + NOTE_W + BARS_W + 3 * GAP + pixfont_width(jukebox_songs[song].title, 1) + key_small(0, 0, false, 0);
	return w + (w & 1);
}

void capsule_marks(SDL_Rect box, const CapsuleMarks *m) {
	int in = EDGE + 2 * m->open / 256, down = TEXT_Y + 3 * m->open / 256;
	SDL_Color gold = faded(m->on ? LOOK_GOLD : LOOK_SHADE, m->alpha), dim = faded(LOOK_SHADE, m->alpha);
	jukebox_note(box.x + in, box.y + down - 1, gold);
	SDL_Rect under[CAPSULE_BARS], lit[CAPSULE_BARS];
	int foot = box.y + down + CAPSULE_BAR_MOST;
	for (int b = 0; b < CAPSULE_BARS; ++b) {
		int x = box.x + box.w - in - BARS_W + 3 * b;
		under[b] = (SDL_Rect){ x, foot - CAPSULE_BAR_MOST, 2, CAPSULE_BAR_MOST - m->bar[b] };
		lit[b] = (SDL_Rect){ x, foot - m->bar[b], 2, m->bar[b] };
	}
	fill_rects(under, CAPSULE_BARS, dim);
	fill_rects(lit, CAPSULE_BARS, gold);
}

static void title(int x, int y) {
	int song = pet_player()->song, t = CAPSULE_TITLE - cap.title - CAPSULE_LATE;
	int alpha = t < CAPSULE_COMES ? t * 255 / CAPSULE_COMES : cap.title < CAPSULE_GOES ? cap.title * 255 / CAPSULE_GOES : 255;
	if (!cap.title || song < 0 || alpha <= 0) return;
	const char *name = jukebox_songs[song].title;
	x += EDGE + NOTE_W + GAP;
	pixfont_draw(x, y + TEXT_Y, name, faded(LOOK_TEXT, alpha), NONE, PIXFONT_LEFT, 1);
	key_small(x + pixfont_width(name, 1) + GAP, y + TEXT_Y, true, alpha);
}

/* ---- a line of news ---- */

static int mark_width(CapsuleMark mark) { return mark == CAPSULE_PLAIN ? 0 : (mark == CAPSULE_WARN ? 2 : mark == CAPSULE_NOTE ? NOTE_W : 7) + GAP; }

static int line_width(const CapsuleLine *l) {
	int w = 2 * EDGE + 2 + mark_width(l->mark) + pixfont_width(l->text, 1);
	if (l->label) w += look_caps_width(l->label) + GAP;
	if (l->value[0]) w += pixfont_width(l->value, 1) + GAP;
	w += w & 1;
	return w < CAPSULE_MOST ? w : CAPSULE_MOST;
}

static SDL_Color line_rim(CapsuleMark mark) {
	return mark == CAPSULE_CHECK ? LOOK_GREEN_HI : mark == CAPSULE_WARN ? LOOK_ORANGE : mark == CAPSULE_NOTE ? LOOK_GOLD : LOOK_EDGE;
}

static void line_draw(const CapsuleLine *l, int x, int y) {
	SDL_Color c = line_rim(l->mark);
	x += EDGE + 1;
	if (l->mark == CAPSULE_CHECK) pixfont_draw(x, y + TEXT_Y, PIXFONT_CHECK, c, NONE, PIXFONT_LEFT, 1);
	else if (l->mark == CAPSULE_NOTE) jukebox_note(x, y + TEXT_Y - 1, c);
	else if (l->mark == CAPSULE_WARN) {
		fill_rect(x, y + TEXT_Y, 2, 4, c);
		fill_rect(x, y + TEXT_Y + 5, 2, 2, c);
	}
	x += mark_width(l->mark);
	if (l->label) {
		look_caps(x, y + TEXT_Y + 1, l->label, LOOK_GOLD, NONE);
		x += look_caps_width(l->label) + GAP;
	}
	pixfont_draw(x, y + TEXT_Y, l->text, LOOK_TEXT, NONE, PIXFONT_LEFT, 1);
	if (l->value[0]) pixfont_draw(x + pixfont_width(l->text, 1) + GAP, y + TEXT_Y, l->value, LOOK_GOLD, NONE, PIXFONT_LEFT, 1);
}

void capsule_say(const char *name, const CapsuleLine *line, int frames) {
	capsule_post(&(CapsuleNews){ .name = name, .w = line_width(line), .h = CAPSULE_LINE_H, .frames = frames, .read = frames / 3,
		.rim = line_rim(line->mark), .line = *line });
}

void capsule_saved(void) {
	CapsuleLine line = { .mark = CAPSULE_CHECK };
	SDL_strlcpy(line.text, capsule_saved_words(), sizeof line.text);
	capsule_say("saved", &line, 150);
}

void capsule_line_draw(int x0, int y0, const CapsuleLine *line, int t, int frames) {
	int left = frames - t, off = t < 8 ? 8 - t : left < 8 ? 8 - left : 0;
	int w = line_width(line), y = y0 + 2 - off * off / 3;
	platform_detail_begin();
	gfx_clip(&(SDL_Rect){ x0, y0, CORE_W, CORE_H });
	capsule_shape((SDL_Rect){ x0 + (CORE_W - w) / 2, y, w, CAPSULE_LINE_H }, line_rim(line->mark));
	line_draw(line, x0 + (CORE_W - w) / 2, y);
	gfx_clip(NULL);
}

/* ---- an alert ---- */

static int does_width(const char *verb) {
	int key = touch_shown() ? look_caps_width(capsule_tap) : control_key_width(BTN_CAPSULE), word = look_caps_width(verb);
	return key > word ? key : word;
}

int capsule_alert_width(const char *heading, const char *name, const char *verb) {
	int top = look_caps_width(heading), word = pixfont_width(name, 1);
	int w = WORDS_X + (top > word ? top : word) + GAP + does_width(verb) + EDGE + 1;
	w += w & 1;
	return w < CAPSULE_ALERT_MOST ? w : CAPSULE_ALERT_MOST;
}

void capsule_alert_words(int x, int y, int w, const char *heading, const char *name, const char *verb) {
	look_caps(x + WORDS_X, y + 6, heading, LOOK_GOLD, NONE);
	pixfont_draw(x + WORDS_X, y + 15, name, LOOK_TEXT, NONE, PIXFONT_LEFT, 1);
	int wide = does_width(verb), mid = x + w - EDGE - 1 - wide + wide / 2;
	if (touch_shown()) look_caps(mid - look_caps_width(capsule_tap) / 2, y + 7, capsule_tap, LOOK_EDGE_HI, NONE);
	else control_key(mid - control_key_width(BTN_CAPSULE) / 2, y + 3, BTN_CAPSULE, false);
	look_caps(mid - look_caps_width(verb) / 2, y + 17, verb, LOOK_EDGE_HI, NONE);
}

void capsule_alert_draw(int x, int y, const char *heading, const char *name, const char *verb) { capsule_alert_words(x, y, cap.grown.w, heading, name, verb); }

/* ---- the frame ---- */

static SDL_Rect within;   /* its ground, less what is off the picture */

bool capsule_window(const SDL_Rect *r) {
	SDL_Rect part = within;
	bool any = !r || SDL_IntersectRect(r, &within, &part);
	if (any) gfx_clip(&part);
	return any;
}

/* How far up what it holds is, of 255 */
static int up(void) {
	int in = (cap.t - CAPSULE_LATE) * 255 / CAPSULE_COMES;
	in = in < 0 ? 0 : in > 255 ? 255 : in;
	return cap.go ? in * cap.go / CAPSULE_GOES : in;
}

/* ... the song's note and level: they stay as its line opens to the player
 * and shuts, and as the box itself comes and goes */
static void song_marks(SDL_Rect box) {
	int show = cap.show == CAPSULE_NONE ? cap.was : cap.show;
	if (show != CAPSULE_REST && show != CAPSULE_OPENED) return;
	int way = cap.t * 256 / 10;
	if (way > 256) way = 256;
	bool opened = cap.show == CAPSULE_OPENED, shuts = cap.show == CAPSULE_REST && cap.was == CAPSULE_OPENED;
	bool stays = cap.show == CAPSULE_NONE || cap.was != CAPSULE_TELLS;
	CapsuleMarks m = { .open = opened ? way : shuts ? 256 - way : 0, .alpha = stays && !cap.go ? 255 : up(), .on = pet_player()->song >= 0 };
	memcpy(m.bar, cap.bar, sizeof m.bar);
	capsule_marks(box, &m);
}

void capsule_draw(void) {
	SDL_Rect core = { P.core_x, P.core_y, CORE_W, CORE_H }, box = capsule_box(), in = inside(box, 2);
	if (P.frame > cap.frame + 1 || (cap.show == CAPSULE_NONE && box.y + box.h <= core.y) || display_film_bare()) return;
	/* (at rest it takes no finer grid: that copies the picture each frame, for as long as the song plays) */
	if (cap.show != CAPSULE_REST || cap.title) platform_detail_begin();
	if (cap.dim > 0) fill_rect(core.x, core.y, core.w, core.h, rgba(0, 0, 0, cap.dim));
	gfx_clip(&core);
	SDL_Color rim = cap.show == CAPSULE_TELLS ? cap.now.rim : LOOK_EDGE;
	capsule_shape(box, rim);
	if (SDL_IntersectRect(&in, &core, &within)) {
		gfx_clip(&within);
		int x = core.x + cap.grown.x, y = core.y + cap.grown.y, a = up();
		if (cap.show == CAPSULE_TELLS && cap.now.draw) cap.now.draw(x, y, cap.t);
		else if (cap.show == CAPSULE_TELLS) line_draw(&cap.now.line, x, y);
		else if (cap.show == CAPSULE_OPENED) capsule_player_draw(x, y);
		else if (cap.show == CAPSULE_REST) title(x, y);
		bool all = cap.show == CAPSULE_TELLS || cap.show == CAPSULE_OPENED;
		if (all) capsule_veil(box, a);
		song_marks(box);
	}
	gfx_clip(NULL);
}
