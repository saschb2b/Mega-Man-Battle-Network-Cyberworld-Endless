#ifndef CW_PATROL_CREW_H
#define CW_PATROL_CREW_H

#include <stdbool.h>

enum { GONE, WAITING, PICK_END, EXERCISE, COUNTING, BEND, JOINING, ESCORT, LEAVING, LINKING, ARRIVING,
	ON_DUTY, DUTY_CHAT, SIGN_OFF };
enum { JUNIOR_MET = 1, JUNIOR_GUNNER = 23 }; /* Gregar families, as on the BtlrCard */
enum { HAMMER_HIT = 31, HAMMER_END = 54, TRANSFER_TICKS = 36 };
typedef struct {
	int scene, age, tick, side, sign;
	int gx, gy, wx, wy, z, x, y, px, py;
	int foe, swing, story, who;
	bool tried, won, near, visible, seen, swung, hit;
} Patrol;

const char *patrol_invite(bool again);
const char *patrol_passenger(int story);
const char *patrol_waits(void);
const char *patrol_result(int end, int side);
void patrol_hammer_draw(const Patrol *p);
void patrol_crew_draw(const Patrol *p);

#endif
