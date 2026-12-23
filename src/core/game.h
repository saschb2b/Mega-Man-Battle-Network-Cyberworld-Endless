/* Scene management and shared game entry points. */
#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>

#include "rom_text.h"   /* ROM_NAME */

typedef struct {
	const char *name;
	void (*enter)(void);
	void (*update)(void);
	void (*draw)(void);
	void (*leave)(void);
	/* a frame its update did not run, Options or the touch controls'
	 * menu over it (frame_loop.c); NULL none */
	void (*held)(void);
} Scene;

void scene_set(const Scene *s);
/* The scene the frames run (frame_loop.c), NULL before the first */
const Scene *scene_current(void);
/* A part above the scenes watching each frame, after its update and
 * before its drawing (it reads the game, never changes it), and the
 * game's end; set at the start (start_net.c: Discord's presence), NULL
 * none */
extern void (*frame_watch)(void);
extern void (*quit_watch)(void);

extern const Scene scene_error;
extern const Scene scene_title;
extern const Scene scene_intro;   /* the start: the boot screen and the GitHub notice, then the title */
extern const Scene scene_gallery;
extern const Scene scene_emu;     /* the game itself, on the embedded core */
extern const Scene scene_launcher; /* the ROMs before the game: the cartridges and PLAY (src/launcher/) */
extern const Scene scene_saves;    /* SAVES: export, import, Undo (src/saves/) */
extern const Scene scene_rollbench; /* --dev rollbench: what a rollback would cost here (src/dev/rollbench.h) */
extern const Scene scene_arena;    /* --dev arena: a Practice NetBattle on two linked cores (src/online/arena.h) */

/* The launcher: at a start, shown where it is wanted (LAUNCHER_AUTO: no
 * BN6, the first start, a cartridge gone since the last), always (LAUNCHER_OPEN) or
 * never; true when it shows, `begin` starting the game at its PLAY.
 * `rom_dir` where copies are kept (NULL: the data folder's rom/),
 * `defaults` also look in the desktop's usual library folders */
enum { LAUNCHER_OFF, LAUNCHER_AUTO, LAUNCHER_OPEN };
bool launcher_start(int mode, const char *rom_dir, bool defaults, void (*begin)(void));
/* ... whether this build has it: the desktops and the phones, not the 3DS,
 * a PortMaster handheld or the browser (whose page chooses the ROMs) */
bool launcher_here(void);
/* ... over the title, to add or see the ROMs (its R); false where there is none */
bool launcher_open(void);
/* A drop on the title brings up the ROMs screen with the files already checked. */
bool launcher_title_drop(void);
/* Each frame of the game, whatever its scene: a desktop's ROMs shared with
 * the devices of its network (launcher_share.h), the question of one that
 * asks put over the picture (launcher_ask.h). Its end with the game's */
void launcher_share_frame(void);
void launcher_share_end(void);
/* SAVES over the title (saves.h): export, import, cloud sync; false in a run */
bool saves_open(void);
/* The ROMs in a headless run's state: those read (`roms` bn6 bn5 bn4,
 * none), and where the ROMs screen is up the cartridges it shows
 * (`cartridges`), the piece under the cursor (`romfocus` bn6, bn5, bn4,
 * copy, alt for the second button, play) and the note under it (`romnote` its
 * words, `romnotekind` info, good or bad). Where ROMs may be copied between
 * devices, how that stands: `romcopy` offered, asking or coming, `romshare`
 * off, on, asked or sending, and `shareask` while the question is up
 * (launcher_ask.h). Reads only. */
void launcher_describe(FILE *f);
extern bool emu_resume_requested; /* scene_emu continues the saved run */
extern bool emu_from_title;       /* ... or begins one, as a player does, at the title or in SAVES: not a test's start on a layer */
/* A quit (or iOS's background) in the game: the run kept where MegaMan
 * stands, on a won battle's way back the game run on to him free first
 * (director_settles) */
void emu_keep_run(void);
/* Options' Return to title in a run (scene_emu.c): whether the game is
 * the scene and may be left for the title, the line on where the run goes
 * on from (the quit prompt's; NULL before the first layer, no run to
 * save yet), and the run kept as a quit keeps it, then the title's menu */
bool emu_title_offered(void);
const char *emu_title_where(void);
void emu_to_title(void);
extern bool emu_start_in_town;    /* scene_emu starts the run in the town (NEW GAME) */
extern bool emu_start_at_home;    /* ... or at home before its first layer's act (--scene home) */
extern bool emu_story;            /* the run was begun or continued on the title: the base camp's scenes are told in it (camp_story.c) */
/* Read the checkpoint's location and the area that drew it. */
const char *emu_saved_place(uint32_t seed, int depth, bool *home, int *area);
/* Save the battle from its RESULT or, after GAME OVER, the summary. */
void battle_clip_watch(bool active, bool deleted);
bool battle_clip_update(bool summary);
/* The seven-pixel strip at y. On the summary it starts at x, otherwise
 * centred below the battle. Returns the occupied width, zero if absent. */
int battle_clip_draw(int x, int y, bool summary);
void battle_clip_close(void);
void battle_clip_describe(FILE *f);
extern bool title_summary;          /* the title opens on the finished run's summary */
/* ... or out of the short net's end (src/director/camp_scenes.c), which had
 * that summary in it: out of its white, the light of it running round the
 * endless mark, or out of the black START left. Where that win opened the
 * endless net, its first key leads to the setup, not to the menu. */
enum { TITLE_PLAIN, TITLE_FROM_WHITE, TITLE_FROM_BLACK };
extern int title_arrival;
extern bool title_setup;            /* ... or on the setup after NEW GAME (--scene setup, for a capture) */
extern bool title_runs;             /* ... or the personal runs after an import */
extern bool title_menu;             /* ... or on its menu (back from SAVES) */
extern bool title_unloaded;         /* ... on its menu, saying CONTINUE's checkpoint did not load (issue #1000) */
/* ... the title in a headless run's state, a fact a line: its step (start,
 * opening, menu, runs, setup, summary, leaving), its menu's row (new,
 * continue, options), the saved run's layer, the profile's runs, best and
 * marks, and the setup's lines where it is up: scene_title.c */
void title_describe(FILE *f);
/* The finished run's summary (title_summary.c; docs/game/meta/), as BN6's
 * battle's RESULT in two beats: the run (how it ended, how far, MegaMan's
 * word, title_lines.h), then the records (the Library, the best, what it
 * opened and the closest goal); a helped run's helpers on the band. Over the
 * title, and in the base camp's ending over the game (camp.c). Opened on
 * the run; a frame of it, true as the player closes it (A or START turns to
 * the records, then closes them); whether it shows; its picture's top left
 * at (x0, y0). `own_run`: a run of the player's own waits on the title,
 * which a dive's end sends them back to. */
void title_summary_open(bool own_run);
bool title_summary_update(void);
bool title_summary_shown(void);
void title_summary_draw(int x0, int y0);
/* ... closed there, its records drawn on: their best runs on from what it
 * was, `past` layers of it, and is drawn again over all that goes dark */
void title_summary_run_on(int past);
void title_summary_best_draw(int x0, int y0);
/* ... and in the state's words while it shows: its screen, how the run
 * ended and where, its rows, the battle data a loss gave, what it opened */
void title_summary_describe(FILE *f);
/* Whether the title is showing a failed CONTINUE. */
void title_unloaded_describe(FILE *f);
extern char title_cause[48];       /* ... where MegaMan was deleted ("by DiveMan in Sky HP") */
extern char title_cause_short[40]; /* ... the same with the area's short name, "" for none */
extern char title_learned[24];     /* ... the guardian whose battle data that first fight gave, "" for none */
extern bool title_new_best;         /* ... deeper than any run before */
extern bool title_won;              /* ... the run was won: the short net's Nest fell */
extern int title_dive;              /* ... a dive of the week's net: its best layer this week (weekly.c), 0 none */
extern uint32_t title_seed;         /* NEW GAME's seed when not 0 (--seed on the title: a session replays) */

/* The run's closing fight, shown on the reworked RESULT screen
 * (src/director/battle_defeat.c fills it; src/scenes/title_summary.c draws
 * it): what kind of battle ended the run, the primary culprit (exact battle
 * NameID, guardian index, remaining HP/MaxHP, how many foes stood), the
 * area, MegaMan's last HP, and a 1:1 battle crop centred on the culprit for
 * viruses and mugshot-less foes. */
enum {
	END_NONE, END_VIRUS, END_GUARDIAN, END_SUPER_BOSS, END_DUEL,
	END_GATE, END_COPY, END_SERVER, END_DARKLOID, END_CREW, END_WON
};
#define END_SNAP_W 46
#define END_SNAP_H 56
typedef struct {
	int kind;                  /* END_* */
	int navi;                  /* guardian/boss/duel navi index (guardians.h), 0 none */
	int foe_id;                /* the battle name's ID, 0 if unknown */
	char foe_name[ROM_NAME];   /* primary culprit's battle name ("Bass", "HeatManEX", "Piranha2") */
	char area[32];             /* clean area name ("Undernet", "Robot Control Comp") */
	int foe_hp, foe_max_hp;    /* culprit's HP left and max HP at deletion, 0 unknown */
	int foes_alive, foes_total;/* foes still standing and total in that battle */
	int mm_hp, mm_max_hp;      /* MegaMan's HP right before the fatal hit, or left on win */
	uint32_t battle_frames;    /* the fight's DeleteTime frames */
	bool has_snap;             /* true when snap holds a 1:1 crop of the culprit in battle */
	uint32_t snap[END_SNAP_W * END_SNAP_H];
} TitleEnd;
extern TitleEnd title_end;


void error_show(const char *msg);
void error_roms(const char *folder);
/* Where the error screen may keep ROMs copied from another device, and the
 * way on once they are all in; before it is shown */
void error_copy_to(const char *dir, void (*begin)(void));
/* The read-only cartridge check on a system without a picker; `ended` why
 * the last copy from another device stopped, "" for nothing to say. */
void launcher_draw_check(int tick, char note_lines[][96], int count, const char *ended);

/* Seeded PRNG (xorshift). The run seed makes a run reproducible. */
uint32_t rng_next(void);
int rng_range(int lo, int hi); /* inclusive */
void rng_seed(uint32_t s);
uint32_t rng_state(void);    /* to put back after an aside, */
void rng_restore(uint32_t s);   /* ... with this */

extern char g_data_dir[512];

#endif
