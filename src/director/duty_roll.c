/* Mayl and Roll's job: from their question to their thanks (duty.h). */
#include "duty_roll.h"

#include "chip_pool.h"
#include "data.h"

static const DutyStage stage = { roll_call_play, roll_draw, roll_scene_end, ROLL_CARTRIDGE, 0x04 };

static const char *ask(bool again) { return again ? "It's ringing again!" : "Shh... Somebody's on the line!"; }
static void deal(int row) { (void)row; roll_call_start(duty_lost()); }
static int how(void) { return roll_call_view()->end; }
static const char *tell(int end, bool back) { (void)back; return end == DUTY_WELL ? "They stayed on!" : "They hung up..."; }

static bool offer(int end, PickOffer *o) {
	if (end != DUTY_WELL) return false;
	o->n = 1;
	o->c[0] = (PickChoice){ .what = PICK_CHIP, .id = 221, .code = CHIP_CODE_STAR, .script = -1 };
	return true;
}

static DutyGift give(int row) { (void)row; return (DutyGift){ "Take me along!", "See you!", 0 }; }
static bool small(int end) { (void)end; return duty_gift_frags(FACE_ROLL, "Take this!", "Next time!", 1); }

static const char *const row[] = { "I'm listening", "Not now" };
static const DutyPlan plan = {
	.ask = ask, .row = row, .rows = 2, .deal = deal, .stage = &stage, .how = how, .tell = tell,
	.instead = true, .offer = offer, .give = give, .small = small
};

static void describe(const Patrol *p, FILE *f) {
	(void)p;
	if (duty_stage_up()) roll_call_describe(f);
}

const Duty duty_roll = { .plan = &plan, .describe = describe };
