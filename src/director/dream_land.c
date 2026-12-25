/* dream_land.h. The sky is dream_sky.c's, its figures dream_stars.c's, and
 * a Mettaur moves as one does in the Virus Den (den_motion.c). */
#include "dream_land.h"

#include <stdlib.h>
#include <string.h>

#include "bn6_expression.h"
#include "camp.h"
#include "camp_dreamt.h"
#include "camp_stage.h"
#include "capitals.h"
#include "den_motion.h"
#include "display.h"
#include "doubled.h"
#include "dream_sky.h"
#include "dream_stars.h"
#include "dream_words.h"
#include "emu.h"
#include "pet_look.h"
#include "platform.h"
#include "small_light.h"
#include "text.h"

enum { ONE = 256 };                              /* a dream's place in the row of them */
enum {
	GAP = 200,                                   /* the pixels of sky from one figure to the next, */
	FIGURE_X = (EMU_W - DREAM_FIGURE_W) / 2, FIGURE_Y = 6,
	HOP = 24, HASTE = 14, HOP_HIGH = 22,         /* the frames of a hop, of one with more to come, and how high it goes */
	AHEAD = 2,                                   /* so many of them at most, the pad held */
	STEPS = 5, THERE = 3 * 16,                   /* the pen's steps a frame, and how near its light has come by then (16ths) */
	IRIS = 46, SHUT = 8,                         /* the picture closing on the light, and the dark after it */
};
/* The name in the sky: a letter every so many frames, how long it stands,
 * and it comes apart */
enum { NAME_LETTER = 7, NAME_STANDS = 80, NAME_GOES = 40, NAME_Y = 26, NAME_FROM = 24 };

enum { METTAUR = 1, SEEN = 7 };                  /* (the den's number for one; and as many as the picture has at once) */
enum { TRAIL = 3, LIES_X = 153, LIES_Y = 122 };

static struct {
	int n, at, want;       /* the dreams there are, the one on the fence, the one he is on his way to */
	int way, part;         /* a hop: +1 on or -1 back, and how far it is, 0 none */
	int t, drawn, name;    /* its frames; the steps drawn of that figure; the name's frames, 0 none */
	bool chosen, wakes;
	int shut;              /* the frames it has been closing */
	SDL_Point light, was[TRAIL];   /* in 16ths of a pixel */
	DenMotion met[SEEN];
	uint64_t asked;        /* P.frame + 1 as the pad was read last: one press is one, however many of the game's frames a picture has */
} L;
static int last;           /* the dream he had last this time, */
static int left_at;        /* ... and any time */

void dream_land_asleep(void) { last = CAMP_NONE; L.wakes = false; }
int dream_land_last(void) { return last; }

static int letters(void) { return (int)strlen(dream_land_name); }
static int name_frames(void) { return NAME_FROM + letters() * NAME_LETTER + NAME_STANDS + NAME_GOES; }

/* Whether it all lies there asleep: the last of the story is told, and what
 * drew all this has nothing left to do */
static bool all_drawn(void) { return camp_story_told(CAMP_SHH); }

static int place(void) { return L.at * ONE + L.way * camp_ease(L.part, ONE); }
static int along(void) { return place() * GAP / ONE; }
static int figure_x(int i) { return FIGURE_X + i * GAP - along(); }

/* Where its light goes: to the pen's place in the figure it is at, or is on
 * its way to; once it sleeps it lies in the grass by the fence */
static SDL_Point light_goal(void) {
	int i = L.part ? L.at + L.way : L.at;
	if (all_drawn()) return (SDL_Point){ LIES_X * 16, LIES_Y * 16 };
	if (i < 0 || i >= L.n) return (SDL_Point){ (EMU_W + 20) * 16, 20 * 16 };
	SDL_Point pen = dream_stars_pen(camp_dream(i), L.part ? 0 : L.drawn);
	return (SDL_Point){ (figure_x(i) + pen.x) * 16, (FIGURE_Y + pen.y) * 16 };
}

void dream_land_open(void) {
	memset(&L, 0, sizeof L);
	L.n = camp_dreams();
	for (int i = 0; i < L.n; ++i) if (camp_dream(i) == left_at) L.want = i;
	L.at = L.want;
	/* (the first of them has yet to hop up there) */
	if (!last) { L.name = 1; --L.at; }
	for (int i = 0; i < SEEN; ++i) {
		den_motion_begin(&L.met[i], METTAUR);
		for (int k = i * 13; k > 0; --k) den_motion_frame(&L.met[i], false, DEN_QUIET);
	}
	L.light = light_goal();
	if (!all_drawn() && L.name) L.light = (SDL_Point){ (EMU_W + 20) * 16, 20 * 16 };
	for (int i = 0; i < TRAIL; ++i) L.was[i] = L.light;
}

/* ---- the pad ---- */

static void go(int by, bool pressed) {
	int to = L.want + by;
	if (!by || to < 0 || to >= L.n || (!pressed && abs(to - L.at) > AHEAD)) return;
	L.want = to;
	L.chosen = false;
}

static void pad(void) {
	if (L.asked == P.frame + 1 || L.shut) return;
	L.asked = P.frame + 1;
	if (btn_pressed(BTN_B | BTN_START)) L.wakes = true;
	if (btn_pressed(BTN_A)) L.chosen = true;
	go(btn_repeat(BTN_RIGHT) - btn_repeat(BTN_LEFT), btn_pressed(BTN_RIGHT | BTN_LEFT));
	/* (whoever has something to press has read it) */
	int stands = NAME_FROM + letters() * NAME_LETTER + NAME_STANDS;
	if (L.name && L.name < stands && (L.chosen || btn_pressed(BTN_RIGHT | BTN_LEFT))) L.name = stands;
}

/* ---- a frame ---- */

static void hop(void) {
	if (!L.part) {
		if (L.at == L.want) return;
		L.way = L.want > L.at ? 1 : -1;
		camp_sound(BN6_SOUND_CURSOR);
	}
	L.part += ONE / (abs(L.want - L.at) > 1 ? HASTE : HOP) + 1;
	if (L.part < ONE) return;
	L.at += L.way;
	L.part = L.drawn = 0;
}

static void light(void) {
	SDL_Point goal = light_goal();
	if (L.t % 2 == 0) {
		memmove(L.was + 1, L.was, sizeof L.was - sizeof *L.was);
		L.was[0] = L.light;
	}
	L.light.x += (goal.x - L.light.x) / 4;
	L.light.y += (goal.y - L.light.y) / 4;
	if (L.part || L.at < 0) return;
	bool there = abs(goal.x - L.light.x) < THERE && abs(goal.y - L.light.y) < THERE;
	if (all_drawn()) L.drawn = dream_stars_steps(camp_dream(L.at));
	else if (there || L.drawn) L.drawn += STEPS;
}

/* The ones he has counted are asleep under their helmets; the one that
 * hops, and those who move up behind it, walk */
static void mettaurs(void) {
	for (int k = 0; k < SEEN; ++k) {
		int i = L.at - SEEN / 2 + k;
		if (i < 0 || i >= L.n) continue;
		DenMotion *m = &L.met[i % SEEN];
		if (L.part) den_stride(m, DEN_ROAM);
		den_motion_frame(m, i < L.at && !L.part, DEN_QUIET);
	}
}

bool dream_land_frame(void) {
	++L.t;
	pad();
	if (L.wakes) return true;
	if (L.name && ++L.name > name_frames()) L.name = 0;
	if (L.name < NAME_FROM + letters() * NAME_LETTER + NAME_STANDS / 2 && L.name) { mettaurs(); return false; }
	hop();
	light();
	mettaurs();
	if (!L.chosen || L.part || L.at != L.want) return false;
	if (!L.shut++) {
		last = left_at = camp_dream(L.at);
		camp_sound(BN6_SOUND_APPEAR);
		camp_song_fade(IRIS);
	}
	return L.shut > IRIS + SHUT;
}

int dream_land_picked(void) { return L.wakes || !L.chosen || L.at < 0 ? CAMP_NONE : camp_dream(L.at); }
bool dream_land_up(void) { return camp.scene == CAMP_DREAMS && !L.wakes; }

/* ---- the picture ---- */

/* The name in the title's letters, twice as large: a letter after the
 * other, and it comes apart into the stars it came from */
static void name_in_the_sky(uint32_t *px) {
	enum { W = 96, WIDE = 2 * W, HIGH = 2 * CAPITALS_H };
	static uint8_t small[CAPITALS_H * W], large[HIGH * WIDE];
	static bool laid;
	if (!L.name) return;
	if (!laid) { capitals_lay(dream_land_name, small, W); doubled(small, W, CAPITALS_H, large); laid = true; }
	int wide = 2 * capitals_width(dream_land_name), left = (EMU_W - wide) / 2, there = (L.name - NAME_FROM) * wide / (letters() * NAME_LETTER);
	int gone = L.name - (name_frames() - NAME_GOES);
	for (int y = 0; y < HIGH + 1; ++y) for (int x = 0; x < wide + 1 && x < there; ++x) {
		bool on = y < HIGH && x < WIDE && large[y * WIDE + x], under = y && x && large[(y - 1) * WIDE + x - 1];
		unsigned h = ((unsigned)x * 0x9E3779B1u ^ (unsigned)y * 0x85EBCA6Bu) >> 7;
		if ((!on && !under) || (gone > 0 && (int)(h % NAME_GOES) < gone)) continue;
		int k = there - x;   /* (its newest letter is still bright) */
		uint32_t c = !on ? 0xFF581828u : k < 14 ? 0xFFFFFFFFu : y < HIGH / 2 ? 0xFFF8F8E8u : 0xFFF0C8A8u;
		px[(NAME_Y + y) * EMU_W + left + x] = c;
	}
}

void dream_land_picture(uint32_t *px) {
	dream_sky(px, L.t, along());
	name_in_the_sky(px);
	int named = L.name ? L.name - (name_frames() - NAME_GOES) : NAME_GOES;
	for (int i = L.at - 1; i <= L.at + 1; ++i) {
		int x = figure_x(i), off = abs(x - FIGURE_X), lit = 256 - off;
		if (i < 0 || i >= L.n || x <= -DREAM_FIGURE_W || x >= EMU_W || lit <= 0 || named <= 0) continue;
		int steps = all_drawn() ? dream_stars_steps(camp_dream(i)) : i == L.at ? L.drawn : 0;
		dream_stars_draw(px, camp_dream(i), x, FIGURE_Y, steps, lit * named / NAME_GOES, L.t);
	}
	dream_ground(px);
}

/* ---- and over it ---- */

/* Where the one at `off` from the fence (256ths of a place) has its feet:
 * they wait in a row to the right, and lie in one to the left */
enum { BESIDE = 50, ROW = 36 };
static SDL_Point stands(int off) {
	int k = abs(off), side = off < 0 ? -1 : 1, in = k < ONE ? k : ONE;
	int x = in * BESIDE / ONE + (k > ONE ? (k - ONE) * ROW / ONE : 0);
	int y = FENCE_Y + (MEADOW_Y - FENCE_Y) * in / ONE - 4 * HOP_HIGH * in * (ONE - in) / (ONE * ONE);
	return (SDL_Point){ MOON_X + side * x, y };
}

static void herd(int x0, int y0) {
	int now = L.at * ONE + L.way * L.part;
	for (int k = SEEN - 1; k >= 0; --k) {
		int i = L.at - SEEN / 2 + k;
		if (i < 0 || i >= L.n) continue;
		SDL_Point p = stands(i * ONE - now);
		den_motion_draw(&L.met[i % SEEN], x0 + p.x, y0 + p.y, !(L.part && L.way < 0), 0);
	}
}

/* Its number, on the moon */
static void number(int x0, int y0) {
	char s[12];
	if (L.part || L.at < 0) return;
	snprintf(s, sizeof s, "%d", L.at + 1);
	text_draw_scaled(x0 + MOON_X, y0 + MOON_Y - 28, s, rgba(88, 64, 96, 255), TEXT_CENTER, 1);
}

static void light_draw(int x0, int y0) {
	for (int i = TRAIL - 1; i >= 0; --i)
		if (abs(L.was[i].x - L.light.x) + abs(L.was[i].y - L.light.y) > 3 * 16) small_light_trail(x0 + L.was[i].x / 16, y0 + L.was[i].y / 16, i + 1);
	small_light(x0 + L.light.x / 16, y0 + L.light.y / 16, all_drawn() ? 130 + camp_breath(L.t / 2) * 110 / 256 : 190 + camp_breath(L.t) * 66 / 256);
}

static void title(int x0, int y0) {
	enum { TITLE_Y = 139, BESIDE_IT = 8 };
	const char *s = dream_title(camp_dream(L.want));
	if ((L.name && L.name < name_frames() - NAME_GOES) || display_film_bare()) return;
	int half = look_text_width(s) / 2 + BESIDE_IT;
	look_text(x0 + EMU_W / 2, y0 + TITLE_Y, s, rgba(255, 255, 255, 255), rgba(8, 16, 32, 255), TEXT_CENTER);
	if (L.want > 0) look_arrow(x0 + EMU_W / 2 - half - LOOK_ARROW_W, y0 + TITLE_Y + 2, false);
	if (L.want < L.n - 1) look_arrow(x0 + EMU_W / 2 + half, y0 + TITLE_Y + 2, true);
}

/* All of it dark but a circle of `r` about the light */
static void iris(int x0, int y0) {
	if (!L.shut) return;
	int r = L.shut >= IRIS ? -1 : (IRIS - L.shut) * (IRIS - L.shut) * 260 / (IRIS * IRIS), u = L.light.x / 16, v = L.light.y / 16, n = 0;
	SDL_Rect rows[2 * EMU_H];
	for (int y = 0; y < EMU_H; ++y) {
		int half = -1;
		if (r >= abs(y - v)) for (half = 0; (half + 1) * (half + 1) + (y - v) * (y - v) <= r * r; ++half) {}
		int from = u - half < 0 ? 0 : u - half, to = u + half + 1 > EMU_W ? EMU_W : u + half + 1;
		if (half < 0) { rows[n++] = (SDL_Rect){ x0, y0 + y, EMU_W, 1 }; continue; }
		if (from > 0) rows[n++] = (SDL_Rect){ x0, y0 + y, from, 1 };
		if (to < EMU_W) rows[n++] = (SDL_Rect){ x0 + to, y0 + y, EMU_W - to, 1 };
	}
	fill_rects(rows, n, rgba(0, 0, 0, 255));
}

void dream_land_draw(void) {
	int x0 = P.core_x, y0 = P.core_y;
	gfx_clip(&(SDL_Rect){ x0, y0, CORE_W, CORE_H });
	number(x0, y0);
	herd(x0, y0);
	light_draw(x0, y0);
	title(x0, y0);
	iris(x0, y0);
	gfx_clip(NULL);
}

void dream_land_describe(FILE *f) {
	fprintf(f, "dreams %d\ndreamat %d\ndreamwant %d\ndreamt %d\n", L.n, L.at + 1, L.want + 1, last);
	if (dream_land_up()) fprintf(f, "dreamscene %d\ndreamname %s\ndreamsteps %d\n", camp_dream(L.at), L.name ? "up" : "gone", L.drawn);
}
