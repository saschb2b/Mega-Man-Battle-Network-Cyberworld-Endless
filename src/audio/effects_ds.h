/* Double Team DS's sound effects where BN6 plays them (docs/multirom/
 * music.md, The DS's own sound). Each has a song slot of BN6's, which holds
 * a copy written for its sound engine (xsong.h). Where the cartridge's are
 * kept as they are (rom_ds_songs.h), a start of that slot never comes to
 * BN6's engine: the DS's driver plays the effect (ds_effects.h), so it takes
 * neither a voice from BN6's sounds nor a player, and no effect of BN6's
 * turns it away or cuts it off. The game's own (audio.h,
 * effects_ds_install), and a saved battle's (src/emu/battle_clip.c). */
#ifndef CW_EFFECTS_DS_H
#define CW_EFFECTS_DS_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "ds_effects.h"

/* The DS's effect song slot `slot` stands for, 0 none */
int effects_ds_of(int slot);
/* BN6's sound engine is at `pc`, r0 `r0`, a frame running: a song's start
 * (BN6_M4A_SONG_START) or a stop of all (BN6_M4A_ALL_STOP), else nothing.
 * True where the DS's driver plays the song in its place */
bool effects_ds_met(DsEffectsPlayer p, uint32_t pc, uint32_t r0);
/* After that frame: its `n` frames of sound, theirs added (`out` NULL: not
 * heard). What it asked for begins in them where BN6's engine would have
 * begun it */
void effects_ds_mix(DsEffectsPlayer p, int16_t *out, int n);
/* Silent, and nothing asked for */
void effects_ds_reset(DsEffectsPlayer p);

/* The state dump's `dseffects` line: the game's that sound, how many it has
 * asked for and the last of them */
void effects_ds_describe(FILE *f);

#endif
