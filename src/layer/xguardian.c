/* Another game's Navis as a territory's guardians (xguardian.h). */
#include "xguardian.h"

#include <stdio.h>
#include <string.h>

#include "bn4.h"
#include "bn5.h"
#include "bn5_darkmega.h"
#include "bn6.h"
#include "chips.h"
#include "data.h"
#include "guardians.h"
#include "legend.h"
#include "pacing.h"
#include "rom.h"
#include "run.h"
#include "save.h"
#include "souls.h"
#include "xchips.h"
#include "xchips_registry.h"
#include "xnavi.h"
#include "xnavi_install.h"
#include "xnavi_player.h"
#include "xrecords.h"

#define XROM XROM_BN5_COLONEL_US

/* (his BN6 enemy id at `version`, 0 V1 .. 3 SP; -1 none) */
static int xguardian_id(int navi, int version) {
	/* (DarkMegaMan, of the player's kind: his four ids his own, xnavi_player.h) */
	if (navi == GUARDIAN_DARKMEGA) return version >= 0 && version < XN_PLAYER_VERSIONS && xnavi_bn6_id(BN5_DARKMEGA_V1) >= 0 ? XN_PLAYER_FIRST_ID + version : -1;
	const uint8_t *d = XR[XROM].data;
	int bn5 = d && guardian_bn5_ai(navi) >= 0 ? xrecords_navi_id(d, guardian_bn5_ai(navi), version) : 0;
	return bn5 ? xnavi_bn6_id(bn5) : -1;
}

bool xguardian_fightable(int navi) {
	if (guardian_bn4(navi)) return xguardian_bn4_fightable(navi);
	/* (V1 to SP: the story's versions and the net's, every one a run takes) */
	for (int v = 0; v < 4; ++v)
		if (xguardian_id(navi, v) < 0) return false;
	return true;
}

/* (a moved Navi's battle: his BN6 id `id` at `version`; none where -1) */
static Encounter moved_encounter(int id, int version) {
	Encounter e = { 0 };
	e.biome = run.biome;
	e.from_pick = -1;
	for (int i = 0; i < MAX_FOES; ++i) e.foes[i].id = -1;
	if (id < 0) return e;
	const uint8_t *t = enemy_triple(id);
	e.boss = true;
	e.held = true;
	e.nfoes = 1;
	/* (where BN6's guardians stand, make_boss's panel; his moved id, the
	 * engine's family his AI index there) */
	e.foes[0] = (Foe){ FOE_NAVI, t ? t[2] : 0, version, 4, 1, id };
	return e;
}

/* BN4's: his V1's id and the three after it */
static Encounter bn4_encounter(int navi, int version) {
	int id = xguardian_bn4_id(navi, version);
	return moved_encounter(id >= 0 ? xnavi_bn4_id(id) : -1, version);
}

Encounter xguardian_encounter(int navi, int version) {
	return guardian_bn4(navi) ? bn4_encounter(navi, version) : moved_encounter(xguardian_id(navi, version), version);
}

bool xguardian_bn4_fightable(int navi) {
	int v1 = xguardian_bn4_v1(navi);
	for (int v = 0; v1 >= 0 && v < 4; ++v)
		if (xnavi_bn4_id(xguardian_bn4_id(navi, v)) < 0) return false;
	return v1 >= 0;
}

int xguardian_named(int xrom, int id) {
	if (xrom == XROM_BN4_RED_SUN_US) return id >= BN4_NAVI_FIRST_ID ? GUARDIAN_BN4_FIRST + BN4_NAVI_SEAT(id) : 0;
	return xrom == XROM && id ? guardian_of_older(id) : 0;
}

int xguardian_hp(int navi, int version) {
	if (guardian_bn4(navi)) return xguardian_bn4_hp(navi, version);
	if (navi == GUARDIAN_DARKMEGA) return xnavi_player_hp(version);
	return guardian_bn5_ai(navi) >= 0 ? xrecords_navi_hp(XROM, guardian_bn5_ai(navi), version, NULL) : -1;
}

int xguardian_version(int navi, int depth) {
	/* (the older Net's legend the run took: his form by his record and the Net, above the band: legend.h) */
	if (run_legend_is(navi)) return legend_form(navi, depth);
	int hp[4];
	for (int v = 0; v < 4; ++v) hp[v] = xguardian_hp(navi, v);
	/* (threat 4, docs/game/meta/: as BN6's guardians come at EX from act 2) */
	return pacing_xguardian_version(hp, pacing_act(depth), pacing_loop(depth), run.threat >= 4);
}

int xguardian_hp_fought(int navi, int version, int depth) {
	int hp = xguardian_hp(navi, version);
	/* (a legend at his own HP, never held to the band: the fight beyond the act he was chosen for, docs/game/bosses/legends.md) */
	if (hp >= 0 && run_legend_is(navi)) return hp;
	return hp < 0 ? hp : pacing_xguardian_hp(hp, pacing_act(depth), pacing_loop(depth));
}

int guardian_element(int navi) {
	int e = 0;
	if (guardian_older(navi) || guardian_nebula(navi) || guardian_team(navi) || guardian_nebula_grey(navi) || guardian_bn5_bass(navi))
		xrecords_navi_hp(XROM, guardian_bn5_ai(navi), 0, &e);
	else if (guardian_bn4(navi)) e = xguardian_bn4_element(navi);
	else if (navi == GUARDIAN_DARKMEGA) e = 0;   /* (a MegaMan: none, as BN5's player kind's struct1 has none) */
	else e = navi > 0 ? enemy_element(enemy_id(1, navi, 0)) : 0;
	return e > 0 ? e : 0;
}

int guardian_weakness(int navi) {
	static const int beats[ELEM_WOOD + 1] = { 0, ELEM_AQUA, ELEM_ELEC, ELEM_WOOD, ELEM_FIRE };
	if (navi == GUARDIAN_DARKMEGA) return 0;
	if (!guardian_moved(navi)) return navi > 0 ? enemy_weakness(enemy_id(1, navi, 0)) : -1;
	int e = guardian_element(navi);
	return e > 0 && e <= ELEM_WOOD ? beats[e] : 0;
}

/* (the chip kind his Soul unites with in his game, BN5_CHIP_KIND: Team Colonel's and Team ProtoMan's; -1 none) */
static int xguardian_kind(int navi) {
	return guardian_older(navi) || guardian_team(navi) ? xrecords_soul_kind(XROM, guardian_bn5_ai(navi)) : -1;
}

/* Team Colonel's Navis and their partners in BN5's net records, each pair's SP versions roaming one map once its story is
 * over (docs/rom/bn5-battles.md, BN5's Navis as guardians; docs/game/team-protoman.md, Where they stand): BN5's AI indexes */
static const struct { uint8_t navi, partner; } partners[] = {
	{ BN5_NAVI_SHADOWMAN, BN5_NAVI_GYROMAN },       /* Oran Area 1 */
	{ BN5_NAVI_NUMBERMAN, BN5_NAVI_SEARCHMAN },     /* End Area 3 */
	{ BN5_NAVI_TOMAHAWKMAN, BN5_NAVI_NAPALMMAN },   /* SciLab 4 */
	{ BN5_NAVI_KNIGHTMAN, BN5_NAVI_MAGNETMAN },     /* ACDC Area 1 */
	{ BN5_NAVI_TOADMAN, BN5_NAVI_MEDDY },           /* End Area 4 */
	{ BN5_NAVI_COLONEL, BN5_NAVI_PROTOMAN },        /* Undernet 3: BN5's ProtoMan as DarkProto */
};

int xguardian_partner(int navi) {
	for (unsigned i = 0; guardian_older(navi) && i < sizeof partners / sizeof *partners; ++i)
		if (partners[i].navi == guardian_older_ai(navi)) return GUARDIAN_TEAM_FIRST + partners[i].partner - BN5_NAVI_PROTOMAN;
	return 0;
}

bool xguardian_partners_at(int act) {
	/* (not act 1's: a first run meets the six it always met. A tournament's final is its act's guardian, a partner
	 * where he guards it, but no partner is one of its entrants: bracket.c's pool, docs/game/tournament.md) */
	return act >= 1 && act <= 5;
}

int xguardian_partnered(int navi, int act, int area) {
	int p = xguardian_partner(navi);
	if (!p || !xguardian_partners_at(act) || !xguardian_fightable(p)) return navi;
	/* (even odds, a coin of the seed for each area of its own, beside the dress's and the guardian's) */
	uint32_t h = (run.seed ^ 0x50544E52u) * 2654435761u;   /* "PTNR" */
	return h >> (8 + area % 24) & 1 ? p : navi;
}

/* BN5's V1 Navi chip of each of Team Colonel's six, by AI index from
 * Colonel (BN5's chip ids: its SP the next, its DS the one after; the
 * registry's rows of these names, xchips_registry.c) */
static const uint16_t navi_chips[6] = { 245, 248, 242, 251, 254, 257 };
/* ... and of Nebula's two, LarkMan's and GridMan's (guardians.h GUARDIAN_NEBULA_*): their Navi chips their only pay, no Soul */
static const uint16_t nebula_chips[2] = { 272, 275 };

/* (BN5's id of his Navi chip `v`, 0 none) */
static int bn5_chip_of(int navi, int v) {
	return guardian_older(navi) ? navi_chips[guardian_older_ai(navi) - BN5_NAVI_COLONEL] + v
		: guardian_nebula(navi) ? nebula_chips[navi - GUARDIAN_NEBULA_FIRST] + v : 0;
}

/* BN6's id of his Navi chip `v` (0 V1, 1 SP) where the registry has it and
 * it plays in BN6's battles here; 0 none */
static int navi_chip_of(int navi, int v) {
	const XChipReg *r = bn5_chip_of(navi, v) ? xreg_of_bn5(bn5_chip_of(navi, v)) : NULL;
	return r && !chips_sits_out(r->bn6) && chips_record(r->bn6) ? r->bn6 : 0;
}

/* BN4's Navi `navi`'s own chip `v` (0 V1, 1 SP), BN6's id, where the registry has it and it plays in BN6's battles here: BN4's
 * Navi chips three a seat from Roll's (BN4_NAVI_CHIPS: V1, SP, DS); 0 none */
static int bn4_chip_of(int navi, int v) {
	int seat = navi - GUARDIAN_BN4_FIRST;
	const XChipReg4 *r = guardian_bn4(navi) && navi != GUARDIAN_BN4_DUO && navi != GUARDIAN_BN4_BASS ? xreg4_of(BN4_NAVI_CHIPS + 3 * seat + v) : NULL;   /* (BN4 has no Duo chip; Bass has none: his seat's three are BN4's ShadeMan's, his record DarkNeo's part) */
	return r && !chips_sits_out(r->bn6) && chips_record(r->bn6) ? r->bn6 : 0;
}

/* (his chip, the version his act gives: his own game's V1 in the first three acts, his SP from the fourth (where BN6's
 * guardians give EX: BN5 and BN4 have none between), his V1 where his SP sits out; BN4's where his own sits out, his BN6 kin's
 * at the version he is fought at, V2 and V3 as EX: xguardian_bn4_kin) */
static int chip_at(int navi, int depth) {
	bool late = pacing_act(depth) >= 3 || pacing_loop(depth) > 0;
	if (guardian_bn4(navi)) {
		int id = late ? bn4_chip_of(navi, 1) : 0;
		if (!id) id = bn4_chip_of(navi, 0);
		int v = xguardian_version(navi, depth), kin = xguardian_bn4_kin(navi);
		return id ? id : kin ? navi_chip(kin, v <= 0 ? 0 : v >= 3 ? 2 : 1) : 0;
	}
	int id = late ? navi_chip_of(navi, 1) : 0;
	return id ? id : navi_chip_of(navi, 0);
}

/* (BN6's chip `id`'s rarity, 0-4) */
static int rarity(int id) {
	const uint8_t *rec = chips_record(id);
	return rec ? rec[BN6_CHIP_RARITY] : 4;
}

/* (Team ProtoMan's, who have no Navi chip registered yet: one of BN6's chips of his Soul's kind in its place, as Team
 * Colonel's gave before theirs were registered, its rarest only where there is nothing else (a deep find, not an act's
 * key), picked by the run's seed, the same at every meeting; 0 none) */
static int kind_chip(int navi) {
	uint16_t ids[64];
	int n = xchips_kind(xguardian_kind(navi), ids, 64), common = 0;
	for (int i = 0; i < n; ++i) common += rarity(ids[i]) < 4;
	if (!n) return 0;
	uint32_t h = ((run.seed ^ 0x4B494E44u) + (uint32_t)navi * 0x9E3779B9u) * 2654435761u;   /* "KIND" */
	int pick = (int)((h >> 8) % (uint32_t)(common ? common : n));
	for (int i = 0, k = 0; i < n; ++i)
		if ((!common || rarity(ids[i]) < 4) && k++ == pick) return ids[i];
	return 0;
}

int xguardian_chip(int navi, int depth, int *code) {
	*code = 26;
	/* (a legend's GigaChip, in place of his Navi chip: legend.h) */
	int id = run_legend_is(navi) ? legend_chip(navi) : guardian_team(navi) ? kind_chip(navi) : chip_at(navi, depth);
	if (id <= 0) return 0;
	/* (its letter where the folder holds it, else its *, else its first: a
	 * guardian's Navi chip comes so, guardian_objs.c) */
	ChipInfo ci;
	chip_info(id, &ci);
	char c = ci.ncodes ? ci.codes[0] : '*';
	bool held = c == '*';
	for (int k = 0; k < 3 && run.codes[k]; ++k) held |= c == 'A' + run.codes[k] - 1;
	if (!held && memchr(ci.codes, '*', (size_t)ci.ncodes)) c = '*';
	*code = c == '*' ? 26 : c - 'A';
	return id;
}

bool xguardian_navi_chip(int chip) {
	for (int k = 0; chip > 0 && k < 8; ++k)
		for (int v = 0; v < 3; ++v) {
			const XChipReg *r = xreg_of_bn5((k < 6 ? navi_chips[k] : nebula_chips[k - 6]) + v);
			if (r && r->bn6 == chip) return true;
		}
	/* (BN4's of the Navis a run meets: BN4_NAVI_CHIPS' three a seat) */
	for (int k = 0; chip > 0 && k < xguardian_bn4_count(); ++k)
		for (int v = 0; v < 3 && xguardian_bn4_navi(k) != GUARDIAN_BN4_DUO && xguardian_bn4_navi(k) != GUARDIAN_BN4_BASS; ++v) {
			const XChipReg4 *r = xreg4_of(BN4_NAVI_CHIPS + 3 * (xguardian_bn4_navi(k) - GUARDIAN_BN4_FIRST) + v);
			if (r && r->bn6 == chip) return true;
		}
	return false;
}

const char *xguardian_soul_words(int navi) {
	int kind = xguardian_kind(navi);
	if (kind < 0 || kind >= 12) return NULL;
	/* (held already, won from him in an earlier act or cycle: the layer's
	 * words are made with the run's Souls as its checkpoint keeps them, so
	 * a CONTINUE before his battle says it as the first time did) */
	if (soul_held(navi)) return guardian_soul_words(navi, kind, true, "", false);
	/* (one of the run's chips of his kind, as BN5's UNITE reads them) */
	uint16_t ids[64];
	ChipInfo ci = { .name = "" };
	if (xchips_kind(kind, ids, 64) > 0) chip_info(ids[0], &ci);
	return guardian_soul_words(navi, kind, false, ci.name, !profile.soul_form_taught);
}

int xguardian_slot(int navi) {
	if (guardian_bn4(navi)) return xguardian_bn4_ow(navi) ? xnavi_guardian(XROM_BN4_RED_SUN_US, xguardian_bn4_ow(navi)) : -1;
	int sprite = guardian_older_sprite(navi);
	return sprite ? xnavi_guardian(XROM, sprite) : -1;
}
