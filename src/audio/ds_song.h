/* Double Team DS's songs as a DS plays them: the cartridge's own
 * sequences, instruments and waves on the DS's sound driver and hardware,
 * written again for the engine (ds_seq.c, ds_channel.c, ds_spu.c). Sixteen
 * voices at the waves' own rates, where BN6's engine has four at 10.5 kHz.
 * Heard at 48 kHz beside the game's sound, a saved battle's at its video's
 * 32 kHz. Each player has a song of its own. Called under the audio
 * device's lock (audio.h, audio_lock).
 * docs/multirom/music.md, The DS's own sound */
#ifndef CW_DS_SONG_H
#define CW_DS_SONG_H

#include <stdbool.h>
#include <stdint.h>

/* the game's music (audio.h, music_ds_frame), the PET's song, the engine's screens' and
 * a saved battle's */
typedef enum { DS_OF_GAME, DS_OF_PET, DS_OF_ENGINE, DS_OF_CLIP, DS_PLAYERS } DsPlayer;

/* The driver's tables, once. A song's start makes them where it is the
 * first, under the lock */
void ds_songs_init(void);
/* Whether the cartridge has song `song` for them */
bool ds_song_has(int song);
/* It begins, `ticks` of its 48 a beat in, in place of what the player had */
void ds_song_start(DsPlayer p, int song, uint32_t ticks);
/* Cut, as the DS's game cuts a song it stops or changes; held where it is
 * (true) and on again from there; faded out over 16 x `speed` sixtieths of
 * a second */
void ds_song_stop(DsPlayer p);
void ds_song_hold(DsPlayer p, bool held);
void ds_song_fade(DsPlayer p, int speed);
/* How a song is heard: its share of the music's volume and its tempo's
 * factor, in 256ths; its pitch over its own, a semitone DS_SEMITONE */
typedef struct { int level, tempo, pitch; } DsHeard;
#define DS_SEMITONE 64
#define DS_AS_IT_IS ((DsHeard){ .level = 256, .tempo = 256 })
void ds_song_follow(DsPlayer p, DsHeard heard);
/* The song it plays or holds, -1 none (its last notes may still sound) */
int ds_song_on(DsPlayer p);
/* How often it has gone round, -1 where it does not play, and its tracks'
 * loudness now, 0 to 255 (`max` at most, any past them told with the
 * first again), how many in *tracks */
int ds_song_state(DsPlayer p, uint8_t *levels, int max, int *tracks);
/* `frames` of stereo of it added to `out`, at `share` 256ths of the
 * music's volume. With none it waits where it is */
void ds_song_mix(DsPlayer p, int16_t *out, int frames, int share);

#endif
