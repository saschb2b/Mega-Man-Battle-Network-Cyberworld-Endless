/* One resident's local clock. The walk owns its feet and the interactions. */
#ifndef CW_DEN_MOTION_H
#define CW_DEN_MOTION_H

#include "gfx.h"

typedef struct DenPose DenPose;
typedef struct {
	Anim body, part;
	const DenPose *pose;
	int ai, clock, stride, hold, lift, rush;
	bool travelling, sleeping;
} DenMotion;

enum { DEN_ROAM, DEN_COME, DEN_FOLLOW, DEN_FETCH, DEN_FAN };
enum { DEN_QUIET, DEN_NOTICE, DEN_DELIGHT, DEN_DEMO };

void den_motion_begin(DenMotion *m, int ai);
bool den_stationary(int ai);
int den_stride(DenMotion *m, int pace);
void den_motion_frame(DenMotion *m, bool nap, int reaction);
void den_motion_draw(const DenMotion *m, int x, int y, bool left, int pal);
/* ... how its sprites are drawn (gfx.h's FX_) */
int den_motion_fx(const DenMotion *m);

#endif
