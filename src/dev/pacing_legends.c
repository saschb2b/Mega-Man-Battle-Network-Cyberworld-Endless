/* The pacing report's part on issue #1057's Navis (pacing_report.h): the
 * older Net's legends beside the deep acts' bands (docs/game/bosses/
 * legends.md), each form's HP and how often each deep fork offers him,
 * and where the rest of the nine are met over the first cycle of seeds
 * 1-500: as an act's guardian and as a dark layer's Darkloid. */
#include "pacing_report.h"

#include <stdint.h>

#include "chips.h"
#include "data.h"
#include "forms.h"
#include "guardians.h"
#include "legend.h"
#include "pacing.h"
#include "rom.h"
#include "run.h"
#include "xguardian.h"

#define SEEDS 500

/* (the nine by their navi numbers here: BN4's MetalMan, LaserMan, KendoMan, VideoMan by their seats; DarkMegaMan 23) */
static const int nine[] = { GUARDIAN_BN4_FIRST + 8, GUARDIAN_BN4_FIRST + 20, GUARDIAN_BN4_FIRST + 21, GUARDIAN_BN4_FIRST + 22,
	LEGEND_DUO, LEGEND_BN4_BASS, LEGEND_BN5_BASS, 23, LEGEND_NEBULA_GREY };

static const char *name_of(int navi) {
	const Guardian *g = guardian(navi);
	return g && g->name ? g->name : "?";
}

/* (one legend: his forms' HP beside his act's band, how often each deep fork offers him; 1 where his first form lies inside it) */
static int legend_row(FILE *out, int navi) {
	int offered[2] = { 0, 0 }, first = 0;
	for (uint32_t seed = 1; seed <= SEEDS; ++seed) {
		run_new(seed);
		for (int a = 0; a < 2; ++a)
			if (legend_offered(LEGEND_UNDERNET_ACT + a) == navi && !offered[a]++ && !first) first = (int)seed;
	}
	if (!xguardian_fightable(navi)) {
		fprintf(out, "  %-12s not moved in here: never offered\n", name_of(navi));
		return 0;
	}
	int act = legend_act(navi), lo, hi, hp[3];
	pacing_guardian_band(act, &lo, &hi);
	/* (his forms as legend_form takes them: a first Net unbeaten, beaten, a later Net) */
	for (int s = 0; s < 3; ++s) hp[s] = xguardian_hp(navi, legend_form_at(navi, s));
	ChipInfo ci = { .name = "none" };
	if (legend_chip(navi) > 0) chip_info(legend_chip(navi), &ci);
	bool below = hp[0] <= hi;
	fprintf(out, "  %-12s act %d (%4d-%4d): %4d, %4d once beaten, %4d on later Nets; offered at act 5 %d, act 6 %d (first seed %d); "
		"data %s%s\n", name_of(navi), act + 1, lo, hi, hp[0], hp[1], hp[2], offered[0], offered[1], first, ci.name, below ? "  BELOW" : "");
	return below;
}

/* (one of the nine: the runs where he is an act's guardian or a dark layer's Darkloid, by act) */
static void nine_row(FILE *out, int navi) {
	int guard[6] = { 0 }, dark[6] = { 0 };
	for (uint32_t seed = 1; seed <= SEEDS; ++seed) {
		run_new(seed);
		for (int act = 0; act < 6; ++act) {
			guard[act] += run_xguardian_at(act, run.biome_order[act]) == navi;
			int b = run_dark_area(act);
			dark[act] += b >= 0 && run_darkloid(act, b) == navi;
		}
	}
	fprintf(out, "  %-12s%s guardian", name_of(navi), xguardian_fightable(navi) ? "" : " (not moved in here)");
	for (int act = 0; act < 6; ++act) fprintf(out, " %d", guard[act]);
	fprintf(out, "; Darkloid");
	for (int act = 0; act < 6; ++act) fprintf(out, " %d", dark[act]);
	fprintf(out, "\n");
}

/* (every BN4 Soul reachable in a SOUL BN4 run: each paid by its own Navi where he guards, by a guardian of its kind
 * (forms.c, What a guardian pays), else by any guardian as one the run lacks) */
static void bn4_souls(FILE *out) {
	fprintf(out, "\nSOUL BN4: each Soul and the guardians that pay it by their own or their kind (any guardian pays one the run lacks)\n");
	for (int p = 1; p <= FORM_POWERS; ++p) {
		const char *soul = forms_power_name(RUN_FORM_SOUL_BN4, p);
		if (!soul) continue;
		fprintf(out, "  %-9s", soul);
		int n = 0, kind = forms_power_kind(RUN_FORM_SOUL_BN4, p);
		for (int navi = 1; navi < RIVAL_NAVIS; ++navi) {
			bool own = navi == GUARDIAN_BN4_FIRST + p - 1, kin = forms_kind(navi) && forms_kind(navi) == kind;
			if (super_boss(navi) || !(own || kin) || guardian(navi)->name[0] == '?') continue;
			fprintf(out, "%s %s%s", n++ ? "," : "", guardian(navi)->name, own ? " (own)" : "");
		}
		fprintf(out, "%s\n", n ? "" : " none: as one the run lacks alone");
	}
}

int pacing_legends_report(FILE *out) {
	int flagged = 0;
	fprintf(out, "\nThe older Net's legends (docs/game/bosses/legends.md): offered at the endless net's deep forks beside the act's\n"
		"own way, above its band by design: each form's HP (first meeting, once beaten, later Nets), how often a fork offers\n"
		"him over seeds 1-%d, his GigaChip; BELOW where a form lies inside the band (no legend).\n", SEEDS);
	for (int k = 0; legend_at(k); ++k) flagged += legend_row(out, legend_at(k));
	fprintf(out, "\nIssue #1057's nine over seeds 1-%d, a first cycle: runs where each is an act's guardian or a dark layer's\n"
		"Darkloid, by act (the tournament's rounds: its own report above; the legends: offered, above).\n", SEEDS);
	for (unsigned i = 0; i < sizeof nine / sizeof *nine; ++i) nine_row(out, nine[i]);
	bn4_souls(out);
	return flagged;
}
