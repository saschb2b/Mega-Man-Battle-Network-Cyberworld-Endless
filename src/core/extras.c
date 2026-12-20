/* extras.h. */
#include "extras.h"

#include <stdio.h>
#include <string.h>

#include "extras_text.h"
#include "rom.h"
#include "run.h"

bool extra_shown(int e) {
	return e >= 0 && e < EXTRAS && (e != EXTRA_OLDER || ROMS_REQUIRED != ROM_BN6_BIT);
}

int extras_off_names(char *buf, size_t n, unsigned off, const char *sep) {
	int k = 0;
	if (n) buf[0] = 0;
	for (int e = 0; e < EXTRAS; ++e)
		if (off >> e & 1) {
			size_t m = strlen(buf);
			snprintf(buf + m, n - m, "%s%s", k++ ? sep : "", extra_words(e)->name);
		}
	return k;
}
