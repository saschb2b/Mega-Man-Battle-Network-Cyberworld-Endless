/* Mick's Navi looks away for the ones who hide (duty_mick.h): the job
 * around the search. */
#include "duty.h"

#include "bn6_sound.h"
#include "cafe_game.h"
#include "director_state.h"
#include "duty_mick_draw.h"
#include "flags.h"
#include "jukebox_text.h"
#include "layer_objs.h"

static int end;

static void play(uint32_t keys, uint32_t press) {
	(void)press;
	mick_room_play(keys);
	const MickRoom *m = mick_room();
	if (m->over == 1) {
		end = m->out == m->wanted ? DUTY_WELL : DUTY_SHORT;
		duty_stage_result(m->out == m->wanted ? WON : MISSED);
	}
	if (m->over > 120) duty_stage_close();
}

static const DutyStage stage = { play, mick_draw, mick_draw_shut, 0, 0x09 };
static const char *ask(bool again) { return again ? "Again?" : "Shh... Three of them!"; }
static void deal(int row) {
	(void)row;
	end = DUTY_NEVER;
	mick_room_deal(duty_here(), duty_lost(), friendship.project[FRIEND_MICK] == DUTY_CAFE + 1, 0);
}
static int how(void) { return end; }
static const char *tell(int h, bool back) { return back ? "Where were we?" : h == DUTY_WELL ? "Nobody saw a thing." : "Next time."; }
static bool small(int h) { (void)h; return duty_gift_frags(friend_face(FRIEND_MICK), NULL, "Next time.", 1); }
static const char *const row[] = { "Hold the light", "Not now" };
static const DutyPlan plan = { .ask = ask, .row = row, .rows = 2, .deal = deal, .stage = &stage, .how = how, .tell = tell, .small = small };
static void describe(const Patrol *p, FILE *f) { (void)p; if (duty_stage_up()) mick_room_describe(f); }

const Duty duty_mick = { .plan = &plan, .describe = describe };
