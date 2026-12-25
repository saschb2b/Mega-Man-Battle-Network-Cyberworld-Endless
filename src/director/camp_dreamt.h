/* What the lab knows while a scene plays (camp.h): what the profile has
 * today; and in one that Lan dreams (dream_land.h) what it was as that
 * scene was first told, as the story goes. A dream leaves nothing in the
 * profile. */
#ifndef CW_CAMP_DREAMT_H
#define CW_CAMP_DREAMT_H

#include <stdbool.h>

/* The scenes told so far, as the story goes: how many there are, and the
 * `n`th from 0 on */
int camp_dreams(void);
int camp_dream(int n);

/* Whether the scene under way is one of those */
bool camp_dreamt(void);

/* Whether they know: what `scene` showed, that the other MegaMan is home,
 * and what the last of them is called */
bool camp_knew(int scene);
bool camp_knew_him(void);
bool camp_knew_its_name(void);
/* Whether MegaMan's backup has never been used: his first deletion ends the
 * first run there is, and in a dream it is the one he was told of */
bool camp_never_fell(void);

/* The run's hour (home_hour), or the one that scene was told at; the layer
 * whoever came up stands on (story.h), or stood on; and the one MegaMan
 * fell on, 0 where nobody can say any more */
int camp_hour(void);
int camp_stands_on(void);
int camp_fell_on(void);

/* The count the display begins with there */
int camp_count_dreamt(void);

#endif
