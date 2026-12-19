/* The 3DS's 3D depth on the game's picture (docs/engine/stereo.md): with
 * Options' 3D depth on and the 3D slider up, what of each frame on a net
 * layer, in town or in battle is flat (src/gfx/stereo.h) is read as the
 * frame ends, and the 3DS's present draws each eye's rows from it
 * (present_3ds.h). Anywhere, CYBERWORLD_STEREO_SHOT=FRAME:PATH saves
 * that frame's two eyes side by side (left, then right) as a look at the
 * depth on a system without a 3D screen. */
#ifndef CW_STEREO_SCENE_H
#define CW_STEREO_SCENE_H

#include <stdbool.h>
#include <stdint.h>

/* Select the depth mask for the picture about to reach the canvas. */
void stereo_scene_frame(const uint32_t *picture);
/* Before the frame, leave the storm out of the picture that will tilt. */
void stereo_scene_weather(void);
/* The dev menu's open test, which holds the 3D off the held picture: the
 * core registers it at start (main.c), the emu layer never includes dev. */
void stereo_scene_devtools_query(bool (*open)(void));
/* A 3D shot's picture, run by capture.c once the frame is drawn, then NULL. */
extern void (*stereo_shot_drawn)(void);
#ifdef __3DS__
/* Where the frame drawn is in 3D, the standing sprites' pixels (one
 * mark per battle body, NULL where not in 3D), and the moving
 * background's BG index (3 on a net layer, 1 in a battle, -1 none): the
 * 3DS's picture carries each pixel's part in its alpha by them */
const uint8_t *stereo_scene_sprites(void);
int stereo_scene_sky(void);
/* Whether the frame uses battle perspective. */
bool stereo_scene_battle(void);
void stereo_scene_battle_floor(const uint32_t *px, const uint32_t *tags);
#endif

#endif
