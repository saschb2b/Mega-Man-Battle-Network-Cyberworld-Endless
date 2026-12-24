/* One line per battle and one per finished run, appended to runlog.txt
 * beside the saves; past 512 KB the log moves to runlog.old. */
#include "runlog.h"

#include "chip_entry.h"

#include <stdio.h>
#include <string.h>

#include "achievements.h"
#include "analytics.h"
#include "bn6.h"
#include "chip_pool.h"
#include "compat.h"
#include "data.h"
#include "economy.h"
#include "emu.h"
#include "game.h"
#include "guardians.h"
#include "loot.h"
#include "net.h"
#include "pacing.h"
#include "platform.h"
#include "run.h"
#include "save_blob.h"

#define LOG_LIMIT (512 * 1024)

static struct {
	bool open;
	char line[320];
	int len;
	int guardian;    /* the open battle's guardian (navi), 0 none */
	bool duel;       /* ... or ProtoMan's duel */
} L;

static int megaman_hp(void) { return emu_read16(BN6_NAVI_HP); }
static int megaman_max(void) { return emu_read16(BN6_NAVI_MAX_HP); }

static void append(const char *line) {
	char path[600], old[600];
	snprintf(path, sizeof path, "%s/runlog.txt", g_data_dir);
	FILE *f = fopen(path, "a");
	if (!f) return;
	fprintf(f, "%s\n", line);
	long size = ftell(f);
	fclose(f);
	platform_persist();
	if (size > LOG_LIMIT) {
		snprintf(old, sizeof old, "%s/runlog.old", g_data_dir);
		remove(old);
		cw_rename(path, old);
	}
}

static void act_battle_start(const Encounter *e, const char *kind);

void runlog_battle_start(const Encounter *e, const char *kind) {
	/* (the zenny and BugFrags on hand: the economy's course over a run,
	 * docs/game/economy/) */
	int n = snprintf(L.line, sizeof L.line, "seed %08x depth %d area %d %s hp %d/%d z %u bf %u", (unsigned)run.seed, run.depth,
		run.biome, kind, megaman_hp(), megaman_max(), (unsigned)emu_read32(BN6_ZENNY), (unsigned)emu_read32(BN6_BUGFRAGS));
	L.guardian = 0;
	L.duel = !strcmp(kind, "duel");
	act_battle_start(e, kind);
	/* (an older net's record fought in BN6's engine: "x" and its address
	 * there, docs/multirom/; an act's beat: its signature's first foe "+") */
	if (e && e->xrecord) n += snprintf(L.line + n, sizeof L.line - (size_t)n, " x%07X", (unsigned)(e->xrecord & 0xFFFFFFFu));
	int total = 0;
	for (int i = 0; e && i < e->nfoes && n < (int)sizeof L.line - 16; ++i) {
		const Foe *f = &e->foes[i];
		int hp, dmg;
		if (f->kind == FOE_ROCK || !enemy_stats(f->id, &hp, &dmg)) continue;
		total += hp;
		n += snprintf(L.line + n, sizeof L.line - (size_t)n, " %s%c%d.%d", e->signature == i + 1 ? "+" : "", f->kind == FOE_NAVI ? 'n' : 'v', f->family,
			f->version);
	}
	if (e && n < (int)sizeof L.line - 16) n += snprintf(L.line + n, sizeof L.line - (size_t)n, " foehp %d", total);
	L.len = n < (int)sizeof L.line ? n : (int)sizeof L.line - 1;
	L.open = true;
}

void runlog_guardian_start(int navi, const Encounter *e, int hp) {
	runlog_battle_start(NULL, "guardian");
	L.guardian = navi;
	/* (his number here, and his foe as the engine has it: BN5's by its
	 * family moved in, docs/multirom/) */
	if (e && e->nfoes > 0)
		L.len += snprintf(L.line + L.len, sizeof L.line - (size_t)L.len, " g%d n%d.%d foehp %d", navi, e->foes[0].family, e->foes[0].version, hp);
	if (L.len >= (int)sizeof L.line) L.len = (int)sizeof L.line - 1;
}

void runlog_battle_souls(uint32_t used) {
	/* (each Soul by BN5's number, Team Colonel's 7-12; "c" its Chaos Unison) */
	for (int n = 7; L.open && n <= 12 && L.len < (int)sizeof L.line - 12; ++n)
		if (used >> n & 1)
			L.len += snprintf(L.line + L.len, sizeof L.line - (size_t)L.len, " unite %d%s", n, used >> (16 + n) & 1 ? "c" : "");
}

/* (a guardian's battle over, won, left or MegaMan deleted: the statistics'
 * event, MegaMan's HP as the battle left it) */
static void guardian_over(int result, int frames) {
	if (L.guardian) analytics_guardian(L.guardian, result, megaman_hp(), megaman_max(), frames);
}

#define TALLY_MAGIC 0x43544C37u   /* "CTL7" (CTL6's, without the tournaments won, begin anew): run.tally, the run's economy's counts, its choices and its act's battles (an older
                                   * one's, without the last, begin anew) */
static AnalyticsEconomy T;

void runlog_tally_begin(uint32_t seed) {
	memset(&T, 0, sizeof T);
	T.seed = seed;
	T.act.act = -1;
}

/* ---- an act's random battles (analytics.h's AnalyticsAct): the area's own
 * and the encounter groups' apart, counted on the main path's layers and
 * sent as the act ends ---- */

/* the battle being fought: which of the two it counts as (NULL: neither,
 * a guardian's, a duel's, a side layer's), and MegaMan's HP as it began */
static AnalyticsBattles *counted;
static int counted_hp;

/* (the act of the layer MegaMan stands on; a new one's counts begun, whole
 * where they begin with its first layer) */
static AnalyticsAct *act_now(void) {
	int act = pacing_loop(run.depth) * 7 + pacing_act(run.depth);
	if (T.seed != run.seed) runlog_tally_begin(run.seed);
	if (T.act.act != act) {
		memset(&T.act, 0, sizeof T.act);
		T.act.act = (int16_t)act;
		T.act.whole = layer_in_act(run.depth) == 0;
	}
	return &T.act;
}

/* (whether a battle of this kind is one of the layer's own: its random
 * ones, and those a HeelNavi of its area's game begins in their place) */
static bool act_own(const char *kind) {
	static const char *const own[] = { "battle", "challenge", "floor", "lookout", "patrol", "ambush" };
	for (unsigned i = 0; i < sizeof own / sizeof *own; ++i)
		if (!strcmp(kind, own[i])) return true;
	return false;
}

static void act_battle_start(const Encounter *e, const char *kind) {
	counted = NULL;
	if (!e || run.side_kind != LAYER_NORMAL || !act_own(kind)) return;
	AnalyticsAct *a = act_now();
	counted = e->group ? &a->group : &a->own;
	counted_hp = megaman_hp();
	++counted->fought;
	if (e->group && e->group <= 16) a->templates |= (uint16_t)(1u << (e->group - 1));
	if (!e->arc_beat) return;
	a->beats |= (uint8_t)(1u << (e->arc_beat - 1));
	a->signature = e->signature ? (int16_t)e->foes[e->signature - 1].family : 0;
	a->home = loot_arc_home(run.depth, run.biome);
}

/* (the battle over: won, left, or MegaMan deleted in it, neither) */
static void act_battle_end(bool won, bool left, int level) {
	if (!counted) return;
	int max = megaman_max(), lost = counted_hp - (won || left ? megaman_hp() : 0);
	counted->won += won;
	counted->left += left;
	if (won) counted->bust += (uint16_t)level;
	if (max > 0 && lost > 0) counted->hp_lost += (uint32_t)(lost * 100 / max);
	counted = NULL;
}

/* (the act's counts sent, and done with: its last layer left, or the run
 * over in it) */
static void act_over(bool cleared) {
	if (T.seed != run.seed || T.act.act < 0) return;
	analytics_act(&T.act, cleared);
	T.act.act = -1;
}

/* (the counts of this run: begun again where they were another's) */
static AnalyticsEconomy *tally(bool *act1) {
	if (T.seed != run.seed) runlog_tally_begin(run.seed);
	*act1 = pacing_act(run.depth) == 0 && pacing_loop(run.depth) == 0;
	return &T;
}

void runlog_tally_save(void) { save_write_blob("run.tally", TALLY_MAGIC, &T, sizeof T); }

void runlog_tally_load(uint32_t seed) {
	/* (none, a run saved before its counts: from here on) */
	if (!save_read_blob("run.tally", TALLY_MAGIC, &T, sizeof T) || T.seed != seed) runlog_tally_begin(seed);
}

void runlog_md_opened(uint32_t find) {
	bool act1;
	AnalyticsEconomy *e = tally(&act1);
	int kind = (int)(find >> 16), value = (int)(find & 0xFFFF);
	analytics_count_md(e, act1);
	if (kind == 1) analytics_count_chip(e, econ_chip_good(chip_pool_tier((int)((unsigned)value & CHIP_ID_MASK))), act1);
	else if (kind == 3) analytics_count_zenny(e, value, act1);
}

void runlog_choice(int choice) {
	bool act1;
	analytics_count_choice(tally(&act1), choice);
	/* Local choices are observed even with anonymous statistics off. */
	switch (choice) {
	case CHOICE_ORDER: achievement_earn(AC_ORDER); break;
	case CHOICE_DUEL_WON: achievement_earn(AC_DUEL); break;
	case CHOICE_NETBATTLE_WON: achievement_earn(AC_PROTO); break;
	case CHOICE_BATTLER_CASH: achievement_earn(AC_POT); break;
	case CHOICE_LAB: achievement_earn(AC_LAB); break;
	case CHOICE_TOURNEY_WON: achievement_earn(AC_CUP); break;
	}
}

void runlog_walked(void) {
	bool act1;
	++tally(&act1)->map_frames;
}

void runlog_fought(void) {
	bool act1;
	++tally(&act1)->battle_frames;
}

void runlog_folder(uint32_t hash) {
	bool act1;
	AnalyticsEconomy *e = tally(&act1);
	if (e->folder && e->folder != hash) analytics_count_choice(e, CHOICE_FOLDER_EDIT);
	e->folder = hash;
}

void runlog_layer_entered(uint32_t key, bool dark, int side) {
	bool act1;
	AnalyticsEconomy *e = tally(&act1);
	if (e->entered == key) return;
	e->entered = key;
	if (side == LAYER_UNDERNET) achievement_earn(AC_UNDER);
	if (side == LAYER_GLITCH) achievement_earn(AC_GLITCH);
	if (run.mode == RUN_ENDLESS && !run.home_depth) {
		if (run.depth >= 13) achievement_earn(AC_DEEP);
		if (run.depth > CYCLE_LAYERS) achievement_earn(AC_CYCLE);
		if (run.depth > 2 * CYCLE_LAYERS) achievement_earn(AC_TWICE);
	}
	if (dark) analytics_count_choice(e, CHOICE_DARK_LAYER);
	if (side == LAYER_UNDERNET) analytics_count_choice(e, CHOICE_UNDERNET);
	if (side == LAYER_GLITCH) analytics_count_choice(e, CHOICE_GLITCH);
}

void runlog_fork_shown(uint32_t key) {
	bool act1;
	AnalyticsEconomy *e = tally(&act1);
	if (e->forked == key) return;
	e->forked = key;
	analytics_count_choice(e, CHOICE_FORK);
}

/* (a won battle's reward, BN6's word, into the run's economy's counts:
 * a chip and whether it is good, or zenny; a guardian's Guardian Data
 * gives his Navi chip besides, a Mega, good) */
static void count_reward(bool guardian) {
	bool act1;
	AnalyticsEconomy *e = tally(&act1);
	uint16_t r = emu_read16(BN6_BATTLE_REWARD);
	if (reward_is_chip(r)) analytics_count_chip(e, econ_chip_good(chip_pool_tier((int)reward_chip_id(r))), act1);
	else if (r != REWARD_NONE && reward_kind(r) == REWARD_ZENNY) analytics_count_zenny(e, (int)reward_amount(r), act1);
	if (guardian) analytics_count_chip(e, true, act1);
}

void runlog_battle_end(bool won, int frames, int level) {
	if (!L.open) return;
	if (won) count_reward(L.guardian != 0);
	act_battle_end(won, !won, level);
	L.open = false;
	/* (a win's busting level and the reward it picked, BN6's encoding:
	 * the battle drops in docs/game/economy/) */
	if (won)
		snprintf(L.line + L.len, sizeof L.line - (size_t)L.len, " -> won hp %d bust %d reward %04x", megaman_hp(), level, emu_read16(BN6_BATTLE_REWARD));
	else snprintf(L.line + L.len, sizeof L.line - (size_t)L.len, " -> left hp %d", megaman_hp());
	append(L.line);
	guardian_over(won ? ANALYTICS_WON : ANALYTICS_LEFT, frames);
}

void runlog_layer_left(int battles, int guardian) {
	static const char *kind[] = { "layer", "undernet", "secret", "back" };
	char line[120];
	int n = snprintf(line, sizeof line, "seed %08x depth %d area %d act %d %s%s left battles %d", (unsigned)run.seed, run.depth, run.biome,
		pacing_act(run.depth) + 1, kind[run.side_kind & 3], layer.dark ? " dark" : "", battles);
	if (guardian && n < (int)sizeof line) snprintf(line + n, sizeof line - (size_t)n, " guardian g%d", guardian);
	else if (layer.game.kind && n < (int)sizeof line) snprintf(line + n, sizeof line - (size_t)n, " %s", layer_game_name(layer.game.kind));
	append(line);
	/* (the act's last layer of the main path: its battles' counts sent) */
	if (run.side_kind == LAYER_NORMAL && (layer_in_act(run.depth) == 2 || pacing_act(run.depth) == 6)) act_over(true);
}

void runlog_ride(int faces) {
	char line[60];
	snprintf(line, sizeof line, "seed %08x depth %d train %s faces %d", (unsigned)run.seed, run.depth, faces ? "arrived" : "threw off", faces);
	append(line);
}

void runlog_run_end(bool won) {
	/* (who deleted MegaMan, for the statistics: the battle he was in) */
	const char *by = !L.open ? "viruses" : L.guardian ? guardian(L.guardian)->name : L.duel ? "ProtoMan" : "viruses";
	if (L.open) {
		L.open = false;
		snprintf(L.line + L.len, sizeof L.line - (size_t)L.len, " -> deleted");
		append(L.line);
		if (!won) guardian_over(ANALYTICS_LOST, 0);
		act_battle_end(false, false, 0);
	}
	act_over(won);
	char line[320];   /* (the choices' line, its counts at their widest, is 273) */
	bool act1;
	const AnalyticsEconomy *e = tally(&act1);
	snprintf(line, sizeof line, "seed %08x run %s at depth %d area %d viruses %d navis %d chips %d good %d md %d zenny %u (act 1: %d %d %d %u)",
		(unsigned)run.seed, won ? "won" : "over", run.depth, run.biome, run.viruses_deleted, run.bosses_beaten, e->chips, e->good, e->md,
		(unsigned)e->zenny, e->chips1, e->good1, e->md1, (unsigned)e->zenny1);
	append(line);
	/* (and what it chose: docs/game/core-loop.md, Phase 0) */
	const uint16_t *c = e->choice;
	snprintf(line, sizeof line, "seed %08x choices trips %d jobs %d kept %d vows %d orders %d skips %d undernet %d dark %d duels %d/%d netbattles %d/%d edits %d battlers %d/%d/%d tourneys %d/%d/%d forks %d glitch %d map %us battle %us",
		(unsigned)run.seed, run.clock, c[CHOICE_JOB], c[CHOICE_JOB_KEPT], c[CHOICE_VOW], c[CHOICE_ORDER], c[CHOICE_DRAFT_SKIP], c[CHOICE_UNDERNET],
		c[CHOICE_DARK_LAYER], c[CHOICE_DUEL_WON], c[CHOICE_DUEL], c[CHOICE_NETBATTLE_WON], c[CHOICE_NETBATTLE], c[CHOICE_FOLDER_EDIT],
		c[CHOICE_BATTLER], c[CHOICE_BATTLER_ON], c[CHOICE_BATTLER_CASH], c[CHOICE_TOURNEY_WON], c[CHOICE_TOURNEY], c[CHOICE_TOURNEY_ASKED], c[CHOICE_FORK], c[CHOICE_GLITCH],
		(unsigned)(e->map_frames / 60), (unsigned)(e->battle_frames / 60));
	append(line);
	analytics_run_end(won, by, e);
	analytics_run_choices(won, run.clock, e);
}
