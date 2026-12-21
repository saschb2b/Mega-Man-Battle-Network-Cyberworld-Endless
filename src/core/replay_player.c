#include "replay_player.h"
#include "battle_tape.h"
#if CW_BATTLE_CLIPS
#include <string.h>
#include "audio.h"
#include "clip_mov.h"
#include "pet_look.h"
#include "touch.h"
#include "platform.h"
#include "replay_movie.h"

enum { RING = 8192 };
static struct {
	ReplayMovie *movie;
	SDL_Texture *texture;
	int generation;
	const uint32_t *pixels;
	unsigned until, sent, played, phase, ticks;
	int16_t pcm[RING][2];
	bool paused;
} V;

static SDL_Texture *picture(const uint32_t *pixels) {
	if (!pixels) return NULL;
	SDL_Texture *t = SDL_CreateTexture(P.renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, CORE_W, CORE_H);
	if (t && SDL_UpdateTexture(t, NULL, pixels, CORE_W * 4) < 0) { SDL_DestroyTexture(t); return NULL; }
	return t;
}

SDL_Texture *replay_thumbnail(const char *path, unsigned *seconds) {
	ReplayMovie *m = replay_open(path, true);
	if (!m) return NULL;
	unsigned until;
	SDL_Texture *t = picture(replay_picture(m, &until));
	*seconds = replay_length(m) / CLIP_RATE;
	replay_close(m);
	return t;
}

/* The audio thread owns the clock. Interpolate 32 kHz to 48 kHz,
 * consuming exactly two stereo frames per three output frames. */
static int sound(int16_t *out, int frames) {
	memset(out, 0, frames * 2 * sizeof *out);
	for (int i = 0; !V.paused && i < frames && V.played < V.sent; ++i) {
		unsigned next = V.played + 1 < V.sent ? V.played + 1 : V.played;
		for (int c = 0; c < 2; ++c) {
			int a = V.pcm[V.played % RING][c], b = V.pcm[next % RING][c];
			out[2 * i + c] = (int16_t)(a + (b - a) * (int)V.phase / 3);
		}
		V.phase += 2;
		if (V.phase >= 3) { V.phase -= 3; ++V.played; }
	}
	return frames;
}

/* Keep disk access and codec work outside the audio lock. */
static bool queue_sound(unsigned now) {
	unsigned length = replay_length(V.movie);
	while (V.sent < length && V.sent - now < RING / 2) {
		int16_t data[2048 * 2];
		int got = replay_sound(V.movie, data);
		if (got <= 0) return false;
		unsigned n = SDL_min((unsigned)got, length - V.sent);
		unsigned start = V.sent % RING, first = SDL_min(n, RING - start);
		audio_lock();
		memcpy(V.pcm[start], data, 4 * first);
		memcpy(V.pcm, data + first * 2, 4 * (n - first));
		V.sent += n;
		audio_unlock();
	}
	return true;
}

bool replay_paused(void) { return V.paused; }
bool replay_playing(void) { return V.movie != NULL; }

void replay_pause(void) {
	audio_lock();
	V.paused = !V.paused;
	audio_unlock();
}

void replay_stop(void) {
	audio_movie(NULL);
	replay_close(V.movie);
	if (V.texture) SDL_DestroyTexture(V.texture);
	memset(&V, 0, sizeof V);
}

bool replay_play(const char *path) {
	V.movie = replay_open(path, false);
	if (!V.movie) return false;
	V.generation = P.textures_lost;
	V.pixels = replay_picture(V.movie, &V.until);
	V.texture = picture(V.pixels);
	if (!V.texture || (audio_on() && !queue_sound(0))) { replay_stop(); return false; }
	audio_movie(sound);
	return true;
}

bool replay_advance(void) {
	if (V.generation != P.textures_lost) {
		if (SDL_UpdateTexture(V.texture, NULL, V.pixels, CORE_W * 4) < 0) return false;
		V.generation = P.textures_lost;
	}
	if (V.paused) return true;
	audio_lock();
	unsigned now = V.played;
	audio_unlock();
	if (!audio_on()) now = (unsigned)((uint64_t)++V.ticks * CLIP_RATE / 60);
	if (now >= replay_length(V.movie)) { replay_stop(); return true; }
	if (audio_on() && !queue_sound(now)) return false;
	while (now >= V.until) {
		V.pixels = replay_picture(V.movie, &V.until);
		if (!V.pixels || SDL_UpdateTexture(V.texture, NULL, V.pixels, CORE_W * 4) < 0) return false;
	}
	return true;
}

void replay_draw(int x, int y) {
	SDL_Rect dst = { x, y, CORE_W, CORE_H };
	SDL_RenderCopy(P.renderer, V.texture, NULL, &dst);
	if (V.paused) {
		look_tag(x + CORE_W / 2 - 22, y + 5, 44, 10, "Paused", LOOK_NAVY_LO);
		if (touch_shown()) look_arrow(x + 8, y + 6, false);
	}
}
#endif
