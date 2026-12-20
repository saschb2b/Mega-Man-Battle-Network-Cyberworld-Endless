#ifndef CW_STAMP_ART_H
#define CW_STAMP_ART_H

#include "achievement_view.h"

/* A Library card and its matching PET icon. The art stays in the player's
 * cartridge, just as on the second screen. No inventory slot is awarded. */
void stamp_card(int x, int y, AchievementRow r, int tick);
void stamp_slot(int x, int y, AchievementRow r, bool focus, int tick);

#endif
