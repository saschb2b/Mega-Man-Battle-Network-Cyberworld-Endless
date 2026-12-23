/* The PET's screens of ours that open from its start menu (pet_menu.h):
 * Forms (pet_forms.h) and Colours (src/looks/), each over the PET's menu
 * with the game held under it, for pet.c in one place. */
#ifndef CW_PET_SCREENS_H
#define CW_PET_SCREENS_H

#include <stdbool.h>

/* Each frame in the PET: what the screens keep in step with the run, and
 * a letter of E-Mail's that does something as it is closed; in the Net
 * Square (`visiting`) what is to be said of it, else NULL (keynote_mail.h) */
const char *pet_screens_update(bool visiting);
/* The frame's course of whichever is up: true while one holds the game */
bool pet_screens_holds(void);
/* Whether the second screen follows one (the forms screen's cursor) */
bool pet_screens_second(void);
void pet_screens_draw(void);
/* Put away at once: the game's scene left */
void pet_screens_leave(void);

#endif
