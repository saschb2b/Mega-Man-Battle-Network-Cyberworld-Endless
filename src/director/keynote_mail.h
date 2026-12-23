/* SciLab's mail with the video of its keynote (docs/game/keynote.md, The
 * mail). It lies in E-Mail from the moment MegaMan tells of it
 * (keynote_news.c), and the show begins as its letter is closed there, as
 * often as Lan likes. The Data Capsule offers it as it comes, to a player
 * who has not seen it. */
#ifndef CW_KEYNOTE_MAIL_H
#define CW_KEYNOTE_MAIL_H

#include <stdbool.h>

/* Seen in any run of this player's: noted as it begins; and how often the capsule has offered it */
bool keynote_seen(void);
int keynote_offered(void);
/* The capsule offers it, with the PET's ring where `rings`; `keynote_offers`: that waits or shows */
void keynote_offer(bool rings);
bool keynote_offers(void);
/* After a frame of the game: the letter in E-Mail, closed, begins it. In
 * the Net Square (`visiting`) it does not: the words to say so, else NULL */
const char *keynote_mail_frame(bool visiting);

#endif
