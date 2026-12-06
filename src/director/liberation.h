/* A liberation on a dark layer (docs/game/liberation/building/overview.md: stage 1):
 * the layer's floor a board of BN5's dark panels (liberation_board.h),
 * MegaMan moving over it panel by panel as BN5's board moves its units,
 * liberating a panel beside him in a battle of BN6's, resting, spending
 * Order Points; the DarkHoles' guardians' and the Darkloid's phase after
 * his; the phase against the par. Its words in liberation_words.c, its
 * drawing in liberation_draw.c. */
#ifndef CW_LIBERATION_H
#define CW_LIBERATION_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

/* Whether the layer the run is about to build is a dark one: an act's
 * second layer, from the second act, where its row was taken at the act's
 * first layer's exit pad (lib_dark_taken, docs/game/ways-on.md); every
 * act's second from the second with --dev dark. */
bool lib_layer_dark(void);
/* ... and whether the layer at `depth` of kind `side` (LAYER_*) will be */
bool lib_layer_dark_at(int depth, int side);
/* The net area a dark layer of area `biome` is drawn in: the map of BN5's
 * Liberation Mission that area takes (lib_look_mission) where BN5's ROM is
 * there, else `tiles`, the act's own. */
int lib_layer_tiles(int tiles, int biome);
/* ... whether act `act` (0-based) offers a dark layer in its second
 * layer's place, at its first layer's exit pad; and whether the run took
 * it (liberation_way.c) */
bool lib_dark_offered(int act);
bool lib_dark_taken(void);
/* The dark layer just generated (net.h's `layer`) and its map built
 * (netmap_build_layer): its board made from its seed on the map's own
 * floor, its units added as its objects and its exit put where the
 * Darkloid stands; false where no board fits (the layer is made again as
 * a plain one). */
bool lib_layer_made(void);
/* The layer installed: the board begins (or nothing, on a plain layer). */
void lib_begin(void);
/* The board is under way on this layer: MegaMan moves as its units do. */
bool lib_on(void);
/* The board's sealed region opened and its route taken (docs/game/liberation/special-routes.md,
 * Routes that matter): the hook the act's next route reads. */
bool lib_route_found(void);
/* ... its board holds one that has not been found */
bool lib_route_hidden(void);
/* A battle of the board's under way that is not the Darkloid's (--dev libwipe wins it at once) */
bool lib_fight_other(void);
/* The exit stays shut: the Darkloid stands, or his board's prize is still
 * to be given (a teammate who deleted him stands where it opens, and
 * MegaMan's own body comes back first) */
bool lib_exit_shut(void);
/* Each frame on the layer's map, and each frame of a battle. */
void lib_update(void);
void lib_battle_frame(void);
/* (liberation_battle.c) A battle in the state's words: its turn (the Custom
 * screens it has opened) and the rules it runs by, `rules liberation` while
 * a liberation's are armed, else `rules plain`. */
void lib_battle_describe(FILE *f);
/* (liberation_describe.c) The board in the state's words, a fact a line
 * (its phase and par, the Order Points, the panels dark and freed, the
 * units and the team, the prize's tier, the exit: the lines listed there);
 * nothing off a dark layer. */
void lib_describe(FILE *f);
/* (liberation_draw.c) ... and what the last picture showed of it without
 * BN5's look: `darkshown N` the pixels recoloured as dark panels,
 * `facedshown N` those of the panel the Navi in play faces (0 in BN5's
 * look, which lays its own panels) */
void lib_draw_describe(FILE *f);
/* The pad on its way to the game while the board is under way: the
 * board's own moves and menu take it; MegaMan's walk from panel to panel
 * is what reaches the game. */
uint32_t lib_keys(uint32_t keys);

/* (liberation_sound.c) The board's music and sounds, BN5's where its
 * board is drawn in BN5's look: the song a dark layer's map plays (its
 * board's, else `song`); one of BN5's songs started now (BN5_SONG_*); one
 * of BN5's sounds played. */
int lib_board_song(int song);
void lib_song(int bn5_song);
void lib_sound(int bn5_sound);

/* ... and the board's menus' (the command window, the team's pick) as
 * BN6's own menus sound, BN5's or not: the cursor moved, a line taken, the
 * window closed, a line that cannot be taken, the pick made */
enum { LIB_MENU_CURSOR, LIB_MENU_TAKE, LIB_MENU_BACK, LIB_MENU_NO, LIB_MENU_GO };
void lib_menu_sound(int what);

/* (liberation_cues.c) BN5's songs at a liberation's moments where BN5 plays
 * them (docs/multirom/music.md), where the board is in
 * BN5's look: the next battle a liberation's whose turns are counted
 * (`counted`; false none armed), its win in the first turn BN5's own
 * jingle in place of BN6's fanfare; the board won, BN5's song for it as
 * its par is told, and the board's own again once that has ended (each
 * frame on its map). */
void lib_cue_battle(bool counted);
void lib_cue_won(void);
void lib_cue_frame(void);

/* (liberation_camera.c) BN6's camera moved as BN5's moves it over its
 * board, where the board is in BN5's look: a frame of its pan to world
 * (wx, wy), true once there (and at once where it is not BN5's board); a
 * frame of its pan back to MegaMan, true once BN6's camera follows him
 * again; where it is while the board holds it (false: it follows him); and
 * after a CONTINUE, BN6's camera made to follow him. */
bool lib_camera_at(int wx, int wy);
bool lib_camera_home(void);
/* ... and moved `sx` pixels across and `sy` down the screen now (BN5's L view's MoveCam) */
void lib_camera_nudge(int sx, int sy);
bool lib_camera_place(int *wx, int *wy);
void lib_camera_mend(void);

/* (liberation_save.c) The board across a CONTINUE: saved with the run's
 * checkpoint (run.lib), and taken back once its state has loaded on the
 * same layer (false: none for this layer, the board begins afresh). */
void lib_save(void);
bool lib_resume(void);
/* ... and whether the board's words may begin: MegaMan free of BN6's
 * holds (talk_due_now), so the run is held back before them for a quit
 * with them open (after a won battle they began in its fade back, and
 * such a quit lost the battle) */
bool lib_words_due(void);

/* (liberation_fence.c) The board's dark panels fenced with walls of BN6's
 * own, each panel's switched off as it is liberated: built after the
 * layer's map (netmap_build_layer), kept each frame. */
void lib_fence_build(void);
void lib_fence_update(void);

/* (liberation_look.c) The board in BN5's own look, on a layer drawn in
 * BN5's Liberation map: begun with the board, kept each frame on the map;
 * a panel freed dissolves as BN5's do. */
void lib_look_begin(void);
void lib_look_update(void);
/* ... the Liberation Mission (1-9) a dark layer of BN6's area `biome` takes
 * in act `act` (from 0): the mission BN5 set on the net area that dresses
 * that area (NetAreaDef.like), its later one where it has several and the
 * act is later (docs/game/liberation/building/mission-look.md) */
int lib_look_mission(int biome, int act);
/* ... the net area of mission `mission`'s map (group 0x86), -1 where BN5's
 * ROM is not there */
int lib_look_area(int mission);
void lib_look_freed(int x, int y);
bool lib_look_on(void);
/* ... a guardian of kind `kind` (UNIT_*) in BN5's own sprite where its ROM
 * is there: its list, number and animation set (else left as they are) */
void lib_look_unit(int kind, int *list, int *sprite, int *anim);
/* ... its animation in that sprite, standing or striking, facing eighth
 * `face` (1 up-right, 3 down-right, 5 down-left, 7 up-left); -1 where its
 * sprite is not BN5's. LIB_FACE_REST: the way they stand till they act,
 * BN5's own (down-left) */
#define LIB_FACE_REST 5
int lib_look_unit_anim(int kind, int face, bool strike);

/* (liberation_auto.c) The test autopilot's keys on the board, frame
 * `frame` (autopilot.c). */
uint32_t lib_auto_keys(int frame);
/* ... where it would stand the Navi in play for his next command, and the
 * grid way he would face (0 +x, 1 +y, 2 -x, 3 -y): the panel that brings
 * him nearest the next target (the dev step's `board next`); false where
 * it finds none */
bool lib_auto_stand(int *x, int *y, int *face);


/* (liberation_draw.c) What the drawing reads of the game, after each
 * frame: the camera, the sprites' colours. */
void lib_see(void);
/* (and director.h's director_tint_board and director_draw_board: the dark
 * panels recoloured in the frame, sprites and chat boxes left alone; the
 * phase and par, the Order Points, the banner and the command menu) */

#endif
