/* A room's light on the core's picture (camp_stage.h's camp_light). A room
 * has few colours, and few lights fall on it at a time, so what a colour
 * comes to in a light is worked out once and found again. */
#include "camp_stage.h"

#include <stdlib.h>
#include <string.h>

#include "chat_box.h"
#include "emu.h"

#ifdef CW_GPSP
/* gpSP names no layer and has five bits a channel, so a pixel is its colour
 * alone. The colours met have a number each, the frame's lights a table each
 * of what those come to: a pixel is two looks into tables, where finding it
 * by its colour and its light took forty instructions. */
enum { COLOURS = 256, LIGHTS = 128, BLOCKS = EMU_W / CAMP_LIT_W };
typedef struct {
	uint8_t number[1 << 15];          /* a colour's, 0 not met yet */
	int numbers;
	bool lit[LIGHTS];                 /* a table that is a light's of this frame, `by` */
	uint32_t by[LIGHTS];
	PictureInk in[LIGHTS][COLOURS];   /* 0 not worked out */
} Tables;
static Tables *T;

/* The table of light `by`, where they are all taken in another's place */
static PictureInk *table_of(uint32_t by) {
	unsigned n = by * 0x85EBCA6Bu >> 25;
	for (int k = 0; k < 8 && T->lit[n] && T->by[n] != by; ++k) n = (n + 1) % LIGHTS;
	if (T->lit[n] && T->by[n] == by) return T->in[n];
	T->lit[n] = true;
	T->by[n] = by;
	return memset(T->in[n], 0, sizeof T->in[n]);
}

/* What colour `c` comes to, met the first time in light `by` this frame.
 * (Apart from the loop that asks: it is seldom, and took its registers.) */
static __attribute__((noinline)) PictureInk met(PictureInk c, PictureInk *in, uint32_t by, int x, int y, CampLook *look) {
	bool here = false;
	PictureInk out = picture_ink(look(picture_colour(c), by, x, y, &here));
	if (here) return out;
	uint8_t *number = &T->number[picture_rgb555(c)];
	if (!*number) {
		if (++T->numbers == COLOURS) {
			/* (a room that fades has new ones each frame: from the start again) */
			memset(T->number, 0, sizeof T->number);
			memset(T->in, 0, sizeof T->in);
			T->numbers = 1;
		}
		*number = (uint8_t)T->numbers;
	}
	return in[*number] = out;
}

static bool by_tables(PictureInk *px, const PictureInk *v, CampLightRow *row_of, CampLook *look) {
	uint32_t row[BLOCKS];
	if (!T && !(T = calloc(1, sizeof *T))) return false;
	const uint8_t *number = T->number;
	memset(T->lit, 0, sizeof T->lit);
	for (int y = 0; y < EMU_H; y += CAMP_LIT_H, px += CAMP_LIT_H * EMU_W, v += CAMP_LIT_H * EMU_W) {
		/* (the chat box's own blocks are not looked at) */
		int l, r, first = BLOCKS, on = BLOCKS;
		if (chat_box_span(y, &l, &r)) first = (l + CAMP_LIT_W - 1) / CAMP_LIT_W + 1, on = r / CAMP_LIT_W - 1;
		row_of(row, y + CAMP_LIT_H / 2);
		for (int b = 0, end; b < BLOCKS; b = end) {
			if (b == first) b = on;
			/* (blocks side by side in one light are gone over as one) */
			const uint32_t by = row[b];
			for (end = b + 1; end < BLOCKS && end != first && row[end] == by;) ++end;
			PictureInk *in = table_of(by);
			for (int j = 0; j < CAMP_LIT_H; ++j) {
				const PictureInk *from = v + j * EMU_W;
				PictureInk *to = px + j * EMU_W;
				for (int x = b * CAMP_LIT_W; x < end * CAMP_LIT_W; ++x) {
					PictureInk c = from[x], out = in[number[picture_rgb555(c)]];
					to[x] = out ? out : met(c, in, by, x, y + j, look);
				}
			}
		}
		for (int j = 0; j < CAMP_LIT_H; ++j) chat_box_keep(px + j * EMU_W, v + j * EMU_W, y + j);
	}
	return true;
}

void camp_light_drop(void) {
	free(T);
	T = NULL;
}
#else
void camp_light_drop(void) {}
#endif

/* Many pixels of one colour lie side by side: what came of the one before
 * holds for the next in the same light. A small handheld also keeps what
 * comes of each colour in each light, for the frame. */
enum { KEEPS = LEAN_COARSE_LIGHT && sizeof(PictureInk) == 4, KEPT_BITS = KEEPS ? 10 : 0 };
static struct { uint32_t c, by; PictureInk out; } kept[1 << KEPT_BITS];

void camp_light(PictureInk *px, const PictureInk *v, CampLightRow *row_of, CampLook *look) {
#ifdef CW_GPSP
	if (by_tables(px, v, row_of, look)) return;
#endif
	uint32_t row[EMU_W];
	memset(kept, 0, sizeof kept);
	for (int y = 0; y < EMU_H; ++y, px += EMU_W, v += EMU_W) {
		PictureInk was = (PictureInk)~v[0], out = 0;
		uint32_t in = 0;
		if (y % CAMP_LIT_H == 0) row_of(row, y + CAMP_LIT_H / 2);
		for (int x = 0; x < EMU_W; ++x) {
			PictureInk c = v[x];
			uint32_t by = row[x / CAMP_LIT_W];
			if (c != was || by != in) {
				uint32_t at = (c * 0x9E3779B1u ^ by * 0x85EBCA6Bu) >> 16 >> (16 - KEPT_BITS);
				bool here = false;
				out = KEEPS && kept[at].c == c && kept[at].by == by ? kept[at].out : picture_ink(look(picture_colour(c), by, x, y, &here));
				was = here ? (PictureInk)~c : c;
				in = by;
				if (KEEPS && !here) { kept[at].c = c; kept[at].by = by; kept[at].out = out; }
			}
			px[x] = out;
		}
		chat_box_keep(px, v, y);
	}
}
