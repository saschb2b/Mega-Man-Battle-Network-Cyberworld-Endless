/* One recording per explored layer. The cabinet brings the collection
 * into the garden. The Battle Lab's choice of backing music is separate.
 * See docs/game/pet.md, The Jukebox. */
#include "den.h"

#include <stdio.h>
#include "album.h"
#include "audio.h"
#include "capsule.h"
#include "capsule_text.h"
#include "director.h"
#include "director_home.h"
#include "director_see.h"
#include "director_state.h"
#include "emu.h"
#include "jukebox.h"
#include "jukebox_draw.h"
#include "pet_look.h"
#include "pet_player.h"
#include "platform.h"
#include "run_music.h"
#include "save.h"
#include "sound_quiet.h"

_Static_assert(sizeof profile.songs / sizeof profile.songs[0] == ALBUM_SLOTS, "one slot per cartridge and song");

bool director_dev_recordings;

static void den_music_stop(void);

/* One music player for the theme and the Jukebox. The core can still
 * play every field effect. Its own song runs underneath, unheard until
 * the warp home, so no extra map song slot or saved pointer is needed. */
static void beach_day(bool play) {
	if (den.beach == play) return;
	if (play) audio_song_start(JUKE_BN5, JUKE_BEACH_DAY);
	else audio_song_stop(JUKE_BN5, JUKE_BEACH_DAY);
	den.beach = play;
}

void den_music_leave(void) {
	den_music_stop();
	if (!den.theme) return;
	beach_day(false);
	sound_quiet_music_away(false);
	den.theme = false;
}

static void garden_music(void) {
	if (!D.active || !home_in_den()) {
		if (den.theme) den_music_leave();
		return;
	}
	if (!den.theme) {
		if (!(jukebox_games() & (1u << JUKE_BN5))) return;
		music_fast_held();
		sound_quiet_music_away(true);
		den.theme = true;
	}
	if (!den.concert && !jukebox_shown()) beach_day(true);
}

void den_music_break(bool quiet) {
	if (den.theme && !den.concert) beach_day(!quiet);
}

static const uint32_t *pet_songs(void) { return P.headless && director_dev_recordings ? NULL : profile.songs; }

void den_music_load(void) { pet_player_load(pet_songs(), save_slot_weekly()); }

void den_music_open(bool garden) {
	if (!garden) {
		beach_day(false);
		den_music_load();
	}
	jukebox_open(garden ? profile.songs : pet_songs(), garden);
}

/* ---- a new song, the capsule's news (capsule.h) ---- */

/* Its note and its cartridge, in a socket as an Emblem's */
static void song_draw(int x, int y, int t) {
	const JukeSong *s = den.recording;
	SDL_Rect f = look_slot(x + CAPSULE_ICON_X, y + CAPSULE_ICON_Y, 23, 22);
	int hop = t > 8 && t < 40 ? (t / 4) % 2 : 0;
	jukebox_note(f.x + (f.w - 6) / 2, f.y + 3 - hop, LOOK_GOLD);
	look_caps(f.x + (f.w - look_caps_width(jukebox_game_tags[s->game])) / 2, f.y + f.h - 7, jukebox_game_tags[s->game], LOOK_PAGE, LOOK_NAVY_LO);
	capsule_alert_draw(x, y, capsule_song_new, s->title, capsule_song_does);
}

static void song_tick(int t) {
	if (t == 1) audio_sfx(SFX_RECOVER);
}

/* Played: on this layer and the next ones, where they do not keep their own */
static bool song_act(void) {
	int song = (int)(den.recording - jukebox_songs);
	den_music_load();
	run_music_play(song);
	run_music_settle();
	pet_player_keep(song);
	if (run_music_plays()) { capsule_song(); return false; }
	CapsuleLine line = { .mark = CAPSULE_NOTE };
	SDL_strlcpy(line.text, den.recording->title, sizeof line.text);
	capsule_say("nextrun", &line, 170);
	return false;
}

static void song_found(const JukeSong *s) {
	den.recording = s;
	profile_save();
	capsule_post(&(CapsuleNews){ .name = "recording", .w = capsule_alert_width(capsule_song_new, s->title, capsule_song_does), .h = CAPSULE_ALERT_H,
		.frames = 210, .read = 60, .rim = LOOK_GOLD, .draw = song_draw, .tick = song_tick, .act = song_act });
}

/* Read just the edges of the counters, never a new roll on CONTINUE
 * or a flag left over during a warp. The capsule holds the news for a
 * clear field. */
void den_music_frame(void) {
	garden_music();
	if (!D.active || D.town || D.warping) {
		den.listening = false;
		return;
	}
	if (!seen.on_map || seen.fade || seen.battle) return;
	int taken = 0;
	for (int i = 0; i < MD_COLOURS; ++i) taken += seen.md_taken[i];
	if (den.listening && den.layer == run.layer_seed && taken > den.taken) {
		const JukeSong *s = album_find(profile.songs, jukebox_games(), run.layer_seed, partner_open(1) ? 1 : 0);
		if (s) song_found(s);
	}
	den.taken = taken;
	den.listening = true;
	den.layer = run.layer_seed;
}

void den_music_start(const JukeSong *s) {
	beach_day(false);
	int ai = album_fan(s);
	den.ai = partner_open(ai) ? ai : 0;
	den.playing = s;
	den.dancer = 0;
	den.concert = true;
	den.was = ~0u;
	den.turns = album_count(profile.songs, jukebox_games()) > 1;
	den.beat = den.loud = 0;
	den.silent = -1;
	den_whistle();
	if (den.ai) den_walk_play(den.ai);
	audio_song_start(s->game, s->song);
}

void den_music_station(int x, int y, int time) {
	/* The player's ROM supplies the cabinet. Its floating notes use
	 * the same glyph as the current row on the PET. */
	int n = den.concert ? 3 : 1;
	for (int k = 0; k < n; ++k) {
		int t = ((den.concert ? den.beat : time / 2) + 10 * k) % 32;
		int u = x + (k == 1 ? 1 : -1) * (18 + t / 4), v = y - 20 - t / 2;
		jukebox_note(u + 1, v + 1, LOOK_NAVY_LO);
		jukebox_note(u, v, k ? LOOK_PAGE : LOOK_GOLD);
	}
}

static void den_music_stop(void) {
	if (!den.concert) return;
	const JukeSong *s = den.playing;
	audio_song_stop(s->game, s->song);
	den.concert = false;
	den.playing = NULL;
	den.release = ~0u;
}

void den_music_remember(void) {
	if (den.beat < 18 || !den.ai || den.dancer) return;
	den.dancer = den.ai;
	partner_care(den.ai, CARE_SONG);
	uint8_t tune = (uint8_t)(album_slot(den.playing) + 1);
	if (profile.danced[den.ai - 1] == tune) return;
	profile.danced[den.ai - 1] = tune;
	profile_save();
}

static void change_song(int step) {
	int i = (int)(den.playing - jukebox_songs);
	unsigned games = jukebox_games();
	for (int k = 1; k < jukebox_song_count; ++k) {
		i = (i + step + jukebox_song_count) % jukebox_song_count;
		const JukeSong *s = &jukebox_songs[i];
		if (!(games & (1u << s->game)) || !profile.songs[album_slot(s)]) continue;
		den_music_stop();
		den_music_start(s);
		return;
	}
}

void den_music_tick(uint32_t keys) {
	uint32_t now = keys & ~den.was;
	den.was = keys;
	if (now & KEY_B) { den_music_stop(); return; }
	if (den.turns && (now & (KEY_L | KEY_R | KEY_LEFT | KEY_RIGHT)))
		change_song(now & (KEY_L | KEY_LEFT) ? -1 : 1);
	const JukeSong *s = den.playing;
	uint8_t levels[8];
	int n;
	if (audio_song_state(s->game, s->song, levels, 8, &n) < 0) { den_music_stop(); return; }
	int peak = 0;
	for (int k = 0; k < n; ++k)
		if (levels[k] > peak) peak = levels[k];
	/* Some jingles end in an extended rest, as in the PET. */
	if (peak) den.silent = 0;
	else if (n && den.silent >= 0) ++den.silent;
	if (den.silent >= 180) { den_music_stop(); return; }
	den.loud = peak;
	++den.beat;
	den_walk_frame();
}

void den_music_describe(FILE *f) {
	unsigned games = jukebox_games();
	if (home_in_den()) fprintf(f, "denmusic %s\n", den.concert ? "dance" : den.beach ? "bn5-06" : den.theme ? "jukebox" : "map");
	fprintf(f, "songs %d of %d cabinet %d concert %d fan %d\n", album_count(profile.songs, games),
		album_count(NULL, games), den.cabinet, den.concert, den.concert ? den.ai : 0);
	if (den.ai && profile.danced[den.ai - 1]) fprintf(f, "danced %d %d\n", den.ai, profile.danced[den.ai - 1] - 1);
	if (capsule_has("recording")) fprintf(f, "recording %d %02X\n", den.recording->game, den.recording->song);
}
