/* The meta layer (docs/game/meta/): what a run leaves for the next one.
 * Options, never power: starting folders, threat rungs, the endless net. */
#ifndef META_H
#define META_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "archive.h"   /* (the chip archive, the meta layer's too: docs/game/meta/archive.md) */

/* (the ids are kept in profiles and runs, so a folder's never changes;
 * 6 and 7 are BN6's Extra and Navi presets made a start's, 8 stays free
 * (its Support preset, left out), 9-11 the archetypes', issue #865, and
 * an id no folder holds is skipped everywhere: meta_folder_exists) */
enum { FOLDER_STANDARD, FOLDER_BLADE, FOLDER_STORM, FOLDER_ZCANON, FOLDER_BUSTING, FOLDER_LEAN, FOLDER_STEADY, FOLDER_NAVI, FOLDER_EMBER = 9, FOLDER_TIDE,
	FOLDER_BREAKER, FOLDER_COUNT };

typedef struct {
	const char *name;
	const char *about;   /* its style and its cost, a line */
	const char *opens;   /* how it opens ("delete any guardian"), NULL: open from the start */
	const char *hint;    /* ... and the kind of deed, never the deed, after "Opens" ("when something big falls") */
	const char *style;   /* what it plays like in a line, the reason to want it while locked ("Any five chips make a hand") */
} FolderInfo;

const FolderInfo *meta_folder(int folder);
/* Whether `folder` is one (an id below FOLDER_COUNT that no folder holds
 * is not: the shelf, the setup and the posts pass it by). */
bool meta_folder_exists(int folder);
/* The Standard folder's line in a run of form `form` (RUN_FORM_*): BN6's
 * own, or in a Soul form its game's start, a code BN6's records lack named
 * where it was swapped (meta_start_chips) */
const char *meta_standard_about(int form);
/* A folder's 30 chips as BN6 keeps them (chip id | code << 9, code 26 for
 * *), or NULL for the Standard folder, which is the game's own. */
const uint16_t *meta_folder_chips(int folder);
/* ... the 30 a run of form `form` (RUN_FORM_*) starts with: a SOUL BN5
 * run's Standard is BN5's own NEW GAME folder, a SOUL BN4 run's BN4's,
 * read from their ROMs (xchips_folder.h; docs/game/meta/forms.md, Each
 * game's start); NULL for BN6's own Standard (CROSS, the mix, or where
 * that game's folder cannot be read) */
const uint16_t *meta_start_chips(int folder, int form);
bool meta_folder_open(int folder);
/* The shelf of starting folders (issue #864, docs/game/meta/shelf.md;
 * meta_shelf.c): the setup shows all six, each open, or locked with a
 * hint at the kind of deed, or heard (its plain milestone) once a
 * bystander's rumor or the floor's post on the BBS told it. */
enum { SHELF_LOCKED, SHELF_HEARD, SHELF_OPEN };
int meta_folder_state(int folder);
int meta_folders_open(void);
/* How many folders there are, Standard's among them. */
int meta_folders(void);
/* Folder `folder` heard of (a bystander's rumor said): kept in the profile. */
void meta_folder_hear(int folder);
/* The rumor a layer's whisperer may tell: a locked folder not yet heard,
 * picked by `pick`, once the shelf has been shown; 0 none. */
int meta_folder_rumor(uint32_t pick);
/* Whether the floor's post on the BBS told folder `folder`. */
bool meta_folder_floored(int folder);
/* The setup has shown the shelf: the floor's count of finished runs
 * begins, if it had not. */
void meta_shelf_seen(void);
/* A run's end (meta_run_over): three finished runs since the count began,
 * and the first folder still locked and unheard is heard by the floor's
 * post (the BBS's NEW); the count begins again. */
void meta_shelf_run_over(void);
/* The milestones the Z-Canon, Busting and Navi folders open with, in any
 * run (Profile.folder_feats): chip `id` used by MegaMan in a battle (a
 * Program Advance, a Recovery chip, a Navi chip; meta_chip_watched says
 * which are worth the call), and an act's guardian deleted. Only calls
 * from the Net (field) can count for a request or a live Emblem. */
bool meta_chip_watched(int id);
void meta_chip_used(int id, bool field);
void meta_guardian_deleted(void);
/* A battle won with `ground` of the enemies' panels left standing (theirs,
 * not holes, as the battle's last frame had them): three or fewer open
 * the Breaker folder. */
void meta_battle_won(int ground);
/* Whether a run may bring `navi`'s Cross (HeatMan 1 .. ChargeMan 5): open
 * once that navi has been deleted as a guardian, in any run. */
#define META_CROSSES 10   /* the Cross navis: Gregar's HeatMan 1 .. ChargeMan 5, Falzar's SpoutMan 6 .. DustMan 10 */
bool meta_cross_open(int navi);
/* MegaMan's forms (issue #774, docs/game/meta/forms.md): RUN_FORM_*'s
 * name on the setup's FORM row ("SOUL BN5"); whether a new run may take
 * it (CROSS always; a Soul form once a Navi of its game fell as a
 * guardian, profile.forms_open, SOUL BN5 too once a Soul was won before
 * forms, profile.soul_taught); the best threat rung won with it, -1 none;
 * a Soul given in any run (its game's number, 1-12), which a Soul form
 * may bring, and whether it has been. DS Crosses (13-15) are earned
 * separately and can fill the Power slot in any form. */
const char *meta_form_name(int form);
bool meta_form_open(int form);
int meta_form_best(int form);
void meta_soul_won(int form, int soul);
bool meta_soul_open(int form, int soul);
bool meta_endless_open(void);
/* A run's setup in a headless run's state, a line each: `net` short or
 * endless, `startfolder` its folder's name, `startcross` the Cross brought
 * (none), `threat` its rung, `helpers` and `extrasoff` their bits. The
 * JACK-IN SETUP says its choice so and a run says what it began with, so a
 * scenario keeps the one and finds the other the same
 * (docs/devtools/scenarios.md). Reads only. */
void meta_setup_describe(FILE *f, int net, int folder, int cross, int threat, int helpers, int extras_off);
/* The highest threat rung a new run may take. */
int meta_threat_open(void);
/* What rung `rung` (1-THREAT_MAX) adds, a line. */
const char *meta_threat_rule(int rung);

typedef struct {
	const char *name;    /* on the setup's Help row, the summary and Dad's dive report */
	const char *about;   /* what it does, a line */
	const char *more;    /* what else to know, a line under it, or NULL */
} HelperInfo;

/* Helper `h` (0 .. HELPERS-1: the bit 1 << h of run.helpers). The helpers
 * are off by default, named on the summary: an accessibility dial, open
 * from the start, but for BeastOut (HELPER_BEAST), which a profile earns. */
const HelperInfo *meta_helper(int h);
/* Whether a run may bring BeastOut from its first battle (issue #99):
 * open once the endless net's own Nest has fallen, in any run (the
 * milestone of Bass's mark). */
bool meta_beast_open(void);
/* How many helpers the setup's Help row shows: BeastOut, the last, once
 * open. */
int meta_helpers_shown(void);

/* The title's marks, drawn with BN6's own sprites (title_marks.c): each for
 * a milestone here, never power. The bits are BN6's (its
 * GetTitleScreenIconCount) but for two, whose pictures change places so that
 * Bass's stands for the Nest: BN6's 0x02 is Bass SP's, its 0x100 ProtoMan
 * FZ's (docs/game/meta/title-marks.md). */
enum {
	MARK_THREAT = 0x02,   /* ProtoMan: a win on the top threat rung */
	MARK_PA = 0x04,       /* P.A. COMP (not yet earned here) */
	MARK_SECRET = 0x08,   /* the S: the Secret Area cleared */
	MARK_GIGA = 0x10,     /* GIGA COMP, MEGA COMP, STD COMP: a Library class complete (meta_library_count) */
	MARK_MEGA = 0x20,
	MARK_STD = 0x40,
	MARK_WIN = 0x80,      /* Gregar: a short net won (BN6's for its ending) */
	MARK_NEST = 0x100,    /* Bass's emblem: the endless net's own Nest cleared */
};

/* The profile's Library: every chip MegaMan has held, in any run (BN6's
 * own Library, which each run's game is given), ids 1-1023 (META_LIBRARY_IDS:
 * the registry's chips of BN5's among them, issue #82, and ten-bit chip
 * ids', docs/multirom/bn4-chips.md); BN6's own flags hold 1-511
 * (BN6_FLAG_LIBRARY_IDS). */
#define META_LIBRARY_IDS 1024
bool meta_library_has(int id);
/* Adds chip `id`; whether it was new. */
bool meta_library_add(int id);
/* The Library's chips of a class (0 standard, 1 Mega, 2 Giga, BN6's; -1
 * all a run can hold, both nets', each once: a vault's count), and how
 * many the current run added. Its pages by entry: library_pages.h. */
int meta_library_count(int cls);
int meta_library_new(void);
void meta_library_from_here(void);   /* the summary's count from here: the run's starting folder in */
/* Whether the short net's dark way into the Undernet is open: the Secret
 * Area cleared in any run (the title's S). */
bool meta_dark_way_open(void);
/* The NaviCust's Spins found in the net (docs/game/meta/): a bit per colour
 * 1-6 (bit c - 1), the colours whose programs turn with L and R. */
unsigned meta_spins(void);
/* The Spin this run can find: its colour (1-6), one the profile lacks, or
 * the one it found; 0 once all six are held. */
int meta_spin_colour(void);
/* Whether the current layer holds this run's Spin: one normal layer of 4-8,
 * by the run's seed. */
bool meta_spin_here(void);
/* The normal layer (4-8, from the run's seed) that holds the run's Spin
 * where the profile lacks one. */
int meta_spin_depth(void);
/* This run's Spin picked up: the profile keeps it. */
void meta_spin_found(int colour);
/* "pink", for colour 1-6. */
const char *meta_spin_name(int colour);
/* How many chips a collector's vault at `depth` wants in the Library
 * (docs/game/meta/phase-two.md, gates): more in each act. */
int meta_vault_need(int depth);

/* The setup's rows with news since the last summary (profile.setup_new):
 * the setup opens on the first, marked NEW, until the next jack-in. */
enum { SETUP_NEW_NET = 1, SETUP_NEW_FOLDER = 2, SETUP_NEW_CROSS = 4, SETUP_NEW_THREAT = 8, SETUP_NEW_HELP = 16, SETUP_NEW_FORM = 32, SETUP_NEW_PARTNER = 64 };
/* What a run opened that no summary announced (a run given up for a NEW
 * GAME): open, and NEW in the setup. */
void meta_unlocks_unsaid(void);
/* Whether the setup has a choice to offer: a folder, a Cross, a threat
 * rung, the endless net or BeastOut open. */
bool meta_setup_has_choice(void);

/* A new run's start: what earlier runs opened is no news on its summary
 * (a folder earned in a run that never reached one was announced late, as
 * if the run after had opened it). */
void meta_run_begun(void);
/* Whether the run begun before this one never ended (Profile.run_open as
 * this one began): quit before any save, or left for a new one. */
bool meta_run_was_open(void);
/* At a run's end, won or lost: the profile's unlocks from what the run and
 * the ones before it did, and the summary's lines for them. */
void meta_run_over(bool won);
/* ... a dive of the week's net's end instead (weekly.h): nothing opened,
 * nothing said */
void meta_run_quiet(void);
/* The marks the run just over earned (MARK_* bits): the title shows them
 * arriving. */
uint16_t meta_marks_new(void);
/* The endless net it opened is told by the scene that follows, not in a
 * line (src/director/camp_story.c). */
void meta_endless_unsaid(void);
/* What the run just over unlocked, up to `max` lines; how many. */
int meta_unlocked(const char **out, int max);
/* The closest unlock still ahead, a line, or NULL. */
const char *meta_next_goal(void);

#endif
