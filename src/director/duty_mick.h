/* Mick's Navi and the ones who hide (docs/game/friend-duties/not-looking.md).
 * One pool of light on the floor of a dark corner. Right on somebody they
 * run, still and close beside them they come out by themselves. The rules
 * are in duty_mick_room.c, the twelve ways to hide in duty_mick_ways.c,
 * the picture in duty_mick_draw.c and duty_mick_props.c, the words in
 * duty_mick_words.c. duty_mick.c is the job around them. */
#ifndef CW_DUTY_MICK_H
#define CW_DUTY_MICK_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

enum { MICK_ROWS = 3, MICK_SPOTS = 9, MICK_MOST = 4, MICK_WANTED = 3, MICK_SEATS = 6 };
/* Positions and speeds are in 256ths of a pixel, distances in pixels
 * across. A step up the screen counts for one and a half, as the floor
 * lies flat. */
enum { MICK_PX = 256 };
/* From the pool's middle: on somebody, near enough to come out to, and as
 * far as anybody minds. The rim is drawn at MICK_POOL */
enum { MICK_ON = 20, MICK_POOL = 28, MICK_NEAR = 50, MICK_FAR = 84 };
enum { MICK_NERVE = 1000, MICK_PEEK = 330, MICK_LOOK = 560, MICK_TOE = 800 };   /* what they dare, up to coming out */
enum { MICK_LENGTH = 3142 };   /* a song and a half, 24 bars of it */

/* How somebody hides: tonight's lost Navi by their number in
 * patrol_lines.c, or like anybody */
enum { WAY_SIGN, WAY_ASLEEP, WAY_PRESENT, WAY_MAP, WAY_GONE, WAY_SEAT, WAY_PHOTO, WAY_MORE, WAY_BROTHERS, WAY_SINGER, WAY_HEEL, WAY_GUIDE,
	WAY_SHY, MICK_WAYS };
enum { SHY_HIDING, SHY_RUNNING, SHY_COMING, SHY_SAFE, SHY_LEAVING, SHY_SEATED };
/* What gives somebody away in the dark */
enum { CLUE_NONE, CLUE_EYES, CLUE_TOE, CLUE_SNEEZE, CLUE_WOBBLE, CLUE_CALL };

/* Who says what (duty_mick_words.c). One at a time. */
enum { SAY_NOTHING, SAY_EEK, SAY_FOUND, SAY_CALL, SAY_SAFE, SAY_ROAR, SAY_LAUGH, SAY_NOT_AT, SAY_HOLD, SAY_SLOWLY, SAY_LOW, SAY_ALL };

typedef struct { int16_t x, y; } MickPoint;

typedef struct {
	int way, colour, spot, side;        /* `side` the way they step out: -1 left, 1 right */
	int doing, age;                     /* SHY_*, and frames of it */
	int x, y, step, face;               /* their feet, how far they have walked, and BN6's facing 0-7 */
	int nerve, lit, wince;              /* what they dare, frames with the light on them, and their eyes shut tight */
	int clue, left, wait, shown;        /* CLUE_*, its frames left, and until the next one; how many so far */
	int ran, count, timer;              /* how often they fled, and their way's own count and clock */
	int seat, prize;                    /* once they are out */
	int leg, legs;
	MickPoint to[12];
} MickShy;

typedef struct {
	uint32_t seed, dice;
	int tick, over;                     /* frames since the light went on, and since the end */
	int x, y, vx, vy, speed;            /* the light */
	int still, closest;                 /* frames without moving it, and who is nearest to it */
	int people, wanted, out, homes;     /* those hiding, how many of them count, how many are out; brought home earlier */
	int flash, shake, lights;           /* a camera's flash, a roar, and the corner lit at last */
	int say, who, said;                 /* SAY_*, who says it (-1 Mick) and since when */
	unsigned told;                      /* what has been said once and is enough */
	bool moved, along;                  /* the pad was touched; MegaMan hides too (his reply in the first story) */
	struct { MickPoint at; int thing; } spot[MICK_SPOTS];
	MickPoint sign;
	MickShy shy[MICK_MOST];
} MickRoom;

const MickRoom *mick_room(void);
void mick_room_deal(uint32_t seed, int way, bool along, int homes);
void mick_room_play(uint32_t keys);
/* The way it ends once every one is out or the light is: how long ago */
bool mick_room_over(void);
void mick_room_describe(FILE *f);

/* ---- what the rules share (duty_mick_room.c, duty_mick_ways.c) ---- */

int mick_away(int x, int y);                       /* from the light's middle, pixels across */
int mick_gap(const MickShy *s);                    /* ... to where somebody hides */
int mick_dice(int n);                              /* the corner's own dice, 0 to n - 1 */
void mick_say(int what, int who);
void mick_run(MickShy *s, bool scared);            /* to another place */
void mick_come(MickShy *s);                        /* out, for good */
bool mick_caught(MickShy *s, int d);               /* the light has been on them long enough to be seen */
void mick_dare(MickShy *s, int d, int most);       /* braver while it is close and still, `most` of 256 as fast */
void mick_clues(MickShy *s, int d, unsigned kinds);
void mick_walk(MickShy *s, int speed);             /* a frame along their way: `legs` run out when they are there */
void mick_route(MickShy *s, int row, int to, MickPoint end);
int mick_row(const MickShy *s);
void mick_way_begin(MickShy *s);
void mick_way_hide(MickShy *s);

#endif
