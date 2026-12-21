/* Match and signature frames of a saved movie. */
#ifndef CW_CLIP_CARD_H
#define CW_CLIP_CARD_H

#include "clip_video.h"
#include "emu.h"
#include "foes.h"

enum { CLIP_INTRO = 66, CLIP_OUTRO = 48, CLIP_CARDS = CLIP_INTRO + CLIP_OUTRO };

typedef struct { int x0, y0, x1, y1; } ClipArea;
typedef struct {
	ClipArea area[MAX_FOES + 1];
	uint32_t pixels[EMU_W * EMU_H];
	uint8_t mask[EMU_W * EMU_H];
} ClipShot;

typedef struct {
	int names, foes;
	struct { char name[32]; int count; } foe[MAX_FOES];
	int x[MAX_FOES + 1], y[MAX_FOES + 1];  /* starting panel centres, player first */
	int tries;
	ClipShot *shot;
} ClipMatch;

void clip_match_read(ClipMatch *m, int phase);
bool clip_card_write(ClipVideo *v, uint32_t *pixels, const ClipMatch *m, unsigned frame);
void clip_watermark(uint32_t *pixels);

#endif
