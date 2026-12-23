/* The picture's parts: the corner and the light (duty_mick_draw.c), who is
 * in it (duty_mick_people.c), what stands in it (duty_mick_props.c) and
 * what is said (duty_mick_words.c). */
#ifndef CW_DUTY_MICK_DRAW_H
#define CW_DUTY_MICK_DRAW_H

#include "duty_mick.h"
#include "navicust.h"

/* The front row, their feet, and MegaMan's and Mick's Navi's places in it */
enum { MICK_FRONT = 150, MICK_MEGA_X = 120, MICK_NAVI_X = 94 };
/* The one under the box needs so many frames to get it off */
enum { MICK_UNPACK = 22 };

void mick_draw(int x, int y);
void mick_draw_shut(void);
int mick_pool(const MickRoom *m);
/* Frames into the last second, everybody out (0: not yet) */
int mick_won(const MickRoom *m);

/* ---- duty_mick_people.c ---- */

/* Somebody, or whatever of them looks out from where they hide */
void mick_somebody(const MickRoom *m, const MickShy *s, int x, int y);
/* The program they put down */
void mick_laid(const MickRoom *m, const MickShy *s, int x, int y);
/* Their eyes, over the dark */
void mick_eyes(const MickRoom *m, int x, int y);
/* On the floor with the feet in front, facing us */
void mick_sit(int face, int pal, int pose, int x, int y, int jump);
void mick_navi(int face, int pal, int pose, int frame, int x, int y);
int mick_face(const MickRoom *m, const MickShy *s);
/* Where somebody looks out from, in the room */
MickPoint mick_look_from(const MickRoom *m, const MickShy *s);
/* Those in front: Mick's Navi, MegaMan, and who was brought home earlier */
void mick_front(const MickRoom *m, int x, int y);

/* ---- duty_mick_props.c ---- */

/* Something to hide behind, its foot at (x, y), its height over it, and
 * half its width */
void mick_thing(const MickRoom *m, int spot, int x, int y);
int mick_thing_half(int thing);
/* What tonight's Navi has with them, behind them and in front, at their
 * feet (x, y) */
void mick_prop_behind(const MickRoom *m, const MickShy *s, int x, int y);
void mick_prop_before(const MickRoom *m, const MickShy *s, int x, int y);
/* ... and what of it shines or sounds in the dark */
void mick_prop_over(const MickRoom *m, const MickShy *s, int x, int y);
void mick_sign(const MickRoom *m, int x, int y);
void mick_box(int x, int y);
/* The program one of them brought, its foot at (x, y) */
void mick_program(int i, int x, int y);
void mick_props_shut(void);

/* ---- duty_mick_words.c, duty_mick.c ---- */

/* What they say just now, NULL nothing */
const char *mick_line(const MickRoom *m);
void mick_words_draw(const MickRoom *m, int x, int y);
/* The talks around it. `times` he has done it, `last` how it went then
 * (DUTY_*), `along` he hides as well, `gift` Mr.Prog has one too */
const char *mick_ask(bool again, int times, int last, bool along, bool gift);
/* `met`: tonight's Navi came out, `back`: MegaMan comes for what he left.
 * `face`: whoever of them stands there */
const char *mick_tell(int out, int tonight, bool met, bool back);
const char *mick_bye(int times, int face);
const char *mick_small(int out, bool before, int face);
const char *mick_news(int out);
const char *mick_town(int out);
/* Program `i` of the three that lie in the dark tonight, false none */
bool mick_prize(int i, NaviShape *out);

#endif
