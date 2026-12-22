/* Every small game has a song of its own, picked for its place or its
 * story and played from the player's cartridges. The held GBA keeps the
 * room's song where it was. */
#include "cafe_music.h"

#include <stdint.h>

#include "audio.h"
#include "bn4_music.h"
#include "bn4.h"
#include "bn5_music.h"
#include "bn6_sound.h"
#include "cafe_game.h"
#include "cafe_radio.h"
#include "jukebox_text.h"
#include "sound_heard.h"

typedef struct { uint8_t game, song; } Track;

static const Track songs[CAFE_GAMES] = {
	[FRIEND_ROLL]    = { JUKE_BN4, BN4_SONG_NET },         /* a race through Sky Area */
	[FRIEND_GUTS]    = { JUKE_BN4, BN4_SONG_TOURNAMENT },  /* a bout at the Den Dome */
	[FRIEND_GLIDE]   = { 0, BN6_SONG_SKY_TOWN },           /* bridges over Sky Area */
	[FRIEND_MICK]    = { 0, BN6_SONG_ROBOT_CONTROL },      /* the Bot's own Comp */
	[FRIEND_TAB]     = { JUKE_BN4, BN4_SONG_ELECTOWN },    /* a morning behind a shop's till */
	[CAFE_BARISTA]   = { JUKE_BN4, BN4_SONG_INDOORS },     /* everybody at home */
	[CAFE_CONVERTER] = { JUKE_BN5, BN5_SONG_BN1_BATTLE },  /* an old cabinet */
};

static Track now;

/* BN4 mixes at its own master volume, 12 to BN6's 15 (docs/rom/bn4.md),
 * and the library counts them from one. */
static void play(int game, int song) {
	now = (Track){ (uint8_t)game, (uint8_t)song };
	audio_theme_start(game, song, game == JUKE_BN4 ? 13 * SOUND_SHARE_ALL / 16 : SOUND_SHARE_ALL);
}

void cafe_music_song(int game, int song) {
	cafe_radio_break(true);
	music_fast_held();
	play(game, song);
}

void cafe_music_start(int who) { cafe_music_song(songs[who].game, songs[who].song); }

void cafe_music_result(int result) {
	bool bn4 = now.game == JUKE_BN4;
	if (result == WON) {
		/* The jingle is music. With that turned off, a win still says so. */
		if (sound_heard_music()) play(bn4 ? JUKE_BN4 : 0, bn4 ? BN4_SONG_FANFARE : BN6_SONG_FANFARE);
		else audio_sfx(SFX_GOT);
		return;
	}
	audio_sfx(result == DRAWN ? SFX_SELECT : SFX_CANCEL);
	audio_theme_fade(4);
}

void cafe_music_close(void) { audio_theme_fade(1); }

void cafe_music_stop(void) {
	if (!now.song) return;
	now.song = 0;
	audio_theme_stop();
	cafe_radio_break(false);
}

void cafe_music_describe(FILE *f) {
	static const int number[JUKE_GAMES] = { 6, 5, 4 };
	if (now.song) fprintf(f, "cafemusic bn%d-%02x\n", number[now.game], now.song);
	else fprintf(f, "cafemusic %s\n", cafe_radio_playing() ? "request" : "room");
}
