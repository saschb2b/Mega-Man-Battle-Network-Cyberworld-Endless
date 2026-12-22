/* The run's music (docs/game/pet.md, The song on a run): the song the
 * PET's player was left on in the Jukebox (src/jukebox/pet_player.h) plays
 * on each of a run's layers in place of the layer's own, and the capsule at
 * the picture's top names it (capsule.h). The game's own music player runs
 * on under it, unheard for that one song (sound_quiet.h), and the PET's
 * goes with it: it fades and stops as the layer's would, drags where a
 * Glitch layer drags it, and is held while the game plays another, a
 * battle's, a guardian's, a win's or the NaviCust's, to go on after it.
 * Home and the places reached from it keep their own music, as do two
 * layers: a Crosstalk layer, silent but for its radio, and Bass's, his
 * theme's. */
#ifndef CW_RUN_MUSIC_H
#define CW_RUN_MUSIC_H

#include <stdbool.h>
#include <stdio.h>

/* After each frame of the game, what it shows seen (director_see) */
void run_music_frame(void);
/* A frame the game is held under a screen of the engine's: the song goes on */
void run_music_held(void);
/* The Jukebox opens over the game, and has closed: its song heard on, or held */
void run_music_opened(void);
void run_music_closed(void);
/* The Net Square's own core plays: the song held till the run is back */
void run_music_rest(void);
/* Whether the PET's song sounds in place of the layer's now */
bool run_music_plays(void);
/* From the capsule, the game held under it: `song` on from its top (-1:
 * off, the layer's own back). Where the run would not play it, at home or
 * on a layer that keeps its music, it is heard until run_music_settle */
void run_music_play(int song);
void run_music_settle(void);
/* Whether it sounds now, here or there */
bool run_music_heard(void);
/* "runmusic GAME:NUMBER plays|tried|held", or "runmusic none": the song
 * the player was left on; reads only (docs/devtools/scenarios.md) */
void run_music_describe(FILE *f);
/* The game's scene left */
void run_music_leave(void);

#endif
