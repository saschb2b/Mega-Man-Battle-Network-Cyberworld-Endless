#ifndef CW_EMBLEM_ART_H
#define CW_EMBLEM_ART_H

#include "achievement_view.h"

/* The gold circuit on the PET row and each logged card. */
extern const char emblem_mark[16][17];

/* A Library card and its matching PET icon. The art stays in the player's
 * cartridge, just as on the second screen. No inventory slot is awarded. */
void emblem_card(int x, int y, AchievementRow r, int tick);
void emblem_slot(int x, int y, AchievementRow r, bool focus, int tick);

#endif
