/* op_battle.h. Operation Battle core: BN6 battle-loop hooks, live 3-chip deck,
 * Program Advance matcher, modifier chip arming, gauge economy, BattleHand
 * injection, and operator input handling (docs/game/real-op.md). */
#include "op_battle.h"

#include <stdio.h>
#include <string.h>

#include "audio.h"
#include "bn6.h"
#include "bn6_battle_loop.h"
#include "bn6_chips.h"
#include "buttons.h"
#include "bytes.h"
#include "chip_entry.h"
#include "chips.h"
#include "data.h"
#include "director_state.h"
#include "emu.h"
#include "flags.h"
#include "hook.h"
#include "op_battle_ai.h"
#include "op_battle_state.h"
#include "run.h"
#include "xchips_install.h"
#include "xchips.h"

OpBattleState OP;

static void wr16(uint32_t addr, uint16_t v) {
	uint8_t b[2] = { (uint8_t)v, (uint8_t)(v >> 8) };
	emu_write(addr, b, 2);
}

/* ---- Battle loop hooks (installed once after boot) ---- */

/* (BN6_CUSTOM_MAIN: custMenuMainMaybe_8026A88) Custom Screen state 4:
 * sub_8026840 + sub_8026A50 have initialized display state while the window is
 * still off-screen; advancing BN6_CUSTOM_SCREEN to 8 triggers sub_8026A6C ->
 * sub_8027D78 teardown, enabling the live Custom Gauge and BATTLE START!. */
static HookAct hook_custom_main(HookRegs *r, void *user) {
	(void)user;
	if (!OP.armed) return HOOK_CONTINUE;
	/* Empty BattleHand matching BN6's sub_800A964 (cur_idx = 0, chips[0] = 0xFFFF;
	 * cur_idx must stay in bounds 0..5 because handleVariableDamageChip_800AEE8
	 * indexes chips[cur_idx] directly), and clear turn-start transforms so
	 * sub_800840C advances immediately into BATTLE START! and UnpauseBattle. */
	hook_write8(BN6_BATTLE_HAND, 0);
	hook_write16(BN6_BATTLE_HAND + BN6_HAND_CHIPS, 0xFFFF);
	hook_write8(BN6_TRANSFORM_0, 0xFF);
	hook_write8(BN6_TRANSFORM_0 + 4u, 0xFF);
	hook_write32(BN6_TRANSFORM_0 + 8u, 0);
	hook_write8(BN6_TRANSFORM_1, 0xFF);
	hook_write8(BN6_TRANSFORM_1 + 4u, 0xFF);
	hook_write32(BN6_TRANSFORM_1 + 8u, 0);
	OP.live = true;
	r->r[12] = BN6_CUSTOM_CLOSE | 1u;
	return HOOK_JUMP;
}

/* (BN6_CUSTOM_ASK_IN: sub_800A1D0 + 2) Never open Custom screen on L/R. */
static HookAct hook_custom_ask(HookRegs *r, void *user) {
	(void)user;
	if (!OP.armed) return HOOK_CONTINUE;
	r->r[12] = BN6_CUSTOM_ASK_NO | 1u;
	return HOOK_JUMP;
}

/* (BN6_HAND_VALIDATE: sub_800B090) Allow dynamically formed PAs in BattleHand. */
static HookAct hook_hand_validate(HookRegs *r, void *user) {
	(void)r; (void)user;
	return OP.armed ? HOOK_RETURN : HOOK_CONTINUE;
}

/* A direct deal bypasses the Custom screen's power calculation. At
 * side 0's key copy the return address is stacked and the chip has yet
 * to fire. Let the game calculate its base power before that first A. */
static HookAct hook_chip_power(HookRegs *r, void *user) {
	(void)user;
	if (!OP.armed || OP.power == OP_POWER_SET) return HOOK_CONTINUE;
	if (OP.power == OP_POWER_RUNNING) {
		hook_write16(BN6_BATTLE_HAND + BN6_HAND_DMG, (uint16_t)r->r[0]);
		OP.power = OP_POWER_SET;
		r->r[0] = 0;
		return HOOK_CONTINUE;
	}
	if (r->r[0]) return HOOK_CONTINUE;
	OP.power = OP_POWER_RUNNING;
	r->r[0] = OP.pending_chip;
	r->r[1] = 0;
	r->lr = BN6_KEY_COPY_BODY | 1u;
	r->r[12] = BN6_CHIP_POWER_OF | 1u;
	return HOOK_JUMP;
}

void op_battle_install(void) {
	static bool done;
	if (done) return;
	done = true;
	if (!emu_hook(BN6_CUSTOM_MAIN, hook_custom_main, NULL) ||
		!emu_hook(BN6_CUSTOM_ASK_IN, hook_custom_ask, NULL) ||
		!emu_hook(BN6_HAND_VALIDATE, hook_hand_validate, NULL) ||
		!emu_hook(BN6_KEY_COPY_BODY, hook_chip_power, NULL))
		fprintf(stderr, "op_battle: hooks did not fit\n");
}

/* ---- Chip classification & PA matching ---- */

bool op_chip_is_mod(int id) {
	return id == BN6_CHIP_ATK10 || id == BN6_CHIP_ATK30 || id == BN6_CHIP_NAVI20;
}

int op_slot_cost(int i) {
	if (OP.pa_id > 0) return OP_COST_BIG;
	if (i < 0 || i >= OP_SLOTS || OP.slot[i] == 0xFFFF) return OP_COST_BIG;
	int id = (int)chip_entry_id(OP.slot[i]);
	if (op_chip_is_mod(id)) return OP_COST_MOD;
	const uint8_t *rec = chips_record(id);
	int lib_type = rec ? rec[BN6_CHIP_LIBRARY_TYPE] : 0;
	return lib_type >= 1 ? OP_COST_BIG : OP_COST_STD;
}

static bool op_pa_used(int pa_id) {
	int bit = pa_id - BN6_PA_FIRST;
	if (bit >= 0 && bit < BN6_PA_COUNT)
		return (emu_read32(BN6_PA_BATTLE_BITS) >> bit) & 1u;
	int wbit = pa_id - BN6_PA_WIDE_FIRST;
	if (wbit >= 0 && wbit < BN6_PA_WIDE_COUNT)
		return (emu_read32(RAM_PA_WIDE) >> wbit) & 1u;
	return false;
}

static void pa_mark_used(int pa_id) {
	int bit = pa_id - BN6_PA_FIRST;
	if (bit >= 0 && bit < BN6_PA_COUNT) {
		uint32_t bits = emu_read32(BN6_PA_BATTLE_BITS) | (1u << bit);
		emu_write32(BN6_PA_BATTLE_BITS, bits);
		flag_set(BN6_FLAG_LIBRARY + pa_id);
	} else {
		int wbit = pa_id - BN6_PA_WIDE_FIRST;
		if (wbit >= 0 && wbit < BN6_PA_WIDE_COUNT) {
			uint32_t bits = emu_read32(RAM_PA_WIDE) | (1u << wbit);
			emu_write32(RAM_PA_WIDE, bits);
		}
	}
}

/* Check whether 3 codes form a consecutive triple (e.g. A, B, C), allowing up to `max_star` wildcards (26 = '*'). */
static bool codes_consecutive(const int c[3], int max_star) {
	int stars = 0, fixed[3], nfixed = 0;
	for (int i = 0; i < 3; ++i) {
		if (c[i] == 26) ++stars;
		else fixed[nfixed++] = c[i];
	}
	if (stars > max_star) return false;
	if (nfixed <= 1) return true;
	/* Sort fixed codes ascending */
	for (int i = 0; i < nfixed; ++i)
		for (int j = i + 1; j < nfixed; ++j)
			if (fixed[j] < fixed[i]) { int t = fixed[i]; fixed[i] = fixed[j]; fixed[j] = t; }
	/* No duplicate letters, and span fits inside 3 consecutive letters */
	for (int i = 1; i < nfixed; ++i)
		if (fixed[i] == fixed[i - 1]) return false;
	return fixed[nfixed - 1] - fixed[0] <= 2;
}

/* Check whether 3 codes share one code (wildcards 26 match any). */
static bool codes_same(const int c[3]) {
	int letter = -1;
	for (int i = 0; i < 3; ++i) {
		if (c[i] == 26) continue;
		if (letter < 0) letter = c[i];
		else if (c[i] != letter) return false;
	}
	return true;
}

/* Match 3 chip IDs against 3 required IDs in any order. */
static bool ids_match_any(const int have[3], const int req[3]) {
	bool used[3] = { false, false, false };
	for (int i = 0; i < 3; ++i) {
		bool found = false;
		for (int j = 0; j < 3; ++j) {
			if (!used[j] && have[j] == req[i]) { used[j] = true; found = true; break; }
		}
		if (!found) return false;
	}
	return true;
}

static int op_pa_match(const uint16_t slots[OP_SLOTS], bool allow_all_star) {
	int ids[3], codes[3];
	for (int i = 0; i < 3; ++i) {
		if (slots[i] == 0xFFFF || slots[i] == 0) return 0;
		ids[i] = (int)chip_entry_id(slots[i]);
		codes[i] = (int)chip_entry_code(slots[i]);
	}
	uint32_t list = emu_read32(BN6_PA_LIST_REF);
	if (!list) return 0;
	int max_star = allow_all_star ? 3 : 1;
	for (int k = 0; k < 128; ++k) {
		uint32_t p = emu_read32(list + (uint32_t)k * 4u);
		if (!p) break;
		int count = emu_read8(p), kind = emu_read8(p + 1);
		if (count != 3) continue;
		int pa_id = emu_read16(p + 2);
		if (op_pa_used(pa_id)) continue;
		if (kind == 0) {
			int req = emu_read16(p + 4);
			if (ids[0] == req && ids[1] == req && ids[2] == req && codes_consecutive(codes, max_star)) return pa_id;
		} else if (kind == 4) {
			int req[3] = { emu_read16(p + 4), emu_read16(p + 6), emu_read16(p + 8) };
			if (ids_match_any(ids, req) && codes_same(codes)) return pa_id;
		}
	}
	return 0;
}

/* ---- Deck management ---- */

static void refresh_pa(void) {
	int prev = OP.pa_id;
	OP.pa_id = op_pa_match(OP.slot, (run.helpers & HELP_ALL_STAR) != 0);
	if (OP.pa_id && OP.pa_id != prev) {
		audio_sfx(SFX_CONFIRM);
		OP.flash_t = 18;
		OP.flash_slot = -1;
	}
}

static bool chip_recyclable(uint16_t entry) {
	if (entry == 0xFFFF || !entry) return false;
	const uint8_t *rec = chips_record((int)chip_entry_id(entry));
	return rec && rec[BN6_CHIP_LIBRARY_TYPE] == 0;
}

static uint16_t draw_next(void) {
	if (OP.deck_pos < OP.deck_len) return OP.deck[OP.deck_pos++];
	/* Deck exhausted: recycle spent Standard chips so long fights never softlock. */
	if (OP.nspent > 0) {
		memcpy(OP.deck, OP.spent, (size_t)OP.nspent * sizeof(uint16_t));
		OP.deck_len = OP.nspent;
		OP.deck_pos = 0;
		OP.nspent = 0;
		return OP.deck[OP.deck_pos++];
	}
	return 0xFFFF;
}

static void load_deck_from_game(void) {
	OP.deck_len = OP.deck_pos = OP.nspent = 0;
	for (int i = 0; i < BN6_DECK_SIZE; ++i) {
		uint16_t e = emu_read16(BN6_BATTLE_DECK + (uint32_t)i * 2u);
		if (e == 0xFFFF || e == 0) break;
		OP.deck[OP.deck_len++] = e;
	}
	for (int i = 0; i < OP_SLOTS; ++i) OP.slot[i] = draw_next();
	OP.cursor = 0;
	OP.pa_id = 0;
	OP.deck_ready = true;
	refresh_pa();
}

/* ---- Chip injection into BN6_BATTLE_HAND ---- */

static uint16_t chip_base_power(int id) {
	ChipInfo ci;
	chip_info(id, &ci);
	return ci.power > 0 ? (uint16_t)ci.power : 0;
}

static void inject_chip(int id, uint16_t boost) {
	const uint8_t *rec = chips_record(id);
	bool compute = !OP.mode && rec && get16(rec + BN6_CHIP_ATTACK_POWER) >= BN6_CHIP_POWER_FIRST;
	OP.power = compute ? OP_POWER_NEEDED : OP_POWER_SET;
	uint16_t dmg = compute ? 0 : chip_base_power(OP.mode ? OP.mode : id);
	emu_write8(BN6_BATTLE_HAND, 0);
	wr16(BN6_BATTLE_HAND + BN6_HAND_CHIPS, (uint16_t)id);
	wr16(BN6_BATTLE_HAND + BN6_HAND_CHIPS_NEXT, 0xFFFF);
	wr16(BN6_BATTLE_HAND + BN6_HAND_DMG, dmg);
	wr16(BN6_BATTLE_HAND + BN6_HAND_BOOST, boost);
	wr16(BN6_BATTLE_HAND + BN6_HAND_EXTRA, 0);
	OP.pending_chip = (uint16_t)id;
	OP.pending_frames = 0;
}

void op_mode_shot(int id) {
	inject_chip(id, 0);
	if (id == XREG4_FINAL_GUN) OP.mode = 0;
}

/* Keys on a threaded core precede the draw. Show the spend with the new
 * hand, keeping the previous frame's gauge for Overclock's delta. */
static void spend(int gauge, int cost) {
	OP.hud_gauge = gauge - cost;
	wr16(BN6_CUSTOM_GAUGE, (uint16_t)OP.hud_gauge);
	/* BN6_GAUGE_TICK stops at the full flag even if the value fell.
	 * Release it as BN6_GAUGE_CLEAR does, keeping the rest of the
	 * battle's flags and the charge left after this order (#1130). */
	uint16_t flags = emu_read16(BN6_BATTLE_FLAGS);
	if (flags & BN6_FLAG_GAUGE_FULL)
		wr16(BN6_BATTLE_FLAGS, (uint16_t)(flags & ~BN6_FLAG_GAUGE_FULL));
}

static bool slot_in_pressed(void) {
	if (OP.pending_chip != 0xFFFF) { audio_sfx(SFX_ERROR); return false; }
	int gauge = emu_read16(BN6_CUSTOM_GAUGE);
	int cost = op_slot_cost(OP.cursor);
	if (gauge < cost) { audio_sfx(SFX_ERROR); return false; }
	if (OP.pa_id > 0) {
		OP.mode = OP.mode_ticks = 0;
		int pa = OP.pa_id;
		spend(gauge, cost);
		pa_mark_used(pa);
		uint16_t boost = (uint16_t)OP.boost_atk;
		OP.boost_atk = 0;
		inject_chip(pa, boost);
		for (int i = 0; i < OP_SLOTS; ++i) OP.slot[i] = draw_next();
		OP.flash_t = 22;
		OP.flash_slot = -1;
		audio_sfx(SFX_CONFIRM);
		refresh_pa();
		return true;
	}
	uint16_t entry = OP.slot[OP.cursor];
	if (entry == 0xFFFF) { audio_sfx(SFX_ERROR); return false; }
	int id = (int)chip_entry_id(entry);
	if (xreg4_operator(id) && !OP.lab_exit_allowed) return false;
	spend(gauge, cost);
	OP.mode = OP.mode_ticks = 0;
	if (xreg4_operator(id)) {
		OP.mode = id;
		OP.mode_ticks = id == XREG4_FINAL_GUN ? OP_FINAL_CHARGE : OP_MODE_TIME;
		OP.ai_charge = 0;
		audio_sfx(SFX_CONFIRM);
	} else if (op_chip_is_mod(id)) {
		if (id == BN6_CHIP_ATK10) OP.boost_atk += 10;
		else if (id == BN6_CHIP_ATK30) OP.boost_atk += 30;
		else if (id == BN6_CHIP_NAVI20) OP.boost_navi += 20;
		audio_sfx(SFX_SELECT);
	} else {
		const uint8_t *rec = chips_record(id);
		uint8_t flags = rec ? rec[BN6_CHIP_EFFECT_FLAGS] : 0;
		uint16_t boost = 0;
		if ((flags & BN6_CHIP_SHOWS_POWER) && OP.boost_atk > 0) { boost = (uint16_t)(boost + OP.boost_atk); OP.boost_atk = 0; }
		if ((flags & BN6_CHIP_NAVI_FLAG) && OP.boost_navi > 0) { boost = (uint16_t)(boost + OP.boost_navi); OP.boost_navi = 0; }
		inject_chip(id, boost);
		audio_sfx(SFX_CONFIRM);
	}
	if (chip_recyclable(entry) && OP.nspent < BN6_DECK_SIZE) OP.spent[OP.nspent++] = entry;
	OP.slot[OP.cursor] = draw_next();
	OP.flash_t = 14;
	OP.flash_slot = OP.cursor;
	refresh_pa();
	return true;
}

static bool cycle_pressed(void) {
	if (OP.cycle_cd > 0 || OP.slot[OP.cursor] == 0xFFFF) { audio_sfx(SFX_ERROR); return false; }
	int gauge = emu_read16(BN6_CUSTOM_GAUGE);
	if (gauge < OP_COST_MOD) { audio_sfx(SFX_ERROR); return false; }
	spend(gauge, OP_COST_MOD);
	uint16_t old = OP.slot[OP.cursor];
	if (chip_recyclable(old) && OP.nspent < BN6_DECK_SIZE) OP.spent[OP.nspent++] = old;
	OP.slot[OP.cursor] = draw_next();
	OP.cycle_cd = OP_CYCLE_LOCK;
	OP.flash_t = 10;
	OP.flash_slot = OP.cursor;
	audio_sfx(SFX_CANCEL);
	refresh_pa();
	return true;
}

/* ---- Public lifecycle ---- */

void op_battle_arm(bool on, bool overclock, bool lab_exit) {
	memset(&OP, 0, sizeof OP);
	OP.armed = on;
	OP.overclock = overclock;
	OP.lab_exit_allowed = lab_exit;
	xchips_deal_operator(on && lab_exit);
	OP.col_order = OP_COL_MID;
	OP.pending_chip = 0xFFFF;
	for (int i = 0; i < OP_SLOTS; ++i) OP.slot[i] = 0xFFFF;
	op_ai_reset();
}

static bool in_fight_phase(void) {
	return OP.armed && OP.live && emu_read8(BN6_GAMESTATE) == BN6_SUB_BATTLE && emu_read8(BN6_BATTLE_PHASE) == BN6_PHASE_FIGHT;
}

bool op_battle_active(void) { return in_fight_phase(); }

bool op_battle_lab_leave(void) {
	if (!OP.lab_leave_req) return false;
	OP.lab_leave_req = false;
	return true;
}

static bool battle_paused(void) {
	uint32_t p = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_PAUSE);
	return p && emu_read8(p + BN6_PAUSED) != 0;
}

uint32_t op_battle_keys(uint32_t keys) {
	if (!OP.armed) return keys;
	if (!in_fight_phase()) { OP.prev_keys = keys; return keys; }
	uint32_t now = keys & ~OP.prev_keys;
	OP.prev_keys = keys;
	/* In Battle Lab Real-Op, SELECT (anytime or while paused) exits cleanly. */
	if (OP.lab_exit_allowed && (now & KEY_SELECT)) {
		OP.lab_leave_req = true;
		return 0;
	}
	/* START pauses natively. */
	if (battle_paused()) return keys & KEY_START;
	if (!OP.deck_ready) load_deck_from_game();
	/* Operator commands: LEFT/RIGHT select chip, A slots in, B cycles 1 slot, L/R shifts column. */
	if (now & KEY_LEFT)  { OP.cursor = (OP.cursor + OP_SLOTS - 1) % OP_SLOTS; audio_sfx(SFX_CURSOR); }
	if (now & KEY_RIGHT) { OP.cursor = (OP.cursor + 1) % OP_SLOTS; audio_sfx(SFX_CURSOR); }
	if (now & KEY_L) {
		if (OP.col_order > OP_COL_BACK) { --OP.col_order; OP.col_flash = 16; audio_sfx(SFX_CURSOR); }
	}
	if (now & KEY_R) {
		if (OP.col_order < OP_COL_FRONT) { ++OP.col_order; OP.col_flash = 16; audio_sfx(SFX_CURSOR); }
	}
	if (now & KEY_A) slot_in_pressed();
	if (now & KEY_B) cycle_pressed();
	return (keys & KEY_START) | op_ai_keys();
}

void op_battle_update(void) {
	OP.hud_front = 0;
	if (!OP.armed) return;
	if (OP.live && emu_read8(BN6_GAMESTATE) != BN6_SUB_BATTLE) {
		OP.live = OP.deck_ready = false;
		OP.pending_chip = 0xFFFF;
		return;
	}
	if (!in_fight_phase()) return;
	if (!OP.deck_ready) load_deck_from_game();
	if (OP.cycle_cd > 0) --OP.cycle_cd;
	if (OP.flash_t > 0) --OP.flash_t;
	if (OP.col_flash > 0) --OP.col_flash;
	bool running = !battle_paused() && !(emu_read16(BN6_BATTLE_FLAGS) & BN6_TIME_STOP);
	if (running && OP.mode_ticks > 0) {
		--OP.mode_ticks;
		if (!OP.mode_ticks && OP.mode != XREG4_FINAL_GUN) OP.mode = 0;
	}
	/* Detect when BN6 has consumed our injected chip (BattleHand index advanced off 0). */
	if (OP.pending_chip != 0xFFFF) {
		if (emu_read8(BN6_BATTLE_HAND) != 0) {
			OP.pending_chip = 0xFFFF;
			OP.pending_frames = 0;
		} else if (running) {
			++OP.pending_frames;
		}
	}
	/* Protocol 3 Overclock */
	int gauge = emu_read16(BN6_CUSTOM_GAUGE);
	if (OP.overclock && running) {
		/* FastGauge: double fill delta */
		if (gauge > OP.gauge_last && gauge < BN6_GAUGE_FULL) {
			int next = gauge + (gauge - OP.gauge_last);
			if (next > BN6_GAUGE_FULL) next = BN6_GAUGE_FULL;
			wr16(BN6_CUSTOM_GAUGE, (uint16_t)next);
			gauge = next;
		}
		/* Counter-hit Full Synchro transition restores +25% gauge */
		uint8_t mood = emu_read8(BN6_BATTLE_MOOD);
		if (mood == BN6_MOOD_SYNCHRO && OP.mood_last != BN6_MOOD_SYNCHRO) {
			int next = gauge + OP_OVERCLOCK_ADD;
			if (next > BN6_GAUGE_FULL) next = BN6_GAUGE_FULL;
			wr16(BN6_CUSTOM_GAUGE, (uint16_t)next);
			gauge = next;
		}
		OP.mood_last = mood;
	}
	/* No reads of the running core in the HUD, including the phase
	 * check. A wait there also replaced the stereo scene mid-draw. */
	OP.gauge_last = OP.hud_gauge = gauge;
	OP.hud_front = op_ai_field();
}

/* ---- Folder helper: find a missing 3rd chip for a 2/3 PA in the player's folder ---- */

static int missing_kind0(const uint16_t *folder, int n, int req, int *out_code) {
	int codes[30], nc = 0;
	for (int i = 0; i < n && nc < 30; ++i)
		if (folder[i] && (int)chip_entry_id(folder[i]) == req) codes[nc++] = (int)chip_entry_code(folder[i]);
	if (nc < 2) return 0;
	ChipInfo ci;
	chip_info(req, &ci);
	for (int a = 0; a < nc; ++a) {
		for (int b = a + 1; b < nc; ++b) {
			for (int k = 0; k < ci.ncodes; ++k) {
				int cand = ci.codes[k] == '*' ? 26 : ci.codes[k] - 'A';
				int tri[3] = { codes[a], codes[b], cand };
				if (cand != codes[a] && cand != codes[b] && codes_consecutive(tri, 1)) {
					*out_code = cand;
					return req;
				}
			}
		}
	}
	return 0;
}

static int missing_kind4(const uint16_t *folder, int n, const int req[3], int *out_code) {
	int have_code[3] = { -1, -1, -1 }, hits = 0;
	for (int r = 0; r < 3; ++r) {
		for (int i = 0; i < n; ++i) {
			if (folder[i] && (int)chip_entry_id(folder[i]) == req[r]) {
				have_code[r] = (int)chip_entry_code(folder[i]);
				++hits;
				break;
			}
		}
	}
	if (hits != 2) return 0;
	int miss = have_code[0] < 0 ? 0 : have_code[1] < 0 ? 1 : 2;
	if (xchips_kept_out(req[miss])) return 0;   /* Relay's PA reward cannot lend BugChain to finish DarkNeo */
	int letter = -1;
	for (int r = 0; r < 3; ++r)
		if (have_code[r] >= 0 && have_code[r] != 26) letter = have_code[r];
	ChipInfo ci;
	chip_info(req[miss], &ci);
	for (int k = 0; k < ci.ncodes; ++k) {
		int c = ci.codes[k] == '*' ? 26 : ci.codes[k] - 'A';
		if (letter < 0 || c == letter || c == 26) { *out_code = c; return req[miss]; }
	}
	return 0;
}

int op_find_pa_missing(const uint16_t *folder, int n, int *out_code) {
	uint32_t list = emu_read32(BN6_PA_LIST_REF);
	if (!list || !folder || n <= 0) return 0;
	for (int k = 0; k < 128; ++k) {
		uint32_t p = emu_read32(list + (uint32_t)k * 4u);
		if (!p) break;
		int count = emu_read8(p), kind = emu_read8(p + 1);
		if (count != 3) continue;
		if (kind == 0) {
			int id = missing_kind0(folder, n, emu_read16(p + 4), out_code);
			if (id > 0) return id;
		} else if (kind == 4) {
			int req[3] = { emu_read16(p + 4), emu_read16(p + 6), emu_read16(p + 8) };
			int id = missing_kind4(folder, n, req, out_code);
			if (id > 0) return id;
		}
	}
	return 0;
}
