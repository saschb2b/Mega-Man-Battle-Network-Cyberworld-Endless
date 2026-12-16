/* The 3DS's 3D screen (docs/engine/stereo.md): the frame's parts at depths
 * of their own. The moving background (BG3 on a net layer, BG1 in a battle,
 * which mGBA's picture tags pixel for pixel) lies far behind, tilted; the map
 * is a floor tilted back between it and the screen, its last row the nearest;
 * what stands on it (the sprites joined into bodies where they touch) stands
 * upright at the depth of the floor at its feet; the HUD stays flat at the
 * screen (the sprites in the HP's corner, in an open chat box's rows,
 * priority 0-1 sprites and the Emotion Window in a battle's top rows, BG0's
 * tiles and a BG3 in front of the map). Nothing comes out of the screen, so
 * the HUD is never behind the world. Each eye's picture is the frame's own,
 * its parts moved apart (by the 3DS's GPU, or stereo_compose). Nothing of the
 * game's is kept. */
#ifndef CW_STEREO_H
#define CW_STEREO_H

#include <stdbool.h>
#include <stdint.h>

#include "gba_layers.h"

#define STEREO_W 240
#define STEREO_H 160
#define STEREO_N (STEREO_W * STEREO_H)
#define STEREO_RECTS 64
#define STEREO_SPANS 8

/* What of the frame is flat: the HUD's sprites' boxes (x1 and y1 past
 * their last), and the frame's 8x8 cells a HUD background has a pixel in */
typedef struct {
	int nrects;
	struct { int16_t x0, y0, x1, y1; } rect[STEREO_RECTS];
	uint8_t cell[STEREO_H / 8][STEREO_W / 8];
	/* a frame two thirds of whose cells or more are the HUD's backgrounds'
	 * (a result screen, a full-screen menu): flat whole; a chat box or a
	 * battle's Custom screen leaves enough of the world to stay in 3D */
	bool whole;
} StereoFlat;

/* ... read from the frame's video memory (OAM, the IO registers and VRAM's
 * backgrounds; v->pal unused). `hud_rows`: the rows whose sprites are the
 * HUD's, as voxel_lift's (an open chat box's from that row down, or,
 * negative, that many from the top). */
void stereo_flat(const GbaVideo *v, int hud_rows, StereoFlat *out);
/* Whether pixel (x, y) lies inside a flat HUD cell or rect */
bool stereo_flat_at(const StereoFlat *f, int x, int y);
/* Whether OAM box `b` belongs to the flat HUD (not a 3D standing body) */
bool stereo_hud_obj(const GbaBox *b, int hud_rows, const StereoFlat *f);

/* A row's spans, left to right: span i from x[i] to x[i + 1] (the last to
 * the frame's edge), flat or the world's; at most STEREO_SPANS (what is
 * past them flat) */
typedef struct {
	uint8_t n;
	int16_t x[STEREO_SPANS];
	uint8_t flat[STEREO_SPANS];
} StereoRow;
void stereo_row(const StereoFlat *f, int y, StereoRow *out);

/* What stands: its pixels (`mask`, 1 a standing sprite's) and its bodies,
 * the boxes of the sprites that showed joined where they touch (x1 and y1
 * past their last), from the sprites' table and their tiles; the HUD's
 * sprites (as stereo_flat's) and pixels covered by `flat` (may be NULL)
 * left out */
#define STEREO_BODIES 48
typedef struct {
	int16_t x0, y0, x1, y1;
	int16_t ground;   /* battle shadow centre, 0 when unknown */
} StereoBox;
typedef struct {
	int n;
	StereoBox box[STEREO_BODIES];
	uint8_t mark[STEREO_BODIES];   /* battle owner in the pixel mask, independent of depth */
} StereoBodies;
void stereo_sprites(const GbaVideo *v, int hud_rows, const StereoFlat *flat, uint8_t *mask, StereoBodies *out);
/* Battle-only information for the compositor. A plate shares its
 * body's projection and has a separate mark so it can draw last. */
#define STEREO_PLATES 8
#define STEREO_PLATE_BIT 0x40
typedef struct {
	StereoBox box;
	uint8_t mark;
} StereoPlate;
typedef struct {
	uint8_t owner[GBA_OBJS];    /* each standing object's body, 0 for other objects */
	StereoPlate plate[STEREO_PLATES];
	int plates;
	bool banner;
} StereoObjects;

/* Both stereo_flat and (when !flat->whole) stereo_sprites in one OAM
 * scan. A non-NULL objects selects battle rules. Each body lifts only
 * its marks, even where its box surrounds another whole body. */
void stereo_analyze(const GbaVideo *v, int hud_rows, StereoFlat *flat, uint8_t *mask, StereoBodies *bodies, StereoObjects *objects);

/* The town's snow, a sparse foreground on BG3. Keep only the visible
 * tiles (96 nonempty in the whole 32x32 map) and their screen positions. */
#define STEREO_FLAKES 96
#define STEREO_SNOW_TILES 3
typedef struct {
	int16_t x, y;
	uint8_t tile;
} StereoFlake;
typedef struct {
	StereoFlake flake[STEREO_FLAKES];
	int tiles;
	uint8_t pixels[STEREO_SNOW_TILES][64];
	uint32_t colour[16];
} StereoSnow;
int stereo_snow_read(const GbaVideo *v, StereoSnow *snow);
void stereo_snow_over(const StereoSnow *snow, int n, const StereoFlat *flat, int scale, uint32_t *eye);

/* For the field, STEREO_SPRITE covers everyone standing. In battle,
 * STEREO_SPRITE and up identify individual bodies. */
enum { STEREO_MAP, STEREO_SKY, STEREO_BANNER, STEREO_HUD, STEREO_SPRITE };

/* Whether a pixel of mGBA's picture belongs to the moving background `bg`
 * (3 for BG3 on a net layer, 1 for BG1 in a battle, -1 none) or the
 * untouched backdrop behind it (0xFC; bits 0-1 are blend targets) */
static inline bool stereo_sky_tag(uint32_t c, int bg) {
	uint32_t f = c >> 24;
	return bg >= 0 && (f & 0x08u) && ((int)(f >> 4 & 3u) == bg || (f & 0xFCu) == 0xFCu);
}

/* How far up the frame a row lies, from 0 (its last row) to 1 (its first) */
float stereo_depth(int row);
/* The depths, from 0 (at the screen) to 1 (the deepest): the moving
 * background's and the map's at a row, each tilted back by its rows, the
 * background behind the map at every row, and a body's (the map's at its
 * feet) */
float stereo_sky_depth(int row);
float stereo_map_depth(int row);
float stereo_body_depth(const StereoBox *b);
/* ... and how far an eye (-1 the left, +1 the right) sees what lies at a
 * depth moved, `sep` the two eyes' parting at the deepest */
float stereo_shift(int eye, float sep, float depth);

/* One eye's picture (240x160 at `scale`, nearest) of the frame, drawn as
 * the 3DS's GPU draws it: the background at its rows' depth (where `sky`),
 * the map at its rows' (the gap a part leaves filled from beside it), each
 * body at its own, the flat spans unmoved. For a look at the depth on a
 * system without a 3D screen (CYBERWORLD_STEREO_SHOT) and the tests. */
typedef struct {
	const uint32_t *picture;   /* the frame's colours, its rows STEREO_W apart */
	const uint8_t *part;       /* each pixel's part (STEREO_MAP, ...) */
	const StereoFlat *flat;
	const StereoBodies *bodies;
	bool sky;                  /* the background behind (a layer's, a battle's) */
} StereoPicture;
void stereo_compose(const StereoPicture *p, int eye, float sep, int scale, uint32_t *out);

#endif
