/* duty.h: who is on, and what they remember. */
#include "duty.h"

#include "camp.h"
#include "director.h"
#include "director_state.h"
#include "flags.h"
#include "friend_words.h"
#include "layer_objs.h"
#include "script_kit.h"
#include "talk.h"

#define F friendship

static const Duty *const jobs[FRIEND_COUNT] = {
	[FRIEND_ROLL] = &duty_roll, [FRIEND_GLIDE] = &duty_glide, [FRIEND_MICK] = &duty_mick, [FRIEND_TAB] = &duty_tab
};

/* One pair for the entrances of 1 and 10, one for 4 and 13. The second
 * floor of each act is ProtoMan's, 7 and 16 are GutsMan's. */
static const int pairs[][2] = { { FRIEND_ROLL, FRIEND_MICK }, { FRIEND_GLIDE, FRIEND_TAB } };
enum { LATE = 10 };

uint32_t duty_here(void) { return run.layer_seed ? run.layer_seed : 1; }

int director_dev_lost;   /* --dev lost=1 to 12: tonight's lost Navi, in patrol_lines.c's order */

/* ---- whose turn ---- */

/* `--dev friends=7` Roll, 8 Glide, 9 Mick's Navi, 10 and 11 Tab's */
static int asked_for(void) {
	static const int who[] = { FRIEND_ROLL, FRIEND_GLIDE, FRIEND_MICK, FRIEND_TAB, FRIEND_TAB };
	int n = director_dev_friends - 7;
	return n >= 0 && n < 5 ? who[n] : -1;
}

/* The first meeting is for the early floors, and nobody comes back on the
 * very layer it was on. */
static bool can_come(int who, bool late) {
	if (!friend_known(who) || F.close[who] != 4) return false;
	if (asked_for() >= 0 && who != asked_for()) return false;
	int stage = F.project[who];
	if (stage < DUTY_CHOICE) return !late;
	return stage >= DUTY_REUNION || F.duty[who].layer != duty_here();
}

/* The two take turns from dive to dive, and further down it is the other
 * one's. Somebody still owing MegaMan the end of a story goes first there. */
static int turn(int pair, bool late) {
	int last = F.early[pair], next = last == 1;
	if (late)
		for (int i = 0; i < 2; ++i) {
			int who = pairs[pair][next ^ i], stage = F.project[who];
			if (can_come(who, late) && stage >= DUTY_CHOICE && stage < DUTY_REUNION) return next ^ i;
		}
	for (int i = 0; i < 2; ++i)
		if (can_come(pairs[pair][next ^ i], late)) return next ^ i;
	return -1;
}

int duty_shift(int floor) {
	if (floor != 1 && floor != 4 && floor != LATE && floor != LATE + 3) return -1;
	bool late = floor >= LATE;
	int pair = floor == 4 || floor == LATE + 3;
	/* (a layer made again, by a CONTINUE, keeps whoever was there) */
	if (F.duty_layer == duty_here() && F.on_duty && can_come(F.on_duty - 1, late)) return F.on_duty - 1;
	int k = turn(pair, late);
	F.duty_layer = duty_here();
	F.on_duty = (uint8_t)(k < 0 ? 0 : pairs[pair][k] + 1);
	if (k >= 0 && !late) F.early[pair] = (uint8_t)(k + 1);
	friends_save();
	return F.on_duty - 1;
}

/* ---- the job of whoever is on ---- */

static const Duty *job(const Patrol *p) { return p->job ? jobs[p->who] : NULL; }

/* (the first meeting is only a word in passing) */
void duty_begin(Patrol *p) {
	const Duty *d = jobs[p->who];
	duty_plan_begin();
	p->job = d && (d->plan || d->talk) && F.project[p->who] >= DUTY_CHOICE && (!d->begin || d->begin(p));
	p->quiet = d && d->plan;   /* (a plan talks by itself) */
}

void duty_resume(Patrol *p) {
	if (flag_get(LAYER_RESCUE_PAID_FLAG)) {
		p->scene = AWAY;
		p->people = 0;
		return;
	}
	if (!p->job) return;
	if (jobs[p->who]->resume) jobs[p->who]->resume(p);
	if (jobs[p->who]->plan) duty_plan_resume(p);
}

/* Another layer begins, and they were still waiting at the last one. */
void duty_left(const Patrol *p) {
	if (!p->job || p->scene != ON_DUTY || p->seed != run.seed || run.depth != p->depth + 1 || F.project[p->who] < DUTY_REUNION) return;
	F.duty[p->who].last = DUTY_PAST;
	friends_save();
}

bool duty_talk(Patrol *p) {
	const Duty *d = job(p);
	return d && (d->plan ? duty_plan_talk(d->plan, p) : d->talk(p));
}

void duty_frame(Patrol *p) {
	const Duty *d = job(p);
	if (!d) return;
	if (d->frame) d->frame(p);
	if (d->plan && p->scene == MISSION) duty_plan_frame(d->plan, p);
}

void duty_place(Patrol *p) { if (job(p) && job(p)->place) job(p)->place(p); }

bool duty_draw(const Patrol *p, int x, int y, bool chat) {
	if (!job(p) || !job(p)->draw) return false;
	job(p)->draw(p, x, y, chat);
	return true;
}

int duty_guest(const Patrol *p) { return job(p) && job(p)->guest ? job(p)->guest() : 0; }

void duty_leave(Patrol *p) {
	flag_set(LAYER_RESCUE_PAID_FLAG);
	p->scene = SIGN_OFF;
	p->age = 0;
}

/* ---- a question ---- */

bool duty_ask(const char *line, int face, int asker, const char *const *option, int n, const char *const *reply) {
	static TextArchive t;
	const int script[] = { 1, 2, 3 };
	ta_begin(&t);
	ta_script(&t);
	bool first = true;
	ta_pages(&t, line, face, &first);
	ta_mugshot(&t, asker);
	ta_clear(&t);
	ta_options(&t, option, n);
	ta_choose(&t, script, n, 3);
	for (int i = 0; i < 3; ++i) {
		ta_script(&t);
		if (reply && i < 2) ta_pages(&t, reply[i], face, &first);
		if (i < 2) ta_flag_set(&t, FRIEND_FLAG + i);
		ta_end(&t);
	}
	if (t.full || !talk_archive(&t, 0)) return false;
	flag_clear(FRIEND_FLAG);
	flag_clear(FRIEND_FLAG + 1);
	return true;
}

int duty_answer(void) {
	for (int i = 0; i < 2; ++i) {
		if (!flag_get(FRIEND_FLAG + i)) continue;
		flag_clear(FRIEND_FLAG + i);
		return i;
	}
	return -1;
}

/* ---- who is lost ---- */

/* The floors up to 9 or the ones after, of this run and this time round.
 * Never 0. */
static uint32_t half_trip(void) {
	int below = run.depth - 1, half = below / CYCLE_LAYERS * 2 + (below % CYCLE_LAYERS + 1 >= LATE);
	uint32_t key = run.seed ^ (uint32_t)half * 0x9E3779B9u;
	return key ? key : 1;
}

bool duty_home(int navi) { return F.home >> navi & 1; }

int duty_lost(void) {
	if (F.out && F.out_trip == half_trip()) return F.out - 1;
	int next = (director_dev_lost ? director_dev_lost - 1 : F.out) % PATROL_PASSENGERS, left = PATROL_PASSENGERS;
	while (duty_home(next) && --left) next = (next + 1) % PATROL_PASSENGERS;
	/* (everybody is home: the one after the last gets lost again) */
	if (!left) next = F.out % PATROL_PASSENGERS;
	F.out = (uint8_t)(next + 1);
	F.out_trip = half_trip();
	F.heard = 0;
	friends_save();
	return next;
}

void duty_lost_heard(void) {
	duty_lost();
	F.heard = F.on_duty;
	friends_save();
}

int duty_lost_voice(void) { return F.out_trip == half_trip() ? F.heard : 0; }

void duty_brought_home(int navi) {
	F.home |= (uint16_t)(1u << navi);
	F.brought = (uint8_t)(navi + 1);
}

/* ---- what they remember ---- */

void duty_ended(int who, int how) {
	DutyMemory *m = &F.duty[who];
	if (how == DUTY_WELL) {
		if (m->layer != duty_here() && m->times < UINT8_MAX) ++m->times;
		m->layer = duty_here();
	}
	m->last = m->news = m->word = (uint8_t)how;
	friends_save();
}

const char *friend_dive_news(int who) {
	return F.duty[who].news && jobs[who] && jobs[who]->news ? jobs[who]->news() : NULL;
}

/* (whoever nobody knows gave two of them something to say, and that comes
 * before a job's: docs/game/unknown-caller.md) */
static int of_unknown(int who) {
	int note = who == FRIEND_ROLL && story_told(CAMP_BREAKFAST) ? NOTE_PICKED_UP : who == FRIEND_GLIDE && story_told(CAMP_DREW) ? NOTE_COUNTED : 0;
	return note && camp_story_on() && !story_noted(note) ? note : 0;
}

const char *friend_dive_word(int who) {
	if (of_unknown(who)) return friend_unknown_words(who);
	return F.duty[who].word && jobs[who] && jobs[who]->town ? jobs[who]->town() : NULL;
}

void friend_dive_said(int who) {
	int note = of_unknown(who);
	if (note) camp_story_note(note);
	else F.duty[who].word = 0;
}

void duty_describe(const Patrol *p, FILE *f) {
	const DutyMemory *m = &F.duty[p->who];
	fprintf(f, "duty %s project %u\ndutytimes %u last %u news %u\ndutystage %d\n", friend_name(p->who), F.project[p->who],
		m->times, m->last, m->news, duty_stage_up());
	if (job(p) && job(p)->describe) job(p)->describe(p, f);
}
