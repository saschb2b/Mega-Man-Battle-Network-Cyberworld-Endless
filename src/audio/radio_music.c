/* A little canon at 100 bpm, three voices with independent rests.
 * Dropping one leaves its space audible. The 48 kHz mixer calls this
 * under the device lock and applies the player's gain afterwards. */
#include "radio_music.h"

#include <stdlib.h>

#include "audio.h"

static int voices;
static unsigned sample;

void radio_music(int mask) {
	if (voices == mask) return;
	audio_lock();
	voices = mask;
	if (!mask) sample = 0;
	audio_unlock();
}

#define BEAT 7200u
static int note(int v) {
	static const int tune[3][32] = {
		{ 147,0,0,220, 0,147,0,0, 131,0,0,196, 0,0,0,0, 110,0,0,165, 0,110,0,0, 131,0,0,196, 0,165,0,0 },
		{ 0,0,440,0, 0,0,494,0, 0,0,392,0, 330,0,0,0, 0,0,440,0, 0,0,330,0, 0,0,392,0, 330,0,294,0 },
		{ 0,0,0,0, 587,0,0,659, 0,0,0,0, 0,784,0,0, 0,0,0,0, 659,0,0,587, 0,0,0,0, 0,494,0,0 }
	};
	unsigned t = sample % BEAT;
	int hz = tune[v][sample / BEAT];
	if (!hz || !(voices & (1 << v))) return 0;
	int phase = (int)(t * (unsigned)hz % 48000u);
	int wave = v == 2 ? (phase > 12000 ? -3000 : 9000) : abs(24000 - phase) - 12000;
	int env = t < 160 ? (int)t * 44 : (int)(BEAT - t);
	return wave * env / (v ? 49000 : 32000);
}

void radio_mix(int16_t *out, int frames, int level) {
	if (!voices) return;
	for (int i = 0; i < frames; ++i) {
		int tone = (note(0) + note(1) + note(2)) * level / 256;
		for (int j = 0; j < 2; ++j) {
			int k = 2 * i + j, s = out[k] + tone;
			out[k] = (int16_t)(s > 32767 ? 32767 : s < -32768 ? -32768 : s);
		}
		sample = (sample + 1) % (BEAT * 32);
	}
}
