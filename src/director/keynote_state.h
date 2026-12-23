/* What the parts of SciLab's keynote share (keynote_show.h; docs/game/
 * keynote.md): its script, a table of cues, and what a cue can do. */
#ifndef CW_KEYNOTE_STATE_H
#define CW_KEYNOTE_STATE_H

#include <stdbool.h>
#include <stdint.h>

#include "keynote_cast.h"

/* One of BN6's sounds, as the game next runs */
void keynote_sound(int id);

/* A cue: what happens, to whom, and how. They run one after another, as
 * many a frame as there are; one that waits holds the rest */
typedef struct KeynoteCue KeynoteCue;
typedef bool (*KeynoteAct)(const KeynoteCue *c, int t);   /* `t` frames since its turn came; true: done, the next one's turn */
struct KeynoteCue {
	KeynoteAct act;
	int16_t who, a, b, c;
	const char *words;
	const CastPlace *way;
};

/* The script (keynote_script.c), its end a cue without an act */
extern const KeynoteCue keynote_script[];

/* ---- what cues do (keynote_cues.c) ---- */

/* A scene begins: its name in `words` (a dev step goes to one by it) */
bool cue_scene(const KeynoteCue *c, int t);
/* `words`' boxes begin, each with its speaker's mark (text.h); the script
 * goes on beside them. As a box comes up its speaker turns to whoever
 * watches and the camera to them; `who` CAST_COUNT: nobody does. `a` is
 * what a # in them counts (KeynoteCount) */
bool cue_say(const KeynoteCue *c, int t);
/* Till box `a` of them is up (1 the first), or they are over; till they are over */
bool cue_box(const KeynoteCue *c, int t);
bool cue_hush(const KeynoteCue *c, int t);
bool cue_wait(const KeynoteCue *c, int t);        /* `a` frames */
bool cue_view(const KeynoteCue *c, int t);        /* the camera `a` right and `b` below the stage's middle in the picture, in `c` frames */
bool cue_lights(const KeynoteCue *c, int t);      /* the house's `a`, the stage's `b`, the spot's `c`, 0 to 256, on their way `who` a frame */
bool cue_slide(const KeynoteCue *c, int t);       /* `a` (SLIDE_*) on the screen */
bool cue_song(const KeynoteCue *c, int t);        /* BN6's song `a`, 0 none */
bool cue_sound(const KeynoteCue *c, int t);
bool cue_clap(const KeynoteCue *c, int t);        /* the hall claps, `a` 0 to 256, for `b` frames (0: till told otherwise) */
bool cue_fast(const KeynoteCue *c, int t);        /* fast forward, `a` on or off */
bool cue_capsule(const KeynoteCue *c, int t);     /* the Data Capsule's cue `a` (CapsuleCue) */
bool cue_crowd(const KeynoteCue *c, int t);       /* the hall's mood `a` (CROWD_*) */
bool cue_seated(const KeynoteCue *c, int t);      /* till nobody of the hall is on their way */
bool cue_dark(const KeynoteCue *c, int t);        /* the picture black at once */
/* ... to one of the cast */
bool cue_show(const KeynoteCue *c, int t);        /* there, `a`, or gone */
bool cue_put(const KeynoteCue *c, int t);         /* at `way` */
bool cue_walk(const KeynoteCue *c, int t);        /* over `a` places of `way`, `b` 16ths a frame */
bool cue_arrive(const KeynoteCue *c, int t);      /* till they stand */
bool cue_turn(const KeynoteCue *c, int t);
bool cue_pose(const KeynoteCue *c, int t);
bool cue_hop(const KeynoteCue *c, int t);         /* `a` high, `b` times, `c` frames from now */
bool cue_virus(const KeynoteCue *c, int t);       /* a Mettaur, `a` pixels up */
bool cue_look(const KeynoteCue *c, int t);        /* MegaMan in palette `a`'s colours `b` (armour) and `c` (suit), -1 BN6's own */
bool cue_face(const KeynoteCue *c, int t);        /* ... his face in the chat box alone */
bool cue_beam(const KeynoteCue *c, int t);        /* beamed in: another operator's MegaMan in such a look, -1 MegaMan himself */
bool cue_beam_out(const KeynoteCue *c, int t);
bool cue_pace(const KeynoteCue *c, int t);        /* over `a` places of `way` and again, `b` 16ths a frame, till told otherwise */
bool cue_home(const KeynoteCue *c, int t);        /* back in their seat, themselves */

/* ---- the show, as its cues leave it ---- */

typedef struct {
	int at, since;                   /* the cue whose turn it is, and frames since */
	int pan, pan_n;                  /* the camera's way: frames gone, of so many, */
	int from_u, from_v, u, v;        /* ... from there to here: right of and below the stage's middle, in the picture */
	int light[3], want[3], dims;     /* the house's, the stage's, the spot's: now, on their way to, so much a frame */
	int slide, slide_t;
	int clap;                        /* frames the hall claps on for, below 0 none counted */
	int capsule, capsule_t;          /* its cue, -1 none */
	int box, boxes, speaker;         /* the chat's: the box that is up (0 none yet), how many, who speaks (-1 nobody) */
	int8_t faces[24];                /* ... each box's speaker: a place in the cast, -1 none */
	bool dark;                       /* cut to black */
} KeynoteStage;
extern KeynoteStage stage;
enum {
	KEYNOTE_DIM = 70,                /* the house's light while the show is on */
	KEYNOTE_SONG = 0x18,             /* the songs its capsule tells of: the Pavilion's, */
	KEYNOTE_NEXT_SONG = 0x06         /* ... then Seaside Town's */
};

/* The show from its start, nothing on; a frame of its cues, its camera, its lights: false at the script's end; and
 * whatever it left on off again */
void keynote_begin(void);
bool keynote_cues(void);
void keynote_over(void);
/* From the scene called `name` on, all as it would stand there; false: none is */
bool keynote_cut_to(const char *name);

#endif
