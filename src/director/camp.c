/* camp.h: the beats of a scene played a frame at a time on BN6's engine.
 * Lan's object carries the camera, unseen: the room's people are our own
 * (camp_room.c), so nothing in BN6 moves while a scene is told. */
#include "camp.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "bn6.h"
#include "bn6_expression.h"
#include "camp_drawing.h"
#include "camp_dreamt.h"
#include "camp_screens.h"
#include "camp_stage.h"
#include "camp_way.h"
#include "camp_words.h"
#include "cinema.h"
#include "director.h"
#include "director_home.h"
#include "director_state.h"
#include "dream_land.h"
#include "emu.h"
#include "game.h"
#include "gamecall.h"
#include "lan_house.h"
#include "platform.h"
#include "talk.h"

int director_dev_story;
CampStage camp;

static void shots_shut(void) {
	camp.shot = SHOT_NONE;
	camp.making = camp.close = false;
	camp_aim_drop();
	camp_fall_drop();
	camp_areas_drop();
	camp_album_drop();
	camp_drawing_drop();
	camp_screen_drop();
}


void director_camp_shut(void) {
	shots_shut();
	camp_light_drop();
	memset(&camp, 0, sizeof camp);
	camp_way_drop();
	jack_in_shut();
}

enum {
	SKIP_STEP = 20,      /* of black, a frame, once START is pressed */
	HINT_FRAMES = 200,
	LET_IN = 3,          /* the frames till the game's own Lan is in the picture */
	PET_LIT = 220, PET_LOW = 100, PET_STEP = 8,   /* the PET's light: on, at its least as it rings, and its change a frame */
};

int camp_ease(int t, int len) {
	if (t >= len || len <= 0) return 256;
	if (t <= 0) return 0;
	int u = t * 256 / len;
	return u * u * (768 - 2 * u) / 65536;
}

bool camp_playing(void) { return camp.scene != CAMP_NONE; }
bool director_in_camp(void) { return camp_playing() || camp.room; }
bool director_camp_lights(void) { return camp.room || camp.here; }


/* (what its run began with outlives it) */
static void cleared(int scene, int then) { camp = (CampStage){ .scene = scene, .then = then, .opened = camp.opened }; }

bool camp_begin(int scene, int then, int way) {
	const CampBeat *beats = camp_beats(scene);
	if (!beats || beats[0].op != CB_ROOM) return false;
	cleared(scene, then);
	camp.light = beats[0].a == CAMP_NOW ? camp_hour() : beats[0].a;
	if (!camp_cast_install(scene)) { cleared(CAMP_NONE, then); return false; }
	camp_scene_begun(scene);
	camp.count = camp.past ? 0 : camp_count_before();
	camp_way_in(then, way);
	return true;
}

/* ---- the beats ---- */

/* A frame of a number's way */
static void ramp(CampRamp *r) { if (r->t < r->len) r->now = r->from + (r->to - r->from) * camp_ease(++r->t, r->len) / 256; }
static void ramp_to(CampRamp *r, int to, int frames) {
	*r = (CampRamp){ frames ? r->now : to, r->now, to, 0, frames };
}

/* The pictures' own sounds: a floor fallen through, a file opened, a letter
 * of a name or typed, a hop of the light's, a page, one it lets go of, a
 * line it begins, a blip's note, a layer less */
static void screens_tick(void) {
	int row = ++camp.page_t - CAMP_FILE_FROM, letter = ++camp.wall_t;
	++camp.row_t;
	if (camp.shot == SHOT_FALLS && camp_fall_passes(camp.shot_t)) camp_sound(BN6_SOUND_PASSES);
	if (camp.page == PAGE_FILES && row >= 0 && row % CAMP_FILE_FRAMES == 0 && row / CAMP_FILE_FRAMES < CAMP_FILES) camp_sound(BN6_SOUND_CURSOR);
	if (camp.wall == WALL_NAME && letter % CAMP_LETTER_FRAMES == 0 && letter / CAMP_LETTER_FRAMES < CAMP_BLOCKS) camp_sound(BN6_SOUND_CURSOR);
	if (camp_typed_key() || camp_typed_step() || camp_started_key() || camp_door_lets_go() || camp_drawing_strokes()) camp_sound(BN6_SOUND_TYPE);
	if (camp_album_lands()) camp_sound(BN6_SOUND_CURSOR);
	if (camp_screen_ping() || camp_deep_passes()) camp_sound(BN6_SOUND_PING);
}

static void clocks(void) {
	++camp.time;
	if (camp.hour_t > 0) --camp.hour_t;
	if (camp.hint > 0 && camp.black < 256) --camp.hint;
	if (camp.shake > 0) --camp.shake;
	if (camp.copy_len) ++camp.copy_t;
	if (camp.shot) ++camp.shot_t;
	if (camp.shot == SHOT_AIMS) ++camp.aimed;
	if (camp.twitch > 0) --camp.twitch;
	if (camp.count_t < camp.count_len)
		camp.count = camp.count_from + (camp.count_to - camp.count_from) * ++camp.count_t / camp.count_len;
	camp.alarm += camp.alarm < camp.alarm_to ? 2 : camp.alarm > camp.alarm_to ? -2 : 0;
	if (abs(camp.alarm - camp.alarm_to) < 2) camp.alarm = camp.alarm_to;
	ramp(&camp.cut);
	ramp(&camp.city);
	ramp(&camp.lamp);
	ramp(&camp.deep);
	ramp(&camp.lull);
	camp_song_tick();
	screens_tick();
	/* (one of the three: the album has the area among its pages, and what is drawn shows neither) */
	if (camp_in_lab() && (camp.scene == CAMP_ALBUM || camp.scene == CAMP_DOOR)) camp_album_make();
	else if (camp_in_lab() && camp.scene == CAMP_DREW) camp_drawing_make();
	else if (camp_in_lab() && camp.scene < CAMP_SCENES) camp_areas_make();
	if (camp.making) camp.making = !camp_aim_make() || !camp_fall_make();
}

/* Lan's morning: himself, his PET's light, which comes and goes softly
 * while it rings, and the day */
static void morning_tick(void) {
	++camp.lan_t;
	int glow = camp.pet == PET_ON ? PET_LIT : camp.pet == PET_RINGS ? PET_LOW + camp_breath(++camp.pet_t * 2) * (256 - PET_LOW) / 256 : 0;
	int off = glow - camp.pet_glow;
	camp.pet_glow += off > PET_STEP ? PET_STEP : off < -PET_STEP ? -PET_STEP : off;
	ramp(&camp.dawn);
	ramp(&camp.own);
}

static bool say(int line) {
	if (camp.t) return !talk_busy();
	camp.line = line;
	/* (its box not to be opened: the scene goes on without it) */
	return !talk_start(camp_line(line), FACE_CAMP_MAN);
}

static void count_to(int percent, int frames) {
	int to = percent == CAMP_JUMP ? camp_count_fallen() : percent;
	camp.count_from = camp.count;
	camp.count_to = to > camp.count ? to : camp.count;   /* (it never goes back) */
	camp.count_len = frames;
	camp.count_t = 0;
	if (!frames) camp.count = camp.count_to;
}

static void shoot(int shot, int frames) {
	if (shot == SHOT_DREAMS) dream_land_open();
	else if (shot) camp.black = 0;   /* (a shot begins at once; what falls asleep, and wakes, does so in the dark) */
	camp.shot = shot;
	camp.shot_t = 0;
	camp.shot_len = frames;
	if (shot == SHOT_AIMS) camp.aimed = 0;
	if (shot == SHOT_FALLS) camp_aim_drop();
}

/* The lab's screens and its light */
static bool screens_set(const CampBeat *b) {
	switch (b->op) {
	case CB_WALL: camp.wall = b->a; camp.wall_t = b->b; break;
	case CB_CLOSE: camp.close = b->a; break;
	case CB_SPEAKS: camp.speaks = b->a; break;
	case CB_COUNT: count_to(b->a, b->b); break;
	case CB_TWITCH: camp.twitch = b->a; break;
	case CB_GROWS: camp.grown = true; break;
	case CB_DEEP: ramp_to(&camp.deep, (b->a == CAMP_JUMP ? camp_stands_on() : b->a) * 16, b->b); break;
	case CB_HALT: camp.halted = b->a; break;
	case CB_ALARM: camp.alarm_to = b->a; if (b->b) camp.alarm = b->a; break;
	case CB_CUT: ramp_to(&camp.cut, b->a, b->b); break;
	case CB_CITY: ramp_to(&camp.city, b->a, b->b); break;
	case CB_LAMP: ramp_to(&camp.lamp, (b->a == CAMP_NOW ? camp.light >= HOME_EVENING : b->a) * 256, b->b); break;
	case CB_PAGE: camp.page = b->a; camp.page_t = camp.rows = 0; break;
	case CB_ROWS: camp.rows = b->a; camp.row_t = 0; break;
	case CB_HOUR: camp.hour = b->a; camp.hour_t = CAMP_HOUR_FRAMES; break;
	default: return false;
	}
	return true;
}

/* The light in Lan's room at the run's hour */
static int day_now(void) {
	static const int16_t by_hour[] = { [HOME_MORNING] = 256, [HOME_AFTERNOON] = 256, [HOME_EVENING] = 90, [HOME_NIGHT] = 0 };
	return by_hour[camp_hour()];
}

static void set(const CampBeat *b) {
	if (camp_cast_beat(b) || screens_set(b)) return;
	switch (b->op) {
	case CB_SONG: camp_song(b->a); break;
	case CB_FADE: camp_song_fade(b->a); break;
	case CB_SOUND: camp_sound(b->a); break;
	case CB_SHAKE: camp.shake = camp.shake_len = b->a; camp.shake_by = b->b; break;
	case CB_COPY_TURN: camp.copy_face = b->a; break;
	case CB_SHOT: shoot(b->a, b->b); break;
	case CB_LAN: camp.lan = b->a; camp.lan_t = 0; break;
	case CB_RING: camp.pet = b->a; camp.pet_t = 0; break;
	case CB_DAWN: ramp_to(&camp.dawn, b->a == CAMP_NOW ? day_now() : b->a, b->b); break;
	case CB_OWN: ramp_to(&camp.own, b->a, b->b); break;
	case CB_LULL: ramp_to(&camp.lull, b->a, b->b); break;
	default: break;
	}
}

/* The run's card as any other run's end has it on the title, before the
 * scene goes on to what it does not say */
static bool result(int song) {
	if (!camp.result) {
		set(&(CampBeat){ CB_SONG, song, 0, 0 });
		title_summary_open(false);
		camp.result = true;
		camp.black = 0;
	}
	return title_summary_update();
}

/* It is closed, and stays: then its best layer goes on past where the run
 * ended, faster and faster, until it is all there is to see, and cut off */
static bool runs_on(void) {
	enum { STILL = 50, DARK_FROM = 14, DARK = 60, HEARD_EACH = 10, LAST = 124, CLOSES = 20 };
	const float grows = 32;
	if (!camp.result) return true;
	if (camp.brief) { camp.skip = true; return false; }
	int t = ++camp.runs_on - STILL;
	if (t < 0) return false;
	int past = (int)expf((float)t / grows), was = t ? (int)expf((float)(t - 1) / grows) : 0;
	title_summary_run_on(past);
	if (past != was && (past < HEARD_EACH || t % 3 == 0)) camp_sound(BN6_SOUND_CURSOR);
	camp.black = camp_ease(t - DARK_FROM, DARK);
	if (t < LAST && (t < CLOSES || !(btn_pressed(BTN_A) || btn_pressed(BTN_START)))) return false;
	camp.result = false;
	return true;
}

/* Whether the beat under way is done, `t` frames in */
static bool done(const CampBeat *b) {
	switch (b->op) {
	case CB_ROOM: case CB_NEST: case CB_HOME: case CB_HOUSE: return camp_way_goes(b);
	case CB_RESULT: return camp.then != CAMP_TO_TITLE || result(b->a);
	case CB_RUNS_ON: return runs_on();
	case CB_SHOWN: return camp.shot_t >= camp.shot_len;
	case CB_LIGHT: camp.black = 256 - camp_ease(camp.t, b->a); return camp.t >= b->a;
	case CB_DARK: camp.white = false; camp.black = camp_ease(camp.t, b->a); return camp.t >= b->a;
	case CB_DREAMS: return dream_land_frame();
	case CB_WAIT: return camp.t >= b->a;
	case CB_SAY: return say(b->a);
	case CB_THERE: return camp.t && !camp_cast_busy();
	case CB_BREATH: return !(camp.time & 127);
	case CB_GONE: return camp_typed_gone();
	case CB_CARD:
		if (!camp.past && !b->c) return true;
		camp.card = b->a;
		camp.card_t = camp.t;
		camp.card_len = camp.t < b->b ? b->b : 0;
		return camp.t >= b->b;
	case CB_COPY: if (!camp.t) { camp.copy_t = 0; camp.copy_len = b->a; } return camp.t >= b->a;
	default: set(b); return true;
	}
}

/* ---- its end ---- */

/* BN6's chat box shut as its script's end shuts it (bn6f chatbox_E6_end) */
static void chat_shut(void) {
	if (!emu_read8(BN6_CHATBOX)) return;
	emu_write32(BN6_CHATBOX_FLAGS, emu_read32(BN6_CHATBOX_FLAGS) & ~0xC8u);
	emu_write8(BN6_CHATBOX, 0);
	emu_write8(BN6_CHATBOX_STATE, 0);
}

int camp_count_of(int scene) {
	int most = 0;
	for (const CampBeat *b = camp_beats(scene); b->op != CB_END; ++b) {
		int to = b->op != CB_COUNT ? 0 : b->a == CAMP_JUMP ? camp_count_fallen() : b->a;
		if (to > most) most = to;
	}
	return most;
}

/* The count the scene leaves on the wall, what of it went unseen too */
static int count_left(void) {
	int is = camp.count > camp.count_to ? camp.count : camp.count_to, most = camp_count_of(camp.scene);
	return is > most ? is : most;
}

static void quiet(void) {
	chat_shut();
	talk_reset();
	cinema_reset();
}

/* The scene over, and Lan stands where he is: the player has him from here */
static void stay(void) {
	camp.gone = true;
	camp.pet_glow = 0;
	if (camp.skip) set(&(CampBeat){ CB_SONG, LAN_HOUSE_SONG, 0, 0 });
}

/* ... in that morning's light, the call heard */
static void stay_morning(void) {
	camp.morning = true;
	ramp_to(&camp.dawn, 256, 0);
	D.intro_said = !camp_story_more_to_say();
	stay();
}

/* A scene that begins where the game stands, the picture as dark as it is:
 * his nap, in his room and in BN6's own light, and what he dreams, which
 * begins there however far off he was */
static void begins_here(int scene) {
	int place = scene == CAMP_NAP ? AT_HOME : camp.place, black = scene == CAMP_NAP ? 0 : 256;
	bool white = camp.shot == SHOT_FALLS && !camp.skip;
	shots_shut();
	if (black) set(&(CampBeat){ CB_SONG, CAMP_HUSH, 0, 0 });
	cleared(scene, CAMP_STAYS);
	camp.black = black;
	camp.white = white;
	camp.begun = true;
	camp.light = home_hour();
	camp.dawn.now = day_now();
	camp.own.now = 256;
	camp.lan = LAN_HERE;
	camp.lan_t = LAN_PUT;
	camp_way_here(place);
	cinema_reset();
	cinema_input(CINEMA_HOLD);
	camp.beat = camp_beats(scene)[0].op == CB_ROOM && !camp_way_fed();   /* (the lab's, where it is rehearsed) */
}

void camp_nap(void) {
	dream_land_asleep();
	begins_here(CAMP_NAP);
}

/* Asleep, or a dream over: what he dreams next. And from there into that
 * one, or awake beside his bed. False for any other scene's end. */
static bool dreams_on(void) {
	if (camp.scene != CAMP_DREAMS) {
		if (camp.scene != CAMP_NAP && camp.then != CAMP_TO_DREAM) return false;
		begins_here(CAMP_DREAMS);
		return true;
	}
	int next = camp.skip ? CAMP_NONE : dream_land_picked();
	if (next && camp_begin(next, CAMP_TO_DREAM, CAMP_AT_ONCE)) return true;
	if (next) { begins_here(CAMP_DREAMS); return true; }
	if (!camp.skip && dream_land_last() && camp_story_told_by()) camp_story_note(NOTE_TOLD_BY);
	shots_shut();
	camp.scene = CAMP_NONE;
	camera_focus(0, 0, 0);
	stay();
	return true;
}

/* The scene over: on to where it leads, the picture dark until the game is
 * there (camp_see) */
static void leave(void) {
	quiet();
	camp_lan_shown(true);
	if (dreams_on()) return;
	int scene = camp.scene, count = count_left();
	camp.scene = CAMP_NONE;
	camp.back = 0;
	camp.white = camp.shot == SHOT_FALLS && !camp.skip;
	camp.result = false;
	shots_shut();
	camera_focus(0, 0, 0);
	camp_scene_told(scene, count);
	if ((scene == CAMP_OPENING || scene == CAMP_STOPPED) && camp.place == AT_HOME && !camp.past) { stay_morning(); return; }
	camp.black = 256;
	set(&(CampBeat){ CB_SONG, CAMP_HUSH, 0, 0 });
	if (camp.then == CAMP_TO_ROOM) home_to_room();
	else if (camp.then == CAMP_BACK) camp_way_back();
	else {
		/* (the short net's end has had the run's card, and is what the title comes out of) */
		title_summary = scene != CAMP_ENDING;
		title_arrival = title_summary ? TITLE_PLAIN : camp.white ? TITLE_FROM_WHITE : TITLE_FROM_BLACK;
		scene_set(&scene_title);
	}
}

/* START: on to the scene's next part, or to its end */
static bool part_begins(const CampBeat *b) { return b->op == CB_RESULT || (b->op == CB_HOME && b->a); }
static void skipped(void) {
	const CampBeat *b = camp_beats(camp.scene);
	int at = camp.beat;
	while (b[at].op != CB_END && !part_begins(&b[at])) ++at;
	if (b[at].op == CB_END || camp_at_lans()) { leave(); return; }
	quiet();
	cinema_input(CINEMA_HOLD);
	set(&(CampBeat){ CB_SONG, CAMP_HUSH, 0, 0 });
	camp.skip = false;
	camp.brief = camp.past && b[at].op == CB_RESULT;
	camp.hint = HINT_FRAMES;
	camp.beat = at;
	camp.t = 0;
}

static void beats(void) {
	const CampBeat *b = camp_beats(camp.scene);
	for (int most = 24; most-- > 0 && camp_playing();) {
		const CampBeat *now = &b[camp.beat];
		if (now->op == CB_END || (now->op == CB_UNTOLD && camp_knew(now->a)) || (now->op == CB_WAKES && dream_land_picked())) {
			/* (that night looked back on goes dark before today, or white; and so does a dream) */
			if ((camp.past || camp_dreamt()) && camp.black < 256 && camp.shot != SHOT_FALLS) camp.skip = true;
			else leave();
			return;
		}
		if (now->op == CB_SAY && !camp.t && !camp_line(now->a)) { camp.beat += 1 + now->b; continue; }
		if (!done(now)) { ++camp.t; return; }
		++camp.beat;
		camp.t = 0;
	}
}

bool camp_frame(void) {
	if (!camp_playing()) {
		if (camp.morning) ++camp.time;   /* (what its window shows goes on) */
		camp_way_lan_back();
		return false;
	}
	if (camp_way_going()) return true;
	if (camp_in_lab()) camp_room_frame();
	camp_lan_shown(camp.place == AT_HOME && camp.lan == LAN_HERE && camp.lan_t >= LAN_PUT - LET_IN);
	if (!camp.begun) {
		camp.begun = true;
		camp.black = 256;
		camp.hint = HINT_FRAMES;
		cinema_reset();   /* (the note and the card of where MegaMan was stay there) */
		cinema_input(CINEMA_HOLD);
	}
	talk_update();
	if (!talk_busy() && cinema_input_mode() != CINEMA_HOLD) cinema_input(CINEMA_HOLD);
	clocks();
	morning_tick();
	if (!camp.skip) beats();
	else if ((camp.black += SKIP_STEP) >= 256) { camp.black = 256; skipped(); }
	if (!camp_playing() || !camp_here()) return true;
	if (camp_in_lab() || camp.place == AT_HOUSE) camp_people_tick();
	camp_camera_tick();
	return true;
}

static uint32_t down;   /* a scene's last frame's keys, those of them still held */

uint32_t camp_keys(uint32_t keys) {
	uint32_t pressed = keys & ~down;
	down = keys;
	if (!camp.here || !camp.begun || camp.result || dream_land_up()) return 0;   /* (the run's card reads its own, and so does Dream Land) */
	if (pressed & KEY_START) camp.skip = true;
	else if (pressed & ~(uint32_t)(KEY_A | KEY_B)) camp.hint = HINT_FRAMES;
	return keys & ~(uint32_t)KEY_START;
}

uint32_t camp_keys_after(uint32_t keys) {
	down &= keys;
	/* (off the map the black after a scene stays: the PET stood open under it, and only B brought the picture back) */
	return keys & ~((down & KEY_START) | (camp.black ? KEY_START | KEY_R : 0));
}
