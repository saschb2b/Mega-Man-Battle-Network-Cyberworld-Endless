/* The town: one of BN6's towns cut into pieces and set out again, where
 * Lan starts a run and jacks MegaMan in (docs/world/overworld.md). */
#ifndef CW_TOWN_H
#define CW_TOWN_H

#include <stdbool.h>
#include <stdint.h>

#include "area_src.h"   /* CoordCell */

#define TOWN_SPOTS 6

typedef struct {
	int group, number;      /* the real-world map it is cut from and takes over */
	int start_x, start_y;   /* where Lan arrives (world units) */
	int start_face;         /* ... facing (the game's warp facing) */
	int port_x, port_y;     /* the middle of the jack-in point (home's: its front door) */
	int tw, th;             /* the tile map's size */
	int misses;             /* picked tiles no source tile matched */
	int picks;
	int spots[TOWN_SPOTS][2];   /* places worth a look (the dev tour) */
	const char *name;           /* "Central Town" */
	const char *landmark;       /* where the port is: "bird statue" */
	const char *landmark_at;    /* ... and where that is: "bird statue on the plaza" */
	uint32_t talk_archive;      /* once installed: the townsfolk's text archive */
	int intro;                  /* ... and in it, what Lan and MegaMan say on arriving */
} TownInfo;

/* The town's seed for a run's seed (apart from the layers'). */
static inline uint32_t town_seed(uint32_t run_seed) { return run_seed ^ 0x70776E00u; }

/* Plans the town for `seed` and picks its tiles (no core needed). */
bool town_plan(uint32_t seed);
const TownInfo *town_info(void);
/* Whether the planned town is home: Central Town with Lan's house, his PC
 * the jack-in (docs/world/home/), its port his front door. */
bool town_is_home(void);
/* Where the planned town's tiles matched no source tile. */
const uint8_t *town_misses(void);

/* Where to head from world (x, y) to reach the jack-in on foot. */
bool town_route(int x, int y, int *wx, int *wy);
/* The same `steps` cells along the walk, and the walk's length in cells
 * (8 world units each) when `cells` is given. */
bool town_walk(int x, int y, int steps, int *wx, int *wy, int *cells);
/* The town's trigger cells (section 3: the jack-in 0x40, checks 0xF0 +). */
int town_triggers(const CoordCell **cells);
/* The run before this one was left unfinished (NEW GAME over CONTINUE):
 * the town's first words do not speak of how it ended. */
extern bool town_after_abandon;
/* Dad's call, where the base camp's story has one (camp_story.c): the one
 * down into the endless net after its ending, as a run begins; or the
 * first of all, told by its opening, and it is the morning after the
 * lights went out all over town (town_lines.h); none once Lan comes home,
 * or his call to Lan's mother, on the evening its scene is told. In the
 * endless net who waits where MegaMan fell last: Dad's word of him, and
 * from then on MegaMan's (docs/game/both-of-them.md). And in either net
 * what he knows of the one who has that voice since, and that it has come
 * up another act and stands there; and then what MegaMan thinks its raised
 * hand was; nobody's on the morning Dad has made breakfast, all of his
 * house and the town with it; and then the other MegaMan's two, about who
 * is at work down there (docs/game/unknown-caller.md). */
enum { TOWN_CALL_NONE, TOWN_CALL_DEEPER, TOWN_CALL_MORNING, TOWN_CALL_HOME, TOWN_CALL_SOMEONE, TOWN_CALL_WAITS, TOWN_CALL_SCARED, TOWN_CALL_CLOSER, TOWN_CALL_WAVED,
	TOWN_CALL_FED, TOWN_CALL_GOING, TOWN_CALL_BED };
extern int town_call;
/* Whether world position (x, y) is a jack-in cell (R jacks in there). */
bool town_on_port(int x, int y);
/* The middle of the jack-in cell nearest (x, y), in world units; its
 * squared distance, -1 with none. */
int town_port_near(int x, int y, int *px, int *py);
/* Where world (sx, sy) of the original town lies in the planned one (a
 * door out of one of home's places: indoors.c); false where it was left
 * out. */
bool town_moved(int sx, int sy, int *x, int *y);
/* The town's map objects (id) and people (id -1), in world units. */
void town_objects(void (*fn)(int id, int x, int y, void *ctx), void *ctx);

/* The ports (docs/world/home/): the landmark's (0), then one for each of the
 * act's other ways where the town has one (town_ports.c). */
#define TOWN_PORTS 3
/* How many of the act's ways a visit opens (1 to TOWN_PORTS), before
 * town_install: the ports past them stand closed (a check made a port is a
 * check again). */
void town_ways(int open);
/* The port whose cells hold world (x, y), open or closed; -1 none. */
int town_port_at(int x, int y);

/* Installs the planned town in its original's map: tiles, walls, the
 * jack-in cells and checks and what they say, trees and statues, people
 * and their words, the music; jacking in takes MegaMan to world (x, y) of
 * map (group, number). */
bool town_install(int to_group, int to_number, int x, int y);

/* The planned town drawn with the source's tiles (the dev atlas): ARGB,
 * w x h, to free. */
uint32_t *town_render(int *w, int *h);

#endif
