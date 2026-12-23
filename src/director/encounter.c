/* The game decides when a random battle happens (its own step counter); the
 * roll that picks which battle returns a BattleSettings record the engine
 * writes into the free ROM space. Layout per the bn6f disassembly's
 * battle_settings_struct: field, unk, music, type, background, number,
 * side modifier, unk, options (u32), then a pointer to the entity list of
 * 4-byte entries (kind, panel y<<4|x, id) ending with 0xF0. */
#include "encounter.h"

#include <stdbool.h>
#include <string.h>

#include "battle_spare.h"
#include "bn6.h"
#include "bn6_panels.h"
#include "bytes.h"
#include "darkbn6.h"
#include "data.h"
#include "economy.h"
#include "emu.h"
#include "events.h"
#include "liberation_battle.h"
#include "loot.h"
#include "rom.h"
#include "run.h"
#include "souls.h"
#include "soulunite.h"
#include "xguardian.h"
#include "xnavi_bn4_room.h"
#include "win_song.h"
#include "xvirus.h"

int encounter_song[2] = { ENCOUNTER_SONG_BATTLE, ENCOUNTER_SONG_BOSS };

/* (the song a battle's record names: a song past its byte, a grown slot's, begun by a hook on the battle's start instead,
 * win_song.h, the boss theme or the battle theme in the record) */
static int record_song(int song, bool boss) {
	win_song_start(song > 0xFF ? song : -1);
	return song > 0xFF ? encounter_song[boss] : song;
}
int encounter_game = -1;
int encounter_backdrop = -1;
/* Two records in turn, each BattleSettings and 0x20 on its entity list: the
 * next battle is written to the one not handed out, and the hooks turned to
 * it. A battle the game has rolled but not yet set up reads the record it
 * was handed (rewritten in place, a re-roll in that gap gave the battle
 * another's MegaMan panel and field). */
#define RECORDS     FREE_RECORDS
#define RECORD_SIZE 0x80
#define BG_MAP_OWN  0xFF   /* a record's background (+4): the map's own, as BN6's story records name it (Bass's, the Cybeast's) */
static int slot;
static uint32_t settings_of(int s) { return RECORDS + (uint32_t)s * RECORD_SIZE; }

/* What the hooks hand out, set between frames (the hooks only read it):
 * the record, and whether a battle starts now. */
static uint32_t record;
static bool forcing, quiet;
/* The shared dive's crew (emu_encounters_offer): whether a crewmate stands
 * near, a battle BN6 rolled held back meanwhile, and the dev's battle step
 * through BN6's roll (emu_encounter_roll_next) */
static bool offering, crew_held, roll_next;
/* Whether each record is a guardian's battle, and the battle on is one
 * (emu_encounter_started): his Guardian Data gives his chip, and his
 * battle's own reward gave a second, which no folder can hold (one Mega
 * chip of a kind), so zenny comes in its place. */
static bool boss_record[2], boss_on;
/* The enemy whose row each record's battle pays from, and the battle
 * on's (0: BN6's own pick among the enemies spawned): an encounter
 * group's pays as its act's signature family, at the version fought
 * (docs/game/progression/encounter-groups.md, the design's fifth point). */
static int pays_record[2], pays_on;

/* The overworld's check (bn6f checkThenStartBattle) calls the roll once a
 * frame, then branches on the flags it leaves: on that branch, a battle the
 * roll gave (its own step counter and chance) becomes the engine's record. */
static HookAct rolled(HookRegs *r, void *user) {
	(void)user;
	/* (the dev's battle step on a dive with the crew near: this roll a
	 * battle, as BN6's own would give one; the branch reads the flags the
	 * roll left, so its way on is taken by hand, to StartBattle) */
	bool step = !r->r[0] && roll_next && !quiet && !crew_held;
	if (step) roll_next = false;
	if (!r->r[0] && !step) return HOOK_CONTINUE;
	/* (held: past StartBattle to the check's end, as no roll had come; a
	 * crew's battle held so, told between frames, until it begins here or
	 * is fought elsewhere: emu_encounter_go, emu_encounter_drop) */
	if (quiet || offering || crew_held) {
		crew_held |= offering && !quiet;
		r->r[12] = BN6_ENCOUNTER_SKIP;
		return HOOK_JUMP;
	}
	r->r[0] = record;
	if (!step) return HOOK_CONTINUE;
	r->r[12] = BN6_ENCOUNTER_START;
	return HOOK_JUMP;
}

/* A battle now: from the check's first test (MegaMan on the map) straight
 * to StartBattle with the record, past the flags, fades and chat that
 * would hold a random one, and the roll. */
static HookAct forced(HookRegs *r, void *user) {
	(void)user;
	if (!forcing) return HOOK_CONTINUE;
	r->r[0] = record;
	r->r[12] = BN6_ENCOUNTER_START;
	return HOOK_JUMP;
}

static HookAct picking(HookRegs *r, void *user);

void emu_encounters_install(void) {
	static bool done;
	if (done) return;
	done = true;
	emu_hook(BN6_ENCOUNTER_ROLLED, rolled, NULL);
	emu_hook(BN6_ENCOUNTER_CHECK, forced, NULL);
	emu_hook_event(BN6_START_BATTLE, EV_BATTLE_START);
	emu_hook(BN6_REWARD_PICK, picking, NULL);
	darkbn6_install();   /* (BN6's own DarkChips' uses: docs/game/meta/) */
	lib_battle_install();   /* (a liberation's battle on BN6's loop: liberation_battle.h) */
	battle_spare_install();   /* (ProtoMan's netbattle, never MegaMan's last: battle_spare.h) */
}

void emu_battle_force(const Encounter *e) {
	emu_encounter_set(e);
	forcing = true;
}

void emu_battle_force_record(uint32_t settings) {
	record = settings;
	forcing = true;
}

void emu_battle_release(void) { forcing = false; }

bool emu_battle_forcing(void) { return forcing; }

void emu_encounters_hold(bool hold) { quiet = hold; }

void emu_encounters_offer(bool on) { offering = on; }

bool emu_encounters_offering(void) { return offering; }

bool emu_encounter_held(void) { return crew_held; }

void emu_encounter_go(void) {
	if (!crew_held) return;
	crew_held = false;
	forcing = true;
}

void emu_encounter_drop(void) { crew_held = false; }

void emu_encounter_roll_next(void) { roll_next = true; }

/* A battle's options: a random battle's, which MegaMan may run from unless
 * it is held (BN6's story bosses hold him, its roaming SP Navis do not). A
 * Navi makes it a boss's, as in BN6: its busting level then goes by a
 * boss's times, 30, 40 and 50 seconds, not a virus battle's 5, 12 and 36,
 * by which a guardian beaten cleanly in 20 was a 7 (docs/rom/battle.md, The
 * busting level) */
static uint32_t record_options(const Encounter *e) {
	uint32_t options = e->held ? BN6_OPTIONS_RANDOM & ~BN6_OPTION_RUN : BN6_OPTIONS_RANDOM;
	for (int i = 0; i < e->nfoes && i < MAX_FOES; ++i)
		if (e->foes[i].kind == FOE_NAVI) options |= BN6_OPTION_BOSS;
	return options;
}

static void set_record(const Encounter *e, int backdrop) {
	uint8_t list[4 * (MAX_FOES + 1 + MAX_FIELD_OBJS) + 1], *p = list;
	int next = slot ^ 1;
	win_song_area(encounter_game);   /* (its win's songs, the layer's area's game's) */
	/* MegaMan where the battle's field has him: column 2 row 2, or beside
	 * it where that panel is a hole (he started in one) */
	*p++ = 0x00; *p++ = (uint8_t)(e->player ? e->player : 0x22); *p++ = 0; *p++ = 0;
	for (int i = 0; i < e->nfoes && i < MAX_FOES; ++i) {
		const Foe *f = &e->foes[i];
		int id = f->id;
		if (id < 0) id = enemy_id(f->kind == FOE_NAVI ? 1 : 0, f->family, f->version);
		if (id < 0) id = enemy_id(f->kind == FOE_NAVI ? 1 : 0, f->family, 0);
		if (id < 0) continue;
		*p++ = 0x11;
		*p++ = (uint8_t)((f->row + 1) << 4 | (f->col + 1));
		*p++ = (uint8_t)id;
		*p++ = (uint8_t)(id >> 8);
	}
	/* the field's objects as the area's battle has them (rocks, cubes,
	 * statues); a Mystery Data takes this record's reward row (its byte
	 * the row, the tier, over 0x0F: the spawn keeps it where that byte
	 * beats RNG % 15, so always), its rewards rolled into the row in the
	 * core's copy: one of them is the battle's second reward where it is
	 * still there at the end (bn6f sub_80DA9FE, sub_80AA8E0) */
	bool gem = false;
	for (int i = 0; i < e->nobj && i < MAX_FIELD_OBJS; ++i) {
		int arg = e->obj[i].arg;
		if (e->obj[i].kind >> 4 == FIELD_GEM) {
			if (gem) continue;
			arg = next << 4 | 0x0F;
			gem = true;
		}
		*p++ = (uint8_t)e->obj[i].kind;
		*p++ = (uint8_t)e->obj[i].panel;
		*p++ = (uint8_t)arg;
		*p++ = (uint8_t)(arg >> 8);
	}
	if (gem && R.layout->battle_gem_rewards) {
		/* (its own finds where its game's record names them: another game's
		 * battle, xbattles.c; else the run's, each of four twice) */
		uint16_t r[8];
		if (e->gem_own) memcpy(r, e->gem_row, sizeof r);
		else {
			loot_gem_rewards(run.depth, r);
			for (int k = 7; k >= 0; --k) r[k] = r[k / 2];
		}
		uint8_t row[16];
		for (int k = 0; k < 8; ++k) { row[2 * k] = (uint8_t)r[k]; row[2 * k + 1] = (uint8_t)(r[k] >> 8); }
		emu_write(0x08000000u + R.layout->battle_gem_rewards + (uint32_t)next * 16, row, sizeof row);
	}
	*p++ = 0xF0;
	boss_record[next] = e->boss;
	pays_record[next] = loot_paying_id(e);
	slot = next;
	uint32_t settings = settings_of(slot);
	emu_write(settings + 0x20, list, (size_t)(p - list));
	/* (the room of BN4's Navis' battle sprites holding the one this record names, before BN6 sets him up: xnavi_bn4_room.h) */
	xnavi_bn4_room_for(list, (size_t)(p - list));
	/* the values of a Central Area random battle, with the formation's
	 * battlefield, the area's background and the virus or boss theme */
	int bg = biome_bg(e->biome);   /* (rolled either way) */
	if (e->backdrop_set) bg = e->backdrop;
	if (backdrop >= 0) bg = backdrop;
	/* (a super boss's: the map's own background and BN6's music for him,
	 * as his story record has them, docs/game/bosses/) */
	if (e->map_backdrop) bg = BG_MAP_OWN;
	int song = record_song(e->song ? e->song : encounter_song[e->boss], e->boss);
	/* (byte 1 is what BN6's escape roll weighs MegaMan's max HP against,
	 * bn6f sub_8026F1A: where (max HP + 4) / 5 is more the escape is sure,
	 * so 0 lets him leave at the first try) */
	uint8_t s[16] = { (uint8_t)e->field, (uint8_t)(e->leave ? 0 : BN6_ESCAPE_WEIGHT), (uint8_t)song, 0x00, (uint8_t)bg, 0x00, (uint8_t)(e->sides ? e->sides : BN6_SIDES_PLAIN), 0x00 };
	put32(s + BN6_SETTINGS_OPTIONS, record_options(e));
	put32(s + 12, settings + 0x20);
	emu_write(settings, s, sizeof s);
	record = settings;
}

void emu_encounter_set(const Encounter *e) { set_record(e, encounter_backdrop); }

void emu_battle_force_venue(const Encounter *e, int bg) {
	set_record(e, bg);
	forcing = true;
}

int emu_encounter_slot(void) { return slot; }

int emu_encounter_record(uint32_t settings) {
	return settings == settings_of(0) ? 0 : settings == settings_of(1) ? 1 : -1;
}

uint32_t emu_battle_souls(void) { return soulunite_ready() ? emu_read32(BN6_SOULS + BN6_SOUL_USED) : 0; }

void emu_encounter_started(uint32_t settings) {
	int s = emu_encounter_record(settings);
	boss_on = s >= 0 && boss_record[s];
	pays_on = s >= 0 ? pays_record[s] : 0;
	/* (the run's Souls for UNITE, where the Souls stand in BN6's engine:
	 * soulunite.h, BN5's twelve, Team ProtoMan's among them, and BN4's
	 * beside them; none in a liberation's teammate's battle, MegaMan in his
	 * Soul already: liberation_battle.h) */
	soulunite_held(lib_battle_soul_armed() ? 0 : soulunite_mask_bn5(souls_held_bn5()) | soulunite_bn4_bits(souls_held_bn4()));
	souls_battle_begins();
}

/* A guardian's chip entry pays the economy plan's share of a tier-2 chip. */
static int encounter_boss_zenny(void) { return loot_guardian_zenny(run.depth); }

static uint16_t boss_zenny(void) { return (uint16_t)(1 << 14 | encounter_boss_zenny()); }

/* One enemy's reward row in the folder's codes, half the time (docs/
 * docs/game/meta/). BN6 picks the reward as the battle ends: one of the enemies
 * spawned, then one of its row's 20 entries by the busting level, a coin
 * and MegaMan's HP; a chip entry has bits 14-15 clear, the id in 0-8 and
 * the code in 9-13. The coin picks between the two entries of a pair: the
 * second of each, rewritten from the row's own in the core's copy (the
 * player's ROM's, or a moved family's as its install wrote it: data.h's
 * enemy_drop), comes in one of the folder's codes where the chip does, so
 * a chip reward leans half the time, as Mystery Data's, by the plan's
 * share of leaned finds (economy.h: none on the first act), decided by a
 * hash of the layer, the enemy and the entry; a Navi's chip, in
 * either entry, in its * off the folder's codes, and in his own guardian's
 * battle zenny (boss_on); with the All * helper every chip in *. The row
 * written is the one the results read, in BN6's rows or their grown copy
 * once other games' families are installed (xvirus.h). (From a hook: the
 * rows and the run's codes are only read, loot_fit_code rolls nothing
 * when always, and the plan's share takes a hash, not a draw.) */
static void lean_row(int id) {
	uint32_t row = id > 0 ? xvirus_drop_row(id) : 0;
	if (!row) return;
	for (uint32_t k = 0; k < 20; ++k) {
		uint16_t v = enemy_drop(id, (int)k);
		/* (a guardian with no row in his own game, DarkMegaMan, pays as the others do) */
		if (boss_on && v == REWARD_NONE) hook_write16(row + 2 * k, boss_zenny());
		if (!reward_is_chip(v)) continue;
		int chip = (int)reward_chip_id(v), code = (int)reward_chip_code(v);
		bool navi = chip_family(chip) == CHIP_FAMILY_NAVI || xguardian_navi_chip(chip);   /* (BN5's Navi chips by the registry: their families BN5's) */
		if (boss_on && navi) {
			hook_write16(row + 2 * k, boss_zenny());
			continue;
		}
		char c = code >= 26 || run_all_star() ? '*' : (char)('A' + code);   /* (every chip in * with All *) */
		if ((k & 1) && econ_keep_by(ECON_LEVER_LEAN, run.depth, run.layer_seed ^ (uint32_t)id * 2654435761u ^ k * 40503u))
			c = loot_fit_code(chip, c, true);
		/* (a Navi's chip in its * where the folder holds not its letter,
		 * as his Guardian Data gives it, from both entries of a pair: a
		 * Blade folder's guardian dropped ChrgeMan C, and with the second
		 * entry alone, SpoutMan A) */
		bool held = false;
		for (int h = 0; h < 3 && run.codes[h]; ++h) held |= c == 'A' + run.codes[h] - 1;
		if (!held && c != '*' && navi) {
			ChipInfo ci;
			chip_info(chip, &ci);
			if (memchr(ci.codes, '*', (size_t)ci.ncodes)) c = '*';
		}
		hook_write16(row + 2 * k, reward_chip((unsigned)chip, (unsigned)(c == '*' ? 26 : c - 'A')));
	}
}

/* The reward pick, as a battle ends (bn6f sub_80AA910, the rows' one
 * reader): the rows of the enemies it picks from, leaned just before. */
static bool unpaid;   /* the battle watched pays nothing (emu_battle_unpaid) */

static HookAct picking(HookRegs *r, void *user) {
	(void)user;
	/* (a battle that pays nothing: the pick answered at its first instruction with no entry of any row, as a row's
	 * empty entry is, so BN6's results screen has nothing to show or give) */
	if (unpaid) {
		r->r[0] = REWARD_NONE;
		return HOOK_RETURN;
	}
	/* (a group's battle: the pick handed its paying enemy alone, where it is among those spawned: the list from it, one
	 * long; nothing of the battle's state written) */
	for (uint32_t i = 0; pays_on && i < r->r[1] && i < 8; ++i)
		if (hook_read16(r->r[0] + 2 * i) == pays_on) {
			r->r[0] += 2 * i;
			r->r[1] = 1;
			break;
		}
	for (uint32_t i = 0; i < r->r[1] && i < 8; ++i) lean_row(hook_read16(r->r[0] + 2 * i));
	return HOOK_CONTINUE;
}

/* A watched battle (the duel's): MegaMan's hits, and the HP the first
 * enemy spawns with at most, which the spawn's hook clears once used; and
 * a guardian's HP raised, from his own to the clock's */
static int cap, hp_from, hp_to;

/* MegaMan's object: the first of the battle's objects in play on his side */
static uint32_t megaman_object(void) {
	for (uint32_t k = 0; k < BN6_T1_COUNT; ++k) {
		uint32_t o = BN6_T1_OBJECTS + k * BN6_T1_SIZE;
		if ((hook_read8(o + BN6_T1_IN_PLAY) & 1) && hook_read8(o + BN6_T1_ALLIANCE) == 0) return o;
	}
	return 0;
}

/* Every HP loss can trigger a rescue. Only the player's hit damage call
 * counts for ProtoMan. NaviCust drain and poison use other calls to the
 * same routine, even when they take HP on the same frame as a hit. */
static HookAct hurt(HookRegs *r, void *user) {
	(void)user;
	uint32_t hp = r->r[0] ? hook_read16(r->r[5] + BN6_T1_HP) : 0;
	if (!hp || r->r[5] != megaman_object()) return HOOK_CONTINUE;
	r->r[0] = battle_spare_blow(r->r[0], hp);
	if ((r->lr & ~1u) == BN6_PLAYER_HIT_RETURN) hook_post(r, EV_MEGAMAN_HIT);
	return HOOK_CONTINUE;
}

/* An enemy's spawn, as it is given its HP and MaxHP (r2): the first
 * enemy's at most the cap; the guardian's, his own HP, raised */
static HookAct spawned(HookRegs *r, void *user) {
	(void)user;
	if (hook_read8(r->r[5] + BN6_T1_ALLIANCE) != 1) return HOOK_CONTINUE;
	if (cap) {
		if (r->r[2] > (uint32_t)cap) r->r[2] = (uint32_t)cap;
		cap = 0;
	}
	if (hp_from && r->r[2] == (uint32_t)hp_from) {
		r->r[2] = (uint32_t)hp_to;
		hp_from = 0;
	}
	return HOOK_CONTINUE;
}

void emu_battle_watch(int hp_cap, bool spare) {
	battle_spare_arm(spare);
	emu_hook(BN6_SUBTRACT_HP, hurt, NULL);
	if (hp_cap > 0) emu_hook(BN6_SPAWN_HP, spawned, NULL);
	cap = hp_cap > 0 ? hp_cap : 0;
}

bool emu_battle_unwatch(void) {
	emu_unhook(BN6_SUBTRACT_HP);
	emu_unhook(BN6_SPAWN_HP);
	bool spared = battle_spare_down();
	battle_spare_arm(false);
	cap = hp_from = 0;
	unpaid = false;
	return spared;
}

void emu_battle_unpaid(void) { unpaid = true; }

void emu_battle_hp(int from, int to) {
	if (from <= 0 || to <= 0 || to == from) return;
	emu_hook(BN6_SPAWN_HP, spawned, NULL);
	hp_from = from;
	hp_to = to;
}
