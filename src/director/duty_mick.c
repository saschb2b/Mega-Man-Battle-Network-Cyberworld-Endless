/* Mick's Navi and the ones who hide (duty_mick.h): the job around the
 * search. The question, what came of it, and the NaviCust programs that
 * those who came out had with them. */
#include "duty.h"
#include <stdlib.h> /*TEMP*/

#include "cafe_game.h"
#include "director_state.h"
#include "duty_mick_draw.h"
#include "emu.h"
#include "flags.h"
#include "game.h"
#include "layer_objs.h"

/* What this friend keeps between dives (DutyMemory.own) */
enum { PLAYED, CAME, MET };
/* The layer's two flags say how many came out, for a CONTINUE */
enum { OUT_FLAG = LAYER_DUTY_FLAG };
enum { SKIP = 40, FIRST_LOOK = 900 };
/* The Graveyard's own song, 110 beats a minute, 16 bars around: hushed,
 * with room between the notes */
enum { SONG = 0x09 };

static struct { int end, n; NaviProgram pick[NAVICUST_DRAFT]; } J;

static uint8_t *memory(void) { return friendship.duty[FRIEND_MICK].own; }
static bool along(void) { return friendship.project[FRIEND_MICK] == DUTY_CAFE + 1; }
static int came(void) { return (flag_get(OUT_FLAG) ? 1 : 0) + (flag_get(OUT_FLAG + 1) ? 2 : 0); }

/* ---- the programs ---- */

/* Three as good as a guardian's of this depth (guardian_objs.c), dealt by
 * the layer: they fit beside those MegaMan has. */
static int programs(NaviProgram *pick) {
	enum { SALT = 0x4D49434Bu };
	int have = 0, w, h;
	uint32_t was = rng_state();
	while (have < (int)sizeof run.programs && run.programs[have]) ++have;
	navicust_board((run.depth >= 6) + (run.depth >= 12), &w, &h);
	rng_seed(duty_here() * 2654435761u ^ SALT);
	int n = navicust_draft_fitting(run.depth, pick, run.programs, have, w, h);
	rng_restore(was);
	for (int k = 0; k < n; ++k)
		if (!pick[k].color) pick[k].color = (uint8_t)navicust_color(pick[k].program);
	return n;
}

bool mick_prize(int i, NaviShape *out) {
	int kind, color;
	if (i < 0 || i >= J.n) return false;
	for (int v = J.pick[i].program * 4, k = 0; k < 4; ++k)
		if (navicust_part(v + k, &kind, &color) && color == J.pick[i].color) return navicust_shape(v + k, out);
	return false;
}

/* ---- the search ---- */

static void play(uint32_t keys, uint32_t press) {
	mick_room_play(keys);
	const MickRoom *m = mick_room();
	if (m->over == 1) {
		bool nothing = m->off && !m->out && m->tick < FIRST_LOOK;   /* (he only had a look) */
		J.end = m->out == m->wanted ? DUTY_WELL : nothing ? DUTY_NEVER : DUTY_SHORT;
		if (nothing) duty_stage_close();
		else duty_stage_result(m->out == m->wanted ? WON : m->out ? DRAWN : MISSED);
	}
	if (mick_room_done() || (m->over > SKIP && press & KEY_A)) duty_stage_close();
}

static const DutyStage stage = { play, mick_draw, mick_draw_shut, 0, SONG };

static void deal(int row) {
	int homes = 0;
	(void)row;
	J.end = DUTY_NEVER;
	J.n = programs(J.pick);
	for (int i = 0; i < PATROL_PASSENGERS; ++i) homes += i != duty_lost() && duty_home(i);
	mick_room_deal(duty_here(), getenv("MICK_WAY") ? atoi(getenv("MICK_WAY")) : duty_lost()); /*TEMP*/
	if (getenv("MICK_HOMES")) homes = 3; /*TEMP*/
	mick_room_guests(along(), memory()[PLAYED] > 0, homes < 3 ? homes : 3);
}

/* (once, as the scene has closed) */
static int how(void) {
	const MickRoom *m = mick_room();
	uint8_t *own = memory();
	if (J.end == DUTY_NEVER) return J.end;
	for (int b = 0; b < 2; ++b) if (m->out >> b & 1) flag_set(OUT_FLAG + b);
	own[CAME] = (uint8_t)m->out;
	own[MET] = m->shy[MICK_WANTED - 1].prize > 0;
	if (own[PLAYED] < UINT8_MAX) ++own[PLAYED];
	if (own[MET]) duty_lost_heard();
	return J.end;
}

/* ---- the words and the thanks ---- */

static const char *ask(bool again) {
	return mick_ask(again, memory()[PLAYED], friendship.duty[FRIEND_MICK].last, along(), run.depth == 1 && !duty_gift_gone());
}

static const char *tell(int end, bool back) {
	(void)end;
	return mick_tell(came(), duty_lost(), memory()[MET], back);
}

static bool offer(int end, PickOffer *o) {
	(void)end;
	J.n = programs(J.pick);
	for (int k = 0; k < J.n && k < came(); ++k)
		if (J.pick[k].color) o->c[o->n++] = (PickChoice){ .what = PICK_PROGRAM, .id = J.pick[k].program, .code = J.pick[k].color, .script = -1 };
	return o->n > 0;
}

static DutyGift give(int row) { (void)row; return (DutyGift){ NULL, mick_bye(memory()[PLAYED]), 0 }; }
static bool small(int end) { (void)end; return duty_gift_frags(friend_face(FRIEND_MICK), mick_small(came(), true), mick_small(came(), false), 1); }

static const char *news(void) { return mick_news(memory()[CAME]); }
static const char *town(void) { return mick_town(memory()[CAME]); }

static void describe(const Patrol *p, FILE *f) {
	(void)p;
	if (duty_stage_up()) mick_room_describe(f);
	fprintf(f, "mick played %d came %d met %d here %d\n", memory()[PLAYED], memory()[CAME], memory()[MET], came());
}

static const char *const row[] = { "Hold the light", "Not now" };
static const DutyPlan plan = { .ask = ask, .row = row, .rows = 2, .deal = deal, .stage = &stage, .how = how, .tell = tell,
	.instead = true, .offer = offer, .give = give, .small = small };
const Duty duty_mick = { .plan = &plan, .describe = describe, .news = news, .town = town };
