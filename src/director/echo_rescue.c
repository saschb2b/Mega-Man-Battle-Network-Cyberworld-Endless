/* Two runs meet on the layer where the last personal Endless run was
 * deleted. The previous defeat stays in the record. Only this run can
 * lend HP and only this run can get it back. */
#include "director_echo.h"

#include "bn6.h"
#include "camp.h"
#include "data.h"
#include "director_save.h"
#include "director_state.h"
#include "emu.h"
#include "encounter.h"
#include "flags.h"
#include "save.h"
#include "script_kit.h"
#include "talk.h"

static struct {
	int call, offered, before;
} contact;

bool rescue_saved(void) {
	return D.echo.rescue.stage >= RESCUE_SAVED && D.echo.rescue.stage <= RESCUE_RETURNED;
}

void rescue_begin(void) {
	contact.call = contact.offered = contact.before = 0;
	if (D.echo.rescue.stage > RESCUE_FREED) D.echo.rescue = (EchoRescue){ 0 };
}

static int current_hp(void) { return emu_read16(BN6_NAVI_HP); }

static void set_hp(int hp) {
	uint8_t bytes[2] = { (uint8_t)hp, (uint8_t)(hp >> 8) };
	emu_write(BN6_NAVI_HP, bytes, sizeof bytes);
}

void echo_battle_start(void) { contact.before = current_hp(); }

/* His Net grows with ours. Even without a MaxHP change he can send
 * half as much again, rounded up. Never waste part of his one return. */
static int return_hp(void) {
	int max = emu_read16(BN6_NAVI_MAX_HP);
	int floor = (3 * D.echo.rescue.hp + 1) / 2;
	int gift = max / 4 > floor ? max / 4 : floor;
	return gift <= max - current_hp() ? gift : 0;
}

/* The loan itself is not a wound. Wait until he's gone past his old
 * ending and we come out of an ordinary battle hurt. */
void rescue_battle_end(bool won) {
	EchoRescue *r = &D.echo.rescue;
	if (!won || r->stage != RESCUE_BEYOND || !r->hp) return;
	int hp = current_hp();
	if (hp > 0 && hp < contact.before && return_hp())
		r->stage = RESCUE_DUE;
}

bool rescue_pending(void) {
	int stage = D.echo.rescue.stage;
	return contact.call == CALL_OFFER || stage == RESCUE_SENT || stage == RESCUE_MISSED || stage == RESCUE_DUE;
}

/* From the arrival on the layer he fell on, or the one after it, until
 * his last word there. The way back of a loan may come anywhere. */
bool rescue_calls(void) {
	int stage = D.echo.rescue.stage, lost = profile_loss().depth;
	if (contact.call || !lost) return contact.call && contact.call != CALL_RETURN;
	if (stage == RESCUE_NONE) return run.depth == lost && current_hp() >= 4;
	return stage == RESCUE_MISSED || stage == RESCUE_SENT || (stage == RESCUE_SAVED && run.depth > lost);
}

/* The familiar costly question opens on No. Before the question closes
 * a quit brings it back, with both the amount and our HP untouched. */
static bool offer(int hp) {
	static TextArchive t;
	char foe[ROM_NAME] = "";
	if (profile_loss().foe) enemy_name(profile_loss().foe, foe, sizeof foe);
	bool first = true;
	ta_begin(&t);
	int no = ta_closing(&t), i = ta_script(&t);
	ta_pages(&t, rescue_offer(foe, profile_loss().hp), FACE_MEGAMAN, &first);
	ta_ask_costly(&t, FACE_LAN, rescue_question(hp, hp / 4), no);
	ta_flag_set(&t, LAYER_ECHO_FLAG);
	ta_end(&t);
	flag_clear(LAYER_ECHO_FLAG);
	if (!talk_archive(&t, i)) return false;
	contact.offered = hp / 4;
	return true;
}

static void settle(void) {
	bool yes = flag_get(LAYER_ECHO_FLAG);
	flag_clear(LAYER_ECHO_FLAG);
	int hp = current_hp();
	bool sends = yes && contact.offered && hp > contact.offered;
	if (other_waits()) other_lent(hp, sends ? contact.offered : 0);
	if (other_voice()) camp_story_voiced();
	D.echo.stranger = other_voice();
	if (!sends) {
		D.echo.rescue.stage = RESCUE_MISSED;
		return;
	}
	set_hp(hp - contact.offered);
	D.echo.rescue = (EchoRescue){ RESCUE_SENT, (uint16_t)contact.offered };
	achievement_earn(AC_ECHO);
}

/* Start the receipt after the debit. A quit in it saves the paid
 * amount with the lower HP. Likewise a quit while receiving the loan
 * back can only replay the credit from the unhealed checkpoint. */
static int respond(int call, int stage) {
	EchoRescue *r = &D.echo.rescue;
	int gift = call == CALL_RETURN ? return_hp() : 0;
	if (call == CALL_RETURN && !gift) {
		r->stage = RESCUE_BEYOND;
		return CALL_NONE;
	}
	if (!talk_start(rescue_response(call, r->hp, gift), FACE_MEGAMAN)) return CALL_NONE;
	if (gift) {
		set_hp(current_hp() + gift);
		r->hp = 0;
	}
	r->stage = (uint16_t)stage;
	return call;
}

static int due(void) {
	EchoRescue *r = &D.echo.rescue;
	switch (r->stage) {
	case RESCUE_NONE:
		if (run.depth == profile_loss().depth && current_hp() >= 4 && offer(current_hp())) return CALL_OFFER;
		break;
	case RESCUE_MISSED: return respond(CALL_BREAK, RESCUE_TAKEN);
	case RESCUE_SENT: return respond(CALL_SEND, RESCUE_SAVED);
	case RESCUE_SAVED:
		if (run.depth > profile_loss().depth) return respond(CALL_STEP, RESCUE_BEYOND);
		break;
	case RESCUE_DUE: return respond(CALL_RETURN, RESCUE_RETURNED);
	}
	return CALL_NONE;
}

int rescue_update(bool wait) {
	if (talk_busy()) return contact.call;
	if (contact.call == CALL_OFFER) settle();
	contact.call = CALL_NONE;
	if (!wait && profile_loss().depth && !emu_battle_forcing() && talk_due_now()) contact.call = due();
	return contact.call;
}

void rescue_describe(FILE *f) {
	static const char *const stage[] = { "none", "missed", "taken", "sent", "saved", "beyond", "due", "returned", "freed" };
	fprintf(f, "rescue %s\nloan %d\n", contact.call == CALL_OFFER ? "offer" : stage[D.echo.rescue.stage], D.echo.rescue.hp);
	if (profile_loss().depth) fprintf(f, "lastloss %d\nlasthp %d\nlastmax %d\n", profile_loss().depth, profile_loss().hp, profile_loss().max);
}
