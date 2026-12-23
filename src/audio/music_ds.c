/* music_ds.h, and Double Team DS's songs in the game (audio.h, music_ds_frame). */
#include "music_ds.h"

#include "audio.h"
#include "bn6.h"
#include "ds_follow.h"
#include "emu.h"
#include "rom.h"
#include "sound_quiet.h"
#include "xsong.h"

static DsFollow game;

/* The song a header of the core's ROM copy is one of the copies of */
static int song_of(uint32_t header) {
	int song = header ? xsong_with_header(XROM_BN5_DS_US, header) : 0;
	return song > 0 && ds_song_has(song) ? song : 0;
}

static bool own(uint32_t header) { return song_of(header) != 0; }

int music_ds_of(uint32_t header) { return sound_quiet_song_replaced(header) ? 0 : song_of(header); }

void music_ds_install(void) {
	ds_songs_init();
	ds_follow_reset(&game, DS_OF_GAME);
	sound_quiet_songs_own(own);
}

void music_ds_frame(void) {
	DsCopy copy;
	ds_copy_read(&copy, emu_read_bytes);
	ds_follow(&game, DS_OF_GAME, &copy, music_ds_of(copy.header));
}

void music_ds_hold(void) { ds_follow_hold(&game, DS_OF_GAME); }

void music_ds_drop(void) {
	ds_follow_reset(&game, DS_OF_GAME);
	sound_quiet_songs_own(NULL);
}

bool music_ds_song(void) { return own(emu_read32(BN6_MUSIC_PLAYER)); }

bool music_ds_plays(void) { return game.song && !game.held && !game.over; }

void music_ds_describe(FILE *f) {
	const DsHeard *h = &game.copy.heard;
	if (!game.song) fprintf(f, "dsmusic none\n");
	else fprintf(f, "dsmusic %02X %s level %d tempo %d pitch %d\n", game.song, game.over ? "over" : game.held ? "held" : "plays", h->level, h->tempo, h->pitch);
}
