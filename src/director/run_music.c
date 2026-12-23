/* run_music.h. */
#include "run_music.h"

#include "audio.h"
#include "bass_field.h"
#include "bn6.h"
#include "cafe_radio.h"
#include "capsule.h"
#include "den.h"
#include "director.h"
#include "director_see.h"
#include "director_state.h"
#include "emu.h"
#include "jukebox.h"
#include "pet_player.h"
#include "song_table.h"
#include "sound_heard.h"
#include "sound_quiet.h"

#define RISE 24          /* frames a song held in its middle takes to its full level again */

static struct {
	uint32_t under;    /* the layer's song it plays in place of, by its header in the game: kept until the game's player leaves it, which may be past its layer; 0 none */
	bool plays;        /* ... and it sounds */
	bool tried;        /* it sounds over the held game, where the run would not play it here */
	int rise;          /* frames of RISE since it went on */
	int opened;        /* the song on as the Jukebox opened */
	int told;          /* the song the capsule named last, -1 none */
} M = { .opened = -1, .told = -1 };

/* the header of the layer's song in the game where the PET's may take its place, 0 where it may not */
static uint32_t layer_song_here(void) {
	if (!director_on_layer() || !D.song || bass_layer()) return 0;
	return emu_read32(song_entry_bus(D.song));
}

/* the game's fade on its song, in 256ths of its level: MP2K's, 16 off
 * (or on, its bit 1 set) every few frames, its two low bits flags */
static int fade_level(void) {
	if (!emu_read16(BN6_MUSIC_PLAYER + BN6_MPLAY_FADE_OI)) return SOUND_SHARE_ALL;
	int v = emu_read16(BN6_MUSIC_PLAYER + BN6_MPLAY_FADE_OV) & ~3;
	return v < SOUND_SHARE_ALL ? v : SOUND_SHARE_ALL;
}

/* The song named on the capsule, where it is another than the last */
static void name_it(void) {
	int song = pet_player()->song;
	if (song == M.told) return;
	M.told = song;
	if (song >= 0) capsule_song();
}

/* What the game's player does, the PET's after it */
static void follow(void) {
	uint32_t now = emu_read32(BN6_MUSIC_PLAYER);
	bool on = pet_player()->song >= 0 && sound_heard_music() > 0;
	uint32_t layers = on ? layer_song_here() : 0;
	/* (home reached: a song of the same number there is home's) */
	bool home = !director_on_layer() && seen.on_map && !seen.fade && !D.warping;
	if (layers && now == layers) M.under = layers;
	else if (!on || home || now != M.under) M.under = 0;
	sound_quiet_song_away(layers, M.under);
	M.plays = M.under && !(emu_read32(BN6_MUSIC_STATUS) & BN6_MUSIC_STOPPED);
}

/* its level and its pace, the layer's song's */
static void as_layer(void) {
	pet_player_follow(fade_level() * M.rise / RISE, emu_read16(BN6_MUSIC_PLAYER + BN6_MPLAY_TEMPO_U));
}

/* ---- the frame ---- */

void run_music_frame(void) {
	/* (the frame whose keys opened the Jukebox: its song is heard there) */
	if (jukebox_shown()) return;
	den_music_load();
	bool was = M.plays;
	follow();
	if (M.plays && !was) M.rise = pet_player()->frames ? 0 : RISE;
	pet_player_heard(M.plays);
	if (M.plays) {
		if (M.rise < RISE) ++M.rise;
		as_layer();
		pet_player_frame();
		name_it();
	}
}

void run_music_held(void) {
	if (M.tried) pet_player_frame();
	else if (M.plays && sound_heard_music() > 0) {
		as_layer();
		pet_player_frame();
	}
}

/* ---- from the capsule ---- */

/* Heard over the held game, its own music and the place's quiet meanwhile,
 * as the Jukebox plays */
static void try_on(bool on) {
	if (M.tried == on) return;
	M.tried = on;
	audio_pet_asked(on);
	den_music_break(on);
	cafe_radio_break(on);
	if (on) pet_player_follow(SOUND_SHARE_ALL, SOUND_SHARE_ALL);
}

void run_music_play(int song) {
	/* (the game's own, carried under the capsule, goes back to it: with the
	 * PET's off again, the next held frame takes it up from there) */
	music_carry_resume();
	pet_player_play(song);
	follow();
	sound_quiet_frame();
	M.rise = RISE;
	/* (its title is read as it is chosen) */
	M.told = song;
	try_on(song >= 0 && !M.plays);
	pet_player_heard(M.plays || M.tried);
}

void run_music_settle(void) {
	if (!M.tried) return;
	try_on(false);
	pet_player_heard(M.plays);
}

bool run_music_heard(void) { return M.plays || M.tried; }

void run_music_opened(void) { M.opened = pet_player()->song; }

void run_music_closed(void) {
	follow();
	M.rise = RISE;
	pet_player_heard(M.plays);
	int song = pet_player()->song;
	if (song == M.opened) return;
	if (M.plays) name_it();
	/* (turned off, the music off, or a layer that keeps its own: nothing to name) */
	if (song < 0 || !D.town || sound_heard_music() <= 0) return;
	M.told = -1;
	CapsuleLine line = { .mark = CAPSULE_NOTE, .label = jukebox_next_label };
	SDL_strlcpy(line.text, jukebox_songs[song].title, sizeof line.text);
	capsule_say("nextrun", &line, 170);
}

void run_music_rest(void) {
	if (!M.plays && !M.under) return;
	M.plays = false;
	M.under = 0;
	pet_player_heard(false);
	sound_quiet_song_away(0, 0);
}

bool run_music_plays(void) { return M.plays; }

void run_music_describe(FILE *f) {
	static const char *const games[JUKE_GAMES] = { "bn6", "bn5", "bn4" };
	int song = pet_player()->song;
	if (song < 0) fprintf(f, "runmusic none\n");
	else fprintf(f, "runmusic %s:%02X %s\n", games[jukebox_songs[song].game], jukebox_songs[song].song, M.plays ? "plays" : M.tried ? "tried" : "held");
}

void run_music_leave(void) {
	run_music_rest();
	sound_quiet_song_away(0, 0);
	pet_player_shut();
	M = (__typeof__(M)){ .opened = -1, .told = -1 };
}
