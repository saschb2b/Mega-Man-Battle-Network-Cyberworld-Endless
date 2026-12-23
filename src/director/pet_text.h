/* The PET's KeyItem and E-Mail screens with the run's own words
 * (docs/game/pet.md): BN6's text archives rebuilt from the player's ROM with our
 * scripts in place of some, in the free ROM space, their pointers turned to
 * them; the items a run gives from the profile, and Dad's mail with the
 * battle data MegaMan has on each guardian. */
#ifndef CW_PET_TEXT_H
#define CW_PET_TEXT_H

#include <stdbool.h>

/* The Jukebox's (docs/game/pet.md, The Jukebox): A on it opens it (pet.h) */
#define PET_ITEM_JUKEBOX 0x4B

/* SciLab's mail with the video of its keynote (keynote_mail.h): the id it has in E-Mail */
#define PET_MAIL_FILM 29

/* The archives, once on the core's ROM copy (the key items' names and
 * descriptions, the mails' senders, subjects and bodies). */
void pet_text_install(void);
/* The descriptions that count (the codes, the Library) made again and the
 * profile's key items given (the NaviCodes, the DarkPass, the LibCard, the
 * Jukebox): on a layer as part of pet_text_refresh, at home
 * wherever the game's state lacks them (pet.c), where a NEW GAME's PET held
 * only the PET until the first layer (session 74). */
void pet_text_items(void);
/* Whether the key items are current, including after a checkpoint load. */
bool pet_text_items_held(void);
/* Friends' letters live in the ordinary inbox while the preview is on. */
void pet_friend_restore(void);
void pet_friend_refresh(void);
bool pet_club_read(void);
void pet_patrol_read(void);
/* SciLab's mail in the inbox, on top and NEW as it comes; not NEW any more once the keynote was seen */
void pet_mail_film(bool seen);
/* On a layer: pet_text_items, and a mail delivered for each
 * guardian MegaMan has battle data on and the list lacks. Returns the navi
 * of a mail delivered now (the last), 0 for none. */
int pet_text_refresh(void);
/* The face of mail `m`'s sender, as the run writes its mails: Dad's for
 * the lab's, SciLab's and the guardians'; FACE_NONE for the BBS's (a board, its
 * posts in their posters' faces) and BN6's own, which a run never sends. */
int pet_mail_face(int m);
/* The PET's own box after its Save (no face: no character speaks of a
 * save, docs/voice/rules.md), which the next A closes as BN6's save
 * screen's last words are closed (pet.c) */
const char *pet_saved_text(void);

#endif
