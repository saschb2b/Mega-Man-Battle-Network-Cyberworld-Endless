#include "cafe_radio.h"

#include <string.h>

#include "album.h"
#include "audio.h"
#include "cafe_game.h"
#include "director_home.h"
#include "jukebox.h"
#include "save.h"
#include "sound_quiet.h"

/* The room always has its own song. Borrow one slot in a copy of
 * the list so a request never unlocks a track in the player's PET. */
enum { HOUSE_SONG = 0x13 };
static uint32_t choices[ALBUM_SLOTS];
static const JukeSong *playing;
static bool arrived;

/* Give the count-in the room to itself. Leave the house song held
 * on the GBA. A request can start again when the last bell rings. */
static bool ringside(void) {
	const CafeGame *g = cafe_game_view();
	return g && g->who == FRIEND_GUTS;
}

bool cafe_radio_playing(void) { return playing && !ringside(); }
bool cafe_radio_holds_music(void) { return playing || ringside(); }

void cafe_radio_break(bool quiet) {
	if (!playing) return;
	if (quiet) audio_song_stop(playing->game, playing->song);
	else audio_song_start(playing->game, playing->song);
}

static void play(const JukeSong *s) {
	if (playing) audio_song_stop(playing->game, playing->song);
	if (s) {
		music_fast_held();
		audio_song_start(s->game, s->song);
	}
	sound_quiet_music_away(s != NULL);
	playing = s;
}

void cafe_radio_open(void) {
	if (playing) play(NULL);
	memcpy(choices, profile.songs, sizeof choices);
	choices[HOUSE_SONG] = 1;
	jukebox_open(choices, true);
}

bool cafe_radio_request(const JukeSong *song) {
	if (!home_in_cafe()) return false;
	friendship.song = (uint8_t)(album_slot(song) + 1);
	friends_save();
	play(song);
	return true;
}

void cafe_radio_leave(void) {
	if (playing) play(NULL);
	arrived = false;
	cafe_game_end();
}

void cafe_radio_frame(void) {
	if (!home_in_cafe()) {
		if (arrived) cafe_radio_leave();
		return;
	}
	if (arrived) return;
	arrived = true;
	if (friendship.habit[FRIEND_ROLL] != 2) return;
	for (int k = 0; k < FRIEND_SEATS; ++k) {
		if (friend_seated(k) != FRIEND_ROLL) continue;
		const JukeSong *s = album_saved(friendship.song);
		if (s && (jukebox_games() & (1u << s->game)) && (album_slot(s) == HOUSE_SONG || profile.songs[album_slot(s)])) play(s);
	}
}
