/* keynote_state.h: what the show's cues do, and what runs on beside them. */
#include "keynote_state.h"

#include <SDL.h>
#include <string.h>

#include "applause.h"
#include "bn6.h"
#include "bn6_sound.h"
#include "camera.h"
#include "capsule_show.h"
#include "emu.h"
#include "fast_forward.h"
#include "flags.h"
#include "gamecall.h"
#include "hall_map.h"
#include "house_tape.h"
#include "keynote_crowd.h"
#include "keynote_slides.h"
#include "keynote_words.h"
#include "look_apply.h"
#include "run_music.h"
#include "script_kit.h"
#include "talk.h"
#include "text.h"

KeynoteStage stage;

enum { VIEW_V = -12, GLIDE = 14 };           /* the stage in the picture over a chat box; the frames the camera takes to who speaks */
enum { BOX_FLAG = MAPSLOT_MD_FLAG };         /* BN6's event flags its boxes set as they come up: a Mystery Data's, which the hall has none of */

/* ---- sounds and songs: BN6's own routines, one a frame ---- */

typedef struct { uint32_t routine, id; } Call;
static Call calls[6];
static int waiting;

static void call(uint32_t routine, uint32_t id) {
	if (waiting < (int)(sizeof calls / sizeof *calls)) calls[waiting++] = (Call){ routine, id };
}

void keynote_sound(int id) { call(BN6_PLAY_SOUND, (uint32_t)id); }

static void call_next(void) {
	if (!waiting || !game_call_queue(calls[0].routine, calls[0].id, 0)) return;
	memmove(calls, calls + 1, (size_t)--waiting * sizeof *calls);
}

bool cue_song(const KeynoteCue *c, int t) { (void)t; call(BN6_PLAY_MUSIC, c->a ? (uint32_t)c->a : 0x63); return true; }
bool cue_sound(const KeynoteCue *c, int t) { (void)t; keynote_sound(c->a); return true; }

bool cue_clap(const KeynoteCue *c, int t) {
	(void)t;
	applause_set(c->a);
	stage.clap = c->b ? c->b : -1;
	return true;
}

/* ---- the camera ---- */

static int eased(int t, int n) { return t >= n ? 256 : t * t * (3 * n - 2 * t) * 4 / (n * n) * 64 / n; }

static void view(int u, int v, int frames) {
	int e = eased(stage.pan, stage.pan_n);
	stage.from_u += (stage.u - stage.from_u) * e / 256;
	stage.from_v += (stage.v - stage.from_v) * e / 256;
	stage.u = SDL_clamp(u, -148, 148);
	stage.v = SDL_clamp(v, -112, 132);
	stage.pan = 0;
	stage.pan_n = frames > 0 ? frames : 1;
}

static void camera(void) {
	if (stage.pan < stage.pan_n) ++stage.pan;
	int e = eased(stage.pan, stage.pan_n);
	camera_place(256 * stage.from_u + (stage.u - stage.from_u) * e, 256 * stage.from_v + (stage.v - stage.from_v) * e);
}

bool cue_view(const KeynoteCue *c, int t) { (void)t; view(c->a, c->b, c->c); return true; }

/* ---- the chat box ---- */

bool cue_say(const KeynoteCue *c, int t) {
	(void)t;
	if (talk_busy()) return false;
	static TextArchive a;
	char box[96], counted[96];
	bool first = true;
	ta_begin(&a);
	ta_script(&a);
	stage.box = stage.boxes = 0;
	for (const char *s = c->words; stage.boxes < (int)sizeof stage.faces; ++s) {
		size_t n = strcspn(s, "|");
		if (n >= sizeof box) n = sizeof box - 1;
		memcpy(box, s, n);
		box[n] = 0;
		keynote_counted(counted, sizeof counted, box, (KeynoteCount)c->a);
		const char *said = counted;
		int face = ta_speaker(&said, FACE_NONE);
		stage.faces[stage.boxes] = (int8_t)(c->who == CAST_COUNT ? -1 : cast_of_face(face));
		flag_clear(BOX_FLAG + stage.boxes);
		ta_flag_set(&a, BOX_FLAG + stage.boxes++);
		ta_pages(&a, said, face, &first);
		s += n;
		if (!*s) break;
	}
	ta_end(&a);
	return talk_archive(&a, 0);
}

/* Whoever spoke looks back at the stage, or, on it, at the hall */
static void done_speaking(void) {
	if (stage.speaker >= 0 && !cast_walks(stage.speaker)) cast_turn(stage.speaker, cast_seat_facing(stage.speaker));
	stage.speaker = -1;
}

/* A box came up: its speaker to the front. Dad speaks to all of the hall, a wing after the other */
static void turned(void) {
	static const int8_t ways[] = { 4, 3, 4, 5 };
	int who = stage.faces[stage.box - 1];
	if (who != stage.speaker) done_speaking();
	stage.speaker = who;
	if (who < 0) return;
	if (!cast_walks(who)) {
		cast_turn(who, who == CAST_DAD ? ways[stage.box & 3] : 4);
		cast_hop(who, 3, 1, 0);
	}
	CastPlace at = cast_place(who);
	if (who >= CAST_HALL && at.z < HALL_RISE) view(at.x + at.y, (at.y - at.x) / 2 + 16, GLIDE);
	else view(0, VIEW_V, GLIDE);
}

static void chat(void) {
	talk_update();
	while (stage.box < stage.boxes && flag_get(BOX_FLAG + stage.box)) {
		++stage.box;
		turned();
	}
	if (talk_busy() || !stage.boxes) return;
	done_speaking();
	stage.box = stage.boxes = 0;
}

bool cue_box(const KeynoteCue *c, int t) { (void)t; return !stage.boxes || stage.box >= c->a; }
bool cue_hush(const KeynoteCue *c, int t) { (void)c; (void)t; return !stage.boxes; }
bool cue_wait(const KeynoteCue *c, int t) { return t >= c->a; }

/* ---- the hall ---- */

bool cue_lights(const KeynoteCue *c, int t) {
	(void)t;
	const int16_t to[3] = { c->a, c->b, c->c };
	for (int i = 0; i < 3; ++i) stage.want[i] = to[i];
	stage.dims = c->who ? c->who : HALL_LIT;
	return true;
}

/* The people take the light they stand in; whoever speaks is lit */
static void lights(void) {
	for (int i = 0; i < 3; ++i) {
		int left = stage.want[i] - stage.light[i];
		stage.light[i] += SDL_clamp(left, -stage.dims, stage.dims);
	}
	hall_lights(stage.light[0], stage.light[1], stage.light[2]);
	for (int i = 0; i < CAST_COUNT; ++i) {
		bool up = cast_place(i).z >= HALL_RISE;
		int on = up ? SDL_max(stage.light[1], stage.light[2]) : i == stage.speaker ? SDL_max(stage.light[0], 200) : stage.light[0];
		cast_light(i, on);
	}
}

bool cue_slide(const KeynoteCue *c, int t) {
	(void)t;
	stage.slide = c->a;
	stage.slide_t = 0;
	return true;
}

bool cue_fast(const KeynoteCue *c, int t) { (void)t; fast_show(c->a); return true; }

bool cue_capsule(const KeynoteCue *c, int t) {
	(void)t;
	stage.capsule = c->a;
	stage.capsule_t = 0;
	return true;
}

bool cue_crowd(const KeynoteCue *c, int t) { (void)t; crowd_mood((CrowdMood)c->a); return true; }
bool cue_seated(const KeynoteCue *c, int t) { (void)c; (void)t; return !crowd_walks(); }
bool cue_dark(const KeynoteCue *c, int t) { (void)c; (void)t; return stage.dark = true; }

/* ---- one of the cast ---- */

bool cue_show(const KeynoteCue *c, int t) { (void)t; cast_show(c->who, c->a); return true; }
bool cue_put(const KeynoteCue *c, int t) { (void)t; cast_put(c->who, *c->way); return true; }
bool cue_walk(const KeynoteCue *c, int t) { (void)t; cast_walk(c->who, c->way, c->a, c->b); return true; }
bool cue_pace(const KeynoteCue *c, int t) { (void)t; cast_pace(c->who, c->way, c->a, c->b); return true; }
bool cue_arrive(const KeynoteCue *c, int t) { (void)t; return !cast_walks(c->who); }
bool cue_turn(const KeynoteCue *c, int t) { (void)t; cast_turn(c->who, c->a); return true; }
bool cue_pose(const KeynoteCue *c, int t) { (void)t; cast_pose(c->who, c->a); return true; }
bool cue_hop(const KeynoteCue *c, int t) { (void)t; cast_hop(c->who, c->a, c->b, c->c); return true; }

bool cue_virus(const KeynoteCue *c, int t) {
	(void)t;
	cast_virus(CAST_VIRUS);
	cast_show(CAST_VIRUS, true);
	cast_drop(CAST_VIRUS, c->a);
	return true;
}

static Look look_of(const KeynoteCue *c) {
	Look l = look_plain();
	if (c->a < 0) return l;
	l.palette[LOOK_ARMOUR] = l.palette[LOOK_SUIT] = (uint8_t)c->a;
	l.colour[LOOK_ARMOUR] = (uint8_t)c->b;
	l.colour[LOOK_SUIT] = (uint8_t)c->c;
	return l;
}

bool cue_look(const KeynoteCue *c, int t) {
	(void)t;
	Look l = look_of(c);
	look_apply(&l);
	return true;
}

bool cue_face(const KeynoteCue *c, int t) {
	(void)t;
	Look l = look_of(c);
	uint16_t pal[16];
	uint8_t b[32];
	if (!look_palette_of(&l, LOOK_SPRITE_MUGSHOT, pal)) return true;
	for (int i = 0; i < 16; ++i) b[2 * i] = (uint8_t)pal[i], b[2 * i + 1] = (uint8_t)(pal[i] >> 8);
	emu_write(look_palette_at(LOOK_SPRITE_MUGSHOT), b, sizeof b);
	return true;
}

bool cue_beam(const KeynoteCue *c, int t) {
	(void)t;
	Look l = look_of(c);
	cast_beam_in(c->who, c->a < 0 ? NULL : &l);
	return true;
}

bool cue_beam_out(const KeynoteCue *c, int t) { (void)t; cast_beam_out(c->who); return true; }

bool cue_home(const KeynoteCue *c, int t) {
	(void)t;
	cast_undress(c->who);
	cast_put(c->who, cast_seat(c->who));
	cast_turn(c->who, cast_seat_facing(c->who));
	return true;
}

/* ---- the show ---- */

void keynote_begin(void) {
	stage = (KeynoteStage){ .capsule = -1, .clap = -1, .speaker = -1, .pan_n = 1, .light = { HALL_LIT, HALL_LIT, HALL_LIT }, .want = { HALL_LIT, HALL_LIT, HALL_LIT }, .dims = 8 };
	waiting = 0;
	Look plain = look_plain();
	look_apply(&plain);
	crowd_mood(CROWD_CHATS);
	run_music_rest();
	house_tape_begin();
}

void keynote_over(void) {
	fast_show(false);
	applause_set(0);
	talk_reset();
	game_call_cancel();
	camera_focus(0, 0, 0);
	house_tape_end();
}

bool cue_scene(const KeynoteCue *c, int t) { (void)c; (void)t; return true; }

bool keynote_cut_to(const char *name) {
	for (int i = 0; keynote_script[i].act; ++i) {
		if (keynote_script[i].act != cue_scene || strcmp(keynote_script[i].words, name)) continue;
		stage.at = i;
		stage.since = 0;
		if (!i) return true;
		cue_song(&(KeynoteCue){ .a = BN6_SONG_EXPO }, 0);
		cue_lights(&(KeynoteCue){ .a = KEYNOTE_DIM, .b = HALL_LIT, .c = HALL_LIT }, 0);
		cast_show(CAST_DAD, true);
		crowd_mood(CROWD_SITS);
		view(0, VIEW_V, 1);
		return true;
	}
	return false;
}

bool keynote_cues(void) {
	call_next();
	chat();
	for (const KeynoteCue *c = &keynote_script[stage.at]; c->act && c->act(c, stage.since); c = &keynote_script[++stage.at]) stage.since = 0;
	++stage.since;
	if (stage.clap > 0 && !--stage.clap) applause_set(0);
	crowd_frame();
	lights();
	cast_frame();
	if (stage.slide != SLIDE_NONE) house_tape_take(emu_video(), stage.slide_t);
	slide_draw((Slide)stage.slide, stage.slide_t++);
	camera();
	++stage.capsule_t;
	return keynote_script[stage.at].act != NULL;
}
