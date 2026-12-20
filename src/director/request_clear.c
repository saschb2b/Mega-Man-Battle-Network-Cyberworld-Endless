/* A paid post comes off the board. The field keeps running underneath
 * it. Leave the result and the pay to the original handover script. */
#include "director_jobs.h"

#include "audio.h"
#include "director.h"
#include "director_state.h"
#include "job_words.h"
#include "pet_panel.h"
#include "pixfont.h"

enum { ARRIVE = 10, HIT = 16, LEAVE = 88, END = 100 };
static struct {
	char post[32];
	int age;
	uint64_t last;
} clear;

void home_job_clear(const Job *job) {
	clear.age = 0;
	if (!job) { clear.post[0] = 0; return; }
	snprintf(clear.post, sizeof clear.post, "%s", job_bbs_title(job));
}

/* The flag can arrive with a page of dialogue still open. Wait for
 * that page. After the entrance, give way to the next interaction.
 * Count displayed game frames once, even during fast forward. */
bool home_job_clear_frame(bool free_field) {
	if (!clear.post[0]) return false;
	if (clear.age && !free_field) home_job_clear(NULL);
	if (!free_field || (clear.age && clear.last == P.frame)) return true;
	clear.last = P.frame;
	if (++clear.age == ARRIVE) audio_sfx(SFX_CHIP_SELECT);
	if (clear.age == HIT) audio_sfx(SFX_GAUGE_FULL);
	if (clear.age == END) home_job_clear(NULL);
	return true;
}

void home_job_clear_describe(FILE *f) {
	const char *step = !clear.post[0] ? "off" : !clear.age ? "waiting" : clear.age < HIT ? "in" :
		clear.age < LEAVE ? "clear" : "out";
	fprintf(f, "requestfx %s\nrequestframe %d\n", step, clear.age);
	if (clear.post[0]) fprintf(f, "clearedpost %s\n", clear.post);
}

static const SDL_Color DEEP = { 8, 24, 66, 255 }, SEA = { 8, 74, 123, 255 }, LIGHT = { 140, 255, 255, 255 };
static const SDL_Color LIME = { 82, 247, 132, 255 }, SUN = { 255, 247, 132, 255 }, AMBER = { 239, 115, 8, 255 };

/* Rails with the PET's sloping ends. */
static void rail(int x, int y, int w, int h, SDL_Color c) {
	SDL_Rect r[44];
	for (int i = 0; i < h; ++i) r[i] = (SDL_Rect){ x + (h - i) / 3, y + i, w, 1 };
	fill_rects(r, h, c);
}

static void jewel(int x, int y, int radius, SDL_Color c) {
	SDL_Rect r[48];
	for (int i = -radius; i <= radius; ++i) {
		int half = radius + radius / 2 - SDL_abs(i);
		if (half > radius) half = radius;
		r[i + radius] = (SDL_Rect){ x - half, y + i, 2 * half + 1, 1 };
	}
	fill_rects(r, 2 * radius + 1, c);
}

static void shine(int x, int y, int r, SDL_Color c) {
	fill_rect(x - r, y, 2 * r + 1, 1, c);
	fill_rect(x, y - r, 1, 2 * r + 1, c);
	if (r > 2) fill_rect(x - 1, y - 1, 3, 3, WHITE);
}

/* Draw the short stroke, then the longer one. The finished check
 * stands proud of its socket and drops back on the confirmation beat. */
static void badge(int x, int y, int t) {
	int d = t - HIT, kick = d < 0 || d > 5 ? 0 : (6 - d) / 2;
	int r = 18 + kick;
	jewel(x, y + 2, r + 1, DEEP);
	jewel(x, y, r + 1, DEEP);
	jewel(x, y, r, LIGHT);
	jewel(x, y + 1, r - 1, LOOK_EDGE_LO);
	jewel(x, y, r - 3, DEEP);
	jewel(x, y, r - 5, d >= 0 ? LOOK_GREEN_LO : SEA);
	jewel(x, y, r - 7, d >= 0 ? LOOK_BAND : LOOK_NAVY_LO);
	int end = (t - ARRIVE) * 4;
	if (end > 23) end = 23;
	for (int pass = 0; pass <= 2; ++pass) {
		for (int i = 0; i < end; ++i) {
			int px = x - 11 + i, py = y + (i < 8 ? i - 2 : 14 - i) - kick;
			if (pass == 0) fill_rect(px - 1, py - 1, 4, 8, DEEP);
			if (pass == 1) fill_rect(px, py - 1, 2, 6, AMBER);
			if (pass == 2) fill_rect(px, py - 1, 2, 4, d < 4 ? WHITE : LOOK_PANEL_GOLD);
		}
	}
	if (d >= 0 && d < 24) {
		static const int8_t rays[][2] = { {-8,-4}, {-4,-7}, {2,-7}, {7,-5}, {6,6}, {0,8}, {-6,6}, {-8,1} };
		for (int i = 0; i < 8; ++i) {
			int length = 19 + d * (42 - d) / (i % 3 + 15);
			shine(x + rays[i][0] * length / 8, y + rays[i][1] * length / 8, 3 - d / 8, i % 2 ? LIME : LOOK_PANEL_GOLD);
		}
	}
}

static void headline(int x, int y, const char *s, SDL_Color ink) {
	SDL_Color none = { 0 };
	pixfont_draw(x + 1, y + 2, s, DEEP, none, PIXFONT_LEFT, 2);
	pixfont_draw(x + 1, y, s, ink, none, PIXFONT_LEFT, 2);
	pixfont_draw(x, y, s, ink, none, PIXFONT_LEFT, 2);
}

void director_draw_request_clear(void) {
	int t = clear.age;
	if (!t || !D.town || director_requests_shown()) return;
	int in = t < ARRIVE ? ARRIVE - t : 0, out = t > LEAVE ? t - LEAVE : 0;
	int x = P.core_x + 10 - in * in * 3 + out * out * 2;
	int y = P.core_y + 20 + (t == HIT ? 2 : t == HIT + 1 ? 1 : 0);
	gfx_clip(&(SDL_Rect){ P.core_x, P.core_y, CORE_W, CORE_H });
	rail(x + 11, y + 2, 194, 40, DEEP);
	rail(x + 10, y, 194, 40, LIGHT);
	rail(x + 11, y + 1, 192, 38, LOOK_EDGE_LO);
	rail(x + 12, y + 2, 190, 36, DEEP);
	rail(x + 13, y + 3, 188, 19, SEA);
	rail(x + 13, y + 24, 188, 12, LOOK_NAVY_LO);
	for (int i = 0; i < 2; ++i)
		rail(x + 207 + 5 * i, y + 1, 3, 38, i ? LOOK_EDGE : LIME);
	headline(x + 45, y + 6, "REQUEST", WHITE);
	headline(x + 135, y + 6, "CLEAR!", t < HIT ? LOOK_EDGE : LOOK_PANEL_GOLD);
	look_text(x + 46, y + 24, clear.post, LOOK_TEXT, LOOK_PANEL_SHADE, TEXT_LEFT);
	if (t >= HIT) {
		int px = (t - HIT) * 6;
		if (px > 151) px = 151;
		fill_rect(x + 43, y + 22, px, 1, LIME);
		if (px < 151) shine(x + 43 + px, y + 22, 3, WHITE);
	}
	badge(x + 21, y + 19, t);
	if (t >= 39 && t < 55) shine(x + 195, y + 6, 4 - SDL_abs(t - 47) / 2, SUN);
	gfx_clip(NULL);
}
