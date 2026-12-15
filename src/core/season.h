/* The seasons (docs/game/seasons/): a time of year that dresses a run
 * begun in it, December's the first. A run takes its season as it begins,
 * from the local date, where its setup's Seasonal extra is on (every
 * extra's default), and keeps it to its end: a checkpoint made in December
 * and played in January is still December's (run_season, run.h). Only
 * what is said and seen changes, and a battle field's panels: never a
 * price, a drop or what a layer seed makes of its rooms. */
#ifndef CW_SEASON_H
#define CW_SEASON_H

#include <stdbool.h>

enum { SEASON_NONE, SEASON_DECEMBER, SEASONS };

/* The season date `month` (1-12) `day` (1-31) falls in, SEASON_NONE
 * outside every one. */
int season_of_date(int month, int day);
/* Season `s`'s name as the statistics and the state say it ("none"
 * outside every one). */
const char *season_name(int s);
/* Today's, by the local clock; --dev season=N sets it (-1 none:
 * run_debug_season, run.h; a headless start's is -1 unless given). */
int season_today(void);
/* Year of the last December to begin, for Lan's once-a-winter line. */
int season_december_year(void);

#endif
