/* Transfer preflight and the summaries read from checksummed save blobs. */
#include "backup_internal.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "layer_make.h"
#include "rom.h"
#include "save.h"
#include "save_format.h"
#include "version.h"
#include "weekly.h"

/* The profile's two volume fields are preferences, even in old saves. */
void backup_normalize_profile(uint8_t *data, size_t n, const uint8_t *local, size_t local_n) {
	if (n < 12 + 36 || backup_get32(data) != PROFILE_MAGIC || backup_get32(data + 4) != n - 12 ||
		backup_get32(data + 8) != backup_fnv(data + 12, n - 12, 2166136261u)) return;
	memset(data + 12 + 28, 0, 8);
	if (local && local_n >= 12 + 36 && backup_get32(local) == PROFILE_MAGIC &&
		backup_get32(local + 4) == local_n - 12 && backup_get32(local + 8) == backup_fnv(local + 12, local_n - 12, 2166136261u))
		memcpy(data + 12 + 28, local + 12 + 28, 8);
	backup_put32(data + 8, backup_fnv(data + 12, n - 12, 2166136261u));
}

static bool good_blob(const uint8_t *data, uint32_t size) {
	return size >= 12 && backup_get32(data + 4) == size - 12 &&
		backup_get32(data + 8) == backup_fnv(data + 12, size - 12, 2166136261u);
}

static bool run_format(uint32_t magic, uint32_t size) {
	/* ("CWE1" to "CWE9", then "CWEA", "CWEB", "CWEC" and "CWED": one Run,
	 * "CWED"'s state's folders ten-bit; "CWEE" with MegaMan's form; "CWEF"
	 * today's, the same bytes, a dark layer a choice, save_format.h) */
	static const uint32_t sizes[] = { 0, 248, 56, 64, 0, 84, 88, 96, 100, 112, 112, 116, 116, 116, sizeof(Run), sizeof(Run) };
	unsigned int c = magic & 255u;
	unsigned int format = c >= '1' && c <= '9' ? c - '0' : c >= 'A' && c <= 'F' ? 10 + (c - 'A') : 0;
	if ((magic & 0xffffff00u) != (RUN_MAGIC & 0xffffff00u) || !format) return false;
	return sizes[format] && size == sizes[format];
}

typedef struct {
	uint32_t magic, make;
	int depth, biome, area;
	bool state, have_area;
} Checkpoint;

typedef struct {
	BackupInfo info, manifest;
	uint32_t played_at;
	Checkpoint slots[PERSONAL_RUNS];
	int dive;             /* the weekly slot's layer ... */
	bool ok, have_manifest, diving;   /* ... and whether its dive is unfinished */
} Read;

static void read_run(Read *r, Checkpoint *c, const uint8_t *data, uint32_t size) {
	c->magic = backup_get32(data);
	if (!run_format(c->magic, size - 12)) { r->info.status = BACKUP_INCOMPATIBLE_RUN; return; }
	if (!data[12]) return;
	size_t offset = (c->magic & 255u) == '1' ? 172 : 8;
	c->depth = (int)backup_get32(data + 12 + offset);
	c->biome = (int)backup_get32(data + 12 + offset + 4);
	if (c->depth <= 0 || c->depth > 100000 || c->biome < 0 || c->biome >= MAX_BIOMES) r->ok = false;
}

/* The weekly slot, for its words alone: one that cannot be read is no
 * reason to refuse the player's own runs. A dive with no checkpoint yet
 * stands on its first layer (weekly_unfinished's). */
static void read_dive(Read *r, const char *file, const uint8_t *data, uint32_t size) {
	size_t running = 12 + offsetof(WeeklyRecord, running), depth = 12 + offsetof(Run, depth);
	if (!strcmp(file, "weekly.sav")) r->diving = size > running && data[running];
	else if (!strcmp(file, "weekly-run.sav") && size >= depth + 4 && data[12]) r->dive = (int)backup_get32(data + depth);
}

static int dive_depth(const Read *r) {
	if (!r->diving) return 0;
	return r->dive > 0 && r->dive <= 100000 ? r->dive : 1;
}

/* Each state belongs to exactly one checkpoint. A later slot may need
 * another ROM or a newer layer maker even when it isn't the deepest. */
static bool checkpoints(Read *r) {
	BackupInfo *i = &r->info;
	for (int k = 0; k < PERSONAL_RUNS; ++k) {
		const Checkpoint *c = &r->slots[k];
		if (c->make > i->layer_make) i->layer_make = c->make;
		if (!c->depth) continue;
		/* CWE1 predates the emulator. */
		if (!c->state && c->magic != 0x43574531u) return false;
		if (c->have_area && c->area >= NET_AREAS) i->needs_bn5 = true;
		if (c->depth <= i->run_depth) continue;
		i->has_run = true;
		i->has_state = c->state;
		i->run_depth = c->depth;
		i->run_magic = c->magic;
		i->run_area = c->have_area ? c->area : c->biome;
		i->run_act = (c->depth - 1) / 3 + 1;
	}
	return true;
}

static void read_summary(Read *r, const char *name, const uint8_t *data, uint32_t size) {
	BackupInfo *i = &r->info;
	if (!strcmp(name, "savedata/played.sav") || !strcmp(name, "savedata/weekly-played.sav")) {
		if (size == 12 + 4 * PERSONAL_RUNS && backup_get32(data) == PLAYED_MAGIC) {
			for (int k = 0; k < PERSONAL_RUNS; ++k) {
				uint32_t stamp = backup_get32(data + 12 + 4 * k);
				if (stamp > r->played_at) r->played_at = stamp;
			}
		}
		return;
	}
	if (!strcmp(name, "savedata/profile.sav")) {
		if (backup_get32(data) != PROFILE_MAGIC || size < 20) { r->ok = false; return; }
		if (size - 12 > sizeof(Profile)) i->status = BACKUP_INCOMPATIBLE_RUN;
		i->has_profile = true;
		i->runs = (int)backup_get32(data + 12);
		i->best = (int)backup_get32(data + 16);
		if (i->runs < 0 || i->best < 0) r->ok = false;
		return;
	}
	const char *file = name + 9;
	read_dive(r, file, data, size);
	Checkpoint *c = &r->slots[run_file_slot(&file)];
	if (!strcmp(file, "run.sav")) read_run(r, c, data, size);
	else if (!strcmp(file, "run.make") && size == 16) c->make = backup_get32(data + 12);
	else if (!strcmp(file, "run.area") && size == 16) {
		c->area = (int)backup_get32(data + 12);
		c->have_area = true;
	}
}

static void read_file(const char *name, const uint8_t *data, uint32_t size, void *user) {
	Read *r = user;
	if (!strcmp(name, BACKUP_MANIFEST)) {
		r->have_manifest = true;
		r->ok = backup_manifest_read(data, size, &r->manifest) && r->ok;
		return;
	}
	if (!backup_progress_name(name)) return;
	++r->info.files;
	const char *file = name + 9;
	int slot = run_file_slot(&file);
	if (!strcmp(file, "run.state")) {
		r->slots[slot].state = size > 0;
		if (!size) r->ok = false;
	} else if (!strcmp(file, "weekly-run.state")) { if (!size) r->ok = false; }
	else {
		if (!good_blob(data, size)) { r->ok = false; return; }
		read_summary(r, name, data, size);
	}
	r->info.hash = backup_fnv((const uint8_t *)name, strlen(name) + 1, r->info.hash);
	uint8_t len[4];
	backup_put32(len, size);
	r->info.hash = backup_fnv(len, sizeof len, r->info.hash);
	if (!strcmp(name, "savedata/profile.sav")) {
		uint8_t *copy = malloc(size);
		if (!copy) { r->ok = false; return; }
		memcpy(copy, data, size);
		backup_normalize_profile(copy, size, NULL, 0);
		r->info.hash = backup_fnv(copy, size, r->info.hash);
		free(copy);
	} else r->info.hash = backup_fnv(data, size, r->info.hash);
}

static bool same_summary(const BackupInfo *a, const BackupInfo *b) {
	return a->hash == b->hash && a->runs == b->runs && a->best == b->best && a->run_depth == b->run_depth &&
		a->run_area == b->run_area && a->run_act == b->run_act && a->needs_bn5 == b->needs_bn5 && a->files == b->files &&
		(!a->run_magic || a->run_magic == b->run_magic) && (!a->layer_make || a->layer_make == b->layer_make);
}

bool backup_info(const uint8_t *bytes, size_t n, BackupInfo *info) {
	Read r = { .info = { .format = 1, .hash = 2166136261u }, .ok = true };
	memset(info, 0, sizeof *info);
	info->status = BACKUP_DAMAGED;
	if (!backup_walk(bytes, n, NULL, NULL) || !backup_walk(bytes, n, read_file, &r) || !r.ok || !r.info.has_profile) return false;
	if (!checkpoints(&r)) return false;
	for (int i = 0; i < 8; ++i) r.info.stamp |= (uint64_t)bytes[8 + i] << (8 * i);
	if (r.have_manifest) {
		if (!same_summary(&r.info, &r.manifest) || r.info.stamp != r.manifest.stamp) return false;
		BackupStatus status = r.info.status;
		bool profile_present = r.info.has_profile, run_present = r.info.has_run, state_present = r.info.has_state;
		r.info = r.manifest;
		r.info.has_profile = profile_present;
		r.info.has_run = run_present;
		r.info.has_state = state_present;
		r.info.status = status;
	}
	for (int k = 0; k < PERSONAL_RUNS; ++k) {
		r.info.depths[k] = r.slots[k].depth;
		if (!r.info.depths[k]) continue;
		if (r.info.depths[k] == r.info.run_depth) r.info.run_slot = k;
		++r.info.checkpoints;
	}
	r.info.played_at = r.played_at;
	r.info.dive_depth = dive_depth(&r);
	*info = r.info;
	info->status = backup_check(info, true);
	return true;
}

/* Release version and git-describe's commit count; an unversioned dev build
 * cannot be ordered against a release and still has the run-format check. */
static bool newer_build(const char *incoming) {
	unsigned int a[4] = { 0 }, b[4] = { 0 };
	if (sscanf(incoming, "%u.%u.%u", &a[0], &a[1], &a[2]) < 3 ||
		sscanf(CW_VERSION, "%u.%u.%u", &b[0], &b[1], &b[2]) < 3) return false;
	const char *asuffix = strpbrk(incoming, "+-"), *bsuffix = strpbrk(CW_VERSION, "+-");
	if (asuffix) a[3] = (unsigned int)strtoul(asuffix + 1 + (!strncmp(asuffix + 1, "git", 3) ? 3 : 0), NULL, 10);
	if (bsuffix) b[3] = (unsigned int)strtoul(bsuffix + 1 + (!strncmp(bsuffix + 1, "git", 3) ? 3 : 0), NULL, 10);
	for (int i = 0; i < 4; ++i) { if (a[i] != b[i]) return a[i] > b[i]; }
	return false;
}

BackupStatus backup_check(const BackupInfo *info, bool bn5) {
	if (info->status != BACKUP_OK) return info->status;
	if (info->format > BACKUP_FORMAT) return BACKUP_NEWER_FORMAT;
	if (info->format < 1) return BACKUP_DAMAGED;
	if (newer_build(info->version) || info->layer_make > LAYER_MAKE) return BACKUP_NEWER_BUILD;
	if (info->has_run && info->run_magic > RUN_MAGIC) return BACKUP_INCOMPATIBLE_RUN;
	if (info->has_run && info->needs_bn5 && !bn5) return BACKUP_NEEDS_BN5;
	return BACKUP_OK;
}
