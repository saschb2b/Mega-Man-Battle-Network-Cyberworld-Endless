/* The Jukebox's words (docs/game/pet.md, The Jukebox): every song of the music
 * player of the games in use (BN6's, BN5's and BN4's where their ROMs are
 * beside it), by game and section, in our own names for where each plays,
 * and the screen's labels. */
#ifndef CW_JUKEBOX_TEXT_H
#define CW_JUKEBOX_TEXT_H

#include <stdint.h>

#define JUKE_GAMES 3           /* BN6, then each other ROM (1 + XRomId: BN5, BN4) */
#define JUKE_SECTION_MOST 40   /* songs in a section at most */
#define JUKE_TITLE_MOST 15     /* a name's letters at most: a row of the list holds as many */

/* Also the garden's backing music, independent of the collection. */
enum { JUKE_BN5 = 1, JUKE_BN4 = 2, JUKE_BEACH_DAY = 0x06 };

/* a song's section: where it plays */
typedef enum { JUKE_TOWNS, JUKE_NET, JUKE_BATTLES, JUKE_STORY, JUKE_SCREENS, JUKE_KINDS } JukeKind;

/* a song: its game (0 BN6, 1 + XRomId another: mp2k.h), its number in
 * that game's song table, its section and its name */
typedef struct {
	uint8_t game, song, kind;
	const char *title;
} JukeSong;

extern const JukeSong jukebox_songs[];
extern const int jukebox_song_count;
/* the sections' names, and each game's short name on its cartridge */
extern const char *const jukebox_kind_names[JUKE_KINDS];
extern const char *const jukebox_game_tags[JUKE_GAMES];

/* the play modes' names (jukebox.h's JukeMode order) */
extern const char *const jukebox_mode_names[3];

extern const char jukebox_title[], jukebox_empty[];
extern const char *const jukebox_find[3];
extern const char jukebox_now_label[], jukebox_idle_label[];
/* DS sound-test rows follow the album in the PET only. */
JukeSong jukebox_entry(int index, char title[JUKE_TITLE_MOST + 1]);
void jukebox_clip_page(char *out, int n, int page);
extern const char jukebox_mono[], jukebox_stereo[];
/* "No. 13" as the card shows a song's number */
void jukebox_number_words(char *out, int n, int song);
/* Completed loops alongside the elapsed time. Empty on the first pass. */
void jukebox_loops_words(char *out, int n, int loops);

#endif
