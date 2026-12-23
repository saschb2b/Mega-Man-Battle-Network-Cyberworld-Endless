/* keynote_show.h. */
#include "keynote_show.h"

#include "bn6.h"
#include "buttons.h"
#include "capsule_show.h"
#include "controls_prompt.h"
#include "director.h"
#include "director_state.h"
#include "emu.h"
#include "gamecall.h"
#include "gfx.h"
#include "hall_map.h"
#include "keynote_slides.h"
#include "keynote_state.h"
#include "keynote_words.h"
#include "lab_battle.h"
#include "look_apply.h"
#include "pet_look.h"
#include "platform.h"
#include "rom_undo.h"
#include "talk.h"

enum { OFF, DIMS, GOES_IN, PLAYS, GOES_OUT };
enum { COVER = 16 };      /* frames the picture takes into black, and out of it */
enum { HINT = 260 };      /* ... how to skip it shows at its start */
enum { STANDS = 20 };     /* ... the map stands before the way to the hall */
enum { LEAVES = 600 };    /* ... BN6's PET, or a chat box, has to close */

static struct {
	int state, t;
	int cover;           /* 0 clear to COVER black */
	int hint;            /* frames the hint stays */
	const char *from;    /* the scene a dev step asked for */
	void (*told)(bool);  /* who asked for it */
	uint64_t over;       /* the frame it ended on, 0 never */
} S;

bool director_keynote_on(void) { return S.state != OFF; }
bool director_keynote_shown(void) { return S.state > DIMS; }

/* ---- in and out ---- */

static bool make_hall(void) {
	NpcList npcs = { 0 };
	mapslot_hall(true);
	bool ok = cast_make(&npcs) && hall_map_install(&npcs);
	mapslot_hall(false);
	return ok;
}

bool keynote_open(void (*told)(bool stands)) {
	if (S.state != OFF || !rom_undo_begin()) return false;
	if (!lab_battle_keep()) { rom_undo_end(); return false; }
	S = (__typeof__(S)){ .state = DIMS, .hint = HINT, .told = told };
	return true;
}

/* The map alone: BN6's PET shut, no chat box up */
static bool map_free(void) { return on_map() && !emu_read8(BN6_CHATBOX); }

/* BN6's PET, where the mail was read in it, closed: B again and again,
 * unseen and unheard, till the map has stood for a while. The way to the
 * hall is a warp, and a warp is the map's; a chat box would stay up
 * through it, its letters lost */
static bool on_the_map(void) {
	int stood = 0;
	for (int n = 0; n < LEAVES && stood < STANDS; ++n) {
		emu_frame_as(!map_free() && n / 6 % 2 ? KEY_B : 0, EMU_FRAME_UNSHOWN | EMU_FRAME_UNHEARD);
		emu_sync();
		stood = map_free() ? stood + 1 : 0;
	}
	return stood == STANDS;
}

static bool go_in(void) {
	if (!map_free() && !on_the_map()) return false;
	/* (the slides after the hall, whose making takes the most memory) */
	if (!make_hall() || !slides_open()) return false;
	emu_warp(HALL_GROUP, HALL_NUMBER, HALL_AWAY_X, HALL_AWAY_Y, 0);
	keynote_begin();
	return true;
}

void director_keynote_end(void) {
	if (S.state == OFF) return;
	bool went = S.state > DIMS;
	S = (__typeof__(S)){ .over = P.frame };
	if (went) keynote_over();
	slides_close();
	emu_sync();
	rom_undo_end();
	lab_battle_put("the keynote's hall gone");
	look_apply_worn();
	/* (what the hall set off is no news of the run's) */
	HookEvent ev[32];
	while (emu_hook_events(ev, 32) == 32) {}
}

/* ---- the frame ---- */

static bool arrived(void) { return on_map() && emu_read8(BN6_MAP_GROUP) == HALL_GROUP && emu_read8(BN6_MAP_NUMBER) == HALL_NUMBER && S.t > 20; }

/* What BN6 has on its map that is not of the hall: its PET in the corner, and Lan, who waits off the picture */
static void unseen(void) {
	emu_write8(BN6_PET_ICON, 0);
	if (on_map()) emu_write8(BN6_PLAYER, emu_read8(BN6_PLAYER) & ~BN6_OBJ_VISIBLE);
}

/* A pages its chat boxes, B hurries their letters, as ever */
uint32_t director_keynote_keys(uint32_t keys) { return S.state == PLAYS && talk_busy() ? keys & (KEY_A | KEY_B) : 0; }

/* The game's own picture gone dark, then the hall */
static void dims(void) {
	if (++S.cover < COVER) return;
	S.t = 0;
	S.state = GOES_IN;
	bool stands = go_in();
	if (S.told) S.told(stands);
	if (stands) return;
	fprintf(stderr, "keynote: the hall could not be made\n");
	S.state = DIMS;
	director_keynote_end();
}

void director_keynote_frame(void) {
	++S.t;
	if (S.state == DIMS) { dims(); return; }
	unseen();
	if (S.state == GOES_IN) {
		if (!arrived()) return;
		S.state = PLAYS;
		S.t = 0;
		if (S.from) keynote_cut_to(S.from);
	}
	bool on = keynote_cues();
	if (S.state == PLAYS && (!on || btn_pressed(BTN_START))) S.state = GOES_OUT;
	else if (S.state == PLAYS && btn_pressed(BTN_SELECT | BTN_L | BTN_R | BTN_CAPSULE)) S.hint = HINT / 2;
	if (S.hint) --S.hint;
	if (S.state == GOES_OUT) S.cover += S.cover < COVER;
	else if (S.cover && S.t > 4) --S.cover;
	if (stage.dark) S.cover = COVER;
	if (S.state == GOES_OUT && S.cover == COVER) director_keynote_end();
}

int director_keynote_hint(void) { return S.state > DIMS && S.hint ? 2 + 16 : 0; }

static void hint(int right, int y) {
	int w = control_hint_width(BTN_START, keynote_skip) + 8;
	look_panel(right - w, y, w, 16);
	control_hint(right - w + 4, y + 2, BTN_START, keynote_skip);
}

void director_keynote_draw(void) {
	int x = P.core_x, y = P.core_y, cover = S.cover;
	if (S.state > DIMS) {
		if (stage.capsule >= 0) capsule_show(x, y, (CapsuleCue)stage.capsule, stage.capsule_t, KEYNOTE_SONG, KEYNOTE_NEXT_SONG);
		if (S.hint) hint(x + CORE_W - 2, y + 2);
	}
	/* (and the game again as it stood, out of the dark) */
	if (S.state == OFF && S.over && P.frame - S.over < (uint64_t)COVER) cover = COVER - (int)(P.frame - S.over);
	if (cover) fill_rect(x, y, CORE_W, CORE_H, rgba(0, 0, 0, (Uint8)(255 * cover / COVER)));
}

void keynote_show_describe(FILE *f) {
	if (S.state != OFF) fprintf(f, "keynote %d cue %d box %d/%d\n", S.state, stage.at, stage.box, stage.boxes);
}

void keynote_open_at(const char *scene) {
	static char at[16];
	snprintf(at, sizeof at, "%s", scene);
	if (keynote_open(NULL)) S.from = at;
}
