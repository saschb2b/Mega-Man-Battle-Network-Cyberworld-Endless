/* The face in BN6's chat box where the other MegaMan speaks, and where
 * whoever has his words does (director_echo.h): inked in the core's picture,
 * on every map alike. */
#include "director_echo.h"

#include <math.h>

#include "emu.h"

/* Source is the game's own animated face in the completed chat box,
 * before LCD correction. Keep the high byte (the core's layer flags).
 * The faint dark rows distinguish the signal even without colour. */
static uint32_t signal_ink(uint32_t c, bool line, bool dark) {
	unsigned r = c & 255, g = (c >> 8) & 255, b = (c >> 16) & 255;
	unsigned light = (r + 2 * g + b) / 4;
	r = (2 * r + light) / 4;
	g = 32 + (g + light) * 7 / 16;
	b = 64 + (b + 3 * light) * 3 / 16;
	if (dark) { r = 28 + (3 * r + light) / 5; g = g * 5 / 8; }
	if (line) { r = r * 7 / 8; g = g * 7 / 8; b = b * 7 / 8; }
	return (c & 0xFF000000u) | r | g << 8 | b << 16;
}

/* The face in the chat box, its first pixel in the picture. The frame
 * opens from the middle. NULL until the one-pixel margin above and below
 * the face is there, so no colour lands on the map. Colours are compared
 * alone: the layer mGBA notes in a pixel's top byte goes by the map under
 * the box where BN6 blends a light over that, and changed as it scrolled,
 * so his face came and went there. */
enum { BOX_FACE_X = 5, BOX_FACE_Y = 104, BOX_FACE_W = 40, BOX_FACE_H = 48 };
static PictureInk *box_face(PictureInk *pixels) {
	PictureInk *face = pixels + BOX_FACE_Y * EMU_W + BOX_FACE_X;
	int paper = picture_rgb555(face[-EMU_W]);
	bool margin = paper == picture_rgb555(face[BOX_FACE_H * EMU_W]) && paper == picture_rgb555(face[-1]);
	return margin && paper != picture_rgb555(face[-2 * EMU_W]) ? face : NULL;
}

/* It never holds still, and never goes anywhere */
void echo_face_light(PictureInk *pixels, int t) {
	PictureInk *face = box_face(pixels);
	if (!face) return;
	const float turn = 6.2831853f, at = (float)t;
	float cx = BOX_FACE_W / 2.f - .5f + 3 * sinf(at * turn / 190), cy = BOX_FACE_H / 2.f - .5f + 2.5f * sinf(at * turn / 126);
	float lit = .82f + .18f * sinf(at * turn / 128);
	for (int y = 0; y < BOX_FACE_H; ++y) for (int x = 0; x < BOX_FACE_W; ++x) {
		float dx = (float)x - cx, dy = (float)y - cy, off = dx * dx + dy * dy;
		float core = off < 5 ? 1 : 0, soft = lit * (.62f / (1 + off / 16) + .2f / (1 + off / 120));
		float k = core > 0 ? 1 : soft > 1 ? 1 : soft;
		unsigned r = (unsigned)(8 + 247 * k), g = (unsigned)(12 + (core > 0 ? 234 : 200) * k), b = (unsigned)(26 + (core > 0 ? 180 : 70) * k);
		PictureInk *p = &face[y * EMU_W + x];
		*p = picture_ink((picture_colour(*p) & 0xFF000000u) | r | g << 8 | b << 16);
	}
}

void echo_face_ink(PictureInk *pixels, bool dark, bool torn) {
	PictureInk *face = box_face(pixels);
	if (!face) return;
	int paper = picture_rgb555(face[-EMU_W]);
	for (int y = 0; y < BOX_FACE_H; ++y) {
		PictureInk *row = face + y * EMU_W;
		for (int x = 0; x < BOX_FACE_W; ++x) {
			if (picture_rgb555(row[x]) == paper) continue;
			uint32_t c = signal_ink(picture_colour(row[x]), y % 4 == 3, dark);
			/* The same torn gold diagonal as the stone, out of his eyes. */
			if (torn && x + y == 56 && (y & 7) != 0) c = (c & 0xFF000000u) | 0x52C4FFu;
			row[x] = picture_ink(c);
		}
	}
}
