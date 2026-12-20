/* Personal achievements, docs/game/meta/achievements.md. A bit can only
 * be set once, even across a checkpoint replay or a switch of run slots. */
#ifndef CW_ACHIEVEMENTS_H
#define CW_ACHIEVEMENTS_H

#include <stdbool.h>
#include <stdint.h>
#include "achievement_view.h"

typedef struct {
	uint32_t earned[2], seen[2], jobs;
} Achievements;

/* Save IDs. Keep these numbers when reordering the catalogue. */
enum {
	AC_GUARD = 0, AC_SHORT, AC_DEEP, AC_CYCLE, AC_SECRET, AC_THREE, AC_SIX, AC_TEN,
	AC_S = 8, AC_FLASH, AC_THIN, AC_QUICK, AC_FULL, AC_THREAD, AC_SPRINT, AC_DRY,
	AC_ORDER = 16, AC_DUEL, AC_PROTO, AC_UNDER, AC_GLITCH, AC_POT, AC_LAB, AC_CUP,
	AC_PAID = 24, AC_TRADE, AC_VOW, AC_TOWN, AC_BOARD, AC_CLUB, AC_LAB_JOBS, AC_DOZEN,
	AC_SHELF = 32, AC_LIBRARY, AC_SPINS, AC_PROGRAMS, AC_CODES, AC_SONGS, AC_ARCHIVE, AC_COLORS,
	AC_STANDARD = 40, AC_BLADE, AC_STORM, AC_ZCANON, AC_BUSTING, AC_LEAN, AC_STEADY, AC_NAVI,
	AC_EMBER = 48, AC_TIDE, AC_BREAKER, AC_VARIETY, AC_COUNT
};

void achievements_refresh(bool loading);
void achievement_earn(int id);
void achievement_win(int folder);
void achievement_paid(int kind);
bool achievement_filed(int kind);
void achievement_battle(int lost, int frames, int rank, int ground);
void achievement_guardian(int hp, int max_hp, int frames);
const char *achievement_notice(void);

#endif
