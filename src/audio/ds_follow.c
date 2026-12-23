/* ds_follow.h. */
#include "ds_follow.h"

#include "audio.h"
#include "bn6.h"
#include "bytes.h"
#include "mp2k_layout.h"
#include "sound_heard.h"

#define BEGUN 4                        /* a clock this small: the song has only just begun */
#define TICKS 2                        /* of the DS's to one of the clock's */
#define SKIP_MOST (3 * 60 * 2 * 48)    /* ticks gone through at most as a state is loaded, three minutes at 120 a minute; past them from the top */
#define FADE_STEP 16                   /* of BN6_MPLAY_FADE_OV, */
#define FADE_IN 2                      /* ... and its bit for one that comes in */

/* ---- BN6's player ---- */

/* The fade's level, its steps spread over their frames as the DS's game
 * fades a song */
static int fade_level(const uint8_t *player, int frames) {
	int v = get16(player + BN6_MPLAY_FADE_OV), part = FADE_STEP * (frames - get16(player + BN6_MPLAY_FADE_OC)) / frames;
	v = (v & ~3) + (v & FADE_IN ? part : -part);
	return v < 0 ? 0 : v < SOUND_SHARE_ALL ? v : SOUND_SHARE_ALL;
}

void ds_copy_read(DsCopy *c, DsCopyRead read) {
	uint8_t player[MP2K_PLAYER_BYTES], track[MP2K_TRACK_BYTES] = { [BN6_TRACK_VOL_X] = SOUND_SHARE_ALL / 4 };
	read(BN6_MUSIC_PLAYER, player, sizeof player);
	uint32_t status = get32(player + (BN6_MUSIC_STATUS - BN6_MUSIC_PLAYER)), tracks = status & 0xFFFF, i = 0;
	/* (what the game sets for a song it sets for all its tracks: the first that plays tells it) */
	while (tracks && !(tracks >> i & 1)) ++i;
	if (tracks) read(get32(player + BN6_MPLAY_TRACK_LIST) + i * MP2K_TRACK_BYTES, track, sizeof track);
	int fades = get16(player + BN6_MPLAY_FADE_OI);
	*c = (DsCopy){ .header = get32(player + BN6_MPLAY_SONG), .clock = get32(player + BN6_MPLAY_CLOCK),
		.stops = status & BN6_MUSIC_STOPPED, .ended = !tracks, .fades = fades,
		.heard = { .level = fades ? fade_level(player, fades) : track[BN6_TRACK_VOL_X] * 4,
			.tempo = get16(player + BN6_MPLAY_TEMPO_U),
			.pitch = (int8_t)track[BN6_TRACK_KEY_X] * DS_SEMITONE + track[BN6_TRACK_PITCH_X] * DS_SEMITONE / 256 } };
}

/* ---- the DS's after it ---- */

static void hold(DsFollow *f, DsPlayer p, bool held) {
	if (!f->song || f->held == held) return;
	f->held = held;
	audio_lock();
	ds_song_hold(p, held);
	audio_unlock();
}

void ds_follow_hold(DsFollow *f, DsPlayer p) { hold(f, p, true); }

void ds_follow_reset(DsFollow *f, DsPlayer p) {
	audio_lock();
	ds_song_hold(p, true);
	audio_unlock();
	*f = (DsFollow){ 0 };
}

/* Another song on the player now, or none */
static void leave(DsFollow *f, DsPlayer p) {
	if (!f->song) return;
	audio_lock();
	ds_song_stop(p);
	audio_unlock();
	*f = (DsFollow){ 0 };
}

static bool same(const DsHeard *a, const DsHeard *b) { return a->level == b->level && a->tempo == b->tempo && a->pitch == b->pitch; }

void ds_follow(DsFollow *f, DsPlayer p, const DsCopy *copy, int song) {
	if (!song) { leave(f, p); return; }
	if (copy->stops) {
		/* at its song's end, which the DS's comes to by itself; or by a fade's end or a stop, which cut it */
		if (copy->header == f->copy.header && copy->ended && !f->copy.fades) f->over = true;
		else hold(f, p, true);
		return;
	}
	/* (its clock back: begun again, or a state loaded) */
	bool begins = f->song != song || f->copy.header != copy->header || copy->clock < f->copy.clock || f->over;
	if (begins || !same(&copy->heard, &f->copy.heard)) {
		uint32_t ticks = copy->clock <= BEGUN ? 0 : copy->clock * TICKS;
		audio_lock();
		if (begins) ds_song_start(p, song, ticks <= SKIP_MOST ? ticks : 0);
		ds_song_follow(p, copy->heard);
		audio_unlock();
	}
	*f = (DsFollow){ .song = song, .copy = *copy, .held = f->held && !begins };
	hold(f, p, false);
}
