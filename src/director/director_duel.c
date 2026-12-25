/* The rival's duel on a layer (docs/game/rival.md): its squad and ProtoMan's
 * time, rolled aside from the layer's own rolls, the official gate's
 * opening, a CONTINUE's duel as it was, and the verdict. */
#include "director_duel.h"

#include <stdio.h>

#include "bn6_sound.h"
#include "data.h"
#include "debug.h"
#include "director.h"
#include "director_folder.h"
#include "director_state.h"
#include "duel_words.h"
#include "footing.h"
#include "forms.h"
#include "game.h"
#include "loot.h"
#include "pacing.h"
#include "save.h"

/* Whether this run's duel on this layer is fought (the profile keeps the
 * last one's layer). */
bool duel_fought(void) {
	return run.side_kind == LAYER_NORMAL && profile.duel_depth == run.depth && profile.duel_run == run.seed;
}

/* ProtoMan's duel as a CONTINUE finds it: Chaud's call, made before the
 * save, not made again (every CONTINUE on a duel layer had replayed it,
 * after the duel too); and a duel fought after the checkpoint stays
 * fought, ProtoMan gone as he goes when it begins (its choice made), the
 * gate beside him as the verdict left it (issue #20: a CONTINUE met him
 * again, and each duel won anew counted in the record). */
void resume_duel(void) {
	if (flag_get(LAYER_DUEL_CALLED_FLAG)) D.duel_call_due = false;
	if (!duel_fought()) return;
	for (int i = 0; i < D.objs.nchoices; ++i)
		if (D.objs.choice[i].type == OBJ_DUEL) flag_set(D.objs.choice[i].flag);
	if (profile.duel_beat && layer_objs_official_level && rival_clearance() >= layer_objs_official_level) flag_set(LAYER_CLEARED_FLAG);
	D.duel_call_due = false;
}

/* Whether Chaud has called Lan before this layer's call (docs/game/rival.md,
 * Chaud's call): a duel in the record, or a call of his this profile has
 * heard, kept as it played (director.c's rival_update). (The record alone
 * missed a call heard and never raced, session 76; the depth a run reached
 * counted a test start's, dropped in at layer 4 or 7 and deleted before
 * any call, and his first call ever opened "it's Chaud again", session 77.) */
bool duel_called_before(void) {
	return profile.duel_won + profile.duel_lost || (profile.heard & HEARD_CHAUD);
}

/* Whether ProtoMan's duel stands on the layer. */
bool duel_layer(void) {
	for (int i = 0; i < layer.nobj; ++i)
		if (layer.obj[i].type == OBJ_DUEL) return true;
	return false;
}

/* The layer's official gate open where Chaud's clearance reaches its level
 * (the pick reads LAYER_CLEARED_FLAG, docs/game/rival.md); the one beside
 * ProtoMan's duel opens to its winner alone, as the duel is won, and stays
 * as a CONTINUE (`resumed`) finds it (a playtester with the clearance found
 * it open before the duel, which then paid nothing but the record). Where
 * his netbattle waits for a later act, there is no duel to win: the
 * clearance's, as elsewhere. */
void official_sync(bool resumed) {
	if (duel_layer() && !layer_objs_duel_later) {
		if (!resumed) flag_clear(LAYER_CLEARED_FLAG);
		return;
	}
	if (layer_objs_official_level && rival_clearance() >= layer_objs_official_level) flag_set(LAYER_CLEARED_FLAG);
	else flag_clear(LAYER_CLEARED_FLAG);
}

/* the last verdict this game gave, for the state: beat (his time, and on
 * the second rung unhit), slow, tie, hit (in time but hit on the second rung),
 * lost (the battle itself), none yet */
static const char *verdict_said = "none";

/* The rival in the state's words (director_describe's; tests/scenarios
 * reads them): the layer's duel (none, waiting, on, fought), its rung, its
 * squad (each foe its family and version), the record, what his respect has
 * opened, whether Chaud has called before, and the last verdict. Reads
 * alone. */
void duel_describe(FILE *f) {
	fprintf(f, "duel %s\n", D.duel ? "on" : !duel_layer() ? "none" : duel_fought() ? "fought" : "waiting");
	if (duel_layer()) {
		fprintf(f, "rung %d\nduelsquad", layer_objs_duel_rung);
		for (int i = 0; i < D.duel_enc.nfoes; ++i) fprintf(f, " %d/%d", D.duel_enc.foes[i].family, D.duel_enc.foes[i].version);
		fprintf(f, "\n");
	}
	if (D.duel && layer_objs_duel_rung == 1) fprintf(f, "duelhit %s\n", D.duel_hit ? "yes" : "no");
	fprintf(f, "duelswon %d\nduelslost %d\nclearance %d\nchaud %s\nverdict %s\n", profile.duel_won, profile.duel_lost, rival_clearance(),
		duel_called_before() ? "known" : "new", verdict_said);
	duel_card_describe(f);
}

/* The rival's time to beat for a squad of `hp` (docs/game/rival.md): four
 * seconds and one for every twenty HP, eight percent faster for every two
 * duels ProtoMan has lost (a rung's round), never under six tenths of it. */
static int duel_frames(int hp) {
	/* (loose at first: a playtester's act 1 hand took 27.5 s to ProtoMan's
	 * 11, and a good hand should beat the first rung) */
	double t = (4.0 + hp / 20.0) * 60.0, k = 1.0;
	for (int i = 0; i < profile.duel_won / 2; ++i) k *= 0.92;
	if (k < 0.6) k = 0.6;
	return (int)(t * k);
}

/* A race's squad holds no virus that decides when it can be hit: BN6's
 * Quaker, and BN5's Powie, two seconds on its panel between jumps (two
 * hops in its own area, then a crush onto MegaMan's panel), out of reach
 * in the air each time, on BN5's own timer (tools/xdiff.py powie_v1). */
#define FAMILY_QUAKER 6   /* (the families are BN6's sprite categories less 0x0E) */
#define FAMILY_POWIE 34   /* (BN5's AI 2, moved in as AI 34: docs/multirom/families.md) */
static bool duel_race_fair(const Encounter *e, int rung) {
	/* (the race without a hit: none whose traps he slides into, footing.h; a player's was lost to WuNote's bushes on ice) */
	if (rung == 1 && footing_traps(e)) return false;
	for (int i = 0; i < e->nfoes; ++i)
		if (e->foes[i].kind == FOE_VIRUS && (e->foes[i].family == FAMILY_QUAKER || e->foes[i].family == FAMILY_POWIE)) return false;
	return true;
}

static int encounter_hp(const Encounter *e) {
	int total = 0;
	for (int i = 0; i < e->nfoes; ++i) {
		const Foe *f = &e->foes[i];
		if (f->kind == FOE_ROCK) continue;
		int id = f->id >= 0 ? f->id : enemy_id(f->kind == FOE_NAVI ? 1 : 0, f->family, f->version), hp = 0, dmg = 0;
		if (id >= 0 && enemy_stats(id, &hp, &dmg)) total += hp;
	}
	return total;
}

/* The rival's duel on the layer being built (docs/game/rival.md): its squad,
 * rolled aside from the layer's own rolls, and ProtoMan's time for it. The
 * squad is the layer seed's alone, not the last battles fought: they steer
 * a random battle away from their viruses, and a CONTINUE brings them back
 * as the quit left them, not as MegaMan arrived (a playtester's ProtoMan
 * "busted a pair of viruses here in 0:12.00", and after a CONTINUE on the
 * same layer three in 0:14.50, session 64). Its rung and time read the
 * record, which only a duel's verdict moves, and the layer's duel is done
 * after one (issue #20). */
void duel_roll(void) {
	uint32_t saved = rng_state();
	LootMemory fought, none = LOOT_MEMORY_NONE;
	loot_memory(&fought);
	loot_memory_set(&none);
	rng_seed(run.layer_seed ^ 0xD0E15EEDu);
	/* (rung 2: no race, ProtoMan himself, from the third act, where
	 * MegaMan can stand his hits: his attacks are his 1800 HP version's,
	 * his HP the act's guardian band at most; before it, he names the act) */
	layer_objs_duel_rung = profile.duel_won % 3;
	layer_objs_duel_later = layer_objs_duel_rung == 2 && pacing_loop(run.depth) == 0 && pacing_act(run.depth) < 2;
	/* (a race's squad is one of the act's own battles: its time is the
	 * test, not its strength; one above the band deleted a playtester at
	 * 100 of 140 HP on layer 2, his run over) */
	D.duel_enc = layer_objs_duel_rung == 2 ? make_boss(run.depth, run.biome, 11) : make_encounter(run.depth, run.biome, ENC_NORMAL);
	/* (the netbattle to BN6's Showdown, a battle theme no other battle of a run plays: the rivalry's top rung
	 * sounds like none of its races, docs/multirom/bn6-gaps.md, Music) */
	if (layer_objs_duel_rung == 2) D.duel_enc.song = BN6_SONG_SHOWDOWN;
	/* (and none a race can't hurry: a Quaker is out of reach in the air
	 * until it lands, so the clock times its hops, not the player; three of
	 * a playtester's four duels were Quakers, "a Quaker lottery"; and two
	 * of BN5's Powies made another's act 1 race "mostly luck", session 76) */
	for (int tries = 0; layer_objs_duel_rung != 2 && tries < 8 && !duel_race_fair(&D.duel_enc, layer_objs_duel_rung); ++tries)
		D.duel_enc = make_encounter(run.depth, run.biome, ENC_NORMAL);
	layer_objs_duel_foes = 0;
	for (int i = 0; i < D.duel_enc.nfoes; ++i)
		if (D.duel_enc.foes[i].kind == FOE_VIRUS) ++layer_objs_duel_foes;
	if (emu_debug_on()) {
		fprintf(stderr, "duel squad (rung %d):", layer_objs_duel_rung);
		for (int k = 0; k < D.duel_enc.nfoes; ++k) fprintf(stderr, " %d/%d/%d", D.duel_enc.foes[k].kind, D.duel_enc.foes[k].family, D.duel_enc.foes[k].version);
		fprintf(stderr, "\n");
	}
	/* (the netbattle's ProtoMan: half the act's guardian band's top at
	 * most, as his attacks stay his 1800 HP version's, ten times a
	 * guardian's damage a second: at the top, 1000 in act 3, a playtester's
	 * MegaMan ran after one hand, docs/game/rival.md) */
	int lo, hi;
	pacing_guardian_band(pacing_act(run.depth), &lo, &hi);
	D.duel_cap = layer_objs_duel_rung == 2 && pacing_loop(run.depth) == 0 ? hi / 2 : 0;
	/* (his time a time he ran, to the hundredth, give or take half a
	 * second, the same on average: flat seconds, 0:10.00 and 0:11.00, read
	 * as made up beside a playtester's 0:20.85, session 76; rolled after
	 * the squad, which stays the seed's) */
	int jitter = rng_range(0, 59) - 30;
	loot_memory_set(&fought);
	rng_restore(saved);
	layer_objs_duel_frames = duel_frames(encounter_hp(&D.duel_enc)) + jitter;
	D.duel_call_due = true;
}

/* A race lost to deletion skips the conversation on the field. */
void duel_deleted(void) {
	profile.duel_lost++;
	profile.duel_last = (DuelFinish){ .result = DUEL_DELETED };
	profile_save();
}

/* The movie can show the result before Chaud records it on the field. */
DuelFinish director_duel_finish(bool won, bool spared) {
	int rung = layer_objs_duel_rung;
	if (rung == 2) return (DuelFinish){ .result = won ? DUEL_VICTORY : spared ? DUEL_STOPPED : DUEL_WITHDREW };
	if (!won) return (DuelFinish){ .result = DUEL_RAN };
	int mine = D.duel_time, his = layer_objs_duel_frames;
	int result = mine > his ? DUEL_SLOW : mine == his ? DUEL_TIED :
		rung == 0 ? DUEL_FASTER : D.duel_hit ? DUEL_HIT : DUEL_CLEAN;
	return (DuelFinish){ .mine = (uint32_t)mine, .his = (uint32_t)his, .result = (uint8_t)result };
}

/* Keep one result for the call, the PET and the decision about the gate.
 * The checkpoint's own flags stay local to its run (issue #20). */
void duel_verdict(bool won, bool spared) {
	D.duel = false;
	int rung = layer_objs_duel_rung, before = rival_clearance();
	int previous = profile.duel_last.result;
	profile.duel_last = director_duel_finish(won, spared);
	int result = profile.duel_last.result;
	bool beat = result == DUEL_FASTER || result == DUEL_CLEAN || result == DUEL_VICTORY;
	verdict_said = beat ? "beat" : !won ? "lost" : result == DUEL_HIT ? "hit" : result == DUEL_TIED ? "tie" : "slow";
	if (beat) profile.duel_won++;
	else profile.duel_lost++;
	profile.duel_run = run.seed;
	profile.duel_depth = (uint16_t)run.depth;
	profile.duel_beat = beat;
	int after = rival_clearance();
	if (after > before && after == 1) profile.tag_taught = 1;
	runlog_choice(rung == 2 ? CHOICE_NETBATTLE : CHOICE_DUEL);
	if (beat) runlog_choice(rung == 2 ? CHOICE_NETBATTLE_WON : CHOICE_DUEL_WON);
	profile_save();
	D.duel_opened = beat && layer_objs_official_level && after >= layer_objs_official_level;
	if (D.duel_opened) flag_set(LAYER_CLEARED_FLAG);
	verdict_words(D.duel_verdict, sizeof D.duel_verdict, previous, after > before);
	/* (a form run: the netbattle won pays ProtoMan's kind, issue #774) */
	if (beat && rung == 2) forms_rival_pay(D.duel_verdict, sizeof D.duel_verdict);
	D.duel_verdict_due = true;
}
