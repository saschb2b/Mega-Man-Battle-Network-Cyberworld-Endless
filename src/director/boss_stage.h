/* The guardian's arena. Its clock belongs to boss.c. The drawing
 * reads the last frame set here, never the running core. */
#ifndef CW_BOSS_STAGE_H
#define CW_BOSS_STAGE_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "foes.h"
#include "guardian_objs.h"

enum {
	ARENA_OFF, ARENA_SEAL, ARENA_TITLE, ARENA_AFTER, ARENA_FALL, ARENA_DROP, ARENA_OPEN
};

enum {
	SEAL_SILENCE = 40, SEAL_DATA = 24, SEAL_HANDOFF = 24, SEAL_OPEN = 36, SEAL_END = 84,
};

/* Start one of BN4's story battles at its venue with its own theme.
 * Tournament number as on its bracket, or -1 for Duo. */
void boss_stage_bn4_fight(Encounter *e, int tournament);

/* His entrance, until he is in place and the title begins. */
bool boss_stage_enter(int t, bool there);
/* One pulse around Nebula Grey's flame. Age and half-length in frames,
 * peak the opacity of each step at the edge. */
void boss_stage_shadow(int age, int half, int peak);
void boss_stage_frame(int phase, int t);
void boss_stage_draw(int chat_top, int bar);
void boss_stage_gate(bool shut);
void boss_stage_describe(FILE *f);

/* The guardian whose place the core took. Uses the same stage, door
 * checkpoint, battle and crystal as the area's usual guardian. */
enum { AMBUSH_LAND = 144, AMBUSH_RELEASE = 90 };
void ambush_reset(void);
int ambush_resume(int navi);
bool ambush_wait(void);
bool ambush_active(void);
bool ambush_dark(void);
bool ambush_face(void);
bool ambush_corrupt(void);
int ambush_hp(int scheduled);
bool ambush_enter(int t, bool there);
bool ambush_speak(bool final);
void ambush_stage(int phase, int t);
void ambush_describe(FILE *f);
void ambush_picture(uint32_t *pixels);
void ambush_draw(int chat_top, int bar);
void ambush_title(int depth);
const char *ambush_words(bool final, const char *host);

/* Whoever came up (boss_caller.c; docs/game/unknown-caller.md, The last
 * fight), on the layer they stand on: the same stage again, its guardian's
 * body and battle, and nobody in it. Told at the layer's making whether that
 * is this one; the words over the body before the battle, begun; the light
 * left after it, all it does and says (true once it has gone on); and
 * MegaMan deleted by it. `caller_lean`: how far the camera goes from the
 * guardian's place towards MegaMan's, `apart` from it. */
void caller_begin(const GuardianStage *g);
bool caller_speak(void);
bool caller_farewell(void);
void caller_lost(void);
int caller_lean(int apart);
void caller_stage(int phase, int t);
void caller_describe(FILE *f);
void caller_picture(uint32_t *pixels);
/* Whether the voice has the small light for a face by now */
bool caller_face(void);

#endif
