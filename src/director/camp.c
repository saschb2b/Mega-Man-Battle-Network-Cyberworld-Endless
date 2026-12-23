/* camp.h: the beats of a scene played a frame at a time on BN6's engine.
 * Lan's object carries the camera, unseen: the room's people are our own
 * (camp_room.c), so nothing in BN6 moves while a scene is told. */
#include "camp.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "bn6.h"
#include "bn6_expression.h"
#include "bn6_fields.h"
#include "bn6_pet.h"
#include "camp_stage.h"
#include "camp_words.h"
#include "cinema.h"
#include "director.h"
#include "director_home.h"
#include "director_state.h"
#include "emu.h"
#include "game.h"
#include "gamecall.h"
#include "lan_house.h"
#include "mapslot.h"
#include "platform.h"
#include "talk.h"
#include "text.h"

int director_dev_story, director_dev_told;
CampStage camp;

static void shots_shut(void) {
	camp.shot = SHOT_NONE;
	camp.making = false;
	camp_aim_drop();
	camp_fall_drop();
}

void director_camp_shut(void) {
	shots_shut();
	memset(&camp, 0, sizeof camp);
	jack_in_shut();
}

static const int sprite_of[CAMP_CREW] = { 0x25, 0x30, 0x36, 0x30 };
#define OFF_STAGE -2000   /* a place no camera sees */
/* the GBA's: the scroll of the map's layer, and the first palette colour, shown where no layer is */
#define SCROLL_X  0x04000014u
#define SCROLL_Y  0x04000016u
#define BACKDROP  0x05000000u
enum {
	SETTLE = 12,         /* frames in the room before anything shows */
	HOP_FRAMES = 16,
	OUT_FRAMES = 24,     /* the picture going dark on the way there, and back up after it */
	BACK_FRAMES = 20,
	SKIP_STEP = 20,      /* of black, a frame, once START is pressed */
	HINT_FRAMES = 200,
	STEP = 14,           /* a walk's 16ths of a unit a frame, BN6's people's pace */
	LET_IN = 3,          /* the frames till the game's own Lan is in the picture */
	PET_LIT = 220, PET_LOW = 100, PET_STEP = 8,   /* the PET's light: on, at its least as it rings, and its change a frame */
};

/* where MegaMan stood as it began (CAMP_BACK) */
static struct { int group, number, x, y, z, face; } from;

int camp_ease(int t, int len) {
	if (t >= len || len <= 0) return 256;
	if (t <= 0) return 0;
	int u = t * 256 / len;
	return u * u * (768 - 2 * u) / 65536;
}

bool camp_playing(void) { return camp.scene != CAMP_NONE; }
bool director_in_camp(void) { return camp_playing() || camp.room; }

static bool map_is(int group, int number) { return emu_read8(BN6_MAP_GROUP) == group && emu_read8(BN6_MAP_NUMBER) == number; }
static bool place_here(void) {
	if (camp.place == AT_HOME) return map_is(LAN_HOUSE_GROUP, LAN_ROOM);
	return camp.place == AT_NEST ? map_is(D.group, D.number) : camp_room_here();
}
/* (the lab's room is the game's map, the copy in the dark drawn over it) */
static bool in_lab(void) { return camp.place == AT_LAB || camp.place == AT_DARK; }
bool camp_here(void) { return camp_playing() && !camp.out && on_map() && place_here(); }

const char *director_place_name(void) { return camp_playing() && in_lab() ? camp_word(READ_CAMP) : home_place_name(); }

/* ---- the room ---- */

static bool install(void) {
	CampActor cast[CAMP_CREW];
	for (int i = 0; i < CAMP_CREW; ++i) cast[i] = (CampActor){ sprite_of[i], OFF_STAGE, OFF_STAGE, 3 };
	return camp_room_install(camp.light, cast, CAMP_CREW);
}

/* Lan's object out of the picture: the bit BN6's own scenes clear (bn6f
 * MakeOWPlayerInvisible), again each frame, as entering a map sets it */
static void lan_shown(bool on) {
	uint8_t flags = emu_read8(BN6_PLAYER);
	emu_write8(BN6_PLAYER, on ? flags | BN6_OBJECT_VISIBLE : flags & (uint8_t)~BN6_OBJECT_VISIBLE);
	/* (his PET's icon in the corner with him) */
	emu_write8(BN6_PET_CORNER, on ? BN6_PET_CORNER_SHOWN : BN6_PET_CORNER_NONE);
}

/* The game on its way to the room, the picture black till it is there */
static void enter_room(void) {
	camp.black = 256;
	emu_warp(CAMP_GROUP, CAMP_NUMBER, 0, 0, 1);
}

bool camp_begin(int scene, int then, int way) {
	const CampBeat *beats = camp_beats(scene);
	if (!beats || beats[0].op != CB_ROOM) return false;
	memset(&camp, 0, sizeof camp);
	camp.light = beats[0].a == CAMP_NOW ? home_hour() : beats[0].a;
	if (!install()) return false;
	from.group = emu_read8(BN6_MAP_GROUP);
	from.number = emu_read8(BN6_MAP_NUMBER);
	from.x = bn6_player_x();
	from.y = bn6_player_y();
	from.z = bn6_player_z();
	from.face = emu_read8(BN6_PLAYER_FACING);
	camp.scene = scene;
	camp.then = then;
	camp_scene_begun(scene);
	camp.count = camp.past ? 0 : camp_count_before();
	emblem_popup_close();   /* (it would stand still over the scene) */
	if (way == CAMP_FADE) { camp.out = OUT_FRAMES; cinema_input(CINEMA_HOLD); }
	else if (way == CAMP_BY_EXIT) mapslot_exit_to(CAMP_GROUP, CAMP_NUMBER, 0, 0, 1);
	else enter_room();
	return true;
}

/* ---- the beats ---- */

static void people(void) {
	for (int i = 0; i < CAMP_CREW; ++i) {
		int dx = camp.who[i].gx - camp.who[i].x, dy = camp.who[i].gy - camp.who[i].y, z = 0;
		bool walks = dx || dy;
		if (walks) {
			/* (along one of the room's two ways at a time, as BN6's people walk) */
			int *v = dx ? &camp.who[i].x : &camp.who[i].y, d = dx ? dx : dy, step = abs(d) < STEP ? abs(d) : STEP;
			camp.who[i].face = dx ? (dx > 0 ? 1 : 5) : dy > 0 ? 3 : 7;
			*v += d > 0 ? step : -step;
		}
		if (camp.who[i].hop) {
			int t = HOP_FRAMES - camp.who[i].hop--;
			z = t * (HOP_FRAMES - t) / 8;
		}
		camp_actor_set(i, camp.who[i].x / 16, camp.who[i].y / 16, z, camp.who[i].face + (walks ? 8 : 0));
		camp.who[i].walks = walks;
	}
}

static void camera(void) {
	if (camp.pan_t < camp.pan) {
		int k = camp_ease(++camp.pan_t, camp.pan);
		camp.cam_x = camp.from_x + (camp.to_x - camp.from_x) * k / 256;
		camp.cam_y = camp.from_y + (camp.to_y - camp.from_y) * k / 256;
	}
	camera_focus(camp.cam_x, camp.cam_y, 256);
}

static void sound(int id) { game_call_then_update(BN6_PLAY_SOUND, (uint32_t)id, 0); }

/* The pictures' own sounds: a floor fallen through, a file opened, a letter
 * of the name */
static void screens_tick(void) {
	int row = ++camp.page_t - CAMP_FILE_FROM, letter = ++camp.wall_t;
	if (camp.shot == SHOT_FALLS && camp_fall_passes(camp.shot_t)) sound(BN6_SOUND_PASSES);
	if (camp.page == PAGE_FILES && row >= 0 && row % CAMP_FILE_FRAMES == 0 && row / CAMP_FILE_FRAMES < CAMP_FILES) sound(BN6_SOUND_CURSOR);
	if (camp.wall == WALL_NAME && letter % CAMP_LETTER_FRAMES == 0 && letter / CAMP_LETTER_FRAMES < CAMP_BLOCKS) sound(BN6_SOUND_CURSOR);
}

static void clocks(void) {
	++camp.time;
	if (camp.hour_t > 0) --camp.hour_t;
	if (camp.hint > 0 && camp.black < 256) --camp.hint;
	if (camp.copy_len) ++camp.copy_t;
	if (camp.shot) ++camp.shot_t;
	if (camp.shot == SHOT_AIMS) ++camp.aimed;
	if (camp.count_t < camp.count_len)
		camp.count = camp.count_from + (camp.count_to - camp.count_from) * ++camp.count_t / camp.count_len;
	camp.alarm += camp.alarm < camp.alarm_to ? 2 : camp.alarm > camp.alarm_to ? -2 : 0;
	if (abs(camp.alarm - camp.alarm_to) < 2) camp.alarm = camp.alarm_to;
	screens_tick();
	if (camp.making) camp.making = !camp_aim_make() || !camp_fall_make();
}

/* Lan's morning: himself, his PET's light, which comes and goes softly
 * while it rings, and the day */
static void morning_tick(void) {
	++camp.lan_t;
	int glow = camp.pet == PET_ON ? PET_LIT : camp.pet == PET_RINGS ? PET_LOW + camp_breath(++camp.pet_t * 2) * (256 - PET_LOW) / 256 : 0;
	int off = glow - camp.pet_glow;
	camp.pet_glow += off > PET_STEP ? PET_STEP : off < -PET_STEP ? -PET_STEP : off;
	if (camp.dawn_t < camp.dawn_len)
		camp.dawn = camp.dawn_from + (camp.dawn_to - camp.dawn_from) * camp_ease(++camp.dawn_t, camp.dawn_len) / 256;
}

static bool walking(void) {
	for (int i = 0; i < CAMP_CREW; ++i) if (camp.who[i].walks || camp.who[i].hop) return true;
	return false;
}

static bool say(int line) {
	if (camp.t) return !talk_busy();
	camp.line = line;
	/* (its box not to be opened: the scene goes on without it) */
	return !talk_start(camp_line(line), FACE_CAMP_MAN);
}

static void pan_to(int x, int y, int frames) {
	camp.from_x = camp.cam_x;
	camp.from_y = camp.cam_y;
	camp.to_x = x;
	camp.to_y = y;
	camp.pan = frames;
	camp.pan_t = 0;
	if (!frames) { camp.cam_x = x; camp.cam_y = y; }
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
	camp.black = 0;
	camp.shot = shot;
	camp.shot_t = 0;
	camp.shot_len = frames;
	if (shot == SHOT_AIMS) camp.aimed = 0;
	if (shot == SHOT_FALLS) camp_aim_drop();
}

static void set(const CampBeat *b) {
	switch (b->op) {
	case CB_CAST:
		camp.who[b->a].x = camp.who[b->a].gx = b->b * 16;
		camp.who[b->a].y = camp.who[b->a].gy = b->c * 16;
		break;
	case CB_WALK: camp.who[b->a].gx = b->b * 16; camp.who[b->a].gy = b->c * 16; break;
	case CB_TURN: camp.who[b->a].face = b->b; break;
	case CB_HOP: camp.who[b->a].hop = HOP_FRAMES; break;
	case CB_PAN: pan_to(b->a, b->b, b->c); break;
	case CB_SONG:
		/* (the room's own named as playing while it was kept quiet: to_home) */
		emu_write8(BN6_SONG_PLAYING, 0xFF);
		game_call_then_update(BN6_PLAY_MUSIC, (uint32_t)b->a, 0);
		break;
	case CB_SOUND: sound(b->a); break;
	case CB_WALL: camp.wall = b->a; camp.wall_t = b->b; break;
	case CB_COUNT: count_to(b->a, b->b); break;
	case CB_HALT: camp.halted = b->a; break;
	case CB_ALARM: camp.alarm_to = b->a; if (b->b) camp.alarm = b->a; break;
	case CB_PAGE: camp.page = b->a; camp.page_t = 0; break;
	case CB_HOUR: camp.hour = b->a; camp.hour_t = CAMP_HOUR_FRAMES; break;
	case CB_SHAKE: cinema_shake(b->a, b->b); break;
	case CB_COPY_TURN: camp.copy_face = b->a; break;
	case CB_SHOT: shoot(b->a, b->b); break;
	case CB_LAN: camp.lan = b->a; camp.lan_t = 0; break;
	case CB_RING: camp.pet = b->a; camp.pet_t = 0; break;
	case CB_DAWN:
		camp.dawn_from = camp.dawn;
		camp.dawn_to = b->a;
		camp.dawn_len = b->b;
		camp.dawn_t = 0;
		break;
	default: break;
	}
}

/* A part of the scene begins, in its place: what the last one had on the
 * lab's screens and its floor is gone */
static void clear_to(int place) {
	camp.place = place;
	camp.black = 256;
	camp.page = PAGE_NONE;
	camp.alarm = camp.alarm_to = camp.hour_t = camp.copy_len = 0;
	for (int i = 0; i < CAMP_CREW; ++i) {
		memset(&camp.who[i], 0, sizeof camp.who[i]);
		camp.who[i].x = camp.who[i].gx = camp.who[i].y = camp.who[i].gy = OFF_STAGE * 16;
		camp.who[i].face = 3;
	}
}

/* To Lan's room, him in his bed: the game's own Lan stands beside it,
 * unseen till he is up. The room's song keeps out of it until the scene
 * plays it: BN6 starts none it takes for playing already. */
static void to_home(void) {
	clear_to(AT_HOME);
	camp.lan = LAN_ASLEEP;
	pan_to(CAMP_BESIDE_X, CAMP_BESIDE_Y, 0);
	camera_focus(0, 0, 0);
	emu_warp(LAN_HOUSE_GROUP, LAN_ROOM, CAMP_BESIDE_X, CAMP_BESIDE_Y, CAMP_BESIDE_FACE);
	emu_write8(BN6_SONG_PLAYING, LAN_HOUSE_SONG);
}

/* To the Nest, where the run's last guardian stood. Where the run is not
 * the one that ended there (an ending quit halfway, told again), he forms
 * in the dark. */
static void to_nest(void) {
	bool gone = camp.then != CAMP_TO_TITLE || !D.objs.guardian.navi;
	clear_to(gone ? AT_DARK : AT_NEST);
	camp.making = true;   /* (what comes after him: time enough from here) */
	if (gone) return;
	pan_to(D.objs.guardian.x, D.objs.guardian.y, 0);
	camera_focus(0, 0, 0);
	emu_warp(D.group, D.number, D.objs.guardian.x, D.objs.guardian.y, 3);
}

/* The run's card as any other run's end has it on the title, before the
 * scene goes on to what it does not say */
static bool result(int song) {
	if (!camp.result) {
		set(&(CampBeat){ CB_SONG, song, 0, 0 });
		title_summary_open();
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
	if (past != was && (past < HEARD_EACH || t % 3 == 0)) sound(BN6_SOUND_CURSOR);
	camp.black = camp_ease(t - DARK_FROM, DARK);
	if (t < LAST && (t < CLOSES || !(btn_pressed(BTN_A) || btn_pressed(BTN_START)))) return false;
	camp.result = false;
	return true;
}

/* Whether the beat under way is done, `t` frames in */
static bool done(const CampBeat *b) {
	switch (b->op) {
	case CB_ROOM: if (!camp.t) clear_to(AT_LAB); return camp.t >= SETTLE;
	case CB_RESULT: return camp.then != CAMP_TO_TITLE || result(b->a);
	case CB_RUNS_ON: return runs_on();
	case CB_SHOWN: return camp.shot_t >= camp.shot_len;
	case CB_LIGHT: camp.black = 256 - camp_ease(camp.t, b->a); return camp.t >= b->a;
	case CB_DARK: camp.black = camp_ease(camp.t, b->a); return camp.t >= b->a;
	case CB_WAIT: return camp.t >= b->a;
	case CB_SAY: return say(b->a);
	case CB_THERE: return camp.t && !walking();
	case CB_CARD:
		if (!camp.past) return true;
		camp.card = b->a;
		camp.card_t = camp.t;
		camp.card_len = camp.t < b->b ? b->b : 0;
		return camp.t >= b->b;
	case CB_NEST: if (!camp.t) to_nest(); return camp.t >= SETTLE;
	case CB_HOME: if (!camp.t) to_home(); return camp.t >= SETTLE;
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

/* The count the scene leaves on the wall, what of it went unseen too */
static int count_left(void) {
	int most = camp.count > camp.count_to ? camp.count : camp.count_to;
	for (const CampBeat *b = camp_beats(camp.scene); b->op != CB_END; ++b) {
		int to = b->op != CB_COUNT ? 0 : b->a == CAMP_JUMP ? camp_count_fallen() : b->a;
		if (to > most) most = to;
	}
	return most;
}

static void quiet(void) {
	chat_shut();
	talk_reset();
	cinema_reset();
}

/* The morning's scene over, and Lan stands where he is: the player has him
 * from here, in its light, the call heard */
static void stay(void) {
	camp.morning = camp.gone = true;
	camp.dawn = 256;
	camp.pet_glow = 0;
	D.intro_said = true;
	if (camp.skip) set(&(CampBeat){ CB_SONG, LAN_HOUSE_SONG, 0, 0 });
}

/* The scene over: on to where it leads, the picture dark until the game is
 * there (camp_see) */
static void leave(void) {
	int scene = camp.scene, count = count_left();
	quiet();
	camp.scene = CAMP_NONE;
	camp.back = 0;
	camp.white = camp.shot == SHOT_FALLS && !camp.skip;
	camp.result = false;
	shots_shut();
	lan_shown(true);
	camera_focus(0, 0, 0);
	camp_scene_told(scene, count);
	if (camp.place == AT_HOME && !camp.past) { stay(); return; }
	camp.black = 256;
	set(&(CampBeat){ CB_SONG, CAMP_HUSH, 0, 0 });
	if (camp.then == CAMP_TO_ROOM) home_to_room();
	else if (camp.then == CAMP_BACK) emu_warp_at(from.group, from.number, from.x, from.y, from.z, from.face);
	else {
		/* (the short net's end has had the run's card, and is what the title comes out of) */
		title_summary = scene != CAMP_ENDING;
		title_arrival = title_summary ? TITLE_PLAIN : camp.white ? TITLE_FROM_WHITE : TITLE_FROM_BLACK;
		scene_set(&scene_title);
	}
}

/* START: on to the scene's next part, or to its end */
static void skipped(void) {
	const CampBeat *b = camp_beats(camp.scene);
	int at = camp.beat;
	while (b[at].op != CB_END && b[at].op != CB_HOME && b[at].op != CB_RESULT) ++at;
	if (b[at].op == CB_END || camp.place == AT_HOME) { leave(); return; }
	quiet();
	cinema_input(CINEMA_HOLD);
	set(&(CampBeat){ CB_SONG, CAMP_HUSH, 0, 0 });
	camp.skip = false;
	camp.brief = camp.past && b[at].op == CB_RESULT;
	camp.hint = HINT_FRAMES;
	camp.beat = at;
	camp.t = 0;
}

/* On the way there: MegaMan's map goes dark first */
static bool going(void) {
	if (camp.out) {
		camp.black = 256 - camp_ease(--camp.out, OUT_FRAMES);
		if (!camp.out) enter_room();
		return true;
	}
	return !camp_here() || emu_read8(BN6_WARP_PENDING);
}

static void beats(void) {
	const CampBeat *b = camp_beats(camp.scene);
	for (int most = 24; most-- > 0 && camp_playing();) {
		if (b[camp.beat].op == CB_END) {
			/* (that night looked back on goes dark before today, or white) */
			if (camp.past && camp.black < 256 && camp.shot != SHOT_FALLS) camp.skip = true;
			else leave();
			return;
		}
		if (!done(&b[camp.beat])) { ++camp.t; return; }
		++camp.beat;
		camp.t = 0;
	}
}

bool camp_frame(void) {
	if (!camp_playing()) {
		if (camp.morning) ++camp.time;   /* (what its window shows goes on) */
		return false;
	}
	if (going()) return true;
	if (in_lab()) camp_room_frame();
	lan_shown(camp.place == AT_HOME && camp.lan == LAN_HERE && camp.lan_t >= LAN_PUT - LET_IN);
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
	if (in_lab()) people();
	camera();
	return true;
}

uint32_t camp_keys(uint32_t keys) {
	static uint32_t last;
	uint32_t pressed = keys & ~last;
	last = keys;
	if (!camp.here || !camp.begun || camp.result) return 0;   /* (the run's card reads its own) */
	if (pressed & KEY_START) camp.skip = true;
	else if (pressed & ~(uint32_t)(KEY_A | KEY_B)) camp.hint = HINT_FRAMES;
	return keys & ~(uint32_t)KEY_START;
}

/* The black after a scene: held till the game stands on the next map (Lan's
 * room again, where one looked back on it), then up from it (the title
 * draws its own) */
static void lift(void) {
	if (!camp.black || camp.then == CAMP_TO_TITLE) { camp.black = 0; return; }
	bool there = on_map() && !emu_read8(BN6_WARP_PENDING);
	camp.gone |= !there;
	if (!camp.gone || !there) return;
	camp.black = 256 - camp_ease(++camp.back, BACK_FRAMES);
}

int camp_morning(void) { return camp.morning && D.town && !D.home ? TOWN_DAWN : 0; }

/* Lan's room in that light: in its scene, and after it through its doors'
 * fades too, as the town's hour is (director_town.c), not under the PET's
 * menu */
static bool room_shows(void) {
	if (camp_playing()) return camp.here && camp.place == AT_HOME;
	return camp_morning() && main_mode() == BN6_MODE_GAME && emu_read8(BN6_GAMESTATE) != BN6_SUB_PET && map_is(LAN_HOUSE_GROUP, LAN_ROOM);
}

/* The scroll the picture was drawn with, near `at` (it wraps): the camera's
 * place a frame ago while it moves */
static int drawn(uint32_t scroll, int at) { return at + ((emu_read16(scroll) - at + 256) & 511) - 256; }

void camp_see(void) {
	if (!camp_playing()) lift();
	camp.here = camp_here();
	camp.chat = emu_read8(BN6_CHATBOX) != 0;
	camp.room = room_shows();
	if (!camp.here && !camp.room) return;
	uint32_t cam = emu_read32(BN6_TOOLKIT + BN6_TOOLKIT_CAMERA);
	int x = (int32_t)emu_read32(cam + BN6_CAMERA_X) >> 16, y = (int32_t)emu_read32(cam + BN6_CAMERA_Y) >> 16;
	camp.left = EMU_W / 2 - drawn(SCROLL_X, x + y) - (camp.room ? CAMP_ROOM_U : SCI_LAB_W / 2 - SCI_LAB_GLASS_X);
	camp.top = EMU_H / 2 - drawn(SCROLL_Y, (y - x) / 2) - (camp.room ? CAMP_ROOM_V : SCI_LAB_H / 2 - SCI_LAB_GLASS_Y);
	camp.behind = emu_read16(BACKDROP) & 0x7FFF;
}
