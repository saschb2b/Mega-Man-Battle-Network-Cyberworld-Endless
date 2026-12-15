/* The guardian's arena. Its clock belongs to boss.c. The drawing
 * reads the last frame set here, never the running core. */
#ifndef CW_BOSS_STAGE_H
#define CW_BOSS_STAGE_H

#include <stdbool.h>
#include <stdio.h>

enum {
	ARENA_OFF, ARENA_SEAL, ARENA_TITLE, ARENA_AFTER, ARENA_FALL, ARENA_DROP, ARENA_OPEN
};

enum {
	SEAL_SILENCE = 40, SEAL_DATA = 24, SEAL_HANDOFF = 24, SEAL_OPEN = 36, SEAL_END = 84,
};

/* His entrance, until he is in place and the title begins. */
bool boss_stage_enter(int t, bool there);
/* One pulse around Nebula Grey's flame. Age and half-length in frames,
 * peak the opacity of each step at the edge. */
void boss_stage_shadow(int age, int half, int peak);
void boss_stage_frame(int phase, int t);
void boss_stage_draw(int chat_top, int bar);
void boss_stage_gate(bool shut);
void boss_stage_describe(FILE *f);

#endif
