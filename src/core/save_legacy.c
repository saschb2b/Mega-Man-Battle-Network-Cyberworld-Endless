/* Saves from earlier versions. The first run format ("CWE1") kept the pure-C
 * engine's MegaMan (HP, folder, perks) beside the run; only the run's own
 * fields carry over, since the game's state holds MegaMan. The second
 * ("CWE2") had guardians for eight areas, the third ("CWE3") for sixteen;
 * the areas added since get theirs drawn from the run's seed. The fifth,
 * sixth, seventh, eighth and ninth ("CWE5" to "CWE9") are the current
 * run without the fields added at its end since; so are "CWEA" to "CWED",
 * before MegaMan's form: their runs end as the mix, every system at once,
 * as they were played. */
#include <stdio.h>

#include "compat.h"
#include <string.h>

#include "game.h"
#include "run.h"
#include "save_blob.h"
#include "save_format.h"
#include "save_queue.h"

#define RUN_MAGIC_V1 0x43574531u /* "CWE1" */
#define RUN_MAGIC_V2 0x43574532u /* "CWE2" */
#define RUN_MAGIC_V3 0x43574533u /* "CWE3" */
#define RUN_MAGIC_V5 0x43574535u /* "CWE5" */
#define RUN_MAGIC_V6 0x43574536u /* "CWE6" */
#define RUN_MAGIC_V7 0x43574537u /* "CWE7" */
#define RUN_MAGIC_V8 0x43574538u /* "CWE8" */
#define RUN_MAGIC_V9 0x43574539u /* "CWE9" */
#define RUN_MAGIC_VA 0x43574541u /* "CWEA" */

typedef struct {
	bool active;
	uint32_t seed;
	int depth;
	int biome;
	int side_kind;
	uint32_t layer_seed;
	uint8_t biome_order[6];
	uint8_t boss_order[16];
	int bosses_beaten;
	int viruses_deleted;
	int fragments;
	bool secret_cleared;
} RunV3;

typedef struct {
	bool active;
	uint32_t seed;
	int depth;
	int biome;
	int side_kind;
	uint32_t layer_seed;
	uint8_t biome_order[6];
	uint8_t boss_order[8];
	int bosses_beaten;
	int viruses_deleted;
	int fragments;
	bool secret_cleared;
} RunV2;

typedef struct {
	bool active;
	uint32_t seed;
	int hp, max_hp;
	int zenny, bugfrags;
	int atk, rapid, charge;
	int custom_size;
	struct { uint16_t id; char code; } folder[30];
	int folder_n;
	uint32_t perks;
	uint32_t crosses;
	int depth;
	int biome;
	int bosses_beaten;
	int viruses_deleted;
	uint32_t frames;
	int score;
	bool beast_out;
	uint8_t biome_order[6];
	uint8_t boss_order[8];
	int fragments;
	int unlockers;
	int side_kind;
	uint32_t layer_seed;
	bool secret_cleared;
	uint64_t layer_used;
	bool layer_boss_beaten;
} RunV1;

/* (no Cross brought, and the folder's codes and the board's programs read
 * again as the next layer is made) */
static bool load_v5(void) {
	Run v;
	if (!save_read_blob_upto("run.sav", RUN_MAGIC_V5, &v, sizeof v) || !v.active) return false;
	v.cross = 0;
	memset(v.codes, 0, sizeof v.codes);
	memset(v.programs, 0, sizeof v.programs);
	v.clock = v.back_spent = 0;
	v.home_depth = 0;
	memset(&v.job, 0, sizeof v.job);
	run = v;
	return true;
}

static bool load_v6(void) {
	Run v;
	if (!save_read_blob_upto("run.sav", RUN_MAGIC_V6, &v, sizeof v) || !v.active) return false;
	memset(v.programs, 0, sizeof v.programs);
	v.clock = v.back_spent = 0;
	v.home_depth = 0;
	memset(&v.job, 0, sizeof v.job);
	run = v;
	return true;
}

/* (the Net's clock at none, and no trip back) */
static bool load_v7(void) {
	Run v;
	if (!save_read_blob_upto("run.sav", RUN_MAGIC_V7, &v, sizeof v) || !v.active) return false;
	v.clock = v.back_spent = 0;
	v.home_depth = 0;
	memset(&v.job, 0, sizeof v.job);
	run = v;
	return true;
}

/* (no request taken) */
static bool load_v8(void) {
	Run v;
	if (!save_read_blob_upto("run.sav", RUN_MAGIC_V8, &v, sizeof v) || !v.active) return false;
	memset(&v.job, 0, sizeof v.job);
	run = v;
	return true;
}

/* (no special route kept: its bytes were the struct's padding) */
static bool load_v9(void) {
	Run v;
	if (!save_read_blob_upto("run.sav", RUN_MAGIC_V9, &v, sizeof v) || !v.active) return false;
	v.route_found = v.route_way = 0;
	v.extras_off = 0;
	run = v;
	return true;
}

/* (a Run as it lies today under `magic`, the form's fields after it read
 * as 0, the mix: "CWEA" every extra on, as runs were; "CWEB" and "CWEC"
 * their state's folders nine-bit, "CWED" ten, save_format.h) */
static bool nine;

static bool load_today(uint32_t magic, bool extras_on) {
	Run v;
	if (!save_read_blob_upto("run.sav", magic, &v, sizeof v) || !v.active) return false;
	if (extras_on) v.extras_off = 0;
	run = v;
	nine = magic != RUN_MAGIC_TEN;
	return true;
}

bool legacy_run_nine(void) { return nine; }

static void old_route(uint32_t seed, int depth, int biome, int side, uint32_t layer_seed, const uint8_t *biomes) {
	uint32_t keep = rng_state();
	run_new(seed);   /* the new areas' guardians */
	rng_restore(keep);
	run.depth = depth;
	run.biome = biome;
	run.side_kind = side;
	run.layer_seed = layer_seed;
	memcpy(run.biome_order, biomes, sizeof run.biome_order);
}

/* Only the guardians this format held replace run_new's generated ones:
 * CWE2 held eight, CWE3 sixteen. The records' byte layouts stay unchanged. */
static void old_progress(const uint8_t *bosses, size_t count, int beaten, int deleted, int fragments, bool secret) {
	memcpy(run.boss_order, bosses, count);
	run.bosses_beaten = beaten;
	run.viruses_deleted = deleted;
	run.fragments = fragments;
	run.secret_cleared = secret;
}

static bool load_v3(void) {
	RunV3 v;
	if (!save_read_blob("run.sav", RUN_MAGIC_V3, &v, sizeof v) || !v.active) return false;
	old_route(v.seed, v.depth, v.biome, v.side_kind, v.layer_seed, v.biome_order);
	old_progress(v.boss_order, sizeof v.boss_order, v.bosses_beaten, v.viruses_deleted, v.fragments, v.secret_cleared);
	return true;
}

static bool load_v2(void) {
	RunV2 v;
	if (!save_read_blob("run.sav", RUN_MAGIC_V2, &v, sizeof v) || !v.active) return false;
	old_route(v.seed, v.depth, v.biome, v.side_kind, v.layer_seed, v.biome_order);
	old_progress(v.boss_order, sizeof v.boss_order, v.bosses_beaten, v.viruses_deleted, v.fragments, v.secret_cleared);
	return true;
}

static bool load_older(void) {
	nine = true;
	if (load_today(RUN_MAGIC_TEN, false) || load_today(RUN_MAGIC_NINE_STOP, false) || load_today(RUN_MAGIC_NINE, false) ||
	    load_today(RUN_MAGIC_VA, true) || load_v9() || load_v8() || load_v7() || load_v6() || load_v5() || load_v3() || load_v2()) return true;
	RunV1 v;
	if (!save_read_blob("run.sav", RUN_MAGIC_V1, &v, sizeof v) || !v.active) return false;
	memset(&run, 0, sizeof run);
	run.active = true;
	run.seed = v.seed;
	run.depth = v.depth;
	run.biome = v.biome;
	run.side_kind = v.side_kind;
	run.layer_seed = v.layer_seed;
	memcpy(run.biome_order, v.biome_order, sizeof run.biome_order);
	memcpy(run.boss_order, v.boss_order, sizeof run.boss_order);
	run.bosses_beaten = v.bosses_beaten;
	run.viruses_deleted = v.viruses_deleted;
	run.fragments = v.fragments;
	run.secret_cleared = v.secret_cleared;
	return true;
}

bool legacy_load_run(void) {
	if (!load_older()) return false;
	/* (every format before "CWEE" played every system at once: the mix,
	 * to the run's end, whatever run_new set in old_route) */
	run.form = RUN_FORM_MIX;
	run.soul_start = 0;
	run.cross_active = run.cross_held = run.cross_layer = 0;
	run.soul_turns = 0;
	run.dark_taken = 0;
	return true;
}

/* The game's state for the run's checkpoint lived beside the game. */
void legacy_move_state(void) {
	char old[600], cur[600];
	save_queue_wait();
	snprintf(old, sizeof old, "%s/run.state", g_data_dir);
	save_path(cur, sizeof cur, "run.state");
	FILE *f = fopen(cur, "rb");
	if (f) { fclose(f); return; }
	if (!(f = fopen(old, "rb"))) return;
	fclose(f);
	char dir[600];
	snprintf(dir, sizeof dir, "%s/savedata", g_data_dir);
	cw_mkdir(dir);
	cw_rename(old, cur);
}
