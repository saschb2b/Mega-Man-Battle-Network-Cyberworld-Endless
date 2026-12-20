/* The run on the game's own engine: layers, exits, loot and encounters. */
#ifndef CW_DIRECTOR_H
#define CW_DIRECTOR_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdint.h>

#include "emblem_popup.h"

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
/* Where Lan or MegaMan is at home: "Lan's HP", or the town's name. */
const char *director_place_name(void);
/* The first older portal open in Lan's HP (docs/world/home/going-back.md): its
 * number (lanhp.h), -1 none. */
int director_older_portal(void);
/* The portal of a special route's way open in Lan's HP (docs/game/liberation/special-routes.md,
 * Special routes), -1 none. */
int director_route_portal(void);
/* The town's hour at this visit (docs/world/home/time-of-day.md): 0 morning, 1
 * afternoon, 2 evening, 3 night; and the hour its picture is tinted by
 * while Lan stands on its map (0 none), `box` whether a chat box is open
 * over it (the drawing reads them: draws change nothing). */
int director_town_hour(void);
int director_town_tint(bool *box);
/* Lan's footprints in December, on the exposed pavement. */
void director_snow_steps(uint32_t *px, int stride, const uint32_t *tags);
void director_house_tv(uint32_t *px);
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
 * (program * 4 + its colour's) fits its free cells as they stand */
const char *director_board_bug(void);
bool director_board_fits(int v);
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
void director_echo_frame(uint32_t *pixels);
void director_radio_frame(uint32_t *pixels);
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
 * in the core's frame `px` (240 x 160, the core's own pixels), and its
 * phase, par, banner and command menu over the picture. */
void director_tint_board(uint32_t *px);
/* The Glitch layer's tears and its copy over the core's frame `px`
 * (glitch.c, docs/game/glitch-layer.md). Reads the update's state. */
void director_glitch_frame(uint32_t *px);
void director_draw_board(void);
/* The rival's duel: its clock against ProtoMan's time, in battle (docs/game/rival.md). */
void director_draw_duel(void);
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
/* Dev: MegaMan put at world (x, y) facing `face` (0-7, else unchanged). */
void director_dev_place(int x, int y, int face);
/* ... at the centre of the panel of the map that holds world (x, y): where
 * BN6 pushes him off a wall a little, he stays on that panel (a scenario's
 * panels apart on a layer it does not know, the shared dive's) */
void director_dev_place_panel(int x, int y, int face);
/* ... in the layer's signature, on the free panel nearest its anchor (the
 * "sig" step: docs/world/level-design/identity.md); false on a layer without. */
bool director_dev_signature(void);
/* ... two panels from the layer's Glitch warp, or a Glitch layer's copy
 * (the "glitch" step: docs/game/glitch-layer.md); false where none stands */
bool director_dev_glitch(void);
/* ... beside the layer's first NAME, as a player walks up to it (the "by"
 * step, docs/devtools/play.md): a --talk's kind, a Mystery Data by its
 * colour (green, blue, purple) or a lock (block), on the nearest free floor;
 * a pad (exit, return, teleport) on it, or two panels off it
 * ("exitside"); "npc2" the layer's second. False where the layer has none. */
bool director_dev_by(const char *name);
/* ... and the way he faces, BN6's eight (UP first, clockwise): the pad's
 * AHEAD in a test's input */
int director_dev_facing(void);
/* ... on a dark layer's board, on the clean panel beside the nearest panel
 * of kind `what` the walk reaches, facing it (the "board" step,
 * liberation_describe.c: dark, pair, sneak, item, trap, bonus, darkhole,
 * ring, guardian, darkloid, mate; an item's by what it holds: orderpoints,
 * heart, key, zenny, chip, route; next: where the board's autopilot would
 * stand him, liberation_auto.c; over: BombLiberation's flier over the
 * nearest plain dark panel); false where the walk reaches none */
bool director_dev_board(const char *what);
/* ... and BN6's camera left still, mode 0 with no one holding it, as a
 * board's hold never let go left it (the "camera still" step, camera.c;
 * issue #1016) */
void director_dev_camera_still(void);
/* A battle of a dark layer's board under way that is not the Darkloid's
 * (--dev libwipe wins it at once: liberation_describe.c) */
bool director_dev_lib_fight_other(void);
/* A test's start at home (--scene home, docs/world/home/): the next act's
 * layer built behind Lan's HP's portals, MegaMan on its blue pad, as an
 * act's exit takes him. */
void director_dev_home(void);
/* Dev (the town's tour): home's words said, so no chat opens as it warps
 * from place to place. */
void director_dev_hush_home(void);
/* Dev (the battle step): the layer's next random battle, at the first
 * moment MegaMan is free on its map. */
void director_dev_battle(void);
/* Dev (the foes step, issue #82): a battle at once with these enemies, at
 * the first moment MegaMan is free on a layer's map, in BN6's engine
 * whatever the layer: "200@52/01@43", each an enemy id in hex at its panel
 * (column 1-6, then row 1-3), "mm@CR" MegaMan's (2,2 where none), on a
 * plain field with nothing else on it (the families moved into the engine,
 * xvirus.h, beside BN6's own); false, nothing due, where it names none. */
bool director_dev_foes(const char *spec);
/* ... the same battle as the Battle Lab's test, inside a snapshot of the game (lab_battle.h): its result printed */
bool director_dev_lab(const char *spec);
/* Dev (the xrecord step, issue #82): a battle record of BN5's, "ADDR" its
 * address in BN5's ROM in hex (its battle tables' BattleSettings: build.py
 * xrecords lists them), fought at once in BN6's engine as a territory's
 * random battle would be (xbattles.h: its foes by BN6's ids at its
 * panels, its field as BN6's, its green Mystery Data by BN5's rule and
 * rows, its rocks), at the first moment MegaMan is free on a layer's map,
 * whatever the layer; "ADDR UP" with its viruses UP versions up (BN5's
 * index: V1EX one up from V1). False, nothing due, where it cannot be
 * fought (the log says why). */
bool director_dev_xrecord(const char *spec);
/* Dev (the status step, issue #82): the battle's enemies struck at once
 * with a status as a hit gives it, BN6's engine left to act on it as their
 * next frame starts (docs/multirom/families.md): "freeze
 * 90", "paralysis 60 200" (only enemy id 0x200), "bubble", "drag", "slide";
 * the frames it lasts (60 where none) for the three that last. The
 * enemies struck, how many; 0 where it names none or no battle is on.
 * "panel C R TYPE" sets a panel's type instead (the engine's 13-15 too:
 * BN5's lava and sea, BN4's Hole), 1 where it did. */
int director_dev_status(const char *spec);
/* Dev (the chip step, issue #82): chip ID in code CODE (a letter or *) in
 * the folder's first N entries (one where none), owned as BN6 marks a chip
 * it gives, and given to the pack N + 1 times (BN6's GiveChips, which puts
 * it in the Library too; the pack's counts hold the folder's copies, so one
 * is the pack's own): "203 L", "0x1C0 * 3". The entries written, 0 where it
 * names none or the game's folder is not there yet. */
int director_dev_chip(const char *spec);
/* The folder step ("0:folder 2"): MegaMan's first folder copied into
 * folder K (2 Folder 2 with its Regular and TagChips, 3 the Extra folder),
 * as a run that held more folders would (the Net Square's folder choice,
 * docs/online/arena/). False where K is neither or the folders are not
 * there yet. */
bool director_dev_folder(int k);
/* The run saved with BN6 holding MegaMan by the mask's holds (director_hold.h's
 * HELD_*), which no save of the run writes: a CONTINUE's recovery tested */
void director_dev_hold(unsigned mask);
/* A dev step's: every panel of the layer seen, for the map (--dev mapall). */
void director_dev_reveal(void);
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
/* ... on to the next layer, or the next guardian's (arriving in the room
 * before its arena), or to grid panel (x, y) of this one. */
bool director_dev_next_layer(void);
/* The run home between acts from a layer, as an act's last exit takes it (a test's step, "home") */
bool director_dev_go_home(void);
bool director_dev_guardian(void);
bool director_dev_warp_cell(int x, int y);
/* The director lets go of the game (the real world's tour). */
void director_stop(void);
/* Test hook (--net-biome): every layer in this biome. */
extern int director_debug_biome;
/* Test hook (--net-biome xN): every layer in another game's net area N
 * (docs/multirom/), as NET_AREAS + N, where its ROM is beside BN6's. */
extern int director_debug_area;
/* --net-biome's value: a biome, or xN another game's area N. */
void director_net_biome_arg(const char *v);
/* --talk: chats to open at given frames (director_dev.c) */
extern const char *director_dev_talks;
/* --dev recordings shows the complete list for headless PET screenshots. */
extern bool director_dev_recordings;
extern int director_dev_crosstalk;   /* --dev crosstalk=1..3 forces a reading at an eligible fork. */

#endif
