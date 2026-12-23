/* keynote_cast.h. */
#include "keynote_cast.h"

#include <stdlib.h>

#include "bn6.h"
#include "bn6_look.h"
#include "bytes.h"
#include "emu.h"
#include "hall_map.h"
#include "keynote_state.h"
#include "look_sprite.h"
#include "npc.h"
#include "text.h"

enum { PEOPLE = 6, OBJECTS = 7, METTAUR = 1 };          /* BN6's lists: its people and Navis, its map objects; and of its viruses the first */
enum { WALKS = 8, RUNS = 16, FAST_FEET = 28 };          /* a facing's walk is its standing animation + WALKS, from FAST_FEET 16ths a frame on + RUNS */
enum { BEAM = 0, BEAM_RISE = 8, LOGS_IN = 17, LOGS_OUT = 17 };   /* the beam's sprite and frames; MegaMan's log-in's and log-out's */

/* An NPC's script in BN6's bytecode (src/layer/npc.c names its commands): its sprite, nothing to walk into or talk to,
 * then a loop the show writes into, one pass a frame, LOOP_BYTES and a jump back; and another sprite put on, from where
 * the loop goes on. Its sprite by the command that dresses it as BN6 does (npc_sprite_bytes): Dr. Hikari's figure has a
 * colleague's head as well, over his own till that one's piece is hidden */
enum { LOOP = 8, LOOP_BYTES = 15, AGAIN = LOOP + LOOP_BYTES + 1, DRESS = AGAIN + 4, BYTES = DRESS + 8 };

/* Where each is from: a seat in the hall (which row, which of its seats from the left wing's outer end, or the right
 * wing's), or a place on the stage; and the face that speaks for them */
typedef struct { uint8_t sprite; int8_t row, seat; bool right; int face; } Role;
static const Role roles[CAST_COUNT] = {
	[CAST_DAD] = { 0x05, -1, 0, false, FACE_DAD }, [CAST_MEGAMAN] = { 0x37, -1, 0, false, FACE_MEGAMAN }, [CAST_VIRUS] = { 0x3C, -1, 0, false, FACE_NONE },
	[CAST_MAYL] = { 0x01, 0, 1, false, FACE_MAYL }, [CAST_DEX] = { 0x02, 0, 2, false, FACE_DEX }, [CAST_YAI] = { 0x03, 0, 2, true, FACE_YAI },
	[CAST_CHAUD] = { 0x04, 0, 1, true, FACE_CHAUD }, [CAST_MOM] = { 0x06, 0, 0, true, FACE_MOM }, [CAST_PROG] = { 0x3C, 0, 0, false, FACE_PROG },
	[CAST_ELDER] = { 0x19, 1, 3, false, FACE_ELDER }, [CAST_HEEL] = { 0x43, 1, 2, false, FACE_HEEL }, [CAST_ROLL] = { 0x38, 1, 4, false, FACE_ROLL },
	[CAST_SCIENTIST] = { 0x10, 1, 2, true, FACE_NONE }, [CAST_PROG_TOO] = { 0x3C, 1, 3, true, FACE_NONE }, [CAST_MICK] = { 0x14, 1, 4, true, FACE_MICK },
	[CAST_WILY] = { 0x1D, 2, 3, true, FACE_WILY },
};

typedef struct {
	uint32_t at;             /* its script */
	int x, y, z;             /* 16ths of a unit; z the floor it stands on, in pixels */
	CastPlace leg[CAST_LEGS];
	int legs, from_z, stepped, speed;   /* the places still ahead, and into the first of them: the floor it left, frames since */
	bool paces;              /* ... a place reached is one to come to again */
	int facing, pose;        /* pose: -1 none of its own */
	int high, hops, hop_t;   /* a hop under way, those left, and its frame (below 0: it waits) */
	int up, falls;           /* how high over its floor it falls from, 16ths, and how fast */
	int light;
	int dressing;            /* frames till the script is past its new sprite */
	int beam;                /* a beam under way: its frame, 0 none, below it one that takes them away */
	int look;                /* whose colours, 0 its sprite's own, k the k-th operator's MegaMan's */
	bool shown;
	bool beast;              /* no facings of its own: its first animation alone */
} Actor;
static Actor cast[CAST_COUNT];
static LookSprite others;    /* MegaMan's copy other operators' colours go on, as in the Net Square */
static int others_sprite, others_n;

int cast_of_face(int face) {
	for (int i = 0; face != FACE_NONE && i < CAST_COUNT; ++i)
		if (roles[i].face == face) return i;
	return -1;
}

CastPlace cast_seat(int who) {
	const Role *r = &roles[who];
	if (r->row < 0) return (CastPlace){ -16, 16, HALL_RISE };
	const HallRow *row = &hall_rows[r->row];
	int x = row->x + 9, y = row->y + HALL_SEAT * r->seat + HALL_SEAT / 2;
	return r->right ? (CastPlace){ (int16_t)-y, (int16_t)-x, 4 } : (CastPlace){ (int16_t)x, (int16_t)y, 4 };
}

int cast_seat_facing(int who) { return roles[who].row < 0 ? 4 : roles[who].right ? 7 : 1; }

static uint32_t script(int sprite) {
	uint8_t s[BYTES] = {
		0x09, 0x17, (uint8_t)sprite, 0x0A, 0, 0x1F, 0x0E, 0x13,
		[LOOP] = 0x09, 0x16, 0, 0x2B, 0, 0, 0x14, 0, 0, 0, 0, 0, 0, 0x10, 1, 0x02,
		[DRESS] = 0x25, 0, 0, 0x02,
	};
	uint32_t at = mapslot_alloc(s, sizeof s);
	if (!at) return 0;
	put32(s + AGAIN, at + LOOP);
	put32(s + DRESS + 4, at + LOOP);
	emu_write(at, s, sizeof s);
	return at;
}

bool cast_make(NpcList *npcs) {
	if (!npc_need_sprite(npcs, BN6_SPRITES_VIRUSES, METTAUR)) return false;
	for (int i = 0; i < CAST_COUNT; ++i) {
		const Role *r = &roles[i];
		if (!npc_need_sprite(npcs, PEOPLE, r->sprite)) return false;
		uint32_t at = script(r->sprite);
		if (!at) return false;
		npcs->script[npcs->n++] = at;
		cast[i] = (Actor){ .at = at, .pose = -1, .light = HALL_LIT, .facing = cast_seat_facing(i), .shown = r->row >= 0 };
		cast_put(i, cast_seat(i));
	}
	others_sprite = look_sprite_install(&others, 3, "keynote");
	others_n = 0;
	return true;
}

/* ---- the course ---- */

CastPlace cast_place(int who) { return (CastPlace){ (int16_t)(cast[who].x >> 4), (int16_t)(cast[who].y >> 4), (int16_t)cast[who].z }; }

void cast_put(int who, CastPlace to) {
	Actor *a = &cast[who];
	a->x = 16 * to.x;
	a->y = 16 * to.y;
	a->z = to.z;
	a->legs = a->up = 0;
}

/* Which way it faces going (dx, dy): world x runs up the picture to the right, world y down to the right */
static int way(int dx, int dy, int now) {
	static const int8_t to[3][3] = { { 6, 5, 4 }, { 7, -1, 3 }, { 0, 1, 2 } };
	int sx = 2 * abs(dx) > abs(dy) ? (dx > 0) - (dx < 0) : 0, sy = 2 * abs(dy) > abs(dx) ? (dy > 0) - (dy < 0) : 0;
	return to[sx + 1][sy + 1] < 0 ? now : to[sx + 1][sy + 1];
}

static void set_off(Actor *a) {
	a->facing = way(16 * a->leg[0].x - a->x, 16 * a->leg[0].y - a->y, a->facing);
	a->from_z = a->z;
	a->stepped = 0;
}

void cast_walk(int who, const CastPlace *to, int n, int speed) {
	Actor *a = &cast[who];
	for (int i = 0; i < n && i < CAST_LEGS; ++i) a->leg[i] = to[i];
	a->legs = n < CAST_LEGS ? n : CAST_LEGS;
	a->speed = speed;
	a->paces = false;
	a->pose = -1;
	set_off(a);
}

void cast_pace(int who, const CastPlace *to, int n, int speed) {
	cast_walk(who, to, n, speed);
	cast[who].paces = true;
}

bool cast_walks(int who) { return cast[who].legs > 0; }
void cast_show(int who, bool on) { cast[who].shown = on; }
void cast_turn(int who, int facing) { cast[who].facing = facing; cast[who].pose = -1; }
void cast_pose(int who, int anim) { cast[who].pose = anim; }
void cast_light(int who, int level) { cast[who].light = level; }

void cast_hop(int who, int high, int times, int wait) {
	cast[who].high = high;
	cast[who].hops = times;
	cast[who].hop_t = -wait;
}

void cast_drop(int who, int high) {
	cast[who].up = 16 * high;
	cast[who].falls = 0;
}

static void step(Actor *a) {
	if (!a->legs) return;
	int dx = 16 * a->leg[0].x - a->x, dy = 16 * a->leg[0].y - a->y, far = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
	++a->stepped;
	if (a->stepped >= 8) a->z = a->leg[0].z;
	if (far > a->speed) {
		a->x += dx * a->speed / far;
		a->y += dy * a->speed / far;
		return;
	}
	a->x += dx;
	a->y += dy;
	a->z = a->leg[0].z;
	CastPlace here = a->leg[0];
	for (int i = 1; i < a->legs; ++i) a->leg[i - 1] = a->leg[i];
	if (a->paces) a->leg[a->legs - 1] = here;
	else --a->legs;
	if (a->legs) set_off(a);
}

/* A parabola `high` pixels high, `t` of `n` frames in */
static int arc(int high, int t, int n) { return t < 0 || t > n ? 0 : 4 * high * t * (n - t) / (n * n); }

/* How high off its floor it is: in a hop (a parabola, then a frame's rest), up or down a step on its way, falling */
static int off_floor(Actor *a) {
	enum { HOP = 12, STEP = 8 };
	int up = 0;
	if (a->hops) {
		int t = a->hop_t++;
		if (t > HOP) { a->hop_t = 0; --a->hops; }
		else up = arc(a->high, t, HOP);
	}
	if (a->legs && a->stepped < STEP && a->leg[0].z != a->from_z)
		up += (a->leg[0].z - a->from_z) * a->stepped / STEP + arc(8, a->stepped, STEP);
	if (a->up > 0) {
		a->falls += 7;
		a->up -= a->falls;
		if (a->up <= 0) {
			a->up = 0;
			if (a->falls > 40) cast_hop((int)(a - cast), 7, 1, 0);
		}
		up += a->up / 16;
	}
	return up;
}

/* BN6's own darkening (bn6_expression.h, BN6_SHADE_DARK): so much taken off each channel, the blue less */
static uint16_t shade(int light) {
	int off = HALL_LIT - light;
	if (off <= 0) return 0;
	return (uint16_t)(0x8000 | 12 * off / HALL_LIT | (11 * off / HALL_LIT) << 5 | (6 * off / HALL_LIT) << 10);
}

/* ---- another sprite ---- */

/* Where the script goes on at the end of its loop */
static void again(const Actor *a, int to) {
	uint8_t b[4];
	put32(b, a->at + (uint32_t)to);
	emu_write_data(a->at + AGAIN, b, sizeof b);
}

void cast_dress(int who, int list, int sprite) {
	Actor *a = &cast[who];
	const uint8_t b[2] = { (uint8_t)sprite, (uint8_t)(list * 4) };
	emu_write_data(a->at + DRESS + 1, b, sizeof b);
	again(a, DRESS);
	a->dressing = 2;
	a->look = 0;
}

void cast_virus(int who) {
	cast_dress(who, BN6_SPRITES_VIRUSES, METTAUR);
	cast[who].beast = true;
}

void cast_undress(int who) {
	cast[who].beam = 0;
	cast[who].pose = -1;
	cast[who].beast = false;
	cast_dress(who, PEOPLE, roles[who].sprite);
}

void cast_beam_in(int who, const Look *look) {
	Actor *a = &cast[who];
	cast_dress(who, OBJECTS, BEAM);
	if (look && others_n < others.puppets) {
		look_sprite_colour(&others, others_n, look);
		a->look = ++others_n;
	}
	a->beam = 1;
	a->pose = 0;
	a->shown = true;
	keynote_sound(BN6_SOUND_LOG_OUT);
}

void cast_beam_out(int who) {
	Actor *a = &cast[who];
	a->beam = -1;
	a->pose = BN6_OW_ANIM_LOG_OUT + a->facing;
	keynote_sound(BN6_SOUND_LOG_OUT);
}

static void beam(Actor *a) {
	if (!a->beam) return;
	int look = a->look, who = (int)(a - cast);
	if (a->beam > 0 && ++a->beam == 1 + BEAM_RISE) {
		cast_dress(who, PEOPLE, look ? others_sprite : BN6_OW_MEGAMAN);
		a->look = look;
		a->pose = BN6_OW_ANIM_LOG_IN + a->facing;
	} else if (a->beam == 1 + BEAM_RISE + LOGS_IN) {
		a->pose = -1;
		a->beam = 0;
	} else if (a->beam < 0 && --a->beam == -1 - LOGS_OUT) {
		cast_dress(who, OBJECTS, BEAM);
		a->pose = 0;
	} else if (a->beam == -1 - LOGS_OUT - BEAM_RISE) {
		a->shown = false;
		a->beam = 0;
	}
}

/* The NPC object BN6 runs its script in, 0 none */
static uint32_t object(const Actor *a) {
	for (unsigned i = 0; i < BN6_NPC_COUNT; ++i) {
		uint32_t o = BN6_NPC_OBJECTS + i * BN6_NPC_SIZE, at = emu_read32(o + BN6_NPC_SCRIPT_AT);
		if ((emu_read8(o + BN6_NPC_IN_USE) & 1) && at >= a->at && at < a->at + BYTES) return o;
	}
	return 0;
}

/* ---- the frame ---- */

static int animation(const Actor *a) {
	if (a->pose >= 0) return a->pose;
	if (a->beast) return 0;
	return a->facing + (!a->legs ? 0 : a->speed >= FAST_FEET && a != &cast[CAST_ELDER] ? RUNS : WALKS);
}

void cast_frame(void) {
	for (int i = 0; i < CAST_COUNT; ++i) {
		Actor *a = &cast[i];
		step(a);
		beam(a);
		uint8_t s[LOOP_BYTES] = { a->shown ? 0x08 : 0x09, 0x16, (uint8_t)animation(a), 0x2B };
		put16(s + 4, shade(a->light));
		s[6] = 0x14;
		put16(s + 7, (uint16_t)(a->x >> 4));
		put16(s + 9, (uint16_t)(a->y >> 4));
		put16(s + 11, (uint16_t)(a->z + off_floor(a)));
		s[13] = 0x10;
		s[14] = 1;
		emu_write_data(a->at + LOOP, s, sizeof s);
		if (a->look && (a->beam <= 0 || a->beam > 1 + BEAM_RISE)) look_sprite_paint(object(a), a->look - 1);
		if (a->dressing && !--a->dressing) again(a, LOOP);
	}
}
