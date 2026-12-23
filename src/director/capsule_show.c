/* capsule_show.h. */
#include "capsule_show.h"

#include "achievement_view.h"
#include "capsule_state.h"
#include "capsule_text.h"
#include "emblem_art.h"
#include "gfx.h"
#include "jukebox_text.h"
#include "pet_look.h"
#include "platform.h"

#define TOP 2
#define GROWS 8        /* frames into the news' cue the alert comes at */

typedef struct { int at, w, h; } Step;   /* the size it takes from its frame on */

/* The box `t` frames in, on its springs from one step's size to the next's */
static SDL_Rect box(const Step *steps, int n, int t) {
	CapsuleSpring half = { (float)steps[0].w / 2, 0 }, tall = { (float)steps[0].h, 0 };
	for (int i = 0, k = 0; i < t; ++i) {
		while (k + 1 < n && steps[k + 1].at <= i) ++k;
		capsule_spring(&half, (float)steps[k].w / 2);
		capsule_spring(&tall, (float)steps[k].h);
	}
	int w = 2 * (int)(half.at + 0.5f);
	return (SDL_Rect){ (CORE_W - w) / 2, TOP, w, (int)(tall.at + 0.5f) };
}

/* How far up what came `t` frames ago is */
static int up(int t) { return SDL_clamp((t - CAPSULE_LATE) * 255 / CAPSULE_COMES, 0, 255); }

static void marks(SDL_Rect r, int open, int alpha, int t) {
	CapsuleMarks m = { .open = open, .alpha = alpha, .on = true };
	for (int b = 0; b < CAPSULE_BARS; ++b) m.bar[b] = (uint8_t)(1 + SDL_abs((t * (3 + b) / 9 + 4 * b) % 12 - 6));
	capsule_marks(r, &m);
}

/* What it holds, inside its box */
static bool window(SDL_Rect r) {
	SDL_Rect core = { P.core_x, P.core_y, CORE_W, CORE_H }, in = { r.x + 2, r.y + 2, r.w - 4, r.h - 4 }, part;
	if (!SDL_IntersectRect(&core, &in, &part)) return false;
	gfx_clip(&part);
	return true;
}

static AchievementRow emblem(void) {
	AchievementRow r = achievement_row(0, 0);
	r.earned = true;
	return r;
}

static int alert_width(void) { return capsule_alert_width(capsule_emblem, emblem().name, capsule_emblem_does); }

static void rest(int x, int y, int t) {
	CapsuleSpring fall = { -CAPSULE_LINE_H - 4, 0 };
	for (int i = 0; i < t; ++i) capsule_spring(&fall, TOP);
	SDL_Rect r = { x + (CORE_W - CAPSULE_REST_W) / 2, y + (int)SDL_floorf(fall.at + 0.5f), CAPSULE_REST_W, CAPSULE_LINE_H };
	capsule_shape(r, LOOK_EDGE);
	marks(r, 0, 255, t);
}

/* An Emblem, as the capsule tells it (emblem_news.c) */
static void news(int x, int y, int t) {
	int w = alert_width();
	SDL_Rect r = box((const Step[]){ { 0, CAPSULE_REST_W, CAPSULE_LINE_H }, { GROWS, w, CAPSULE_ALERT_H } }, 2, t);
	r.x += x;
	r.y += y;
	capsule_shape(r, t < GROWS ? LOOK_EDGE : LOOK_PANEL_GOLD);
	if (!window(r)) return;
	if (t < GROWS) { marks(r, 0, 255, t); return; }
	int left = x + (CORE_W - w) / 2;
	emblem_slot(left + CAPSULE_ICON_X, y + TOP + CAPSULE_ICON_Y, emblem(), false, t);
	capsule_alert_words(left, y + TOP, w, capsule_emblem, emblem().name, capsule_emblem_does);
	capsule_veil(r, up(t - GROWS));
}

static const char *song_name(int song) {
	for (int i = 0; i < jukebox_song_count; ++i)
		if (!jukebox_songs[i].game && jukebox_songs[i].song == song) return jukebox_songs[i].title;
	return "";
}

/* ... and the player it opens to, the next song chosen in it */
static void opened(int x, int y, int t, int song, int next) {
	enum { SHUT = 6, OPENS = 26, TURNS = CAPSULE_SHOW_NEXT };
	const Step way[] = { { 0, alert_width(), CAPSULE_ALERT_H }, { SHUT, CAPSULE_REST_W, CAPSULE_LINE_H }, { OPENS, CAPSULE_MOST, CAPSULE_OPEN_H } };
	SDL_Rect r = box(way, 3, t);
	r.x += x;
	r.y += y;
	if (t > OPENS) fill_rect(x, y, CORE_W, CORE_H, rgba(0, 0, 0, SDL_min(t - OPENS, 7) * 12));
	capsule_shape(r, LOOK_EDGE);
	if (!window(r)) return;
	if (t > OPENS) {
		bool turned = t >= TURNS;
		CapsuleFace f = { .name = song_name(turned ? next : song), .slide = turned ? SDL_min(t - TURNS, CAPSULE_SLIDE) : CAPSULE_SLIDE, .way = 1,
			.at = CAPSULE_NEXT, .lit = turned && t < TURNS + 6 ? CAPSULE_NEXT : -1, .mode = 1, .songs = true, .heard = true };
		capsule_face_draw(x + (CORE_W - CAPSULE_MOST) / 2, y + TOP, &f);
		capsule_veil(r, up(t - OPENS));
	}
	marks(r, SDL_clamp((t - OPENS) * 256 / 10, 0, 256), up(t - SHUT), t);
}

static void shut(int x, int y, int t) {
	SDL_Rect r = box((const Step[]){ { 0, CAPSULE_MOST, CAPSULE_OPEN_H }, { 1, CAPSULE_REST_W, CAPSULE_LINE_H } }, 2, t);
	r.x += x;
	r.y += y;
	capsule_shape(r, LOOK_EDGE);
	marks(r, 0, 255, t);
}

void capsule_show(int x, int y, CapsuleCue cue, int t, int song, int next) {
	platform_detail_begin();
	gfx_clip(&(SDL_Rect){ x, y, CORE_W, CORE_H });
	if (cue == CAPSULE_SHOW_REST) rest(x, y, t);
	else if (cue == CAPSULE_SHOW_NEWS) news(x, y, t);
	else if (cue == CAPSULE_SHOW_OPEN) opened(x, y, t, song, next);
	else shut(x, y, t);
	gfx_clip(NULL);
}
