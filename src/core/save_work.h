/* Work on the saves off the frame. The automatic copy (mirror.c) and the
 * cloud's push (saves_cloud.c) read every file of savedata/, hash them and
 * write or send them, three seconds after each save: as the player walks
 * on. On the game's thread that was 21 ms on a desktop with one run kept,
 * and several frames on a phone.
 *
 * One work at a time, begun on the game's thread. `work` runs on a thread
 * of its own: the saves stand still, as they were when it began, until it
 * calls save_queue_go(), which it does once it has read them. `done` runs
 * on the game's thread, at a later save_work_tick or in save_work_wait.
 * Where nothing is written off the frame (the browser's build has no
 * threads) both run at once. */
#ifndef SAVE_WORK_H
#define SAVE_WORK_H

#include <stdbool.h>

typedef void (*SaveWork)(void *user);

/* Whether one could begin without a wait: none is under way, and every
 * file queued is written */
bool save_work_free(void);
void save_work_start(SaveWork work, SaveWork done, void *user);
/* Each frame: a work that has ended is handed back */
void save_work_tick(void);
/* Until none is under way, the last handed back: before the game's thread
 * reads or changes what a work does */
void save_work_wait(void);

#endif
