#include "voxel_ours.h"

#include <stdlib.h>

#include "platform.h"

static struct {
	VoxActor *stood;   /* (made at the first lit frame: 300 KB no system pays for that leaves it off) */
	int n;
	uint64_t live;     /* P.frame + 1 of the last frame whose picture is lit */
	bool made;
} O;

void voxel_ours_open(bool made) {
	if (!O.stood) O.stood = calloc(VOX_ACTORS, sizeof *O.stood);
	O.live = P.frame + 1;
	O.made = made;
	if (made) O.n = 0;
}

bool voxel_ours_stands(const VoxelFigure *who, SDL_Point feet) {
	if (!O.stood || O.live != P.frame + 1) return false;
	if (!O.made || O.n >= VOX_ACTORS) return true;
	VoxActor *a = &O.stood[O.n];
	SDL_Rect box = sprite_shape(who->s, who->anim, who->frame, who->flip, who->fx, VOX_SHAPE, a->shape);
	a->feet_x = feet.x - P.core_x;
	a->feet_y = feet.y - P.core_y;
	a->x = a->feet_x + box.x;
	a->y = a->feet_y - who->hop + box.y;
	a->w = box.w;
	a->h = box.h;
	a->blob = who->blob;
	a->there = (float)gfx_obj_alpha / 255.0f;
	O.n += box.w > 0;
	return true;
}

int voxel_ours(const VoxActor **who, int columns, int rows) {
	for (int n = 0; n < O.n; ++n) {
		VoxActor *a = &O.stood[n];
		a->x += columns;
		a->feet_x += columns;
		a->y += rows;
		a->feet_y += rows;
	}
	*who = O.stood;
	return O.n;
}
