/* A short record on the last climb, played back on the next Net.
 * docs/game/progression/structure.md, The last command. */
#include "director_echo.h"

#include <string.h>

#include "battle_floor.h"
#include "bn6_battle_loop.h"
#include "bn6_fields.h"
#include "boss.h"
#include "boss_stage.h"
#include "camp.h"
#include "cinema.h"
#include "data.h"
#include "director_save.h"
#include "director_state.h"
#include "encounter.h"
#include "flags.h"
#include "group_pool.h"
#include "liberation.h"
#include "loot.h"
#include "net.h"
#include "save.h"
#include "script_kit.h"
#include "talk.h"

static struct {
	bool here, rebuilt, playing, copied, strange, greeted;
	const char *opening;
	int scene, beat, signature, voice;
	Rebuild plan;
	EndlessRoll roll;
	char front[ROM_NAME], ground[ROM_NAME];
} E;

static int foe_id(const GroupFam *pool, const GroupFill *g) { return pool[g->fam[0]].ver[g->ver[0]].id; }

static bool prepare(void) {
	const GroupFam *pool;
	int n = group_pool(&pool);
	FamilyMask met = FAMILY_MASK_NONE;
	for (int i = 0; i < 2; ++i) family_mask_add(&met, D.echo.met[i]);
	family_mask_add(&met, D.echo.third);
	if (!group_rebuild(pool, n, run.depth, group_nets(), run.seed, met, &E.plan)) return false;
	E.signature = foe_id(pool, &E.plan.alone);
	enemy_name(foe_id(pool, &E.plan.pair[0]), E.front, sizeof E.front);
	enemy_name(foe_id(pool, &E.plan.pair[1]), E.ground, sizeof E.ground);
	return E.front[0] && E.ground[0] && strcmp(E.front, E.ground) != 0;
}

void echo_begin(void) {
	memset(&E, 0, sizeof E);
	echo_field_begin();
	rescue_begin();
	if (run.mode != RUN_ENDLESS || run.side_kind != LAYER_NORMAL || dive_battles() || profile_run_seeded()) return;
	/* (whoever came up has this one to themselves: boss_caller.c) */
	if (caller_here() || caller_ahead()) return;
	E.here = true;
	int pos = (run.depth - 1) % CYCLE_LAYERS;
	if (D.echo.count > ECHO_STEPS || D.echo.signal > ECHO_GROUND) D.echo = (EchoNote){ 0 };
	if (D.echo.depth != run.depth) {
		if (pos == 15 || pos == 16) D.echo = (EchoNote){ .rescue = D.echo.rescue, .stranger = D.echo.stranger };
		D.echo.ticks = 0;
		D.echo.defeated = 0;
		D.echo.depth = run.depth;
		if (!pos) D.echo.signal = ECHO_NONE;
	}
	E.beat = pos;
	/* A voice taken by the core cannot make the call home. A later
	 * rebuild can still make another copy from a fresh walk. */
	if (D.echo.rescue.stage == RESCUE_TAKEN && run.depth > profile_loss().depth) return;
	if (!layer.dark && pos < ARC_BEATS && run.depth > CYCLE_LAYERS && loot_arc && !(run.helpers & HELP_GENTLE))
		E.rebuilt = prepare();
	if (E.rebuilt) E.scene = ECHO_TRACE + pos;
	else if (run.depth == profile_loss().depth) E.scene = ECHO_STOP;
	else if (run.depth == profile_loss().depth + 1 && rescue_saved()) E.scene = ECHO_STEP;
}

int echo_signature(void) { return E.rebuilt ? E.signature : -1; }

void echo_arrival_words(void) { E.opening = echo_arrival(E.beat, E.front, E.ground); }

/* Let the game's page breaks time the cut. Nothing advances while
 * the player stays on a line, even with text set to instant. */
bool echo_start_arrival(void) {
	if (!E.opening) return talk_start(D.beat, FACE_MEGAMAN);
	static TextArchive a;
	ta_begin(&a);
	int i = ta_script(&a);
	bool first = true;
	ta_flag_set(&a, LAYER_ECHO_FLAG);
	ta_pages(&a, E.opening, FACE_MEGAMAN, &first);
	ta_flag_clear(&a, LAYER_ECHO_FLAG);
	ta_pages(&a, D.beat, FACE_MEGAMAN, &first);
	ta_end(&a);
	if (!talk_archive(&a, i)) return false;
	E.opening = NULL;
	E.playing = true;
	return true;
}

static void transmission(void) {
	if (!E.playing) return;
	if (!talk_busy()) {
		flag_clear(LAYER_ECHO_FLAG);
		E.playing = false;
		E.voice = ECHO_QUIET;
		if (run.depth == ECHO_PROMISE && !other_voice()) camp_story_promised();
	} else if (flag_get(LAYER_ECHO_FLAG)) E.voice = ECHO_REPLAY;
	else if (E.voice == ECHO_REPLAY) E.voice = ECHO_LIVE;
}

void echo_encounter(Encounter *e) {
	if (!E.here || layer.dark || run.depth <= CYCLE_LAYERS || (run.helpers & HELP_GENTLE) || loot_groups_always || !loot_arc) return;
	const GroupFill *promised = NULL;
	if (E.rebuilt && D.echo.rescue.stage != RESCUE_TAKEN && !D.battles) {
		bool swap = D.echo.signal == ECHO_GROUND;
		group_rebuild_battle(&E.plan, swap, E.beat, e);
		if (E.beat == ARC_ALONE || run.depth <= 2 * CYCLE_LAYERS) return;
		if (E.beat == ARC_PAIR) promised = &E.plan.pair[swap];
	}
	group_endless_battle(D.battles, promised, &E.roll, e);
}

/* Read the formation that started, including a battle owed at the exit,
 * before the director rolls another. A challenge can never answer it. */
void echo_battle_end(bool won) {
	if (!E.here || layer.dark) return;
	rescue_battle_end(won);
	if (D.battles != 1) return;
	if (E.beat == 16) {
		uint8_t family[3] = { 0 };
		for (int i = 0, n = 0; i < D.next.nfoes && n < 3; ++i)
			if (D.next.foes[i].kind == FOE_VIRUS) family[n++] = (uint8_t)D.next.foes[i].family;
		memcpy(D.echo.met, family, sizeof D.echo.met);
		D.echo.third = family[2];
	}
	if (!E.rebuilt || D.echo.rescue.stage == RESCUE_TAKEN || E.beat != ARC_ALONE || D.next.arc_beat != ARC_ALONE + 1 || !D.next.nobj) return;
	D.echo.ticks = 0;
	D.echo.signal = won && emu_read16(BN6_BATTLE_FIND) ? ECHO_HEARD : ECHO_BROKEN;
}

static bool call_due(void) {
	return E.rebuilt && E.beat == ARC_ALONE && (D.echo.signal == ECHO_HEARD || D.echo.signal == ECHO_BROKEN);
}

bool echo_pending(void) { return call_due() || (E.here && rescue_pending()); }

bool echo_calls(void) { return E.here && rescue_calls(); }
bool echo_quiet(void) { return !E.here || (E.scene == ECHO_HIDDEN && !E.rebuilt && !echo_calls()); }

/* The two warn each other. When the signal gets through he can cover
 * MegaMan's side. The first fight already decided whether he heard. */
static void answer(void) {
	if (emu_battle_forcing() || !talk_due_now()) return;
	bool heard = D.echo.signal == ECHO_HEARD;
	if (talk_start(heard ? echo_received(E.front, E.ground) : echo_lost(), FACE_MEGAMAN)) {
		D.echo.signal = heard ? ECHO_GROUND : ECHO_LOST;
		D.echo.ticks = 0;
	}
}

bool echo_core(void) {
	return E.here && D.echo.rescue.stage != RESCUE_TAKEN && run.depth == 2 * CYCLE_LAYERS && loot_arc && !(run.helpers & HELP_GENTLE);
}

bool echo_copied_face(void) { return E.copied || ambush_face(); }
bool echo_strange_face(void) { return E.strange || ambush_corrupt(); }

/* At an act's last exit, its guardian down and all said: he walks out of
 * the second Nest with them, or waits there where this run got him back
 * (docs/game/both-of-them.md), and comes home with them. */
static void way_home(void) {
	if (!boss_done() || D.after_call) return;
	bool back = rescue_saved() || D.echo.rescue.stage == RESCUE_FREED;
	int scene = echo_core() ? ECHO_CORE : back && other_waits() && guardian_leads_home() ? ECHO_WAITS : E.scene;
	if (scene != E.scene) {
		E.scene = scene;
		D.echo.ticks = 0;
	}
	D.other_comes = other_waits() && scene >= ECHO_CORE;
}

static void greets(void) {
	if (E.scene != ECHO_WAITS || E.greeted || !echo_field_shows() || emu_battle_forcing() || !talk_due_now()) return;
	E.greeted = talk_start(other_exit_words(D.echo.rescue.stage == RESCUE_FREED), FACE_MEGAMAN);
}

void echo_leaves(void) {
	if (E.here && D.warping && E.scene == ECHO_WAITS) echo_field_leaves();
}

void echo_update(void) {
	/* (the story's calls come on any layer, layer_story.c; on a Glitch layer
	 * that flag is its copy's) */
	int who = talk_busy() && run.side_kind == LAYER_NORMAL ? talk_voice() : 0;
	E.strange = who == 'V';
	E.copied = who != 0;
	if (D.warping || D.area_card || cinema_busy() || boss_cinematic() || lib_on()) return;
	layer_story_parts();
	if (!E.here) return;
	transmission();
	if (call_due()) answer();
	way_home();
	greets();
	/* Let the first meeting finish first. A dark layer gives the player
	 * back after the mission. On a Nest the rescue precedes its guardian. */
	bool wait = D.beat[0] || (D.after_call && boss_done()) || (E.scene == ECHO_TRACE && floor_owed());
	int call = rescue_update(wait);
	/* A recording from home plays both sides of the call. When Lan
	 * gets through to the other MegaMan, only his replies are copies. */
	if (talk_busy() && (E.rebuilt || E.scene >= ECHO_CORE || call)) {
		bool recorded = E.scene == ECHO_TRACE && E.voice == ECHO_REPLAY;
		E.strange = who == 'V' || (recorded && other_voice());
		E.copied = E.strange || recorded || who;
	}
	echo_field_update(E.scene, E.voice, call);
}

void echo_describe(FILE *f) {
	static const char *const scene[] = { "none", "trace", "near", "together", "stop", "step", "core", "waits" };
	static const char *const signal[] = { "none", "broken", "heard", "lost", "front", "ground" };
	if (D.town) return;
	fprintf(f, "echoface %s\n", E.strange ? "voice" : E.copied ? "copy" : "normal");
	if (!E.here) return;
	fprintf(f, "echo %s\nechosteps %d\nechosignal %s\n", scene[E.scene], D.echo.count, signal[D.echo.signal]);
	static const char *const voice[] = { "none", "recorded", "live" };
	fprintf(f, "echovoice %s\n", voice[E.voice]);
	rescue_describe(f);
	if (D.echo.met[0]) fprintf(f, "remembered %u+%u+%u\n", D.echo.met[0], D.echo.met[1], D.echo.third);
	if (E.roll.fill.n) fprintf(f, "formation %s\nformationcount %d\n", group_template_name(E.roll.fill.template), E.roll.fill.n);
	if (E.rebuilt) fprintf(f, "echoescorts %s / %s\n", E.front, E.ground);
}
