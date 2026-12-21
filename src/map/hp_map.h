/* Lan's homepage, on its own map slot and in its own space. */
#ifndef CW_HP_MAP_H
#define CW_HP_MAP_H

#include <stdbool.h>
#include "hp_garden.h"
#include "cafe_wash.h"
#include "coords.h"

bool hp_map_cafe(bool wash);
bool hp_map_install(const HpVisit *visit, const CoordExtra *pads);

#endif
