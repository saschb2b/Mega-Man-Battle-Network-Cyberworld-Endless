/* The first act after a Nest and the last loss. A checkpoint keeps
 * the short trace, the signal and any HP lent on the other line. */
#ifndef CW_DIRECTOR_ECHO_H
#define CW_DIRECTOR_ECHO_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "foes.h"
#include "other_mega.h"   /* (who it is that calls, in the story, */
#include "other_words.h"  /* ... and what he says on the way home) */
#include "picture_ink.h"

#define ECHO_STEPS 24
#define ECHO_PROMISE (CYCLE_LAYERS + 3)   /* the layer on which he asks whether he can come home, too, and Lan gives his word */
typedef struct { int8_t x, y; uint8_t face; } EchoStep;
typedef struct { uint16_t stage, hp; } EchoRescue;
typedef struct {
	int32_t depth;
	uint16_t ticks;
	uint8_t signal, count;
	uint8_t met[2], face, defeated;   /* the visitor at the last crystal, formerly spare */
	EchoStep step[ECHO_STEPS];
	EchoRescue rescue;    /* appended to old notes, independent of the next recording */
	uint8_t third;        /* the third family, zero in notes with only a pair */
	uint8_t stranger;     /* whoever called this run was not him: he was home (other_mega.h) */
} EchoNote;

enum { ECHO_NONE, ECHO_BROKEN, ECHO_HEARD, ECHO_LOST, ECHO_FRONT, ECHO_GROUND };
enum { ECHO_HIDDEN, ECHO_TRACE, ECHO_CLOSE, ECHO_TOGETHER, ECHO_STOP, ECHO_STEP, ECHO_CORE, ECHO_WAITS };

enum { ECHO_QUIET, ECHO_REPLAY, ECHO_LIVE };
/* The loan belongs to the current run. A second visit, a return from
 * a side trip or CONTINUE must never pay either end twice. */
enum { RESCUE_NONE, RESCUE_MISSED, RESCUE_TAKEN, RESCUE_SENT, RESCUE_SAVED, RESCUE_BEYOND, RESCUE_DUE, RESCUE_RETURNED, RESCUE_FREED };
enum { CALL_NONE, CALL_OFFER, CALL_BREAK, CALL_SEND, CALL_STEP, CALL_RETURN };

void echo_begin(void);
void echo_encounter(Encounter *e);
void echo_battle_start(void);
void echo_battle_end(bool won);
void echo_update(void);
/* ... and with a warp off the layer under way */
void echo_leaves(void);
bool echo_pending(void);
/* The last run calls on this layer, now or as soon as MegaMan has arrived */
bool echo_calls(void);
bool echo_core(void);
bool echo_copied_face(void);
/* ... and it is not his: the voice that has his words once he is home */
bool echo_strange_face(void);
int echo_signature(void);
void echo_describe(FILE *f);
void echo_field_begin(void);
void echo_rift(uint32_t *pixels, int player, int copy, int pulse, int strength, bool bright, int height);
/* The copied voice's face in the chat box, inked in the core's picture
 * once the box is open: `dark` the ambush's colours, `torn` Bass's gold */
void echo_face_ink(PictureInk *pixels, bool dark, bool torn);
/* ... and in its place the dark with a small light in it, `t` its clock:
 * where whoever calls has no face (docs/game/unknown-caller.md) */
void echo_face_light(PictureInk *pixels, int t);
/* The other MegaMan standing at (x, y), as the layers' signal shows him */
typedef struct { struct Sprite *sprite; int pose, frame, alpha, pulse; bool strange; } EchoFigure;   /* (gfx.h's Sprite; `strange`: not him, the light in him another) */
void echo_figure(const EchoFigure *e, int x, int y);
void echo_field_update(int scene, int voice, int call);
/* He goes where MegaMan goes, a frame of it */
void echo_field_leaves(void);
/* Him in the picture, clear of the chat box */
bool echo_field_shows(void);
bool echo_start_arrival(void);
/* Nobody calls on this layer, and nothing of the last run is on it */
bool echo_quiet(void);
void echo_arrival_words(void);
const char *echo_core_call(void);
const char *echo_arrival(int beat, const char *front, const char *ground);
const char *echo_received(const char *front, const char *ground);
const char *echo_lost(void);

/* The story's own calls on the way (layer_story.c): one due on this layer
 * becomes its arrival's words; what is said once at the bottom, before the
 * `beast` there or on the Nest's floor, NULL where it has been; and that
 * the arrival's words, in D.beat, are begun. */
void layer_story_due(void);
const char *layer_story_bottom(bool beast);
void layer_story_said(void);
/* A frame of the map with nothing else going on: a good-bye at the last pad */
void layer_story_parts(void);
void layer_story_describe(FILE *f);

bool rescue_saved(void);
void rescue_begin(void);
void rescue_battle_end(bool won);
bool rescue_pending(void);
bool rescue_calls(void);
int rescue_update(bool wait);
void rescue_describe(FILE *f);
const char *rescue_offer(const char *foe, int hp);
const char *rescue_question(int hp, int amount);
const char *rescue_response(int call, int loan, int gift);

#endif
