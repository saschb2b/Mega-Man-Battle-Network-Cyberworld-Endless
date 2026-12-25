/* Where a scene at the base camp plays (camp.h), and the game's way there
 * and back: the lab's room, the Nest's floor, Lan's room and the house it
 * is in, and the black between them. */
#ifndef CW_CAMP_WAY_H
#define CW_CAMP_WAY_H

#include <stdbool.h>

#include "camp_stage.h"

/* Whether the scene is in Lan's house, or in the lab */
bool camp_at_lans(void);
bool camp_in_lab(void);

/* BN6's own Lan in the picture, or out of it */
void camp_lan_shown(bool on);

/* A scene that begins in `place`, where the game stands already: the camera
 * on Lan, whose bed is a leap away from there */
void camp_way_here(int place);

/* The game sent to a scene's first room by `way` (enum CampWay), and where
 * it stood kept where the scene leads back there (`then`); and whether it is
 * still on its way, the picture black till it is there */
void camp_way_in(int then, int way);
bool camp_way_going(void);

/* A beat that is the scene's next place: whether the game stands still there */
bool camp_way_goes(const CampBeat *b);

/* Whether his house is still as he dreamt of it: the lab is on the way to
 * whatever comes next */
bool camp_way_fed(void);

/* Back to where it stood; a frame after that; and nothing of it kept */
void camp_way_back(void);
void camp_way_lan_back(void);
void camp_way_drop(void);

#endif
