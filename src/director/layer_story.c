/* What the story has to say as MegaMan arrives on a layer
 * (docs/game/unknown-caller.md, After he's home), each once a profile: the
 * calls out of nowhere, on an act's last layer, where nobody else has
 * anything to say (its card and the older Net's news are on the first,
 * Chaud's call on the second); and at the bottom whose page it is that
 * growls. They are that layer's arrival's words (story_words.c). And a
 * good-bye before an act's last pad, which comes again. What is said is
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

static const char *has(int note, bool rings, const char *words) {
	S.note = note;
	S.rings = rings;
	return S.words = words;
}

void layer_story_due(void) {
	/* (where whoever came up stands, that alone, after what the Net has new) */
	size_t k = strlen(D.beat);
	if (caller_here()) snprintf(D.beat + k, sizeof D.beat - k, "%s%s", k ? "|" : "", caller_there_words(run.depth));
	if (!other_voice() || run.side_kind != LAYER_NORMAL || layer_in_act(run.depth) != 2 || layer.dark || D.beat[0] || !echo_quiet()) return;
	const char *words = NULL;
	/* (what it was is told by then, and what it said before that is not said again) */
	if (story_told(CAMP_DOOR)) {
		if (story_noted(NOTE_SITTER) && !story_noted(NOTE_NAMED)) words = has(NOTE_NAMED, false, call_name_words());
		else if (story_noted(NOTE_WAVED) && !story_noted(NOTE_CAUGHT)) words = has(NOTE_CAUGHT, false, call_caught_words());
	} else if (story_told(CAMP_TYPED) && !story_noted(NOTE_YOUR_DAD) && profile.story_dive != run.seed)
		words = has(NOTE_YOUR_DAD, true, call_your_dad_words(camp_story_voice(), guardian_known(SUPER_BASS)));
	else if (story_noted(NOTE_SAID_SO) && story_told(CAMP_ENDING) && !story_noted(NOTE_DINNER))
		words = has(NOTE_DINNER, true, call_dinner_words());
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

/* On the way to an act's last pad, MegaMan's good-bye the first time, and
 * from then on its own: in every other run, at one of its acts' ends. */
void layer_story_parts(void) {
	enum { NEAR = 64, ACTS = 3 };
	if (layer_in_act(run.depth) != 2 || run.side_kind != LAYER_NORMAL || layer.dark || bye.run == run.seed + 1 || D.beat[0]) return;
	if (!story_noted(NOTE_GOING) || !other_voice() || !flag_get(LAYER_EXIT_OPEN_FLAG) || talk_busy() || emu_read8(BN6_CHATBOX)) return;
	if (abs(bn6_player_x() - D.objs.exit_x) + abs(bn6_player_y() - D.objs.exit_y) > NEAR) return;
	bool first = !story_noted(NOTE_TOMORROW);
	if (!first && (run.seed % 2 || (run.depth - 1) / 3 % ACTS != (int)(run.seed / 2 % ACTS))) return;
	if (!talk_start(call_tomorrow_words(first), FACE_MEGAMAN)) return;
	bye.run = run.seed + 1;
	bye.his = first;
	camp_story_note(NOTE_TOMORROW);
}

void layer_story_describe(FILE *f) { fprintf(f, "goodbye %s\n", bye.run != run.seed + 1 ? "none" : bye.his ? "his" : "its"); }
