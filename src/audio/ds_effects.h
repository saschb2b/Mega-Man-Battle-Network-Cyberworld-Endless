/* Double Team DS's sound effects as a DS plays them: the cartridge's own
 * sequences, instruments and waves on the driver its songs are played on
 * (ds_song.h), on channels of their own, so that none takes a song's.
 * Eleven at once, as the DS's game has it.
 *
 * Not locked: begun, cut and mixed on the thread of the core that asks for
 * them (effects_ds.h). docs/multirom/music.md, The DS's own sound */
#ifndef CW_DS_EFFECTS_H
#define CW_DS_EFFECTS_H

#include <stdbool.h>
#include <stdint.h>

/* the game's, at the device's 48 kHz, and a saved battle's, at its video's 32 */
typedef enum { DS_EFFECTS_OF_GAME, DS_EFFECTS_OF_CLIP, DS_EFFECTS_PLAYERS } DsEffectsPlayer;

/* Whether the cartridge has effect `id` for them */
bool ds_effect_has(int id);
/* It begins, unless a DS would refuse it: with all its places taken by
 * effects of a higher priority. The lowest of them gives way */
void ds_effect_start(DsEffectsPlayer p, int id);
/* All cut, as the DS's game stops them; all gone at once */
void ds_effects_cut(DsEffectsPlayer p);
void ds_effects_drop(DsEffectsPlayer p);
/* `frames` of stereo of them added to `out`, at `share` 256ths of the
 * effects' volume; `out` NULL: that much time gone by unheard */
void ds_effects_mix(DsEffectsPlayer p, int16_t *out, int frames, int share);

/* What sounds: each effect's number, and how loud its waves, its pulses and
 * its noise are now, 0 to 255 */
typedef struct { int id; uint8_t wave, pulse, noise; } DsEffectHeard;
#define DS_EFFECTS_MOST 16
/* ... into `out` (DS_EFFECTS_MOST of them); how many */
int ds_effects_heard(DsEffectsPlayer p, DsEffectHeard *out);

#endif
