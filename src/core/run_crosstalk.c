/* One in five endless cycles can carry a signal. Only the forks left to
 * the Undernet compete, so a connection never displaces a dark or Glitch way. */
#include "run.h"

bool run_crosstalk_at(int depth) {
	if (depth < 4 || run.mode != RUN_ENDLESS) return false;
	int cycle = (depth - 1) / CYCLE_LAYERS;
	uint32_t h = (run.seed ^ 0x57415645u) + (uint32_t)cycle * 0x9E3779B9u;
	h = (h ^ (h >> 16)) * 0x85EBCA6Bu;
	h = (h ^ (h >> 13)) * 0xC2B2AE35u;
	h ^= h >> 16;
	if (h % 5) return false;
	int depths[5], n = 0;
	for (int act = 1; act < 6; ++act) {
		int d = cycle * CYCLE_LAYERS + act * 3 + 1;
		if (!run_glitch_at(d) && !run_dark_act(act)) depths[n++] = d;
	}
	return n && depths[(h / 5) % (unsigned)n] == depth;
}
