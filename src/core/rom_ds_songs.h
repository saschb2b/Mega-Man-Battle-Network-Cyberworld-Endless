/* Double Team DS's songs and sound effects as its cartridge keeps them, for
 * the DS's own sound driver (src/audio/ds_song.h, ds_effects.h).
 * rom_ds_music.h's are the same ones written for BN6's engine.
 * docs/rom/ds-sound.md */
#ifndef CW_ROM_DS_SONGS_H
#define CW_ROM_DS_SONGS_H

#include <stdbool.h>
#include <stdint.h>

#include "bn5_ds.h"

#define DS_SOUND_PLAYERS 32                      /* the archive's: an effect names the one it plays on */

typedef struct {
	const uint8_t *instruments, *waves;          /* SBNK and SWAR files */
} DsBank;

typedef struct {
	struct {
		const uint8_t *sequence;             /* its SSEQ file */
		uint8_t volume, bank;                /* as the archive's list has it */
	} song[BN5_DS_LAST_MUSIC + 1];               /* by number, from 1 */
	DsBank bank[2];                              /* the songs', and the credits' */
	const uint8_t *effects;                      /* the SSAR file of the effects, by their numbers in it, */
	DsBank effect_bank;                          /* ... those of its bank 0: the rest are voices */
	uint8_t most[DS_SOUND_PLAYERS];              /* the effects each player takes at once */
} DsMusic;

/* NULL without the cartridge */
const DsMusic *rom_ds_songs(void);
/* Copied from the staged archive, `size` bytes of it, its cartridge's
 * digest checked already (rom.c, ds_load). False where one of their files
 * is not all in it or there is no memory for them */
bool rom_ds_songs_keep(const uint8_t *sdat, uint32_t size);

#endif
