/* Chaud's scorebook, shared by personal runs (docs/game/rival.md).
 * Save IDs. Older records have the score but no last result. */
#ifndef CW_DUEL_RECORD_H
#define CW_DUEL_RECORD_H

#include <stdint.h>

enum {
	DUEL_UNKNOWN, DUEL_FASTER, DUEL_CLEAN, DUEL_SLOW, DUEL_TIED, DUEL_HIT,
	DUEL_RAN, DUEL_DELETED, DUEL_VICTORY, DUEL_STOPPED, DUEL_WITHDREW
};

typedef struct {
	uint32_t mine, his;  /* frames, only for a race run to the finish */
	uint8_t result, pad[3];
} DuelFinish;

typedef struct {
	int wins, losses;
	DuelFinish last;
} DuelRecord;

DuelRecord duel_record(void);
void duel_clock(char out[16], uint32_t frames);
const char *duel_next(int wins);

#endif
