/* The Glitch layer's words (glitch_words.h; docs/voice/rules.md, docs/game/glitch-layer.md):
 * MegaMan senses that something is wrong and never names what he has not
 * seen; Lan reacts. What stands there speaks in cut words with no face of
 * its own, and none of them is its own. */
#include "glitch_words.h"

#include <stdio.h>

#include "run.h"
#include "script_kit.h"
#include "story.h"

/* A choice of the Glitch layer's, MegaMan's `question`, Yes setting its flag */
static void glitch_ask(TextArchive *t, ScriptsChoice c, const char *question, int no) {
	ta_ask_in(t, FACE_MEGAMAN, question, no, true, true);
	ta_flag_set(t, c.flag);
	ta_end(t);
}

int ta_glitch_pad(TextArchive *t) { return ta_say(t, FACE_MEGAMAN, "It's still changing,Lan..."); }

const char *glitch_way_words(void) {
	return "@M Huh? I lost the signal!|@M There! ...It's gone again!";
}

/* Met before, it says something else: a piece of what somebody down here
 * says (guardian_lines.c), another each dive, and until they have asked who
 * "us" is the one with that word in it (docs/game/unknown-caller.md, What
 * nobody knows) */
const char *glitch_meets_words(void) {
	enum { OF_US, PIECES = 5 };
	static const char *const piece[PIECES] = { [OF_US] = "...one... of us...", "...h-have... b-been... waiting...", "...you... c-came... back...",
		"...there... y-you... are...", "...d-don't... come... closer..." };
	static char w[96];
	if (!story_noted(NOTE_THING)) return "@M Lan! That Navi... It keeps changing!|@N ...d-de...lete... ...us...|@M It's like a few Navis at once!";
	snprintf(w, sizeof w, "@M Lan! It's that THING again!|@N %s", piece[story_noted(NOTE_US) ? run.seed % PIECES : OF_US]);
	return w;
}

int ta_copy(TextArchive *t, ScriptsChoice c, int won_flag, int taken_flag, int pick, const ScriptsVault *v) {
	static const char ask[] = "Win,and one's ours!\nTake it on?\n";
	int quiet = ta_say(t, FACE_MEGAMAN, "It's quiet here now,Lan.");
	int no = ta_closing(t);
	/* (what it pays, the three by name, as a Server's are) */
	char held[160];
	snprintf(held, sizeof held, "@M Its data... %s,%s and %s!", v->name[0], v->name[1], v->name[2]);
	/* (met on the layer, a later talk, after a No or a run from its
	 * battle, is its data and the question: session 78) */
	int later = ta_script(t);
	bool first = true;
	ta_pages(t, held, FACE_MEGAMAN, &first);
	glitch_ask(t, c, ask, no);
	int i = ta_script(t);
	ta_if_flag(t, taken_flag, quiet);
	ta_if_flag(t, won_flag, pick);
	ta_if_told(t, c, later);
	first = true;
	ta_pages(t, glitch_meets_words(), FACE_MEGAMAN, &first);
	ta_pages(t, held, FACE_MEGAMAN, &first);
	ta_told(t, c);
	glitch_ask(t, c, ask, no);
	return i;
}

const char *glitch_stage_words(int stage) {
	switch (stage) {
	case 2: return "@M Whoa! The floor turned into another area!|@L Just for a second... What IS this place?";
	case 3: return "@M The viruses here... They're getting stronger!|@L The deeper we go,the worse it gets...";
	case 4: return "@M Lan! Something's at the middle of all this!";
	default: return NULL;
	}
}
