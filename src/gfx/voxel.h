/* Depth lighting (docs/engine/voxel.md; "voxel mode" its first name): the
 * frame under a sun. BN6's picture stays where it is, pixel for pixel. The
 * map's art (gba_world.h) and the frame's sprites are told apart, placed on
 * the layer's own floor, and each pixel lit by where it is: who stands casts
 * a shadow of their own shape, a platform's underside falls away from the
 * light, an outline toward the sun catches it, what shines lights the floor
 * about it, and the sky behind lies out of focus. Numbers only: the colours
 * are the frame's, nothing of the game's is kept. Off by default
 * (settings.ini's depth_lighting). */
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

/* The map's window: the frame (its pixel (0, 0) at (VOX_LEFT, VOX_UP)) and
 * a little about it, so that a platform's edge is known before it shows */
#define VOX_LEFT   8
#define VOX_UP     8
#define VOX_DOWN   16
#define VOX_WW     (VOX_W + 2 * VOX_LEFT)
#define VOX_WH     (VOX_H + VOX_UP + VOX_DOWN)
#define VOX_WN     (VOX_WW * VOX_WH)
static inline int vox_at(int x, int y) { return (y + VOX_UP) * VOX_WW + x + VOX_LEFT; }

/* The floor by ground row gy, the row a point of the world shows in were it
 * at height 0 (one h high shows h rows above its ground row): each level's
 * panels, about the frame as far as a shadow comes from and a raised floor
 * reaches */
#define VOX_GL      48
#define VOX_GU      32
#define VOX_GD      96
#define VOX_GW      (VOX_W + 2 * VOX_GL)
#define VOX_GH      (VOX_H + VOX_GU + VOX_GD)
#define VOX_LEVELS  2
typedef struct {
	uint8_t floor[VOX_GW * VOX_GH];   /* bit L: level L has floor at (x + VOX_GL, gy + VOX_GU) */
	uint8_t ramp[VOX_GW * VOX_GH];    /* a stair there: its height in rows, plus 1 (0 none) */
	int z[VOX_LEVELS];                /* each level's height in rows */
	bool ramps;                       /* whether any stair is among them (none: the ramps not looked at) */
	bool known;                       /* false: no floor of ours, the whole map lies flat at height 0 */
} VoxGround;

/* (x, gy) in the frame's own coordinates */
static inline unsigned vox_floor(const VoxGround *g, int x, int gy) {
	x += VOX_GL;
	gy += VOX_GU;
	return x < 0 || gy < 0 || x >= VOX_GW || gy >= VOX_GH ? 0u : g->floor[gy * VOX_GW + x];
}

static inline int vox_ramp(const VoxGround *g, int x, int gy) {
	x += VOX_GL;
	gy += VOX_GU;
	return x < 0 || gy < 0 || x >= VOX_GW || gy >= VOX_GH ? 0 : g->ramp[gy * VOX_GW + x];
}

/* The sprites' lattice: the frame, and what BN6 keeps of them past its left,
 * upper and lower edge (gba_layers.h), whose shadows fall into it. Where its
 * pixel (x, y) is, in the frame's coordinates: */
#define VOX_SW     GBA_WIDE_W
#define VOX_SH     GBA_WIDE_H
#define VOX_SN     GBA_WIDE
static inline int vox_sprite(int x, int y) { return gba_wide(x, y); }

/* Somebody as they stand: their pixels' box in the frame's coordinates, how
 * many they are, the hidden ones too, and how many show, their palette bank
 * plus 1, the ground row they stand at, the floor's height there, whether
 * the map's front layer goes over them, whether BN6 lays a blob of their own
 * under them, how much they shine (voxel_glow.c; 0 not, 1 they are a light)
 * and how much of them is there (1 all: who comes out of nothing has a
 * shadow as faint as they are). Every loose piece is one: who warps goes to
 * forty stripes. */
#define VOX_BODIES 160
typedef struct { int x0, y0, x1, y1, n, shown, bank, gy, z; bool back, stands; float shine, there; } VoxBody;

/* Somebody the engine draws over the lit picture itself, GutsMan in a battle
 * or the patrol on a layer: the light has their shadow alone. Their shape, 1
 * where they have a pixel, its first at the frame's (x, y), where their feet
 * stand, how wide BN6's blob would be under them (-1: they are one, the
 * shadow a battle draws under a giant), and how much of them is there. */
#define VOX_ACTORS 12
#define VOX_SHAPE  160
typedef struct { int x, y, w, h, feet_x, feet_y, blob; float there; uint8_t shape[VOX_SHAPE * VOX_SHAPE]; } VoxActor;

typedef struct {
	/* the window: the map's colour (0 none: the sky shows) and the sky's behind
	 * it, each map pixel's ground row, and how many rows it hangs under a raised
	 * floor's edge (0: it lies) */
	uint32_t map[VOX_WN], sky[VOX_WN];
	int16_t gy[VOX_WN];
	uint8_t side[VOX_WN];
	/* the sprites' lattice: their colours (0 none), each one's palette bank
	 * plus 1 (0 none: a blended one, shown as it is) and body, and those of
	 * whoever is behind it, or behind the map's front layer; a pad's colours */
	uint32_t sprite[VOX_SN], pad[VOX_SN];
	uint8_t bank[VOX_SN], body[VOX_SN], bank2[VOX_SN], body2[VOX_SN];
	/* 1 where the frame has the HUD (the canvas keeps it), where BN6 lays its
	 * blob under who stands, and where the map's front layer is */
	uint8_t hud[VOX_N], blob[VOX_N], front[VOX_N];
	VoxBody bodies[VOX_BODIES + 1];
	int nbodies;
	bool pads;                  /* whether any pad is in the lattice */
	int cam_x, cam_y;           /* VoxFrame's, and these two */
	bool battle, first;
	int16_t fill[VOX_SN * 2];   /* (the lift's own: a body's pixels still to look about) */
} VoxScene;

/* A frame as the lift takes it apart */
typedef struct {
	const GbaLayers *layers;
	const GbaPast *past;     /* the sprites past its edge (NULL: none known) */
	const uint32_t *shown;   /* its colours as shown */
	int hud_rows;            /* the rows whose sprites are the HUD's, from that row down (a chat box open: 96) or, negative,
	                          * that many from the top (a battle); 0 none. A sprite on BG0 is the HUD's wherever it is */
	int cam_x, cam_y;        /* the camera's place, in columns and rows from anywhere: the light on the floor stays there while the picture moves */
	bool battle;             /* a battle's: the sprites of its fixed palettes are marks (an HP, a chip's icon), no bodies */
	bool first;              /* none was drawn right before it: what shone in the last one is forgotten */
	const VoxActor *actors;  /* those of ours who stand on it */
	int nactors;
} VoxFrame;

/* `scene`'s map (its `map` and `sky` read already) placed over `ground`, and
 * the frame's sprites on it */
void voxel_lift(const VoxFrame *frame, const VoxGround *ground, VoxScene *scene);
/* Whether the sprite of OAM's entry `n` is the HUD's */
bool voxel_hud_obj(const VoxFrame *frame, int n);

/* The frame as a film's take without the HUD wants it: who stands under a
 * sign of it is whole. `layers` (the frame's) are read again without the
 * HUD's sprites, and the frame's colours are its own but for those it
 * covered, which show theirs by `lut`: what each of the 32768 colours of
 * `video`'s palettes shows as. The next call's take the place of them. */
void voxel_bare(VoxFrame *frame, GbaLayers *layers, const GbaVideo *video, const uint32_t *lut);

/* What the sun is set to */
typedef struct {
	float sun_x, sun_g;      /* where a row of height throws its shadow: columns to the right, ground rows nearer */
	float reach;             /* the height whose shadow has faded to nothing, in rows */
	float sun[3], shade[3];  /* the light in the sun and out of it, of 1 (red, green, blue) */
	float contact;           /* how much darker the floor is where BN6 lays its blob */
	float under[3];          /* ... and the lowest row of a platform's side that faces left, the front and right */
	float edge;              /* how much lighter an edge is that the sun meets */
	float rim;               /* how much lighter a body is along its outline toward the sun */
	float key, warm;         /* how much lighter, and how much warmer, the picture's corner at the sun is than its middle */
	float lamp, glow;        /* what shines: its light on what is about it, and the glow over it */
	float sky;               /* the sky's light */
	bool sharp;              /* the sky in focus */
	bool debug;              /* what each pixel was taken for, in flat colours */
	uint32_t veil;           /* what a fade of BN6's to white has over every colour of the scene, 0x00BBGGRR: what black shows as (0
	                          * none). The light is for what lies under it: at the fade's end the picture is white alone */
	uint32_t white;          /* what white shows as, 0x00BBGGRR: a field and a sky next to it all over are under a flash of their own */
} VoxLook;
VoxLook voxel_look_default(void);

/* The frame under the light, 0xFFBBGGRR: the world (0 where the sky shows),
 * the sky behind it, and the glow over both, 0x00BBGGRR (`skies`, `glows`:
 * whether there is any) */
typedef struct {
	uint32_t lit[VOX_N], sky[VOX_N], glow[VOX_N];
	bool skies, glows;
} VoxPicture;
/* False where there is no memory for it */
bool voxel_light(VoxScene *scene, const VoxGround *ground, const VoxLook *look, VoxPicture *out);

/* The light's parts. What each pixel of the frame loses of the sun, 0 to 1,
 * to who stands and to the raised floor (voxel_shadow.c): */
bool voxel_shadows(const VoxScene *scene, const VoxGround *ground, const VoxLook *look, float lost[VOX_N]);
/* ... what of the sprites shines (voxel_glow.c): the glow of it into `out`,
 * and each body's share; NULL where nothing does */
typedef struct VoxLamps VoxLamps;
const VoxLamps *voxel_lamps(VoxScene *scene, const VoxLook *look, VoxPicture *out);
/* ... and its light on the ground's (x, gy), of 1 (red, green, blue) */
void voxel_lamp_at(const VoxLamps *lamps, float x, float gy, float rgb[3]);

/* The passes run over bands of their rows: `run` calls `band(from, to,
 * ctx)` for bands that together are rows 0 to `rows`, on as many threads as
 * it likes (NULL: one band, here). */
typedef void (*VoxBand)(int from, int to, void *ctx);
void voxel_bands(void (*run)(VoxBand band, int rows, void *ctx));
/* ... `band` over rows 0 to `rows` by it */
void voxel_in_bands(VoxBand band, int rows, void *ctx);

/* The picture at `scale` (1-8) into `out`, VOX_W * scale wide and VOX_H *
 * scale high: the world's pixels whole, the sky and the glow smooth */
void voxel_draw(const VoxPicture *picture, int scale, uint32_t *out);
/* ... and the frame's pixel `at` alone, the glow over it (0 the sky's) */
uint32_t voxel_pixel(const VoxPicture *picture, int at);

#endif
