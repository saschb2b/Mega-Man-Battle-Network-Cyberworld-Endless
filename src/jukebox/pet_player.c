/* pet_player.h. */
#include "pet_player.h"

#include <SDL.h>
#include <stdio.h>
#include <string.h>

#include "album.h"
#include "audio.h"
#include "bn5_gba.h"
#include "compat.h"
#include "game.h"
#include "jukebox_text.h"
#include "platform.h"
#include "rom.h"

#define ROUNDS 2        /* a looping song's times round before the next, in order or shuffled */
#define FADE_SPEED 10   /* ... then its fade: 16 steps of 10 frames */
#define GAP 45          /* frames of quiet between two songs */
#define PAST 8          /* songs shuffled by that it can go back through */
#define SILENT 180      /* a song that has sounded and is then silent this long has ended: BN6's
                         * jingles hold a minute of rests before their FINE */

static struct {
	PetPlayer v;
	const uint32_t *songs;
	bool loaded, weekly;
	bool heard, begun;   /* it is heard; its song is on the engine's player, */
	bool gba;            /* ... begun while BN5's played from the GBA (bn5_gba.h) */
	int row;             /* the Jukebox's, as jukebox.ini has it */
	int quiet, silent;   /* frames of quiet after its song ended; frames none of its tracks sounded */
	int past[PAST], npast;   /* the songs before it, shuffled by, the last one last */
	bool fading;
	int level, tempo;    /* as the engine was last told (pet_player_follow), 0 to be told */
	uint64_t frame;      /* the platform's frame last heard */
	uint32_t rng;
} S = { .v.song = -1, .row = -1 };

const PetPlayer *pet_player(void) { return &S.v; }

static bool found(int i) {
	const JukeSong *s = &jukebox_songs[i];
	return (roms_loaded() & (1u << s->game)) && (!S.songs || S.songs[album_slot(s)]);
}

/* ---- what is kept: jukebox.ini ---- */

static void kept_path(char *path, size_t n) { snprintf(path, n, "%s/%sjukebox.ini", g_data_dir, S.weekly ? "weekly-" : ""); }

/* the song of `number` of cartridge `game`, where it can be played */
static int kept_song(int game, unsigned number) {
	for (int i = 0; i < jukebox_song_count; ++i)
		if (jukebox_songs[i].game == game && jukebox_songs[i].song == number && found(i)) return i;
	return -1;
}

static void kept_read(void) {
	char path[600], line[96];
	kept_path(path, sizeof path);
	S.v.song = S.row = -1;
	S.v.mode = JUKE_REPEAT;
	FILE *f = fopen(path, "r");
	if (!f) return;
	while (fgets(line, sizeof line, f)) {
		int game, mode;
		unsigned song;
		if (sscanf(line, "song = %d %x", &game, &song) == 2) S.row = kept_song(game, song);
		else if (sscanf(line, "run = %d %x", &game, &song) == 2) S.v.song = kept_song(game, song);
		else if (sscanf(line, "mode = %d", &mode) == 1 && mode >= 0 && mode < JUKE_MODES) S.v.mode = mode;
	}
	fclose(f);
}

int pet_player_row(void) { return S.row; }

void pet_player_keep(int row) {
	/* (never read: nothing known to write over it) */
	if (!S.loaded) return;
	S.row = row;
	char path[600], tmp[610];
	kept_path(path, sizeof path);
	snprintf(tmp, sizeof tmp, "%s.tmp", path);
	FILE *f = fopen(tmp, "w");
	if (!f) return;
	fprintf(f, "# The Jukebox's row, the song a run plays (its game: 0 BN6, 1 BN5, 2 BN4; its number) and the play mode (docs/game/pet.md, The Jukebox).\n");
	if (row >= 0) fprintf(f, "song = %d %02X\n", jukebox_songs[row].game, jukebox_songs[row].song);
	if (S.v.song >= 0) fprintf(f, "run = %d %02X\n", jukebox_songs[S.v.song].game, jukebox_songs[S.v.song].song);
	fprintf(f, "mode = %d\n", S.v.mode);
	bool ok = !ferror(f) && cw_fsync_file(f);
	if (fclose(f)) ok = false;
	if (ok) ok = cw_rename(tmp, path);
	if (!ok) remove(tmp);
	platform_persist();
}

void pet_player_load(const uint32_t *songs, bool weekly) {
	S.songs = songs;
	if (S.loaded) return;
	S.loaded = true;
	S.weekly = weekly;
	S.rng = (uint32_t)SDL_GetPerformanceCounter() | 1u;
	kept_read();
}

/* ---- playing ---- */

static void begin(void) {
	audio_pet_start(jukebox_songs[S.v.song].game, jukebox_songs[S.v.song].song);
	S.begun = true;
	S.gba = bn5_gba_on();
	S.tempo = 0;
}

void pet_player_play(int song) {
	if (song < 0) audio_pet_hold(true);
	S.v.song = song;
	S.v.frames = S.v.loops = S.v.tracks = S.quiet = S.silent = 0;
	memset(S.v.levels, 0, sizeof S.v.levels);
	S.fading = S.begun = false;
	if (song >= 0 && S.heard) begin();
}

void pet_player_mode_next(void) { S.v.mode = (S.v.mode + 1) % JUKE_MODES; }

void pet_player_heard(bool on) {
	if (S.heard == on) return;
	S.heard = on;
	if (S.v.song < 0) return;
	if (S.begun) audio_pet_hold(!on);
	else if (on) begin();
}

/* (a song begun has its own tempo: told again) */
void pet_player_follow(int level, int tempo) {
	if (level == S.level && tempo == S.tempo) return;
	S.level = level;
	S.tempo = tempo;
	audio_pet_follow(level, tempo);
}

static uint32_t next_random(void) {
	S.rng ^= S.rng << 13;
	S.rng ^= S.rng >> 17;
	S.rng ^= S.rng << 5;
	return S.rng;
}

/* the song after the one playing, by the mode, in its own section */
static int next_song(void) {
	const JukeSong *now = &jukebox_songs[S.v.song];
	int rows[JUKE_SECTION_MOST], n = 0, at = 0;
	for (int i = 0; i < jukebox_song_count && n < JUKE_SECTION_MOST; ++i) {
		if (jukebox_songs[i].game != now->game || jukebox_songs[i].kind != now->kind || !found(i)) continue;
		if (i == S.v.song) at = n;
		rows[n++] = i;
	}
	if (n < 2 || S.v.mode == JUKE_REPEAT) return S.v.song;
	if (S.v.mode == JUKE_IN_ORDER) return rows[(at + 1) % n];
	int pick = (int)(next_random() % (uint32_t)(n - 1));
	return rows[pick >= at ? pick + 1 : pick];
}

static void remember(int song) {
	if (S.npast == PAST) memmove(S.past, S.past + 1, (size_t)--S.npast * sizeof *S.past);
	S.past[S.npast++] = song;
}

/* any song found but `now` (-1: any) */
static int any_song(int now) {
	int n = 0;
	for (int i = 0; i < jukebox_song_count; ++i) n += i != now && found(i);
	if (!n) return now;
	int pick = (int)(next_random() % (uint32_t)n);
	for (int i = 0; i < jukebox_song_count; ++i)
		if (i != now && found(i) && !pick--) return i;
	return now;
}

int pet_player_beside(int by) {
	int now = S.v.song;
	if (!by || now < 0) {
		if (S.row >= 0 && found(S.row)) return S.row;
		if (S.v.mode == JUKE_SHUFFLE) return any_song(-1);
		now = by < 0 ? 0 : jukebox_song_count - 1;
		by = by < 0 ? -1 : 1;
	} else if (S.v.mode == JUKE_SHUFFLE && by > 0) {
		remember(now);
		return any_song(now);
	} else if (S.v.mode == JUKE_SHUFFLE && S.npast) return S.past[--S.npast];
	for (int k = 0, i = now; k < jukebox_song_count; ++k) {
		i = (i + by + jukebox_song_count) % jukebox_song_count;
		if (found(i)) return i;
	}
	return -1;
}

/* (a looping song round twice, then faded; an ended or faded one, after a
 * quiet, the next) */
bool pet_player_frame(void) {
	if (S.v.song < 0 || !S.heard || S.frame == P.frame) return false;
	S.frame = P.frame;
	/* (BN5's play from its other cartridge since: this one from its start there) */
	if (S.begun && S.gba != bn5_gba_on() && jukebox_songs[S.v.song].game == SLOT_BN5) pet_player_play(S.v.song);
	int loops = audio_pet_state(S.v.levels, JUKE_TRACKS, &S.v.tracks);
	bool sounds = false;
	for (int i = 0; i < S.v.tracks; ++i) sounds |= S.v.levels[i] != 0;
	/* (no tracks read: no sound to tell its silence by) */
	S.silent = sounds || !S.v.tracks ? 0 : S.silent + 1;
	if (loops >= 0 && S.silent >= SILENT && S.v.frames > SILENT) {
		audio_pet_hold(true);
		loops = -1;
	}
	if (loops >= 0) {
		++S.v.frames;
		S.v.loops = loops;
		if (S.v.mode != JUKE_REPEAT && loops >= ROUNDS && !S.fading) {
			audio_pet_fade(FADE_SPEED);
			S.fading = true;
		}
		return false;
	}
	if (++S.quiet < GAP) return false;
	int was = S.v.song, next = next_song();
	if (S.v.mode == JUKE_SHUFFLE && next != was) remember(was);
	pet_player_play(next);
	return next != was;
}

void pet_player_shut(void) {
	audio_pet_hold(true);
	S = (__typeof__(S)){ .v.song = -1, .row = -1 };
}
