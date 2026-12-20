/* Personal records for the PET. Presentation order is independent
 * of the permanent IDs. A row is acknowledged only by the input handler. */
#ifndef CW_ACHIEVEMENT_VIEW_H
#define CW_ACHIEVEMENT_VIEW_H

#include <stdbool.h>

/* Save IDs. Keep these numbers when reordering the catalogue. */
enum {
	AC_GUARD = 0, AC_SHORT, AC_DEEP, AC_CYCLE, AC_SECRET, AC_THREE, AC_SIX, AC_TEN,
	AC_S = 8, AC_FLASH, AC_THIN, AC_QUICK, AC_FULL, AC_THREAD, AC_SPRINT, AC_DRY,
	AC_ORDER = 16, AC_DUEL, AC_PROTO, AC_UNDER, AC_GLITCH, AC_POT, AC_LAB, AC_CUP,
	AC_PAID = 24, AC_TRADE, AC_VOW, AC_TOWN, AC_BOARD, AC_CLUB, AC_LAB_JOBS, AC_DOZEN,
	AC_SHELF = 32, AC_LIBRARY, AC_SPINS, AC_PROGRAMS, AC_CODES, AC_SONGS, AC_ARCHIVE, AC_COLORS,
	AC_STANDARD = 40, AC_BLADE, AC_STORM, AC_ZCANON, AC_BUSTING, AC_LEAN, AC_STEADY, AC_NAVI,
	AC_EMBER = 48, AC_TIDE, AC_BREAKER, AC_VARIETY,
	AC_ADVANCE = 52, AC_SURGE, AC_GRIDLOCK, AC_DARES, AC_CLOCK, AC_STOCK, AC_TWICE, AC_COUNT
};

enum { EMBLEM_STANDARD = 1, EMBLEM_MEGA, EMBLEM_GIGA };

typedef struct {
	const char *name, *goal;
	int value, target;
	bool earned, fresh, pinned;
	int id, grade;
} AchievementRow;

bool achievements_available(void);
int achievement_notice(int *page, int *row);
int achievement_pages(void);
void achievement_pin(int page, int row);
const char *achievement_target(void);
bool achievement_won_with(int folder);
const char *achievement_grade(int grade);
const char *achievement_page(int page);
int achievement_rows(int page);
AchievementRow achievement_row(int page, int row);
void achievement_read(int page, int row);
int achievement_count(bool unread);
int achievement_total(void);

#endif
