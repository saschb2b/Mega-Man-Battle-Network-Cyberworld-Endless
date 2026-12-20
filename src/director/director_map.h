/* The layer's map (director_map.c), for the director's other parts. */
#ifndef CW_DIRECTOR_MAP_H
#define CW_DIRECTOR_MAP_H

#include <stdbool.h>

/* A spent layer object, absent from the map and L's directions. */
bool map_left_out(int type);

void map_note_held(bool held);
bool map_was_held(void);

#endif
