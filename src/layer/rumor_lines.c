/* The net's rumors (docs/game/meta/rumors.md): one bystander a layer passes on
 * the kind of thing a schoolyard did. BN6's own Program Advances, read from
 * its table and picked for the chips the folder holds (a recipe told by a
 * friend: Sword, WideSwrd and LongSwrd in one code, asked as "Got these?",
 * where "My operator sent these" read as a gift that never came, session
 * 76); or a word on a secret
 * the profile has not found yet, which never gives its answer away (that a
 * Spin hides down deep, not where). Every line is true. */
#include "rumor_lines.h"

#include <stdio.h>
#include <string.h>

#include "chip_pool.h"
#include "data.h"
#include "loot.h"
#include "meta.h"
#include "net.h"
#include "pacing.h"
#include "rom.h"
#include "run.h"
#include "save.h"

/* ---- Program Advances ----
 * BN6's table (docs/rom/): an entry a Program Advance, its chips'
 * count, its kind, its result: kind 4 lists its chips, sent in that order in
 * one code; kind 0 one chip, three of it in codes in a row. */
#define PA_MAX 80
typedef struct { int result, kind, n, chip[4]; } Pa;

static int pa_read(Pa *out) {
	if (!R.data || !R.layout || !R.layout->program_advances) return 0;
	uint32_t at = R.layout->program_advances;
	int k = 0;
	bool rows = false;
	while (k < PA_MAX && at + 12 <= ROM_SIZE) {
		const uint8_t *p = R.data + at;
		int n = p[0], kind = p[1], res = p[2] | p[3] << 8;
		if (!n || n > 4 || (kind != 0 && kind != 4) || res < 256 || res >= 512) break;
		/* (the listed recipes past the codes-in-a-row block are the
		 * BattleChip Gate's, the Japan-only reader's: Cannon, Cannon,
		 * TankCan1 for GigaCannon, where the folder's is Cannon A, B, C;
		 * a whisper told that one, issue #56) */
		if (kind == 4 && rows) break;
		rows |= kind == 0;
		Pa *a = &out[k++];
		a->result = res; a->kind = kind; a->n = n;
		if (kind == 4) {
			for (int i = 0; i < n; ++i) a->chip[i] = p[4 + 2 * i] | p[5 + 2 * i] << 8;
			at += 4u + 2u * (uint32_t)n;
		} else {
			a->chip[0] = p[4] | p[5] << 8;
			at += 6;
		}
	}
	return k;
}

static bool has_code(const ChipInfo *ci, char c) { return memchr(ci->codes, c, (size_t)ci->ncodes) != NULL; }

/* Whether it can be told in code c: kind 4, every chip of it comes in c;
 * kind 0, its chip comes in c and the two letters after it. */
static bool pa_fits(const Pa *a, const ChipInfo *ci, char c) {
	if (c < 'A' || c > 'Z') return false;
	if (a->kind != 4) return c <= 'X' && has_code(&ci[0], c) && has_code(&ci[0], (char)(c + 1)) && has_code(&ci[0], (char)(c + 2));
	for (int i = 0; i < a->n; ++i)
		if (!has_code(&ci[i], c)) return false;
	return true;
}

/* The code to tell it in, the folder's own first (run.codes; for kind 0, a
 * row of three letters holding one of them): a whisper told LifeSword in H
 * to a folder of Sword S and WideSwrd S, and all three come in S (session
 * 62); else the first that fits; 0 none. With the All * helper, *: every
 * chip comes in it, and three of one in a row make kind 0's (the run's
 * check takes three *, docs/game/meta/). */
static char pa_code(const Pa *a) {
	if (run_all_star()) return '*';
	ChipInfo ci[4];
	for (int i = 0; i < (a->kind == 4 ? a->n : 1); ++i) chip_info(a->chip[i], &ci[i]);
	for (int k = 0; k < 3 && run.codes[k]; ++k) {
		char f = (char)('A' + run.codes[k] - 1);
		for (char c = a->kind == 4 ? f : (char)(f - 2); c <= f; ++c)
			if (pa_fits(a, ci, c)) return c;
	}
	for (char c = 'A'; c <= 'Z'; ++c)
		if (pa_fits(a, ci, c)) return c;
	return 0;
}

/* Whether a run can hold every chip of it; and how many of them the
 * folder holds, which picks the recipe told */
static int pa_score(const Pa *a) {
	int score = 1;
	for (int i = 0; i < (a->kind == 4 ? a->n : 1); ++i) {
		if (chip_pool_tier(a->chip[i]) < 0) return 0;
		score += loot_folder_copies(a->chip[i]) > 0;
	}
	return score;
}

static const char *pa_line(uint32_t seed) {
	static Pa pa[PA_MAX];
	static char line[240];
	int n = pa_read(pa), best = 0, nbest = 0, pick = -1;
	for (int k = 0; k < n; ++k) {
		int s = pa_code(&pa[k]) ? pa_score(&pa[k]) : 0;
		if (s > best) { best = s; nbest = 0; }
		if (s == best && s) ++nbest;
	}
	if (!nbest) return NULL;
	int want = (int)(seed % (uint32_t)nbest);
	for (int k = 0; k < n && pick < 0; ++k)
		if (pa_code(&pa[k]) && pa_score(&pa[k]) == best && want-- == 0) pick = k;
	const Pa *a = &pa[pick];
	char c = pa_code(a), c1 = c == '*' ? c : (char)(c + 1), c2 = c == '*' ? c : (char)(c + 2);
	ChipInfo r, ci[4];
	chip_info(a->result, &r);
	for (int i = 0; i < (a->kind == 4 ? a->n : 1); ++i) chip_info(a->chip[i], &ci[i]);
	if (a->kind == 0)
		snprintf(line, sizeof line, "Psst! Got these?\nUse 'em in order!|%s %c,\n%s %c,\n%s %c...|Then... %s!\nA Program "
			"Advance!!", ci[0].name, c, ci[0].name, c1, ci[0].name, c2, r.name);
	else if (a->n == 3)
		snprintf(line, sizeof line, "Psst! Got these?\nUse 'em in order!|%s %c,\n%s %c,\n%s %c...|Then... %s!\nA Program "
			"Advance!!", ci[0].name, c, ci[1].name, c, ci[2].name, c, r.name);
	else
		snprintf(line, sizeof line, "Psst! Got these?\nUse 'em in order!|%s %c,\n%s %c,|%s %c,\n%s %c...|Then... %s!\nA "
			"Program Advance!!", ci[0].name, c, ci[1].name, c, ci[2].name, c, ci[3].name, c, r.name);
	return line;
}

/* ---- Secrets: each said only while the profile has yet to find it ----
 * (BN6's own compression codes, and its buttons, a bystander never
 * teaches: the voice sweep, docs/voice/sweep/net.md) */

/* A starting folder still locked on the setup's shelf, as a friend's
 * story told it: the deed said plainly, since a rumor is how a folder is
 * heard (issue #864, docs/game/meta/shelf.md); each true of what the
 * folder holds. */
static const char *folder_line(int folder) {
	switch (folder) {
	case FOLDER_BLADE: return "My buddy deleted a guardian!|Next dive,his whole folder was swords!";
	case FOLDER_STORM: return "Did you hear? Delete an Aqua guardian...|...and you dive with Elec chips! Zap!";
	case FOLDER_ZCANON: return "A pal pulled off a Program Advance!|Now his folder's packed with combos!";
	case FOLDER_BUSTING: return "Clear a whole area,no Recovery chips...|...and your next folder hits like a truck!";
	case FOLDER_LEAN: return "Somebody dove ten layers down!|Now any five of his chips make a hand!";
	case FOLDER_STEADY: return "My pal made it three areas deep!|Now his folder heals him up!";
	case FOLDER_NAVI: return "My buddy used a Navi chip!|Next dive,three Navis came along!";
	case FOLDER_EMBER: return "Did you hear? Beat a guardian as HeatCross...|...and you dive burning grass with Fire chips!";
	case FOLDER_TIDE: return "Did you hear? Delete a Fire guardian...|...and you dive with Aqua chips! Splash!";
	case FOLDER_BREAKER: return "Win with the viruses on three panels...|...and you dive grabbing and breaking them!";
	default: return NULL;
	}
}

static const char *secret_line(uint32_t seed, int *folder) {
	const char *say[5];
	int told[5] = { 0 }, n = 0;
	int depth = run.depth;
	if (meta_spins() != 0x3F && depth >= 2 && depth <= 8)
		say[n++] = "I heard a blue Mystery Data down deep hides a Spin!|A color nobody's found yet! A new one every dive!";
	if (rival_clearance() == 0 && depth >= 2)
		say[n++] = "Beat ProtoMan's time,and Chaud teaches you a trick!|Or so they say... What could it be?";
	/* (in an area whose layers hide one: in Green HP, which hides none, a
	 * playtester looked for it and found nothing, session 63) */
	if (depth >= 4 && pacing_loop(depth) == 0 && layer_area_hides(run.biome))
		say[n++] = "I swear a Navi walked off a walkway's end!|Right over nothing! Some floor here can't be seen!";
	if (!profile.reg_taught && pacing_loop(depth) == 0 && !is_boss_depth(depth))
		say[n++] = "Every layer before a guardian hides a RegUp,off the path!";
	/* (a locked folder, picked by the layer's seed among those unheard) */
	int f = meta_folder_rumor(seed >> 4);
	if (f && folder_line(f)) { told[n] = f; say[n++] = folder_line(f); }
	if (!n) return NULL;
	*folder = told[seed % (uint32_t)n];
	return say[seed % (uint32_t)n];
}

const char *rumors_line(int *folder) {
	uint32_t seed = run.layer_seed * 2654435761u;
	int told = 0;
	const char *secret = secret_line(seed >> 8, &told), *pa = pa_line(seed >> 16);
	if (folder) *folder = 0;
	/* (a secret one layer in three while one is left, a recipe else) */
	if (secret && (!pa || seed % 3 == 0)) {
		if (folder) *folder = told;
		return secret;
	}
	return pa ? pa : secret;
}
