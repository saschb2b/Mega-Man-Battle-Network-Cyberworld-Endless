/* The voice between the two islands: a line of light that swells where a
 * note begins, warm behind the heart where they sang it together and grey
 * where they lost each other. Every caller's hangs there in their own way.
 * What they say between two verses is here as well. */
#include "duty_roll_scene.h"

#include <stdlib.h>
#include <string.h>

#include "cafe_game.h"
#include "chatbox.h"
#include "gfx.h"
#include "pet_look.h"

enum { AHEAD = 100, FAN_IN = 30, FAN_OUT = 34 };   /* frames from their mouth to the heart, pixels at either end */
enum { DOTS, COMING, SUNG, MISSED_IT, TWIN, KINDS };
enum { HIDDEN = 34 };   /* frames nobody sees anything after a flash */

typedef struct { int16_t y; uint8_t loud, kind; } Column;

static int step_of(const RollCall *c) { return roll_tune_step(&c->tune, c->at); }

/* The place each pixel of the line is further on */
static int unit(const RollCall *c) { return step_of(c) * AHEAD / (MOUTH_X - HEART_X); }

/* A height of the voice, bent to where it leaves them and where it is heard */
static int bent(int y, int x) {
	int out = MOUTH_X - x, in = x - EAR_X;
	if (out < FAN_OUT) y = roll_between(MOUTH_Y * 16, y, out * out * (3 * FAN_OUT - 2 * out) / (FAN_OUT * FAN_OUT), FAN_OUT);
	if (in < FAN_IN) y = roll_between(EAR_Y * 16, y, in * in * (3 * FAN_IN - 2 * in) / (FAN_IN * FAN_IN), FAN_IN);
	return y;
}

static int sung_at(const RollCall *c, const int16_t *high, int at) {
	const RollTune *t = &c->tune;
	int g = roll_tune_grain(t, at);
	if (g < 0) return 8 * (ROLL_TOP + ROLL_LOW);
	int past = at - (t->begin + g * ROLL_GRAIN) * TUNE_TICK;
	return g + 1 < t->count ? high[g] + (high[g + 1] - high[g]) * past / (ROLL_GRAIN * TUNE_TICK) : high[g];
}

/* Frames since the last flash, or a lot of them */
static int flashed(const RollCall *c) {
	int since = 999;
	for (int i = 0; c->who == ROLL_FLASH && i < c->tune.marks; ++i) {
		int ago = (c->at - c->tune.mark[i] * TUNE_TICK) / step_of(c);
		if (ago >= 0 && ago < since) since = ago;
	}
	return since;
}

/* What a caller's own way does to a stretch still on its way */
static int coming(const RollCall *c, int x) {
	if (c->who == ROLL_WHISPER && x > HEART_X + 44) return DOTS;
	if (flashed(c) < HIDDEN && x > HEART_X + 8) return DOTS;
	return COMING;
}

static int own_shape(const RollCall *c, int y, int at) {
	int k = at / (3 * TUNE_TICK);
	if (c->who == ROLL_CRAYON) return y + 16 * ((k * 7 + k / 3) % 3 - 1);
	if (c->who == ROLL_GROWL && y > 16 * 74) return y + 24 * ((at / TUNE_TICK) % 4 < 2 ? 1 : -1);
	return y;
}

static void columns(const RollCall *c, Column *to, bool twin) {
	const RollTune *t = &c->tune;
	const int16_t *high = twin ? t->twin : t->high;
	const uint8_t *loud = twin ? t->hush : t->loud;
	for (int x = EAR_X; x <= MOUTH_X; ++x) {
		int at = c->at + (x - HEART_X) * unit(c), g = roll_tune_grain(t, at), sound = g < 0 ? 0 : loud[g];
		int y = bent(own_shape(c, sung_at(c, high, at), at), x);
		int kind = !sound ? DOTS : twin ? TWIN : x >= HEART_X ? coming(c, x) : c->kept[g] ? SUNG : MISSED_IT;
		to[x] = (Column){ (int16_t)y, (uint8_t)sound, (uint8_t)kind };
	}
}

/* Every stretch of one kind in one colour, `more` pixels above and below */
static void strand(const Column *at, SDL_Point o, int kind, int more, SDL_Color ink) {
	SDL_Rect r[MOUTH_X - EAR_X + 1];
	int n = 0;
	for (int x = EAR_X; x < MOUTH_X; ++x) {
		if (at[x].kind != kind || (kind == DOTS && x % 3 == 2)) continue;
		int a = at[x].y / 16, b = at[x + 1].y / 16, tall = a == b ? 0 : abs(a - b) - 1;
		int fat = kind == DOTS ? 0 : more + (at[x].loud > 215) + (at[x].loud > 150 && more);
		int ends = x - EAR_X < MOUTH_X - x ? x - EAR_X : MOUTH_X - x;
		if (fat > ends / 3) fat = ends / 3;
		r[n++] = (SDL_Rect){ o.x + x, o.y + (a > b ? b + 1 : a) - fat, 1, tall + 1 + 2 * fat };
	}
	fill_rects(r, n, ink);
}

typedef struct { SDL_Color halo, body, core; } Ink;

static Ink ink_of(const RollCall *c) {
	static const Ink crayon[] = {
		{ { 236, 70, 60, 70 }, { 236, 70, 60, 255 }, { 255, 150, 130, 255 } },
		{ { 70, 120, 240, 70 }, { 80, 130, 245, 255 }, { 160, 200, 255, 255 } },
		{ { 60, 180, 80, 70 }, { 70, 190, 90, 255 }, { 170, 240, 160, 255 } },
	};
	switch (c->who) {
	case ROLL_CRAYON: return crayon[c->verse % 3];
	case ROLL_GROWL: return (Ink){ { 190, 80, 255, 70 }, { 180, 110, 255, 215 }, { 240, 220, 255, 255 } };
	case ROLL_DIVA: return (Ink){ { 255, 120, 200, 70 }, { 255, 150, 215, 215 }, { 255, 245, 250, 255 } };
	case ROLL_WHISPER: return (Ink){ { 107, 222, 255, 30 }, { 160, 230, 255, 130 }, { 220, 245, 255, 200 } };
	default: return (Ink){ { 60, 170, 255, 60 }, { 130, 215, 255, 215 }, { 255, 255, 255, 255 } };
	}
}

/* ---- what hangs on it ---- */

static void dot(int x, int y, int r, SDL_Color ink) {
	SDL_Rect row[33];
	int n = 0;
	for (int v = -r; v <= r && n < 33; ++v) {
		int half = 0;
		while ((half + 1) * (half + 1) + v * v <= r * r + r) ++half;
		row[n++] = (SDL_Rect){ x - half, y + v, 2 * half + 1, 1 };
	}
	fill_rects(row, n, ink);
}

static void ring(int x, int y, int r, SDL_Color ink) {
	SDL_Rect at[4 * 24];
	int n = 0;
	for (int v = -r; v <= r && n + 1 < 4 * 24; ++v) {
		int out = 0, in = 0;
		while ((out + 1) * (out + 1) + v * v <= r * r + r) ++out;
		while ((in + 1) * (in + 1) + v * v <= (r - 1) * (r - 1) + r - 1) ++in;
		if (abs(v) == r) in = 0;
		at[n++] = (SDL_Rect){ x - out, y + v, out - in + 1, 1 };
		at[n++] = (SDL_Rect){ x + in, y + v, out - in + 1, 1 };
	}
	fill_rects(at, n, ink);
}

/* The guide puts a sign up before every big step of the tune, and the
 * kid's map ends on its red dot. */
static void signs(const RollCall *c, const Column *at, int x, int y) {
	const RollTune *t = &c->tune;
	for (int u = HEART_X + 14; u < MOUTH_X - 24; ++u) {
		int place = c->at + u * unit(c) - HEART_X * unit(c), g = roll_tune_grain(t, place);
		if (g < 0 || g + 8 >= t->count || !t->loud[g]) continue;
		if (c->who == ROLL_CRAYON) {
			for (int i = 0; i < t->verses; ++i)
				if (g == (t->to[i] - t->begin) / ROLL_GRAIN - 1) { dot(x + u, y + at[u].y / 16, 4, rgba(230, 40, 40, 255)); u += 8; }
			continue;
		}
		int turn = t->high[g + 8] - t->high[g];
		if (g % 8 || abs(turn) < 16 * 10) continue;
		look_vertical_arrow(x + u - LOOK_ARROW_W / 2, y + at[u].y / 16 + (turn < 0 ? -15 : 8), turn > 0);
		u += 22;
	}
}

/* (it is Roll's: at the very start it comes out from between her hands) */
static void heart(const RollCall *c, int x, int y) {
	enum { COMES = 20, HANDS_X = ROLL_X + 6, HANDS_Y = ROLL_Y - 14 };
	int g = roll_tune_grain(&c->tune, c->at), loud = g < 0 ? 0 : c->tune.loud[g], out = roll_ease(c->tick, COMES);
	x += roll_between(HANDS_X, HEART_X, out, 256);
	y += roll_between(HANDS_Y, c->heart / 16, out, 256);
	if (c->warm > 40) {
		int r = 8 + loud / 64;
		dot(x, y, r + 3, rgba(255, 140, 60, 50 * c->warm / ROLL_WHOLE));
		dot(x, y, r, rgba(255, 200, 90, 90 * c->warm / ROLL_WHOLE));
	}
	if (c->waits) {
		/* (he has stopped: hold on until the ring has closed) */
		int r = 20 - 11 * c->waits / ROLL_WAIT;
		look_corners(x - r, y - r, 2 * r + 1, 2 * r + 1);
	}
	/* (just found each other: it rings out) */
	if (c->part == ROLL_SINGS && c->on > 0 && c->on < 14) ring(x, y, 7 + c->on, rgba(255, 236, 150, 230 - 16 * c->on));
	gfx_obj_alpha = c->part == ROLL_SINGS && c->off ? 150 : 255;
	cafe_heart(x, y);
	gfx_obj_alpha = 255;
	if (c->who == ROLL_SINKS) {
		/* (as heavy as he is) */
		fill_rect(x, y + 6, 1, 4, LOOK_METAL_LO);
		fill_rect(x - 3, y + 10, 7, 5, LOOK_EXIT);
		fill_rect(x - 2, y + 11, 5, 3, LOOK_METAL_LO);
		fill_rect(x - 2, y + 11, 2, 1, LOOK_METAL_HI);
	}
	if (c->part <= ROLL_SINGS && !c->sung && c->tick > COMES) {
		int bob = c->tick / 8 % 3;
		look_vertical_arrow(x - LOOK_ARROW_W / 2, y - 20 - bob, false);
		look_vertical_arrow(x - LOOK_ARROW_W / 2, y + 12 + bob, true);
	}
}

/* A soft wave, 64 steps round, -64 to 64 */
static int wave(int t) {
	int k = t & 31, up = k * (32 - k) / 4;
	return t & 32 ? -up : up;
}

/* The last bar is sung: the heart runs over to them with the line behind
 * it, and from then on the two ends of it swing in the light. */
static SDL_Point swing(const RollCall *c, int u) {
	int in = u - EAR_X, out = FAR_X - u, all = FAR_X - EAR_X, high = in * out * 4 / all;
	int still = c->part == ROLL_RESTS ? 256 - roll_ease(c->age, 80) : 256;
	int y = roll_between(EAR_Y, MOUTH_Y, in, all) - high * 40 / all;
	return (SDL_Point){ u, y + wave(u / 2 + c->tick) * high / all * still / 256 / 9 };
}

static void rope(const RollCall *c, SDL_Point o, int end, int fat, SDL_Color ink) {
	SDL_Rect r[FAR_X - EAR_X];
	int n = 0;
	for (int u = EAR_X; u < end; ++u) {
		int v = swing(c, u).y, next = swing(c, u + 1).y;
		r[n++] = (SDL_Rect){ o.x + u, o.y + (v < next ? v : next) - fat, 1, abs(v - next) + 1 + 2 * fat };
	}
	fill_rects(r, n, ink);
}

static void homeward(const RollCall *c, int x, int y) {
	int t = c->part == ROLL_HOME && c->age < ROLL_ARRIVES ? c->age : ROLL_ARRIVES;
	int head = HEART_X + (FAR_X - HEART_X) * t / ROLL_ARRIVES * t / ROLL_ARRIVES, end = t < ROLL_ARRIVES ? head : MOUTH_X;
	SDL_Point o = { x, y };
	rope(c, o, end, 2, rgba(190, 80, 20, 170));
	rope(c, o, end, 1, rgba(255, 173, 41, 255));
	rope(c, o, end, 0, rgba(255, 246, 190, 255));
	if (t == ROLL_ARRIVES) return;
	for (int i = 5; i; --i) {
		int back = t > 2 * i ? t - 2 * i : 0;
		SDL_Point at = swing(c, HEART_X + (FAR_X - HEART_X) * back / ROLL_ARRIVES * back / ROLL_ARRIVES);
		dot(x + at.x, y + at.y, 6 - i, rgba(255, 206, 24, 150 - 24 * i));
	}
	SDL_Point at = swing(c, head);
	dot(x + at.x, y + at.y, 11, rgba(255, 170, 60, 90));
	cafe_heart(x + at.x, y + at.y);
}

void roll_line_draw(const RollCall *c, int x, int y) {
	Column at[ROLL_W];
	if (roll_is_home(c)) { homeward(c, x, y); return; }
	SDL_Point o = { x, y };
	columns(c, at, false);
	/* It is strung across as she picks up, and snaps back when they are gone. */
	int from = c->part == ROLL_DEAD ? EAR_X + 160 * c->age / 14 : EAR_X, to = c->tick < 18 ? EAR_X + 160 * c->tick / 18 : MOUTH_X;
	for (int u = EAR_X; u <= MOUTH_X; ++u)
		if (u < from || u > to) at[u].kind = KINDS;
	Ink ink = ink_of(c);
	if (c->who == ROLL_BROTHERS) {
		Column twin[ROLL_W];
		columns(c, twin, true);
		strand(twin, o, TWIN, 0, rgba(74, 231, 115, 170));
	}
	strand(at, o, DOTS, 0, rgba(107, 222, 255, 100));
	strand(at, o, COMING, 3, ink.halo);
	strand(at, o, COMING, 2, rgba(16, 60, 140, 120));
	strand(at, o, COMING, 1, ink.body);
	strand(at, o, COMING, 0, ink.core);
	strand(at, o, MISSED_IT, 1, rgba(99, 132, 148, 150));
	strand(at, o, SUNG, 4, rgba(255, 120, 90, 60));
	strand(at, o, SUNG, 1, c->helping ? rgba(255, 110, 170, 235) : rgba(255, 173, 41, 235));
	strand(at, o, SUNG, 0, rgba(255, 246, 190, 255));
	if (c->part == ROLL_SINGS && (c->who == ROLL_GUIDE || c->who == ROLL_CRAYON)) signs(c, at, x, y);
	if (c->part <= ROLL_BREATHES) heart(c, x, y);
	int since = flashed(c);
	if (since < 12) fill_rect(x, y, ROLL_W, ROLL_H, rgba(255, 255, 255, 230 - 19 * since));
}

/* ---- notes in the air ---- */

/* An eighth note, its head at (x, y), dark round the edge for any sky */
static void note(int x, int y, int alpha, bool pink) {
	SDL_Color edge = rgba(70, 20, 60, alpha * 2 / 3), c = pink ? rgba(255, 130, 185, alpha) : rgba(255, 224, 80, alpha);
	fill_rect(x - 3, y - 1, 6, 5, edge);
	fill_rect(x, y - 7, 5, 6, edge);
	fill_rect(x - 2, y, 4, 3, c);
	fill_rect(x + 1, y - 6, 1, 6, c);
	fill_rect(x + 2, y - 6, 1, 2, c);
	fill_rect(x + 3, y - 5, 1, 2, c);
}

/* One leaves the heart with every note of the voice they sing together. At
 * the end there is one on every beat from each of the three of them. */
void roll_notes_draw(const RollCall *c, int x, int y) {
	enum { LIVES = 46, APART = 9 };
	const RollTune *t = &c->tune;
	int now = roll_tune_grain(t, c->at), step = step_of(c), last = -1;
	if (roll_is_home(c)) {
		static const int8_t from[3][2] = { { ROLL_X + 6, 92 }, { MEGA_X, 84 }, { FAR_X - 128, 76 } };
		for (int i = 0; i < 3 && c->part == ROLL_HOME && c->age > ROLL_ARRIVES; ++i) {
			int k = (c->at / TUNE_TICK + 8 * i) % TUNE_BEAT, all = TUNE_BEAT;
			int u = from[i][0] + (i == 2 ? 128 : 0);
			note(x + u + (k / 4 % 2), y + from[i][1] - k, 250 - 200 * k / all, i & 1);
		}
		return;
	}
	for (int g = now; g >= 0; --g) {
		int age = (c->at - (t->begin + g * ROLL_GRAIN) * TUNE_TICK) / step;
		if (age >= LIVES) break;
		/* (in a quick run every other one is enough) */
		if (t->loud[g] != 255 || !c->kept[g] || (last >= 0 && last - g < APART * step / TUNE_TICK / ROLL_GRAIN)) continue;
		last = g;
		int sway = abs(age % 20 - 10) / 3;
		note(x + HEART_X - 8 - age / 2 + sway, y + t->high[g] / 16 - 9 - 2 * age / 3, 255 - 200 * age / LIVES, g / 7 & 1);
	}
}

/* ---- what they say ---- */

/* What is up of `c->words` now, without its speaker's mark: who says it,
 * 0 nobody. A box has as much of the time as it takes to read. */
static char box_now(const RollCall *c, char *out, size_t size, int *since) {
	enum { TO_LOOK = 9 };   /* a box costs a glance as well as its letters */
	out[0] = 0;
	if (!c->words) return 0;
	int all = 0, gone = 0;
	for (const char *s = c->words; *s; s += *s == '|') { size_t n = strcspn(s, "|"); all += (int)n + TO_LOOK; s += n; }
	for (const char *s = c->words; *s; s += *s == '|') {
		size_t n = strcspn(s, "|");
		int from = c->span * gone / all;
		gone += (int)n + TO_LOOK;
		if (c->said >= c->span * gone / all) { s += n; continue; }
		*since = c->said - from;
		snprintf(out, size, "%.*s", (int)n - 3, s + 3);
		return s[1];
	}
	return 0;
}

char roll_speaker(const RollCall *c, int *since) {
	char box[64];
	*since = 0;
	return box_now(c, box, sizeof box, since);
}

enum { LINES = 3, ACROSS = 102 };

/* The words of `s` on as few lines as it takes: how many */
static int laid_out(char *s, char *line[LINES]) {
	int n = 0;
	line[n++] = s;
	for (char *space = strchr(s, ' '); space; space = strchr(space + 1, ' ')) {
		char *end = strchr(space + 1, ' ');
		if (end) *end = 0;
		bool wide = chatbox_text_width(line[n - 1]) > ACROSS;
		if (end) *end = ' ';
		if (!wide || n == LINES) continue;
		*space = 0;
		line[n++] = space + 1;
	}
	return n;
}

void roll_said_draw(const RollCall *c, int x, int y) {
	enum { LEFT = 72, RIGHT = 188, TOP = 110 };
	char box[64], *line[LINES];
	int since = 0;
	char who = box_now(c, box, sizeof box, &since);
	if (!who) return;
	int n = laid_out(box, line), w = 0, left = 2 * since, open = since < 4 ? 4 - since : 0;
	for (int i = 0; i < n; ++i) if (chatbox_text_width(line[i]) > w) w = chatbox_text_width(line[i]);
	bool far = who == 'N';
	int u = x + (far ? RIGHT - w - 14 : LEFT);
	y += TOP;
	/* (it opens from its speaker's side) */
	chatbox_bubble(u + (far ? open * 6 : 0), y + open * 2, w + 14 - open * 6, CHATBOX_LINE * n + 8 - open * 4);
	if (open) return;
	for (int i = 0; i < 5; ++i) fill_rect(far ? u + w + 13 : u + 1 - i, y + 5 + i / 2, i + 1, 1, LOOK_PAGE);
	for (int i = 0; i < n && left > 0; ++i) {
		chatbox_text(u + 7, y + 4 + i * CHATBOX_LINE, line[i], left);
		left -= (int)strlen(line[i]);
	}
}
