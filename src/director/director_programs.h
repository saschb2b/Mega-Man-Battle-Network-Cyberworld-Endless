/* BN6's NaviCust programs that work on the net, carried on a run's layers
 * (director_programs.c; docs/game/navicust.md, 12). */
#ifndef CW_DIRECTOR_PROGRAMS_H
#define CW_DIRECTOR_PROGRAMS_H

#include <stdbool.h>
#include <stdio.h>

/* The element (data.h's ELEM_*) whose viruses the board's OilBody, Fish,
 * Battery or Jungle brings, 0 none: for the layer's own rolls (loot.h's
 * loot_lure). */
int programs_lure(void);
/* L pressed on a layer, asked again after its briefing, with Humor or Poem
 * on the board: BN6's own words of it in the place of the briefing's, by
 * the map; asked once more before the arrow has gone, the briefing's again.
 * True where they began. */
bool programs_talk(void);
/* Once a frame on the map: the next battle rolled again as the lure
 * changes, and the green Mystery Data as Millions has them. */
void programs_frame(void);
/* What they do now, a line each for a state: `lure` the element (none),
 * `nextelements` those of the next battle's viruses, `greenzenny` how many
 * of the layer's green Mystery Data hold zenny of how many left, `lwords`
 * how many of Humor's or Poem's were said on the layer. */
void programs_describe(FILE *f);

#endif
