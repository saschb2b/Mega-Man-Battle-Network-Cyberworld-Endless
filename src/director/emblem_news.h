/* An Emblem just earned, told by the capsule (capsule.h) on the map: its
 * socket from the Navi Log and its name, its button opening the log on it.
 * Records after a run tells its own (emblem_notice.c). */
#ifndef CW_EMBLEM_NEWS_H
#define CW_EMBLEM_NEWS_H

#include <stdbool.h>
#include <stdio.h>

/* After a frame of the game; `field`, the map is free for news */
void emblem_news_frame(bool field);
/* "emblemnotice NAME", or "emblemnotice off"; reads only */
void emblem_news_describe(FILE *f);

#endif
