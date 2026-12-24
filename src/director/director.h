/* The run on the game's own engine: layers, exits, loot and encounters. */
#ifndef CW_DIRECTOR_H
#define CW_DIRECTOR_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdint.h>

#include "capsule.h"
#include "director_steps.h"
#include "duel_record.h"
#include "story.h"   /* (how far it is told, in a headless run too) */

/* The Net Square the gate leads to, as it calls it (--dev online's, else
 * the one picked in network.ini), the player's name and his identity there
 * (16 bytes, NETWORK_ID_BYTES): false where no name or identity is kept
 * yet. CONTINUE into a dive calls it so (issue #759). */
bool director_gate_address(char *url, size_t url_n, char *name, size_t name_n, uint8_t *identity);
/* Builds the run's current layer in its area's map and warps MegaMan in. */
bool director_start_layer(void);
/* The saved run's act note and area for the title's list. */
const char *director_saved_place(uint32_t seed, int depth, bool *home, int *area);
/* A new run: Lan in the town, the first layer built for the port's jack-in. */
bool director_start_run(void);
/* A new run's start, just booted, before its setup reaches the game
 * (dive_start.c): a kept boot state made again told the statistics, and
 * on the week's dive MegaMan read as the boot left him; ... and once its
 * setup is in the game, the dive's start kept to post with its end
 * (docs/online/weekly-net.md, The start's fingerprint). */
void director_start_seen(void);
void director_start_noted(void);
/* The core's ROM copy as the game's own NEW GAME needs it (before its boot):
 * the chip records the All * helper changed for a run before, put back. */
void director_before_boot(void);
/* Lan is in the town (at the run's start, or jacked out from Lan's HP);
 * MegaMan is in Lan's HP. */
bool director_in_town(void);
bool director_in_hp(void);
/* World height of the home floor for a CONTINUE or a dev placement. */
int director_hp_height(int x, int y);
/* Where Lan or MegaMan is at home: "Lan's HP", or the town's name; in a
 * scene of the base camp, there (camp.c). */
const char *director_place_name(void);
/* The first older portal open in Lan's HP (docs/world/home/going-back.md): its
 * number (lanhp.h), -1 none. */
int director_older_portal(void);
/* The portal of a special route's way open in Lan's HP (docs/game/liberation/special-routes.md,
 * Special routes), -1 none. */
int director_route_portal(void);
/* The town's hour at this visit (docs/world/home/time-of-day.md): 0 morning, 1
 * afternoon, 2 evening, 3 night; and the hour its picture is tinted by
 * while Lan stands on its map (0 none; TOWN_DAWN the story's first
 * morning, camp.h's, in his house too), `box` whether a chat box is open
 * over it (the drawing reads them: draws change nothing). */
#define TOWN_DAWN 4
int director_town_hour(void);
int director_town_tint(bool *box);
/* What is drawn into the core's own picture asks for it (emu_picture_inks,
 * emu_picture_pixels) once it has something to draw: a PSP shows a picture
 * nobody asked for as gpSP made it. Lan's footprints in December, on the
 * exposed pavement (into `world` in rows of `stride`, voxel mode's map;
 * NULL the picture); and his house's TV. */
void director_snow_steps(uint32_t *world, int stride);
void director_house_tv(void);
/* An area's game's own in the picture, Robot Control's embers and Sky's
 * dark; over voxel mode's world, `hud` then the pixels the canvas keeps,
 * each of theirs one of them (NULL otherwise) */
void director_area_picture(uint8_t *hud);
/* The base camp's scenes (camp.h): the wall's screen and the room's light
 * in the picture, and what is drawn over it */
void director_camp_picture(void);
void director_draw_camp(void);
bool director_camp_lights(void);   /* whether every pixel of the map is that picture's own */
/* The way into the Net in the place of BN6's tunnel (jack_in.c), as long as
 * that is under way; and how the game's next frame is to run: covered by it
 * (emu.h's EMU_FRAME_COVERED) or 0 */
void director_jack_in_picture(void);
unsigned director_frame_how(void);
/* The small light on the pad MegaMan has left by (leave_light.c) */
void director_draw_leave_light(void);
bool director_in_camp(void);   /* that picture is what shows: a scene under way, or Lan's room in the morning after it */
extern int director_dev_story;   /* --dev story=N: its scene N as the run begins; 99 the story as a run of the title's has it (what is told before: story.h) */
extern int director_dev_other;   /* --dev otherhome=N: the other MegaMan is at the lab, 1 helped, 2 left (other_mega.h) */
/* A deletion's scene waits for the game to be booted again (GAME OVER left
 * it on its own title), and begins once it is; the game's scene left: a
 * scene under way there ends untold. */
bool director_camp_boots(void);
void director_camp_booted(void);
void director_camp_shut(void);
/* The ways lit at home (Lan's HP's portals, docs/world/home/): each one's area,
 * its guardian (0 none: a trip back), and whether it goes back to an area
 * won; at most `most`, how many. */
typedef struct { int biome, navi; bool back; } DirectorWay;
int director_home_ways(DirectorWay *out, int most);
/* A run is under way on the layers (it has been saved). */
/* The guardian's battle the run's core did not fight (the shared dive's
 * party core, party_play.h) over: won or not, MegaMan's HP left written
 * into the run, and the guardian's course on as after a fight of its own;
 * HP 0, he was deleted, and the run ends as a deletion ends it */
void partner_end_battle(bool won, bool guardian);
void director_party_over(bool won, int hp);
bool director_on_layer(void);
/* The guardian whose battle runs (his navi index, guardians.h), 0 in any
 * other battle or none. */
int director_guardian_battle(void);
/* A battle of the run's is on (any: a random one, a guardian's, a duel);
 * ... ProtoMan's duel (docs/game/rival.md) */
bool director_in_battle(void);
bool director_dueling(void);
/* The layer's Mystery Data (the shared dive's finds, docs/online/shared-dive.md):
 * how many it holds (0 off a layer), whether the k-th is opened, and where
 * it stands in world units; the k-th is the same on every game of the
 * layer's seed. */
int director_md_count(void);
bool director_md_opened(int k);
void director_md_place(int k, int *x, int *y, int *z);
/* The layer's Chip or BugFrag Trader's kind (TraderKind, trader.h), -1
 * for none */
int director_trader_kind(void);
/* The guardian the layer's exit waits on (his navi index), 0 where it
 * opens without one or he is beaten (the second screen's next step) */
int director_guardian_waiting(void);
/* The NaviCust's board as it stands (the second screen, issue #76): why
 * RUN would bug, in MegaMan's words, or NULL; whether program variant `v`
 * (program * 4 + its colour's) fits its free cells as they stand; the
 * variant in slot `slot` of its BN6_NAVICUST_SLOTS, 0 for an empty one,
 * which others may follow */
const char *director_board_bug(void);
bool director_board_fits(int v);
int director_board_program(int slot);
/* What the drawing reads of the game, taken after each frame, before the
 * update: on a 3DS the next frame runs on another core while this one is
 * drawn, and a read of the game then waits for it. */
void director_see(void);
/* The layer's map over the picture while SELECT is held (drawing only). */
void director_draw_map(void);
/* The layer's Mystery Data counters over the picture, a few seconds after L. */
void director_draw_counts(void);
void director_draw_archive(void);
bool director_archive_shown(void);
void director_archive_online(void);
void director_archive_close(void);
void director_archive_update(uint32_t keys);
void director_archive_draw(void);
void director_archive_describe(FILE *f);
/* ... the picture's row under them while they show, else 0 */
int director_counts_bottom(void);
/* ... and their left edge, the picture's width while they do not */
int director_counts_left(void);
/* The run's reward pick (reward_pick.h): a pick's flag as its script set
 * it (EV_PICK, SetEventFlag's hook); after each frame (director_update,
 * after the events), a pick its script asked for opens, and the script
 * its choice runs starts once the game takes it; while it is up, a frame
 * of its keys (the GBA's, the autopilot's), the game held under it; its
 * picture over the game's; put away as the game's scene is left. */
void director_pick_flag(int flag);
void director_pick_watch(void);
bool director_pick_shown(void);
void director_pick_keys(uint32_t keys);
void director_draw_pick(void);
void director_pick_shut(void);
/* ... in the state's words: which pick, its rows' offers, the cursor's row and what it is, whether A would take it */
void director_pick_describe(FILE *f);
/* The courier's board holds the field until the player accepts or leaves. */
bool director_requests_shown(void);
void director_requests_keys(uint32_t keys);
void director_requests_shut(void);
uint32_t director_requests_after(uint32_t keys);
void director_draw_requests(void);
void director_draw_request_clear(void);
void director_requests_describe(FILE *f);
/* The ROUTE panel (fork_panel.h; docs/game/ways-on.md): up while the run's
 * ways on are chosen at a pink pad, the game held under it; a frame of its
 * keys, its picture over the darkened field, put away as the scene is
 * left, and in the state's words (ways, waykinds, wayrow, wayto, wayready) */
bool director_fork_shown(void);
bool director_fork_visible(void);   /* also while its two halves slide apart */
/* ... the page it shows (0 the ways on, 1 the ways back) and the row of it its cursor is on, from 0 */
int director_fork_page(void);
int director_fork_row(void);
void director_fork_keys(uint32_t keys);
void director_draw_fork(void);
/* Each frame the scene shows: the closed screen's halves parting over the game (fork_panel_draw.c) */
void director_fork_tick(void);
void director_fork_shut(void);
void director_fork_describe(FILE *f);
bool director_radio_at(void);
bool director_radio_action(bool cut, bool listen);
void director_draw_radio(void);
void director_draw_echo(void);
void director_echo_frame(void);
void director_radio_frame(void);
/* The Battle Lab's builder (lab.h; docs/game/battle-lab.md): whether its
 * screen is up over the held game, its keys a frame, its picture, and the
 * watch after each frame of the game that brings it back as its battle
 * ends */
/* ... opened over the game held on its map, with every family the engine
 * holds where `all` (a dev step's), else those MegaMan has battle data on */
void director_lab_open(bool all);
bool director_lab_shown(void);
/* ... BN6 bringing the set's field up under it: the game's frames run, fast, its keys none */
bool director_lab_loading(void);
void director_lab_keys(uint32_t keys);
/* ... the Lab's folder in BN6's own folder editor (lab_folder.h): whether it is up, and the keys BN6 gets there */
bool director_lab_editing(void);
uint32_t director_lab_edit_keys(uint32_t keys);
/* SciLab's keynote on the core's frames (keynote_show.h): while it is on, the keys the game gets, what follows each of its
 * frames in place of the director's own update, what is drawn over the picture; and its end, all put back (none on: nothing) */
bool director_keynote_on(void);
bool director_keynote_shown(void);   /* ... and the picture is the hall's, not the game's own on its way into the dark */
/* The row under START's hint in the picture's corner, there and in a scene
 * at the base camp, else 0: fast forward's mark goes under it */
int director_keynote_hint(void);
int director_camp_hint(void);
uint32_t director_keynote_keys(uint32_t keys);
void director_keynote_frame(void);
void director_keynote_draw(void);
void director_keynote_end(void);
/* ... and SciLab's mail of it (keynote_news.c), told of after a frame of the run's or home's; `field`: the map is free for news */
void director_keynote_news(bool field);
/* `keynotemail told N seen 0|1 due|offered|quiet`, and `keynote STATE cue N box K/N` while the show is on (tests/scenarios);
 * and a dev step's: from its scene `at` on, or its mail due (`mail`) */
void director_keynote_describe(FILE *f);
void director_dev_keynote(const char *at);
void director_draw_lab(void);
void director_lab_watch(void);
/* ... and the keys the game gets after it: none held as it left, until let go */
uint32_t director_lab_after(uint32_t keys);
/* The sparring HeelNavi's screen in Lan's HP (spar.c; docs/world/level-design/virus-battler.md,
 * Practice at home): up over the held game, its keys a frame, its
 * picture, the keys the game gets after it (none held as it left, until
 * let go), and shut as the scene leaves */
bool director_den_shown(void);
void director_den_keys(uint32_t keys);
/* What Lan's friends remember, read as the game starts. From then on it is
 * read again wherever the profile is (achievements_loaded). */
void director_friends_open(void);
extern int director_dev_friends, director_dev_lost;
bool director_cafe_playing(void);
void director_cafe_keys(uint32_t keys);
void director_draw_cafe(void);
void director_draw_patrol(void);
/* A friend's scene on a dive (duty_stage.c), over the held game like a
 * cafe game's, and shut as the scene leaves */
bool director_duty_playing(void);
void director_duty_keys(uint32_t keys);
void director_draw_duty(void);
void director_duty_shut(void);
/* Either of them is over the picture, its wipes and its last words too */
bool director_scene_shown(void);
void director_draw_den(void);
uint32_t director_den_after(uint32_t keys);
void director_den_shut(void);
bool director_spar_shown(void);
void director_spar_keys(uint32_t keys);
void director_draw_spar(void);
uint32_t director_spar_after(uint32_t keys);
void director_spar_shut(void);
/* The NaviCust's bug named over the PET as its RUN leaves it, a few seconds. */
void director_draw_bug_note(void);
/* The layer's map in w x h from (x, y), for the second screen (issue #73),
 * whose frame names the layer; nothing off a layer. */
void director_draw_layer_map(int x, int y, int w, int h);
/* The run's folder as the game holds it: BN6_FOLDER_ENTRIES entries,
 * chip | code << 9 (zeros where the game's memory is not there) */
void director_folder_now(uint16_t *folder);
/* The pack's chips as the game holds them: up to `most` of them (chip |
 * code << 9) and their counts, by chip and its record's codes; how many */
int director_pack_now(uint16_t *entry, uint8_t *count, int most);
/* MegaMan's HP as the top screen shows it: the Navi's on the map, his
 * battle object's in a battle */
void director_megaman_hp(int *hp, int *max);
/* A liberation's board (docs/game/liberation/): its dark panels recoloured
 * in the core's picture, and its phase, par, banner and command menu over
 * it. */
void director_tint_board(void);
/* The Glitch layer's tears and its copy over the core's picture (glitch.c,
 * docs/game/glitch-layer.md). Reads the update's state. */
void director_glitch_frame(void);
void director_draw_board(void);
/* ... and where its corner starts, the Order Points at the picture's top
 * right: the picture's right edge where no board is up */
int director_board_corner(void);
/* The rival's scorecard on the field and the clock in battle (docs/game/rival.md).
 * A NetBattle has no target. A held race clock has no elapsed time to draw. */
typedef struct {
	uint32_t target, elapsed;
	bool active, no_hit, hit;
} DuelDisplay;
enum { DUEL_X = 158, DUEL_Y = 18, DUEL_W = 80, DUEL_H = 33 };
DuelDisplay director_duel_display(void);
DuelFinish director_duel_finish(bool won, bool spared);
const char *director_duel_mark(int result);
void director_draw_race(int x, int y, DuelDisplay race);
void director_draw_duel(void);
bool director_duel_shown(void);
void director_duel_keys(uint32_t keys);
void director_duel_shut(void);
/* SciLab Real Operation (Operation Battle): live 3-chip bar, gauge tick
 * and tactical column bracket over BN6's battle frame (docs/game/real-op.md). */
void director_draw_op_battle(void);
/* CircusMan's tent: the panel BN6 lights under MegaMan's feet, where it
 * drops, marked over his sprite while a step can still clear it. */
void director_draw_tent(void);
/* Quitting on a layer's map, free to move: the run is saved there
 * (CONTINUE resumes it where MegaMan stood); false when it could not be. */
bool director_can_suspend(void);
bool director_suspend(void);
/* A state's lines on the saves: what a quit now would keep (`quit here`,
 * `after`, `talk`, `pet`, `checkpoint`) and the checkpoints saved since
 * the start (`saves N`) */
void director_quit_describe(FILE *f);
/* Each frame's keys as the game takes them: a talk or the PET opened by
 * them finds the run saved before it, for a quit (director_save.c) */
void director_before_keys(uint32_t keys);
/* The quit prompt's line on where the run goes on from */
const char *director_quit_where(void);
/* A quit on a won battle's way back to the map (its RESULT, the fade, the
 * map's entry), or as a layer's exit is taken (its warp, the arrival
 * before the next layer's checkpoint), where BN6 still holds MegaMan: true while the game is to
 * run on to him free before the run is kept (scene_emu.c's emu_keep_run),
 * the watch each frame that knows it, the keys of each frame run on (A
 * paging the RESULT), and the director's talks held back meanwhile
 * (director_settle.c). */
bool director_settles(void);
void director_settle_watch(void);
uint32_t director_settle_keys(int frame);
void director_settling(bool on);
/* ... whether a quit now keeps the run where MegaMan is: free, or run on to free */
bool director_quit_keeps(void);
/* The map's name as BN6 shows it on entering, and the PET's PLACE: the
 * run's (map_label) or, for the Net Square, its own. */
void director_map_label(const char *name, const char *place);
/* A layer of the run in a label's letters: "Layer 4", and "Deep Net 4" on
 * the week's dive, a net of its own */
const char *director_layer_label(int depth);
/* The PET's Save: a checkpoint where MegaMan stands, once he is free to
 * move on the map; whether one is due (none in the town before the run's
 * first layer, a note says so). */
bool director_save_here(void);
/* Whether the PET's Save's checkpoint was just taken (once: its box is
 * pet.c's to open, docs/game/pet.md, Save). */
bool director_pet_saved(void);
/* After a CONTINUE, once a frame: MegaMan held by BN6 with nothing under way
 * is let go (director_hold.c, issue #23) */
void director_hold_watch(void);
/* A Navi on the net has named the act's guardian this session. */
bool director_guardian_heard(void);
/* Lan (or MegaMan) is on the map the run put him on: the picture can show. */
bool director_arrived(void);
/* What a player sees, in words, one fact a line (remote play). */
void director_describe(FILE *f);
/* The pad's keys on their way to the game: on the map L is MegaMan's
 * word on where they are. */
uint32_t director_keys(uint32_t keys);
/* ... and last, B turned round where MegaMan or Lan walks free and the
 * player runs always (field_buttons.h, field_run.c): the pad alone runs, B
 * held with it walks; elsewhere the keys as they came */
uint32_t director_run_keys(uint32_t keys);
/* A's reach on the Net wide (Options' A's reach, field_buttons.h) */
bool director_reach_wide(void);
/* Rebuilds the saved run's layer and restores the game at its checkpoint;
 * false where the checkpoint did not load, nothing entered or saved and
 * the run's files as they were (the caller goes back to the title). */
bool director_resume(void);
/* Once a frame, after the game's frame: exits and encounters. */
void director_update(void);
/* Once a frame: HPMemory at BN6's soft cap, offered nowhere for nothing: the Net Dealer's row out of stock, the
 * Guardian Data's flag, the rich Mystery Data's stand-in (director_hp_cap.c, issues 934 and 967). */
void director_hp_cap_frame(void);
/* Where the test autopilot heads (grid panel): the guardian, to talk to
 * (*talk), or the exit pad. */
bool director_goal_panel(int *x, int *y, bool *talk);
/* Dev tools: MegaMan walks a layer's map (not a battle, a menu, a warp). */
bool director_on_map(void);
/* ... whether MegaMan walks BN6's map at all, run by the director or not:
 * a run's layers, the town and Lan's HP, and the Net Square, which BN6's
 * map engine runs with the director stopped (issue #1113: the touch
 * D-pad's diagonals there) */
bool director_field_walk(void);
/* SELECT's map of the layer shows over the picture: what is drawn over
 * the layer's field (a diver's name, a ring) waits under it. */
bool director_map_over(void);
/* What stands over the layer's field in the picture now (issue #781;
 * director_cover.c): nothing, BN6's chat box, a title card of ours (an
 * act's, an area's, a guardian's), BN6's fade or a warp, or no field at
 * all (a battle, BN6's menus, SELECT's map). Everything we draw over the
 * field asks it first: under a chat box only above the box, under the
 * rest nothing at all. */
enum { COVER_NONE, COVER_CHAT, COVER_CARD, COVER_FADE, COVER_AWAY };
int director_cover(void);
/* ... in the state's words: none, chat, card, fade, away. */
const char *director_cover_name(int cover);
/* The director lets go of the game (the real world's tour). */
void director_stop(void);

#endif
