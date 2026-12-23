/* When the loop plays the game's frames (frame_loop.c): one to a refresh of a
 * 60 Hz display, one to every second or fourth of a 120 or 240 Hz one, by
 * the clock on any other (docs/engine/frame-pacing.md).
 *
 * No display refreshes exactly 60 times a second: 59.94 is common, and a
 * clock at 60 laid over it owes a frame every 17 seconds. Played unshown,
 * that frame is a jump; where a frame's work takes more than half a
 * refresh the debt then never clears, and every second picture is lost
 * for good. So what a display is off by is let go, and with it a refresh
 * missed now and then: only a game that stays slow plays frames unshown,
 * and only where that wins time.
 *
 * Nothing here knows SDL or the time: tests/test_frame_pace.c runs it
 * against simulated displays. */
#ifndef FRAME_PACE_H
#define FRAME_PACE_H

#include <stdbool.h>

/* what the loop does now */
typedef enum {
	PACE_WAIT,    /* nothing is due: a millisecond's sleep, then asked again */
	PACE_AGAIN,   /* nothing is due: the same picture presented for another refresh */
	PACE_FRAME,   /* a game frame, shown */
	PACE_TWO      /* behind: a game frame unshown, then one shown */
} PaceStep;

/* how the loop runs now */
typedef struct {
	int stands;    /* the refreshes a frame stands on this display (frame_pace_stands) */
	bool called;   /* called once a refresh (a browser's page): never asked to wait, PACE_AGAIN with nothing to present */
	bool clock;    /* others play on by their own clocks: nothing is let go */
	bool shown;    /* every frame is shown (the core's on a thread of its own) */
} PaceHow;

typedef struct {
	double due;                /* game frames due, by the clock */
	double since;              /* how long ago the last began, in frames */
	double one_len, two_len;   /* how long a frame alone takes, and two, averaged */
	double slow;               /* what is let go a frame, averaged (frame_pace_slow) */
	int known;                 /* ... from as many frames the display paced since the clock last did */
	int again;                 /* the picture presented again since the last began */
	int stood, even;           /* ... and before it, and how many frames in turn had as many */
	int stuck, patience;       /* frames the clock paced on a display that could, and how many before its queue is filled */
	int deep, fills;           /* ... the presents that took the last time, and those still to go */
	int twos, rest;            /* the twos measured, and the frames until another is tried */
	int rested;                /* ... and how many that was, the last time they won no time (0: they do) */
	bool lets_go;              /* what a hitch takes is let go now, no frame played for it (frame_pace_lets_go) */
	double lost;               /* ... and how much that was so far, in frames */
	bool waited;               /* the clock waited on since the last began: the display does not pace the loop */
	bool two;                  /* the last was PACE_TWO's */
} FramePace;

/* `dt` seconds after the last call: what the loop does now. */
PaceStep frame_pace(FramePace *p, double dt, PaceHow how);
/* The time since is not caught up (the page's menu, the app in the background). */
void frame_pace_reset(FramePace *p);
/* The refreshes a game frame stands on a display at `hz` (0 not known: a
 * console's or a phone's 60): 1 at 60, 2 at 120; 0 where no whole number
 * does, or more than four. */
int frame_pace_stands(int hz);
/* How much longer a frame lasts than a 60th of a second, as a share of
 * one: the core's sound is stretched by it (emu_sound.c). */
double frame_pace_slow(const FramePace *p);
/* Whether what a hitch takes is let go: not where the clock paces the game,
 * whose next frames come the sooner for it. The core's sound makes up for
 * it by itself (audio_pace.h): how much it was so far, in frames. */
bool frame_pace_lets_go(const FramePace *p);
double frame_pace_lost(const FramePace *p);

#endif
