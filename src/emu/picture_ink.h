/* A pixel of the picture the engine draws into (emu.h's emu_picture_inks).
 * On mGBA it is emu_video's own, R in the low byte and the layer's mark in
 * the top one. On gpSP, the PSP's core, it is the GBA's own five bits a
 * channel, opaque: what the PSP's screen takes as it is. The whole picture
 * made 32 bits wide for a drawing, and narrow again for the screen, took
 * 3.6 ms of its 16.7 a frame (docs/engine/emulation/psp-and-ds.md). */
#ifndef CW_PICTURE_INK_H
#define CW_PICTURE_INK_H

#include <stdint.h>

#ifdef CW_GPSP
typedef uint16_t PictureInk;

static inline PictureInk picture_ink(uint32_t c) {
	return (PictureInk)(0x8000u | (c >> 3 & 0x1Fu) | (c >> 6 & 0x3E0u) | (c >> 9 & 0x7C00u));
}

/* ... and back, as emu_video has it: the top bits again below */
static inline uint32_t picture_colour(PictureInk k) {
	uint32_t c = (k & 0x1Fu) | (k & 0x3E0u) << 3 | (k & 0x7C00u) << 6;
	return 0xFF000000u | c << 3 | (c >> 2 & 0x070707u);
}

/* A pixel of the core's own frame (emu_video_inks) as the picture takes it,
 * and its colour alone, five bits a channel */
static inline PictureInk picture_own(PictureInk k) { return k | 0x8000u; }
static inline int picture_rgb555(PictureInk k) { return k & 0x7FFF; }
/* What was drawn in memory (gfx_draw_into: red in the top byte) over the
 * core's pixel `under`, whose layer it keeps where the core names one */
static inline PictureInk picture_painted(uint32_t c, PictureInk under) {
	(void)under;
	return (PictureInk)(0x8000u | c >> 27 | (c >> 14 & 0x3E0) | (c >> 1 & 0x7C00));
}
#else
typedef uint32_t PictureInk;

static inline PictureInk picture_ink(uint32_t c) { return c; }
static inline uint32_t picture_colour(PictureInk k) { return k; }
static inline PictureInk picture_own(PictureInk k) { return k; }
static inline int picture_rgb555(PictureInk k) { return (int)((k >> 3 & 0x1F) | (k >> 6 & 0x3E0) | (k >> 9 & 0x7C00)); }
static inline PictureInk picture_painted(uint32_t c, PictureInk under) { return (under & 0xFF000000u) | c >> 24 | (c >> 8 & 0xFF00) | (c & 0xFF00) << 8; }
#endif

#endif
