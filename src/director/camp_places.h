/* Where a base camp scene plays (camp_stage.h): the lab's places, what a
 * scene of the days after that night begins with, and the songs. */
#ifndef CW_CAMP_PLACES_H
#define CW_CAMP_PLACES_H

/* The lab: the camera where the display fills the picture's upper left and
 * the globe stands in its bay, and the way out past the sofas. Facings: 1
 * +x, along the wall to the right; 3 +y, into the room; 5 -x, along the
 * wall to the left; 7 -y, to the wall. */
enum { VIEW_X = 27, VIEW_Y = 7, AWAY_X = 60, AWAY_Y = 130 };
/* the bay, the night in it, and SciLab's sign beside it, and a place at its
 * window; and his own corner */
enum { BAY_X = 146, BAY_Y = -2, PANE_X = 88, PANE_Y = 46, CORNER_X = -98, CORNER_Y = -26 };
enum { RIGHT = 1, OUT = 3, LEFT = 5, WALL = 7 };
enum { ROUND = 2, TO_US = 4, ASIDE = 6 };   /* (the one who forms: BN6's Navis') */
#define THE_VIEW { CB_PAN, VIEW_X, VIEW_Y, 0 }
#define THE_PHONE  { CB_SOUND, BN6_SOUND_PHONE }, { CB_WAIT, 56 }

/* His corner: he stands at his keyboard, whoever comes to him behind him,
 * the way out past the sofas' near end */
enum { DESK_X = -121, DESK_Y = -49, BY_X = -109, BY_Y = -9, DOOR_X = -80, DOOR_Y = 166 };

/* That night they stand where their work is: the man right at the display,
 * the woman with the clerk by the globe. Dr. Hikari runs from his desk
 * round the corner of the wall to a place behind them, and back. */
enum { AT_IT_X = 24, AT_IT_Y = 12, KEYS_X = -20, KEYS_Y = 14, HIS_KEYS_X = 5, HIS_KEYS_Y = 14, GLOBE_X = 70, GLOBE_Y = 26, WITH_HIM_X = 58, WITH_HIM_Y = 42,
	NEAR_X = 28, NEAR_Y = 44, BEHIND_X = 2, BEHIND_Y = 36, ROUND_X = -97, ROUND_Y = 13, FELL_X = -46, FELL_Y = 26,
	HALFWAY = -50, PACE_FROM = 12, PACE_TO = 64, PACE_HALT = 48, PACE_Y = 40, PAST_HIM_Y = 28 };
#define TO_DISPLAY { CB_RUN, DAD, ROUND_X, ROUND_Y }, { CB_ON, DAD, BEHIND_X, BEHIND_Y }, { CB_SOUND, BN6_SOUND_STEPS }, { CB_FOLLOW, DAD }
#define TO_DESK    { CB_RUN, DAD, ROUND_X, ROUND_Y }, { CB_ON, DAD, DESK_X, DESK_Y }, { CB_SOUND, BN6_SOUND_STEPS }, { CB_FOLLOW, DAD }

/* On the days after it they are at their work, and he is at his desk or
 * behind them. He comes when he is called, the picture staying where it
 * is, and goes to the phone in his corner, the camera with him. */
#define AT_WORK \
	{ CB_CAST, MAN, AT_IT_X, AT_IT_Y }, { CB_TURN, MAN, WALL }, \
	{ CB_CAST, WOMAN, KEYS_X, KEYS_Y }, { CB_TURN, WOMAN, WALL }, \
	{ CB_CAST, CLERK, GLOBE_X, GLOBE_Y }, { CB_TURN, CLERK, WALL }
#define AT_HIS_DESK  { CB_CAST, DAD, DESK_X, DESK_Y }, { CB_TURN, DAD, WALL }, { CB_LAMP, CAMP_NOW }
#define BEHIND_THEM  { CB_CAST, DAD, NEAR_X, NEAR_Y }, { CB_TURN, DAD, WALL }
#define HE_COMES     { CB_RUN, DAD, ROUND_X, ROUND_Y }, { CB_ON, DAD, NEAR_X, NEAR_Y }, { CB_SOUND, BN6_SOUND_STEPS }
#define TO_HIS_PHONE TO_DESK, { CB_WAIT, 60 }, { CB_SETTLE, CORNER_X, CORNER_Y }, { CB_THERE }, { CB_TURN, DAD, OUT }
/* The woman goes to him there, and we with her; and that corner with nobody
 * at work but whoever its lamp is on for */
#define SHE_GOES_TO_HIM(frames) { CB_WALK, WOMAN, BY_X, BY_Y }, { CB_FOLLOW, WOMAN }, { CB_WAIT, (frames) }, { CB_SETTLE, CORNER_X, CORNER_Y }, \
	{ CB_THERE }, { CB_TURN, WOMAN, LEFT }, { CB_WAIT, 24 }
#define THE_LAB_AT_NIGHT { CB_PAN, CORNER_X, CORNER_Y, 0 }, { CB_SONG, CAMP_HUSH }, { CB_WALL, WALL_NIGHT }, { CB_CUT, LIGHTS_OUT }
/* What growls is heard in the ground: so long, and by so much */
#define IT_GROWLS(frames, by) { CB_SHAKE, (frames), (by) }, { CB_SOUND, BN6_SOUND_RUMBLE }
/* How a scene ends: so long after its last word, and so slowly */
#define IT_ENDS(after, dark) { CB_WAIT, (after) }, { CB_DARK, (dark) }, { CB_END }

/* Lan's room, his bed beside its window: the camera on it, on him at the
 * window, and at his PC */
enum { BED_X = 2, BED_Y = 46, BY_WINDOW_X = 22, BY_WINDOW_Y = 22, BY_PC_X = -9, BY_PC_Y = 15 };
/* Mornings of his: he is asleep; he is out of bed, and the sun with him; and
 * then the run goes on beside it */
#define AT_HIS_BED(hour) { CB_PAN, BED_X, BED_Y, 0 }, { CB_SONG, CAMP_HUSH }, { CB_HOUR, (hour) }
#define HE_GETS_UP   { CB_SONG, SONG_HOME }, { CB_DAWN, 256, 240 }, { CB_WAIT, 24 }, { CB_LAN, LAN_JUMPS }, { CB_RING, PET_DARK }, \
	{ CB_WAIT, LAN_JUMP + 4 }, { CB_LAN, LAN_LISTENS }
#define INTO_THE_DAY { CB_LAN, LAN_HERE }, { CB_PAN, CAMP_BESIDE_X, CAMP_BESIDE_Y, 50 }, { CB_WAIT, 50 }, { CB_END }

/* The kitchen of the house, in its own places (mom.h): the stove with the
 * pan on it, the sink, the foot of the stairs, and the bar with its stools
 * between them. Lan's animation for one that is as high as those. */
enum { STOVE_X = 74, STOVE_Y = -84, SINK_X = 68, SINK_Y = -104, STAIRS_X = 14, STAIRS_Y = -100, BY_BAR_X = 16, BY_BAR_Y = -84, STOOL_X = 29, STOOL_Y = -94, ON_A_STOOL = 30 };

/* His stand, between the globe and the sofas, in the picture with the
 * display; where he steps off it, and where Dr. Hikari waits for him. Its
 * lamp is on as its first animation. The CopyBot goes where no camera sees
 * it as he gets into it. */
enum { POD_X = 62, POD_Y = 56, OFF_IT_X = 44, BY_POD_X = 26, POD_LIT = 0, POD_DARK = 1, AWAY = -2000 };
#define THE_STAND { CB_CAST, STAND, POD_X, POD_Y }
#define ON_HIS_STAND THE_STAND, { CB_TURN, STAND, POD_LIT }, { CB_CAST, HIM, POD_X, POD_Y }, { CB_TURN, HIM, LEFT }

/* BN6's songs a scene plays (docs/rom/world.md's real-world music) */
enum { SONG_HOME = 0x04, SONG_UP = 0x0B, SONG_CRISIS = 0x0C, SONG_RUSH = 0x0F /* the jack-in's */, SONG_CREDITS = 0x1D };
enum { RED = 256, WHOLE = 999, LONG = 9999, LIGHTS_OUT = 110 };   /* the alarm's light; a screen as it stands once it is drawn; typing, till he stops; the lab with only its screens on */

#endif
