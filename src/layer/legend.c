/* legend.h. The numbers are each game's own, read from the ROMs (BN5's
 * stats rows for its AI 19 and 20, BN4's enemy records 224-230; docs/game/
 * bosses/legends.md, Their forms): BN5's Bass 1500, 2000, 3000, SP 3500;
 * Nebula Grey 2000, 2500, 3000, SP 4000; BN4's Bass 2000, BassSP 3000,
 * BassXX 4000; Duo 2000, 2500, 3000, 3500. */
#include "legend.h"

#include <stdint.h>

#include "chips.h"
#include "pacing.h"
#include "rivals.h"
#include "rom.h"
#include "run.h"
#include "xguardian.h"

typedef struct {
	int navi;
	int act;             /* the deep act whose fork offers him (LEGEND_*_ACT) */
	int xrom;            /* the game whose dress of the act's area brings him (XROM_*), and whose ROM must be in */
	uint8_t form[3];     /* his version: the first meeting's, once beaten, on a later Net */
	uint16_t chip[2];    /* his GigaChip, BN6's ids: the first that plays */
} Legend;

/* BN6's ids of the GigaChips they pay (xchips_registry*.c): BN5's
 * CrossDiv (BN6's 308, its own of the name), HolyDrem (314, moved), BN6's
 * BigHook (302, BN5's of the name); BN4's BlakBarr (531) and RedSun (731),
 * pending until their code plays, with BugCurse (730) and BigHook beside
 * them. None is a super boss's (BassAnly, Bass, ColForce, BugRSwrd) */
enum { GIGA_BIGHOOK = 302, GIGA_CROSSDIV = 308, GIGA_HOLYDREM = 314, GIGA_BLAKBARR = 531, GIGA_BUGCURSE = 730, GIGA_REDSUN = 731 };

static const Legend legends[] = {
	/* (BN5's Bass in BN5's Undernet, where its net's records hold his SP: V2 2000, V3 3000, SP 3500) */
	{ LEGEND_BN5_BASS, LEGEND_UNDERNET_ACT, XROM_BN5_COLONEL_US, { 1, 2, 3 }, { GIGA_CROSSDIV, GIGA_BIGHOOK } },
	/* (BN4's in BN4's Undernet, group 0x94, his records' one place: Bass 2000, BassSP 3000, BassXX 4000) */
	{ LEGEND_BN4_BASS, LEGEND_UNDERNET_ACT, XROM_BN4_RED_SUN_US, { 0, 1, 2 }, { GIGA_BLAKBARR, GIGA_BUGCURSE } },
	/* (BN5's last boss in its Nebula Area: V2 2500, V3 3000, SP 4000) */
	{ LEGEND_NEBULA_GREY, LEGEND_GRAVEYARD_ACT, XROM_BN5_COLONEL_US, { 1, 2, 3 }, { GIGA_HOLYDREM, GIGA_BIGHOOK } },
	/* (BN4's last foe at the run's last act, where no Nebula Area stands: V2 2500, V3 3000, SP 3500) */
	{ LEGEND_DUO, LEGEND_GRAVEYARD_ACT, XROM_BN4_RED_SUN_US, { 1, 2, 3 }, { GIGA_REDSUN, GIGA_BUGCURSE } },
};
#define NLEGENDS (int)(sizeof legends / sizeof *legends)

static const Legend *of(int navi) {
	for (int i = 0; navi > 0 && i < NLEGENDS; ++i)
		if (legends[i].navi == navi) return &legends[i];
	return 0;
}

bool legend_navi(int navi) { return of(navi) != 0; }

/* (the game whose area dresses BN6 area `biome` in this run, XROM_*; -1 BN6's own) */
static int dressed_by(int biome) {
	int a = run_dress(biome);
	const NetAreaDef *x = a >= NET_AREAS ? net_area_def(a) : 0;
	return x && x->xrom > 0 ? x->xrom - 1 : -1;
}

int legend_offered(int act) {
	if (run.mode != RUN_ENDLESS || !run_extra(EXTRA_OLDER)) return 0;
	if (act != LEGEND_UNDERNET_ACT && act != LEGEND_GRAVEYARD_ACT) return 0;
	int by = dressed_by(act == LEGEND_UNDERNET_ACT ? BIOME_UNDERNET : BIOME_GRAVEYARD);
	/* (the area's own game first; the Graveyard's Duo where its dress is not BN5's, BN4 dressing no Graveyard) */
	for (int i = 0; i < NLEGENDS; ++i) {
		const Legend *l = &legends[i];
		bool here = l->xrom == by || (l->navi == LEGEND_DUO && by != XROM_BN5_COLONEL_US);
		if (l->act == act && here && XR[l->xrom].data && xguardian_fightable(l->navi)) return l->navi;
	}
	return 0;
}

int legend_step(int navi, int depth) {
	if (pacing_loop(depth) > 0) return 2;
	return rival(navi)->megaman_won > 0 ? 1 : 0;
}

int legend_form_at(int navi, int step) {
	const Legend *l = of(navi);
	return l && step >= 0 && step < 3 ? l->form[step] : 0;
}

int legend_form(int navi, int depth) { return legend_form_at(navi, legend_step(navi, depth)); }

int legend_chip(int navi) {
	const Legend *l = of(navi);
	for (int k = 0; l && k < 2; ++k)
		if (chips_record(l->chip[k]) && !chips_sits_out(l->chip[k])) return l->chip[k];
	return 0;
}
