/* BN6's camera on a layer: whose it is, and BN6's own again where no one
 * holds it (issue #1016; docs/rom/liberation.md, the camera's row) */
#ifndef CW_DIRECTOR_CAMERA_H
#define CW_DIRECTOR_CAMERA_H

/* The camera's holder, for the state in words: "megaman" (BN6's map
 * follows him, mode 1 on BN6_PLAYER_X), "archive" (the keeper), "rival" (the first greeting), "arena" (the
 * guardian), "board" (a liberation's pan
 * holds it), "still" (mode 0 and no one of ours holding it: the view
 * stuck while he walks), "other" (BN6's own, another mode or place) */
const char *camera_holder(void);

/* Frame a level stage between MegaMan and (x, y). 256 centres on that
 * point, zero gives BN6 back its follow camera. */
void camera_focus(int x, int y, int weight);
/* The picture's middle `u` right of and `v` below where world (0, 0) is
 * in it, in 256ths of a pixel: held till camera_focus' zero */
void camera_place(int u, int v);

/* At a layer's checkpoint (its arrival, the PET's Save), MegaMan free:
 * a camera left still or on another place by a hold that was never let
 * go follows him again, as BN6 sets it on a map */
void camera_settle(void);

#endif
