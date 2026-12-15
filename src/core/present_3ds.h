/* The 3DS's present (issue #9, 3ds/): the game draws its canvas into
 * memory the GPU reads, and the GPU puts it on the top screen, whole,
 * filling the screen's height, or stretched over the whole of it. Empty on every other target. */
#ifndef PRESENT_3DS_H
#define PRESENT_3DS_H

#include <stdbool.h>

#include <SDL.h>

/* After SDL's video starts: a surface of w x h (at most 256 x 256, ARGB8888)
 * for the software renderer to draw into, or NULL when the GPU did not start. */
SDL_Surface *present3ds_init(int w, int h);
/* The canvas's own ARGB8888 pixels (w x h, stride w * 4), which the software
 * renderer draws directly into; NULL before init or after exit. */
uint32_t *present3ds_canvas(void);
/* The surface's picture on the top screen: at 1x in the middle, or at the
 * screen's height (1.5x) with its pixels mixed at their edges, `stretch`ed
 * over its width too (display.h); with `sync`, at the screen's next
 * refresh, the frame paced by it. */
void present3ds_frame(bool fill, bool stretch, bool sync);
void present3ds_exit(void);
/* The bottom screen's picture (issue #9): SECOND_W x SECOND_H pixels,
 * RGBA8888, `pitch` bytes a row, in memory the GPU reads; NULL where it has
 * none. present3ds_bottom_show(true) puts it on the screen at the next
 * frame, false leaves the screen black. */
void *present3ds_bottom(int *pitch);
void present3ds_bottom_show(bool on);

/* The 3D screen (docs/engine/stereo.md), with Options' 3D depth on: each
 * eye's picture is the canvas's own, its parts told apart by the canvas's
 * alpha (0 the moving background, 0x80 the map, 0xFF what stands) and
 * drawn by the GPU at their depths: the background sheared from
 * `sky_first` at the first row to `sky_last` at the last (where
 * `sky_on`), the map from `map_first` to `map_last`, each body (its box on the canvas, x1 and y1 past
 * its last) by its own, the flat spans unmoved, a row's span i from x[i]
 * to x[i + 1] (the last to the canvas's edge). The shifts are the right
 * eye's, in the canvas's pixels (the left's the other way). */
#define PRESENT3DS_SPANS 8
#define PRESENT3DS_BODIES 48
#define PRESENT3DS_FLAKES 96
typedef struct {
	uint8_t n;
	int16_t x[PRESENT3DS_SPANS];
	uint8_t flat[PRESENT3DS_SPANS];
} Present3dsRow;
/* A run of consecutive rows sharing identical flat spans, precomputed once
 * when the HUD changes rather than scanning 160 rows with memcmp per pass */
typedef struct {
	uint8_t y, rows;
	Present3dsRow row;
} Present3dsBand;
typedef struct {
	Present3dsBand band[160];
	int nbands;
	float map_first, map_last, sky_first, sky_last;
	bool sky_on;
	/* Town weather occupies one strip of the unused battle floor. */
	int flakes;
	int16_t flake[PRESENT3DS_FLAKES][3];  /* screen x, y, strip x */
	int nbodies;
	int16_t box[PRESENT3DS_BODIES][4];
	float box_shift[PRESENT3DS_BODIES];
	/* battle perspective mode (docs/engine/stereo.md): when `battle_on`,
	 * BG1 is drawn from bg_tex, the 6x3 floor from rows 160+ of tex with
	 * perspective homography `persp`, bodies at projected dst/scale/shift,
	 * priority-0 banners flat, then flat HUD bands */
	bool battle_on, bg_dirty;
	int16_t y_top, y_bot, y_lip;
	float persp, floor_far;
	uint16_t bg_hofs, bg_vofs;
	uint8_t bg_fade, bg_evy;
	float box_dst_x[PRESENT3DS_BODIES], box_dst_y[PRESENT3DS_BODIES], box_scale[PRESENT3DS_BODIES];
	uint8_t box_parity[PRESENT3DS_BODIES];
	int nbanners;
	int16_t banner[PRESENT3DS_BODIES][4];
	bool patch_on;
	int16_t patch_w, patch_h;
	float patch_dst_x, patch_dst_y, patch_scale, patch_shift;
} Present3dsStereo;
/* A battle in 3D marks its canvas otherwise: alpha 0 an even row's body (or
 * a banner), 0x80 nothing to lift, PRESENT3DS_BATTLE_BODY an odd row's body
 * (or any body beside a banner); a pixel of any other alpha is one the
 * engine drew over the game (a duel's times, the Real-Op HUD: issue #1124),
 * which no layer of the battle's draws, and its 8x8 cell is drawn flat.
 * Short of 0xFF, so a pixel drawn over a body is told by its alpha too. */
#define PRESENT3DS_BATTLE_BODY 0xF0u
/* What says each frame's spans, false where the frame is to be flat in both eyes */
void present3ds_stereo_from(bool (*make)(Present3dsStereo *out));
/* The 3D slider, 0 to 1 (0 where the screen is not in 3D: Options' 3D depth off) */
float present3ds_slider(void);
/* Battle perspective floor strip in rows 160..255 of the current linear
 * upload buffer (stride 256, RGBA8888), or NULL when not initialised */
uint32_t *present3ds_floor_buf(int *stride);
/* Battle perspective 256x256 RGB565 moving-background buffer (in linear
 * memory, copied into a VRAM texture when dirty), or NULL on allocation failure */
uint16_t *present3ds_bg_buf(void);

#endif
