/* The course ChargeMan's train runs from an exit (net_train.c), for the
 * ride (src/layer/train.c), the test autopilot and the tests: what comes
 * up on its three tracks, tile by tile, from the run's seed. Nothing of
 * the ROM in it but BN6's own rules of the ride (bn6_train.h). */
#ifndef CW_NET_TRAIN_H
#define CW_NET_TRAIN_H

#include <stdbool.h>
#include <stdint.h>

#define TRAIN_TRACKS 3
#define TRAIN_TILES  160   /* the most a course has, START to GOAL */
#define TRAIN_REACH  5     /* the tiles from where a piece comes up to the engine; it is past it two tiles on */
#define TRAIN_BYTES  640   /* the most its script takes */

/* what is on a tile of a track */
enum { TRAIN_CLEAR, TRAIN_BOULDER, TRAIN_PASSENGER, TRAIN_METTAUR };

typedef struct {
	int tier;
	int dark, light;    /* the tiles its tunnel begins and ends at */
	int walls, wall;    /* boulders across all three tracks, how many times, and the last of them's tile */
	int goal;           /* the tile the GOAL comes up at, the tracks clear behind the last wall */
	uint8_t piece[TRAIN_TILES][TRAIN_TRACKS];
} TrainCourse;

/* The course from the exit of the run's layer at `depth`, for run_train_tier's `tier` */
void train_course(TrainCourse *c, uint32_t seed, int depth, int tier);
/* ... as the ride reads it (BN6_COURSE_*), into `out`, at least
 * TRAIN_BYTES; its length */
int train_script(const TrainCourse *c, uint8_t *out);

/* The ride as a driver sees it: the pixels gone (24.8), the engine's
 * track, whether it takes a key, the frames its charge still lacks, and
 * the Mettaur that is nearest ahead or beside it */
typedef struct {
	uint32_t way;
	int speed;          /* pixels a frame, 8.8 */
	int track, lacks;
	bool deaf;
	bool met;           /* there is one: */
	int met_x;          /* ... its pixels from the engine, */
	int met_on, met_to; /* ... its track, the one it hops to next, */
	int met_in;         /* ... and the frames until it does */
} TrainView;
enum { TRAIN_KEY_UP = 1, TRAIN_KEY_DOWN = 2, TRAIN_KEY_HOLD = 4 };
/* The keys of a driver who knows the course (train_course_way) and leaves
 * nobody behind, for the autopilot and the tests: TRAIN_KEY_* */
int train_drive(const TrainCourse *c, const int8_t way[TRAIN_TILES], const TrainView *v);
/* The track to be on at each tile, the engine's nose counted from its
 * reach on: past every boulder and to every passenger, a change of
 * tracks only where two whole tiles leave time for it, wherever in them.
 * False where the course has no such way. */
bool train_course_way(const TrainCourse *c, int8_t way[TRAIN_TILES]);

#endif
