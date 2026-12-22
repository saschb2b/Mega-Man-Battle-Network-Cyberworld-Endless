/* Yai and Glide's job, the way home
 * (docs/game/friend-duties/the-way-home.md): a few signs for the forks of
 * the very layer MegaMan stands on, and a group of lost Navis with a
 * habit of their own who walk home by them. */
#include "duty_glide.h"

#include <stdlib.h>
#include <string.h>

#include "audio.h"
#include "cafe_game.h"
#include "director_see.h"
#include "director_state.h"
#include "duty.h"
#include "emu.h"
#include "jukebox_text.h"
#include "rom.h"

enum { PILE = 230 };                                    /* between two who have run into each other */
enum { SPEED = 30, LONGEST = 500, HURRY = 3 };          /* 256ths of a panel a frame, faster where a walk took longer; times HURRY while A is held */
/* Frames of a phase: a walk gone wrong, when it can be skipped, the plan's
 * song back, its end; the fanfare and the end of a good one, of a bad one */
enum { UPSET = 60, RESUME = 58, NOTED = 170, FANFARE = 54, ENOUGH = GUTS_GOES + 36 };

/* The Jukebox's Green Town while Yai plans, and Castillo as they walk,
 * BN4's amusement park, or BN6's own Expo without that cartridge */
enum { SONG_PLAN = 0x08, SONG_WALK = 0x06, SONG_WALK_BN6 = 0x25 };

static GlideRound G;
static uint32_t dealt;   /* the layer the round is for */

const GlideRound *glide_round(void) { return &G; }

/* ---- the walk ---- */

bool glide_left(const GlideRound *g, int i) { return i >= g->crowd - g->route.lost; }

/* The fork where number `i` gives up, the last of them at the first */
static int stays(const GlideRound *g, int i) {
	int nth = g->crowd - 1 - i;
	for (int k = 0; k < g->route.n; ++k)
		if (g->route.then[k] == LOST_ONE && nth-- == 0) return g->ends[k] * 256;
	return 0;
}

int glide_walker(const GlideRound *g, int i) {
	int at = g->at - GLIDE_GAP * i, end = g->ends[g->route.n - 1] * 256;
	if (g->phase == PLANNING) return 0;
	if (g->route.end != GOT_HOME && g->route.end != NOT_ALL) end -= PILE * i;
	if (glide_left(g, i)) end = stays(g, i);
	return at < 0 ? 0 : at > end ? end : at;
}

/* Panel by panel along the ways they take */
static void lay_out(void) {
	G.panels = 0;
	for (int k = 0; k < G.route.n; ++k) {
		int way = G.route.way[k], n = glide_len(&G.map, way);
		if (G.panels + n + 1 >= GLIDE_PATH) {
			G.route.n = k;
			G.route.end = IN_CIRCLES;
			G.route.then[k - 1] = BEEN_HERE;
			return;
		}
		for (int c = k ? 1 : 0; c <= n; ++c) G.cell[G.panels++] = (uint16_t)glide_cell(&G.map, way, c);
		G.ends[k] = G.panels - 1;
	}
}

static void phase(int next) {
	G.phase = next;
	G.age = 0;
}

static void walk_song(void) {
	bool bn4 = XR[XROM_BN4_RED_SUN_US].data;
	duty_stage_song(bn4 ? JUKE_BN4 : 0, bn4 ? SONG_WALK : SONG_WALK_BN6);
}

/* Off they go, by the very rules the puzzle was made with */
static void send(void) {
	glide_walk(&G.map, &G.puzzle, &G.route);
	lay_out();
	G.speed = G.panels * 256 / LONGEST;
	if (G.speed < SPEED) G.speed = SPEED;
	G.at = G.step = G.in = 0;
	G.pause = SEND_OFF;
	G.event = NOTHING;
	G.quiet = G.warned = G.leaving = 0;
	memset(G.trod, 0, sizeof G.trod);
	phase(WALKING);
	audio_sfx(SFX_CONFIRM);
	walk_song();
}

static const struct { uint8_t stand; uint8_t sound; } moment[] = {
	[NOTHING]     = { 0, SFX_STEP },
	[TOOK_SIGN]   = { 24, SFX_REVEAL },
	[TOOK_WRONG]  = { 34, SFX_REVEAL },
	[PASSED_SIGN] = { 24, SFX_CURSOR },
	[NO_SIGN]     = { 22, SFX_CURSOR },
	[FOUND_IT]    = { 34, SFX_GOT },
	[LOST_ONE]    = { 34, SFX_CANCEL },
	[ARRIVED]     = { 0, SFX_STEP },
	[BUMPED]      = { 0, SFX_HIT },
	[BEEN_HERE]   = { 0, SFX_ERROR },
	[SITS]        = { 0, SFX_CANCEL },
};

static void arrived(void) {
	int in = 0;
	for (int i = 0; i < G.crowd; ++i) in += !glide_left(&G, i) && G.at - GLIDE_GAP * i >= G.ends[G.route.n - 1] * 256;
	if (in > G.in) {
		audio_sfx(SFX_ITEM);
		G.came = 0;
	}
	G.in = in;
	if (in < G.crowd - G.route.lost) return;
	if (G.route.end == GOT_HOME) {
		G.walk = G.walks;
		phase(ALL_HOME);
	} else {
		phase(STUCK);
		duty_stage_result(MISSED);
	}
}

static void walking(bool hurry) {
	int pace = G.speed * (hurry ? HURRY : 1), last = G.route.n - 1;
	++G.quiet;
	if (G.pause > 0) { G.pause -= hurry ? HURRY : 1; return; }
	if (G.step > last) {
		G.at += pace;
		arrived();
		return;
	}
	G.at += pace;
	int from = G.step ? G.ends[G.step - 1] : 0;
	for (int k = from; k <= G.at / 256 && k <= G.ends[G.step]; ++k) G.trod[G.cell[k] / MAP_W] |= (uint64_t)1 << G.cell[k] % MAP_W;
	if (G.at < G.ends[G.step] * 256) return;
	G.at = G.ends[G.step] * 256;
	G.event = G.route.then[G.step];
	G.pause = moment[G.event].stand;
	G.quiet = 0;
	audio_sfx(moment[G.event].sound);
	if (++G.step <= last || G.event == ARRIVED) return;
	phase(STUCK);
	duty_stage_result(MISSED);
}

/* ---- the plan ---- */

static bool fork_at(int i) { return G.map.spot[i].ways > 2 && i != G.map.home; }

static uint64_t stops(void) {
	uint64_t all = (uint64_t)1 << G.puzzle.start;
	for (int i = 0; i < G.map.spots; ++i) all |= (uint64_t)fork_at(i) << i;
	return all;
}

static void fly(int spot, bool up) {
	G.fly.spot = spot;
	G.fly.age = 0;
	G.fly.up = up;
	audio_sfx(up ? SFX_THROW : SFX_GRAB);
}

static void put(int spot) {
	int8_t *sign = &G.puzzle.sign[spot];
	if (*sign >= 0) {
		*sign = (int8_t)((*sign + 1) % G.map.spot[spot].ways);
		G.turned = 0;
		audio_sfx(SFX_CHIP_CURSOR);
	} else if (G.left) {
		int way = 0;
		glide_far(&G.map, spot, &way);
		*sign = (int8_t)way;
		--G.left;
		G.turned = 99;
		fly(spot, true);
	} else {
		G.empty = 0;
		audio_sfx(SFX_ERROR);
	}
}

static void go(void) {
	if (G.left && !G.warned) {
		G.warned = WARN_T;
		audio_sfx(SFX_PAUSE);
	} else send();
}

static void take_back(void) {
	if (G.cursor != G.puzzle.start && G.puzzle.sign[G.cursor] >= 0) {
		G.puzzle.sign[G.cursor] = -1;
		++G.left;
		fly(G.cursor, false);
	} else if (G.leaving) duty_stage_close();
	else {
		G.leaving = WARN_T;
		audio_sfx(SFX_PAUSE);
	}
}

static void planning(uint32_t press) {
	int right = !!(press & KEY_RIGHT) - !!(press & KEY_LEFT), down = !!(press & KEY_DOWN) - !!(press & KEY_UP);
	if (G.warned) --G.warned;
	if (G.leaving) --G.leaving;
	if (G.age < SEND_OFF) return;
	if (press & KEY_A) G.leaving = 0;
	if (right || down) {
		int to = glide_next(&G.map, stops(), G.cursor, right, right ? 0 : down);
		if (to >= 0) {
			G.was = G.cursor;
			G.cursor = to;
			G.moved = 0;
			G.leaving = 0;
			audio_sfx(SFX_CURSOR);
		}
	}
	if (press & KEY_START || (press & KEY_A && G.cursor == G.puzzle.start)) go();
	else if (press & KEY_A) put(G.cursor);
	else if (press & KEY_B) take_back();
}

/* The one after a walk that fell short, back where they came from */
static void come_back(void) {
	if (++G.walks == GLIDE_WALKS) {
		phase(GIVEN_UP);
		return;
	}
	phase(COMING_BACK);
	G.at = G.ends[G.route.n - 1] * 256;
	audio_sfx(SFX_DASH);
}

static void plan_again(void) {
	int way;
	phase(PLANNING);
	G.hint = -1;
	if (G.walks == GLIDE_WALKS - 1) {
		GlidePuzzle bare = G.puzzle;
		memset(bare.sign, -1, sizeof bare.sign);
		glide_least(&G.map, &bare, GLIDE_SIGNS, &G.hint, &way);
	}
}

/* How long they cheer: her marks one by one, and back to them */
static int cheers(void) { return MARK_FROM + MARK_EACH * G.marks + MARK_BACK + 24; }

static void play(uint32_t keys, uint32_t press) {
	++G.tick;
	++G.age;
	++G.moved;
	++G.turned;
	++G.came;
	++G.empty;
	G.hurry = G.phase == WALKING && keys & KEY_A;
	if (G.fly.age < 2 * FLIGHT && ++G.fly.age == FLIGHT && G.fly.up) audio_sfx(SFX_GUARD);
	switch (G.phase) {
	case PLANNING: planning(press); break;
	case WALKING: walking(G.hurry); break;
	case STUCK:
		G.at += G.speed;
		if (G.age == RESUME) duty_stage_song(0, SONG_PLAN);
		if (G.age >= NOTED || (G.age >= UPSET && press & (KEY_A | KEY_B))) come_back();
		break;
	case COMING_BACK:
		G.at -= 256 * 3 / 4 + G.panels * 2;
		if (G.at <= 0) plan_again();
		break;
	case ALL_HOME:
		G.at += G.speed;   /* (the last of them find a place too) */
		if (G.age == FANFARE) duty_stage_result(WON);
		if (G.age >= MARK_FROM && G.age < MARK_FROM + MARK_EACH * G.marks && (G.age - MARK_FROM) % MARK_EACH == 0) audio_sfx(SFX_REVEAL);
		if (G.age >= cheers()) duty_stage_close();
		break;
	default:
		if (G.age == GUTS_COMES || G.age == GUTS_GOES) audio_sfx(SFX_WARP);
		if (G.age >= ENOUGH) duty_stage_close();
		break;
	}
}

/* ---- the job ---- */

static uint32_t mix(uint32_t h) {
	h ^= h >> 16;
	h *= 0x45D9F3Bu;
	return h ^ h >> 16;
}

/* The first group from `next` on that this map has a real question for */
static bool deal_group(int next) {
	for (int i = 0; i < GLIDE_GROUPS; ++i) {
		G.group = (next + i) % GLIDE_GROUPS;
		if (glide_deal(&G.map, &G.puzzle, glide_group(G.group)->habit, mix(dealt), &G.signs) >= GLIDE_GOOD) return true;
	}
	return false;
}

/* What Yai marks at the end, where it lies on the floor she has drawn,
 * from their home outward */
static int from_home(int cell) {
	const GlideSpot *h = &G.map.spot[G.map.home];
	return abs(cell % MAP_W - h->x) + abs(cell / MAP_W - h->y);
}

static void find_marks(void) {
	for (int k = 0; G.real && k < D.objs.nmd && G.marks < GLIDE_MARKS; ++k) {
		const NetObj *o = &layer.obj[D.objs.md_obj[k]];
		int x = (int)o->x, y = (int)o->y;
		if (!md_plain(k) || !G.map.floor[y][x]) continue;
		int cell = y * MAP_W + x, i = G.marks++;
		for (; i > 0 && from_home(G.mark[i - 1].cell) > from_home(cell); --i) G.mark[i] = G.mark[i - 1];
		G.mark[i].cell = (uint16_t)cell;
		G.mark[i].colour = (uint8_t)D.objs.md_colour[k];
	}
}

/* Which group and where, from the layer's seed alone. The next one after
 * whoever it was last that this layer has a puzzle for. */
static void prepare(void) {
	memset(&G, 0, sizeof G);
	dealt = duty_here();
	int next = (glide_last() + 1) % GLIDE_GROUPS;
	G.real = glide_map_read(&G.map) && deal_group(next);
	for (unsigned i = 0; !G.real && i < 3; ++i)
		if (glide_map_old(&G.map, mix(dealt) + i) && deal_group(next)) break;
	G.crowd = glide_group(G.group)->crowd;
	G.left = G.signs;
	G.fly.age = 2 * FLIGHT;
	G.empty = G.came = G.turned = 99;
	G.hint = -1;
}

/* The fork nearest to them first */
static void first_fork(void) {
	const GlideSpot *from = &G.map.spot[G.puzzle.start];
	uint64_t all = stops() & ~((uint64_t)1 << G.puzzle.start);
	for (int i = 0, best = 0; i < G.map.spots; ++i) {
		int dx = G.map.spot[i].x - from->x, dy = G.map.spot[i].y - from->y, d = dx * dx + dy * dy;
		if (!(all >> i & 1) || (best && d >= best)) continue;
		best = d;
		G.cursor = G.was = i;
	}
}

/* Asked again on this layer they have their signs where he left them */
static void deal(int row) {
	(void)row;
	if (dealt != duty_here()) prepare();
	if (!G.tick) {
		find_marks();
		first_fork();
	}
	phase(PLANNING);
}

static int how(void) { return G.phase == ALL_HOME ? DUTY_WELL : G.phase == GIVEN_UP ? DUTY_SHORT : DUTY_NEVER; }

static void shut(void) {
	glide_shut();
	if (how() != DUTY_NEVER) glide_keep(&G);
}

static const DutyStage stage = { play, glide_draw, shut, 0, SONG_PLAN };
static const char *ask(bool again) { return glide_ask(again, G.group); }
static bool small(int h) { return duty_gift_frags(FACE_GLIDE, glide_bye(h), NULL, 0); }
static const char *const row[] = { "Let's go!", "Not now" };
static const DutyPlan plan = { .ask = ask, .row = row, .rows = 2, .deal = deal, .stage = &stage, .how = how, .tell = glide_tell, .small = small };

/* The signs that would do it, for whoever plays it by its state lines */
static void solve(int8_t *best) {
	GlidePuzzle bare = G.puzzle;
	int at, way;
	memset(bare.sign, -1, sizeof bare.sign);
	for (int left = G.signs; left > 0; --left) {
		if (glide_least(&G.map, &bare, left, &at, &way) == 0) break;
		bare.sign[at] = (int8_t)way;
	}
	memcpy(best, bare.sign, sizeof bare.sign);
}

static void describe(const Patrol *p, FILE *f) {
	(void)p;
	glide_after_describe(f);
	if (!G.signs) return;
	int8_t best[GLIDE_SPOTS];
	solve(best);
	fprintf(f, "wayhome phase %d group %d signs %d left %d walks %d end %d in %d of %d cursor %d start %d home %d real %d at %d/%d tick %d\n",
		G.phase, G.group, G.signs, G.left, G.walks, G.route.end, G.in, G.crowd, G.cursor, G.puzzle.start, G.map.home, G.real, G.at / 256, G.panels, G.tick);
	for (int i = 0; i < G.map.spots; ++i) {
		const GlideSpot *s = &G.map.spot[i];
		if (s->ways < 3 || i == G.map.home) continue;
		fprintf(f, "wayfork %d at %d,%d ways %d sign %d best %d\n", i, s->x, s->y, s->ways, G.puzzle.sign[i], best[i]);
	}
}

static bool begin(Patrol *p) {
	(void)p;
	prepare();
	return true;
}

static void place(Patrol *p) { glide_place(p); }

/* The signs and whoever got home, Glide among them */
static void draw(const Patrol *p, int x, int y, bool chat) {
	int feet = p->people ? p->at[LEAD].y : 999;
	bool on_with_it = chat || duty_stage_up() || how() != DUTY_NEVER;   /* (no key over his head on the way into the scene and out) */
	glide_behind(p, x, y, -999, feet);
	if (!p->people) return;
	if (p->at[LEAD].x > -40 && p->at[LEAD].x < 280 && feet >= 0 && feet < 210) patrol_work_draw(p, x, y, on_with_it);
	glide_behind(p, x, y, feet, 999);
}

const Duty duty_glide = {
	.plan = &plan, .begin = begin, .place = place, .draw = draw, .describe = describe,
	.news = glide_news, .town = glide_town,
};
