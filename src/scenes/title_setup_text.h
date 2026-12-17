/* The JACK-IN SETUP's words (title_setup_text.c): its rows, their values,
 * the information on the row under the cursor and what is still shut, in
 * the plain style of the game's menus (docs/voice/rules.md), apart from the
 * logic that says when. The folders', helpers' and threat rungs' own
 * names and lines are meta.c's, the Crosses' powers_words.c's. */
#ifndef CW_TITLE_SETUP_TEXT_H
#define CW_TITLE_SETUP_TEXT_H

#include <stddef.h>
#include <stdint.h>

typedef enum {
	SW_TITLE,          /* the band's name */
	SW_START_HINT,     /* ... and START's word on it */
	SW_TAB_RUN, SW_TAB_HELP, SW_TAB_EXTRAS,     /* the pages' tabs */
	SW_NET, SW_FOLDER, SW_CROSS, SW_THREAT, SW_PARTNER,     /* the RUN page's rows */
	SW_FORM, SW_SOUL,  /* ... MegaMan's form, and in a Soul form the Soul brought (issue #774) */
	SW_SHORT, SW_ENDLESS, SW_NONE, SW_ON, SW_OFF,      /* their values */
	SW_NEXT,           /* a page's foot */
	SW_JACK_IN,        /* ... the last's */
	SW_INFORMATION,    /* the information box's label, KeyItem's */
	SW_NEW,            /* what the last run opened, as BN6 marks a new mail */
	SW_SHORT_NOTE, SW_SHORT_WIN_NOTE, SW_ENDLESS_NOTE,
	SW_THREAT0_NOTE, SW_THREAT0_WIN_NOTE,
	SW_CROSS_NONE_NOTE, SW_CROSS_GUARDIANS_NOTE, SW_CROSS_CHOSEN_NOTE,
	SW_CROSS_MORE,
	SW_KEEP_NOTE, SW_NEXT_HELP_NOTE, SW_NEXT_EXTRAS_NOTE, SW_GO_NOTE,
	SW_FORM_CROSS_NOTE, SW_FORM_BN5_NOTE, SW_FORM_BN4_NOTE, SW_FORM_MORE, SW_FORM_BN5_START_NOTE, SW_FORM_BN4_START_NOTE,
	SW_START_REST_NOTE, SW_SOUL_NONE_NOTE, SW_SOUL_GUARDIANS_NOTE,
	SW_SOULT, SW_SOULT_NOTE,   /* the BeastOut helper's name and note in a Soul form: SoulT+1's turn */
	SW_LOCKED,         /* a folder of the shelf not yet open: its tag on the FOLDER row (issue #864) */
	SW_SEED, SW_RANDOM,   /* the SEED row and its value untyped (issue #915) */
	SW_SEED_RANDOM_NOTE, SW_SEED_NOTE, SW_SEED_QUIET,   /* ... its notes, Random's and a typed seed's (what a race needs alike, that it counts for nothing) */
	SW_SEED_EDIT_NOTE, SW_SEED_UNDO,   /* ... while its digits are typed */
	SW_COUNT
} SetupWord;
const char *setup_word(SetupWord w);
const char *setup_partner_note(char *buf, size_t n, int ai, int editing);

/* The Cross row's note for a Cross with its `strong` power and `weak`
 * element (strong NULL: only the weakness), into buf: '|' breaks a line */
const char *setup_cross_note(char *buf, size_t n, const char *strong, const char *weak);
/* a helper's note: what it does, and what else, `more` (NULL: nothing) */
/* a form's record, its best threat rung won (-1 none) */
const char *setup_form_best(char *buf, size_t n, int rung);
const char *setup_helper_note(char *buf, size_t n, const char *about, const char *more);
/* The FOLDER row's count, the folders open of `all` ("3/6"); a
 * locked folder's line under its note, the kind of deed from its `hint`;
 * and once heard, the deed itself from its `opens` (issue #864) */
const char *setup_folder_count(char *buf, size_t n, int open, int all);
const char *setup_folder_hint(char *buf, size_t n, const char *hint);
const char *setup_folder_heard(char *buf, size_t n, const char *opens);
/* A seed as the SEED row and the summary write it, eight hex digits
 * ("00C0FFEE"), into buf (9 bytes at least) */
const char *setup_seed_code(char *buf, size_t n, uint32_t seed);

#endif
