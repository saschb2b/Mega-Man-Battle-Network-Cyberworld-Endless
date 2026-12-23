/* The corner and the light (duty_mick.h). Nobody here is a number to the
 * player: how brave somebody is shows in their eyes, how much time is
 * left in the lamp. The song is as long as the search, and a device
 * without sound plays by the same frames. */
#include "duty_mick.h"

#include <stdlib.h>

#include "audio.h"
#include "bn6_expression.h"
#include "emu.h"

/* The pad pushes the light and it glides to a stop, about ten pixels from
 * its full speed and one from a tap. */
enum { PUSH = 26, DRAG = 30, TOP = 435, FAST = 230, STILL = 26 };
enum { EDGE_L = 16, EDGE_R = 224, EDGE_T = 40, EDGE_B = 134 };
/* Row by row from the back corner, and the lane in front of each */
enum { BACK = 56, ROW = 28, LANE = 14, ASIDE = 20, BEHIND = 9, FRONT = 150 };
enum { RUN = 486, STROLL = 230, HOME = 300 };
enum { LIT = 5, OPEN = 100, REST = 84, TALL = 5 };
enum { CHEERING = 96, WRONG = 46, PUZZLED = 34, OFF = 262 };   /* the end: the hop, and tonight's Navi off home the wrong way first */

static MickRoom M;

const MickRoom *mick_room(void) { return &M; }
MickRoom *mick_way_room(void) { return &M; }

int mick_dice(int n) {
	M.dice = M.dice * 1103515245u + 12345u;
	return (int)(M.dice >> 16) % n;
}

static int root(int n) {
	int r = 0;
	for (int bit = 1 << 14; bit; bit >>= 1)
		if ((r + bit) * (r + bit) <= n) r += bit;
	return r;
}

int mick_away(int x, int y) {
	int dx = x - M.x / MICK_PX, dy = (y - M.y / MICK_PX) * 3 / 2;
	return root(dx * dx + dy * dy);
}

static bool cry(int what) { return what == SAY_EEK || what == SAY_ROAR || what == SAY_FOUND || what == SAY_ACHOO || what == SAY_THIS_WAY; }
int mick_say_lasts(int what) { return cry(what) ? OPEN - 30 : OPEN + 10; }

int mick_breath(void) {
	const MickShy *s = &M.shy[M.closest < 0 ? 0 : M.closest];
	if (M.closest < 0 || s->doing != SHY_HIDING || s->nerve < MICK_PEEK || !M.still) return 0;
	return 256 * (s->nerve < MICK_NERVE ? s->nerve - MICK_PEEK : MICK_NERVE - MICK_PEEK) / (MICK_NERVE - MICK_PEEK);
}

/* One line at a time. A cry comes first, and is over soon. Then a hello. */
void mick_say(int what, int who) {
	if (M.say && M.tick - M.said < (cry(what) ? 20 : what == SAY_SAFE ? 40 : OPEN)) return;
	M.say = what;
	M.who = who;
	M.said = M.tick;
}

/* Mick, over his shoulder, and each of it once */
static void tip(int what) {
	if (M.told & (1u << what)) return;
	if (M.say && M.tick - M.said < 60) return;
	M.told |= 1u << what;
	M.say = SAY_NOTHING;
	mick_say(what, -1);
}

/* ---- the places ---- */

/* Two, three and four things to hide behind, then the gaps between them
 * where somebody can stand in the open. */
static int row_of(int spot) {
	static const uint8_t row[] = { 0, 0, 1, 1, 1, 2, 2, 2, 2, 0, 1, 1, 2, 2, 2 };
	return row[spot];
}

static MickPoint place(int spot) {
	static const MickPoint open[] = { { 120, 60 }, { 90, 90 }, { 150, 90 }, { 60, 118 }, { 180, 118 }, { 120, 118 } };
	return spot < MICK_SPOTS ? M.spot[spot].at : open[spot - MICK_SPOTS];
}

/* How tall the things are. Their pictures are in duty_mick_props.c. */
int mick_thing_top(int thing) {
	static const uint8_t top[MICK_SPOTS] = { 41, 42, 44, 37, 38, 25, 32, 27, 32 };
	return top[thing];
}

/* How high their eyes are: over the top of whatever they hide behind */
int mick_eyes_at(const MickShy *s) {
	bool behind = s->doing == SHY_HIDING && s->spot < MICK_SPOTS;
	return behind ? M.spot[s->spot].at.y - mick_thing_top(M.spot[s->spot].thing) - 4 : s->y / MICK_PX - 22;
}

/* The light is as near as it is to any of them, from the eyes to the floor. */
static int from_light(int x, int eyes, int floor) {
	int y = M.y / MICK_PX;
	return mick_away(x, y < eyes ? eyes : y > floor ? floor : y);
}

int mick_gap(const MickShy *s) { return from_light(s->x / MICK_PX, mick_eyes_at(s), s->y / MICK_PX - 4); }

/* ... and to a thing, or to a place in the open */
int mick_off(int spot) {
	MickPoint p = place(spot);
	return from_light(p.x, p.y - (spot < MICK_SPOTS ? mick_thing_top(M.spot[spot].thing) + 4 : 22), p.y - (spot < MICK_SPOTS ? 13 : 4));
}

static bool in_open(const MickShy *s) { return s->way == WAY_PRESENT || s->way == WAY_MAP || s->way == WAY_SEAT; }

/* A shadow wants room above it, and a sign nothing in front of it. */
static bool roomy(const MickShy *s) { return s->way == WAY_HEEL || s->way == WAY_SIGN; }

static bool taken(int spot) {
	for (int i = 0; i < M.people; ++i)
		if (M.shy[i].doing <= SHY_RUNNING && M.shy[i].spot == spot) return true;
	return false;
}

/* The gap in `row` that takes somebody least out of their way */
static int gap(int row, int from, int to) {
	int best = 120, least = 999;
	for (int i = 0; i <= row; ++i) {
		int x = 120 + 60 * i - 30 * row, way = abs(x - from) + abs(x - to);
		for (int k = 0; k < M.people; ++k)
			if (M.shy[k].doing == SHY_HIDING && in_open(&M.shy[k]) && abs(M.shy[k].x / MICK_PX - x) < 12) way += 200;
		if (M.sign.y && abs(M.sign.x - x) < 14 && abs(M.sign.y - BACK - ROW * row) < 10) way += 200;
		if (way < least) { least = way; best = x; }
	}
	return best;
}

static void leg(MickShy *s, int x, int y) {
	if (s->legs < (int)(sizeof s->to / sizeof *s->to)) s->to[s->legs++] = (MickPoint){ (int16_t)x, (int16_t)y };
}

static int lane(int row) { return BACK + ROW * row + LANE; }

/* The lane nearest to `y` */
int mick_lane(int y) {
	int r = (y - lane(0) + ROW / 2) / ROW;
	return y < lane(0) ? 0 : r < MICK_ROWS ? r : MICK_ROWS - 1;
}

/* Round everything in the way: out from behind their thing, into the lane
 * in front of `row`, through the gaps to the one in front of row `to`,
 * then where they want to be */
void mick_route(MickShy *s, int row, int to, MickPoint end) {
	int x = s->x / MICK_PX;
	s->leg = s->legs = 0;
	if (s->doing == SHY_HIDING && !in_open(s)) {
		x = place(s->spot).x + s->side * ASIDE;
		leg(s, x, s->y / MICK_PX);
	}
	leg(s, x, lane(row));
	while (row != to) {
		x = gap(to > row ? row + 1 : row, x, end.x);
		leg(s, x, lane(row));
		row += to > row ? 1 : -1;
		leg(s, x, lane(row));
	}
	leg(s, end.x, lane(row));
	leg(s, end.x, end.y);
}

/* The row whose lane they step into */
static int out_into(const MickShy *s) { return in_open(s) ? mick_lane(s->y / MICK_PX) : row_of(s->spot); }

static int facing(int dx, int dy) {
	static const uint8_t way[3][3] = { { 7, 0, 1 }, { 6, 4, 2 }, { 5, 4, 3 } };
	int ax = abs(dx), ay = abs(dy);
	int u = 2 * ax < ay ? 0 : dx > 0 ? 1 : -1, v = 2 * ay < ax ? 0 : dy > 0 ? 1 : -1;
	return way[v + 1][u + 1];
}

void mick_walk(MickShy *s, int speed) {
	while (speed > 0 && s->leg < s->legs) {
		int dx = s->to[s->leg].x * MICK_PX - s->x, dy = s->to[s->leg].y * MICK_PX - s->y;
		int far = 8 * root(dx / 8 * (dx / 8) + dy / 8 * (dy / 8)), go = far < speed ? far : speed;
		if (far > 64) s->face = facing(dx, dy);
		s->x += far > speed ? dx * go / far : dx;
		s->y += far > speed ? dy * go / far : dy;
		s->step += go;
		speed -= far > speed ? speed : far + 1;
		if (far <= go) ++s->leg;
	}
}

/* ---- what somebody does ---- */

static void now(MickShy *s, int doing) {
	s->doing = doing;
	s->age = 0;
}

static void settle(MickShy *s) {
	MickPoint at = place(s->spot);
	now(s, SHY_HIDING);
	s->x = at.x * MICK_PX;
	s->y = (at.y - (in_open(s) ? 0 : BEHIND)) * MICK_PX;
	s->nerve = s->lit = s->wince = s->left = s->clue = 0;
	s->sneaks = false;
	s->face = 4;
	mick_way_begin(s);
}

int mick_sight(const MickShy *s) {
	for (int i = 0; i < 40; ++i) {
		int k = mick_dice(MICK_SPOTS);
		if (!taken(k) && k != s->spot && mick_off(k) > MICK_NEAR + 20) return k;
	}
	return -1;
}

/* A free place right beside `spot`, for a brother, -1 none */
static int beside(int spot) {
	for (int d = -1; d <= 1; d += 2) {
		int k = spot + d;
		if (k >= 0 && k < MICK_SPOTS && row_of(k) == row_of(spot) && !taken(k)) return k;
	}
	return -1;
}

/* Out of the light and within reach of it. Whoever has been frightened
 * twice doesn't go far. */
static int refuge(const MickShy *s) {
	int from = in_open(s) ? MICK_SPOTS : 0, to = in_open(s) ? 15 : MICK_SPOTS, best = s->spot, most = -9999;
	if (s->way == WAY_BROTHERS && s == &M.shy[3] && M.shy[2].doing == SHY_RUNNING) {
		int k = beside(M.shy[2].spot);
		if (k >= 0) return k;
	}
	for (int k = from; k < to; ++k) {
		int d = mick_off(k), like = mick_dice(60) - abs(d - (s->ran > 1 ? 80 : 115));
		if (d < 64) like -= 300;
		if (k == s->spot || taken(k)) continue;
		if (s->way == WAY_BROTHERS && beside(k) < 0) like -= 200;
		if (roomy(s)) like += 90 * row_of(k);
		if (like > most) { most = like; best = k; }
	}
	return best;
}

static void fright(MickShy *s) {
	++s->ran;
	M.fright = M.tick;
	audio_sfx_from(0, BN6_SOUND_FALL);
}

void mick_run(MickShy *s, bool scared) {
	int spot = refuge(s);
	MickPoint at = place(spot);
	int side = at.x < 120 ? 1 : -1, row = row_of(spot);
	if (in_open(s)) mick_route(s, out_into(s), row, at);
	else {
		if (s->way == WAY_SIGN) mick_route(s, out_into(s), row, (MickPoint){ (int16_t)(at.x + side * MICK_SIGN_AT), (int16_t)(at.y + 2) });
		else mick_route(s, out_into(s), row, (MickPoint){ (int16_t)(at.x + side * ASIDE), (int16_t)(at.y - BEHIND) });
		if (s->way == WAY_SIGN) leg(s, at.x + side * ASIDE, at.y - BEHIND);
		leg(s, at.x, at.y - BEHIND);
	}
	s->spot = spot;
	s->side = side;
	now(s, SHY_RUNNING);
	s->nerve = 0;
	s->sneaks = false;
	if (scared) fright(s);
}

/* Not from where the light is, one at a time, and not all the time */
void mick_sneak(MickShy *s, int d) {
	enum { RESTS = 400, NOW_AND_THEN = 200 };
	if (!M.tricks || d < MICK_FAR || s->age < RESTS || mick_dice(NOW_AND_THEN)) return;
	for (int i = 0; i < M.people; ++i) if (M.shy[i].doing == SHY_RUNNING) return;
	mick_run(s, false);
	s->sneaks = true;
}

/* Caught on tiptoe in the middle of the floor */
static void spotted(MickShy *s) {
	s->sneaks = false;
	s->age = 0;
	fright(s);
	mick_say(SAY_EEK, (int)(s - M.shy));
}

static int toward(int v, int to, int by) { return v < to - by ? v + by : v > to + by ? v - by : to; }

/* He takes his sign along, over his head, and plants it before he hides. */
static void carry(const MickShy *s) {
	enum { UP = 22 };
	bool held = s->leg > 1 && s->leg < s->legs - 2;
	MickPoint to = M.sign, at = place(s->spot);
	if (held) to = (MickPoint){ (int16_t)(s->x / MICK_PX), (int16_t)(s->y / MICK_PX) };
	else if (s->leg > 1) to = (MickPoint){ (int16_t)(at.x + s->side * MICK_SIGN_AT), (int16_t)(at.y + 2) };
	M.sign.x = (int16_t)toward(M.sign.x, to.x, 6);
	M.sign.y = (int16_t)toward(M.sign.y, to.y, 6);
	M.lift = toward(M.lift, held ? UP : 0, 4);
}

int mick_out(const MickShy *s) {
	return s->nerve > MICK_TOE ? ASIDE * (s->nerve - MICK_TOE) / (MICK_NERVE - MICK_TOE) : 0;
}

/* Into the light, on their own feet, all of them in it: to the lane just in
 * front of its middle, on the side they come from, and with nothing a row
 * further down before them */
void mick_come(MickShy *s) {
	enum { ROOM = 18, SIDE = 10, KNEES = 14 };
	int lx = M.x / MICK_PX, off = s->x / MICK_PX - lx, to = mick_lane(M.y / MICK_PX + KNEES), x = 0;
	for (; to < MICK_ROWS - 1; ++to) {
		x = gap(to + 1, lx, lx);
		if (abs(x - lx) <= ROOM) break;
	}
	if (to == MICK_ROWS - 1) x = lx + (off > SIDE ? SIDE : off < -SIDE ? -SIDE : off);
	if (!in_open(s)) s->x += s->side * mick_out(s) * MICK_PX;
	mick_route(s, out_into(s), to, (MickPoint){ (int16_t)x, (int16_t)lane(to) });
	now(s, SHY_COMING);
}

static int seat_x(int seat) {
	static const int at[MICK_SEATS] = { 70, 146, 170, 46, 194, 218 };
	return at[seat];
}

static void safe(MickShy *s) {
	int i = (int)(s - M.shy);
	bool counts = true;
	now(s, SHY_SAFE);
	if (i >= 2)   /* (two brothers are one and the same to the lab) */
		for (int k = 2; k < M.people; ++k)
			if (M.shy[k].doing < SHY_SAFE) counts = false;
	if (!counts) return;
	s->prize = ++M.out;
	audio_sfx(SFX_GOT);
}

/* (as soon as the others let them get a word in) */
static void greet(MickShy *s) {
	int i = (int)(s - M.shy);
	if (!s->prize || s->greeted) return;
	mick_say(SAY_SAFE, i);
	s->greeted = M.say == SAY_SAFE && M.who == i;
}

static int free_seat(void) {
	int seat = 0;
	for (int i = 0; i < M.people; ++i)
		if (M.shy[i].doing >= SHY_LEAVING && M.shy[i].seat >= seat) seat = M.shy[i].seat + 1;
	return seat;
}

/* What they brought is MegaMan's now: down beside them, or over to the
 * front row from wherever they are. */
static void lay(MickShy *s) {
	int x = s->x / MICK_PX, y = s->y / MICK_PX;
	if (s->put.y || !s->prize) return;
	s->from = (MickPoint){ (int16_t)x, (int16_t)(y - 32) };
	s->put = (MickPoint){ (int16_t)(y > lane(MICK_ROWS - 1) ? x + 11 : seat_x(free_seat())), FRONT + 6 };
	s->laid = M.tick;
}

static void leave(MickShy *s) {
	s->seat = free_seat();
	mick_route(s, mick_lane(s->y / MICK_PX), MICK_ROWS - 1, (MickPoint){ (int16_t)seat_x(s->seat), FRONT });
	now(s, SHY_LEAVING);
}

bool mick_caught(MickShy *s, int d) {
	if (d < MICK_ON) ++s->lit;
	else if (s->lit) --s->lit;
	return s->lit > LIT;
}

/* One foot is out already when somebody sneezes. Back again! Staying where
 * the light is gets harder too, for now it's known where the other one
 * hides. The last one has only Mick to be startled by. */
static void startle(MickShy *s) {
	s->startled = true;
	s->wince = 40;
	s->nerve = MICK_PEEK + 50;
	audio_sfx(SFX_WIND);
	for (int i = 0; i < M.people; ++i) {
		MickShy *o = &M.shy[i];
		if (o == s || o->doing != SHY_HIDING || o->way == WAY_BROTHERS || mick_gap(o) < MICK_NEAR) continue;
		o->clue = CLUE_SNEEZE;
		o->left = 60;
		mick_say(SAY_ACHOO, i);
		return;
	}
	M.sneezed = M.tick;
	mick_say(SAY_ACHOO, -1);
}

/* (the first step is the hardest) */
static int braver(const MickShy *s, int d, int most) {
	int near = d < MICK_ON ? 0 : d - MICK_ON, by = 208 - 128 * near / (MICK_NEAR - MICK_ON);
	if (s->nerve > MICK_TOE) by = by * 5 / 8;
	return (by * most / 256 + 16) / 32;
}

void mick_dare(MickShy *s, int d, int most) {
	int was = s->nerve;
	bool away = d >= MICK_NEAR || M.closest != (int)(s - M.shy);
	if (away && s->wince) --s->wince;
	if (away) s->nerve -= 3;
	else if (M.speed > FAST) {
		if (!s->wince) tip(SAY_SLOWLY);
		s->nerve -= 45;
		s->wince = 34;
	} else if (M.speed > STILL) s->nerve -= 5;
	else if (s->wince) --s->wince;
	else s->nerve += braver(s, d, most);
	if (s->nerve < 0) s->nerve = 0;
	if (s->nerve <= was) return;
	bool peeks = was < MICK_PEEK && s->nerve >= MICK_PEEK, looks = was < MICK_LOOK && s->nerve >= MICK_LOOK;
	if (peeks) tip(SAY_HOLD);
	if (peeks || looks || (was < MICK_TOE && s->nerve >= MICK_TOE)) audio_sfx(SFX_STEP);   /* (somebody stirs behind there) */
	if (s->nerve >= MICK_TOE + 70 && !s->startled && (s->way == WAY_SHY || s->way == WAY_SINGER)) { startle(s); return; }
	if (s->nerve > MICK_PEEK && s->nerve < MICK_TOE && M.x != s->x) s->side = M.x > s->x ? 1 : -1;
}

/* Only where the light isn't. `kinds` has a bit for each CLUE_* they
 * give besides their eyes. */
void mick_clues(MickShy *s, int d, unsigned kinds) {
	static const uint8_t lasts[] = { 0, 84, 64, 46, 40, 90 };
	bool dark = d >= MICK_NEAR && !s->wince;
	if (s->left) {
		if (!dark && s->clue == CLUE_EYES) s->left = 1;
		if (!--s->left) { s->clue = CLUE_NONE; s->wait = 110 + mick_dice(170); }
		return;
	}
	if (!dark) { if (s->wait < 30) s->wait = 30; return; }
	if (s->wait-- > 0) return;
	s->clue = CLUE_EYES;
	if (kinds && s->shown % 2) {
		do s->clue = CLUE_TOE + mick_dice(4);
		while (!(kinds & (1u << s->clue)));
	}
	++s->shown;
	s->left = lasts[s->clue];
	if (s->clue == CLUE_SNEEZE) audio_sfx(SFX_WIND);
	if (s->clue == CLUE_WOBBLE) audio_sfx(SFX_STEP);
	if (s->clue == CLUE_CALL) mick_say(SAY_CALL, (int)(s - M.shy));
}

/* ---- the light ---- */

static int push(int v, int dir, int top) {
	if (dir) {
		v += dir * PUSH;
		if (dir * v < 0) v += dir * PUSH;   /* (turning round is quicker) */
		return v > top ? top : v < -top ? -top : v;
	}
	return abs(v) <= DRAG ? 0 : v - (v > 0 ? DRAG : -DRAG);
}

static void lamp(uint32_t keys) {
	int dx = !!(keys & KEY_RIGHT) - !!(keys & KEY_LEFT), dy = !!(keys & KEY_DOWN) - !!(keys & KEY_UP);
	int top = dx && dy ? TOP * 3 / 4 : TOP;
	M.vx = push(M.vx, dx, top);
	M.vy = push(M.vy, dy, top * 2 / 3);
	M.x += M.vx;
	M.y += M.vy;
	if (M.x < EDGE_L * MICK_PX || M.x > EDGE_R * MICK_PX) { M.x -= M.vx; M.vx = 0; }
	if (M.y < EDGE_T * MICK_PX || M.y > EDGE_B * MICK_PX) { M.y -= M.vy; M.vy = 0; }
	M.speed = abs(M.vx) + abs(M.vy) * 3 / 2;
	M.still = M.speed ? 0 : M.still + 1;
	if (dx || dy) M.moved = true;
}

/* ---- a frame ---- */

static void nearest(void) {
	int least = 9999;
	M.closest = -1;
	for (int i = 0; i < M.people; ++i) {
		int d = mick_gap(&M.shy[i]);
		if (M.shy[i].doing != SHY_HIDING || d >= least) continue;
		least = d;
		M.closest = i;
	}
}

static void somebody(MickShy *s) {
	++s->age;
	switch (s->doing) {
	case SHY_HIDING: mick_way_hide(s); break;
	case SHY_RUNNING:
		if (s->sneaks && mick_gap(s) < MICK_ON + 4) spotted(s);
		if (s->age < 14 && !s->sneaks) break;   /* (up in the air) */
		if (s->age % (s->sneaks ? 26 : 12) == 2) audio_sfx(SFX_STEP);
		mick_walk(s, s->sneaks ? STROLL : RUN);
		if (s->way == WAY_SIGN) carry(s);
		if (s->leg >= s->legs) { settle(s); s->wait = 50 + mick_dice(50); }
		break;
	case SHY_COMING:
		mick_walk(s, s->age > 150 ? HOME + 60 : STROLL);   /* (from the other end somebody hurries) */
		if (s->leg >= s->legs) safe(s);
		break;
	case SHY_SAFE:
		greet(s);
		if (s->age > REST && !M.over) leave(s);
		break;
	case SHY_LEAVING:
		mick_walk(s, HOME);
		if (s->leg >= s->legs) { now(s, SHY_SEATED); s->face = 4; lay(s); }
		break;
	case SHY_WRONG:   /* off home, and not that way */
		mick_walk(s, STROLL + 90);
		if (s->leg < s->legs) { s->timer = 0; break; }
		if (++s->timer < PUZZLED) break;
		s->leg = s->legs = 0;
		leg(s, s->face > 4 ? OFF : 240 - OFF, s->y / MICK_PX);   /* (back the way they came, and on) */
		now(s, SHY_HOME);
		mick_say(SAY_THAT_WAY, (int)(s - M.shy));
		break;
	case SHY_HOME: mick_walk(s, HOME + 160); break;
	default: break;
	}
}

/* Everybody is out. Tonight's one says they'll walk home on their own. */
static void off_home(void) {
	for (int i = MICK_WANTED - 1; i < M.people; ++i) {
		MickShy *s = &M.shy[i];
		int x = s->x / MICK_PX, last = MICK_ROWS - 1;
		x += x < 60 || (x >= 120 && x < 180) ? WRONG : -WRONG;
		lay(s);
		mick_route(s, mick_lane(s->y / MICK_PX), last, (MickPoint){ (int16_t)x, (int16_t)lane(last) });
		now(s, SHY_WRONG);
	}
	mick_say(SAY_THIS_WAY, MICK_WANTED - 1);
}

/* Whoever had a foot out already makes it with the last of the light. */
static void lights_out(void) {
	for (int i = 0; i < M.people; ++i) {
		MickShy *s = &M.shy[i];
		if (s->doing == SHY_HIDING && s->nerve >= MICK_TOE) mick_come(s);
	}
}

static bool on_the_way(void) {
	for (int i = 0; i < M.people; ++i)
		if (M.shy[i].doing == SHY_COMING) return true;
	return false;
}

/* What wears off */
static void fade(void) {
	if (M.flash) --M.flash;
	if (M.shake) --M.shake;
	if (M.say && M.tick - M.said > mick_say_lasts(M.say)) M.say = SAY_NOTHING;
}

/* What Mick has to say, and the lamp's click */
static void moments(void) {
	if (M.fright && M.tick == M.fright + 70) tip(SAY_NOT_AT);
	if (M.tick == 11) audio_sfx(SFX_DESC_OPEN);
	if (M.tick == M.length - 600) tip(SAY_LOW);
}

void mick_room_play(uint32_t keys) {
	++M.tick;
	fade();
	bool done = M.out >= M.wanted;
	if (!done && !M.over) {
		lamp(keys);
		M.off = keys & KEY_B ? M.off + 1 : M.off > 3 ? M.off - 3 : 0;
	}
	bool dark = M.tick >= M.length || M.off >= MICK_OFF;
	nearest();
	for (int i = 0; i < M.people; ++i) somebody(&M.shy[i]);
	moments();
	if (!M.over && (M.tick == M.length || M.off == MICK_OFF) && !done) lights_out();
	if (M.over) ++M.over;
	else if (done || (dark && !on_the_way())) {
		M.over = 1;
		if (!done) audio_sfx(SFX_DESC_CLOSE);
	}
	if (M.over == CHEERING && done) off_home();
}

bool mick_room_done(void) {
	const MickShy *s = &M.shy[MICK_WANTED - 1];
	if (M.out < M.wanted) return M.over > CHEERING + 30;
	return M.over > CHEERING && s->doing == SHY_HOME && s->leg >= s->legs;
}

/* ---- the deal ---- */

static void swap(int a, int b) {
	int t = M.spot[a].thing;
	M.spot[a].thing = M.spot[b].thing;
	M.spot[b].thing = t;
}

static void furnish(void) {
	for (int k = 0; k < MICK_SPOTS; ++k) {
		int r = row_of(k), i = k - (r == 0 ? 0 : r == 1 ? 2 : 5);
		M.spot[k].at = (MickPoint){ (int16_t)(120 + 60 * i - 30 * (r + 1) + mick_dice(7) - 3), (int16_t)(BACK + ROW * r + mick_dice(3) - 1) };
	}
	/* No two alike: the order of the things shuffled. The tallest five
	 * would reach out of the picture at the back. */
	for (int k = 0; k < MICK_SPOTS; ++k) M.spot[k].thing = k;
	for (int k = MICK_SPOTS - 1; k > 0; --k) swap(k, mick_dice(k + 1));
	for (int k = 0; k < 2; ++k)
		for (int j = 2; M.spot[k].thing < TALL; ++j) swap(k, j);
}

/* Nobody starts out beside the lamp. */
static int free_spot(const MickShy *s) {
	for (int tries = 0;; ++tries) {
		int k = in_open(s) ? MICK_SPOTS + mick_dice(5) : mick_dice(MICK_SPOTS);
		if (roomy(s) && row_of(k) < MICK_ROWS - 1 && tries < 80) continue;
		if (!taken(k) && (mick_off(k) > MICK_NEAR + 10 || tries > 40)) return k;
	}
}

void mick_room_guests(bool along, bool again, int homes) {
	M.along = along;
	M.homes = homes;
	M.again = again;
	if (again) M.told = 1u << SAY_NOT_AT | 1u << SAY_HOLD | 1u << SAY_SLOWLY;
}

/* They teach each other. (A sign or a seat is for one, a tour for its guide.) */
static int trick(int tonight) {
	static const uint8_t taught[] = { WAY_ASLEEP, WAY_GONE, WAY_PRESENT, WAY_SINGER, WAY_MAP, WAY_MORE };
	enum { TAUGHT = sizeof taught };
	int k = mick_dice(TAUGHT);
	return taught[k] == tonight ? taught[(k + 1) % TAUGHT] : taught[k];
}

void mick_room_deal(uint32_t seed, int way, bool tricks) {
	M = (MickRoom){ .seed = seed, .dice = seed ^ 0x4D49434Bu, .x = 120 * MICK_PX, .y = 128 * MICK_PX,
		.wanted = MICK_WANTED, .tonight = way, .closest = -1, .sight = -1, .tricks = tricks,
		.length = tricks ? MICK_LATER : MICK_LENGTH };
	for (int i = 0; i < 4; ++i) mick_dice(2);
	furnish();
	int people = way == WAY_BROTHERS ? 4 : 3, second = tricks ? trick(way) : WAY_SHY;
	for (int i = 0; i < people; ++i) {
		MickShy *s = &M.shy[i];
		*s = (MickShy){ .way = i > 1 ? way : i ? second : WAY_SHY, .colour = i };
		s->spot = free_spot(s);
		if (i == 3 && beside(M.shy[2].spot) >= 0) s->spot = beside(M.shy[2].spot);
		M.people = i + 1;
		s->side = place(s->spot).x < 120 ? 1 : -1;
		settle(s);
		s->wait = 20 + 14 * i;   /* everybody looks at the light as it comes on */
	}
}

void mick_room_describe(FILE *f) {
	static const char *const doing[] = { "hiding", "running", "coming", "safe", "leaving", "seated", "wrong", "home" };
	fprintf(f, "search tick %d out %d of %d over %d light %d %d speed %d closest %d\n", M.tick, M.out, M.wanted, M.over,
		M.x / MICK_PX, M.y / MICK_PX, M.speed, M.closest);
	if (M.sign.y) fprintf(f, "nobody-here %d %d\n", M.sign.x, M.sign.y);
	if (M.sight >= 0) fprintf(f, "sight %d %d\n", M.spot[M.sight].at.x, M.spot[M.sight].at.y);
	for (int i = 0; i < M.people; ++i) {
		const MickShy *s = &M.shy[i];
		fprintf(f, "shy%d %s way %d spot %d at %d %d eyes %d nerve %d clue %d ran %d\n", i, s->sneaks ? "sneaking" : doing[s->doing], s->way, s->spot,
			s->x / MICK_PX, s->y / MICK_PX, mick_eyes_at(s), s->nerve, s->left ? s->clue : 0, s->ran);
	}
}
