/* What a run's start found in the game (director.h's director_start_seen
 * and director_start_noted): a boot state that held a played game, made
 * again (issue #688), told the anonymous statistics; and, on the week's
 * dive, how it began, kept to post with its end (protocol v34,
 * docs/online/weekly-net.md, The start's fingerprint). */
#include "director.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "analytics.h"
#include "analytics_online.h"
#include "boot.h"
#include "bn6.h"
#include "director_folder.h"
#include "meta.h"
#include "net.h"
#include "run.h"
#include "version.h"
#include "weekly.h"

static struct {
	bool dive;           /* the week's dive's first layer is being made */
	bool fresh;          /* ... its MegaMan as NEW GAME leaves him */
	EmuNewGame seen;
} S;

/* (the build's version as three numbers, 0 0 0 a dev build's) */
static void build_version(uint8_t out[3]) {
	unsigned v[3] = { 0, 0, 0 };
	if (sscanf(CW_VERSION, "%u.%u.%u", &v[0], &v[1], &v[2]) != 3) v[0] = v[1] = v[2] = 0;
	for (int i = 0; i < 3; ++i) out[i] = (uint8_t)(v[i] > 255 ? 255 : v[i]);
}

/* FNV-1a over a folder's thirty entries, each little-endian */
static uint32_t dive_start_folder_hash(const uint16_t folder[BN6_FOLDER_ENTRIES]) {
	uint32_t h = 2166136261u;
	for (int i = 0; i < BN6_FOLDER_ENTRIES; ++i)
		for (int b = 0; b < 2; ++b) h = (h ^ (uint8_t)(folder[i] >> (8 * b))) * 16777619u;
	return h;
}

/* The WEEKLY_START_* bits a start earns: its setup the week's standard
 * (the Standard folder, threat 0, no helper, no Cross or Soul brought,
 * the week's form for `seed`), and MegaMan a new game's (`fresh`) */
static unsigned dive_start_off(const WeeklyStart *s, uint32_t seed, unsigned soul_start, bool fresh) {
	unsigned off = 0;
	if (s->folder != FOLDER_STANDARD || s->threat || s->helpers || s->cross || soul_start || s->form != run_week_form(seed))
		off |= WEEKLY_START_SETUP;
	if (!fresh) off |= WEEKLY_START_MEGAMAN;
	return off;
}

void director_start_seen(void) {
	const EmuNewGame *g = emu_boot_remade();
	if (g) analytics_boot_remade(g->zenny, g->max_hp, g->items, g->chips);
	S.dive = weekly_on() && run.depth == 1 && run.side_kind == LAYER_NORMAL;
	if (S.dive) S.fresh = emu_new_game_seen(&S.seen);
}

void director_start_noted(void) {
	if (!S.dive) return;
	S.dive = false;
	uint16_t folder[BN6_FOLDER_ENTRIES];
	folder_now(folder);
	WeeklyStart s = { 0 };
	s.folder_hash = dive_start_folder_hash(folder);
	s.max_hp = (uint16_t)(S.seen.max_hp > 0xFFFF ? 0xFFFF : S.seen.max_hp);
	build_version(s.build);
	s.folder = run.folder;
	s.threat = run.threat;
	s.helpers = run.helpers;
	s.cross = run.cross;
	s.form = run.form;
	s.pack = (uint8_t)(S.seen.chips < 0 ? 0 : S.seen.chips > 255 ? 255 : S.seen.chips);
	uint32_t seed = weekly_record()->seed;
	s.off = (uint8_t)dive_start_off(&s, seed, run.soul_start, S.fresh);
	weekly_started(&s);
	analytics_dive_start(s.form, s.off, s.folder_hash);
	fprintf(stderr, "weekly: the dive began%s%s (folder %08x, max HP %u, pack %u)\n", s.off & WEEKLY_START_SETUP ? ", its setup off the standard" : "",
		s.off & WEEKLY_START_MEGAMAN ? ", MegaMan no new game's" : "", s.folder_hash, s.max_hp, s.pack);
}
