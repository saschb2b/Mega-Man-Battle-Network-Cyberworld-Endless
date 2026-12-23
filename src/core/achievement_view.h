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
	AC_ADVANCE = 52, AC_SURGE, AC_GRIDLOCK, AC_DARES, AC_CLOCK, AC_STOCK, AC_TWICE,
	AC_ECHO = 59, AC_DARK, AC_SYNC, AC_PAYBACK, AC_CROSS, AC_BEAST, AC_WHO, AC_BASS,
	AC_LIBERATE = 67, AC_PAR, AC_RELAY, AC_PROTOCOL,
	AC_PARTNER = 71, AC_GROWN, AC_GAMES, AC_TEN_HOME, AC_FINISH, AC_RARE, AC_TUNES, AC_DEN,
	AC_DINNER = 79, AC_GUIDE, AC_STD, AC_COUNT,
	/* Lan's friends. Their preview keeps its own file and its own bits
	 * (src/world/friends.h), and without it these are nowhere in the log. */
	AC_FRIENDS = 128,
	AC_DUCKS = 128, AC_CONFIDE, AC_FIVE, AC_PLAYED, AC_COFFEE, AC_CHAIN, AC_COMFORT, AC_HANDS,
	AC_DRILL = 136, AC_RESCUE, AC_DUET, AC_SIGNS, AC_LIGHT, AC_BOXES, AC_KNOWN, AC_TWELVE, AC_IDS
};

enum { EMBLEM_STANDARD = 1, EMBLEM_MEGA, EMBLEM_GIGA };

typedef struct {
	const char *name, *goal;
	int value, target;
	bool earned, fresh, pinned;
	int id, grade;
	int no;   /* its place in the log, on its card */
} AchievementRow;

bool achievements_available(void);
int achievement_notice(int *page, int *row);
int achievement_pages(void);
void achievement_pin(int page, int row);
/* The pinned goal, false where none stands */
bool achievement_pinned(AchievementRow *row);
bool achievement_won_with(int folder);
const char *achievement_grade(int grade);
const char *achievement_page(int page);
int achievement_rows(int page);
AchievementRow achievement_row(int page, int row);
void achievement_read(int page, int row);
int achievement_count(bool unread);
int achievement_total(void);
/* A page's own: how many of it are earned, or yet unread */
int achievement_page_count(int page, bool unread);

#endif
