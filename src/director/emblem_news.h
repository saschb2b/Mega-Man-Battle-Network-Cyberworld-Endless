/* An Emblem just earned, told by the capsule (capsule.h) on the map: its
 * socket from the Navi Log and its name, its button opening the log on it.
 * And the count of the goal pinned there, as it goes up.
 * Records after a run tells its own (emblem_notice.c). */
#ifndef CW_EMBLEM_NEWS_H
#define CW_EMBLEM_NEWS_H

#include <stdbool.h>
#include <stdio.h>

/* After a frame of the game; `field`, the map is free for news */
void emblem_news_frame(bool field);
/* "emblemnotice NAME", or "emblemnotice off", and the log's unread ones,
 * "emblems [NAME] [NAME]"; reads only */
void emblem_news_describe(FILE *f);

#endif
