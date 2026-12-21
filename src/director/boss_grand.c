/* The super bosses' staging, after BN6's own scenes for Bass and the
 * Cybeast (bn6f's cutscenes before their battles; docs/game/bosses/super-bosses.md, Super
 * bosses). Bass's stone cracks in silence. The Nest shakes with a
 * rumble every 32 frames until the white, then the Cybeast rears and
 * roars. The older Net's legends keep their own beams and timing. */
#include "boss_grand.h"

#include <stdio.h>

#include "bn6.h"
#include "boss_actor.h"
#include "boss_stage.h"
#include "cinema.h"
#include "emu.h"
#include "flags.h"
#include "gamecall.h"
#include "gfx.h"
#include "guardians.h"
#include "legend.h"
#include "run.h"
#include "super_lines.h"
#include "talk.h"

#define RUMBLE_EVERY  32    /* BN6's own: its cutscenes shake and rumble every 0x20 frames */
#define QUAKE_EVERY   150   /* the approach's tremors before the Cybeast */
#define REMATCH_SKIP  40    /* leave time to see the stone start to crack */

/* The entrance's beats, at frames of the first meeting's */
enum {
	T_RUMBLE = 20,     /* the first rumble; then every RUMBLE_EVERY, five in all */
	T_SEAL = 100,      /* Bass's stone shakes and cracks */
	T_WHITE = 160,     /* the fade to white, with its sound: in 12 frames, held 40, out 24 */
	T_APPEAR = 172,    /* in the white: he stands there, the stone in pieces */
	T_PRELUDE = 212,   /* the prelude, as the white lifts */
	T_POSE = T_APPEAR + GREGAR_ROAR,      /* the white gone, his pose: Bass's cloak, the beast's roar */
	T_CARD = 276,      /* his title card */
};

static struct {
	GuardianStage g;
	uint32_t archive;
	bool rematch;      /* battled in any run before: the entrance cut short */
	int k;             /* the entrance's frame, at the first meeting's (enum above) */
	bool faded;        /* the theme faded on the approach */
	int quake;         /* frames to the next tremor */
} G;

void grand_begin(uint32_t archive, const GuardianStage *g) {
	G.g = *g;
	G.archive = archive;
	G.rematch = guardian_known(g->navi);
	G.faded = false;
	G.quake = 0;
}

static void play(int script) {
	if (script >= 0) game_call(BN6_CHAT_RUN_SCRIPT, G.archive, (uint32_t)script);
}

void grand_approach(bool near) {
	/* (never over a chat: a script run now would take its place) */
	if (emu_read8(BN6_CHATBOX) || talk_busy()) return;
	if (near && !G.faded) {
		play(G.g.fade);
		G.faded = true;
		G.quake = 90;
	} else if (!near && G.faded) {
		play(G.g.theme);
		G.faded = false;
	}
	if (near && G.g.navi == SUPER_CYBEAST && --G.quake <= 0) {
		cinema_shake(14, 1);
		play(G.g.rumble);
		G.quake = QUAKE_EVERY;
	}
}

/* His title card: the top line and the line under his name his own
 * (super_lines.c), his name with his form */
static void grand_card(void) {
	const Guardian *gd = guardian(G.g.navi);
	const char *top, *sub;
	char name[40];
	/* (an older Net's legend: his game's name for his form, legend_lines.c) */
	if (run_legend_is(G.g.navi)) {
		int step = legend_step(G.g.navi, run.depth);
		legend_card(G.g.navi, step, &top, &sub);
		snprintf(name, sizeof name, "%s", legend_name(G.g.navi, G.g.version));
	} else {
		super_card(G.g.navi, G.g.version, run.depth, &top, &sub);
		snprintf(name, sizeof name, "%s%s", gd->name, super_suffix(G.g.navi, G.g.version));
	}
	int frames = G.g.navi == SUPER_CYBEAST ? 240 : G.g.navi == SUPER_BASS ? 218 : 196;
	cinema_title_grand(top, name, sub, gd->epithet, rgba(gd->r, gd->g, gd->b, 255), frames - (G.rematch ? 48 : 0));
}

/* The older Net's Basses arrive in the quiet. Grey gathers in two
 * tremors and Duo drops out of the white. */
static void legend_tremors(int beat, bool duo, bool grey) {
	if (grey) {
		if (beat >= -24) boss_stage_shadow(beat + 24, 28, 48);
		else if (!G.rematch) boss_stage_shadow(beat + 56, 16, 23);
	}
	if (beat == -24 || (grey && !G.rematch && beat == -56)) {
		cinema_shake(12, 2);
		play(G.g.rumble);
	}
	if (duo && beat == -20) {
		cinema_whiteout(8, 8, 18);
		play(G.g.reveal);
	}
}

/* Leave the beam visible. The prelude lands on the arrival. */
static bool legend_enter(int t, bool there) {
	bool duo = G.g.navi == LEGEND_DUO, grey = G.g.navi == LEGEND_NEBULA_GREY;
	int arrive = (duo || grey ? 138 : 112) - (G.rematch ? 24 : 0);
	if (t == 1) G.k = 0;
	if (G.k + 1 < arrive - 32 || there) ++G.k;
	int beat = G.k - arrive;
	legend_tremors(beat, duo, grey);
	if (!beat) {
		if (!grey && boss_actor_ready()) flag_set(LAYER_SUPER_POSE_FLAG);
		flag_set(LAYER_BOSS_APPEAR_FLAG);
	}
	if (beat == (duo ? DUO_LAND : 12)) {
		cinema_shake(duo || grey ? 24 : 16, duo ? 4 : 3);
		play(G.g.prelude);
	}
	if (grey && beat == GREY_STRIKE) {
		cinema_shake(18, 3);
		play(G.g.rumble);
	}
	if (beat < (grey ? 102 : duo ? DUO_LAND + 44 : 46)) return false;
	grand_card();
	return true;
}

bool grand_enter(int t, bool there) {
	if (run_legend_is(G.g.navi)) return legend_enter(t, there);
	/* (a rematch skips the first rumble; the white waits for MegaMan to
	 * have stepped up beside him) */
	if (t == 1) G.k = G.rematch ? REMATCH_SKIP : 0;
	if (G.k + 1 < T_WHITE || there) ++G.k;
	int k = G.k;
	/* In the Nest the rumble builds. For Bass the first sound in
	 * the silence is the stone itself, played by npc_seal. */
	if (G.g.navi == SUPER_CYBEAST && k >= T_RUMBLE && k < T_WHITE && (k - T_RUMBLE) % RUMBLE_EVERY == 0) {
		cinema_shake(16, 1 + (k - T_RUMBLE) / (2 * RUMBLE_EVERY));
		play(G.g.rumble);
	}
	if (k == T_SEAL && G.g.navi == SUPER_BASS) {
		flag_set(LAYER_SUPER_SEAL_FLAG);
		cinema_shake(9, 2);
	}
	if (k == T_WHITE) {
		cinema_whiteout(T_APPEAR - T_WHITE, T_PRELUDE - T_APPEAR, T_POSE - T_PRELUDE);
		play(G.g.reveal);
	}
	if (k == T_APPEAR) {
		if (G.g.navi == SUPER_CYBEAST && boss_actor_ready()) flag_set(LAYER_SUPER_POSE_FLAG);
		flag_set(LAYER_BOSS_APPEAR_FLAG);
	}
	if (k == T_PRELUDE) play(G.g.prelude);
	if (k == T_POSE) {
		flag_set(LAYER_SUPER_POSE_FLAG);
		if (G.g.navi == SUPER_CYBEAST) {
			cinema_shake(30, 4);
			play(G.g.rumble);
		}
	}
	if (k < T_CARD) return false;
	grand_card();
	return true;
}

/* Let the old signal die in its own beam. The flame shudders first,
 * while Duo leaves a last wash of light behind him. */
static bool legend_fall(int t) {
	bool grey = G.g.navi == LEGEND_NEBULA_GREY, duo = G.g.navi == LEGEND_DUO;
	if (grey) boss_stage_shadow(t, 32, 42);
	if (grey && t == 1) {
		cinema_shake(20, 2);
		play(G.g.rumble);
	}
	if (t == (grey ? GREY_LEAVE : duo ? GIANT_WHITE : 1)) flag_set(LAYER_BOSS_GONE_FLAG);
	if (duo && t == 14) {
		cinema_whiteout(10, 8, 20);
		play(G.g.depart);
	}
	return t >= (duo ? 56 : grey ? GREY_LEAVE + 30 : 36);
}

bool grand_fall(int t) {
	if (run_legend_is(G.g.navi)) return legend_fall(t);
	if (G.g.navi == SUPER_BASS) {
		/* On the first SP win, hold the two of them in silence. Bass
		 * leaves at the crest of the fade, his data where he stood.
		 * The battle has already posted the second win by this point. */
		if (G.g.version == SUPER_BASS_SP && rival(SUPER_BASS)->megaman_won == 2) {
			if (t == 30) cinema_whiteout(30, 12, 42);
			if (t == 60) {
				play(G.g.depart);
				flag_set(LAYER_BOSS_GONE_FLAG);
			}
			return t >= 116;
		}
		/* he goes as BN6's Bass goes: its sound, a white */
		if (t == 1) {
			cinema_whiteout(8, 24, 30);
			play(G.g.depart);
			flag_set(LAYER_BOSS_GONE_FLAG);
		}
		return t >= 70;
	}
	/* the beast's last roar shakes the floor through a long white */
	if (t == 1) {
		cinema_whiteout(24, 40, 40);
		flag_set(LAYER_BOSS_GONE_FLAG);
	}
	if (t < 90 && t % 20 == 1) {
		cinema_shake(18, 3 - t / 40);
		play(G.g.rumble);
	}
	return t >= 120;
}

bool grand_theme_after(void) { return G.g.navi != SUPER_CYBEAST; }
