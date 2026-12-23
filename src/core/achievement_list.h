/* The Navi Log's catalogue: its goals by permanent ID, and its pages, which
 * alone order them. */
#ifndef CW_ACHIEVEMENT_LIST_H
#define CW_ACHIEVEMENT_LIST_H

#include <stdint.h>
#include "achievement_view.h"

typedef struct { const char *name, *goal; int target, grade; } AchievementGoal;
extern const AchievementGoal achievement_goals[AC_IDS];

typedef struct { const char *name; const uint8_t *ids; int count; } AchievementPage;
/* The release's pages, and the friends' after them */
enum { LOG_PAGES = 10, LOG_FRIEND_PAGES = 2 };
extern const AchievementPage achievement_log[LOG_PAGES + LOG_FRIEND_PAGES];

#endif
