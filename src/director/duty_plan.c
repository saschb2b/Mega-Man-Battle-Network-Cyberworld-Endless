/* The way from a friend's question to their thanks (duty.h). Each step
 * waits for the last box to close. How far it has got is in the layer's
 * flags, so a CONTINUE goes on from there. */
#include "duty.h"

#include "director_state.h"
#include "flags.h"
#include "layer_objs.h"
#include "talk.h"

enum { ASKABLE, ASKED, ON_STAGE, WORDS, THANKS, PICKING, KEPT, PARTING };
/* Frames until a box that has closed is gone from the picture as well: a
 * scene over the held game kept the last line of it */
enum { BOX_GONE = 4 };
static struct {
	int step, still;
	bool again, back;   /* they have asked already; he comes back for the thanks */
} S;

void duty_plan_begin(void) { S = (__typeof__(S)){ .step = ASKABLE }; }

void duty_plan_resume(Patrol *p) {
	if (!flag_get(LAYER_RESCUE_WON_FLAG)) return;
	S.back = true;
	S.step = KEPT;
	if (flag_get(LAYER_DUTY_KEPT_FLAG)) return;   /* (they wait until he asks) */
	S.step = WORDS;
	p->scene = MISSION;
}

static int how(void) { return flag_get(LAYER_DUTY_SHORT_FLAG) ? DUTY_SHORT : DUTY_WELL; }

static bool words(const DutyPlan *d, const Patrol *p) {
	if (!talk_start(d->tell(how(), S.back), friend_face(p->who))) return false;
	S.step = THANKS;
	return true;
}

bool duty_plan_talk(const DutyPlan *d, Patrol *p) {
	if (S.step == KEPT) return words(d, p);
	if (S.step != ASKABLE || !duty_ask(d->ask(S.again), friend_face(p->who), FACE_MEGAMAN, d->row, d->rows, NULL)) return false;
	S.step = ASKED;
	S.again = true;
	return true;
}

/* Until he comes back to them */
static void stay(Patrol *p, int step) {
	S.step = step;
	p->scene = ON_DUTY;
}

static void answered(const DutyPlan *d, Patrol *p) {
	int row = duty_answer();
	if (row < 0) { stay(p, ASKABLE); return; }
	d->deal(row);
	duty_stage_open(d->stage);
	S.step = ON_STAGE;
}

/* (first called again when the scene has closed) */
static void over(const DutyPlan *d, Patrol *p) {
	int end = d->how();
	if (end == DUTY_NEVER) { stay(p, ASKABLE); return; }
	flag_set(LAYER_RESCUE_WON_FLAG);
	if (end == DUTY_SHORT) flag_set(LAYER_DUTY_SHORT_FLAG);
	duty_ended(p->who, end);
	S.step = WORDS;
}

static void thanks(const DutyPlan *d) {
	PickOffer o = { .skip = PICK_B_LEAVES };
	bool gone = d->instead && duty_gift_gone();
	if (!gone && d->offer && d->offer(how(), &o) && o.n) {
		duty_gift_open(&o);
		S.step = PICKING;
	} else if (!d->small) {
		flag_set(LAYER_RESCUE_PAID_FLAG);
		S.step = PARTING;
	} else if (d->small(how())) S.step = PARTING;
}

static void picked(const DutyPlan *d, Patrol *p) {
	int row = duty_gift_row();
	if (row == -1) return;
	if (row < 0) {
		flag_set(LAYER_DUTY_KEPT_FLAG);
		S.back = true;
		stay(p, KEPT);
		return;
	}
	DutyGift g = d->give(row);
	if (duty_gift_give(friend_face(p->who), g.before, g.after, g.zenny)) S.step = PARTING;
}

void duty_plan_frame(const DutyPlan *d, Patrol *p) {
	int was = S.step;
	if (S.step != ON_STAGE && S.still < BOX_GONE) { ++S.still; return; }   /* (what came of a scene counts at once) */
	switch (S.step) {
	case ASKED: answered(d, p); break;
	case ON_STAGE: over(d, p); break;
	case WORDS: words(d, p); break;
	case THANKS: thanks(d); break;
	case PICKING: picked(d, p); break;
	case PARTING:
		if (flag_get(LAYER_RESCUE_PAID_FLAG)) duty_leave(p);
		else stay(p, KEPT);   /* (the purse was too light) */
		break;
	default: break;
	}
	if (S.step != was) S.still = 0;
}
