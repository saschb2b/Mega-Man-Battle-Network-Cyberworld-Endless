/* LZ77 as the GBA BIOS decompresses it (type 0x10). */
#include "lz.h"

#include <string.h>

#include "bytes.h"

size_t lz_literal(const uint8_t *src, size_t n, uint8_t *out) {
	/* GBA LZ77 (type 0x10) made of literal blocks only */
	size_t o = 0;
	out[o++] = 0x10; out[o++] = (uint8_t)n; out[o++] = (uint8_t)(n >> 8); out[o++] = (uint8_t)(n >> 16);
	for (size_t i = 0; i < n; i += 8) {
		out[o++] = 0;
		for (size_t k = 0; k < 8; ++k) out[o++] = i + k < n ? src[i + k] : 0;
	}
	while (o & 3) out[o++] = 0;
	return o;
}

/* One earlier place kept for each hash of three bytes. A copy starts at
 * least two bytes back, as the BIOS needs it to write to VRAM. */
size_t lz_pack(const uint8_t *src, size_t n, uint8_t *out) {
	static uint16_t last[4096];
	memset(last, 0, sizeof last);
	put32(out, (uint32_t)(n << 8) | 0x10u);
	size_t at = 4;
	for (size_t i = 0; i < n;) {
		size_t flag = at++;
		out[flag] = 0;
		for (unsigned bit = 128; bit && i < n; bit >>= 1) {
			size_t len = 0, back = 0;
			if (n - i >= 3) {
				unsigned key = (src[i] * 521u + src[i + 1] * 31u + src[i + 2]) & 4095;
				back = i - last[key];
				if (back >= 2) last[key] = (uint16_t)i;
				if (back >= 2 && back <= 4096)
					while (len < 18 && i + len < n && src[i + len] == src[i + len - back]) ++len;
			}
			if (len < 3) { out[at++] = src[i++]; continue; }
			out[flag] |= (uint8_t)bit;
			out[at++] = (uint8_t)(((len - 3) << 4) | ((back - 1) >> 8));
			out[at++] = (uint8_t)(back - 1);
			i += len;
		}
	}
	while (at & 3) out[at++] = 0;
	return at;
}
