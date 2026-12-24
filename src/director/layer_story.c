/* What the story has to say as MegaMan arrives on a layer
 * (docs/game/unknown-caller.md, After he's home), each once a profile: the
 * calls out of nowhere, on an act's last layer, where nobody else has
 * anything to say (its card and the older Net's news are on the first,
 * Chaud's call on the second); and at the bottom whose page it is that
 * growls. They are that layer's arrival's words (story_words.c). And on the
 * way through one: a good-bye before an act's last pad, which comes again,
 * and once each what is said about the Glitch layer. The words are
 * call_words.c's. */
#include "director_echo.h"

#include <stdlib.h>
#include <string.h>

#include "bn6_expression.h"
#include "bn6_fields.h"
#include "bn6_look.h"
#include "boss.h"
#include "call_words.h"
#include "camp.h"
#include "director_state.h"
#include "flags.h"
#include "gamecall.h"
#include "guardians.h"
#include "net.h"
#include "run.h"
#include "save.h"
#include "talk.h"

static struct { const char *words; int note; bool rings; } S;   /* what it has for this layer's */
static struct { uint32_t run; bool his; } bye;                  /* the run a good-bye has been said in (its seed and 1), and who said it first */
static uint32_t met;                                            /* ... and the run MegaMan has met what stands on a Glitch layer in */

static const char *has(int note, bool rings, const char *words) {
	S.note = note;
	S.rings = rings;
	return S.words = words;
}

static const char *of_unknown(void) {
	/* (what it was is told by then, and what it said before that is not said again) */
	if (story_told(CAMP_DOOR)) {
		if (story_noted(NOTE_SITTER) && !story_noted(NOTE_NAMED)) return has(NOTE_NAMED, false, call_name_words());
		return story_noted(NOTE_WAVED) && !story_noted(NOTE_CAUGHT) ? has(NOTE_CAUGHT, false, call_caught_words()) : NULL;
	}
	if (story_told(CAMP_TYPED) && !story_noted(NOTE_YOUR_DAD) && profile.story_dive != run.seed)
		return has(NOTE_YOUR_DAD, true, call_your_dad_words(camp_story_voice(), guardian_known(SUPER_BASS)));
	return story_noted(NOTE_SAID_SO) && story_told(CAMP_ENDING) && !story_noted(NOTE_DINNER) ? has(NOTE_DINNER, true, call_dinner_words()) : NULL;
}

/* (out of the Glitch layer just now, and not in the first run there is: in it
 * nobody has seen a Navi of theirs come back) */
static bool asks_who(void) { return met == run.seed + 1 && profile.runs && !story_noted(NOTE_SOMEWHERE); }

void layer_story_due(void) {
	/* (where whoever came up stands, that alone, after what the Net has new) */
	size_t k = strlen(D.beat);
	if (caller_here()) snprintf(D.beat + k, sizeof D.beat - k, "%s%s", k ? "|" : "", caller_there_words(run.depth));
	if (!camp_story_on() || run.side_kind != LAYER_NORMAL || layer_in_act(run.depth) != 2 || layer.dark || D.beat[0] || !echo_quiet()) return;
	const char *words = asks_who() ? has(NOTE_SOMEWHERE, true, call_somewhere_words()) : other_voice() ? of_unknown() : NULL;
	if (words) snprintf(D.beat, sizeof D.beat, "%s", words);
}

const char *layer_story_bottom(bool beast) {
	return other_voice() && story_told(CAMP_ALBUM) && !story_noted(NOTE_BOTTOM) ? has(NOTE_BOTTOM, false, bottom_page_words(beast)) : NULL;
}

void layer_story_said(void) {
	if (!S.words || strncmp(D.beat, S.words, strlen(S.words)) != 0) return;
	S.words = NULL;
	if (S.rings) game_call_then_update(BN6_PLAY_SOUND, BN6_SOUND_PHONE, 0);
	if (S.note == NOTE_YOUR_DAD) camp_story_voiced();
	camp_story_note(S.note);
}

static bool nobody_talks(void) { return !D.beat[0] && !talk_busy() && !emu_read8(BN6_CHATBOX); }

/* On the way to an act's last pad, MegaMan's good-bye the first time, and
 * from then on its own: in every other run, at one of its acts' ends. */
static void good_bye(void) {
	enum { ACTS = 3 };
	if (bye.run == run.seed + 1 || !story_noted(NOTE_GOING) || !flag_get(LAYER_EXIT_OPEN_FLAG)) return;
	bool first = !story_noted(NOTE_TOMORROW);
	if (!first && (run.seed % 2 || (run.depth - 1) / 3 % ACTS != (int)(run.seed / 2 % ACTS))) return;
	if (!talk_start(call_tomorrow_words(first), FACE_MEGAMAN)) return;
	bye.run = run.seed + 1;
	bye.his = first;
	camp_story_note(NOTE_TOMORROW);
}

/* What stands on a Glitch layer is met once its words are said; and when it
 * has been beaten and its data picked, they wonder about one of those */
static void on_a_glitch_layer(void) {
	for (int i = 0; i < D.objs.nchoices; ++i) {
		if (D.objs.choice[i].type != OBJ_COPY || !flag_get(LAYER_TOLD_BASE + i)) continue;
		met = run.seed + 1;
		camp_story_note(NOTE_THING);
	}
	if (story_noted(NOTE_US) || !flag_get(LAYER_COPY_WON_FLAG) || D.copy_due || !nobody_talks()) return;
	if (talk_start(call_us_words(), FACE_MEGAMAN)) camp_story_note(NOTE_US);
}

void layer_story_parts(void) {
	enum { NEAR = 64 };
	if (!camp_story_on()) return;
	if (run.side_kind == LAYER_GLITCH) on_a_glitch_layer();
	if (run.side_kind != LAYER_NORMAL || layer.dark || !other_voice() || !nobody_talks()) return;
	if (abs(bn6_player_x() - D.objs.exit_x) + abs(bn6_player_y() - D.objs.exit_y) > NEAR) return;
	if (layer_in_act(run.depth) == 2) good_bye();
	else if (run_glitch_at(run.depth) && !story_noted(NOTE_NOT_THAT) && talk_start(call_not_that_words(), FACE_MEGAMAN)) camp_story_note(NOTE_NOT_THAT);
}

void layer_story_describe(FILE *f) { fprintf(f, "goodbye %s\n", bye.run != run.seed + 1 ? "none" : bye.his ? "his" : "its"); }
