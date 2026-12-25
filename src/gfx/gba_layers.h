/* Which of the GBA's layers shows at each pixel of a frame, read from its
 * video memory as the frame ends: the four backgrounds (mode 0's tile
 * maps) and the sprites (OAM), by their priorities. mGBA's own picture
 * keeps a pixel's layer only where nothing blends (BN6's glass panels
 * do), so voxel mode (voxel.h) asks here. Its scroll and controls are the
 * frame's last: a game that changes them down the screen is not followed,
 * nor are windows and mosaic. */
#ifndef CW_GBA_LAYERS_H
#define CW_GBA_LAYERS_H

#include <stdbool.h>
#include <stdint.h>

#define GBA_LAYER_OBJ   4
#define GBA_LAYER_NONE  5
#define GBA_OBJS        128

typedef struct {
	const uint8_t *vram;   /* 0x06000000, 0x18000 bytes */
	const uint8_t *oam;    /* 0x07000000, 0x400 */
	const uint8_t *io;     /* 0x04000000, 0x60 */
	const uint8_t *pal;    /* 0x05000000, 0x400 (NULL: no colours asked for) */
	const uint8_t *laid;   /* GBA_OBJS: 1 for a sprite that lies on the floor though its entry does not say so (NULL: none; floor_sprites.h) */
} GbaVideo;

typedef struct {
	uint8_t top[240 * 160];     /* the layer on top: a background's number, GBA_LAYER_OBJ or GBA_LAYER_NONE */
	uint8_t under[240 * 160];   /* the background on top of the others, sprites aside (or GBA_LAYER_NONE) */
	uint8_t obj[240 * 160];     /* the sprite on top of the others, its OAM entry + 1 (0 none), whatever covers it */
	uint8_t hud[240 * 160];     /* 1 where a background of the HUD lies under the sprites: BG0, or BG3 in front (gba_bg3_front) */
	uint8_t sheer[240 * 160];   /* 1 where that sprite is a blended one (a shadow, a light) */
	uint8_t prio[240 * 160];    /* that sprite's priority */
	/* the sprites that lie on the floor under everyone, those of the last
	 * priority (3), those said to (GbaVideo's `laid`: the pads) and the blobs
	 * under who stands (one colour, wider than high): the colour of the first of them at each pixel, 0xFFBBGGRR (0 none), whatever stands on it; they are no
	 * part of `top` and `obj` */
	uint32_t lying[240 * 160];
	/* each sprite's box on the screen (w 0: not shown) */
	int16_t x[GBA_OBJS], y[GBA_OBJS];
	uint8_t w[GBA_OBJS], h[GBA_OBJS];
} GbaLayers;

/* The rows past the screen's upper and lower edge that a camera lower than
 * BN6's brings in: GBA_OVER over it, GBA_BELOW under it. BN6 keeps a piece
 * of somebody in OAM while its y is -32 to 192 (measured on five layers). */
#define GBA_OVER   24
#define GBA_BELOW  64
#define GBA_PAST   (GBA_OVER + GBA_BELOW)
/* ... the screen's row that their row `r` is */
static inline int gba_past_row(int r) { return r < GBA_OVER ? r - GBA_OVER : r - GBA_OVER + 160; }
typedef struct {
	uint8_t obj[240 * GBA_PAST];      /* the sprite that stands there, its OAM entry + 1 (0 none) */
	uint32_t stand[240 * GBA_PAST];   /* ... its colour, 0xFFBBGGRR */
	uint32_t lying[240 * GBA_PAST];   /* the colour of one that lies on the floor (0 none) */
} GbaPast;

/* Whether BG3 stands in front of the map's two backgrounds (BG1, BG2) by
 * its priority: a window of the HUD then (a battle's Custom screen), not
 * the sky behind the world (a net map's) */
bool gba_bg3_front(const uint8_t *io);

/* A sprite's box on the screen as OAM sets it (w 0: not shown) */
typedef struct { int16_t x, y; uint8_t w, h, prio; } GbaBox;
/* ... each of the 128, their pixels unread (v->oam alone read) */
void gba_obj_boxes(const GbaVideo *v, GbaBox box[GBA_OBJS]);
/* A sprite's tight box on the screen over its opaque pixels (clipped to
 * 240x160); false where none show. */
bool gba_obj_tight(const GbaVideo *v, int n, GbaBox *out);
/* Recover the sprite pixels behind selected mask values, front to
 * back into a cleared 240x160 buffer of palette indices. Returns the
 * bounds of the new pixels, clipped to the picture, or a zero width. */
GbaBox gba_obj_covered(const GbaVideo *v, int n, const uint8_t *mask, const bool covered[256], uint8_t *indices);
enum { GBA_OBJ_DRAWN = 1, GBA_OBJ_BLOB };
/* The pixels of the sprites that stand, of those `want` names (non-zero
 * value written into `mask`, by priority then OAM order; 240x160, cleared
 * first), `drew` GBA_OBJ_DRAWN for each that showed any, GBA_OBJ_BLOB
 * for a one-colour shadow, 0 otherwise. One that lies on the floor
 * (priority 3, or a blob) and a blended one (a shadow, a light) are left
 * out; whatever covers them is not asked. Only the entries wanted are read,
 * a pixel at a time. */
void gba_obj_pixels(const GbaVideo *v, const uint8_t want[GBA_OBJS], uint8_t *mask, uint8_t drew[GBA_OBJS]);

/* A net map's paintable pixels, one byte each: 1 floor (BG1 or BG2),
 * 3 sky, GBA_LAYER_OBJ over any sprite (pads and shadows included), 0
 * over BG0. No colour reads or full GbaLayers needed. */
void gba_field_mask(const GbaVideo *v, uint8_t *mask);

/* A pad's sprite drawn about (x, y) on the screen: its entries marked in
 * `laid`. Its pieces are 32x32, on a grid about that place, and the game
 * draws them one after the other, in a palette of their own, after whoever is
 * near it (measured: a layer's ring has two, the gate in Lan's HP six). */
void gba_obj_lay(const uint8_t *oam, int x, int y, uint8_t laid[GBA_OBJS]);

/* The sprites in the rows past the screen's edge: who stands and what lies
 * on the floor, told as gba_layers tells them. Blended ones and those in
 * front of everybody (priority 0 and 1, the HUD's) are left out. */
void gba_obj_past(const GbaVideo *v, GbaPast *out);

/* False in a mode other than 0 (its backgrounds are not tile maps alone). */
bool gba_layers(const GbaVideo *v, GbaLayers *out);
/* ... in two steps: the sprites, then the backgrounds' rows `from` to `to`
 * (each band of rows by itself, on threads if a caller likes) */
bool gba_layers_sprites(const GbaVideo *v, GbaLayers *out);
void gba_layers_rows(const GbaVideo *v, GbaLayers *out, int from, int to);

#endif
