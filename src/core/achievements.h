/* Personal achievements, docs/game/meta/achievements.md. A bit can only
 * be set once, even across a checkpoint replay or a switch of run slots. */
#ifndef CW_ACHIEVEMENTS_H
#define CW_ACHIEVEMENTS_H

#include <stdbool.h>
#include <stdint.h>
#include "achievement_view.h"

typedef struct {
	uint32_t earned[2], seen[2], jobs;
	uint32_t pinned;  /* permanent ID plus one, zero for none */
} Achievements;

void achievements_refresh(bool loading);
void achievement_earn(int id);
void achievement_win(int folder);
void achievement_paid(int kind);
bool achievement_filed(int kind);
void achievement_battle(int lost, int frames, int rank, int ground);
void achievement_guardian(int hp, int max_hp, int frames);
const char *achievement_notice(void);

#endif
