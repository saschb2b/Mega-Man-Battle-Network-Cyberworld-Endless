/* What the lab's great display shows (camp_stage.h's enum CampWall),
 * painted flat, its glass's size: camp_wall.c lays it on the wall. A
 * machine's picture, not the PET's: its own colours. */
#include "camp_stage.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "camp.h"
#include "camp_dreamt.h"
#include "camp_screens.h"
#include "camp_words.h"
#include "emu.h"
#include "gfx.h"
#include "other_mega.h"
#include "pet_look.h"
#include "run.h"
#include "save.h"

#define FIELD   rgba(10, 32, 72, 255)
#define GRID    rgba(20, 52, 104, 255)
#define NET     rgba(136, 216, 255, 255)
#define NET_IN  rgba(40, 112, 184, 255)
#define COPY    rgba(255, 136, 120, 255)
#define COPY_IN rgba(176, 40, 64, 255)
#define SAFE    rgba(160, 248, 176, 255)
#define SMALL   rgba(255, 228, 132, 255)
#define EMBER   rgba(184, 116, 24, 255)
#define OFF     rgba(5, 10, 24, 255)
#define NONE    rgba(0, 0, 0, 0)

enum { W = SCI_LAB_GLASS_W, H = SCI_LAB_GLASS_H };

static void box(int x, int y, int w, int h, SDL_Color c) { if (w > 0 && h > 0) fill_rect(x, y, w, h, c); }

static SDL_Color between(SDL_Color a, SDL_Color b, int k) {
	return rgba(a.r + (b.r - a.r) * k / 256, a.g + (b.g - a.g) * k / 256, a.b + (b.b - a.b) * k / 256, 255);
}

int camp_breath(int t) { t &= 127; return camp_ease(t < 64 ? t : 128 - t, 64); }

/* ---- what it copies ---- */

/* A block for each letter of a name it does not say, and the ending every
 * Navi's has; filled from the left as the count runs. As the count is
 * full each block turns into its letter. */
enum { BLOCK_W = 9, BLOCK_H = 12, BLOCK_Y = 7 };
int camp_count_shown(void) { return camp.count + (camp.twitch > 0); }

static void count(void) {
	const char *name = camp_word(READ_NAME), *end = camp_word(READ_ENDING);
	int percent = camp_count_shown(), wide = CAMP_BLOCKS * (BLOCK_W + 1) + 1 + look_title_width(end), x = (W - wide) / 2, full = CAMP_BLOCKS * BLOCK_W * percent / 100;
	for (int k = 0; k < CAMP_BLOCKS; ++k, full -= BLOCK_W) {
		int bx = x + k * (BLOCK_W + 1), w = full > BLOCK_W ? BLOCK_W : full;
		box(bx, BLOCK_Y, BLOCK_W, BLOCK_H, NET_IN);
		box(bx + 1, BLOCK_Y + 1, BLOCK_W - 2, BLOCK_H - 2, FIELD);
		box(bx, BLOCK_Y, w, BLOCK_H, camp.wall == WALL_NAME ? COPY_IN : between(COPY_IN, COPY, camp_breath(camp.wall_t + 8 * k) / 2 + 64));
		int t = camp.wall_t - k * CAMP_LETTER_FRAMES;
		if (camp.wall != WALL_NAME || t < 0) continue;
		char letter[2] = { name[k], 0 };
		look_title(bx + (BLOCK_W - look_title_width(letter) + 1) / 2, BLOCK_Y + 3, letter, t < 6 ? WHITE : COPY);
	}
	look_title(x + CAMP_BLOCKS * (BLOCK_W + 1) + 1, BLOCK_Y + 3, end, COPY);
	char number[8];
	snprintf(number, sizeof number, "%d%%", percent);
	text_draw(W / 2, BLOCK_Y + BLOCK_H + 6, number, camp.halted ? SAFE : NET, TEXT_CENTER);
	if (camp.halted) box(x, BLOCK_Y + BLOCK_H + 2, wide, 1, SAFE);
}

/* ---- the Net from its side ---- */

enum { LINES_W = 44, LINE_GAP = 4, DEEP_FROM = 50, NO_BOTTOM = 90 };
static int inset(int n) { return n % 3 == 0 ? 0 : n % 3 == 1 ? 6 : 3; }

/* A line a layer, down to the bottom, and then on. The number runs away
 * from whoever reads it. */
static void depth(void) {
	int t = camp.wall_t - DEEP_FROM, run_on = t < 0 ? 0 : t * t * LINE_GAP / 60, past = run_on / LINE_GAP;
	for (int y = 1 - run_on % LINE_GAP, n = 1 + past; y < H; y += LINE_GAP, ++n) {
		if (n > SHORT_LAYERS + past + 1) break;
		if (y >= 0) box(4 + inset(n), y, LINES_W - 2 * inset(n), n == SHORT_LAYERS ? 2 : 1, n > SHORT_LAYERS ? COPY : NET);
	}
	char number[12];
	if (past < NO_BOTTOM) snprintf(number, sizeof number, "%d", SHORT_LAYERS + past);
	else snprintf(number, sizeof number, "%s", camp_word(READ_NO_END));
	text_draw_scaled(76, 10, number, past ? COPY : NET, TEXT_CENTER, 2);
}

/* The small one, wherever it is down there: yellow, and it breathes, `lit`
 * to 256. By way of an ember's colour: halfway to the field it was as grey
 * as the spot, and is not to be taken for that. */
void camp_paint_small(int x, int y, int lit) {
	SDL_Color c = lit < 128 ? between(FIELD, EMBER, lit * 2) : between(EMBER, SMALL, lit * 2 - 256);
	box(x - 1, y, 3, 1, c);
	box(x, y - 1, 1, 3, c);
}

/* The second one, down there: a light among the lines, on its way to one
 * place and the next (and in a friend's scene the Navi who is lost). A
 * layer over him, where he was a moment ago, the small one. */
enum { LEG = 70, LEG_MOVES = 46, OVER_HIM = 2 * LINE_GAP, BEHIND_HIM = 22 };
static void below(int scroll) {
	for (int y = 1 - scroll % LINE_GAP, n = 20 + scroll / LINE_GAP; y < H; y += LINE_GAP, ++n)
		if (y >= 0) box(6 + inset(n), y, W - 12 - 2 * inset(n), 1, NET_IN);
}

static void on_his_way(int t, int *x, int *y) {
	static const int8_t stop[][2] = { { 30, 20 }, { 58, 12 }, { 44, 28 }, { 74, 24 }, { 22, 14 }, { 62, 32 } };
	enum { STOPS = sizeof stop / sizeof *stop };
	int k = t / LEG % STOPS, n = (k + 1) % STOPS, e = camp_ease(t % LEG, LEG_MOVES);
	*x = stop[k][0] + (stop[n][0] - stop[k][0]) * e / 256;
	*y = stop[k][1] + (stop[n][1] - stop[k][1]) * e / 256;
}

static void moves(void) {
	int t = camp.wall_t, x, y;
	bool lost = camp.scene >= CAMP_FOR_FRIEND;
	below(t / 3);
	if (!lost) {
		on_his_way(t > BEHIND_HIM ? t - BEHIND_HIM : 0, &x, &y);
		camp_paint_small(x, y - OVER_HIM, 80 + camp_breath(t) * 176 / 256);
	}
	on_his_way(t, &x, &y);
	box(x - 3, y - 3, 7, 7, lost ? NET_IN : COPY_IN);
	box(x - 1, y - 1, 3, 3, lost ? SAFE : COPY);
}

/* It comes to rest on the line of the layer MegaMan fell on, and that
 * layer's number comes up beside it (in a dream it's just far down) */
enum { RESTS = 80, NUMBER = 24, SOMEWHERE = 14 };
static void waits(void) {
	int t = camp.wall_t, way = 256 - camp_ease(t, RESTS), fell = camp_fell_on(), at = fell ? fell : SOMEWHERE, mid = H / 2 + 1;
	for (int k = -mid / LINE_GAP; mid + k * LINE_GAP < H; ++k)
		if (at + k > 0) box(4 + inset(at + k), mid + k * LINE_GAP, LINES_W - 2 * inset(at + k), 1, !k && t >= RESTS ? NET : NET_IN);
	int x = 4 + LINES_W / 2 - 16 * way / 256, y = mid - 11 * way / 256;
	box(x - 3, y - 3, 7, 7, t < RESTS ? COPY_IN : between(FIELD, COPY_IN, camp_breath(t - RESTS)));
	box(x - 1, y - 1, 3, 3, COPY);
	camp_paint_small(x, y - OVER_HIM, 80 + camp_breath(t) * 176 / 256);
	if (t < RESTS + NUMBER || !fell) return;
	char number[12];
	snprintf(number, sizeof number, "%d", at);
	text_draw_scaled(76, 10, number, COPY, TEXT_CENTER, 2);
}

/* A word on the glass a letter every `each` frames, `t` after its first.
 * The lines give way to it: with one of them through it an O read as an N. */
static void lettered(int x, int y, const char *word, int t, int each, SDL_Color c) {
	char shown[12];
	int letters = t / each + 1;
	if (t < 0) return;
	snprintf(shown, sizeof shown, "%.*s", letters < (int)sizeof shown ? letters : (int)sizeof shown - 1, word);
	box(x - 2, y - 2, look_title_width(shown) + 4, 11, FIELD);
	look_title(x, y, shown, c);
}

/* Something small a long way down, and it's awake. The glass has a name
 * for the two above it, and for this one what any machine has. */
enum { NOBODY_AFTER = 110, NOBODY_X = 61, NOBODY_Y = 33, NOBODY_CLEAR = 7, DOWN_THERE = 28 };
static void unknown(int t) {
	const char *word = camp_word(READ_UNKNOWN);
	lettered(NOBODY_X - NOBODY_CLEAR - look_title_width(word), NOBODY_Y - 3, word, t, CAMP_LETTER_FRAMES, SMALL);
}

static void nobody(void) {
	int t = camp.wall_t - NOBODY_AFTER;
	below(camp.wall_t < NOBODY_AFTER ? camp_ease(camp.wall_t, NOBODY_AFTER) * DOWN_THERE / 256 : DOWN_THERE);
	if (t < 0) return;
	camp_paint_small(NOBODY_X, NOBODY_Y, camp_breath(t));
	unknown(camp.wall_t - CAMP_UNKNOWN_FROM);
}

/* Who started the backup, asked of the one who keeps the record of it. It
 * prints what it always prints, and comes to the only name it has. */
enum { STARTED_KEY = 5, STARTED_FROM = 30, STARTED_BY = 76, STARTED_NAME = 190, STARTED_X = 5, STARTED_Y = 4, STARTED_LINE = 10 };
static void started(void) {
	below(DOWN_THERE);
	camp_paint_small(NOBODY_X, NOBODY_Y, camp_breath(camp.time));
	lettered(STARTED_X, STARTED_Y, camp_word(READ_STARTED), camp.wall_t - STARTED_FROM, STARTED_KEY, NET);
	lettered(STARTED_X, STARTED_Y + STARTED_LINE, camp_word(READ_BY), camp.wall_t - STARTED_BY, STARTED_KEY, NET);
	unknown(camp.wall_t - STARTED_NAME);
}

/* (whether word `read` has its next letter at that frame) */
static bool comes(int read, int t, int each) { return t >= 0 && t % each == 0 && (size_t)(t / each) < strlen(camp_word(read)); }

bool camp_started_key(void) {
	int t = camp.wall_t;
	return camp.wall == WALL_STARTED && (comes(READ_STARTED, t - STARTED_FROM, STARTED_KEY) || comes(READ_BY, t - STARTED_BY, STARTED_KEY) ||
		comes(READ_UNKNOWN, t - STARTED_NAME, CAMP_LETTER_FRAMES));
}

/* ---- MegaMan's signal ---- */

/* A beat every PULSE pixels, running to the left: what reached the
 * glass's right edge `at` frames in */
enum { PULSE = 33, SIGNAL_CUT = 40, SIGNAL_BACK = 10, LONG = 1 << 20 };
static int beat(int at) {
	static const int8_t shape[] = { 0, -1, -2, -1, 0, 2, -9, -5, 6, 3, 0, -1, -2, -2, -1 };
	int k = at % PULSE;
	return k >= 0 && k < (int)sizeof shape ? shape[k] : 0;
}

static void trace(int y, int t, int from, int to, SDL_Color c) {
	int last = y;
	for (int x = 0; x < W; ++x) {
		int at = t - (W - x), v = y + (at >= from && at < to ? beat(at - from) : 0);
		box(x, v < last ? v : last, 1, abs(v - last) + 1, c);
		last = v;
	}
}

static void whose(int y, SDL_Color c) { look_caps(4, y, camp_word(READ_SIGNAL), c, NONE); }

static void signals(void) {
	int t = camp.wall_t + W;   /* (the glass is full as it comes on) */
	int wall = camp.wall != WALL_NOW ? camp.wall : camp_knew_him() ? WALL_SAFE : camp_knew(CAMP_TWO_SIGNALS) ? WALL_BOTH : WALL_BACK;
	if (wall == WALL_SIGNAL) {
		bool gone = camp.wall_t > SIGNAL_CUT;
		whose(4, gone ? COPY : NET);
		trace(25, t, 0, W + SIGNAL_CUT, gone ? COPY : SAFE);
		if (camp.wall_t > SIGNAL_CUT + 30) look_caps(4, 32, camp_word(READ_LOST), COPY, NONE);
	} else if (wall == WALL_BACK) {
		whose(4, NET);
		trace(25, t, W + SIGNAL_BACK, LONG, SAFE);
	} else {
		/* (and a third, once it has a name: no heart to show, but the light) */
		bool safe = wall == WALL_SAFE, three = safe && camp.wall == WALL_NOW && camp_knew_its_name();
		whose(three ? 1 : 3, NET);
		trace(three ? 11 : 14, t, 0, LONG, SAFE);
		whose(three ? 16 : 23, safe ? NET : COPY);
		trace(three ? 26 : 34, t + PULSE / 2, 0, LONG, safe ? SAFE : COPY);
		if (!three) return;
		look_caps(CAMP_ITS_X + 6, CAMP_ITS_Y - 2, camp_word(READ_ITS_NAME), SMALL, NONE);
		camp_paint_near(CAMP_ITS_X, CAMP_ITS_Y, 176 + camp_breath(camp.time) * 80 / 256);
	}
}

/* ---- and where the second area stood ---- */

/* A spot, from the first way home on, over whatever else the glass shows:
 * grey, and no edge to it. It has a beat, it never moves, and it's bigger
 * when one looks again: by a scene told, by MegaMan's first deletion twice
 * as much, and once while they all have looked away for a moment. The glass
 * has a word for each of its lights, and none for this one. For one scene
 * it isn't there (docs/game/unknown-caller.md, What nobody knows). */
enum { SPOT_X = 84, SPOT_Y = 31, SPOT_AFTER = 190, SPOT_COMES = 160 };
enum { SPOT_FIRST = 40, SPOT_BY = 8, SPOT_MOST = 128, SPOT_SINCE = 24 };   /* (how far it reaches, in 16ths of a pixel) */

/* How much of it there is, 0-256, and how far it reaches */
static int spot_here(void) {
	bool gone = camp_knew(CAMP_FIRST_HOME);
	if (camp.scene == CAMP_OPENING || (camp.scene == CAMP_FELL && !gone) || camp_story_clean()) return 0;
	if (camp.scene != CAMP_FIRST_HOME || camp.wall >= WALL_COUNT) return 256;
	return camp.wall == WALL_GONE ? camp_ease(camp.wall_t - SPOT_AFTER, SPOT_COMES) : 0;
}

static int spot_reach(void) {
	int seen = 2 * (camp_knew(CAMP_FELL) || (camp.scene == CAMP_FELL && camp.wall == WALL_COUNT)) + 3 * (camp_knew(CAMP_DUST) || camp.grown);
	for (int scene = CAMP_FIRST_HOME; scene <= CAMP_HE_IS_HOME; ++scene) seen += scene != CAMP_FELL && camp_knew(scene);
	int reach = SPOT_FIRST + SPOT_BY * seen;
	/* (and more than that, however large it was, as Lan sees it) */
	return (reach < SPOT_MOST ? reach : SPOT_MOST) + (camp_knew(CAMP_DREW) || camp.scene == CAMP_DREW ? SPOT_SINCE : 0);
}

/* About (at_x, at_y) of a picture `w` pixels wide */
static void spot(uint32_t *to, int w, int at_x, int at_y, int reach) {
	static const int grey[3] = { 104, 108, 116 };
	int here = spot_here(), all = reach * reach, far = (reach + 15) / 16;
	if (!here) return;
	here = here * (120 + camp_breath(camp.time) * 90 / 256) / 256;
	for (int y = -far; y <= far; ++y) for (int x = -far; x <= far; ++x) {
		int k = (all - 256 * (x * x + y * y)) * 256 / all;
		if (k <= 0) continue;
		k = k * k / 256 * here / 256;
		uint32_t *p = &to[(at_y + y) * w + at_x + x], out = 0xFF;
		for (int shift = 24; shift; shift -= 8) {
			int c = (int)(*p >> shift & 0xFF);
			out |= (uint32_t)(c + (grey[3 - shift / 8] - c) * k / 256) << shift;
		}
		*p = out;
	}
}

void camp_paint_spot(uint32_t *to, bool large) {
	if (large) spot(to, EMU_W, SPOT_X * EMU_W / W, SPOT_Y * EMU_H / H, spot_reach() * EMU_W / W);
	else spot(to, W, SPOT_X, SPOT_Y, spot_reach());
}

void camp_paint_spot_near(uint32_t *to) { spot(to, EMU_W, CAMP_SPOT_X, CAMP_SPOT_Y, spot_reach() * CAMP_SPOT_NEAR); }

enum { SPOT_ALL = SPOT_MOST + SPOT_SINCE, SPOT_NEAR = (SPOT_ALL * CAMP_SPOT_NEAR + 15) / 16 };
_Static_assert(SPOT_X + (SPOT_ALL + 15) / 16 < W && SPOT_Y + (SPOT_ALL + 15) / 16 < H, "The spot reaches off the glass");
_Static_assert(SPOT_X * EMU_W / W + (SPOT_ALL * EMU_W / W + 15) / 16 < EMU_W && SPOT_Y * EMU_H / H + (SPOT_ALL * EMU_W / W + 15) / 16 < EMU_H, "... or the picture");
_Static_assert(CAMP_SPOT_X + SPOT_NEAR < EMU_W && CAMP_SPOT_Y - SPOT_NEAR >= 0 && CAMP_SPOT_Y + SPOT_NEAR < EMU_H, "... from near by, too");

/* ---- it comes up ---- */

/* The layers go down past it, and it goes up the glass: from right under
 * the spot, by the long way round it, to the top. It leaves a dot of itself
 * every few pixels. The first time it gets to layer 12, the second time from
 * where it stood right to the door. */
enum { A_LAYER = 16, FIRST_FROM = 34, FIRST_TO = 12 };                     /* (CB_DEEP's are in 16ths of a layer) */
enum { RISE_X = SPOT_X, RISE_LOW = 38, RISE_HIGH = 7, ROUND_BY = 19, ROUND_FROM = 13, LINES_FROM = 56, DOT_EACH = 3 };

static int deep_at(int t) { return camp.deep.from + (camp.deep.to - camp.deep.from) * camp_ease(t, camp.deep.len) / 256; }
static int layer_of(int deep) { return (deep + A_LAYER / 2) / A_LAYER; }
int camp_deep_shown(void) { return layer_of(camp.deep.now); }
bool camp_deep_passes(void) {
	return camp.wall == WALL_RISES && camp.deep.t && camp.deep.len && layer_of(deep_at(camp.deep.t)) != layer_of(deep_at(camp.deep.t - 1));
}

/* On its way up the glass at row `v` of it, in 16ths of a pixel */
static void round_it(int v, int *x, int *y) {
	int off = abs(v - 16 * SPOT_Y);
	*x = RISE_X - (ROUND_BY * camp_ease(16 * ROUND_FROM - off, 16 * ROUND_FROM) + 128) / 256;
	*y = (v + 8) / 16;
}

/* ... having come up to `deep` */
static int rise_from(void) { return A_LAYER * (camp.scene == CAMP_DOOR ? camp_stands_on() : FIRST_FROM); }
static void rise_at(int deep, int *x, int *y) {
	int from = rise_from(), way = from - (camp.scene == CAMP_DOOR ? A_LAYER : A_LAYER * FIRST_TO);
	round_it(16 * RISE_LOW + 16 * (RISE_HIGH - RISE_LOW) * (from - deep) / way, x, y);
}

/* What is near by is not as small as that */
void camp_paint_near(int x, int y, int lit) {
	SDL_Color round_it_is = between(FIELD, EMBER, lit * 5 / 8);
	box(x - 2, y - 1, 5, 3, round_it_is);
	box(x - 1, y - 2, 3, 5, round_it_is);
	camp_paint_small(x, y, lit);
}

static void rises(void) {
	int deep = camp.deep.now, x, y;
	rise_at(deep, &x, &y);
	for (int n = 1; n < 100; ++n) {
		int v = y + (n * A_LAYER - deep) * LINE_GAP / A_LAYER;
		if (v >= 0 && v < H) box(LINES_FROM + inset(n), v, W - 3 - LINES_FROM - 2 * inset(n), 1, NET_IN);
	}
	for (int was = rise_from(), last_u = -DOT_EACH, last_v = 0; was > deep; --was) {
		int u, v;
		rise_at(was, &u, &v);
		if ((u - last_u) * (u - last_u) + (v - last_v) * (v - last_v) < DOT_EACH * DOT_EACH || (abs(u - x) < DOT_EACH && abs(v - y) < DOT_EACH)) continue;
		box(last_u = u, last_v = v, 1, 1, EMBER);
	}
	camp_paint_near(x, y, 128 + camp_breath(camp.time * 2) / 2);
	look_title(STARTED_X, STARTED_Y, camp_word(READ_UNKNOWN), SMALL);
	char number[12];
	snprintf(number, sizeof number, "%d", camp_deep_shown());
	text_draw_scaled(LINES_FROM / 2, 14, number, COPY, TEXT_CENTER, 2);
}

/* With nothing to carry it comes up from under the glass, no faster than
 * one walks, the long way round that spot once more, and along the top edge
 * out to the left, where his desk is */
enum { ALONE_UP = 210, ALONE_OUT = 90, ALONE_TRAIL = 7, ALONE_APART = 6 };
static bool alone_at(int t, int *x, int *y) {
	if (t < 0) return false;
	round_it(16 * (H + 4) - 16 * (H + 4 - RISE_HIGH) * (t < ALONE_UP ? t : ALONE_UP) / ALONE_UP, x, y);
	int out = camp_ease(t - ALONE_UP, 2 * ALONE_OUT) * 2;   /* (it is at its fastest as it leaves) */
	*x -= (RISE_X + 6) * out / 256;
	*y -= 3 * out / 256;
	return *x > -4 && *y < H + 3;
}

static void alone(void) {
	int x, y;
	for (int k = ALONE_TRAIL; k > 0; --k) if (alone_at(camp.wall_t - k * ALONE_APART, &x, &y)) box(x, y, 1, 1, EMBER);
	if (alone_at(camp.wall_t, &x, &y)) camp_paint_near(x, y, 160 + camp_breath(camp.time) * 96 / 256);
}

/* With nothing on it, what is left has a light of its own: it, while it is
 * not in his lamp, and that spot, far from each other and in one beat */
static void night(void) {
	int lit = (150 + camp_breath(camp.time) * 106 / 256) * (256 - camp.lamp.now) / 256;
	box(0, 0, W, H, OFF);
	if (lit > 24) camp_paint_near(CAMP_ITS_X, CAMP_ITS_Y, lit);
}

void camp_paint_field(int w, int h) {
	box(0, 0, w, h, FIELD);
	for (int u = 9; u < w; u += 10) box(u, 0, 1, h, GRID);
	for (int v = 6; v < h; v += 10) box(0, v, w, 1, GRID);
	/* (a line of light down the glass, slowly) */
	int glint = camp.wall_t / 5 % (h + 30);
	if (glint < h) box(0, glint, w, 1, rgba(180, 220, 255, 40));
}

void camp_paint(uint32_t *to) {
	camp_paint_field(W, H);
	switch (camp.wall) {
	case WALL_COUNT: case WALL_NAME: count(); break;
	case WALL_DEPTH: depth(); break;
	case WALL_MOVES: moves(); break;
	case WALL_WAITS: waits(); break;
	case WALL_NOBODY: nobody(); break;
	case WALL_STARTED: started(); break;
	case WALL_RISES: rises(); break;
	case WALL_ALONE: alone(); break;
	case WALL_NIGHT: night(); break;
	case WALL_SIGNAL: case WALL_BACK: case WALL_BOTH: case WALL_SAFE: case WALL_NOW: signals(); break;
	default: camp_screen_paint(to); break;
	}
	/* (among the pages it is one of them: camp_album.c) */
	if (camp.wall != WALL_ALBUM) camp_paint_spot(to, false);
}
