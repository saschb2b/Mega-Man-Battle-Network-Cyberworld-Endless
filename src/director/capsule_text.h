/* The capsule's words (capsule.h; docs/design/parts/data-capsule.md). */
#ifndef CW_CAPSULE_TEXT_H
#define CW_CAPSULE_TEXT_H

/* its button on a touch screen, over what a tap does */
extern const char capsule_tap[];
/* a run saved, and a request taken, before its title */
extern const char capsule_saved_words[], capsule_accepted[];
/* news with a button: a heading (an Emblem's, several of them's count) and
 * what the button does */
extern const char capsule_emblem[], capsule_emblems[], capsule_emblem_does[];
extern const char capsule_song_new[], capsule_song_does[];
/* the player: no song on, none found and where they are, and under its
 * title at home, what is on is for the run to come */
extern const char capsule_song_off[], capsule_song_none[], capsule_song_where[];
/* ... what each of its buttons does: the mode's by its name */
extern const char *const capsule_mode_does[3];
extern const char capsule_back_does[], capsule_play_does[], capsule_stop_does[], capsule_next_does[], capsule_list_does[];

#endif
