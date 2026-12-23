/* house_tape.h. */
#include "house_tape.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "emu.h"
#include "save_blob.h"

#define TAPE_FILE "house-tape.sav"
#define TAPE_MAGIC 0x31505443u   /* "CTP1" */

enum { MOST = 240, EACH = 12 };                                              /* pictures in all, and of a slide */
enum { ACROSS = 5, LEFT = (EMU_W - HOUSE_TV_W * ACROSS) / 2 };               /* the picture's pixels to one of the set's; what is over its chat box, the middle of it */

typedef struct {
	uint16_t n, pad;
	uint16_t px[MOST][HOUSE_TV_H * HOUSE_TV_W];
} Tape;

static Tape *tape;                                  /* being recorded, or played */
static bool recording;
static int at, before;                              /* the picture it plays next; how many the kept one has */
static enum { UNKNOWN, KEPT, NONE } kept;

static void drop(void) {
	free(tape);
	tape = NULL;
	at = 0;
}

static bool load(void) {
	tape = malloc(sizeof *tape);
	if (tape && save_read_blob_upto(TAPE_FILE, TAPE_MAGIC, tape, sizeof *tape) && tape->n && tape->n <= MOST) return true;
	drop();
	return false;
}

/* ---- recorded ---- */

void house_tape_begin(void) {
	drop();
	before = load() ? tape->n : 0;
	if (!tape) tape = malloc(sizeof *tape);
	recording = tape != NULL;
	if (tape) tape->n = tape->pad = 0;
}

void house_tape_take(const uint32_t *video, int t) {
	if (!recording || t % HOUSE_TAPE_HOLD || t >= EACH * HOUSE_TAPE_HOLD || tape->n == MOST) return;
	uint16_t *out = tape->px[tape->n++];
	for (int y = 0; y < HOUSE_TV_H; ++y)
		for (int x = 0; x < HOUSE_TV_W; ++x) {
			const uint32_t *p = video + y * ACROSS * EMU_W + LEFT + x * ACROSS;
			unsigned r = 0, g = 0, b = 0;
			for (int i = 0; i < ACROSS * ACROSS; ++i) {
				uint32_t c = p[i / ACROSS * EMU_W + i % ACROSS];
				r += c & 0xFF;
				g += c >> 8 & 0xFF;
				b += c >> 16 & 0xFF;
			}
			enum { STEP = ACROSS * ACROSS * 8 };
			*out++ = (uint16_t)(r / STEP | g / STEP << 5 | b / STEP << 10);
		}
}

void house_tape_end(void) {
	if (!recording) return;
	recording = false;
	if (tape->n > before && save_write_blob(TAPE_FILE, TAPE_MAGIC, tape, offsetof(Tape, px) + tape->n * sizeof tape->px[0])) kept = KEPT;
	drop();
}

/* ---- played ---- */

bool house_tape_kept(void) {
	if (kept == UNKNOWN) {
		char path[600];
		save_path(path, sizeof path, TAPE_FILE);
		FILE *f = fopen(path, "rb");
		kept = f ? KEPT : NONE;
		if (f) fclose(f);
	}
	return kept == KEPT;
}

const uint16_t *house_tape_next(void) {
	if (recording) return NULL;
	if (!tape && !load()) {
		kept = NONE;
		return NULL;
	}
	const uint16_t *picture = tape->px[at];
	at = (at + 1) % tape->n;
	return picture;
}

void house_tape_stop(void) { if (!recording) drop(); }
