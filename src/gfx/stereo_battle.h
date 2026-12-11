/* Battle floor perspective tilt (docs/engine/stereo.md): in a BN6 battle
 * the 6x3 panels sit on BG2 (rows 72..142 top surface, 143..148 vertical
 * front lip) over the moving 256x256 cyber-background on BG1. With the 3D
 * slider up, the floor tilts back into the screen in real 3D perspective
 * (converging toward the center while the front lip stays vertical at the
 * screen), clean BG1 scrolls seamlessly behind it and through broken-panel
 * holes, and standing bodies project upright onto their feet's row on the
 * tilted stage with zero ghosting on the floor. */
#ifndef CW_STEREO_BATTLE_H
#define CW_STEREO_BATTLE_H

#include <stdbool.h>
#include <stdint.h>

#include "stereo.h"

/* Default BN6 6x3 battlefield rows when BG2VOFS == 0: top of back row,
 * hinge between front row top and vertical front lip, bottom of front lip */
#define STEREO_BATTLE_TOP        72
#define STEREO_BATTLE_BOT        143
#define STEREO_BATTLE_LIP        149
#define STEREO_BATTLE_FLOOR_MAX  78   /* rows 160..237 of the 256x256 3DS texture */
#define STEREO_BATTLE_PATCH_Y    238  /* rows 238..255: top-HUD-occluded standing sprite patch */
#define STEREO_BATTLE_PATCH_H    18
#define STEREO_BATTLE_BG_SIDE    256

/* Perspective strength (back row narrows to 1 / (1 + k) = 82% at max slider)
 * and depth profile (0 at front edge, 0.65 at back edge; BG1 sky 0.78..1.00) */
#define STEREO_BATTLE_PERSP      0.22f
#define STEREO_BATTLE_FLOOR_FAR  0.65f
#define STEREO_BATTLE_SKY_NEAR   0.78f
#define STEREO_BATTLE_SKY_FAR    1.00f

/* A battle frame's geometry and BG1 state */
typedef struct {
	bool on;
	int16_t y_top, y_bot, y_lip;   /* screen rows of floor top, front hinge, lip bottom */
	uint16_t bg_hofs, bg_vofs;     /* BG1 scroll (0..255) */
	uint8_t bg_fade, bg_evy;       /* BLDCNT fade on BG1: 0 none, 2 white, 3 black; BLDY 0..16 */
	StereoBodies banners;          /* priority-0 battle overlay banners (BATTLE START!, etc.) */
	bool patch_on;                 /* true when a top-HUD-occluded standing sprite slice was decoded */
	StereoBox patch_box;           /* source screen rect [x0,y0..x1,y1) of that slice (y1-y0 <= 18) */
} StereoBattle;

/* Inspect a battle frame's video registers: true when the standard 6x3 BG2
 * floor over a 256x256 BG1 sky is active (and not scrolled off-screen). */
bool stereo_battle_read(const GbaVideo *v, StereoBattle *out);

/* Clean 256x256 BG1 background decoded from VRAM + BG palette into rgb565
 * (for 3DS GPU_RGB565 texture) and/or abgr (0xAABBGGRR, for host compose),
 * only when the content hash changes: returns true when decoded. */
typedef struct {
	uint32_t *hash;
	uint16_t *rgb565;   /* optional (256x256, R5G6B5) */
	uint32_t *abgr;     /* optional (256x256, 0xFFBBGGRR) */
} StereoBg1Dst;
bool stereo_battle_bg1(const GbaVideo *v, const StereoBg1Dst *dst);

/* Phase 1 (in emu_after_frame, while VRAM/PAL are idle): decode BG2 floor
 * pixels only where standing/banner sprites cover rows y_top..y_lip-1 into
 * `under` (240 x (y_lip - y_top), ABGR8888, 0 for transparent holes). */
void stereo_battle_under(const GbaVideo *v, const StereoBattle *b, const uint8_t *sprite_mask, uint32_t *under);

/* Phase 2 (during picture draw, no VRAM reads): assemble the clean floor strip
 * (240 x (y_lip - y_top)): keeps the live composited frame where no sprite
 * covers the panels (preserving lying shadows and blended panel effects), sets
 * alpha 0 on BG1 sky/holes, and substitutes `under` where sprites stood so no
 * sprite ghost stays on the tilted floor. */
enum { STEREO_FMT_ABGR8888, STEREO_FMT_RGBA8888 };
typedef struct {
	const uint32_t *picture;     /* live frame in 0xXXBBGGRR (LCD-corrected) */
	const uint32_t *tags;        /* mGBA tagged pixels (emu_video) */
	const uint8_t *sprite_mask;  /* stereo_analyze's mask (0 none, 1 body, 2 banner) */
	const uint32_t *under;       /* stereo_battle_under's BG2 pixels */
	const uint32_t *patch;       /* optional stereo_battle_patch's ABGR8888 slice */
	uint32_t *out;               /* destination rows (at least y_lip - y_top rows) */
	uint32_t *patch_out;         /* optional destination rows for `patch` (same stride/fmt) */
	int out_stride;              /* pixels per row in `out` */
	int out_fmt;                 /* STEREO_FMT_ABGR8888 or STEREO_FMT_RGBA8888 */
} StereoFloorSrc;
void stereo_battle_floor(const StereoBattle *b, const StereoFloorSrc *src);

/* Reconstruct standing sprite pixels occluded by the top HUD (y < 36, e.g.,
 * MegaMan's chip stack behind the Emotion Window on the top-left tile) into
 * `patch_abgr` (STEREO_W x STEREO_BATTLE_PATCH_H, packed at row 0..ph-1, col
 * 0..pw-1, 0 transparent). Sets b->patch_on and b->patch_box when non-empty. */
void stereo_battle_patch(const GbaVideo *v, const StereoFlat *flat, const StereoBodies *bodies, int hud_rows, StereoBattle *b, uint32_t *patch_abgr);

/* A standing body projected upright onto its feet's row on the tilted 3D
 * battlefield: drawn from box [x0,y0..x1,y1) to (dst_x + eye * shift, dst_y)
 * at scale `scale`. */
typedef struct {
	int16_t x0, y0, x1, y1;
	float dst_x, dst_y, scale, shift;
	uint8_t parity;
} StereoBodyPlace;
StereoBodyPlace stereo_battle_project(const StereoBodies *in, const StereoBox *box, const StereoBattle *b, float k, float sep);
void stereo_battle_bodies(const StereoBodies *in, const StereoBattle *b, float k, float sep, StereoBodyPlace *out, int *out_n);

/* Sky depth in battle perspective mode (from STEREO_BATTLE_SKY_NEAR at row 159
 * to STEREO_BATTLE_SKY_FAR at row 0) */
float stereo_battle_sky_depth(int row);

/* Software compositor for battle perspective mode (CYBERWORLD_STEREO_SHOT and
 * unit tests), matching the 3DS GPU pass-for-pass. */
typedef struct {
	const StereoPicture *base;
	const StereoBattle *battle;
	const uint32_t *bg1;     /* 256x256 ABGR8888 clean BG1 */
	const uint32_t *floor;   /* 240 x (y_lip - y_top) ABGR8888 clean floor (alpha 0xFF panel, 0 hole) */
	const uint32_t *patch;   /* optional STEREO_W x STEREO_BATTLE_PATCH_H occluded sprite patch */
	float persp;             /* perspective strength k (STEREO_BATTLE_PERSP * slider) */
} StereoBattlePicture;
void stereo_battle_compose(const StereoBattlePicture *p, int eye, float sep, int scale, uint32_t *out);

#endif
