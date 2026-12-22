/* Roll takes requests from the same collection as the garden. */
#ifndef CW_CAFE_RADIO_H
#define CW_CAFE_RADIO_H

#include <stdbool.h>
#include "jukebox_text.h"

bool cafe_radio_request(const JukeSong *song);
bool cafe_radio_playing(void);
bool cafe_radio_holds_music(void);
void cafe_radio_break(bool quiet);
void cafe_radio_open(void);
void cafe_radio_frame(void);
void cafe_radio_leave(void);

#endif
