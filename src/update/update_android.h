/* GameActivity delegates the version check to a Java worker. The game
 * polls for its answer each frame. Downloads stay in the browser. */
#ifndef CW_UPDATE_ANDROID_H
#define CW_UPDATE_ANDROID_H

#include <stdbool.h>
#include <stddef.h>

/* update.json's GET begun: false where Java has no updater */
bool update_android_look(const char *url, const char *agent);
/* ... its answer: 1 with the text in `text`, 0 none came, -1 under way */
int update_android_looked(char *text, size_t n);
/* The player turned off version checks. */
void update_android_stop(void);

#endif
