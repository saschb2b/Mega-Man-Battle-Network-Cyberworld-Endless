/* The first personal checkpoint keeps its original names. Extra slots
 * prefix only run files. The weekly profile has its own namespace. */
#ifndef CW_RUN_FILES_H
#define CW_RUN_FILES_H

#include <stdbool.h>
#include <string.h>

#define PERSONAL_RUNS 3

static inline bool run_file(const char *file) {
	return !strncmp(file, "run.", 4) || !strcmp(file, "battle.sav");
}

static inline const char *run_prefix(int slot) {
	static const char *const prefixes[PERSONAL_RUNS] = { "", "2-", "3-" };
	return prefixes[slot];
}

/* Strip only a known personal prefix. The caller still checks its list
 * of permitted names, including which data are shared. */
static inline int run_file_slot(const char **name) {
	for (int k = 1; k < PERSONAL_RUNS; ++k) {
		const char *p = run_prefix(k);
		if (strncmp(*name, p, strlen(p))) continue;
		*name += strlen(p);
		return k;
	}
	return 0;
}

#endif
