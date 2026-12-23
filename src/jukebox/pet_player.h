/* The PET's music player (docs/game/pet.md, The Jukebox): the song the
 * Jukebox plays, its play mode and the song after it, on a player of its
 * own in the engine's MP2K (audio.h, audio_pet_start). It stays on as the
 * Jukebox closes, and a run's layers play it in place of their own songs
 * (src/director/run_music.c), until the player turns it off there. The
 * song, the mode and the Jukebox's row are kept in the data folder's
 * jukebox.ini. */
#ifndef CW_PET_PLAYER_H
#define CW_PET_PLAYER_H

#include <stdbool.h>
#include <stdint.h>

#define JUKE_TRACKS 8        /* its tracks, the music player's */

/* the play modes: the song over and over, its section in its order, its
 * section in any order */
typedef enum { JUKE_REPEAT, JUKE_IN_ORDER, JUKE_SHUFFLE, JUKE_MODES } JukeMode;

/* What it plays, as its last frame left it */
typedef struct {
	int song;                         /* jukebox_songs' index, -1: off */
	int mode;                         /* JukeMode */
	int frames, loops;                /* how long it has played, how often round */
	uint8_t levels[JUKE_TRACKS];      /* its tracks' loudness, 0-255 */
	int tracks;
} PetPlayer;
const PetPlayer *pet_player(void);

/* `songs` the recordings it may play (the profile's, album.h; NULL every
 * one), and jukebox.ini read the first time since it was shut: the song it
 * was left on, held till it is heard. The week's net has an album of its
 * own, and so a file of its own (`weekly`) */
void pet_player_load(const uint32_t *songs, bool weekly);
/* The row the Jukebox was left on (jukebox_songs' index, -1 none); the
 * song, the mode and `row` written */
int pet_player_row(void);
void pet_player_keep(int row);
/* `song` from its top, -1: off; the next play mode */
void pet_player_play(int song);
void pet_player_mode_next(void);
/* The song beside the one it plays, among all that were found: the one
 * after it (`by` 1) or before (-1) in the list's order, shuffled any other
 * and back through those it came by; 0, or with it off, one to begin on,
 * the Jukebox's row where it has one. -1 where none was found */
int pet_player_beside(int by);
/* Heard, from where it was held or a song's top, or held there; `level`
 * its share of the music's volume and `tempo` its tempo's factor, both in
 * 256ths (audio.h, audio_pet_follow) */
void pet_player_heard(bool on);
void pet_player_follow(int level, int tempo);
/* A frame of it heard, once a frame of the platform's: true where it has
 * gone on to another song */
bool pet_player_frame(void);
/* The game's scene left: silent, and read again by the next load */
void pet_player_shut(void);

#endif
