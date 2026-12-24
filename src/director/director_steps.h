/* The director's scripted controls for tests, captures and the dev menu. */
#ifndef CW_DIRECTOR_STEPS_H
#define CW_DIRECTOR_STEPS_H

#include <stdbool.h>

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
/* ... and the keys the area's game asks for (area_game_asks), or
 * ChargeMan's train of one who knows its course (train_asks), a bit each
 * in kitchen_asks' order: ASKED there */
unsigned director_dev_asked(void);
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

/* ... on to the next layer, or the next guardian's (arriving in the room
 * before its arena), or to grid panel (x, y) of this one. */
bool director_dev_next_layer(void);
/* The run home between acts from a layer, as an act's last exit takes it (a test's step, "home") */
bool director_dev_go_home(void);
bool director_dev_guardian(void);
bool director_dev_warp_cell(int x, int y);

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
