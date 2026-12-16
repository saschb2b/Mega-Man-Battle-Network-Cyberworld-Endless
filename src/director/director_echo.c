/* A short record on the last climb, played back on the next Net.
 * docs/game/progression/structure.md, The last command. */
#include "director_echo.h"

#include <string.h>

#include "bn6_battle_loop.h"
#include "bn6_fields.h"
#include "boss.h"
#include "cinema.h"
#include "data.h"
#include "director_save.h"
#include "director_state.h"
#include "encounter.h"
#include "flags.h"
#include "group_pool.h"
#include "loot.h"
#include "net.h"
#include "save.h"
#include "script_kit.h"
#include "talk.h"

static struct {
	bool here, rebuilt, asking, playing, copied;
	const char *opening;
	int scene, beat, signature, voice;
	Rebuild plan;
	char front[24], ground[24];
} E;

static int foe_id(const GroupFam *pool, const GroupFill *g) { return pool[g->fam[0]].ver[g->ver[0]].id; }

static bool prepare(void) {
	const GroupFam *pool;
	int n = group_pool(&pool);
	FamilyMask met = FAMILY_MASK_NONE;
	for (int i = 0; i < 2; ++i) family_mask_add(&met, D.echo.met[i]);
	if (!group_rebuild(pool, n, run.depth, group_nets(), run.seed, met, &E.plan)) return false;
	E.signature = foe_id(pool, &E.plan.alone);
	enemy_name(foe_id(pool, &E.plan.pair[0]), E.front, sizeof E.front);
	enemy_name(foe_id(pool, &E.plan.pair[1]), E.ground, sizeof E.ground);
	return E.front[0] && E.ground[0] && strcmp(E.front, E.ground) != 0;
}

void echo_begin(void) {
	memset(&E, 0, sizeof E);
	echo_field_begin();
	if (run.mode != RUN_ENDLESS || run.side_kind != LAYER_NORMAL || layer.dark || dive_battles() || profile_run_seeded()) return;
	E.here = true;
	int pos = (run.depth - 1) % CYCLE_LAYERS;
	if (D.echo.count > ECHO_STEPS || D.echo.signal > ECHO_GROUND) D.echo = (EchoNote){ 0 };
	if (D.echo.depth != run.depth) {
		if (pos == 15 || pos == 16) D.echo = (EchoNote){ 0 };
		D.echo.ticks = 0;
		D.echo.depth = run.depth;
		if (!pos) D.echo.signal = ECHO_NONE;
	}
	E.beat = pos;
	if (pos < ARC_BEATS && run.depth > CYCLE_LAYERS && loot_arc && !(run.helpers & HELP_GENTLE))
		E.rebuilt = prepare();
	if (E.rebuilt) E.scene = ECHO_TRACE + pos;
	else if (profile.echo_depth && run.depth == profile.echo_depth) E.scene = ECHO_STOP;
	else if (profile.echo_depth && run.depth == profile.echo_depth + 1) E.scene = ECHO_STEP;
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
	} else if (flag_get(LAYER_ECHO_FLAG)) E.voice = ECHO_REPLAY;
	else if (E.voice == ECHO_REPLAY) E.voice = ECHO_LIVE;
}

void echo_encounter(Encounter *e) {
	if (!E.rebuilt || D.battles || loot_groups_always || !loot_arc) return;
	group_rebuild_battle(&E.plan, D.echo.signal == ECHO_GROUND, E.beat, e);
}

/* Read the formation that started, including a battle owed at the exit,
 * before the director rolls another. A challenge can never answer it. */
void echo_battle_end(bool won) {
	if (!E.here || D.battles != 1) return;
	if (E.beat == 16 && D.next.nfoes == 2) {
		for (int i = 0; i < 2; ++i) D.echo.met[i] = (uint8_t)D.next.foes[i].family;
	}
	if (!E.rebuilt || E.beat != ARC_ALONE || D.next.arc_beat != ARC_ALONE + 1 || !D.next.nobj) return;
	D.echo.ticks = 0;
	D.echo.signal = won && emu_read16(BN6_BATTLE_FIND) ? ECHO_ASK : ECHO_BROKEN;
}

bool echo_pending(void) {
	return E.rebuilt && E.beat == ARC_ALONE && (D.echo.signal == ECHO_ASK || D.echo.signal == ECHO_BROKEN);
}

/* The question defaults to No. Keep it due until its chat closes, so a
 * quit during it resumes before the question and asks again. */
static void answer(void) {
	if (E.asking) {
		if (talk_busy()) return;
		D.echo.signal = flag_get(LAYER_ECHO_FLAG) ? ECHO_GROUND : ECHO_FRONT;
		flag_clear(LAYER_ECHO_FLAG);
		D.echo.ticks = 0;
		E.asking = false;
		return;
	}
	if (!echo_pending()) return;
	if (emu_battle_forcing() || !talk_due_now()) return;
	if (D.echo.signal == ECHO_BROKEN) {
		if (talk_start(echo_lost(), FACE_MEGAMAN)) D.echo.signal = ECHO_LOST;
		return;
	}
	flag_clear(LAYER_ECHO_FLAG);
	E.asking = talk_ask(echo_received(E.front, E.ground), FACE_MEGAMAN, echo_question(), LAYER_ECHO_FLAG);
}

bool echo_core(void) {
	return E.here && run.depth == 2 * CYCLE_LAYERS && loot_arc && !(run.helpers & HELP_GENTLE);
}

bool echo_copied_face(void) { return E.copied; }

void echo_update(void) {
	E.copied = false;
	if (!E.here || D.warping || D.area_card || cinema_busy() || boss_cinematic()) return;
	transmission();
	if (E.rebuilt && E.beat == ARC_ALONE) answer();
	if (E.scene != ECHO_CORE && echo_core() && boss_done() && !D.after_call) {
		E.scene = ECHO_CORE;
		D.echo.ticks = 0;
	}
	/* A recording from home plays both sides of the call. When Lan
	 * gets through to the other MegaMan, only his replies are copies. */
	if (talk_busy() && (E.rebuilt || E.scene == ECHO_CORE))
		E.copied = (E.scene == ECHO_TRACE && E.voice == ECHO_REPLAY) || flag_get(LAYER_ECHO_FACE_FLAG);
	echo_field_update(E.scene, E.voice, E.asking);
}

void echo_describe(FILE *f) {
	static const char *const scene[] = { "none", "trace", "near", "together", "stop", "step", "core" };
	static const char *const signal[] = { "none", "broken", "ask", "lost", "front", "ground" };
	if (!E.here || D.town) return;
	fprintf(f, "echo %s\nechosteps %d\nechosignal %s\n", scene[E.scene], D.echo.count, signal[D.echo.signal]);
	static const char *const voice[] = { "none", "recorded", "live" };
	int path = echo_field_path();
	fprintf(f, "echovoice %s\nechopath %s\n", voice[E.voice], path < 0 ? "left" : path > 0 ? "right" : "none");
	fprintf(f, "echoface %s\n", E.copied ? "copy" : "normal");
	if (E.rebuilt) fprintf(f, "echoescorts %s / %s\n", E.front, E.ground);
}
