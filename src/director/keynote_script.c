/* SciLab's keynote, cue by cue (keynote_state.h says what each does;
 * docs/game/keynote.md, The show). Places are the picture's: right of the
 * stage's middle, below it, and how high the floor there is. */
#include "keynote_state.h"

#include "bn6.h"
#include "bn6_sound.h"
#include "capsule_show.h"
#include "hall_map.h"
#include "keynote_crowd.h"
#include "keynote_slides.h"
#include "keynote_words.h"

#define AT(u, v, z) { (u) / 2 - (v), (u) / 2 + (v), z }
#define ON HALL_RISE
#define ALL HALL_LIT

enum { DOWN_RIGHT = 3 };   /* a facing (keynote_cast.h) */

/* ---- where they go ---- */

static const CastPlace outside = AT(-150, 6, 0), runs_in[] = { AT(-104, 6, 0), AT(-84, 6, ON), AT(0, 16, ON) };
static const CastPlace dad_aside[] = { AT(-60, 14, ON) }, dad_middle[] = { AT(0, 16, ON) }, dad_left[] = { AT(-34, 15, ON) };
/* The old man's way over the stage */
static const CastPlace elder_from = AT(-132, 5, 0), elder_way[] = { AT(-104, 5, 0), AT(-84, 5, ON), AT(84, 5, ON) };
static const CastPlace elder_laps[] = { AT(80, 5, ON), AT(-76, 5, ON) }, elder_off[] = { AT(84, 5, ON), AT(104, 5, 0), AT(150, 5, 0) };
static const CastPlace megaman_at = AT(36, 15, ON), virus_at = AT(4, 18, ON), virus_aside[] = { AT(-28, 19, ON) };
static const CastPlace virus_off[] = { AT(80, 8, ON), AT(104, 8, 0), AT(150, 8, 0) };
static const CastPlace red_at = AT(8, 13, ON), green_at = AT(62, 13, ON), gold_at = AT(84, 5, ON);

/* MegaMan's colours as he tries them (looks.h's Classic palette: what every PET starts with) */
enum { RED = 2, ORANGE = 3, YELLOW = 4, GREEN = 5, PURPLE = 7, PINK = 8, INK = 12 };
#define WEARS(armour, suit) { cue_look, .a = LOOK_CLASSIC, .b = armour, .c = suit }, { cue_sound, .a = BN6_SOUND_APPEAR }, { cue_hop, CAST_MEGAMAN, 7, 1 }, { cue_wait, .a = 20 }

const KeynoteCue keynote_script[] = {
	/* ---- the hall fills, and he is late ---- */
	{ cue_scene, .words = "start" },
	{ cue_lights, .a = ALL, .b = 170, .c = 170 }, { cue_view, .a = 0, .b = 66 }, { cue_song, .a = BN6_SONG_GOOD_TIMES }, { cue_wait, .a = 120 },
	{ cue_song }, { cue_lights, 5, KEYNOTE_DIM, 30, 30 }, { cue_crowd, .a = CROWD_SITS }, { cue_wait, .a = 44 },
	{ cue_view, .a = 0, .b = -12, .c = 56 }, { cue_wait, .a = 70 },
	{ cue_lights, 0, KEYNOTE_DIM, 90, ALL }, { cue_sound, .a = BN6_SOUND_BEEP }, { cue_wait, .a = 84 },
	{ cue_song, .a = BN6_SONG_EXPO }, { cue_put, CAST_DAD, .way = &outside }, { cue_show, CAST_DAD, 1 }, { cue_walk, CAST_DAD, 3, 30, .way = runs_in },
	{ cue_lights, 6, KEYNOTE_DIM, ALL, ALL }, { cue_arrive, CAST_DAD }, { cue_turn, CAST_DAD, 4 },
	{ cue_say, .words = keynote_morning },
	{ cue_box, .a = 2 }, { cue_clap, .a = 256, .b = 100 }, { cue_crowd, .a = CROWD_CHEERS },
	{ cue_box, .a = 3 }, { cue_clap }, { cue_crowd, .a = CROWD_SITS },
	{ cue_box, .a = 5 }, { cue_clap, .a = 256, .b = 100 }, { cue_crowd, .a = CROWD_CHEERS },
	{ cue_hush },
	/* ---- the new PET ---- */
	{ cue_scene, .words = "pet" },
	{ cue_say, .words = keynote_changes },
	{ cue_box, .a = 1 }, { cue_clap, .a = 170, .b = 70 }, { cue_crowd, .a = CROWD_CHEERS },
	{ cue_box, .a = 2 }, { cue_clap, .a = 256, .b = 90 }, { cue_crowd, .a = CROWD_CHEERS },
	{ cue_hush }, { cue_wait, .a = 16 },
	{ cue_slide, .a = SLIDE_PET }, { cue_sound, .a = BN6_SOUND_GOT }, { cue_clap, .a = 256, .b = 130 }, { cue_crowd, .a = CROWD_CHEERS }, { cue_wait, .a = 44 },
	{ cue_say, .words = keynote_new_pet },
	{ cue_box, .a = 3 }, { cue_slide, .a = SLIDE_BLUER }, { cue_sound, .a = BN6_SOUND_APPEAR }, { cue_clap, .a = 256, .b = 110 }, { cue_crowd, .a = CROWD_CHEERS },
	{ cue_hush },
	/* ---- time ---- */
	{ cue_scene, .words = "time" },
	{ cue_slide }, { cue_walk, CAST_DAD, 1, 18, .way = dad_aside }, { cue_arrive, CAST_DAD }, { cue_turn, CAST_DAD, 4 },
	{ cue_say, .words = keynote_walking }, { cue_hush },
	{ cue_put, CAST_ELDER, .way = &elder_from }, { cue_walk, CAST_ELDER, 3, 6, .way = elder_way }, { cue_wait, .a = 96 },
	{ cue_say, .words = keynote_slowly }, { cue_hush }, { cue_turn, CAST_DAD, 2 }, { cue_wait, .a = 40 },
	{ cue_say, .words = keynote_time },
	{ cue_box, .a = 1 }, { cue_slide, .a = SLIDE_FAST }, { cue_sound, .a = BN6_SOUND_LINK_NAVI }, { cue_fast, .a = 1 },
	{ cue_pace, CAST_ELDER, 2, 24, .way = elder_laps }, { cue_clap, .a = 256 }, { cue_crowd, .a = CROWD_WILD },
	{ cue_box, .a = 3 }, { cue_fast }, { cue_walk, CAST_ELDER, 3, 20, .way = elder_off }, { cue_clap }, { cue_crowd, .a = CROWD_SITS },
	{ cue_hush }, { cue_arrive, CAST_ELDER }, { cue_home, CAST_ELDER },
	/* ---- the map ---- */
	{ cue_scene, .words = "map" },
	{ cue_song }, { cue_slide }, { cue_lights, 5, 40, 90, ALL }, { cue_walk, CAST_DAD, 1, 18, .way = dad_middle }, { cue_arrive, CAST_DAD }, { cue_turn, CAST_DAD, 4 },
	{ cue_say, .words = keynote_next }, { cue_hush }, { cue_wait, .a = 40 },
	{ cue_slide, .a = SLIDE_MAP }, { cue_sound, .a = BN6_SOUND_RANK_UP }, { cue_wait, .a = 70 },
	{ cue_say, .words = keynote_map },
	{ cue_box, .a = 1 }, { cue_song, .a = BN6_SONG_EXPO }, { cue_lights, 12, KEYNOTE_DIM, ALL, ALL }, { cue_clap, .a = 256 }, { cue_crowd, .a = CROWD_WILD },
	{ cue_box, .a = 2 }, { cue_hop, CAST_PROG, 9, 8 },
	{ cue_box, .a = 3 }, { cue_clap }, { cue_crowd, .a = CROWD_SITS },
	{ cue_box, .a = 4 }, { cue_song }, { cue_slide, .a = SLIDE_WHO }, { cue_sound, .a = BN6_SOUND_BEEP },
	{ cue_hush }, { cue_crowd, .a = CROWD_LOOKS_BACK }, { cue_lights, 6, 120, ALL, ALL }, { cue_view, .a = 100, .b = 112, .c = 60 }, { cue_wait, .a = 110 },
	{ cue_say, .words = keynote_back_row }, { cue_hush }, { cue_wait, .a = 50 }, { cue_crowd, .a = CROWD_SITS },
	/* ---- MegaMan's colours ---- */
	{ cue_scene, .words = "colours" },
	{ cue_slide }, { cue_song, .a = BN6_SONG_EXPO }, { cue_lights, 8, KEYNOTE_DIM, ALL, ALL }, { cue_view, .a = 0, .b = -12, .c = 24 },
	{ cue_walk, CAST_DAD, 1, 18, .way = dad_left }, { cue_arrive, CAST_DAD }, { cue_turn, CAST_DAD, 4 },
	{ cue_say, .words = keynote_megaman }, { cue_hush },
	{ cue_put, CAST_MEGAMAN, .way = &megaman_at }, { cue_beam, CAST_MEGAMAN, -1 }, { cue_wait, .a = 34 }, { cue_clap, .a = 256, .b = 90 }, { cue_crowd, .a = CROWD_CHEERS },
	{ cue_say, .words = keynote_blue },
	{ cue_box, .a = 3 }, { cue_slide, .a = SLIDE_COLOURS }, { cue_clap, .a = 200, .b = 150 }, { cue_crowd, .a = CROWD_CHEERS },
	WEARS(RED, INK), WEARS(YELLOW, INK), WEARS(GREEN, INK), WEARS(PURPLE, PURPLE), WEARS(ORANGE, INK), WEARS(PINK, PINK),
	{ cue_hush },
	{ cue_say, .words = keynote_pink }, { cue_hush },
	/* ---- a virus ---- */
	{ cue_scene, .words = "virus" },
	{ cue_song }, { cue_slide }, { cue_lights, 6, KEYNOTE_DIM, 150, 150 }, { cue_view, .a = 0, .b = -12, .c = 24 }, { cue_walk, CAST_DAD, 1, 18, .way = dad_aside }, { cue_wait, .a = 46 },
	{ cue_put, CAST_VIRUS, .way = &virus_at }, { cue_virus, .a = 110 }, { cue_sound, .a = BN6_SOUND_FALL }, { cue_wait, .a = 24 },
	{ cue_crowd, .a = CROWD_GASPS }, { cue_pose, CAST_MEGAMAN, BN6_OW_ANIM_STARTLED + DOWN_RIGHT }, { cue_hop, CAST_MEGAMAN, 8, 1 }, { cue_wait, .a = 44 },
	{ cue_say, .words = keynote_virus },
	{ cue_box, .a = 2 }, { cue_turn, CAST_MEGAMAN, 6 },
	{ cue_box, .a = 3 }, { cue_crowd, .a = CROWD_GASPS },
	{ cue_hush }, { cue_wait, .a = 64 },
	{ cue_song, .a = BN6_SONG_GOOD_TIMES }, { cue_lights, 12, KEYNOTE_DIM, ALL, ALL }, { cue_slide, .a = SLIDE_DEN },
	{ cue_say, .words = keynote_feed },
	{ cue_box, .a = 1 }, { cue_hop, CAST_VIRUS, 8, 4 }, { cue_turn, CAST_MEGAMAN, 4 },
	{ cue_box, .a = 2 }, { cue_clap, .a = 256, .b = 90 }, { cue_crowd, .a = CROWD_CHEERS },
	{ cue_hush }, { cue_walk, CAST_VIRUS, 1, 12, .way = virus_aside }, { cue_hop, CAST_VIRUS, 6, 4 },
	/* ---- the songs ---- */
	{ cue_scene, .words = "songs" },
	{ cue_say, .a = KEYNOTE_SONGS, .words = keynote_songs },
	{ cue_box, .a = 1 }, { cue_slide, .a = SLIDE_THOUSAND }, { cue_clap, .a = 220, .b = 80 }, { cue_crowd, .a = CROWD_DANCES },
	{ cue_box, .a = 2 }, { cue_song }, { cue_clap }, { cue_crowd, .a = CROWD_SITS },
	{ cue_box, .a = 3 }, { cue_song, .a = BN6_SONG_GOOD_TIMES }, { cue_slide, .a = SLIDE_COUNTED }, { cue_clap, .a = 220, .b = 80 }, { cue_crowd, .a = CROWD_DANCES },
	{ cue_hush }, { cue_view, .a = 0, .b = 50, .c = 30 }, { cue_wait, .a = 110 }, { cue_view, .a = 0, .b = -12, .c = 24 }, { cue_crowd, .a = CROWD_SITS },
	/* ---- Emblems ---- */
	{ cue_scene, .words = "emblems" },
	{ cue_slide, .a = SLIDE_EMBLEMS }, { cue_sound, .a = BN6_SOUND_INSTALLED }, { cue_wait, .a = 24 },
	{ cue_say, .a = KEYNOTE_EMBLEMS, .words = keynote_emblems },
	{ cue_box, .a = 1 }, { cue_clap, .a = 200, .b = 60 },
	{ cue_box, .a = 3 }, { cue_clap, .a = 256, .b = 160 }, { cue_crowd, .a = CROWD_WILD },
	{ cue_box, .a = 4 }, { cue_hop, CAST_YAI, 8, 8 },
	{ cue_hush }, { cue_crowd, .a = CROWD_SITS },
	/* ---- the Net Square ---- */
	{ cue_scene, .words = "square" },
	{ cue_slide }, { cue_view, .a = 0, .b = -12, .c = 14 }, { cue_song, .a = BN6_SONG_EXPO },
	{ cue_say, .words = keynote_square }, { cue_hush }, { cue_slide, .a = SLIDE_SQUARE },
	{ cue_put, CAST_HEEL, .way = &red_at }, { cue_turn, CAST_HEEL, 4 }, { cue_beam, CAST_HEEL, LOOK_CLASSIC, RED, INK }, { cue_wait, .a = 16 },
	{ cue_put, CAST_PROG_TOO, .way = &green_at }, { cue_turn, CAST_PROG_TOO, 4 }, { cue_beam, CAST_PROG_TOO, LOOK_CLASSIC, GREEN, INK }, { cue_wait, .a = 16 },
	{ cue_put, CAST_MICK, .way = &gold_at }, { cue_turn, CAST_MICK, 4 }, { cue_beam, CAST_MICK, LOOK_CLASSIC, YELLOW, INK }, { cue_wait, .a = 36 },
	{ cue_say, CAST_COUNT, .words = keynote_everybody },
	{ cue_box, .a = 1 }, { cue_face, .a = LOOK_CLASSIC, .b = RED, .c = INK }, { cue_hop, CAST_HEEL, 6, 2 },
	{ cue_box, .a = 2 }, { cue_face, .a = LOOK_CLASSIC, .b = GREEN, .c = INK }, { cue_hop, CAST_PROG_TOO, 6, 2 },
	{ cue_box, .a = 3 }, { cue_face, .a = LOOK_CLASSIC, .b = YELLOW, .c = INK }, { cue_hop, CAST_MICK, 6, 2 },
	{ cue_box, .a = 4 }, { cue_face, .a = LOOK_CLASSIC, .b = PINK, .c = PINK }, { cue_pose, CAST_MEGAMAN, BN6_OW_ANIM_KNEEL },
	{ cue_hush }, { cue_clap, .a = 256, .b = 90 }, { cue_beam_out, CAST_HEEL }, { cue_wait, .a = 8 }, { cue_beam_out, CAST_PROG_TOO }, { cue_wait, .a = 8 }, { cue_beam_out, CAST_MICK },
	{ cue_wait, .a = 34 }, { cue_home, CAST_HEEL }, { cue_home, CAST_PROG_TOO }, { cue_home, CAST_MICK }, { cue_turn, CAST_MEGAMAN, 4 },
	/* ---- and so much more ---- */
	{ cue_scene, .words = "more" },
	{ cue_slide, .a = SLIDE_SMALL },
	{ cue_say, .words = keynote_more },
	{ cue_box, .a = 1 }, { cue_clap, .a = 200, .b = 60 }, { cue_crowd, .a = CROWD_CHEERS },
	{ cue_hush }, { cue_fast, .a = 1 }, { cue_crowd, .a = CROWD_WILD }, { cue_clap, .a = 256 }, { cue_wait, .a = 330 }, { cue_fast }, { cue_clap }, { cue_crowd, .a = CROWD_SITS },
	{ cue_slide, .a = SLIDE_JACK }, { cue_wait, .a = 20 },
	{ cue_say, .words = keynote_bye },
	{ cue_box, .a = 1 }, { cue_clap, .a = 256 }, { cue_crowd, .a = CROWD_WILD },
	{ cue_box, .a = 2 }, { cue_slide, .a = SLIDE_NIGHT },
	{ cue_hush },
	/* ---- everybody goes home ---- */
	{ cue_scene, .words = "leave" },
	{ cue_wait, .a = 20 }, { cue_clap }, { cue_song }, { cue_beam_out, CAST_MEGAMAN }, { cue_walk, CAST_VIRUS, 3, 20, .way = virus_off }, { cue_hop, CAST_VIRUS, 6, 9 },
	{ cue_lights, 5, ALL, ALL, 170 }, { cue_view, .a = 0, .b = 66, .c = 50 }, { cue_crowd, .a = CROWD_LEAVES }, { cue_seated }, { cue_show, CAST_VIRUS },
	{ cue_wait, .a = 30 }, { cue_slide }, { cue_lights, 5, 30, 50, ALL }, { cue_walk, CAST_DAD, 1, 14, .way = dad_middle }, { cue_view, .a = 0, .b = -12, .c = 50 },
	{ cue_arrive, CAST_DAD }, { cue_wait, .a = 20 }, { cue_turn, CAST_DAD, 5 }, { cue_wait, .a = 40 }, { cue_turn, CAST_DAD, 3 }, { cue_wait, .a = 40 },
	/* ---- one more thing ---- */
	{ cue_scene, .words = "thing" },
	{ cue_say, .words = keynote_one_more }, { cue_box, .a = 1 }, { cue_slide, .a = SLIDE_THING }, { cue_hush }, { cue_wait, .a = 24 },
	{ cue_crowd, .a = CROWD_RETURNS }, { cue_song, .a = BN6_SONG_PAVILION }, { cue_lights, 6, 110, ALL, ALL }, { cue_view, .a = 0, .b = 66, .c = 20 }, { cue_seated },
	{ cue_clap, .a = 256, .b = 140 }, { cue_crowd, .a = CROWD_CHEERS }, { cue_wait, .a = 60 }, { cue_lights, 6, KEYNOTE_DIM, ALL, ALL },
	{ cue_view, .a = 0, .b = -12, .c = 24 }, { cue_wait, .a = 24 }, { cue_turn, CAST_MEGAMAN, 4 }, { cue_put, CAST_MEGAMAN, .way = &megaman_at }, { cue_beam, CAST_MEGAMAN, -1 }, { cue_wait, .a = 34 },
	/* ---- the Data Capsule ---- */
	{ cue_scene, .words = "capsule" },
	{ cue_say, .words = keynote_look_up }, { cue_hush }, { cue_slide },
	{ cue_crowd, .a = CROWD_LOOKS_UP }, { cue_turn, CAST_DAD, 0 }, { cue_turn, CAST_MEGAMAN, 0 }, { cue_wait, .a = 24 },
	{ cue_capsule, .a = CAPSULE_SHOW_REST }, { cue_sound, .a = BN6_SOUND_RANK_UP }, { cue_wait, .a = 76 }, { cue_crowd, .a = CROWD_SITS },
	{ cue_say, .words = keynote_capsule },
	{ cue_box, .a = 2 }, { cue_slide, .a = SLIDE_CAPSULE }, { cue_clap, .a = 256, .b = 100 }, { cue_crowd, .a = CROWD_CHEERS },
	{ cue_box, .a = 3 }, { cue_capsule, .a = CAPSULE_SHOW_NEWS }, { cue_sound, .a = BN6_SOUND_APPEAR },
	{ cue_box, .a = 4 }, { cue_capsule, .a = CAPSULE_SHOW_OPEN }, { cue_wait, .a = CAPSULE_SHOW_NEXT }, { cue_song, .a = KEYNOTE_NEXT_SONG }, { cue_crowd, .a = CROWD_DANCES },
	{ cue_box, .a = 5 }, { cue_capsule, .a = CAPSULE_SHOW_SHUT }, { cue_crowd, .a = CROWD_SITS },
	{ cue_box, .a = 6 }, { cue_clap, .a = 256, .b = 160 }, { cue_crowd, .a = CROWD_WILD },
	{ cue_hush }, { cue_wait, .a = 40 }, { cue_crowd, .a = CROWD_SITS },
	/* ---- the price ---- */
	{ cue_scene, .words = "price" },
	{ cue_slide, .a = SLIDE_PRICE },
	{ cue_say, .words = keynote_price },
	{ cue_box, .a = 3 }, { cue_slide, .a = SLIDE_FREE }, { cue_sound, .a = BN6_SOUND_GOT }, { cue_clap, .a = 256, .b = 120 }, { cue_crowd, .a = CROWD_CHEERS },
	{ cue_box, .a = 4 }, { cue_hop, CAST_YAI, 9, 6 },
	{ cue_box, .a = 6 }, { cue_song }, { cue_clap }, { cue_crowd, .a = CROWD_SITS },
	{ cue_hush }, { cue_wait, .a = 64 },
	{ cue_say, .words = keynote_please },
	{ cue_box, .a = 2 }, { cue_capsule, .a = -1 }, { cue_song, .a = BN6_SONG_EXPO }, { cue_slide, .a = SLIDE_PET }, { cue_clap, .a = 256 }, { cue_crowd, .a = CROWD_WILD },
	{ cue_hush }, { cue_view, .a = 0, .b = 40, .c = 40 }, { cue_wait, .a = 100 },
	/* ---- and Lan ---- */
	{ cue_scene, .words = "homework" },
	{ cue_song }, { cue_clap }, { cue_slide }, { cue_crowd, .a = CROWD_SITS }, { cue_lights, 6, 40, 70, ALL }, { cue_view, .a = 0, .b = -12, .c = 24 }, { cue_wait, .a = 40 },
	{ cue_say, .words = keynote_lan }, { cue_hush },
	{ cue_turn, CAST_DAD, 4 }, { cue_turn, CAST_MEGAMAN, 4 }, { cue_lights, 0, 150, ALL, ALL }, { cue_view, .a = 0, .b = 58, .c = 1 }, { cue_crowd, .a = CROWD_FACES_US }, { cue_wait, .a = 50 },
	{ cue_say, CAST_COUNT, .words = keynote_homework }, { cue_hush },
	{ cue_dark }, { cue_sound, .a = BN6_SOUND_BEEP }, { cue_wait, .a = 36 },
	{ NULL },
};
