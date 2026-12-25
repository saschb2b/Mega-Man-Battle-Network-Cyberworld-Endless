/* What MegaMan stands on as a battle begins (docs/game/progression/encounter-groups.md,
 * MegaMan's panel). No record of BN6's or BN5's sets him down on a panel that
 * hurts or moves him: he stands at column 2, row 2, or beside it where the
 * field has a hole, poison or a conveyor there. A battle the engine puts on a
 * field of its own choosing keeps to that. */
#ifndef CW_FOOTING_H
#define CW_FOOTING_H

#include <stdbool.h>

#include "foes.h"

#define FOOTING_START 0x22   /* his panel in most battles (row << 4 | column, from 1): column 2, row 2 */

/* His panel as battle `e` begins (Encounter.player, 0 FOOTING_START) */
static inline int footing_start(const Encounter *e) { return e->player ? e->player : FOOTING_START; }

/* Whether he can begin on a panel of type `type` (BN6_PANEL_TYPE, bn6.h): plain, cracked, holy, grass or ice */
bool footing_sound(int type);
/* ... on panel `panel` of battle `e`'s field; false too where the field is not read */
bool footing_sound_at(const Encounter *e, int panel);
/* Whether a virus of battle `e` lays traps on MegaMan's side while a panel there
 * carries him on, ice or a conveyor: a step he takes can end in one he cannot
 * stop short of */
bool footing_traps(const Encounter *e);

#endif
