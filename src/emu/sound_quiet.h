/* settings.ini's music and effects in the core (sound_heard.h): a hook on
 * BN6's TrkVolPitSet, where a track's volume is worked out from its own,
 * the fade's and its pan, gives the tracks of the quieter of the two
 * their share of what BN6 works out (the louder is the device's gain),
 * right and left, and a silenced player's none. Its notes play on, quieter
 * or silent: their channels, their priorities and every sound of the
 * players heard as before. A change, or a state loaded with the volumes
 * another setting left, has the tracks work their volume out again before
 * the next frame. On BN6's own core alone: the Arena's two cores make the
 * same sound on both players' systems, their states hashed whole
 * (arena_pair.c), and there the device's sound is heard at the louder
 * level of the two, silenced only where both are off (audio.c). */
#ifndef CW_SOUND_QUIET_H
#define CW_SOUND_QUIET_H

#include <stdbool.h>
#include <stdint.h>

/* The hook, once (game_hooks.c) */
void sound_quiet_install(void);
/* Before each frame of BN6's core (emu_frame): a change taken in */
void sound_quiet_frame(void);
/* The music silenced in the core whatever its level, from the next frame
 * (true), or heard at its level again: fast forward's music, which the
 * engine plays meanwhile (audio.h, music_fast_update) */
void sound_quiet_music_away(bool away);
/* ... silenced while the game's music player holds one of two songs, by
 * their headers' addresses (0 none): a layer's, which the PET's song plays
 * in place of (src/director/run_music.c). Any other the game begins there,
 * a battle's or a jingle, is heard from its first note */
void sound_quiet_song_away(uint32_t header, uint32_t other);
/* Whether song `header` is one of those two */
bool sound_quiet_song_replaced(uint32_t header);
/* ... silenced from its first note while the game's music player holds a
 * song the engine plays itself, `own` told its header at each of its
 * tracks' volumes (src/audio/music_ds.c), on the core's thread where it has
 * one */
void sound_quiet_songs_own(bool (*own)(uint32_t header));
/* A state loaded into it (emu.c): every track told at the next frame */
void sound_quiet_loaded(void);

#endif
