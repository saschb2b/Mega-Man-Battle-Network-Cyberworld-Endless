/* The stage of a base camp scene (camp.h), shared by the player of its
 * beats (camp.c), the scenes themselves (camp_scenes.c), the story they
 * belong to (camp_story.c) and what is drawn over the room. */
#ifndef CW_CAMP_STAGE_H
#define CW_CAMP_STAGE_H

#include <stdbool.h>
#include <stdint.h>

#include "camp_rooms.h"

/* Who stands in the camp: the cast's places, and CAMP_CREW of them. */
enum { DAD, MAN, WOMAN, CAMP_CREW };

/* A beat: what it does with its three numbers. One that takes time holds
 * the scene until it is done, the rest go on beside the next. */
enum CampOp {
	CB_END,
	CB_ROOM,    /* room, hour (CAMP_NOW the run's): a scene's first beat, under black, no one on its floor yet */
	CB_CAST,    /* who, x, y (world): stands there at once; CB_TURN for the facing */
	CB_LIGHT,   /* frames: up from black */
	CB_DARK,    /* frames: down to black */
	CB_WAIT,    /* frames */
	CB_SAY,     /* line (camp_words.h): held until it is read */
	CB_WALK,    /* who, x, y: he sets out, along x, then along y */
	CB_THERE,   /* held until everyone has arrived */
	CB_TURN,    /* who, facing */
	CB_HOP,     /* who */
	CB_PAN,     /* x, y, frames: the camera on its way */
	CB_SONG,    /* song, CAMP_HUSH none */
	CB_SOUND,   /* sound */
	CB_WALL,    /* what the screens show (enum CampWall), frames into it already */
	CB_COUNT,   /* percent, frames: the count runs up to it (CAMP_JUMP: what a deletion brings it to) */
	CB_HALT,    /* 1: the count stands still, and says so; 0 */
	CB_ALARM,   /* 0-256, at once: the red in the room's light, else reached slowly */
	CB_PAGE,    /* the terminal's page (enum CampPage), from its start */
	CB_HOUR,    /* line: the hour in the corner */
	CB_CARD,    /* line, frames: a line alone on the black; none, no wait */
	CB_SHAKE,   /* frames, pixels */
	CB_NEST,    /* from the camp's room to the Nest's floor, under black (the black alone where the run's Nest is gone) */
	CB_COPY,    /* frames: he forms there, a row at a time */
	CB_COPY_TURN, /* facing */
	CB_TITLE,   /* frames: the endless net's name, alone on the black */
};
typedef struct { uint8_t op; int16_t a, b, c; } CampBeat;

#define CAMP_HUSH 0x63   /* BN6's no song */
#define CAMP_NOW  -1
#define CAMP_JUMP -1

/* What the camp's screens show */
enum CampWall {
	WALL_AREA,     /* one area of the Net, the seal closing round it */
	WALL_TWICE,    /* ... a second just like it draws itself beside it */
	WALL_GONE,     /* ... the second goes out */
	WALL_COUNT,    /* the count alone, seven letters it does not say */
	WALL_NAME,     /* ... and what they were */
	WALL_DEPTH,    /* the bottom, and what is under it */
	WALL_SIGNAL,   /* MegaMan's signal lost */
	WALL_BACK,     /* ... and home */
	WALL_BOTH,     /* two signals of one name */
	WALL_MOVES,    /* the second one on its way below */
};
enum { CAMP_SCREEN_W = 99, CAMP_SCREEN_H = 42 };   /* the war room's display, and the monitor's */
enum { CAMP_BLOCKS = 7, CAMP_LETTER_FRAMES = 14 };   /* the name's letters, and the frames from one to the next */
#define CAMP_HOUR_FRAMES 200   /* the corner's line */

/* The terminal, over the room */
enum CampPage {
	PAGE_NONE,
	PAGE_FILES,    /* the old files opened, one after the other */
	PAGE_WHO,      /* ... and whose name is on them */
	PAGE_PAIR,     /* he and his Navi */
	PAGE_MONITOR,  /* the lab's: what the war room's wall shows */
};
#define CAMP_FILE_FROM   16   /* PAGE_FILES' first row, and the frames to the next */
#define CAMP_FILE_FRAMES 22

#define CAMP_NEST CAMP_ROOMS   /* the stage's place where the copy stands: no room of the camp's */

typedef struct {
	int scene, then;
	int beat, t;              /* the beat under way and its frames */
	int room;
	int out;                  /* frames left till the picture is dark and the game goes there */
	bool begun, skip;         /* its first beat taken; START pressed */
	/* people: place, goal and facing in world units (x, y in 16ths) */
	struct { int x, y, gx, gy, face, hop; bool walks; } who[CAMP_CREW];
	int cam_x, cam_y, from_x, from_y, to_x, to_y, pan, pan_t;
	int black;                /* 0 clear to 256 */
	int back;                 /* frames of the way up from it, the scene over */
	int wall, wall_t;
	int count, count_from, count_to, count_t, count_len;
	bool halted;
	int alarm, alarm_to;
	int light;                /* the hour its light is of (home_hour) */
	int page, page_t;
	int hour, hour_t;         /* the corner's line, frames left */
	int card, card_t, card_len;
	int title_t, title_len;   /* the title's frames, 0 none, and how long it stands */
	bool below;               /* the camp left for the Nest's floor, or for the dark where the run's Nest is gone */
	int copy_t, copy_len, copy_face;   /* he forms: his frames, and the frames it takes, 0 none of him yet */
	int hint;                 /* START's hint, frames left */
	int line;                 /* the line last said */
	/* read from the game for the drawing (camp_see) */
	bool here, chat;
	int left, top;            /* the wall's screen in the picture */
} CampStage;
extern CampStage camp;

/* `scene`'s beats, its room's first */
const CampBeat *camp_beats(int scene);

/* 0 to 256 over `len` frames, slow at both ends */
int camp_ease(int t, int len);

/* What the camp's screens show, painted flat from (x, y) (camp_paint.c). */
void camp_paint(int x, int y);
/* 0 to 256 and back every 128 frames, slow at both ends */
int camp_breath(int t);
/* The one who forms on the Nest's floor, his feet at (CAMP_COPY_X, _Y) in
 * the picture, and the endless net's name after him (camp_nest.c). */
enum { CAMP_COPY_X = 120, CAMP_COPY_Y = 84 };
void camp_draw_copy(void);
void camp_draw_title(void);

/* The story's side (camp_story.c): a scene begun and one told to its end,
 * the count it left on the wall; the count it finds there, and where a
 * deletion takes it. */
void camp_scene_begun(int scene);
void camp_scene_told(int scene, int count);
int camp_count_before(void);
int camp_count_fallen(void);

#endif
