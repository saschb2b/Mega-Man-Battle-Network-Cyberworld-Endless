/* The Data Capsule as SciLab's keynote shows it (keynote_show.h): the
 * capsule's own box and contents, at its own place in the picture, with a
 * course of its own instead of the run's news and song. */
#ifndef CW_CAPSULE_SHOW_H
#define CW_CAPSULE_SHOW_H

/* It comes down empty but for a song's bars; tells of an Emblem; opens, and the next song is chosen in it; and shrinks again */
typedef enum { CAPSULE_SHOW_REST, CAPSULE_SHOW_NEWS, CAPSULE_SHOW_OPEN, CAPSULE_SHOW_SHUT } CapsuleCue;
enum { CAPSULE_SHOW_NEXT = 112 };   /* frames into CAPSULE_SHOW_OPEN the next song is chosen at */

/* `t` frames into `cue`, over the picture at (x, y): draws, changes nothing. The song it opens on, and the next */
void capsule_show(int x, int y, CapsuleCue cue, int t, int song, int next);

#endif
