/* Read-only personal records for the PET. Presentation order is independent
 * of the permanent IDs. A row is acknowledged only by the input handler. */
#ifndef CW_ACHIEVEMENT_VIEW_H
#define CW_ACHIEVEMENT_VIEW_H

#include <stdbool.h>

typedef struct {
	const char *name, *goal;
	int value, target;
	bool earned, fresh;
} AchievementRow;

bool achievements_available(void);
int achievement_pages(void);
const char *achievement_page(int page);
int achievement_rows(int page);
AchievementRow achievement_row(int page, int row);
void achievement_read(int page, int row);
int achievement_count(bool unread);
int achievement_total(void);

#endif
