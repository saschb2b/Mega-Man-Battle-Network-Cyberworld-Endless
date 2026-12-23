/* SciLab's keynote in words (docs/game/keynote.md): what is said on its
 * stage and in its hall, in BN6's own chat box, and what its screen shows. */
#ifndef CW_KEYNOTE_WORDS_H
#define CW_KEYNOTE_WORDS_H

#include <stddef.h>

/* What is counted as the show is on: the Jukebox's songs, the Navi Log's Emblems */
typedef enum { KEYNOTE_NO_COUNT, KEYNOTE_SONGS, KEYNOTE_EMBLEMS } KeynoteCount;
/* `words` with that number at each # in them */
void keynote_counted(char *out, size_t n, const char *words, KeynoteCount what);

/* ---- what they say, in the order of the show ---- */
extern const char keynote_morning[], keynote_changes[], keynote_new_pet[];
extern const char keynote_walking[], keynote_slowly[], keynote_time[];
extern const char keynote_next[], keynote_map[], keynote_back_row[];
extern const char keynote_megaman[], keynote_blue[], keynote_pink[];
extern const char keynote_virus[], keynote_feed[];
extern const char keynote_songs[], keynote_emblems[];
extern const char keynote_square[], keynote_everybody[];
extern const char keynote_more[], keynote_bye[], keynote_one_more[];
extern const char keynote_look_up[], keynote_capsule[];
extern const char keynote_price[], keynote_please[], keynote_lan[], keynote_homework[];

/* what START does, at the show's beginning */
extern const char keynote_skip[];

/* ---- its mail: the PET as it rings, MegaMan's words, the capsule's; and where it is not shown, in the Net Square ---- */
extern const char keynote_rings[], keynote_mailed[];
extern const char keynote_new_mail[], keynote_subject[], keynote_does[];
extern const char keynote_at_home[], keynote_no_room[];

/* ---- on the screen ---- */
extern const char slide_pet[], slide_number[];
extern const char slide_fast[], slide_map[];
extern const char slide_colours[], slide_colours_where[];
extern const char slide_den[], slide_den_where[];
extern const char slide_thousand[], slide_counted[], slide_songs[], slide_songs_where[];
extern const char slide_emblems_where[];
extern const char slide_square[], slide_square_where[];
extern const char slide_good[], slide_night[], slide_thing[];
extern const char slide_capsule[];
extern const char slide_price[], slide_free[];
/* the small things, a card each: what, and where; the jack last */
enum { SLIDE_CARDS = 7 };
extern const char *const slide_cards[SLIDE_CARDS][2];

#endif
