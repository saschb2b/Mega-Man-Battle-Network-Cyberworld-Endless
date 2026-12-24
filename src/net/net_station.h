/* The stop of ChargeMan's train at a layer's exit (net_station.c), for the
 * generator (net_gen.c). */
#ifndef CW_NET_STATION_H
#define CW_NET_STATION_H

/* The NPCs it takes of the map's: ChargeMan and his board, 0 where no
 * train is due at the exit of the layer of `kind` at `depth`. Kept with the
 * areas' games off too, so that the rest stands where it does with them. */
int ng_station_npcs(int depth, int kind);
/* ChargeMan by the exit pad and his board past the edge behind him, once
 * everything else stands; neither where the room has no such edge */
void ng_place_station(int depth, int kind);

#endif
