/* The core's sound on its way to the device (emu_sound.h): a ring of
 * stereo frames that the core's frames write and the device's callback
 * reads (emu_audio_read), its fill held near LAT_TARGET by nudging the
 * resampler's output rate (audio_pace.h) and sound dropped past LAT_MAX,
 * and its place on the sound's timeline for a rollback (emu_audio_mark).
 * Both cores' alike: emu.c's mGBA and emu_gpsp.c's gpSP. */
#include "emu_sound.h"

#include <string.h>

#include <SDL.h>

#include "audio_pace.h"
#include "emu.h"
#include "platform.h"

#define RING 16384 /* stereo frames of buffered sound */
/* The GBA runs at 59.73 Hz and frames are paced at 60, so the core makes a
 * little more sound than is played: keep the buffer near LAT_TARGET frames
 * by nudging the output rate, and drop sound past LAT_MAX. */
#ifdef CW_DESKTOP
#define LAT_TARGET 1024   /* (a desktop keeps up: about 21 ms) */
#elif defined(__3DS__)
#define LAT_TARGET AUDIO_TARGET_3DS
#else
#define LAT_TARGET 1536
#endif
#define LAT_MAX    6144

static int16_t ring[RING * 2];
static int ring_r, ring_w;
static SDL_mutex *ring_lock;
/* the ring's place on the sound's timeline (emu_audio_mark): samples written
 * and played since the start, and those of a rollback's sound still to be
 * skipped, as they were played already (issue #167) */
static uint64_t ring_written, ring_played, ring_debt;
static AudioPace pace;   /* (the ring's averaged fill: the output rate's nudge; what it lacks after a hole) */
static bool hole;        /* a read since the core's last frame heard found the ring dry */
static bool stands;      /* the core stands still on purpose: none is one */
static int block;        /* how much the device reads at once */
/* (for the frame log, emu_sound_dry: the device's reads the ring could not
 * fill, the silence they were padded with, and the least it held as a read
 * began; a read padded is a crack heard) */
static int dry_reads, dry_frames, least_fill = RING;

bool emu_sound_ready(void) { return ring_lock != NULL; }

static void (*volatile mixer)(int16_t *frames, int n);
void emu_sound_mixer(void (*mix)(int16_t *frames, int n)) { mixer = mix; }
static int16_t under[EMU_SOUND_JOIN * 2];
static int under_n, under_at;
void emu_sound_join(const int16_t *frames, int n) {
	if (under_at < under_n) return;   /* (one waits: what was heard last is its) */
	under_n = n < EMU_SOUND_JOIN ? n : EMU_SOUND_JOIN;
	under_at = 0;
	memcpy(under, frames, (size_t)under_n * 4);
}

static void mix_in(int16_t *frames, int n) {
	for (int i = 0; i < n && under_at < under_n; ++i, ++under_at)
		for (int ch = 0; ch < 2; ++ch)
			frames[i * 2 + ch] = (int16_t)((under[under_at * 2 + ch] * (under_n - under_at) + frames[i * 2 + ch] * under_at) / under_n);
	void (*mix)(int16_t *, int) = mixer;
	if (mix) mix(frames, n);
}

void emu_sound_stands(bool on) {
	if (!ring_lock) return;
	SDL_LockMutex(ring_lock);
	stands = on;
	SDL_UnlockMutex(ring_lock);
}

void emu_sound_heard(int16_t *frames, int n) {
	static uint64_t last;   /* P.frame at the last */
	static unsigned before; /* ... and P.lost */
	static int16_t longer[1024 * 2 * 2];
	mix_in(frames, n);
	if (!ring_lock) return;
	/* (a game held under a screen for a while has nothing to make up for) */
	bool on = P.lets_go && P.frame - last <= 1;
	int lost = on ? (int)(P.lost - before) * 48 : 0;
	last = P.frame;
	before = P.lost;
	SDL_LockMutex(ring_lock);
	int lacks = audio_pace_lacks(&pace, on && hole, lost, (ring_w - ring_r + RING) & (RING - 1), n, LAT_TARGET, block);
	hole = false;
	SDL_UnlockMutex(ring_lock);
	if (lacks && n <= 1024) {
		int now = audio_longer(longer, frames, n, lacks);
		pace.lacks -= now - n;
		emu_sound_put(longer, now);
	} else emu_sound_put(frames, n);
}

static void (*beside)(int16_t *frames, int n);
static void (*beside_loaded)(void);
void emu_sound_beside(void (*mix)(int16_t *frames, int n), void (*loaded)(void)) {
	beside = mix;
	beside_loaded = loaded;
}
void emu_sound_beside_mix(int16_t *frames, int n) {
	if (beside) beside(frames, n);
}
void emu_sound_beside_loaded(void) {
	if (beside_loaded) beside_loaded();
}

void emu_sound_put(const int16_t *frames, int n) {
	if (!ring_lock || n <= 0) return;
	SDL_LockMutex(ring_lock);
	int skip = 0;
	if (ring_debt) {
		uint64_t d = (uint64_t)n < ring_debt ? (uint64_t)n : ring_debt;
		ring_debt -= d;
		skip = (int)d;
	}
	int rem = n - skip;
	int avail = (ring_r - ring_w - 1 + RING) & (RING - 1);
	if (rem > avail) rem = avail;
	if (rem > 0) {
		int first = RING - ring_w;
		if (first > rem) first = rem;
		memcpy(ring + ring_w * 2, frames + skip * 2, (size_t)first * 4);
		if (rem > first) memcpy(ring, frames + (skip + first) * 2, (size_t)(rem - first) * 4);
		ring_w = (ring_w + rem) & (RING - 1);
		ring_written += (uint64_t)rem;
	}
	SDL_UnlockMutex(ring_lock);
}

double emu_sound_settle(void) {
	if (!ring_lock) return 1.0;
	SDL_LockMutex(ring_lock);
	int fill = (ring_w - ring_r + RING) % RING;
	if (fill > LAT_MAX) {
		ring_played += (uint64_t)(fill - LAT_TARGET);
		ring_r = (ring_w - LAT_TARGET + RING) % RING;
		fill = LAT_TARGET;
		audio_pace_reset(&pace, fill);
	}
	SDL_UnlockMutex(ring_lock);
	/* (and a frame longer or shorter than the clock's, on a display that is
	 * a little off 60 Hz, takes as much more sound or less) */
	return audio_pace(&pace, fill, LAT_TARGET) * (1.0 + P.slow);
}

uint64_t emu_audio_mark(void) {
	if (!ring_lock) return 0;
	SDL_LockMutex(ring_lock);
	uint64_t mark = ring_written;
	SDL_UnlockMutex(ring_lock);
	return mark;
}

void emu_audio_rewind(uint64_t mark) {
	if (!ring_lock) return;
	SDL_LockMutex(ring_lock);
	if (mark >= ring_played && mark < ring_written) {
		/* (none of it heard yet: cut, the next written in its place) */
		ring_w = (int)(((uint64_t)ring_w + RING - (ring_written - mark)) % RING);
		ring_written = mark;
	} else if (mark < ring_played) {
		/* (some heard: the rest cut, and as much of the next written skipped) */
		ring_debt += ring_played - mark;
		ring_w = ring_r;
		ring_written = ring_played;
	}
	SDL_UnlockMutex(ring_lock);
}

void emu_audio_open(void) {
	if (!ring_lock) ring_lock = SDL_CreateMutex();
}

void emu_sound_dry(int *reads, int *silence, int *least) {
	if (ring_lock) SDL_LockMutex(ring_lock);
	*reads = dry_reads;
	*silence = dry_frames;
	*least = least_fill == RING ? -1 : least_fill;
	dry_reads = dry_frames = 0;
	least_fill = RING;
	if (ring_lock) SDL_UnlockMutex(ring_lock);
}

int emu_audio_read(int16_t *out, int frames) {
	int n = 0;
	if (ring_lock) SDL_LockMutex(ring_lock);
	int fill = (ring_w - ring_r + RING) & (RING - 1);
	if (fill < least_fill && !stands) least_fill = fill;
	/* (dry once it has played: not the silence before the game's first sound) */
	if (fill < frames && ring_played && !stands) { ++dry_reads; dry_frames += frames - fill; hole = true; }
	block = frames;
	n = fill < frames ? fill : frames;
	if (n > 0) {
		int first = RING - ring_r;
		if (first > n) first = n;
		memcpy(out, ring + ring_r * 2, (size_t)first * 4);
		if (n > first) memcpy(out + first * 2, ring, (size_t)(n - first) * 4);
		ring_r = (ring_r + n) & (RING - 1);
	}
	ring_played += (uint64_t)n;
	if (ring_lock) SDL_UnlockMutex(ring_lock);
	memset(out + n * 2, 0, (size_t)(frames - n) * 4);
	return n;
}
