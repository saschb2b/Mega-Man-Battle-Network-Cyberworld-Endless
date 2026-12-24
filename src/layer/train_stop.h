/* ChargeMan at the stop of his train (train_stop.c; net_station.c finds his
 * place), for the layer's install (layer_objs.c). An object's `faces` is
 * the way he looks (FACES_*). */
#ifndef CW_TRAIN_STOP_H
#define CW_TRAIN_STOP_H

#include <stdint.h>

#include "mapslot.h"   /* NpcList */
#include "stage_npc.h"
#include "text.h"

NpcBody train_stop_body(int faces);
/* What he says there: its script in `t` */
int train_stop_talk(TextArchive *t);
/* His departure board, past the edge behind him who stands on grid panel
 * (x, y): its NPC script, 0 where the map has no room for its sprite */
uint32_t train_stop_board(NpcList *npcs, int faces, int x, int y);

#endif
