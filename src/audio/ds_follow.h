/* A music player of BN6's followed on one of the DS's driver (ds_song.h).
 * BN6's plays a copy of the song, unheard, and what it does the DS's does
 * after it: begun, stopped, faded, slowed, turned down or up in pitch
 * (music_ds.c, the game's own; src/emu/battle_clip.c, a saved battle's).
 * docs/multirom/music.md, The DS's own sound */
#ifndef CW_DS_FOLLOW_H
#define CW_DS_FOLLOW_H

#include <stdbool.h>
#include <stdint.h>

#include "ds_song.h"

/* What BN6's player (BN6_MUSIC_PLAYER) does, as its RAM tells it */
typedef struct {
	uint32_t header, clock;     /* the song it holds, and its clock */
	bool stops, ended, fades;   /* it stands still; no track is left; a fade is under way */
	DsHeard heard;
} DsCopy;

/* `size` bytes of that RAM from `addr` */
typedef void (*DsCopyRead)(uint32_t addr, uint8_t *out, uint32_t size);
void ds_copy_read(DsCopy *c, DsCopyRead read);

typedef struct {
	int song;                   /* the DS's it has begun, 0 none */
	DsCopy copy;                /* as BN6's player was last */
	bool held, over;            /* over: it has come to its end */
} DsFollow;

/* `song`: the DS's that player's stands for, 0 none (music_ds.h) */
void ds_follow(DsFollow *f, DsPlayer p, const DsCopy *copy, int song);
/* Silent where it is, till the next ds_follow; silent, and nothing begun */
void ds_follow_hold(DsFollow *f, DsPlayer p);
void ds_follow_reset(DsFollow *f, DsPlayer p);

#endif
