/* SciLab's Link Relay on a layer (link_relay.h; docs/game/real-op.md). */
#include "link_relay.h"

#include "bn6_forms.h"
#include "cinema.h"
#include "debug.h"
#include "director.h"
#include "director_hold.h"
#include "director_state.h"
#include "emu.h"
#include "encounter.h"
#include "flags.h"
#include "layer_objs.h"
#include "op_battle.h"
#include "relay_round.h"
#include "relay_words.h"
#include "reward_pick.h"
#include "run.h"
#include "save.h"
#include "talk.h"

enum {
	R_NONE,     /* no Link Relay on this layer */
	R_WAIT,     /* Mr.Prog stands, ready to talk */
	R_DAD,      /* Dad's first-meeting Real-Op intro call */
	R_ASK,      /* Mr.Prog's protocol terms and Yes/No */
	R_FIGHT,    /* Operation Battle under way */
	R_AFTER,    /* won: celebration lines before Synchro Pick */
	R_PRIZE,    /* Synchro Pick open or giving chosen reward */
	R_LOST,     /* spared 1 HP loss closing lines */
	R_DONE,
};

static struct {
	int state, t;
	int rank;            /* 0..2 for Protocols 1-3 */
	int navi, ver;       /* Protocol 2/3 Rogue Navi fought */
	bool told;           /* terms already read on this layer */
	bool ask_due;        /* Mr.Prog's cue triggered */
	bool spared;         /* lost via spared 1 HP (else ran) */
	bool offer_built;    /* Synchro Pick offer ready */
	bool giving;         /* "MegaMan got:" script running after pick */
	bool post_said;      /* post-battle talk_start has been issued */
	PickOffer offer;
} RL;

static void to(int state) {
	if (emu_debug_on()) fprintf(stderr, "relay: state %d -> %d (rank %d) at frame %u\n", RL.state, state, RL.rank, (unsigned)D.frame);
	RL.state = state;
	RL.t = 0;
}

static bool on_layer(void) {
	for (int i = 0; i < layer.nobj; ++i)
		if (layer.obj[i].type == OBJ_RELAY) return true;
	return false;
}

static int current_rank(void) {
	if (run_debug_relay_rank >= 0) return run_debug_relay_rank > 2 ? 2 : run_debug_relay_rank;
	int r = (flag_get(RELAY_RANK_FLAG) ? 1 : 0) | (flag_get(RELAY_RANK_FLAG + 1) ? 2 : 0);
	return r > 2 ? 2 : r;
}

static void advance_rank(void) {
	int r = current_rank();
	if (r < 2) ++r;
	if (r & 1) flag_set(RELAY_RANK_FLAG); else flag_clear(RELAY_RANK_FLAG);
	if (r & 2) flag_set(RELAY_RANK_FLAG + 1); else flag_clear(RELAY_RANK_FLAG + 1);
}

static bool free_now(void) { return !talk_busy() && !emu_read8(BN6_CHATBOX) && !cinema_busy(); }

static void unlock_lab(bool won, int rank) {
	bool dirty = !profile.realop_open;
	profile.realop_open = 1;
	if (won) {
		if (profile.realop_wins < 255) ++profile.realop_wins;
		if (profile.realop_best < (uint8_t)(rank + 1)) profile.realop_best = (uint8_t)(rank + 1);
		dirty = true;
	}
	if (dirty) profile_save();
}

static void on_pick_chosen(int idx) {
	if (idx < 0 || idx >= RL.offer.n) {
		cinema_input(CINEMA_FREE);
		emu_encounters_hold(false);
		to(R_WAIT);
		return;
	}
	RL.giving = true;
	if (!relay_round_give(&RL.offer.c[idx], RL.rank >= 2, LAYER_RELAY_TAKEN_FLAG)) {
		RL.giving = false;
		to(R_WAIT);
	}
}

static void open_pick(void) {
	if (!RL.offer_built) {
		relay_round_offer(RL.rank, RL.navi, RL.ver, &RL.offer);
		RL.offer_built = true;
	}
	RL.giving = false;
	reward_pick_open_cb(PICK_RELAY, &RL.offer, on_pick_chosen);
	to(R_PRIZE);
}

static bool ask_terms(void) {
	RL.rank = current_rank();
	flag_clear(LAYER_RELAY_IN_FLAG);
	if (!talk_ask(relay_terms(RL.rank, RL.told), FACE_PROG, relay_question(), LAYER_RELAY_IN_FLAG)) return false;
	RL.told = true;
	to(R_ASK);
	return true;
}

static void launch_fight(void) {
	RL.rank = current_rank();
	flag_set(LAYER_RELAY_IN_FLAG);
	cinema_input(CINEMA_FREE);
	relay_round_fight(RL.rank, &RL.navi, &RL.ver);
	to(R_FIGHT);
}

void relay_begin_layer(void) {
	bool here = run.side_kind == LAYER_NORMAL && on_layer();
	RL.state = here ? R_WAIT : R_NONE;
	RL.t = RL.rank = RL.navi = RL.ver = 0;
	RL.told = RL.ask_due = RL.spared = RL.offer_built = RL.giving = RL.post_said = false;
	op_battle_arm(false, false, false);
}

void relay_resume(void) {
	if (RL.state == R_NONE) return;
	RL.rank = current_rank();
	if (flag_get(LAYER_RELAY_TAKEN_FLAG) || flag_get(LAYER_RELAY_LOST_FLAG)) to(R_DONE);
	else to(R_WAIT);
}

void relay_asked(void) {
	if (RL.state == R_WAIT) RL.ask_due = true;
}

bool relay_fighting(void) { return RL.state == R_FIGHT; }

void relay_battle_over(bool won, bool spared) {
	if (RL.state != R_FIGHT) return;
	op_battle_arm(false, false, false);
	if (talk_busy()) talk_reset();
	unlock_lab(won, RL.rank);
	RL.post_said = false;
	if (won) {
		flag_set(LAYER_RELAY_WON_FLAG);
		advance_rank();
		if (RL.rank < 2) emu_write8(BN6_MOOD_KEPT, BN6_MOOD_SYNCHRO);
		RL.offer_built = false;
		relay_round_offer(RL.rank, RL.navi, RL.ver, &RL.offer);
		RL.offer_built = true;
		to(R_AFTER);
	} else {
		RL.spared = spared;
		flag_set(LAYER_RELAY_LOST_FLAG);
		D.checkpoint = true;
		to(R_LOST);
	}
}

static void wait_update(void) {
	if (run_debug_relay_yes && D.frame > 240 && free_now() && !bn6_held()) {
		launch_fight();
		return;
	}
	if (!RL.ask_due || !free_now()) return;
	RL.ask_due = false;
	if (flag_get(LAYER_RELAY_WON_FLAG) && !flag_get(LAYER_RELAY_TAKEN_FLAG)) {
		open_pick();
		return;
	}
	if (!(profile.heard & HEARD_REALOP)) {
		if (talk_start(relay_dad_call(), FACE_DAD)) {
			profile.heard |= HEARD_REALOP;
			profile_save();
			to(R_DAD);
		}
		return;
	}
	ask_terms();
}

static void after_update(void) {
	if (!RL.post_said) {
		if (RL.t < 20 || bn6_held() || !free_now()) return;
		if (!talk_start(relay_won_words(RL.rank), FACE_PROG)) return;
		RL.post_said = true;
		return;
	}
	if (talk_busy() || emu_read8(BN6_CHATBOX)) return;
	open_pick();
}

static void prize_update(void) {
	if (director_pick_shown() || !RL.giving || talk_busy() || emu_read8(BN6_CHATBOX)) return;
	RL.giving = false;
	D.checkpoint = true;
	emu_encounters_hold(false);
	to(R_DONE);
}

static void lost_update(void) {
	if (!RL.post_said) {
		if (RL.t < 20 || bn6_held() || !free_now()) return;
		if (!talk_start(relay_lost_words(RL.spared), FACE_LAN)) return;
		RL.post_said = true;
		return;
	}
	if (talk_busy() || emu_read8(BN6_CHATBOX)) return;
	D.checkpoint = true;
	emu_encounters_hold(false);
	to(R_DONE);
}

void relay_update(void) {
	if (RL.state == R_NONE || RL.state == R_DONE) return;
	++RL.t;
	switch (RL.state) {
	case R_WAIT: wait_update(); break;
	case R_DAD: if (free_now()) ask_terms(); break;
	case R_ASK:
		if (!talk_busy() && !emu_read8(BN6_CHATBOX)) {
			if (flag_get(LAYER_RELAY_IN_FLAG)) launch_fight();
			else to(R_WAIT);
		}
		break;
	case R_AFTER: after_update(); break;
	case R_PRIZE: prize_update(); break;
	case R_LOST: lost_update(); break;
	default: break;
	}
}

void relay_describe(FILE *f) {
	if (RL.state == R_NONE) { fprintf(f, "relay none\n"); return; }
	static const char *const names[] = { "none", "waiting", "dad", "asking", "fighting", "won", "prize", "lost", "done" };
	fprintf(f, "relay %s\nrelayrank %d\n", names[RL.state], current_rank());
	if (op_battle_active()) fprintf(f, "opbattle active\n");
}
