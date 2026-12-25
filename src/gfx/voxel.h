/* Voxel mode (docs/engine/voxel.md): the net's picture rebuilt as columns
 * under a camera and a sun. The map's art (gba_world.h, more of it than
 * the frame holds) and the frame's sprites are sorted by what they show (a
 * floor's top, a slab's side, a sprite standing on it, the sky behind) and
 * given their place in the world from the layer's own floor; each pixel is
 * then a face of a column, lit (cast shadows, shaded sides) and drawn
 * through a camera that can lean lower than BN6's, at the screen's own
 * scale, with a soft sky, light blooming off the bright panels and what
 * is far from MegaMan out of focus. Numbers only: the colours are the
 * frame's, nothing of the game's is kept. Off by default (settings.ini's
 * voxel). */
#ifndef CW_VOXEL_H
#define CW_VOXEL_H

#include <stdbool.h>
#include <stdint.h>

#include "gba_layers.h"

#define VOX_W 240
#define VOX_H 160
#define VOX_N (VOX_W * VOX_H)
/* BN6's HP, in the frame's corner: no part of the world */
#define VOX_HP_RIGHT  48
#define VOX_HP_BOTTOM 24

/* The world's window on the frame's lattice (column x, row y, the frame's
 * own pixel (0, 0) at its (VOX_LEFT, VOX_UP)): the frame and what lies
 * about it, which a lower camera brings in */
#define VOX_LEFT   96
#define VOX_UP     144
#define VOX_DOWN   64
#define VOX_WW     (VOX_W + 2 * VOX_LEFT)
#define VOX_WH     (VOX_H + VOX_UP + VOX_DOWN)
#define VOX_WN     (VOX_WW * VOX_WH)

/* What a pixel of the map shows */
typedef enum { VOX_SKY, VOX_TOP, VOX_WALL } VoxKind;

/* The floor over the lattice by ground row gy, the row a point of the
 * world shows in were it at height 0 (one h high shows h rows above its
 * ground row): each level's panels, over the window and a margin about it */
#define VOX_MARGIN  48
#define VOX_GW      (VOX_WW + 2 * VOX_MARGIN)
#define VOX_GH      (VOX_WH + 4 * VOX_MARGIN)
#define VOX_LEVELS  2
typedef struct {
	uint8_t floor[VOX_GW * VOX_GH];   /* bit L: level L has floor at window (x, gy) + VOX_MARGIN */
	uint8_t ramp[VOX_GW * VOX_GH];    /* a stair there: its height in rows, plus 1 (0 none) */
	int z[VOX_LEVELS];                /* each level's height in rows */
	bool ramps;                       /* whether any stair is among them (none: the ramps not looked at) */
} VoxGround;

/* (x, gy) in the frame's own coordinates */
static inline unsigned vox_floor(const VoxGround *g, int x, int gy) {
	x += VOX_LEFT + VOX_MARGIN;
	gy += VOX_UP + VOX_MARGIN;
	return x < 0 || gy < 0 || x >= VOX_GW || gy >= VOX_GH ? 0u : g->floor[gy * VOX_GW + x];
}

static inline int vox_ramp(const VoxGround *g, int x, int gy) {
	x += VOX_LEFT + VOX_MARGIN;
	gy += VOX_UP + VOX_MARGIN;
	return x < 0 || gy < 0 || x >= VOX_GW || gy >= VOX_GH ? 0 : g->ramp[gy * VOX_GW + x];
}

/* The sprites' lattice: the frame, and the rows past its upper and lower
 * edge (gba_layers.h) that a lower camera shows some of. Where its pixel
 * (x, y) is, in the frame's coordinates: */
#define VOX_ROWS   (GBA_OVER + VOX_H + GBA_BELOW)
#define VOX_SN     (VOX_W * VOX_ROWS)
static inline int vox_sprite(int x, int y) { return (y + GBA_OVER) * VOX_W + x; }

/* A sprite as it stands: its pixels' box in the frame's coordinates, the
 * ground row of its feet and the floor's height there */
#define VOX_BODIES 48
typedef struct { int x0, y0, x1, y1, gy, z; } VoxBody;

/* The part of the window the camera shows, its columns x0 to x1 and rows
 * y0 to y1 (x1, y1 past the last): the rest is neither read nor drawn.
 * Unset (x1 0), the whole window. */
typedef struct { int x0, y0, x1, y1; } VoxSpan;

typedef struct {
	VoxSpan span;
	/* the window: the map's colour (0 none) and the sky's behind it, each
	 * map pixel's kind and ground row (a top's own, a side's the edge it
	 * hangs from) */
	uint32_t map[VOX_WN], sky[VOX_WN];
	uint8_t kind[VOX_WN];
	int16_t gy[VOX_WN];
	/* the sprites' colours (0 none) and each one's body (0 none), and 1
	 * where the frame has the HUD (the canvas keeps it) */
	uint32_t sprite[VOX_SN];
	uint8_t body[VOX_SN], hud[VOX_N];
	VoxBody bodies[VOX_BODIES + 1];
	int nbodies;
	int16_t fill[VOX_SN * 2];   /* (the lift's own: a body's pixels still to look about) */
} VoxScene;

/* The scene's span, the whole window where it has none */
static inline VoxSpan vox_span(const VoxScene *s) {
	return s->span.x1 > s->span.x0 && s->span.y1 > s->span.y0 ? s->span : (VoxSpan){ 0, 0, VOX_WW, VOX_WH };
}

/* `scene`'s map sorted and placed over `ground`, and the frame's sprites
 * taken from `frame` (its colours as shown) by `layers` (gba_layers.h),
 * those past its edge from `past` (NULL: a camera that shows none).
 * `hud_rows`: the rows whose sprites are the HUD's, from that row down (a
 * chat box open: 96) or, negative, that many from the top (a battle); 0
 * none. A sprite on BG0 is the HUD's wherever it is. */
void voxel_lift(const GbaLayers *layers, const GbaPast *past, int hud_rows, const uint32_t *frame, const VoxGround *ground, VoxScene *scene);

/* What the sun and the lens are set to */
typedef struct {
	float sun_x, sun_g, sun_h;   /* a step toward the sun: columns left, ground rows nearer, rows up */
	float ambient;               /* a shadow's light, of 1 */
	float wall;                  /* a side's light */
	float bloom;                 /* how much the bright panels glow */
	float focus;                 /* how fast what is nearer or farther than MegaMan blurs (0 none) */
	float sky;                   /* the sky's light */
	float bevel;                 /* each voxel's edges, lit and shaded */
	int debug;                   /* 1: the kinds as flat colours */
	uint32_t veil;               /* what a fade of BN6's to white has over every colour of the scene, 0x00BBGGRR: what black shows as (0
	                              * none). The light and the lens are for what lies under it: at the fade's end the picture is white alone */
} VoxLook;
VoxLook voxel_look_default(void);

/* The scene under the sun: each map pixel's and each sprite pixel's
 * colour as lit (0xFFBBGGRR, 0 none), VOX_WN and VOX_SN of them. */
void voxel_light(const VoxScene *scene, const VoxGround *ground, const VoxLook *look, uint32_t *map, uint32_t *sprite);

/* The camera: BN6's looks down at 30 degrees, a ground row a row of the
 * screen. `pitch` its angle here (lower: the floor's rows closer, what
 * stands taller), `zoom` its scale, `depth` how much what is near grows
 * over what is far (0: none, as BN6); the point (x, gy, h) of the lattice
 * stays where BN6 shows it. */
typedef struct { float pitch, zoom, depth; float x, gy, h; } VoxCamera;

/* The part of the window `cam` shows of a world whose map stands from
 * `under` rows under its ground (the sides hanging from an edge) to `over`
 * over it (the raised floor), and the frame's own 240x160 always */
VoxSpan voxel_span(const VoxCamera *cam, int under, int over);

/* The picture's last passes run over bands of its rows: `run` calls
 * `band(from, to, ctx)` for bands that together are rows 0 to `rows`, on
 * as many threads as it likes (NULL: one band, here). */
typedef void (*VoxBand)(int from, int to, void *ctx);
void voxel_bands(void (*run)(VoxBand band, int rows, void *ctx));
/* ... `band` over rows 0 to `rows` by it */
void voxel_in_bands(VoxBand band, int rows, void *ctx);

/* The lit scene through `cam` at `scale` (1-8) into `out`, VOX_W * scale
 * wide and VOX_H * scale high, 0xFFBBGGRR. False where it has no memory. */
bool voxel_draw(const VoxScene *scene, const uint32_t *map, const uint32_t *sprite, const VoxLook *look, const VoxCamera *cam, int scale, uint32_t *out);

#endif
