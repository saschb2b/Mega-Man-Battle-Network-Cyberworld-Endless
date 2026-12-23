#include "save.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>

#include "compat.h"
#include <string.h>

#include "audio.h"
#include "backup.h"
#include "battle_data.h"
#include "game.h"
#include "loot.h"
#include "meta.h"
#include "platform.h"
#include "run.h"
#include "save_blob.h"
#include "save_format.h"
#include "save_layout.h"
#include "save_queue.h"

/* (Run is saved as it lies in memory: a change to it does not compile
 * until someone decides about the saves before it, issue #19) */
_Static_assert(sizeof(Run) == 124, "Run changed: old saves no longer read as they are; bump RUN_MAGIC (and read the "
	"previous one where it can carry over), then set this size");

Profile profile;

DuelRecord duel_record(void) {
	return (DuelRecord){ profile.duel_won, profile.duel_lost, profile.duel_last };
}

/* BN6 truncates its frame count to hundredths on the results screen. */
void duel_clock(char out[16], uint32_t frames) {
	snprintf(out, 16, "%u:%02u.%02u", frames / 3600, frames / 60 % 60, frames % 60 * 100 / 60);
}

const char *duel_next(int wins) {
	static const char *const steps[] = { "Time trial", "No-hit race", "NetBattle" };
	return steps[wins % 3];
}

/* (the week's net's slot, weekly.h: its files beside the others in
 * savedata/, each name after "weekly-", so the carrier, its staged install
 * and Undo keep one flat folder; weekly.sav, the slot's own record, is
 * the normal slot's) */
static bool slot_weekly;

void save_slot(bool weekly) {
	save_queue_wait();   /* (a write queued for the other slot, written first) */
	slot_weekly = weekly;
}

bool save_slot_weekly(void) { return slot_weekly; }

void save_path(char *out, size_t n, const char *name) {
	const char *prefix = "";
	if (slot_weekly) {
		if (strncmp(name, "weekly", 6)) prefix = "weekly-";
	} else if (run_file(name)) prefix = run_prefix(profile.personal);
	snprintf(out, n, "%s/savedata/%s%s", g_data_dir, prefix, name);
}

static uint32_t checksum(const void *p, size_t n) {
	const uint8_t *b = p;
	uint32_t h = 2166136261u;
	for (size_t i = 0; i < n; ++i) h = (h ^ b[i]) * 16777619u;
	return h;
}

/* (written beside and renamed over: a power cut never leaves a half
 * written save; by the save queue's thread where there is one, so the
 * frame only copies the bytes: true then means queued) */
bool save_write_blob(const char *name, uint32_t magic, const void *data, size_t n) {
	/* (the saves beside a missing savedata/, not put back: no fresh one
	 * over them, backup.h) */
	if (backup_blocked()) return false;
	char dir[600], file[600];
	snprintf(dir, sizeof dir, "%s/savedata", g_data_dir);
	cw_mkdir(dir);
	save_path(file, sizeof file, name);
	uint32_t hdr[3] = { magic, (uint32_t)n, checksum(data, n) };
	uint8_t *bytes = malloc(sizeof hdr + n);
	if (!bytes) return false;
	memcpy(bytes, hdr, sizeof hdr);
	memcpy(bytes + sizeof hdr, data, n);
	bool ok = save_queue_file(file, bytes, sizeof hdr + n);
	if (!ok) {
		save_queue_wait();   /* (after those queued before it) */
		ok = save_file_write(file, bytes, sizeof hdr + n);
		free(bytes);
	}
	platform_persist();
	return ok;
}

static bool read_blob(const char *name, uint32_t magic, void *data, size_t n, bool upto) {
	char file[600];
	save_queue_wait();
	save_path(file, sizeof file, name);
	FILE *f = fopen(file, "rb");
	if (!f) return false;
	uint32_t hdr[3];
	bool ok = fread(hdr, sizeof hdr, 1, f) == 1 && hdr[0] == magic && (upto ? hdr[1] > 0 && hdr[1] <= n : hdr[1] == n);
	if (ok) {
		memset(data, 0, n);
		ok = fread(data, hdr[1], 1, f) == 1 && checksum(data, hdr[1]) == hdr[2];
	}
	fclose(f);
	return ok;
}

void save_held_write(void) {
	save_queue_release();
	save_queue_wait();
	platform_persist();
}

bool save_read_blob(const char *name, uint32_t magic, void *data, size_t n) { return read_blob(name, magic, data, n, false); }
bool save_read_blob_upto(const char *name, uint32_t magic, void *data, size_t n) { return read_blob(name, magic, data, n, true); }

void save_state_path(char *out, size_t n) { save_path(out, n, "run.state"); }

/* Kept outside the profile so reading an older save needs no conversion.
 * One record per namespace, never an extra SD read during a checkpoint. */
static uint32_t played_at[PERSONAL_RUNS];

static void read_dates(uint32_t dates[PERSONAL_RUNS]) {
	if (!save_read_blob("played.sav", PLAYED_MAGIC, dates, sizeof played_at)) memset(dates, 0, sizeof played_at);
}

void save_dates_load(void) { read_dates(played_at); }

void save_date_mark(void) {
	time_t now = time(NULL);
	if (now <= 0 || (uint64_t)now > UINT32_MAX) return;
	int k = slot_weekly ? 0 : profile.personal;
	if (played_at[k] / 60 == (uint32_t)now / 60) return;
	uint32_t dates[PERSONAL_RUNS];
	memcpy(dates, played_at, sizeof dates);
	dates[k] = (uint32_t)now;
	if (save_write_blob("played.sav", PLAYED_MAGIC, dates, sizeof dates)) played_at[k] = dates[k];
}

uint32_t save_date_read(int slot, bool *file_date) {
	/* The title looks into the dive with the personal profile still loaded. */
	uint32_t stamp = played_at[slot];
	if (slot_weekly) {
		uint32_t dates[PERSONAL_RUNS];
		read_dates(dates);
		stamp = dates[0];
	}
	*file_date = false;
	if (stamp) return stamp;
	struct stat st;
	char path[600];
	save_state_path(path, sizeof path);
	if (stat(path, &st) || st.st_mtime <= 0 || (uint64_t)st.st_mtime > UINT32_MAX) return 0;
	*file_date = true;
	return (uint32_t)st.st_mtime;
}

void profile_load(void) {
	save_dates_load();
	if (!save_read_blob_upto("profile.sav", PROFILE_MAGIC, &profile, sizeof profile)) memset(&profile, 0, sizeof profile);
	/* (a profile saved before its first meetings were kept: what the old
	 * tests judged heard, once. They were a duel's record or a run past
	 * layer 1 for Chaud, a run before for the rest; a fresh profile has
	 * heard nothing) */
	if (!(profile.heard & HEARD_KEPT)) {
		if (profile.duel_won + profile.duel_lost || profile.best_depth >= 2) profile.heard |= HEARD_CHAUD;
		if (profile.runs) profile.heard |= HEARD_DEALER | HEARD_FIRST_DIVE;
		profile.heard |= HEARD_KEPT;
	}
	/* (the shelf's bytes held the virus families battled before: nothing
	 * heard, the floor's count not begun) */
	if (profile.shelf.kept != SHELF_KEPT) profile.shelf = (FolderShelf){ .kept = SHELF_KEPT };
	if (profile.personal >= PERSONAL_RUNS) profile.personal = 0;
	looks_profile_loaded();
	rivals_load();   /* (the Navi Log reads both) */
	achievements_refresh(true);
}

void save_init(void) {
	backup_recover(g_data_dir);
	profile.personal = 0;
	legacy_move_state();
	profile_load();
	if (!profile.music_volume) profile.music_volume = 9;
	if (!profile.sfx_volume) profile.sfx_volume = 9;
	audio_set_volume(profile.music_volume - 1, profile.sfx_volume - 1);
}

/* The run's save as this build writes it, or as the build before did
 * ("CWEE", the same bytes): there the act's dark layer stood behind the way
 * the seed darkened, so a run saved on its board, or on the way to it, has
 * taken it (run.dark_taken, docs/game/ways-on.md) */
/* (side_kind 0: the run's own layer, net.h's LAYER_NORMAL) */
static bool read_run(Run *out) {
	if (save_read_blob("run.sav", RUN_MAGIC, out, sizeof *out)) return out->active;
	if (!save_read_blob("run.sav", RUN_MAGIC_FORMS, out, sizeof *out) || !out->active) return false;
	Run keep = run;
	run = *out;
	int p = (run.depth - 1) % CYCLE_LAYERS;
	out->dark_taken = !run.side_kind && p < 18 && p % 3 <= 1 && run_dark_area(p / 3) == run.biome_order[p / 3];
	run = keep;
	return true;
}

#define BATTLE_MAGIC 0x43574234u   /* "CWB4": the last two battles, loot.h (their families 128 bits a battle: BN4's from 64, the
                                    * encounter groups' step 1; an older file's memory is forgotten, as a first battle's) */

bool save_run(void) {
	if (!run.active) return false;
	LootMemory m;
	loot_memory(&m);
	save_write_blob("battle.sav", BATTLE_MAGIC, &m, sizeof m);
	battle_data_save();
	return save_write_blob("run.sav", RUN_MAGIC, &run, sizeof run);
}

bool peek_run(Run *out) {
	if (read_run(out)) return true;
	/* (an older format's, as CONTINUE would load it) */
	Run keep = run;
	bool old = legacy_load_run();
	*out = run;
	run = keep;
	return old && out->active;
}

/* Colonel was navi 17 before this version (the enemy table's unnamed
 * navi); he is 18. */
static void upgrade_run(void) {
	for (int b = 0; b < MAX_BIOMES; ++b) if (run.boss_order[b] == 17) run.boss_order[b] = 18;
}

/* the last battle as the run's save left it (none: forgotten) */
static void load_battle(void) {
	LootMemory m = LOOT_MEMORY_NONE;
	if (!save_read_blob("battle.sav", BATTLE_MAGIC, &m, sizeof m)) m = LOOT_MEMORY_NONE;
	loot_memory_set(&m);
}

/* (a run an older format holds: its state's folders nine-bit, every build's
 * before ten-bit chip ids; converted once its state is loaded) */
static bool state_nine;

bool save_state_nine(void) { return state_nine; }
void save_state_nine_done(void) { state_nine = false; }

bool load_run(void) {
	Run tmp;
	state_nine = false;
	if (read_run(&tmp)) { run = tmp; upgrade_run(); load_battle(); battle_data_load(run.seed); return true; }
	if (!legacy_load_run()) return false;
	state_nine = legacy_run_nine();
	upgrade_run();
	load_battle();
	battle_data_load(run.seed);
	return true;
}

/* One personal profile. The fields the game reads still describe the
 * selected run. Park just those fields on a switch, never a copy of the
 * Library or of another shared unlock. */
static RunNotes current_notes(void) {
	return (RunNotes){
		.library_run = profile.library_run, .library_new = (uint16_t)meta_library_new(),
		.spin_run = profile.spin_run, .spin_colour = profile.spin_colour,
		.duel_run = profile.duel_run, .duel_depth = profile.duel_depth, .duel_beat = profile.duel_beat,
		.played_run = profile.played_run, .played_frames = profile.played_frames,
		.recov_run = profile.recov_run, .recov_act = profile.recov_act,
		.look_find_run = profile.look_find_run, .look_find = profile.look_find,
		.seeded_run = profile.seeded_run, .seeded_on = profile.seeded_on, .run_open = profile.run_open,
		.loss = profile_loss()
	};
}

static void select_personal(int slot, bool fresh) {
	int old = profile.personal;
	if (slot == old && !fresh) return;
	if (slot != old) profile.parked[old] = current_notes();
	if (fresh) profile.parked[slot] = (RunNotes){ 0 };
	RunNotes n = profile.parked[slot];
	int total = meta_library_count(-1);
	profile.personal = (uint8_t)slot;
	profile.library_run = n.library_run;
	profile.library_start = (uint16_t)(total >= n.library_new ? total - n.library_new : 0);
	profile.spin_run = n.spin_run;
	profile.spin_colour = n.spin_colour;
	profile.duel_run = n.duel_run;
	profile.duel_depth = n.duel_depth;
	profile.duel_beat = n.duel_beat;
	profile.played_run = n.played_run;
	profile.played_frames = n.played_frames;
	profile.recov_run = n.recov_run;
	profile.recov_act = n.recov_act;
	profile.look_find_run = n.look_find_run;
	profile.look_find = n.look_find;
	profile.seeded_run = n.seeded_run;
	profile.seeded_on = n.seeded_on;
	profile.run_open = n.run_open;
}

static bool present(const char *name) {
	char path[600];
	save_path(path, sizeof path, name);
	FILE *f = fopen(path, "rb");
	if (!f) return errno != ENOENT;
	fclose(f);
	return true;
}

static bool occupied(void) { return present("run.sav") || present("run.state"); }

/* A slot is reserved even if only half its checkpoint is readable.
 * Inspect it at the title without loading its battle or partner data. */
void personal_list(SavedRun slots[PERSONAL_RUNS]) {
	save_queue_wait();
	int old = profile.personal;
	for (int k = 0; k < PERSONAL_RUNS; ++k) {
		profile.personal = (uint8_t)k;
		SavedRun *s = &slots[k];
		*s = (SavedRun){ .occupied = occupied(), .recent = profile.recent[k] };
		if (!s->occupied || (profile.removing & (1u << k)) || !peek_run(&s->run)) continue;
		Run *r = &s->run;
		if (r->depth <= 0 || r->biome < 0 || r->biome >= MAX_BIOMES || !meta_folder_exists(r->folder)) continue;
		RunNotes n = k == old ? current_notes() : profile.parked[k];
		s->frames = n.played_run == r->seed ? n.played_frames : 0;
		s->typed = n.seeded_on && n.seeded_run == r->seed;
		s->place = emu_saved_place(r->seed, r->depth, &s->home, &s->area);
		s->readable = present("run.state");
		if (s->readable) s->played_at = save_date_read(k, &s->file_date);
	}
	profile.personal = (uint8_t)old;
}

static void most_recent(void) {
	uint32_t last = 0;
	for (int k = 0; k < PERSONAL_RUNS; ++k)
		if (profile.recent[k] > last) last = profile.recent[k];
	profile.recent[profile.personal] = last + 1;
}

void personal_resumed(void) {
	if (slot_weekly) return;
	/* A lone Continue should not make a new cloud revision. */
	bool changed = false;
	for (int k = 0; k < PERSONAL_RUNS; ++k)
		if (profile.recent[k] > profile.recent[profile.personal] ||
			(k < profile.personal && profile.recent[k] == profile.recent[profile.personal])) changed = true;
	if (!changed) return;
	most_recent();
	profile_save();
}

static bool can_select(int slot) {
	save_queue_wait();
	return !slot_weekly && slot >= 0 && slot < PERSONAL_RUNS && !backup_blocked();
}

bool personal_resume(int slot) {
	if (!can_select(slot) || (profile.removing & (1u << slot))) return false;
	int old = profile.personal;
	profile.personal = (uint8_t)slot;
	bool ok = load_run();
	profile.personal = (uint8_t)old;
	if (ok) select_personal(slot, false);
	return ok;
}

static bool remove_file(const char *name) {
	char file[600];
	save_path(file, sizeof file, name);
	return !remove(file) || errno == ENOENT;
}

/* Reusing a seed must not pick up an earlier trip's board, act note or
 * pending online edits. Only the free destination's files are touched. */
static bool clear_personal(bool abandon) {
	for (int i = 0; i < SAVE_PROGRESS_NAMES; ++i) {
		const char *file = save_progress_names[i];
		if (!run_file(file)) continue;
		if (!strcmp(file, "run.sav") || !strcmp(file, "run.state") || !strcmp(file, "run.data")) continue;
		if (!remove_file(file)) return false;
	}
	if (!remove_file("run.pet")) return false;
	return !abandon || (remove_file("run.data") && remove_file("run.state") && remove_file("run.sav"));
}

bool personal_start(int slot) {
	if (!can_select(slot)) return false;
	int old = profile.personal;
	profile.personal = (uint8_t)slot;
	bool ok = !occupied() && clear_personal(false);
	profile.personal = (uint8_t)old;
	if (!ok) return false;
	if (slot == old && profile.run_open == RUN_OPEN) profile.gave_up = 1;
	select_personal(slot, true);
	played_at[slot] = 0;
	profile.removing &= (uint8_t)~(1u << slot);
	most_recent();
	return true;
}

bool personal_abandon(int slot) {
	if (!can_select(slot)) return false;
	Profile previous = profile;
	profile.personal = (uint8_t)slot;
	bool found = occupied();
	if (found && !(profile.removing & (1u << slot))) {
		battle_data_abandon();
		profile.removing |= (uint8_t)(1u << slot);
		profile.gave_up = 1;
		profile.recent[slot] = 0;
		profile.parked[slot] = (RunNotes){ 0 };
	}
	profile.personal = previous.personal;
	if (!found) return false;
	if (slot == profile.personal) select_personal(slot, true);
	/* A failed write leaves every file in place. If removal itself fails,
	 * the marker makes a retry safe even across a restart. */
	unsigned failures = save_write_failures();
	bool saved = save_write_blob("profile.sav", PROFILE_MAGIC, &profile, sizeof profile);
	save_queue_wait();
	if (!saved || save_write_failures() != failures) { profile = previous; return false; }
	profile.personal = (uint8_t)slot;
	bool ok = clear_personal(true);
	profile.personal = previous.personal;
	if (ok) {
		profile.removing &= (uint8_t)~(1u << slot);
		profile_save();
	}
	platform_persist();
	return ok;
}

void save_delete(void) {
	char file[600];
	save_queue_wait();   /* (a write still queued would bring the run back) */
	save_path(file, sizeof file, "run.sav");
	remove(file);
	save_path(file, sizeof file, "battle.sav");
	remove(file);
	save_state_path(file, sizeof file);
	remove(file);
}

void profile_save(void) {
	achievements_refresh(false);
	save_write_blob("profile.sav", PROFILE_MAGIC, &profile, sizeof profile);
}

void profile_played_frame(void) {
	if (!run.active) return;
	/* (a run from before the count began starts it where it is) */
	if (profile.played_run != run.seed) {
		profile.played_run = run.seed;
		profile.played_frames = 0;
	}
	++profile.played_frames;
}


bool profile_code_entered(int program) { return program > 0 && program < 64 && (profile.codes_entered[program >> 3] >> (program & 7) & 1); }
void profile_code_note(int program) { if (program > 0 && program < 64) profile.codes_entered[program >> 3] |= (uint8_t)(1u << (program & 7)); }
int profile_codes_entered(void) {
	int n = 0;
	for (int p = 1; p < 64; ++p) n += profile_code_entered(p);
	return n;
}

void run_new_varied(uint32_t seed) {
	run_new(seed);
	/* (one retry left the same guardian a time in three: DiveMan guarded
	 * two new runs running; and the same area: a playtester began in the
	 * RoboDog Comp four runs running) */
	/* (the town is home, the same every run since docs/world/home/: no longer
	 * one of them) */
	/* (and, the first tries, not the run before's either: avoiding the last
	 * alone let two of the three opening areas take turns, and a
	 * playtester met the RoboDog Comp five runs in seven, the Seaside Area
	 * never) */
	int first = run.boss_order[run.biome_order[0]], area = run.biome_order[0];
	for (int k = 1; k <= 32; ++k) {
		bool again = profile.first_guardian == first + 1 || profile.first_area == area + 1;
		if (k <= 24) again |= profile.guardian_before == first + 1 || profile.area_before == area + 1;
		if (!again) break;
		run_new(seed * 2654435761u + 0x9E37u * (uint32_t)k);
		first = run.boss_order[run.biome_order[0]];
		area = run.biome_order[0];
	}
	profile.guardian_before = profile.first_guardian;
	profile.area_before = profile.first_area;
	profile.first_guardian = (uint8_t)(first + 1);
	profile.first_area = (uint8_t)(area + 1);
	profile_save();
}

void profile_seed_begun(bool typed) {
	profile.seeded_on = typed;
	profile.seeded_run = typed ? run.seed : 0;
}

void profile_record_run(void) {
	profile.runs++;
	profile.parked[profile.personal] = (RunNotes){ 0 };
	profile.run_open = 0;
	/* (a run ended on a trip back reached its own layer: docs/world/home/) */
	profile.last_depth = run_reached();
	/* (a typed seed's run, which may be learned by heart, is played, but
	 * no record: docs/game/meta/seeded-runs.md) */
	if (profile_run_seeded()) {
		profile_save();
		return;
	}
	if (run_reached() > profile.best_depth) profile.best_depth = run_reached();
	profile.bosses += run.bosses_beaten;
	profile.viruses += run.viruses_deleted;
	if (run.secret_cleared) profile.secret_clears++;
	profile_save();
}
