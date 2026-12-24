/* The stage of a base camp scene (camp.h), shared by the player of its
 * beats (camp.c), the scenes themselves (camp_scenes.c, camp_endless.c), the story they
 * belong to (camp_story.c) and what is drawn over the room. */
#ifndef CW_CAMP_STAGE_H
#define CW_CAMP_STAGE_H

#include <stdbool.h>
#include <stdint.h>

#include "camp_room.h"
#include "lean.h"
#include "picture_ink.h"
#include "sci_lab.h"

/* Who stands in the camp: the cast's places, CAMP_CREW of them that night;
 * and once the other MegaMan is there (other_mega.h) him, the CopyBot he
 * walks about in as long as it's empty, and its stand on the floor. Lan,
 * where he comes in himself, has that empty one's place; and his mother, in
 * the kitchen, the woman's. */
enum { DAD, MAN, WOMAN, CLERK, CAMP_CREW, HIM = CAMP_CREW, DUMMY, STAND, CAMP_ALL, LAN = DUMMY, MOTHER = WOMAN };

/* A beat: what it does with its three numbers. One that takes time holds
 * the scene until it is done, the rest go on beside the next. */
enum CampOp {
	CB_END,
	CB_ROOM,    /* hour (CAMP_NOW the run's): a scene's first beat, under black, no one on the lab's floor yet */
	CB_CAST,    /* who, x, y (world): stands there at once; CB_TURN for the facing */
	CB_LIGHT,   /* frames: up from black */
	CB_DARK,    /* frames: down to black */
	CB_WAIT,    /* frames */
	CB_SAY,     /* line (camp_words.h), beats: held until it is read; where it has nothing to say left out, and that many after it */
	CB_WALK,    /* who, x, y: he sets out, along x, then along y */
	CB_RUN,     /* who, x, y: he runs there, straight */
	CB_ON,      /* who, x, y: ... and from there on to here */
	CB_THERE,   /* held until everyone has arrived */
	CB_BREATH,  /* ... until what breathes begins another (camp_breath) */
	CB_TURN,    /* who, facing */
	CB_HOP,     /* who */
	CB_TYPE,    /* who, frames: at the keyboard before him, 0 no more; 1: at the display with his sleeve */
	CB_PAN,     /* x, y, frames: the camera on its way */
	CB_FOLLOW,  /* who: the camera after him, a little late */
	CB_SETTLE,  /* x, y: ... and from wherever it is, to rest there */
	CB_SONG,    /* song, CAMP_HUSH none, CAMP_HOPE */
	CB_FADE,    /* frames: ... and it goes, over about that many */
	CB_SOUND,   /* sound, CAMP_LOW */
	CB_WALL,    /* what the display shows (enum CampWall), frames into it already */
	CB_CLOSE,   /* 1: ... and it alone, from right before it; 0 */
	CB_SPEAKS,  /* which of the two faces on it does, a bit each */
	CB_COUNT,   /* percent, frames: the count runs up to it (CAMP_JUMP: what a deletion brings it to) */
	CB_TWITCH,  /* frames: ... it's one more, and then it is not */
	CB_HALT,    /* 1: the count stands still, and says so; 0 */
	CB_GROWS,   /* the spot on the display is bigger than it was a moment ago */
	CB_DEEP,    /* layer, frames: what comes up is on its way there (WALL_RISES); CAMP_JUMP: where it stood and waited */
	CB_ALARM,   /* 0-256, at once: the red in the room's light, else reached slowly */
	CB_CUT,     /* 0-256, frames: how much of the lab's power is gone */
	CB_CITY,    /* 0-256, frames: ... and of the city's behind the window */
	CB_LAMP,    /* 1, frames: the lamp in Dr. Hikari's corner goes on; 0; CAMP_NOW: as he has it at that hour, on after dark */
	CB_PAGE,    /* the terminal's page (enum CampPage), from its start */
	CB_ROWS,    /* PAGE_SAME's rows there, the last of them now; PAGE_TYPED's sentences, and what comes after them (enum CampTyped); how much the pan in the kitchen smokes */
	CB_GONE,    /* held until it is off that page, or back in its frame */
	CB_HOUR,    /* line: the hour in the corner */
	CB_CARD,    /* line, frames: a line alone on the black, where the scene is looked back on; 1 in any */
	CB_SHAKE,   /* frames, pixels: the ground, less and less (the chat box holds still) */
	CB_NEST,    /* from the lab to the Nest's floor, under black (the black alone where the run's Nest is gone) */
	CB_COPY,    /* frames: he forms there, a row at a time */
	CB_COPY_TURN, /* facing */
	CB_RESULT,  /* song: the run's own card and its records, to that song, until they are closed. A part of its own, only where the title comes after the scene */
	CB_RUNS_ON, /* the best layer on them runs on, and all but it goes dark */
	CB_SHOT,    /* what fills the picture from here (enum CampShot), the frames it stands: goes on beside the next */
	CB_SHOWN,   /* held until it has stood them */
	CB_HOME,    /* from the lab to Lan's room, under black, him asleep in it; 1 a part of its own: START in the lab leads here */
	CB_HOUSE,   /* ... and down from it to the kitchen, under black */
	CB_LAN,     /* what he does there (enum CampLan) */
	CB_RING,    /* his PET (enum CampPet) */
	CB_DAWN,    /* 0-256, frames: from the night to the morning (CAMP_NOW: as it is at the run's hour) */
	CB_UNTOLD,  /* scene: the rest is that one's too, and left out where it has been told */
};
typedef struct { uint8_t op; int16_t a, b, c; } CampBeat;

#define CAMP_HUSH 0x63   /* BN6's no song */
#define CAMP_HOPE 0x10E  /* none of BN6's: BN5's, for the two of them (camp_music.c) */
enum { CAMP_NOW = -1, CAMP_JUMP = -1, CAMP_LOW = 0x10F /* none of BN6's: low_note.h */ };

/* What the great display shows */
enum CampWall {
	WALL_ONE,      /* Central Area (camp_screen.c, these up to the count) */
	WALL_TWICE,    /* ... a second just like it grows beside it */
	WALL_IN,       /* a Navi on his way into that one, and his signal lost there */
	WALL_OUT,      /* ... on his way out of it */
	WALL_SECOND,   /* ... and a second behind him */
	WALL_FACES,    /* both on the line */
	WALL_TAKEN,    /* ... and both taken back, the picture torn */
	WALL_SHUT,     /* it draws together into a line, and goes out */
	WALL_GONE,     /* the second area goes, the Navi out of it for good */
	WALL_COUNT,    /* the count alone, seven letters it does not say */
	WALL_NAME,     /* ... and what they were */
	WALL_DEPTH,    /* the bottom, and what is under it */
	WALL_SIGNAL,   /* MegaMan's signal lost */
	WALL_BACK,     /* ... and home */
	WALL_BOTH,     /* two signals of one name */
	WALL_MOVES,    /* the second one on its way below */
	WALL_WAITS,    /* ... and it stands still, on the layer MegaMan fell on */
	WALL_SAFE,     /* both of them home */
	WALL_NOBODY,   /* a light a long way down, and no name to it: UNKNOWN, a letter at a time */
	WALL_NOW,      /* MegaMan's signal, or both, as they are these days */
	WALL_STARTED,  /* who started the backup, a letter at a time: the one with no name to it */
	WALL_RISES,    /* ... on its way up, its layer beside it (CB_DEEP) */
	WALL_ALBUM,    /* every area of MegaMan's log a page (camp_album.c) */
	WALL_DOOR,     /* it's at the top, and all of them hang on it (camp_door.c) */
	WALL_LETS_GO,  /* ... it lets go of them, one after the other, and goes down with the last */
	WALL_ALONE,    /* ... and up it comes with nothing on it, and out of the glass */
	WALL_DRAWS,    /* it draws (camp_drawing.h; CB_ROWS: which picture) */
	WALL_NIGHT,    /* dark, and what gives light of its own on it: the small one, while it isn't in his lamp, and the spot */
};
enum { CAMP_BLOCKS = 7, CAMP_LETTER_FRAMES = 14 };   /* the name's letters, and the frames from one to the next */
enum { CAMP_LETS_GO = 460, CAMP_UNKNOWN_FROM = 210, CAMP_HOUR_FRAMES = 200 };   /* WALL_LETS_GO's frames until the glass is empty, WALL_NOBODY's until its first letter, and the corner's line */

/* A picture of its own, in the room's place */
enum CampShot {
	SHOT_NONE,
	SHOT_AIMS,    /* the one who formed takes aim (camp_aim.c) */
	SHOT_FIRES,   /* ... and fires */
	SHOT_FALLS    /* down through the endless net (camp_fall.c) */
};

/* The terminal, over the room */
enum CampPage {
	PAGE_NONE,
	PAGE_SAME,     /* the two areas compared, a row at a time */
	PAGE_FILES,    /* the old files opened, one after the other */
	PAGE_WHO,      /* ... and whose name is on them */
	PAGE_PAIR,     /* he and his Navi */
	PAGE_TYPED,    /* a new helper with no name yet, a small light in its frame, and what he tells it a sentence at a time */
};
/* PAGE_TYPED past the last of those: it has gone without the end of it, the
 * page as it left it, he writes that end, and it is back; and one more */
enum CampTyped { TYPED_GOES = 4, TYPED_LEFT, TYPED_REST, TYPED_BACK, TYPED_NIGHT };
enum { CAMP_FILE_FROM = 16, CAMP_FILE_FRAMES = 22, CAMP_ROWS = 4 };   /* PAGE_FILES' first row, and the frames to the next; PAGE_SAME's rows */

/* Where the scene is */
enum CampPlace {
	AT_LAB,
	AT_NEST,   /* the Nest's floor, where the copy stands */
	AT_DARK,   /* ... or the black alone, where the run's Nest is gone */
	AT_HOME,   /* Lan's room */
	AT_HOUSE   /* ... and the house it is in */
};

/* Lan at six in the morning (camp_bed.c) */
enum CampLan {
	LAN_ASLEEP,
	LAN_HIDES,    /* ... the blanket pulled over his head */
	LAN_UP,       /* sits up with a start */
	LAN_NODS,     /* ... and is asleep again, sitting */
	LAN_JUMPS,    /* out of the bed, */
	LAN_LISTENS,  /* ... and stands there with his PET */
	LAN_HERE,     /* puts it away: the game's own Lan, at the same place */
	LAN_AT_PC,    /* before his PC, the PET in both hands */
	LAN_AT_WINDOW,  /* his back to us */
	LAN_LOOKS_ROUND /* ... and from there to his PET, on the headboard */
};
enum { LAN_JUMP = 26, LAN_PUT = 12 };   /* the frames of it, and until the game's own is there */
enum CampPet { PET_DARK, PET_RINGS, PET_ON };

/* One of the crew: place, goal and what comes after it in world units (x, y
 * in 16ths), and the frames of a hop and of typing left */
enum { CAMP_LEGS = 3 };
typedef struct {
	int x, y, gx, gy, face;
	int leg[CAMP_LEGS][2], legs;
	int hop, type;
	bool rubs;
	bool runs, walks;
} CampWho;
/* A number on its way from one to another */
typedef struct { int now, from, to, t, len; } CampRamp;

typedef struct {
	int scene, then;
	int beat, t;              /* the beat under way and its frames */
	int time;                 /* the scene's own */
	int place;                /* enum CampPlace */
	int out;                  /* frames left till the picture is dark and the game goes there */
	bool begun, skip;         /* its first beat taken; START pressed */
	CampWho who[CAMP_ALL];
	/* the camera, in 256ths of a world unit: a pan's two ends and its
	 * frames, or its way after someone (1 + who) or to rest at `to` */
	int cam_x, cam_y, from_x, from_y, to_x, to_y, pan, pan_t;
	int vel_x, vel_y, follow;
	bool settles;
	int black;                /* 0 clear to 256 (white where the scene ended in it) */
	int back;                 /* frames of the way up from it, the scene over */
	int wall, wall_t;
	bool close;               /* the display alone fills the picture */
	int speaks;               /* the faces on it that do */
	int count, count_from, count_to, count_t, count_len;
	bool halted;
	int twitch;               /* the count's one more, frames left */
	bool grown;               /* the spot has grown before our eyes */
	CampRamp deep;            /* the layer it has come up to, in 16ths */
	int alarm, alarm_to;
	CampRamp cut, city;       /* the power gone, the lab's and the city's: 0 none of it to 256 */
	CampRamp lamp;            /* his lamp's light: 0 out to 256 */
	int shake, shake_len, shake_by;   /* the ground shaking: the frames left of them all, and how far at first */
	int light;                /* the hour its light is of (home_hour) */
	int page, page_t;
	int rows, row_t;          /* PAGE_SAME's, and the last one's frames */
	int hour, hour_t;         /* the corner's line, frames left */
	int card, card_t, card_len;
	bool result;              /* the run's card is up, */
	int runs_on;              /* ... and its best runs on: the frames of that, 0 not yet */
	int shot, shot_t;         /* the picture in the room's place, its frames, */
	int shot_len, aimed;      /* ... how long it stands, and the frames he has taken aim */
	bool making;              /* the pictures of it are being made, a step a frame */
	bool white;               /* the scene ended in white, not in black */
	int lan, lan_t;           /* Lan in his room, and the frames of it */
	int pet, pet_t, pet_glow; /* his PET, its frames and its light, 0-256 */
	CampRamp dawn;            /* 0 the night to 256 the morning */
	bool past;                /* told as that night looked back on: it leads to today */
	bool brief;               /* ... and left with START: after the run's card, its end */
	bool morning;             /* the opening over, its morning still in Lan's house and the town */
	bool gone;                /* the scene over, and the game has left its place since */
	int copy_t, copy_len, copy_face;   /* he forms: his frames, and the frames it takes, 0 none of him yet */
	int hint;                 /* START's hint, frames left */
	int line;                 /* the line last said */
	/* read from the game for the drawing (camp_see) */
	bool here, chat;
	int voice;                /* ... whose words the box has, where they are not Lan's MegaMan's (talk_voice) */
	bool room;                /* Lan's room shows, in the light of the scene or its morning (camp_bed.c) */
	int left, top;            /* in the picture: the display's glass, or that room's own corner */
	uint16_t behind;          /* the colour behind the map */
} CampStage;
extern CampStage camp;

/* `scene`'s beats, the room's first; and of those the endless net's
 * (camp_endless.c), and the ones from there on that are about the caller
 * nobody knows (camp_unknown.c), NULL for no scene */
const CampBeat *camp_beats(int scene);
const CampBeat *camp_endless_beats(int scene);
const CampBeat *camp_unknown_beats(int scene);

/* 0 to 256 over `len` frames, slow at both ends */
int camp_ease(int t, int len);

/* Its sounds and music (camp_music.c): BN6's of that number, or CAMP_LOW;
 * BN6's song, or CAMP_HOPE, the one playing faded out over `frames`. BN5's
 * takes a moment to copy, made ready while the picture is black. */
void camp_sound(int id);
void camp_song(int song);
void camp_song_fade(int frames);
void camp_song_ready(void);

/* The people and the camera (camp_cast.c): the room built with whoever
 * `scene` has in it, all of them where no camera sees them, false where it
 * can't be; back there; a beat of theirs begun, false where `b` is none of
 * them; a frame of both; whether anyone is on his way. The camera to world
 * (x, y) in `frames`, 0 at once. */
bool camp_cast_install(int scene);
void camp_cast_off(void);
bool camp_cast_beat(const CampBeat *b);
void camp_people_tick(void);
void camp_camera_tick(void);
bool camp_cast_busy(void);
void camp_pan_to(int x, int y, int frames);

/* The core's picture (camp_wall.c): whether its pixel `c` is the map's, not
 * someone's on it (a core that does not say has all of it the map's). No
 * light of ours falls on the chat box (chat_box.h). mGBA names a pixel's
 * layer in its top byte (emu_picture.c's tinted): the room is BG1. */
static inline bool camp_of_map(uint32_t c) {
#ifdef CW_GPSP
	(void)c;
	return true;
#else
	return (c >> 24 & 0x38) == 0x18;
#endif
}
static inline uint16_t camp_rgb555(uint32_t c) { return (uint16_t)((c >> 3 & 0x1F) | (c >> 6 & 0x3E0) | (c >> 9 & 0x7C00)); }

/* A room's light at one place: what it makes of red, green and blue, in
 * 256ths, ten bits each. And the picture's pixel `c` in it. */
static inline uint32_t camp_light_of(int r, int g, int b) { return (uint32_t)r | (uint32_t)g << 10 | (uint32_t)b << 20; }
static inline uint32_t camp_lit(uint32_t c, uint32_t by) {
	uint32_t r = (c & 0xFF) * (by & 0x3FF) >> 8, g = (c >> 8 & 0xFF) * (by >> 10 & 0x3FF) >> 8, b = (c >> 16 & 0xFF) * (by >> 20) >> 8;
	return (c & 0xFF000000u) | (b > 255 ? 255 : b) << 16 | (g > 255 ? 255 : g) << 8 | (r > 255 ? 255 : r);
}
/* The core's picture `v` in a room's light, into `px` (camp_light.c), all but
 * the chat box, both in the picture's own pixels. `row_of` gives that light
 * for a row, `look` what a colour comes to in it, `*here` set where that is
 * so at this one place alone. The light is each pixel's own, on a small
 * handheld a block's of them, and falls off in steps there (lean.h). */
enum { CAMP_LIT_W = LEAN_COARSE_LIGHT ? 4 : 1, CAMP_LIT_H = LEAN_COARSE_LIGHT ? 2 : 1, CAMP_LIT_STEP = LEAN_COARSE_LIGHT ? 8 : 1 };
typedef void CampLightRow(uint32_t *row, int y);
typedef uint32_t CampLook(uint32_t c, uint32_t by, int x, int y, bool *here);
void camp_light(PictureInk *px, const PictureInk *v, CampLightRow *row_of, CampLook *look);
void camp_light_drop(void);

/* Lan's room lit as it is at six in the morning, and him in his bed. */
void camp_bed_picture(PictureInk *px, const PictureInk *v);
/* World (0, 0) in that room's picture, and where he stands beside his bed,
 * in world units, and faces */
enum { CAMP_ROOM_U = 152, CAMP_ROOM_V = 128 };
enum { CAMP_BESIDE_X = 4, CAMP_BESIDE_Y = 22, CAMP_BESIDE_FACE = 5 };
/* The kitchen as it is that early, with what comes off the pan
 * (camp_kitchen.c); its middle in the picture, and the house's free floor */
void camp_kitchen_picture(PictureInk *px, const PictureInk *v);
enum { CAMP_KITCHEN_X = 42, CAMP_KITCHEN_Y = -82, CAMP_FLOOR_X = 40, CAMP_FLOOR_Y = -12 };

/* What the display shows, painted flat, its glass's size, RGBA8888
 * (camp_paint.c), the count as it stands there, and its field, which all of
 * it is painted on. */
void camp_paint(uint32_t *to);
int camp_count_shown(void);
void camp_paint_field(int w, int h);
/* The small light on the wall's glass, `lit` to 256, a long way off and near
 * by, and where it is beside its name (WALL_NOW); and the grey spot, on that,
 * as large as the picture, or from so many times as near, in its middle */
enum { CAMP_ITS_X = 6, CAMP_ITS_Y = 37, CAMP_SPOT_X = 160, CAMP_SPOT_Y = 66, CAMP_SPOT_NEAR = 5 };
void camp_paint_small(int x, int y, int lit);
void camp_paint_near(int x, int y, int lit);
void camp_paint_spot(uint32_t *to, bool large);
void camp_paint_spot_near(uint32_t *to);
/* 0 to 256 and back every 128 frames, slow at both ends */
int camp_breath(int t);

/* Central Area as the display has it, BN6's own map from high above
 * (camp_areas.c): made a step a frame, true once it is whole. Drawn into
 * RGBA8888 pixels, `w` a row, its corner at (x, y), in one of two sizes. Its
 * copy is `grown` along its paths, 0 none of it to CAMP_GROWN whole, and
 * comes and goes in brightness by `glow` (0-256). */
enum { CAMP_MAP_W = 144, CAMP_MAP_H = 92 };   /* the map's tiles, a unit each */
enum { CAMP_AREA_W = 115, CAMP_AREA_H = 74, CAMP_SMALL_W = 48, CAMP_SMALL_H = 31, CAMP_GROWN = 270 };
bool camp_areas_make(void);
void camp_areas_drop(void);
void camp_area_draw(uint32_t *px, int w, int x, int y, bool large);
void camp_area_copy(uint32_t *px, int w, int x, int y, bool large, int grown, int glow);

/* The display's scenes of Central Area (camp_screen.c): on its glass, `to`
 * as camp_paint's; and alone in the picture, the chat box left on it. Row
 * `y` of the `w` by `h` painted in `from`, torn or drawn together as the
 * display is at this frame. Whether a blip is heard now. */
void camp_screen_paint(uint32_t *to);
void camp_screen_picture(PictureInk *px, const PictureInk *v);
const uint32_t *camp_screen_row(const uint32_t *from, int w, int h, int y);
bool camp_screen_ping(void);
void camp_screen_drop(void);
/* The pages of MegaMan's log (camp_album.c), made a step a frame like
 * those, true once they are; and WALL_ALBUM painted, as camp_screen_paint's
 * or as large as the picture; whether one of its pages is laid down now. */
bool camp_album_make(void);
void camp_album_drop(void);
void camp_album_paint(uint32_t *to, bool large);
bool camp_album_lands(void);
/* One of those pages, RGBA8888, CAMP_PAGE_W by _H or on the wall's glass
 * CAMP_SLIP_W by _H; NULL while it is not made. The second is Central Area.
 * And all of them on the light at the lab's door (camp_door.c): WALL_DOOR
 * and WALL_LETS_GO painted, the pages it still holds, and whether it lets
 * go of one now. */
enum { CAMP_PAGES = 19, CAMP_PAGE_CENTRAL = 1, CAMP_PAGE_W = 44, CAMP_PAGE_H = 36, CAMP_SLIP_W = 18, CAMP_SLIP_H = 9 };
const uint32_t *camp_album_page(int page, bool large);
void camp_door_paint(uint32_t *to, bool large);
int camp_door_holds(void);
bool camp_door_lets_go(void);
/* Whether a letter comes on it at this frame: PAGE_TYPED's (camp_terminal.c),
 * WALL_STARTED's (camp_paint.c). The layer WALL_RISES reads, and whether it
 * is another than a frame ago. And whether the light on PAGE_TYPED nods or
 * hops at it, and whether it is off the page. */
bool camp_typed_key(void);
bool camp_typed_step(void);
bool camp_typed_gone(void);
bool camp_started_key(void);
int camp_deep_shown(void);
bool camp_deep_passes(void);
/* The one who forms on the Nest's floor, his feet at (CAMP_COPY_X, _Y) in
 * the picture (camp_nest.c). */
enum { CAMP_COPY_X = 120, CAMP_COPY_Y = 84 };
void camp_draw_copy(void);

/* He takes aim, `t` frames in, and fires, `fired` frames ago or not yet, 0
 * (camp_aim.c); and what his shot opened, `t` frames of `len` (camp_fall.c).
 * Both are made a step a frame before they show, true once they are whole.
 * Whether the fall goes through a floor at its frame `t`. */
bool camp_aim_make(void);
void camp_aim_drop(void);
void camp_aim_picture(uint32_t *px, int t, int fired);
bool camp_fall_make(void);
void camp_fall_drop(void);
void camp_fall_picture(uint32_t *px, int t, int len);
bool camp_fall_passes(int t);

/* The story's side (camp_story.c): a scene begun and one told to its end,
 * the count it left on the wall; the count it finds there, and where a
 * deletion takes it. */
void camp_scene_begun(int scene);
void camp_scene_told(int scene, int count);
int camp_count_before(void);
int camp_count_fallen(void);

#endif
