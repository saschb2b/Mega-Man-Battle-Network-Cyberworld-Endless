/* The run's Glitch layer (docs/game/glitch-layer.md): a rare side layer
 * behind a glitching warp, a normal layer of its area that comes apart the
 * further MegaMan explores it, and the copy at its heart. The director's
 * part: the layer's stage, the glitches it schedules and draws, its
 * battles, the copy's fight and prize (glitch.c), and the other areas'
 * looks flipped onto its floor (glitch_look.c) and showing through its
 * tears (glitch_field.c). Bass shares only its view of the map and its
 * mask (bass_field.c), with no effect on battle rolls or generation. */
#ifndef CW_GLITCH_H
#define CW_GLITCH_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "gba_world.h"

/* How far a Glitch layer has come apart: 0 on arrival to GLITCH_STAGES - 1,
 * by the share of its Mystery Data taken; it never falls. */
#define GLITCH_STAGES 5

/* A layer built (any kind): the glitch's state for it, its warp's place
 * where the layer holds one */
void glitch_layer_begin(void);
/* Each director frame on the map: the stage, the next glitch scheduled,
 * the stage's words */
void glitch_update(void);
/* The same tears on depth lighting's map and sky, before the lift. */
void glitch_world(const GbaWindow *win, const uint32_t *lut);
/* The next random battle on a Glitch layer: its depth (an act deeper from
 * stage 3) and whether it is a group of any area's or net's families
 * (from stage 2: an encounter group in the area's own battle's place,
 * group_pool.h; the visitor it brought before them); nothing changed
 * elsewhere */
void glitch_battle(int *depth, bool *mixed);
/* The Glitch layer in a state's words (director_describe; tests/scenarios'
 * extras_glitch): `glitchwarp here` on the layer that holds its warp, none
 * elsewhere, and `glitchpad` the current its spiral turns in; on a Glitch
 * layer its stage (`glitchstage` 0-4), the visual strength (`glitchsignal` 0-100), the share of
 * its data taken, the stages said, its looks, the flips since it began and the look on the floor
 * (`glitchlook` own or 0-2), the glitch under way (`glitchfx`), what its
 * next battle is (`glitchbattles` own, mixed or deeper), `glitched on` or
 * `settled`, and its `copy` (waiting, fighting, deleted: its pick waits,
 * or taken) */
void glitch_describe(FILE *f);
/* (glitch_copy.c) The copy's Yes: its fight begins */
void glitch_copy_fight(void);
/* Whether the battle under way is the copy's */
bool glitch_copy_fighting(void);
/* ... and back from it: won, its prize waits and the glitch settles */
void glitch_copy_over(bool won);
/* (glitch.c) The glitch settled, the copy deleted: no more glitches, the
 * layer's own look back */
void glitch_settle(void);

/* (glitch_music.c) The music's tempo's factor in 256ths while the glitch
 * holds it (0x100 as the song set it, 0 stalled: its notes sound on), on
 * the song playing now; and the factor given back whatever was written
 * (a state saved while it dragged) */
void glitch_music(int u);
void glitch_music_whole(void);
/* ... and one low note as the wave leaves the feet of what stands there,
 * `near` of `reach`: none from farther off (low_note.h) */
void glitch_note(int near, int reach);

/* (glitch_look.c) The layer's other looks, made as it begins: the same
 * floor in up to three other areas' tiles (glitch_field.h). */
void glitch_looks_free(void);
/* ... look `k` flipped in (-1: the layer's own back), its tiles and colours
 * now and its tile map at the next update; the look on screen (-1 its own) */
void glitch_look_flip(int k);
int glitch_look_shown(void);
/* Each director frame on the map: a flip's second step */
void glitch_look_update(void);

#endif
