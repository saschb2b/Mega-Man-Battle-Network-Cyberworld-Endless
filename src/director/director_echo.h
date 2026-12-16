/* The first act after a Nest. A checkpoint keeps the short trace and
 * the player's answer. The seed and ROM pool rebuild the encounters. */
#ifndef CW_DIRECTOR_ECHO_H
#define CW_DIRECTOR_ECHO_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "foes.h"

#define ECHO_STEPS 24
typedef struct { int8_t x, y; uint8_t face; } EchoStep;
typedef struct {
	int32_t depth;
	uint16_t ticks;
	uint8_t signal, count;
	uint8_t met[2], face, reserved;
	EchoStep step[ECHO_STEPS];
} EchoNote;

enum { ECHO_NONE, ECHO_BROKEN, ECHO_ASK, ECHO_LOST, ECHO_FRONT, ECHO_GROUND };
enum { ECHO_HIDDEN, ECHO_TRACE, ECHO_CLOSE, ECHO_TOGETHER, ECHO_STOP, ECHO_STEP, ECHO_CORE };

enum { ECHO_QUIET, ECHO_REPLAY, ECHO_LIVE };

void echo_begin(void);
void echo_encounter(Encounter *e);
void echo_battle_end(bool won);
void echo_update(void);
bool echo_pending(void);
bool echo_core(void);
bool echo_copied_face(void);
int echo_signature(void);
void echo_describe(FILE *f);
void echo_field_begin(void);
void echo_field_update(int scene, int voice, bool asking);
int echo_field_path(void);
bool echo_start_arrival(void);
void echo_arrival_words(void);
const char *echo_core_call(void);
const char *echo_arrival(int beat, const char *front, const char *ground);
const char *echo_received(const char *front, const char *ground);
const char *echo_question(void);
const char *echo_lost(void);

#endif
