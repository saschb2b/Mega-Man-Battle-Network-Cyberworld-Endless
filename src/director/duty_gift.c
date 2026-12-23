/* What a friend hands over for this dive (duty.h): picked on the reward
 * pick's own screen, given by a script so BN6 adds it and says so. */
#include "duty.h"

#include "chip_pool.h"
#include "data.h"
#include "director_state.h"
#include "flags.h"
#include "layer_objs.h"
#include "script_kit.h"
#include "talk.h"

enum { NOT_YET = -1, LEFT = -2 };
static struct { PickOffer offer; int row; } G = { .row = NOT_YET };

static void picked(int row) { G.row = row >= 0 && row < G.offer.n ? row : LEFT; }

void duty_gift_open(const PickOffer *o) {
	G.offer = *o;
	G.row = NOT_YET;
	reward_pick_open_cb(PICK_FRIEND, o, picked);
}

int duty_gift_row(void) { return G.row; }

void duty_gift_forget(void) { G.row = NOT_YET; }

static bool dive_gift_here(void) { return run.depth == 1 && D.objs.script_of[OBJ_GIFT] >= 0; }

bool duty_gift_gone(void) { return dive_gift_here() && flag_get(LAYER_GIFT_FLAG); }

static void thing(TextArchive *t, const PickChoice *c, bool *first) {
	static const uint8_t no_face[] = { 0xF5, 0x01 };
	if (c->what == PICK_HP) {
		ta_give_hp_memory(t, c->id);
		ta_got_hp(t, c->id, first);
	} else if (c->what == PICK_PROGRAM) {
		uint8_t give[] = { 0xEF, 0x1B, (uint8_t)(c->id * 4), 1, c->code };   /* ts_item_give_navi_cust_program */
		ta_bytes(t, give, sizeof give);
		ta_bytes(t, no_face, sizeof no_face);
		if (*first) ta_open(t);
		else ta_clear(t);
		*first = false;
		ta_text(t, "MegaMan got:\n\"");
		ta_program_name(t, c->id * 4);
		ta_text(t, "\"!!");
		ta_wait(t);
	} else {
		ChipInfo ci;
		chip_info(c->id, &ci);
		ta_give_chip(t, c->id, c->code, 1);
		ta_got_chip(t, ci.name, c->code, first);
	}
}

bool duty_gift_frags(int face, const char *before, const char *after, int frags) {
	static TextArchive t;
	bool first = true;
	ta_begin(&t);
	ta_script(&t);
	if (before) ta_pages(&t, before, face, &first);
	if (frags > 0) {
		uint8_t give[] = { 0xEF, 0x12, (uint8_t)frags, 0, 0, 0, 0xFF, 0xFF, 0xFF };   /* ts_check_give_bug_frags */
		char thing[24];
		snprintf(thing, sizeof thing, "%d BugFrag%s", frags, frags == 1 ? "" : "s");
		ta_bytes(&t, give, sizeof give);
		ta_got(&t, thing, &first);
	}
	ta_flag_set(&t, LAYER_RESCUE_PAID_FLAG);
	if (after) ta_pages(&t, after, face, &first);
	ta_end(&t);
	return !t.full && talk_archive(&t, 0);
}

/* One chat: `before`, the thing, `after`. The Zenny leave first and a
 * purse too light goes without either (the caller asks beforehand). */
bool duty_gift_give(int face, const char *before, const char *after, int zenny) {
	static TextArchive t;
	if (G.row < 0) return false;
	bool first = true;
	ta_begin(&t);
	ta_script(&t);
	if (zenny > 0) {
		ta_take_zenny(&t, zenny, 1, 2);
		ta_script(&t);
	}
	if (before) ta_pages(&t, before, face, &first);
	thing(&t, &G.offer.c[G.row], &first);
	ta_flag_set(&t, LAYER_RESCUE_PAID_FLAG);
	if (dive_gift_here()) ta_flag_set(&t, LAYER_GIFT_FLAG);
	if (after) ta_pages(&t, after, face, &first);
	ta_end(&t);
	if (zenny > 0) {
		ta_script(&t);
		ta_end(&t);
	}
	return !t.full && talk_archive(&t, 0);
}
