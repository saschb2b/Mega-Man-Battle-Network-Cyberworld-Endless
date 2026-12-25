/* The display's settings (Options' Display section, settings.ini): how
 * the picture is scaled (screen = auto, whole, fill or stretch), the
 * window or the whole screen (fullscreen, the desktops), smooth motion
 * (smooth_motion) and the GBA's screen (colour_correction,
 * interframe_blending, lcd3x: issue #265), each where the system has it.
 * A change applies at once and is kept in settings.ini; the browser
 * player's menu is told (its Smooth motion button), as it tells the game. */
#ifndef CW_DISPLAY_H
#define CW_DISPLAY_H

#include <stdbool.h>

/* (the GBA's screen: mGBA's two on the core's picture, lcd3x's grid,
 * which the platform draws over the screen) */
#include "lcd_frame.h"
#include "lcd_grid.h"

/* settings.ini's screen. Auto: whole scales, filling where one leaves the
 * picture a quarter smaller or more; whole: the largest whole scale; fill:
 * the largest that fits, its shape kept; stretch: the whole screen, the
 * picture out of its 3:2 shape (the player's choice alone, never a
 * default: AGENTS.md's whole-scale rule) */
typedef enum { SCALE_AUTO, SCALE_WHOLE, SCALE_FILL, SCALE_STRETCH, SCALE_COUNT } DisplayScale;

DisplayScale display_scale(void);
/* ... as it comes (Options' START puts it back: auto, the 3DS's fill) */
DisplayScale display_scale_default(void);
/* settings.ini's word read as a scale (integer for whole too; anything
 * else auto) */
DisplayScale display_scale_read(const char *word);
/* settings.ini's display lines as the start reads them (screen,
 * smooth_motion, the GBA's screen's): true where `key` was one */
bool display_setting(const char *key, const char *val);
/* A command line's --colour-correction off|gba|vba|nds|psp,
 * --interframe-blending off|simple|smart|lcd_ghosting|lcd_ghosting_fast or
 * --lcd3x on|off: set, over settings.ini's line; true where `flag` was one */
bool display_arg(const char *flag, const char *val);

/* What this system offers: the scale (all but the browser's page, which
 * sizes the picture itself), the window (the desktops) and smooth motion
 * (all but the 3DS, whose screen keeps the GBA's pace) */
bool display_has_scale(void);
bool display_has_window(void);
bool display_has_smooth(void);
/* ... and lcd3x (all but the 3DS, whose picture its own GPU shows) */
bool display_has_lcd3x(void);

/* Voxel mode (docs/engine/voxel.md; settings.ini's voxel, --voxel on|off|debug
 * over it): off as it comes, and not on the 3DS or the Vita, too slow for
 * it. Its camera (--voxel-pitch DEGREES, BN6's 30; --voxel-zoom; --voxel-depth) */
enum { DISPLAY_VOXEL_OFF, DISPLAY_VOXEL_ON, DISPLAY_VOXEL_DEBUG };
int display_voxel(void);
bool display_has_voxel(void);
float display_voxel_pitch(void);
float display_voxel_zoom(void);
float display_voxel_depth(void);
/* A film's take (--film on|hud, the trailers' alone: docs/devtools/headless-shot.md):
 * the capture's pictures are the screen's instead of the canvas's, depth
 * lighting at the screen's own scale however long a frame takes ... */
bool display_film(void);
/* ... and, but for `hud`, bare: the world with none of the HUD over it, a
 * story scene without START's prompt, a dream without its name under it */
bool display_film_bare(void);
/* The 3DS's 3D depth (docs/engine/stereo.md): the same line of Options'
 * Display, settings.ini's depth_3d, on as it comes (the
 * owner's call, 2026-11-14); the 3D slider sets how deep the world goes.
 * The 3DS's alone. */
bool display_has_stereo(void);
bool display_stereo(void);
/* The line's own default: on where it is the 3DS's 3D depth, off for depth lighting */
bool display_depth_default(void);
/* ... and its key in settings.ini: depth_3d on the 3DS, depth_lighting elsewhere */
const char *display_depth_key(void);
/* ... either set and kept in settings.ini (Options' Display) */
void display_voxel_keep(bool on);

/* The scale `dir` (+1 or -1) from the one in use, in the order this
 * system offers them (the 3DS's auto is its fill: it has no auto of its own) */
DisplayScale display_scale_next(int dir);
/* Set at once (--screen, over settings.ini) */
void display_scale_use(DisplayScale s);
/* ... and kept in settings.ini */
void display_scale_keep(DisplayScale s);
void display_fullscreen_keep(bool on);
/* ... `tell_page`: the browser player's Smooth motion button follows */
void display_smooth_keep(bool on, bool tell_page);
/* The GBA's screen's, set and kept (docs/engine/lcd.md): the colour and
 * the blending `dir` from the one in use, in LcdColour's and mGBA's order */
LcdColour display_colour_next(int dir);
void display_colour_keep(LcdColour c);
LcdBlend display_blend_next(int dir);
void display_blend_keep(LcdBlend b);
void display_lcd3x_keep(bool on);

/* settings.ini's fullscreen in the data folder, for the window the start
 * opens: 1 on, 0 off, -1 none kept */
int display_fullscreen_kept(const char *data_dir);

#endif
