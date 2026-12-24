/* The people of a base camp scene and the camera on them (camp.h): who
 * walks, runs or types, and what the camera does about it. It
 * moves for someone or stands still: after whoever runs it comes a little
 * late, as someone holding it would. */
#include "camp_stage.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "bn6_expression.h"
#include "camera.h"
#include "camp.h"
#include "camp_dreamt.h"
#include "camp_room.h"
#include "mom.h"
#include "other_mega.h"

enum {
	HOP_FRAMES = 16,
	WALK = 14,                /* 16ths of a unit a frame, BN6's people's pace */
	RUN = 32,                 /* ... and of someone who has no time */
	WALKS = 8, RUNS = 16,     /* their animations, from the standing one's on */
	KEY = 7, KEYS = 9,        /* typing: the frames of a key, and the keys to a pause */
	UNIT = 256,               /* the camera's */
	PULL = 4, DRAG = 64,      /* its way after someone, 256ths a frame: as fast as it comes to rest without going past */
	UNDER = 12,               /* the stand, drawn under whoever is on it: so far back in the room, and as much lower */
};

/* (down, below 0 too: a truncated place stood still for a frame as it went past it) */
static int whole(int v, int of) { return v >= 0 ? v / of : -((of - 1 - v) / of); }

/* ---- who they are ---- */

#define OFF_STAGE -2000   /* a place no camera sees */
enum { LANS = 0x20 };     /* his own figure, as BN6 walks him about */
/* (the facing each begins with: the stand has none, its first is its lamp on) */
static const struct { int list, sprite, face; } looks[CAMP_ALL] = {
	[DAD] = { CAMP_PEOPLE, 0x25, 3 }, [MAN] = { CAMP_PEOPLE, 0x30, 3 }, [WOMAN] = { CAMP_PEOPLE, 0x36, 3 }, [CLERK] = { CAMP_PEOPLE, 0x35, 3 },
	[HIM] = { CAMP_NAVIS, BN6_OW_MEGAMAN, 3 }, [DUMMY] = { CAMP_THINGS, 0x17, 3 }, [STAND] = { CAMP_THINGS, 0x56, 0 },
};

bool camp_cast_install(int scene) {
	CampActor cast[CAMP_ALL];
	int n = scene == CAMP_HE_IS_HOME || scene >= CAMP_TYPED || camp_knew_him() ? CAMP_ALL : CAMP_CREW;
	for (int i = 0; i < n; ++i) cast[i] = (CampActor){ looks[i].list, looks[i].sprite, OFF_STAGE, OFF_STAGE, looks[i].face };
	if (scene == CAMP_DREW) cast[LAN] = (CampActor){ CAMP_PEOPLE, LANS, OFF_STAGE, OFF_STAGE, 3 };
	/* (the two nights that are looked back on were before it) */
	bool drawn = camp_knew(CAMP_DREW) && scene != CAMP_OPENING && scene != CAMP_ENDING;
	return camp_room_install(camp.light, drawn, cast, n);
}

void camp_cast_off(void) {
	for (int i = 0; i < CAMP_ALL; ++i) {
		memset(&camp.who[i], 0, sizeof camp.who[i]);
		camp.who[i].x = camp.who[i].gx = camp.who[i].y = camp.who[i].gy = OFF_STAGE * 16;
		camp.who[i].face = looks[i].face;
	}
}

/* ---- the people ---- */

/* The facing that goes (dx, dy): 1 +x, then clockwise in eighths */
static int way(int dx, int dy) {
	int a = abs(dx), b = abs(dy);
	if (a > 2 * b) return dx > 0 ? 1 : 5;
	if (b > 2 * a) return dy > 0 ? 3 : 7;
	return dx > 0 ? dy > 0 ? 2 : 0 : dy > 0 ? 4 : 6;
}

/* A frame of his way, false where he is there */
static bool step(CampWho *w) {
	if (w->x == w->gx && w->y == w->gy) {
		if (!w->legs) return false;
		w->gx = w->leg[0][0];
		w->gy = w->leg[0][1];
		memmove(w->leg[0], w->leg[1], sizeof w->leg - sizeof w->leg[0]);
		--w->legs;
	}
	int dx = w->gx - w->x, dy = w->gy - w->y;
	if (w->runs) {
		int far = (int)hypotf((float)dx, (float)dy);
		w->face = way(dx, dy);
		w->x = far <= RUN ? w->gx : w->x + dx * RUN / far;
		w->y = far <= RUN ? w->gy : w->y + dy * RUN / far;
		return true;
	}
	/* (along one of the room's two ways at a time, as BN6's people walk) */
	int *v = dx ? &w->x : &w->y, d = dx ? dx : dy, by = abs(d) < WALK ? abs(d) : WALK;
	w->face = dx ? (dx > 0 ? 1 : 5) : dy > 0 ? 3 : 7;
	*v += d > 0 ? by : -by;
	return true;
}

/* A frame at the keys: how far he is up from it. A few at a time, then he
 * reads. */
static int types(CampWho *w) {
	int t = --w->type, key = t / KEY;
	bool reads = key / KEYS % 3 == 1 || key % KEYS == 2;
	if (!reads && t % KEY == 0) camp_sound(BN6_SOUND_TYPE);
	return !reads && t % KEY > 3;
}

/* ... and with his sleeve at the glass: how far along it from where he
 * stands. There and back, and a look at it now and then. */
static int rubs(CampWho *w) {
	enum { STROKE = 8, STROKES = 9 };
	int stroke = --w->type / STROKE;
	return stroke % STROKES > 5 ? 0 : stroke & 1 ? 1 : -1;
}

/* Where someone is, in the lab or in the house, where only the family is */
static void show(int who, int x, int y, int z, int anim) {
	if (camp.place != AT_HOUSE) camp_actor_set(who, x, y, z, anim);
	else if (who == DAD || who == MOTHER || who == LAN) mom_scene_set(who == DAD ? MOM_HUSBAND : who == LAN ? MOM_SON : MOM_HERSELF, x, y, z, anim);
}

void camp_people_tick(void) {
	for (int i = 0; i < CAMP_ALL; ++i) {
		CampWho *w = &camp.who[i];
		int z = 0, back = i == STAND ? UNDER : 0, along = 0;
		w->walks = step(w);
		if (w->hop) {
			int t = HOP_FRAMES - w->hop--;
			z = t * (HOP_FRAMES - t) / 8;
		}
		if (w->type && w->rubs) along = rubs(w);
		else if (w->type) z += types(w);
		show(i, whole(w->x, 16) + back + along, whole(w->y, 16) - back, z - back, w->face + (!w->walks ? 0 : w->runs ? RUNS : WALKS));
	}
}

bool camp_cast_busy(void) {
	for (int i = 0; i < CAMP_ALL; ++i) if (camp.who[i].walks || camp.who[i].hop) return true;
	return false;
}

/* ---- the camera ---- */

void camp_pan_to(int x, int y, int frames) {
	camp.follow = 0;
	camp.settles = false;
	camp.vel_x = camp.vel_y = 0;
	camp.from_x = camp.cam_x;
	camp.from_y = camp.cam_y;
	camp.to_x = x * UNIT;
	camp.to_y = y * UNIT;
	camp.pan = frames;
	camp.pan_t = 0;
	if (!frames) { camp.cam_x = camp.to_x; camp.cam_y = camp.to_y; }
}

static void pulled(int *at, int *vel, int to) {
	*vel += ((to - *at) * PULL - *vel * DRAG) / UNIT;
	*at += *vel;
}

void camp_camera_tick(void) {
	if (camp.follow || camp.settles) {
		const CampWho *w = &camp.who[camp.follow ? camp.follow - 1 : 0];
		pulled(&camp.cam_x, &camp.vel_x, camp.follow ? whole(w->x, 16) * UNIT : camp.to_x);
		pulled(&camp.cam_y, &camp.vel_y, camp.follow ? whole(w->y, 16) * UNIT : camp.to_y);
	} else if (camp.pan_t < camp.pan) {
		int k = camp_ease(++camp.pan_t, camp.pan);
		camp.cam_x = camp.from_x + (camp.to_x - camp.from_x) * k / 256;
		camp.cam_y = camp.from_y + (camp.to_y - camp.from_y) * k / 256;
	}
	camera_focus(whole(camp.cam_x, UNIT), whole(camp.cam_y, UNIT), 256);
}

/* ---- their beats ---- */

static void goes(CampWho *w, const CampBeat *b, bool runs) {
	w->gx = b->b * 16;
	w->gy = b->c * 16;
	w->legs = w->type = 0;
	w->runs = runs;
}

static void goes_on(CampWho *w, const CampBeat *b) {
	if (w->legs == CAMP_LEGS) return;
	w->leg[w->legs][0] = b->b * 16;
	w->leg[w->legs++][1] = b->c * 16;
}

bool camp_cast_beat(const CampBeat *b) {
	CampWho *w = &camp.who[b->a >= 0 && b->a < CAMP_ALL ? b->a : 0];
	switch (b->op) {
	case CB_CAST: goes(w, b, false); w->x = w->gx; w->y = w->gy; break;
	case CB_WALK: goes(w, b, false); break;
	case CB_RUN: goes(w, b, true); break;
	case CB_ON: goes_on(w, b); break;
	case CB_TURN: w->face = b->b; break;
	case CB_HOP: w->hop = HOP_FRAMES; break;
	case CB_TYPE: w->type = b->b; w->rubs = b->c; break;
	case CB_PAN: camp_pan_to(b->a, b->b, b->c); break;
	case CB_FOLLOW: camp.follow = b->a + 1; camp.settles = false; break;
	case CB_SETTLE:
		camp.follow = 0;
		camp.settles = true;
		camp.to_x = b->a * UNIT;
		camp.to_y = b->b * UNIT;
		break;
	default: return false;
	}
	return true;
}
