/* The atlas's `games` report (games_census.c), for atlas_reports.c. */
#ifndef CW_GAMES_CENSUS_H
#define CW_GAMES_CENSUS_H

/* The areas' games over `runs` runs' layers into DIR/games.txt, the first
 * layers drawn in letters; its exit code */
int games_census_run(const char *dir, int runs);

#endif
