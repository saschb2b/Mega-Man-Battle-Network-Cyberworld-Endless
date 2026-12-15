/* season.h. */
#include "season.h"

#include <time.h>

#include "run.h"

int run_debug_season;

const char *season_name(int s) { return s == SEASON_DECEMBER ? "December" : "none"; }

int season_of_date(int month, int day) {
	(void)day;
	if (month == 12) return SEASON_DECEMBER;
	return SEASON_NONE;
}

int season_today(void) {
	if (run_debug_season < 0) return SEASON_NONE;
	if (run_debug_season > 0 && run_debug_season < SEASONS) return run_debug_season;
	time_t now = time(NULL);
	const struct tm *t = localtime(&now);
	return t ? season_of_date(t->tm_mon + 1, t->tm_mday) : SEASON_NONE;
}

int season_december_year(void) {
	time_t now = time(NULL);
	const struct tm *t = localtime(&now);
	return t ? t->tm_year + 1900 - (t->tm_mon < 11) : 1;
}
