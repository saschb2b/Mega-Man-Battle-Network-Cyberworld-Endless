/* The meta layer (meta.h, docs/game/meta/). */
#include "meta.h"

#include "bn5_cross.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "analytics.h"
#include "battle_data.h"
#include "bn6.h"
#include "chip_pool.h"
#include "data.h"
#include "looks.h"
#include "looks_routes.h"
#include "meta_text.h"
#include "net.h"
#include "pacing.h"
#include "powers.h"
#include "rivals.h"
#include "rom.h"
#include "run.h"
#include "save.h"
#include "super_boss.h"
#include "xchips_folder.h"
#include "xchips_registry.h"

/* Each folder opens with a milestone that teaches its style and that a
 * first or second run reaches (not a count to grind, and not a guardian
 * the net may not bring for many runs: SlashMan and ElecMan, their first
 * keys, came in act 3 or the Nest); Lean's, layer 10, the design's one
 * for a player who has seen the net's middle. Their words are
 * meta_text.c's. */
/* A guardian's last battle won in HeatCross, or Beast Out in it: the
 * guardian's record keeps MegaMan's form (boss.c, as the battle ends), so
 * a profile of before that did it opens Ember too, where that battle is
 * still the guardian's last. */
static bool heat_guardian(void) {
	for (int n = 1; n < RIVAL_NAVIS; ++n) {
		const Rival *r = rival(n);
		if (r->last == RIVAL_MEGAMAN_WON && (r->form == BN6_FORM_HEAT_CROSS || r->form == BN6_FORM_CROSS_BEAST + BN6_FORM_HEAT_CROSS)) return true;
	}
	return false;
}

/* (in any run, this build's or one before: rivals.sav keeps who fell) */
static bool earned(int folder) {
	switch (folder) {
	case FOLDER_BLADE:
		for (int n = 1; n < RIVAL_NAVIS; ++n)
			if (rival(n)->megaman_won > 0) return true;
		return false;
	case FOLDER_STORM:
		/* BN6's Aqua navis among the guardians: SpoutMan and DiveMan */
		return rival(6)->megaman_won > 0 || rival(13)->megaman_won > 0;
	case FOLDER_ZCANON: return (profile.folder_feats & FEAT_PA) != 0;
	case FOLDER_BUSTING: return (profile.folder_feats & FEAT_DRY_ACT) != 0;
	/* (the best depth, kept from the first runs on: act 3 begins at layer 7) */
	case FOLDER_LEAN: return profile.best_depth >= 10;
	case FOLDER_STEADY: return profile.best_depth >= 7;
	case FOLDER_NAVI: return (profile.folder_feats & FEAT_NAVI) != 0;
	/* (issue #865's archetypes: a guardian deleted in HeatCross, the Cross
	 * whose charge Ember's Fire chips feed; BN6's Fire navis among the
	 * guardians, HeatMan and BlastMan, Storm's mirror) */
	case FOLDER_EMBER: return (profile.folder_feats & FEAT_HEAT_GUARDIAN) || heat_guardian();
	case FOLDER_TIDE: return rival(1)->megaman_won > 0 || rival(12)->megaman_won > 0;
	case FOLDER_BREAKER: return (profile.folder_feats & FEAT_THIN_GROUND) != 0;
	default: return folder == FOLDER_STANDARD;
	}
}

const FolderInfo *meta_folder(int folder) { return meta_folder_words(folder); }

bool meta_folder_exists(int folder) { return folder >= 0 && folder < FOLDER_COUNT && meta_folder_words(folder)->name; }

/* The folders' chips by BN6's record numbers (docs/rom/chips.md, chip
 * records): no more than five of a chip, as the game's folders hold; codes
 * gathered so a hand can be picked together. */
#define C(id, code) CHIP_ENTRY((id), (code) == '*' ? 26 : (code) - 'A')
enum { SWORD = 71, WIDESWRD = 72, LONGSWRD = 73, AREAGRAB = 163, PANLGRAB = 162, RECOV10 = 154, ATK10 = 192, BARRIER = 178,
	THUNDER = 30, ELCPULS1 = 34, DOLTHDR1 = 31, CANNON = 1, VULCAN1 = 5, MINIBOMB = 54, AIRSHOT = 4, BUSTERUP = 175,
	HICANNON = 2, TANKCAN1 = 12, DUBLSHOT = 90, FIREBRN1 = 20, FIREHIT1 = 107 };
/* (Steady's and Navi's: BN6's Extra and Navi presets' chips, and their trims) */
enum { VULCAN2 = 6, ENERGBOM = 55, RECOV30 = 155, WHICAPSL = 184, COMINGRD = 170, NAVI20 = 193,
	BLASTMAN = 257, DIVEMAN = 260, CRCUSMAN = 263 };
/* (issue #865's archetypes: Ember's and Tide's) */
enum { BURNSQR1 = 110, GRASSEED = 68, TRNARRW1 = 24, BBLSTAR1 = 27, ICESEED = 69, CRAKSHOT = 89 };
/* (and Breaker's) */
enum { SANDWRM1 = 101, GEDDON = 167, HOLYPANL = 168 };
static const uint16_t blade[30] = {
	/* LifeSword's three in S, a spare in L; AreaGrab to close in, nothing
	 * that reaches the back */
	C(SWORD, 'S'), C(SWORD, 'S'), C(SWORD, 'S'), C(SWORD, 'S'), C(SWORD, 'L'),
	C(WIDESWRD, 'S'), C(WIDESWRD, 'S'), C(WIDESWRD, 'S'), C(WIDESWRD, 'S'), C(WIDESWRD, 'L'),
	C(LONGSWRD, 'S'), C(LONGSWRD, 'S'), C(LONGSWRD, 'S'),
	C(AREAGRAB, 'S'), C(AREAGRAB, 'S'), C(AREAGRAB, 'S'), C(PANLGRAB, '*'), C(PANLGRAB, '*'),
	C(RECOV10, 'L'), C(RECOV10, 'L'), C(RECOV10, 'L'), C(RECOV10, '*'), C(RECOV10, '*'),
	C(ATK10, '*'), C(ATK10, '*'), C(ATK10, '*'), C(ATK10, '*'),
	C(BARRIER, '*'), C(BARRIER, '*'), C(BARRIER, '*'),
};
static const uint16_t storm[30] = {
	/* Elec in S and A: Thunder, ElcPuls1, DolThdr1; Cannons and bombs for
	 * the rest */
	C(THUNDER, 'S'), C(THUNDER, 'S'), C(THUNDER, 'S'), C(THUNDER, 'S'),
	C(ELCPULS1, 'S'), C(ELCPULS1, 'S'), C(DOLTHDR1, 'A'),
	C(CANNON, 'A'), C(CANNON, 'A'), C(CANNON, 'A'), C(CANNON, '*'),
	C(VULCAN1, 'S'), C(VULCAN1, 'S'), C(VULCAN1, 'S'),
	C(MINIBOMB, '*'), C(MINIBOMB, '*'), C(AIRSHOT, '*'), C(AIRSHOT, '*'), C(AIRSHOT, '*'),
	C(RECOV10, 'A'), C(RECOV10, 'A'), C(RECOV10, '*'), C(RECOV10, '*'),
	C(AREAGRAB, 'S'), C(AREAGRAB, 'S'), C(BARRIER, 'A'), C(BARRIER, 'A'),
	C(ATK10, '*'), C(ATK10, '*'), C(BUSTERUP, '*'),
};
static const uint16_t zcanon[30] = {
	/* BN6's Program Advance preset one tier down (docs/game/meta/decisions.md,
	 * issue #865): three recipes of three chips in codes in a row (GigaCan1
	 * from Cannon A B C, WideBrn1 from FireBrn1 F G H, FlmHook1 from FireHit1
	 * D E F, BN6's table at 0x02BA60), two of each code but one so that five
	 * of a kind stay the most, and LifeSrd's three in S once each; the rest
	 * in * so any part of a recipe makes a hand */
	C(CANNON, 'A'), C(CANNON, 'A'), C(CANNON, 'B'), C(CANNON, 'B'), C(CANNON, 'C'),
	C(FIREBRN1, 'F'), C(FIREBRN1, 'G'), C(FIREBRN1, 'G'), C(FIREBRN1, 'H'), C(FIREBRN1, 'H'),
	C(FIREHIT1, 'D'), C(FIREHIT1, 'D'), C(FIREHIT1, 'E'), C(FIREHIT1, 'E'), C(FIREHIT1, 'F'),
	C(SWORD, 'S'), C(WIDESWRD, 'S'), C(LONGSWRD, 'S'),
	C(AREAGRAB, '*'), C(AREAGRAB, '*'), C(BARRIER, '*'), C(BARRIER, '*'),
	C(RECOV10, '*'), C(RECOV10, '*'), C(RECOV10, '*'), C(RECOV10, '*'),
	C(ATK10, '*'), C(ATK10, '*'), C(ATK10, '*'), C(ATK10, '*'),
};
static const uint16_t busting[30] = {
	/* the heaviest of each kind a first act allows, in L and R: TankCan1
	 * after its wind-up, HiCannon, the swords but LongSwrd (LifeSword stays
	 * Blade's); no Recovery chip, so every heal is the net's */
	C(TANKCAN1, 'R'), C(TANKCAN1, 'R'), C(TANKCAN1, 'R'), C(TANKCAN1, 'R'),
	C(HICANNON, 'L'), C(HICANNON, 'L'), C(HICANNON, 'L'),
	C(WIDESWRD, 'L'), C(WIDESWRD, 'L'), C(WIDESWRD, 'L'), C(SWORD, 'L'), C(SWORD, 'L'), C(SWORD, 'L'),
	C(MINIBOMB, 'L'), C(MINIBOMB, 'L'), C(MINIBOMB, 'L'), C(MINIBOMB, 'R'), C(MINIBOMB, 'R'),
	C(THUNDER, 'R'), C(THUNDER, 'R'), C(THUNDER, 'R'), C(BARRIER, 'R'), C(BARRIER, 'R'),
	C(AREAGRAB, '*'), C(AREAGRAB, '*'), C(PANLGRAB, '*'),
	C(ATK10, '*'), C(ATK10, '*'), C(ATK10, '*'), C(ATK10, '*'),
};
static const uint16_t lean[30] = {
	/* seven kinds, all in B or *: any five make a hand, and none of them
	 * strong, sharp or far */
	C(CANNON, 'B'), C(CANNON, 'B'), C(CANNON, 'B'), C(CANNON, 'B'), C(CANNON, 'B'),
	C(MINIBOMB, 'B'), C(MINIBOMB, 'B'), C(MINIBOMB, 'B'), C(MINIBOMB, 'B'), C(MINIBOMB, 'B'),
	C(VULCAN1, 'B'), C(VULCAN1, 'B'), C(VULCAN1, 'B'), C(VULCAN1, 'B'), C(VULCAN1, 'B'),
	C(THUNDER, 'B'), C(THUNDER, 'B'), C(THUNDER, 'B'), C(THUNDER, 'B'), C(THUNDER, 'B'),
	C(AREAGRAB, 'B'), C(AREAGRAB, 'B'), C(AREAGRAB, 'B'), C(AREAGRAB, 'B'),
	C(ATK10, '*'), C(ATK10, '*'), C(ATK10, '*'), C(RECOV10, '*'), C(RECOV10, '*'), C(RECOV10, '*'),
};
static const uint16_t steady[30] = {
	/* BN6's Extra preset (its second folder, a qualifier's prize) with its
	 * four Recov50 C made Recov30 L, the code of its HiCannons: Standard's
	 * shape a step up, its heals the folder's own (issue #865) */
	C(CANNON, 'A'), C(CANNON, 'B'), C(CANNON, 'C'), C(CANNON, '*'),
	C(HICANNON, 'L'), C(HICANNON, 'L'), C(HICANNON, 'L'), C(VULCAN2, 'D'), C(VULCAN2, 'D'), C(VULCAN2, 'D'),
	C(ENERGBOM, 'K'), C(ENERGBOM, 'K'), C(ENERGBOM, 'K'), C(ENERGBOM, 'K'),
	C(SWORD, 'S'), C(SWORD, 'S'), C(SWORD, 'S'), C(WIDESWRD, 'S'), C(WIDESWRD, 'S'), C(LONGSWRD, 'S'),
	C(DUBLSHOT, '*'), C(DUBLSHOT, '*'), C(RECOV30, 'L'), C(RECOV30, 'L'), C(RECOV30, 'L'), C(RECOV30, 'L'),
	C(AREAGRAB, 'S'), C(BUSTERUP, '*'), C(ATK10, '*'), C(ATK10, '*'),
};
static const uint16_t navis[30] = {
	/* BN6's Navi preset at a start's level: BlastMan, DiveMan and CircusMan
	 * at V1 for its EX three, each with small chips in his code (B, D, C)
	 * where the preset had rarity-3 blades; BblStar1, WhiCapsl and ComingRd
	 * to hold a foe for them, and Navi+20 for them alone */
	C(BLASTMAN, 'B'), C(DIVEMAN, 'D'), C(CRCUSMAN, 'C'),
	C(BBLSTAR1, 'B'), C(BBLSTAR1, 'B'), C(BBLSTAR1, 'B'), C(MINIBOMB, 'B'), C(MINIBOMB, 'B'), C(MINIBOMB, 'B'),
	C(CANNON, 'B'), C(CANNON, 'B'), C(CANNON, 'C'), C(CANNON, 'C'), C(VULCAN1, 'D'), C(VULCAN1, 'D'), C(VULCAN1, 'D'),
	C(RECOV10, 'D'), C(RECOV10, 'D'), C(RECOV10, '*'), C(RECOV10, '*'),
	C(WHICAPSL, '*'), C(WHICAPSL, '*'), C(AREAGRAB, '*'), C(AREAGRAB, '*'), C(COMINGRD, '*'),
	C(NAVI20, '*'), C(NAVI20, '*'), C(NAVI20, '*'), C(ATK10, '*'), C(ATK10, '*'),
};
/* (issue #865's archetypes, docs/game/meta/folders-measured.md: BN6's
 * rules verified in its battle code, docs/research/sources.md) */
static const uint16_t ember[30] = {
	/* grass first, then fire on it: a Fire hit on a foe on grass does
	 * double and burns the grass plain; WideBrn1 (FireBrn1 F G H) and
	 * FlmHook1 (FireHit1 D E F) in reach; little that reaches the back */
	C(GRASSEED, 'F'), C(GRASSEED, 'F'), C(GRASSEED, 'F'), C(GRASSEED, 'F'), C(GRASSEED, '*'),
	C(FIREBRN1, 'F'), C(FIREBRN1, 'F'), C(FIREBRN1, 'G'), C(FIREBRN1, 'H'), C(FIREBRN1, '*'),
	C(FIREHIT1, 'D'), C(FIREHIT1, 'E'), C(FIREHIT1, 'F'), C(FIREHIT1, 'F'),
	C(BURNSQR1, 'H'), C(BURNSQR1, 'H'),
	C(CANNON, '*'), C(CANNON, '*'), C(AIRSHOT, '*'), C(MINIBOMB, '*'), C(MINIBOMB, '*'),
	C(AREAGRAB, 'F'), C(AREAGRAB, 'F'), C(BARRIER, 'F'), C(BARRIER, 'F'),
	C(RECOV10, '*'), C(RECOV10, '*'), C(RECOV10, '*'), C(ATK10, '*'), C(ATK10, '*'),
};
static const uint16_t tide[30] = {
	/* Aqua in A and T: double on a Fire body; a bubble or an Aqua hit on ice
	 * holds a foe for the next shot; weak hits on the rest */
	C(TRNARRW1, 'A'), C(TRNARRW1, 'A'), C(TRNARRW1, 'A'), C(TRNARRW1, 'A'),
	C(BBLSTAR1, 'T'), C(BBLSTAR1, 'T'), C(BBLSTAR1, 'T'), C(BBLSTAR1, 'T'),
	C(ICESEED, 'A'), C(ICESEED, 'A'), C(ICESEED, '*'),
	C(CANNON, 'A'), C(CANNON, 'A'), C(CANNON, 'A'), C(CRAKSHOT, 'T'), C(CRAKSHOT, 'T'), C(CRAKSHOT, 'A'),
	C(AIRSHOT, '*'), C(AIRSHOT, '*'), C(MINIBOMB, '*'), C(MINIBOMB, '*'),
	C(AREAGRAB, '*'), C(AREAGRAB, '*'), C(BARRIER, 'A'), C(BARRIER, 'A'),
	C(RECOV10, 'A'), C(RECOV10, 'A'), C(RECOV10, 'A'), C(ATK10, '*'), C(ATK10, '*'),
};
static const uint16_t breaker[30] = {
	/* the panel game in A and B: AreaGrab takes the enemies' front column,
	 * CrakShot throws the panel before MegaMan (a hole on his own side),
	 * Geddon makes every empty panel a hole, both sides, for some ten
	 * seconds; SandWrm1 and the Cannons for the damage, little of it */
	C(AREAGRAB, 'B'), C(AREAGRAB, 'B'), C(AREAGRAB, 'B'), C(AREAGRAB, 'B'), C(AREAGRAB, '*'),
	C(CRAKSHOT, 'A'), C(CRAKSHOT, 'A'), C(CRAKSHOT, 'A'), C(CRAKSHOT, 'A'),
	C(GEDDON, 'A'), C(GEDDON, 'A'), C(SANDWRM1, 'A'), C(SANDWRM1, 'A'), C(SANDWRM1, 'A'),
	C(HOLYPANL, 'A'), C(HOLYPANL, 'B'),
	C(CANNON, 'A'), C(CANNON, 'A'), C(CANNON, 'B'), C(CANNON, 'B'), C(MINIBOMB, 'B'), C(MINIBOMB, 'B'), C(VULCAN1, 'B'), C(VULCAN1, 'B'),
	C(RECOV10, 'A'), C(RECOV10, 'A'), C(RECOV10, 'A'), C(RECOV10, 'A'), C(BARRIER, 'A'), C(ATK10, '*'),
};
#undef C

const uint16_t *meta_folder_chips(int folder) {
	switch (folder) {
	case FOLDER_BLADE: return blade;
	case FOLDER_STORM: return storm;
	case FOLDER_ZCANON: return zcanon;
	case FOLDER_BUSTING: return busting;
	case FOLDER_LEAN: return lean;
	case FOLDER_STEADY: return steady;
	case FOLDER_NAVI: return navis;
	case FOLDER_EMBER: return ember;
	case FOLDER_TIDE: return tide;
	case FOLDER_BREAKER: return breaker;
	default: return NULL;
	}
}

const uint16_t *meta_start_chips(int folder, int form) {
	static uint16_t own[XFOLDER_ENTRIES];
	int game = folder != FOLDER_STANDARD ? -1 : form == RUN_FORM_SOUL_BN5 ? XROM_BN5_DS_US : form == RUN_FORM_SOUL_BN4 ? XROM_BN4_RED_SUN_US : -1;
	if (game < 0) return meta_folder_chips(folder);
	return xfolder_start(game, own, NULL) ? own : NULL;
}

/* ---- the milestones a battle reaches (Z-Canon's and Busting's) ---- */

/* (BN6's Recovery chips, Recov10-Recov300 154-161, and DrkRecov 288, BN6's
 * DarkChip of the kind: BN5's map onto the same ids, xchips_registry.c) */
static bool recovery(int id) { return (id >= 154 && id <= 161) || id == 288; }

/* (BN6's Program Advances, and the registry's own: BN5's formed in BN6's
 * lists) */
static bool program_advance(int id) {
	const XChipReg *x = xreg_at(id);
	return (id >= BN6_PA_FIRST && id <= BN6_PA_LAST) || (x && x->how == XREG_PA);
}

/* (an act of the run, its cycle's too: an endless net's second act 1 is
 * another act) */
static int act_key(void) { return pacing_loop(run.depth) * PACING_ACTS + pacing_act(run.depth) + 1; }

/* (a Navi chip: BN6's own by number, Roll to Django3 221-280, and any
 * other by its record's family, the Gigas and the registry's among them) */
static bool navi_chip_id(int id) { return (id >= 221 && id <= 280) || chip_family(id) == CHIP_FAMILY_NAVI; }

bool meta_chip_watched(int id) { return recovery(id) || program_advance(id) || navi_chip_id(id); }

void meta_chip_used(int id, bool field) {
	bool advance = program_advance(id), navi = navi_chip_id(id);
	if (field && !run.home_depth && !jobs_due(&run.job, run.depth)) {
		if (recovery(id)) jobs_recovery(&run.job);
		jobs_combo(&run.job, advance, navi);
	}
	if (field && advance) achievement_earn(AC_ADVANCE);
	if (advance && !(profile.folder_feats & FEAT_PA)) {
		profile.folder_feats |= FEAT_PA;
		profile_save();
	}
	if (navi && !(profile.folder_feats & FEAT_NAVI)) {
		profile.folder_feats |= FEAT_NAVI;
		profile_save();
	}
	if (recovery(id) && (profile.recov_run != run.seed || profile.recov_act != act_key())) {
		profile.recov_run = run.seed;
		profile.recov_act = (uint8_t)act_key();
		profile_save();
	}
}

void meta_guardian_deleted(void) {
	/* (in HeatCross, or Beast Out in it: any guardian, the Secret Area's
	 * master too; kept, as the guardian's record keeps only its last
	 * battle) */
	if (heat_guardian() && !(profile.folder_feats & FEAT_HEAT_GUARDIAN)) {
		profile.folder_feats |= FEAT_HEAT_GUARDIAN;
		profile_save();
	}
	/* (an act's own guardian: the Secret Area's master ends no act) */
	if (run.side_kind == LAYER_SECRET) { achievement_earn(AC_SECRET); return; }
	if (profile.recov_run == run.seed && profile.recov_act == act_key()) return;
	achievement_earn(AC_DRY);
	if (profile.folder_feats & FEAT_DRY_ACT) return;
	profile.folder_feats |= FEAT_DRY_ACT;
	profile_save();
}

void meta_battle_won(int ground) {
	if (ground < 0 || ground > 3 || (profile.folder_feats & FEAT_THIN_GROUND)) return;
	profile.folder_feats |= FEAT_THIN_GROUND;
	profile_save();
}

/* (earned in any run; the profile's bit marks it as announced on a
 * summary, and keeps one opened under an older rule) */
bool meta_folder_open(int folder) {
	if (folder <= FOLDER_STANDARD || !meta_folder_exists(folder)) return folder == FOLDER_STANDARD;
	return (profile.folders_open >> folder & 1) || earned(folder);
}

/* (the Cross navis, HeatMan 1 .. ChargeMan 5, then Falzar's SpoutMan 6 ..
 * DustMan 10: rivals.sav keeps who fell) */
static bool cross_earned(int navi) { return navi >= 1 && navi <= META_CROSSES && rival(navi)->megaman_won > 0; }

/* the profile's bit of each Cross start announced */
static bool cross_told(int navi) { return navi <= 5 ? profile.crosses_open >> navi & 1 : profile.crosses_falzar >> (navi - 6) & 1; }
static void cross_tell(int navi) {
	if (navi <= 5) profile.crosses_open |= (uint8_t)(1u << navi);
	else profile.crosses_falzar |= (uint8_t)(1u << (navi - 6));
}

bool meta_cross_open(int navi) { return navi >= 1 && navi <= META_CROSSES && (cross_told(navi) || cross_earned(navi)); }

bool meta_form_open(int form) {
	if (form == RUN_FORM_CROSS) return true;
	if (form != RUN_FORM_SOUL_BN5 && form != RUN_FORM_SOUL_BN4) return false;
	return (profile.forms_open >> form & 1) || (form == RUN_FORM_SOUL_BN5 && profile.soul_taught);
}

int meta_form_best(int form) { return form >= 0 && form < (int)sizeof profile.form_best ? profile.form_best[form] - 1 : -1; }

void meta_soul_won(int form, int soul) {
	if (save_slot_weekly()) return;   /* (the week's net opens nothing: docs/game/meta/weekly-net.md) */
	int g = form == RUN_FORM_SOUL_BN5 ? 0 : form == RUN_FORM_SOUL_BN4 ? 1 : -1;
	if (g < 0 || soul < 1 || soul > 12 || (profile.souls_won[g] >> (soul - 1) & 1)) return;
	profile.souls_won[g] |= (uint16_t)(1u << (soul - 1));
	profile_save();
}

bool meta_soul_open(int form, int soul) {
	if (bn5_cross(soul) && form >= RUN_FORM_CROSS && form < RUN_FORMS) {
		if (!xrom_loaded(XROM_BN5_DS_US)) return false;
		if (soul == BN5_SOL) return meta_library_has(DJANGO) && meta_library_has(DJANGO_SP) && meta_library_has(DJANGO_DS);
		/* The real Bass alone. His first rematch is always SP, even
		 * if the Cybeast has never fallen (super_bass_form). */
		return rival(SUPER_BASS)->megaman_won >= 2;
	}
	int g = form == RUN_FORM_SOUL_BN5 ? 0 : form == RUN_FORM_SOUL_BN4 ? 1 : -1;
	return g >= 0 && soul >= 1 && soul <= 12 && (profile.souls_won[g] >> (soul - 1) & 1);
}

bool meta_endless_open(void) { return profile.short_wins > 0 || profile.nest_clears > 0; }

int meta_threat_open(void) { return profile.threat_open > THREAT_MAX ? THREAT_MAX : profile.threat_open; }

const char *meta_threat_rule(int rung) {
	static const char *const rules[THREAT_MAX] = {
		"Viruses a version stronger from act 2",
		"Heals only mid-act and before guardians",
		"Net Dealers charge half again",
		"Guardians at EX from act 2",
		"Servers may hold SP Navis from act 1",
		"Mystery Data holds chips, never zenny",
		"Chip Traders come half as often",
		"Guardian Data drafts two programs",
		"Guardian Data gives four HPMemory",
		"A second guardian waits below the short net's Nest",
	};
	return rung >= 1 && rung <= THREAT_MAX ? rules[rung - 1] : "";
}

const HelperInfo *meta_helper(int h) {
	/* (All *: every chip in *, the wildcard, so a hand takes any chips
	 * together and a Program Advance only its chips in their order,
	 * docs/game/meta/; issue #18, a player put off by hunting codes.
	 * BeastOut: BN6's own, from the first battle, once the endless Nest
	 * has fallen; issue #99) */
	static const HelperInfo helpers[HELPERS] = {
		{ "HP+", "Two more HPMemory at start", NULL },
		{ "Heals", "A heal Prog on every layer", NULL },
		{ "Gentle", "Gentler battles all along", NULL },
		{ "All *", "Every chip in *: any five go in a hand", "P.A.s from their chips in order" },
		{ "BeastOut", "BeastOut from the first battle", NULL },
	};
	return &helpers[h >= 0 && h < HELPERS ? h : 0];
}

/* (the endless net's own Nest cleared in any run: the profile counts each
 * Nest cleared as its checkpoint saves, a short net's win among them,
 * which short_wins counts apart; Bass's mark comes with the summary of a
 * run that went past one. A run given up for a NEW GAME counts too, as
 * the folders' and Crosses' milestones do) */
static bool beast_earned(void) { return (profile.marks & MARK_NEST) || profile.nest_clears > (int)profile.short_wins; }

bool meta_beast_open(void) { return (profile.beast & BEAST_OPEN) || beast_earned(); }

int meta_helpers_shown(void) { return meta_beast_open() ? HELPERS : HELPER_BEAST; }


#define ENDLESS_OPENED "the endless net"
static const char *said[6];
static uint16_t marks_new;
static char lines[6][48];
static int nsaid;

static void say(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
static void say(const char *fmt, ...) {
	if (nsaid >= 6) return;
	va_list ap;
	va_start(ap, fmt);
	vsnprintf(lines[nsaid], sizeof lines[nsaid], fmt, ap);
	va_end(ap);
	said[nsaid] = lines[nsaid];
	++nsaid;
}

/* (a chip id's byte in the profile: BN6's pack ids in `library`, the
 * extension's past them to 511 in `library_x`, ten bits' from 512 in
 * `library_w`) */
static uint8_t *library_byte(int id) {
	int low = 8 * (int)sizeof profile.library, mid = low + 8 * (int)sizeof profile.library_x;
	if (id <= 0 || id >= META_LIBRARY_IDS || id - mid >= 8 * (int)sizeof profile.library_w) return NULL;
	return id < low ? &profile.library[id / 8] : id < mid ? &profile.library_x[(id - low) / 8] : &profile.library_w[(id - mid) / 8];
}

bool meta_library_has(int id) {
	const uint8_t *b = library_byte(id);
	return b && (*b >> (id % 8) & 1);
}

bool meta_library_add(int id) {
	uint8_t *b = library_byte(id);
	if (!b || meta_library_has(id)) return false;
	*b |= (uint8_t)(1u << (id % 8));
	return true;
}

/* (a chip of class `cls` as meta_library_count counts it) */
static bool of_class(int id, int cls) {
	if (cls < 0) return chip_pool_class(id) >= 0 || chip_pool_older(id);
	return chip_pool_class(id) == cls;
}

int meta_library_count(int cls) {
	int n = 0;
	for (int id = 1; id < META_LIBRARY_IDS; ++id)
		if (meta_library_has(id) && of_class(id, cls)) ++n;
	return n;
}

bool meta_dark_way_open(void) { return (profile.marks & MARK_SECRET) != 0; }

/* ---- the Spins: one a run, found in the net (docs/game/meta/) ---- */

unsigned meta_spins(void) { return profile.spins & 0x3Fu; }

static uint32_t spin_hash(uint32_t k) { k ^= k >> 16; k *= 0x7FEB352Du; k ^= k >> 15; k *= 0x846CA68Bu; return k ^ (k >> 16); }

int meta_spin_colour(void) {
	/* (a run that found one keeps its colour: a checkpoint from before
	 * the find brings the same Spin back, not a second) */
	if (profile.spin_colour >= 1 && profile.spin_colour <= 6 && profile.spin_run == run.seed) return profile.spin_colour;
	int missing[6], n = 0;
	for (int c = 1; c <= 6; ++c)
		if (!(profile.spins >> (c - 1) & 1)) missing[n++] = c;
	return n ? missing[spin_hash(run.seed ^ 0x5B1Du) % (uint32_t)n] : 0;
}

int meta_spin_depth(void) { return 4 + (int)(spin_hash(run.seed) % 5u); }

bool meta_spin_here(void) {
	return run.side_kind == LAYER_NORMAL && run.depth == meta_spin_depth() && meta_spin_colour() > 0;
}

void meta_spin_found(int colour) {
	if (colour < 1 || colour > 6) return;
	profile.spins |= (uint8_t)(1u << (colour - 1));
	profile.spin_colour = (uint8_t)colour;
	profile.spin_run = run.seed;
	profile_save();
}

const char *meta_spin_name(int colour) {
	static const char *const names[7] = { "", "white", "yellow", "pink", "red", "blue", "green" };
	return colour >= 1 && colour <= 6 ? names[colour] : "";
}

int meta_vault_need(int depth) {
	/* (a run holds its starting folder's dozen and about twenty more: act
	 * 2's opens after a run or two, act 4's for a collector) */
	static const int need[] = { 30, 30, 60, 90 };
	int act = pacing_act(depth);
	return need[act < 3 ? act : 3];
}

/* The Library's count once the run's starting folder is in it: a fresh
 * profile's twelve starting chips read "Library 15 (+15)" after a run that
 * found three (session 77), counted from the run's begin, before its folder */
void meta_library_from_here(void) {
	uint16_t n = (uint16_t)meta_library_count(-1);
	if (profile.library_start == n && profile.library_run == run.seed) return;
	profile.library_start = n;
	profile.library_run = run.seed;
	profile_save();
}

int meta_library_new(void) {
	int n = meta_library_count(-1) - profile.library_start;
	return n > 0 ? n : 0;
}

static bool was_open;

bool meta_run_was_open(void) { return was_open; }

void meta_run_begun(void) {
	was_open = profile.gave_up || profile.run_open == RUN_OPEN;
	profile.gave_up = 0;
	profile.run_open = RUN_OPEN;
	battle_data_begin(run.seed);
	/* (the Battle Lab, by a run left without its end: sent with no word but Dad's mail) */
	if (battle_data_families_complete() >= DATA_LAB_OPENS) profile.lab_sent = 1;
	for (int f = 1; f < FOLDER_COUNT; ++f)
		if (earned(f)) profile.folders_open |= (uint16_t)(1u << f);
	for (int n = 1; n <= META_CROSSES; ++n)
		if (cross_earned(n)) cross_tell(n);
	if (beast_earned()) profile.beast |= BEAST_OPEN;
	/* (the Library as the run begins: the summary counts what it adds) */
	profile.library_start = (uint16_t)meta_library_count(-1);
	profile.library_run = run.seed;
	profile.played_run = run.seed;
	profile.played_frames = 0;
	profile_save();
	/* (its setup, for the anonymous statistics where the player said yes) */
	analytics_run_start();
}

/* a folder, once its milestone is reached in any run: open, and NEW in
 * the setup (`tell`: said on the summary too) */
static void open_folders(bool tell) {
	for (int f = 1; f < FOLDER_COUNT; ++f) {
		if ((profile.folders_open >> f & 1) || !earned(f)) continue;
		profile.folders_open |= (uint16_t)(1u << f);
		if (tell) say("the %s folder", meta_folder(f)->name);
		profile.setup_new |= SETUP_NEW_FOLDER;
	}
}

/* a Cross start, once its navi falls as a guardian */
static void open_crosses(bool tell) {
	for (int n = 1; n <= META_CROSSES; ++n) {
		if (cross_told(n) || !cross_earned(n)) continue;
		cross_tell(n);
		if (tell) say("the %s start", powers_cross_name(n));
		profile.setup_new |= SETUP_NEW_CROSS;
	}
}

/* the BeastOut helper, once the endless net's Nest falls: open, and NEW
 * on the setup's HELP page */
static void open_beast(bool tell) {
	if ((profile.beast & BEAST_OPEN) || !beast_earned()) return;
	profile.beast |= BEAST_OPEN;
	if (tell) say("%s", "the BeastOut start");
	profile.setup_new |= SETUP_NEW_HELP;
}

/* the Soul forms opened since the last summary: said, and NEW on the
 * setup's FORM row */
static void open_forms(bool tell) {
	for (int f = RUN_FORM_SOUL_BN5; f <= RUN_FORM_SOUL_BN4; ++f) {
		/* (a form opened while the forms stood behind a dev flag is said,
		 * and NEW, at the first summary or setup after) */
		if ((profile.forms_told >> f & 1) || !meta_form_open(f)) continue;
		profile.forms_told |= (uint8_t)(1u << f);
		if (tell) say("%s", meta_form_name(f));
		profile.setup_new |= SETUP_NEW_FORM;
	}
}

/* the setup's Partner row, once a run has won the BtlrCard: its viruses are
 * the player's in every run after it, and nothing else at a run's end says
 * so (23 December 2026: a player asked whether they are kept). Whoever has
 * brought one twice has long found the row */
static void open_partner(bool tell) {
	if ((profile.btlr_card & BTLR_CARD_TOLD) || !partner_next(0, 1, false)) return;
	profile.btlr_card |= BTLR_CARD_TOLD;
	for (int ai = 1; ai <= PARTNER_FAMILIES; ++ai)
		if (profile.den[ai].runs > 1) return;
	if (tell) say("%s", "a virus partner");
	profile.setup_new |= SETUP_NEW_PARTNER;
}

void meta_unlocks_unsaid(void) {
	open_partner(false);
	open_forms(false);
	open_folders(false);
	open_crosses(false);
	open_beast(false);
}

bool meta_setup_has_choice(void) {
	if (meta_endless_open() || meta_threat_open() > 0 || meta_beast_open() || partner_next(0, 1, false)) return true;
	for (int f = FOLDER_STANDARD + 1; f < FOLDER_COUNT; ++f)
		if (meta_folder_open(f)) return true;
	for (int n = 1; n <= META_CROSSES; ++n)
		if (meta_cross_open(n)) return true;
	return meta_form_open(RUN_FORM_SOUL_BN5) || meta_form_open(RUN_FORM_SOUL_BN4) ||
		meta_soul_open(RUN_FORM_CROSS, BN5_BASS_GOLD) || meta_soul_open(RUN_FORM_CROSS, BN5_SOL);
}

/* the title's marks the run over earned (meta.h; the summary's line
 * "Unlocked: Gregar's mark"), said after the setup's new options, which
 * matter more to the next run */
static void earn_marks(bool won) {
	static const struct { int bit; const char *what; } marks[] = {
		{ MARK_WIN, "Gregar's mark" }, { MARK_NEST, "Bass's mark" }, { MARK_SECRET, "the S mark" }, { MARK_THREAT, "ProtoMan's mark" },
		{ MARK_STD, "the STD COMP mark" }, { MARK_MEGA, "the MEGA COMP mark" }, { MARK_GIGA, "the GIGA COMP mark" },
	};
	/* (a Library class complete: every chip of it a run can hold) */
	bool comp[3];
	for (int c = 0; c < 3; ++c) comp[c] = chip_pool_class_count(c) > 0 && meta_library_count(c) >= chip_pool_class_count(c);
	for (unsigned i = 0; i < sizeof marks / sizeof *marks; ++i) {
		int b = marks[i].bit;
		bool earned = (b == MARK_WIN && won && run.mode == RUN_SHORT) ||
			(b == MARK_NEST && run.mode == RUN_ENDLESS && run.depth > CYCLE_LAYERS) ||
			(b == MARK_SECRET && run.secret_cleared) ||
			(b == MARK_THREAT && won && run.threat >= THREAT_MAX) ||
			(b == MARK_STD && comp[0]) || (b == MARK_MEGA && comp[1]) || (b == MARK_GIGA && comp[2]);
		if (!earned || (profile.marks & b)) continue;
		profile.marks |= (uint16_t)b;
		marks_new |= (uint16_t)b;
		say("%s", marks[i].what);
	}
}

void meta_run_over(bool won) {
	nsaid = 0;
	marks_new = 0;
	/* (the run's battle data on the families it deleted, battle_data.h; and
	 * the Battle Lab, which Dad's lab sends once it holds enough:
	 * docs/game/battle-lab.md, How it is earned) */
	partner_record(partner_run(), won ? PET_WON : PET_LOST);
	int data = battle_data_run_end();
	if (!profile.lab_sent && battle_data_families_complete() >= DATA_LAB_OPENS) {
		profile.lab_sent = 1;
		say("%s", "the Battle Lab");
	} else if (profile.lab_sent && data == 1) say("%s", "battle data on 1 family");
	else if (profile.lab_sent && data) say("battle data on %d families", data);
	/* the endless net, once a short one is won */
	if (won && run.mode == RUN_SHORT && !meta_endless_open()) { say("%s", ENDLESS_OPENED); profile.setup_new |= SETUP_NEW_NET; }
	if (won && run.mode == RUN_SHORT) {
		++profile.short_wins;
		achievement_win(run.folder, run.clock, run.threat);
	}
	/* the next threat rung, once the Nest falls on this one */
	/* (the best rung won with the run's form, the setup's FORM row's record) */
	if (won && run.form < sizeof profile.form_best && run.threat + 1 > profile.form_best[run.form]) profile.form_best[run.form] = (uint8_t)(run.threat + 1);
	if (won && run.threat >= meta_threat_open() && run.threat < THREAT_MAX) {
		profile.threat_open = (uint8_t)(run.threat + 1);
		static char rung[24];
		snprintf(rung, sizeof rung, "threat %d", run.threat + 1);
		say("%s", rung);
		profile.setup_new |= SETUP_NEW_THREAT;
	}
	/* (BeastOut before the rest: the endless Nest's, said where a summary
	 * has room for three) */
	open_beast(true);
	open_folders(true);
	meta_shelf_run_over();
	/* the Spin this run found (the NaviCust's, for good) */
	if (profile.spin_run == run.seed && profile.spin_colour >= 1 && profile.spin_colour <= 6) {
		static char spin[24];
		snprintf(spin, sizeof spin, "the %s Spin", meta_spin_name(profile.spin_colour));
		say("%s", spin);
	}
	open_crosses(true);
	open_forms(true);
	open_partner(true);
	earn_marks(won);
	/* (and MegaMan's colours for what it earned, the top rung's Hazard among
	 * them: docs/game/looks-earning.md, Earning; he says so at the next start) */
	unsigned colours = looks_milestones();
	for (int p = 0; p < LOOK_PALETTES; ++p)
		if (colours >> p & 1) say("the %s colors", looks_palette_name(p));
	profile_save();
}

uint16_t meta_marks_new(void) { return marks_new; }

void meta_endless_unsaid(void) {
	int kept = 0;
	for (int i = 0; i < nsaid; ++i) if (strcmp(said[i], ENDLESS_OPENED)) said[kept++] = said[i];
	nsaid = kept;
}

void meta_run_quiet(void) {
	nsaid = 0;
	marks_new = 0;
}

void meta_setup_describe(FILE *f, int net, int folder, int cross, int threat, int helpers, int extras_off) {
	fprintf(f, "net %s\nstartfolder %s\nstartcross %s\nthreat %d\nhelpers %d\nextrasoff %d\n", net == RUN_SHORT ? "short" : "endless",
		meta_folder(folder)->name, cross ? powers_cross_name(cross) : "none", threat, helpers, extras_off & ((1 << EXTRAS) - 1));
	/* (the Crosses CROSSSELECT offers now, their flags on: the run's, brought or won) */
	fprintf(f, "crossesheld");
	int n = 0;
	for (int c = 1; c <= META_CROSSES; ++c)
		if (powers_cross_owned(c)) fprintf(f, "%s%s", n++ ? "," : " ", powers_cross_name(c));
	fprintf(f, "%s\n", n ? "" : " none");
}

int meta_unlocked(const char **out, int max) {
	int n = nsaid < max ? nsaid : max;
	for (int i = 0; i < n; ++i) out[i] = said[i];
	return n;
}

const char *meta_next_goal(void) {
	static char goal[96];
	/* (the summary's information box: its words in meta_text.c) */
	if (!meta_endless_open()) return meta_goal_words(goal, sizeof goal, GOAL_ENDLESS, 0);
	/* (the shelf's rule: the hint while the folder is unheard, its milestone once heard) */
	for (int f = 1; f < FOLDER_COUNT; ++f)
		if (!meta_folder_open(f) && meta_folder(f)->opens)
			return meta_goal_words(goal, sizeof goal, meta_folder_state(f) == SHELF_HEARD ? GOAL_FOLDER : GOAL_FOLDER_HINT, f);
	bool cross = false;
	for (int n = 1; n <= META_CROSSES; ++n) cross |= meta_cross_open(n);
	if (!cross) return meta_goal_words(goal, sizeof goal, GOAL_CROSS, 0);
	if (meta_threat_open() < THREAT_MAX) return meta_goal_words(goal, sizeof goal, GOAL_THREAT, meta_threat_open());
	return NULL;
}
