/* Double Team DS's songs as its cartridge keeps them, for the DS's own
 * sound driver (src/audio/ds_song.h). rom_ds_music.h's are the same songs
 * written for BN6's engine. docs/rom/ds-sound.md */
#ifndef CW_ROM_DS_SONGS_H
#define CW_ROM_DS_SONGS_H

#include <stdbool.h>
#include <stdint.h>

#include "bn5_ds.h"

typedef struct {
	struct {
		const uint8_t *sequence;             /* its SSEQ file */
		uint8_t volume, bank;                /* as the archive's list has it */
	} song[BN5_DS_LAST_MUSIC + 1];               /* by number, from 1 */
	struct {
		const uint8_t *instruments, *waves;  /* SBNK and SWAR files */
	} bank[2];                                   /* the songs', and the credits' */
} DsMusic;

/* NULL without the cartridge */
const DsMusic *rom_ds_songs(void);
/* Copied from the staged archive, `size` bytes of it, its cartridge's
 * digest checked already (rom.c, ds_load). False where a song's files are
 * not all in it or there is no memory for them */
bool rom_ds_songs_keep(const uint8_t *sdat, uint32_t size);

#endif
