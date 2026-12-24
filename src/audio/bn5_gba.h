/* BN5's music from its GBA cartridge (Team Colonel, Team ProtoMan), for a
 * player who has one beside the three ROMs the game needs: BN5's songs of
 * the first 36 numbers in the place of Double Team DS's, wherever one
 * plays. The other five are the DS's alone, and its effects stay the DS's.
 * docs/multirom/music.md, BN5's music from the GBA */
#ifndef CW_BN5_GBA_H
#define CW_BN5_GBA_H

#include <stdbool.h>
#include <stdio.h>

/* Whether there is one to play from. It is looked for the first time this
 * is asked, in the folders the game looks for its ROMs in (rom_place), and
 * again after bn5_gba_look: a file may have been put there since */
bool bn5_gba_there(void);
void bn5_gba_look(void);
/* Whether folder `dir` holds one */
bool bn5_gba_in(const char *dir);
/* One handed over by the player: whether its songs can be read. They are
 * the ones played from then on, where bn5_gba_use has them on */
bool bn5_gba_take(const char *path);
/* BN5's songs from there (true) or from the DS, and what plays of them now
 * begins again from the other. False, all as it was, where there is none to
 * play from or during a visit (rom_undo.h) */
bool bn5_gba_use(bool on);
bool bn5_gba_on(void);
/* settings.ini's bn5_music, or --bn5-music's over it: what the player last
 * chose. bn5_gba_start: taken up, the ROMs read */
void bn5_gba_want(bool on);
void bn5_gba_start(void);
/* The row of BN5's table (rom.h, XRomLayout.song_table) that plays its
 * song `song` as the player has it: the song's own, or the GBA's */
int bn5_gba_row(int song);
/* A run's `bn5music` line in the state dump: gba or ds, and the number of
 * the song of BN5's the game's music player holds, where it is one */
void bn5_gba_describe(FILE *f);

#endif
