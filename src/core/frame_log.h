/* The frame log (frame_log.c): --frame-log, settings.ini's frame_log or
 * CYBERWORLD_FRAME_LOG, a line a second of how the frames reached the
 * display, for a player's report of pacing or lag. platform.h declares the
 * switch (platform_frame_log) and a played frame's parts. */
#ifndef CW_FRAME_LOG_H
#define CW_FRAME_LOG_H

#include <stddef.h>
#include <stdint.h>

#ifdef __PSP__
/* The PSP's heap in words for each line ("heap N KB in use, ..."), given
 * by its start (start_psp.c), which this layer may not name */
void frame_log_heap_from(void (*heap)(char *out, size_t n));
#endif

/* Depth lighting's part of a frame (docs/engine/voxel.md, Its cost):
 * `ticks` performance-counter ticks at the picture's `scale` */
void frame_log_depth(uint64_t ticks, int scale);

/* A frame's drawing over, shown or not: what reads the game from here to
 * the next frame's drawing (a quit's save, a test's state in words) is no
 * read while drawing (emu_drawing) */
void frame_log_drawn(void);

/* A line of a step a freeze would stop at (`line` ending in its newline),
 * with the frame log on: written at once, the 3DS's kept lines with it,
 * so a game stopped by a freeze still has it in log.txt (issue #933) */
void frame_log_note(const char *line);

/* A frame shown, its present `present` performance-counter ticks long
 * (0 where it was not measured): the line, once a second */
void frame_log_present(uint64_t present);

#endif
