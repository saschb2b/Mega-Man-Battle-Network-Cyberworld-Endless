/* Dr. Hikari's lab at SciLab (docs/game/base-camp.md): one room made of
 * the player's three games. BN5's SciLab gives the floor, its sign, the
 * mainframe's console and his own corner, BN4's NAXA the great display's
 * frame, the bay window and the globe under it. The city behind the glass
 * is ours. BN6 shows it like any room of its own. */
#ifndef CW_SCI_LAB_H
#define CW_SCI_LAB_H

#include <stdbool.h>
#include <stdint.h>

/* Its picture in pixels, world (0, 0) in the middle; and the great
 * display's glass there: the left edge's top row, from which it climbs one
 * row for each two across */
enum { SCI_LAB_W = 592, SCI_LAB_H = 480 };
enum { SCI_LAB_GLASS_X = 218, SCI_LAB_GLASS_Y = 202, SCI_LAB_GLASS_W = 99, SCI_LAB_GLASS_H = 42 };

/* The real-world map (group, number) of BN6 made the lab at `hour`
 * (0 morning to 3 night): the sky in its window is of that hour. `drawn`:
 * with the sheet by the chart that all of them are on. False, and the map
 * as it was, where one of the games cannot be read. */
bool sci_lab_install(int group, int number, int hour, bool drawn);

/* What the room's colours (RGB555) are in the dark: no two kinds share one */
enum SciLabLight {
	SCI_LAB_UNLIT,   /* lit by the room's light alone */
	SCI_LAB_LIT,     /* a light of its own */
	SCI_LAB_LAMP,    /* ... on the console, going on and off */
	SCI_LAB_GLOBE,   /* the globe's picture of the Net */
	SCI_LAB_STAR,
	SCI_LAB_SKY,     /* ... and what is behind them: by day a light of its own, too */
	SCI_LAB_TOWN,    /* a window of the city's, someone up behind it */
	SCI_LAB_TEXT,    /* what his screen says */
	SCI_LAB_BULB,    /* his lamp's, on or not */
};
int sci_lab_light(uint16_t colour);

#endif
