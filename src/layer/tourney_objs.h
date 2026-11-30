/* Who and what stands at a tournament on a layer (tourney_objs.c;
 * docs/game/tournament.md): its Mr.Prog, the Navi who came to watch, BN4's
 * hologram projector and the next opponent's hologram over it, for the
 * layer's install (layer_objs.c). An object's `param` says which. */
#ifndef CW_TOURNEY_OBJS_H
#define CW_TOURNEY_OBJS_H

#include <stdbool.h>
#include <stdint.h>

#include "text.h"

enum {
	TOURNEY_PROG,       /* the Mr.Prog who runs it: his talk the director's cue for his terms and the question */
	TOURNEY_FAN,        /* a Navi who came to watch, with a line */
	TOURNEY_FAN2,
	TOURNEY_PROJECTOR,  /* BN4's hologram projector, its venue's by the tournament's rank: checked, the director's cue for BN4's bracket */
	TOURNEY_HOLOGRAM,   /* the first round's Navi in cyan over it, no one to talk to */
};

/* Stander `param` of the layer's tournament: his sprite into *cat and
 * *sprite where it is not the talkers' own, his talk's script into
 * *script where it needs no flag (a watcher's), and the animation he
 * stands in into *anim: facing the ring's way in. Whether his talk is a
 * choice the director acts on (the Mr.Prog's, the projector's), its script
 * then tourney_objs_talk's; false too where he cannot stand (the projector
 * without BN4's sprite). */
bool tourney_objs_stand(TextArchive *t, int param, int *cat, int *sprite, int *script, int *anim);
/* ... a choice's talk in `t`, `flag` the director's cue. */
int tourney_objs_talk(TextArchive *t, int param, int flag);
/* The hologram's actor over the projector standing at world (x, y, z): its
 * NPC script, 0 where it cannot be (no projector, no sprite of his). */
uint32_t tourney_objs_hologram(int x, int y, int z);
/* The projector and the hologram set anew by the run's record: once a
 * CONTINUE's state is back, as the layer was made before it. */
void tourney_objs_dress(void);

#endif
