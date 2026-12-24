/* The capsule's queue, its turns and its box's course. */
#include "capsule.h"

#include <string.h>

#include "bass_field.h"
#include "capsule_state.h"
#include "cinema.h"
#include "director.h"
#include "director_hold.h"
#include "director_see.h"
#include "director_state.h"
#include "emblem_news.h"
#include "emu.h"
#include "pet_player.h"
#include "platform.h"
#include "run_music.h"
#include "touch.h"

#define TOP 2             /* its top edge, in the band of MegaMan's HP, */
#define UNDER 20          /* ... and under a dark layer's gauge, where it has no room beside it */
#define LEFT_MOST 47      /* where the HP's box ends */
#define NEWS_MOST 8
#define TITLE_READ 60     /* frames of the song's title told, enough to have been read */
#define STALE 1800        /* frames a line waits before it is news no more */
#define DIM_MOST 84
#define REACH 8           /* a finger lands this much beside it */

/* the box settles within a third of a second, a touch past its size first */
#define STIFF 0.12f
#define DRAG 0.49f

Capsule cap;

static struct { CapsuleNews news; uint64_t since; } queue[NEWS_MOST];
static int waiting;

/* ---- the news ---- */

static int place_of(const char *name) {
	for (int i = 0; i < waiting; ++i)
		if (!strcmp(queue[i].news.name, name)) return i;
	return -1;
}

void capsule_post(const CapsuleNews *news) {
	int i = place_of(news->name);
	if (i < 0) {
		/* (full: the last one is news no more) */
		if (waiting == NEWS_MOST && queue[--waiting].news.done) queue[waiting].news.done();
		i = waiting++;
	}
	queue[i].news = *news;
	queue[i].since = P.frame;
}

static void take(int i) {
	--waiting;
	memmove(&queue[i], &queue[i + 1], (size_t)(waiting - i) * sizeof queue[0]);
}

static bool telling(void) { return cap.show == CAPSULE_TELLS; }

static bool alert(const CapsuleNews *news) { return news->h > CAPSULE_LINE_H; }

bool capsule_alerts(void) { return telling() && alert(&cap.now); }

bool capsule_has(const char *name) { return place_of(name) >= 0 || (telling() && !strcmp(cap.now.name, name)); }

void capsule_drop(const char *name) {
	int i = place_of(name);
	if (i >= 0) take(i);
	if (telling() && !strcmp(cap.now.name, name)) {
		cap.now.done = NULL;
		cap.show = CAPSULE_NONE;
	}
}

static void stale_out(void) {
	for (int i = waiting - 1; i >= 0; --i)
		if (!queue[i].news.draw && P.frame - queue[i].since > STALE) take(i);
}

void capsule_away(void) {
	for (int i = waiting - 1; i >= 0; --i)
		if (!queue[i].news.draw) take(i);
}

void capsule_song(void) { cap.told = true; }

/* ---- what it shows ---- */

/* The song's note stays through a conversation at the picture's foot, and beside L's counts */
static bool song_sounds(void) {
	int cover = director_cover();
	return run_music_plays() && (cover == COVER_NONE || cover == COVER_CHAT) && !D.arrival_hold && !cinema_staged();
}

/* Bass's call has the picture's top right: a line goes beside it, an alert after it */
static bool fits(const CapsuleNews *news) { return !alert(news) || !bass_field_calls(); }

static int wanted(void) {
	if (cap.show == CAPSULE_OPENED) return CAPSULE_OPENED;
	bool more = telling() && !cap.go && cap.t < cap.now.frames;
	if (cap.quiet && (more || waiting) && fits(more ? &cap.now : &queue[0].news)) return CAPSULE_TELLS;
	return song_sounds() ? CAPSULE_REST : CAPSULE_NONE;
}

/* The one it showed is gone: read, or back at the head of those that wait */
static void put_away(void) {
	if (!telling()) return;
	if (cap.t < cap.now.read && place_of(cap.now.name) < 0 && waiting < NEWS_MOST) {
		memmove(&queue[1], &queue[0], (size_t)waiting * sizeof queue[0]);
		queue[0].news = cap.now;
		queue[0].since = P.frame;
		++waiting;
	} else if (cap.now.done) cap.now.done();
}

static void bring(int show) {
	cap.was = cap.show;
	cap.show = show;
	cap.t = 0;
	if (show != CAPSULE_TELLS) return;
	cap.now = queue[0].news;
	take(0);
}

/* Its contents go before others come: the box is on its way meanwhile */
static void turns(void) {
	int want = wanted();
	bool over = telling() && (cap.t >= cap.now.frames || !cap.quiet);
	if (!cap.go && (want != cap.show || over)) {
		/* (a song that stops: its note goes up with the box) */
		if (cap.show == CAPSULE_NONE || (cap.show == CAPSULE_REST && want == CAPSULE_NONE)) bring(want);
		else cap.go = CAPSULE_GOES;
	}
	if (cap.go && --cap.go == 0) {
		put_away();
		cap.show = CAPSULE_NONE;
		bring(wanted());
	}
	if (cap.go || cap.show == CAPSULE_NONE) return;
	++cap.t;
	if (telling() && cap.now.tick) cap.now.tick(cap.t);
}

/* The title told once MegaMan is free, for as long as it takes to read:
 * one a battle cuts short is told again after it */
static void title(void) {
	bool here = cap.show == CAPSULE_REST && cap.quiet;
	if (cap.told && here && !bn6_held()) {
		cap.told = false;
		cap.title = CAPSULE_TITLE;
	}
	if (!cap.title) return;
	if (here) { --cap.title; return; }
	if (cap.show != CAPSULE_OPENED && cap.title > CAPSULE_TITLE - TITLE_READ) cap.told = true;
	cap.title = 0;
}

/* ---- the box ---- */

void capsule_spring(CapsuleSpring *s, float to) {
	s->v += (to - s->at) * STIFF - s->v * DRAG;
	s->at += s->v;
	if (SDL_fabsf(to - s->at) < 0.4f && SDL_fabsf(s->v) < 0.2f) { s->at = to; s->v = 0; }
}

/* the size what it shows next takes */
static void size(int show, int *w, int *h) {
	*w = CAPSULE_REST_W;
	*h = CAPSULE_LINE_H;
	if (show == CAPSULE_OPENED) { *w = CAPSULE_MOST; *h = CAPSULE_OPEN_H; }
	else if (show == CAPSULE_TELLS) {
		const CapsuleNews *n = cap.go && waiting ? &queue[0].news : &cap.now;
		*w = n->w;
		*h = n->h;
	} else if (show == CAPSULE_REST) *w = capsule_song_width(cap.title > 0);
}

/* ... and its place: the picture's top centre, or, where a dark layer's
 * gauge or L's counts stand at the right, between them and the HP or in the
 * row under them */
static void place(int w, int *x, int *y) {
	int gauge = director_board_corner(), counts = director_counts_left(), right = (gauge < counts ? gauge : counts) - 3;
	*x = w > CAPSULE_MOST ? LEFT_MOST + w / 2 : CORE_W / 2;
	*y = TOP;
	if (cap.show == CAPSULE_OPENED || right >= CORE_W - 3 || *x + w / 2 <= right) return;
	if (w <= right - LEFT_MOST) *x = right - w / 2;
	else *y = UNDER;
}

static void box(void) {
	int next = cap.go ? wanted() : cap.show, w, h, x, y;
	size(next, &w, &h);
	place(w, &x, &y);
	bool out = next == CAPSULE_NONE;
	if (!cap.go && !out) cap.grown = (SDL_Rect){ x - w / 2, y, w, h };
	capsule_spring(&cap.x, (float)x);
	capsule_spring(&cap.y, (float)(out ? -CAPSULE_LINE_H - 4 : y));
	capsule_spring(&cap.half, (float)(out ? CAPSULE_LINE_H : w) / 2);
	capsule_spring(&cap.h, (float)h);
}

SDL_Rect capsule_box(void) {
	int half = (int)(cap.half.at + 0.5f), h = (int)(cap.h.at + 0.5f);
	return (SDL_Rect){ P.core_x + (int)(cap.x.at + 0.5f) - half, P.core_y + (int)SDL_floorf(cap.y.at + 0.5f), 2 * half, h };
}

/* A drop over the picture's edge, which falls in and opens */
static void above(void) {
	cap.x = (CapsuleSpring){ CORE_W / 2, 0 };
	cap.y = (CapsuleSpring){ -CAPSULE_LINE_H - 4, 0 };
	cap.half = (CapsuleSpring){ CAPSULE_LINE_H / 2.f, 0 };
	cap.h = (CapsuleSpring){ CAPSULE_LINE_H, 0 };
}

/* the song's level: each column the loudest of its tracks, falling a pixel every other frame */
static void levels(void) {
	const PetPlayer *pl = pet_player();
	int tracks = run_music_heard() ? pl->tracks : 0;
	for (int b = 0; b < CAPSULE_BARS; ++b) {
		int loud = 0;
		for (int i = b; i < tracks; i += CAPSULE_BARS)
			if (pl->levels[i] > loud) loud = pl->levels[i];
		int to = 1;
		while (to < CAPSULE_BAR_MOST && loud * CAPSULE_BAR_MOST * CAPSULE_BAR_MOST > to * to * 255) ++to;
		if (to >= cap.bar[b]) cap.bar[b] = (uint8_t)to;
		else if (P.frame & 1) --cap.bar[b];
	}
}

/* ---- the frame ---- */

/* Where a finger takes it: on it and a little beside it, on the row's
 * whole height; its place too while it is away, under the touch controls.
 * Open, the whole canvas: beside it closes it. */
static void reach(void) {
	if (cap.show == CAPSULE_OPENED) { platform_tap_zone((SDL_Rect){ 0, 0, P.w, P.h }); return; }
	bool shown = cap.show != CAPSULE_NONE;
	if (!cap.field || (!shown && !touch_shown())) return;
	SDL_Rect b = shown ? capsule_box() : (SDL_Rect){ P.core_x + (CORE_W - CAPSULE_REST_W) / 2, P.core_y, CAPSULE_REST_W, CAPSULE_LINE_H };
	int foot = b.y + b.h + REACH;
	platform_tap_zone((SDL_Rect){ b.x - REACH, P.core_y, b.w + 2 * REACH, foot - P.core_y });
}

static void count(void) {
	/* (another screen had the picture: it comes in afresh) */
	if (P.frame != cap.frame + 1) {
		if (cap.show != CAPSULE_OPENED) {
			put_away();
			cap.show = cap.was = CAPSULE_NONE;
		}
		cap.go = 0;
		above();
	}
	cap.frame = P.frame;
	turns();
	title();
	levels();
	box();
	if (cap.show == CAPSULE_OPENED && !cap.go) cap.dim += cap.dim < DIM_MOST ? DIM_MOST / 7 : 0;
	else cap.dim -= cap.dim > 0 ? DIM_MOST / 7 : 0;
	reach();
}

void capsule_frame(bool field) {
	cap.field = field && director_cover() == COVER_NONE && !D.arrival_hold && !cinema_staged();
	cap.quiet = cap.field && !seen.counts_a;
	stale_out();
	emblem_news_frame(cap.quiet);
	if (cap.frame == P.frame) return;
	/* (nothing of the game's own is left in the picture: gone with the field, not after it) */
	int cover = director_cover();
	if (cover != COVER_NONE && cover != COVER_CHAT) return;
	count();
}

void capsule_held(void) {
	if (cap.show == CAPSULE_OPENED && cap.frame != P.frame) count();
}

/* ---- its button, a tap ---- */

static void open(bool key) {
	put_away();
	cap.was = cap.show;
	cap.show = CAPSULE_OPENED;
	cap.t = cap.go = cap.title = 0;
	cap.told = false;
	capsule_player_open(key);
}

static uint32_t keys_down(void) {
	static const struct { uint32_t button, key; } map[] = {
		{ BTN_A, KEY_A }, { BTN_B, KEY_B }, { BTN_SELECT, KEY_SELECT }, { BTN_START, KEY_START }, { BTN_RIGHT, KEY_RIGHT },
		{ BTN_LEFT, KEY_LEFT }, { BTN_UP, KEY_UP }, { BTN_DOWN, KEY_DOWN }, { BTN_R, KEY_R }, { BTN_L, KEY_L },
	};
	uint32_t keys = 0;
	for (size_t i = 0; i < sizeof map / sizeof *map; ++i)
		if (btn_held(map[i].button)) keys |= map[i].key;
	return keys;
}

bool capsule_input(void) {
	if (director_keynote_on()) return false;
	if (cap.show == CAPSULE_OPENED) {
		if (capsule_player_keys()) return true;
		bool jukebox = capsule_player_close();
		cap.hush = keys_down();
		/* (the song's own line again, without its title: it was just read) */
		cap.was = CAPSULE_OPENED;
		cap.show = song_sounds() ? CAPSULE_REST : CAPSULE_NONE;
		cap.told = false;
		cap.t = 0;
		return jukebox;
	}
	int x, y;
	bool tap = platform_zone_tap(&x, &y), key = btn_pressed(BTN_CAPSULE);
	if ((!tap && !key) || !cap.field || P.frame > cap.frame + 1) return false;
	if (telling() && !cap.go && cap.now.act) {
		cap.t = cap.now.frames;
		cap.go = CAPSULE_GOES;
		return cap.now.act();
	}
	open(key);
	return true;
}

uint32_t capsule_keys(uint32_t keys) {
	cap.hush &= keys;
	return keys & ~cap.hush;
}

void capsule_leave(void) {
	if (cap.show == CAPSULE_OPENED) capsule_player_close();
	cap = (Capsule){ 0 };
	waiting = 0;
}

void capsule_describe(FILE *f) {
	static const char *const shows[] = { "off", "song", "news", "open" };
	SDL_Rect b = capsule_box();
	bool on = cap.show != CAPSULE_NONE && P.frame <= cap.frame + 1;
	fprintf(f, "capsule %s %s t %d w %d h %d waits %d\n", on ? shows[cap.show] : "off", telling() ? cap.now.name : cap.title ? "title" : "-",
		on ? cap.t : 0, b.w, b.h, waiting);
	const CapsuleLine *l = &cap.now.line;
	if (on && telling() && !cap.now.draw)
		fprintf(f, "capsulesays %s%s%s%s%s\n", l->label ? l->label : "", l->label ? " " : "", l->text, l->value[0] ? " " : "", l->value);
	if (cap.show == CAPSULE_OPENED) capsule_player_describe(f);
	emblem_news_describe(f);
}
