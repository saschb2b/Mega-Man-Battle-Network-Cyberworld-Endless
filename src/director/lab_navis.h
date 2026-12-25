/* Navis in the Battle Lab (docs/game/battle-lab.md, Navis). Guardians
 * open version by version on meeting them. Super bosses and Darkloids
 * need a win. ProtoMan can also open through the rival's netbattle. */
#ifndef CW_LAB_NAVIS_H
#define CW_LAB_NAVIS_H

#include <stdbool.h>
#include <stddef.h>

#include "foes.h"

#define LAB_NAVI 0x80        /* a LabFoe's version with this bit: a Navi, its number in `family`, its version the rest */
#define LAB_NAVI_MOST 66     /* navi numbers looked through: 1 to this */

/* MegaMan's wins, shown even when his first meeting was a loss. */
int lab_navi_wins(int navi);
/* A bit per copy that can be set here, 0 to omit the row. With all,
 * every version the engine holds, regardless of the profile. */
unsigned lab_navi_versions(int navi, bool all);
/* His name and HP in a version, and what a row calls the version ("V1",
 * "EX", "SP"; another game's "V2", "V3") */
void lab_navi_name(int navi, int version, char *out, size_t n);
int lab_navi_hp(int navi, int version);
const char *lab_navi_version_word(int navi, int version);
/* His battle, he at panel (col, row) from 0, or with `col` -1 where his own has him; false where he
 * cannot be fought here */
bool lab_navi_encounter(int navi, int version, int col, int row, Encounter *e);

#endif
