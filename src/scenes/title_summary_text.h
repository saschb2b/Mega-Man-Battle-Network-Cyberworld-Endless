/* The run summary's words (title_summary_text.c): its band and tab names,
 * outcome tags, fight kinds, telemetry labels, loadout rows and formatted
 * values, in the plain style of the game's menus (docs/voice/rules.md),
 * apart from the logic that says when. MegaMan's words in its NAVIGATOR
 * box are title_lines.c's; what a run opened and the closest goal are
 * meta.c's. */
#ifndef CW_TITLE_SUMMARY_TEXT_H
#define CW_TITLE_SUMMARY_TEXT_H

#include <stddef.h>

typedef enum {
	SM_RESULT,        /* the band and first tab: the run, as BN6's battle's RESULT */
	SM_RECORDS,       /* the second tab: what the run leaves for the next */
	SM_NAVIGATOR,     /* MegaMan's box's label */
	SM_INFORMATION,   /* the closest goal's box's label, KeyItem's */
	SM_DELETED,       /* outcome badge on a lost run */
	SM_CLEARED,       /* outcome badge on a won run */
	SM_DIVE_OVER,     /* outcome badge on a lost dive */
	SM_FALLEN,        /* headline on a won run ("The Nest") */
	SM_UNKNOWN_FOE,   /* fallback culprit headline when no foe name was captured */
	SM_REACHED, SM_VIRUSES, SM_NAVIS,   /* the telemetry strip's labels */
	SM_LIBRARY, SM_BEST, SM_WEEK,       /* the records' card labels */
	SM_NEW,           /* what is new, as BN6 marks a new mail */
	SM_DIVE,          /* a dive's end's band (issue #769): the mode's name, no run's RESULT */
	SM_CREW, SM_PLACE,                  /* a dive's telemetry labels */
	SM_DIVE_BACK,     /* ... its information box: what was found stays there, CONTINUE is the player's own run */
	SM_DIVE_NEW,      /* ... and where none of theirs waits */
	SM_SEEDED,        /* a typed seed's run's information box, in the goal's place (issue #915) */
	SM_FOLDER, SM_FORM, SM_NET,         /* the loadout rows when nothing unlocked */
	SM_NET_SHORT, SM_NET_ENDLESS, SM_NET_DEEP,
	SM_COUNT
} SummaryText;
const char *summary_text(SummaryText w);

/* The fight kind's small-caps label for TitleEnd.kind (END_*): "SUPER BOSS",
 * "GUARDIAN", "VIRUS SQUAD", "RIVAL DUEL", "DARK LAYER", etc. */
const char *summary_fight_kind(int kind);
/* The fight kind's lowercase word for capture.c's state description. */
const char *summary_fight_key(int kind);
/* the crew's battles, "2/3 won", or "None" */
const char *summary_crew(char *buf, size_t n, int fought, int won);
/* the Board's place as the server says it: "3rd", "Asking...", "No link" (0 asked, -1 no answer) */
const char *summary_place(char *buf, size_t n, int place);
/* a layer, as the cards give it: "Layer 5" */
const char *summary_layer(char *buf, size_t n, int layer);
/* the Library's count and what the run added: "12 (+2)", or "12" */
const char *summary_library(char *buf, size_t n, int count, int added);
/* culprit or MegaMan HP readout: "HP 240/1200" */
const char *summary_hp(char *buf, size_t n, int hp, int max_hp);
/* additional surviving foes beside the primary culprit: "+2" */
const char *summary_extra_foes(char *buf, size_t n, int extra);
/* run modifiers tag: "HELP: HP+  OFF: DarkChips", "THREAT 3", or compact counts */
const char *summary_band(char *buf, size_t n, const char *helpers, const char *off);
const char *summary_band_count(char *buf, size_t n, int on, int off);
const char *summary_threat(char *buf, size_t n, int threat);
/* net length + threat value for the loadout box: "Short" or "Endless · Threat 3" */
const char *summary_net_mode(char *buf, size_t n, int mode, int threat);
/* form + starting Cross for the loadout box: "CROSS" or "HeatCross" */
const char *summary_form(char *buf, size_t n, const char *form_name, const char *cross_navi);
/* the run's seed tag: "SEED 00C0FFEE" */
const char *summary_seed(char *buf, size_t n, const char *code);

#endif
