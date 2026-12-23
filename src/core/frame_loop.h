/* The frame loop (docs/engine/frame-pacing.md): the scene that is on, its
 * frames played 60 a second as the display takes them (frame_pace.h), from
 * the start (main.c) to the game's end. */
#ifndef CW_FRAME_LOOP_H
#define CW_FRAME_LOOP_H

#include <stdbool.h>
#include <stdint.h>

/* The ROMs are read and the first scene is set (scene_set): before that a
 * launcher or an error is on, and the ROMs are shared with no one. */
void frame_loop_game_on(void);
/* The frames, `max_frames` of them (0: no end), as fast as they go
 * `headless`; the run then kept and the platform shut down. The exit code. */
int frame_loop(bool headless, uint64_t max_frames);

#endif
