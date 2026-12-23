/* Mayl and Roll's job: from their question to their thanks (duty.h). Who
 * rings is the Navi lost on this dive, or somebody who hung up last time
 * and has thought better of it. What Roll keeps of her calls stays in
 * friendship.duty between runs. */
#include "duty_roll.h"

#include "achievements.h"
#include "chip_pool.h"
#include "data.h"
#include "director_state.h"
#include "flags.h"
#include "layer_objs.h"
#include "loot.h"
#include "script_kit.h"
#include "shop.h"
#include "talk.h"

/* friendship.duty[FRIEND_ROLL].own: who hung up last time and who called
 * last (and one), everybody they have heard to the end in two bytes, how
 * much of the last call they sang together, and how many calls there were */
enum { HUNG_UP, CALLED, HEARD_LOW, HEARD_HIGH, PERCENT, CALLS };
enum { ROLL_CHIP = 221, ROLL_EX, ROLL_SP };   /* BN6's numbers */
enum { PATCHED_FLAG = LAYER_DUTY_FLAG };   /* he asked to be patched up */
enum { FAR_DOWN = 20, ROOM = 4 };          /* the layer RollSP comes from on, and the MiniEnrg there is room for */

static RollRing ring;

static uint8_t *kept(void) { return friendship.duty[FRIEND_ROLL].own; }

static RollRing ringing(void) {
	const uint8_t *own = kept();
	bool again = own[HUNG_UP] && own[HUNG_UP] <= LOST_NAVIS;
	return (RollRing){ again ? own[HUNG_UP] - 1 : duty_lost(), own[CALLS], again, friendship.project[FRIEND_ROLL] > DUTY_CAFE };
}

static bool known(int who) { return (kept()[HEARD_LOW] | kept()[HEARD_HIGH] << 8) >> who & 1; }

static RollPrize prize(void) {
	return flag_get(PATCHED_FLAG) ? ROLL_PATCHES : run.depth < 10 ? ROLL_COMES : ROLL_COMES_LATE;
}

/* ---- the call ---- */

static const char *ask(bool again) { return roll_words_ask(again, ring.calls, ring.again, known(ring.who), prize()); }

static void deal(int row) {
	flag_clear(PATCHED_FLAG);
	if (prize() != ROLL_COMES && row == 1) flag_set(PATCHED_FLAG);
	ring = ringing();
	roll_call_start(&ring);
}

/* The scene has closed: this is where the call is remembered. */
static int how(void) {
	uint8_t *own = kept();
	int end = roll_call_view()->end, who = ring.who;
	if (end == DUTY_NEVER) return end;
	own[HUNG_UP] = (uint8_t)(end == DUTY_SHORT ? who + 1 : 0);
	own[CALLED] = (uint8_t)(who + 1);
	own[PERCENT] = (uint8_t)roll_call_percent();
	if (own[CALLS] < 255) ++own[CALLS];
	if (end != DUTY_WELL) return end;
	own[HEARD_LOW] |= (uint8_t)(1 << who);
	own[HEARD_HIGH] |= (uint8_t)(1 << who >> 8);
	if (who == duty_lost()) duty_lost_heard();
	if (own[PERCENT] >= ROLL_FLAWLESS) achievement_earn(AC_DUET);
	return end;
}

/* ---- the thanks ---- */

static const char *tell(int end, bool back) {
	const uint8_t *own = kept();
	return roll_words_tell(own[CALLED] ? own[CALLED] - 1 : 0, end, own[PERCENT], back);
}

/* The code that plays with his folder, or the first the chip has */
static int fitting(int id) {
	char letter = loot_folder_code(id, true);
	if (!letter) {
		ChipInfo ci;
		chip_info(id, &ci);
		letter = ci.codes[0];
	}
	return letter == '*' ? CHIP_CODE_STAR : letter - 'A';
}

/* The chip she comes as this far down */
static PickChoice comes(void) {
	int id = run.depth < 10 ? ROLL_CHIP : run.depth < FAR_DOWN ? ROLL_EX : ROLL_SP;
	return (PickChoice){ .what = PICK_CHIP, .id = id, .code = id == ROLL_CHIP ? CHIP_CODE_STAR : fitting(id), .script = -1 };
}

static bool offer(int end, PickOffer *o) {
	if (end != DUTY_WELL || prize() == ROLL_PATCHES) return false;
	o->n = 1;
	o->c[0] = comes();
	return true;
}

static DutyGift give(int row) { (void)row; return roll_words_gift(prize()); }

/* Roll's own hands: MegaMan is as good as new. */
static bool patch(void) {
	static TextArchive t;
	bool first = true;
	ta_begin(&t);
	ta_script(&t);
	ta_pages(&t, roll_words_patch(false), FACE_ROLL, &first);
	ta_bytes(&t, ta_full_hp, sizeof ta_full_hp);
	ta_flag_set(&t, LAYER_RESCUE_PAID_FLAG);
	ta_pages(&t, roll_words_patch(true), FACE_ROLL, &first);
	ta_end(&t);
	return !t.full && talk_archive(&t, 0);
}

static bool energy(int end) {
	static const uint8_t item[] = { 0xF4, 0x00, SUB_MINI_ENERGY, 1 };   /* ts_item_give */
	static TextArchive t;
	bool first = true;
	ta_begin(&t);
	ta_script(&t);
	ta_pages(&t, roll_words_small(end, false), FACE_ROLL, &first);
	ta_bytes(&t, item, sizeof item);
	ta_got(&t, "MiniEnrg", &first);
	ta_flag_set(&t, LAYER_RESCUE_PAID_FLAG);
	ta_pages(&t, roll_words_small(end, true), FACE_ROLL, &first);
	ta_end(&t);
	return !t.full && talk_archive(&t, 0);
}

static bool small(int end) {
	if (end == DUTY_WELL && prize() == ROLL_PATCHES) return patch();
	if (key_item(SUB_MINI_ENERGY) < ROOM) return energy(end);
	return duty_gift_frags(FACE_ROLL, roll_words_small(end, false), roll_words_small(end, true), 1);
}

/* ---- the job ---- */

static const DutyStage stage = { .play = roll_call_play, .draw = roll_draw, .shut = roll_scene_end, .game = ROLL_CARTRIDGE, .song = 0x04 };
static DutyPlan plan = {
	.ask = ask, .deal = deal, .stage = &stage, .how = how, .tell = tell, .instead = true, .offer = offer, .give = give, .small = small
};

static bool begin(Patrol *p) {
	(void)p;
	ring = ringing();
	plan.row = roll_words_rows(run.depth < 10 ? ROLL_COMES : ROLL_COMES_LATE);
	plan.rows = run.depth < 10 ? 2 : 3;
	return true;
}

static const char *news(void) { return roll_words_news(friendship.duty[FRIEND_ROLL].news, friendship.duty[FRIEND_ROLL].times); }
static const char *town(void) { return roll_words_town(friendship.duty[FRIEND_ROLL].word, friendship.duty[FRIEND_ROLL].times); }

static void describe(const Patrol *p, FILE *f) {
	(void)p;
	PickChoice c = comes();
	fprintf(f, "rollring who %d calls %d again %d known %d prize %d last %d\nrollchip %d%c\n", ring.who, ring.calls, ring.again, known(ring.who), prize(),
		kept()[PERCENT], c.id, c.code == CHIP_CODE_STAR ? '*' : 'A' + c.code);
	if (duty_stage_up()) roll_call_describe(f);
}

const Duty duty_roll = { .plan = &plan, .begin = begin, .describe = describe, .news = news, .town = town };
