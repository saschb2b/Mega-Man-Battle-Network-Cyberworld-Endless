/* The update box (docs/engine/updates.md, What the player sees). The
 * title offers the release notes once a version, Options opens them
 * again. The same box shows download progress, a retry, the .deb in
 * Downloads or the browser's alternatives. Hide leaves the progress
 * on Options' update line. */
#ifndef CW_OPTIONS_NEWS_H
#define CW_OPTIONS_NEWS_H

#include <stdbool.h>
#include <stdio.h>

/* The title's, each frame its menu shows: the box, where it is due */
void news_box_offer(void);
/* Options' update line: the box again (false where there is no update) */
bool news_box_open(void);
bool news_box_shown(void);
/* The update in a headless run's state, where this copy looks for one:
 * how it stands (`update` none, found, getting, failed, ready or downloaded) and the
 * version found (`newversion`). Reads only. */
void news_box_describe(FILE *f);
/* Its frame's keys and its picture (options.c's, over all else) */
void news_box_update(void);
void news_box_draw(void);
/* B or Back, one level at a time */
bool news_box_back(void);
/* A tap at canvas pixel (x, y) from the picture's corner */
void news_box_tap(int x, int y);

#endif
