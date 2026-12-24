/* mom.h. */
#include "mom.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "bn6_fields.h"
#include "bytes.h"
#include "emu.h"
#include "lan_house.h"
#include "npc.h"

enum { PEOPLE = 6, MOM = 0x06, DAD = 0x05 };   /* BN6's list of its people, and theirs in it */
enum { WALKERS = 5, LAN = 0x20, OFF_STAGE = -2000 };   /* ... and that of who walks about the town, with him in it; a place no camera sees */
enum { WALKS = 8 };                            /* a facing's walk is its standing animation + WALKS */
enum { STRIDE = 8, SHUFFLE = 5 };              /* 16ths of a unit a frame: BN6's own for her in a scene is 8, strolling 6 */
enum { NARROW = 4, WIDE = 8 };                 /* how wide she is to walk into: walking, BN6's own; standing, wide enough to speak to from any side, and to get past in the kitchen */
enum { REACH = 14, PATIENCE = 90, STAYS = 360 };   /* Lan this near ahead is in her way, and for so long she waits; for whom she finds at the front door */
enum { CLEAR = 24 };                           /* ... and this near she is not put down beside him */
enum { HEARS = 34, LOOKS = 50, NEAR = 36, CALM = 600 };   /* frames till she looks up as he comes in, for how long; from how near later, how seldom */
enum { SOON = 24, COMES = HEARS + SOON };      /* ... and with something to tell she looks no longer than this before she goes to meet him */

/* ---- the two of them on the map ---- */

/* An NPC's script (src/layer/npc.c names its commands): the sprite, dressed as BN6 dresses it (BN6_NPC_DRESS: Dr.
 * Hikari's has a colleague's head as well), the flag as A is pressed, then a loop written between frames (how wide, the
 * animation, where) with a frame's pause and a jump back */
enum { LOOP = 9, LOOP_BYTES = 11, AGAIN = LOOP + LOOP_BYTES + 3, BYTES = AGAIN + 4 };

typedef struct {
	uint32_t at;          /* the script, 0 none */
	int x, y;             /* 16ths of a world unit */
	int z;                /* ... and over the floor in whole ones */
	int anim, wide;
	uint8_t written[LOOP_BYTES];
} Body;

static void put_body(Body *b) {
	uint8_t s[LOOP_BYTES] = { 0x0A, (uint8_t)b->wide, 0x16, (uint8_t)b->anim, 0x14 };
	put16(s + 5, (uint16_t)(b->x >> 4));
	put16(s + 7, (uint16_t)(b->y >> 4));
	put16(s + 9, (uint16_t)b->z);
	if (!memcmp(s, b->written, sizeof s)) return;
	memcpy(b->written, s, sizeof s);
	emu_write_data(b->at + LOOP, s, sizeof s);
}

static bool make_body(Body *b, NpcList *npcs, int sprite, int flag, int x, int y, int face) {
	*b = (Body){ .x = 16 * x, .y = 16 * y, .anim = face, .wide = WIDE };
	uint32_t asks = npcs->n < 16 && npc_need_sprite(npcs, PEOPLE, sprite) ? npc_trigger(flag) : 0;
	uint8_t s[BYTES] = { 0x08, 0x17, (uint8_t)sprite, 0x44, 0, [LOOP + LOOP_BYTES] = 0x10, 1, 0x02 };
	uint32_t at = asks ? mapslot_alloc(s, sizeof s) : 0;
	if (!at) return false;
	put32(s + 5, asks);
	put32(s + AGAIN, at + LOOP);
	emu_write(at, s, sizeof s);
	b->at = at;
	put_body(b);
	npcs->script[npcs->n++] = at;
	return true;
}

/* Facing (x, y), in 16ths, as BN6 turns whoever is spoken to: one of its four ways */
static int facing(const Body *b, int x, int y) {
	int dx = x - b->x, dy = y - b->y;
	if (abs(dx) > abs(dy)) return dx > 0 ? 1 : 5;
	return dy > 0 ? 3 : 7;
}

static int lan_x(void) { return 16 * bn6_player_x(); }
static int lan_y(void) { return 16 * bn6_player_y(); }

/* ---- the house ---- */

/* The corners she turns at (world units), clear of the furniture, and which of them have straight floor between them,
 * along BN6's own two directions. The big room is a grid, so that there is a way round whoever stands in it. */
enum {
	STAIRS, MEETS, SCREEN, POT, SOFA, SEAT,
	BAR, MIDDLE, KITCHEN, ROOM, FLOOR, TILES, HALL, MAT, FAR,
	COOK, WASH, PREP, PAN, ICE, GARDEN, RACK, ENTRY, EASEL, WALL,
	CORNERS
};
static const struct { int16_t x, y; } corners[CORNERS] = {
	[STAIRS] = { 14, -100 }, [MEETS] = { -12, -100 }, [SCREEN] = { -36, -100 }, [POT] = { -68, -100 }, [SOFA] = { 14, -72 }, [SEAT] = { -12, -72 },
	[BAR] = { 14, -62 }, [MIDDLE] = { 40, -62 }, [KITCHEN] = { 68, -62 },
	[ROOM] = { 14, -12 }, [FLOOR] = { 40, -12 }, [TILES] = { 68, -12 },
	[HALL] = { 14, 36 }, [MAT] = { 40, 36 }, [FAR] = { 68, 36 },
	[COOK] = { 68, -84 }, [WASH] = { 68, -104 }, [PREP] = { 60, -84 }, [PAN] = { 74, -84 }, [ICE] = { 72, -62 }, [GARDEN] = { 88, -12 },
	[RACK] = { -56, 36 }, [ENTRY] = { -48, 36 }, [EASEL] = { 116, 36 }, [WALL] = { 116, 22 },
};
static const uint8_t floors[][2] = {
	{ POT, SCREEN }, { SCREEN, MEETS }, { MEETS, STAIRS }, { MEETS, SEAT }, { STAIRS, SOFA }, { SEAT, SOFA }, { SOFA, BAR },
	{ BAR, MIDDLE }, { MIDDLE, KITCHEN }, { ROOM, FLOOR }, { FLOOR, TILES }, { HALL, MAT }, { MAT, FAR },
	{ BAR, ROOM }, { ROOM, HALL }, { MIDDLE, FLOOR }, { FLOOR, MAT }, { KITCHEN, TILES }, { TILES, FAR },
	{ KITCHEN, ICE }, { KITCHEN, COOK }, { COOK, WASH }, { COOK, PREP }, { COOK, PAN },
	{ TILES, GARDEN }, { HALL, ENTRY }, { ENTRY, RACK }, { FAR, EASEL }, { EASEL, WALL },
};
enum { DAD_X = 20, DAD_Y = -80 };   /* her husband at the bar, as BN6 has him */

/* A chore: where, and the small steps of it over and over, each so far from there, facing so on the way and for so many
 * frames after. BN6 drew her standing and walking: her hands are her steps. */
typedef struct { int8_t dx, dy, face; uint8_t rest; } Step;
static const struct { uint8_t corner, rounds, n; Step step[5]; } chores[MOM_CHORES] = {
	[MOM_SINK] = { WASH, 2, 4, { { 0, 0, 7, 110 }, { -7, 0, 7, 40 }, { 0, 0, 7, 70 }, { 6, 0, 7, 46 } } },
	[MOM_WINDOW] = { GARDEN, 1, 4, { { 0, 0, 1, 150 }, { 0, -9, 1, 120 }, { 0, -9, 7, 40 }, { 0, 0, 1, 130 } } },
	[MOM_PLANT] = { POT, 2, 4, { { 0, -5, 7, 90 }, { 5, -5, 7, 50 }, { 5, -8, 7, 80 }, { 0, -8, 7, 40 } } },
	[MOM_TV] = { SCREEN, 2, 5, { { 8, -8, 7, 36 }, { -3, -8, 7, 20 }, { -13, -8, 7, 28 }, { -20, -8, 7, 40 }, { -6, -8, 7, 20 } } },
	[MOM_FRIDGE] = { ICE, 2, 4, { { 0, 0, 1, 120 }, { -5, 0, 1, 50 }, { -5, 0, 3, 60 }, { 0, 0, 1, 80 } } },
	[MOM_SHOES] = { RACK, 2, 4, { { 0, 0, 7, 60 }, { 8, 0, 7, 50 }, { -8, 0, 7, 60 }, { 0, 0, 7, 40 } } },
	[MOM_PICTURE] = { WALL, 2, 4, { { 0, 0, 7, 60 }, { 0, 12, 7, 110 }, { 0, 0, 7, 36 }, { 4, 0, 7, 30 } } },
	[MOM_STOVE] = { PAN, 2, 3, { { 0, 0, 1, 130 }, { 0, -8, 1, 60 }, { 0, 0, 1, 90 } } },
	[MOM_COUNTER] = { PREP, 2, 4, { { 0, 0, 5, 90 }, { 0, -7, 5, 50 }, { 0, 0, 5, 80 }, { 0, 6, 5, 50 } } },
	[MOM_DOOR] = { ENTRY, 1, 3, { { 0, 0, 5, 170 }, { 0, 0, 3, 50 }, { 0, 0, 5, 110 } } },
	[MOM_DINNER] = { PREP, 3, 3, { { 0, 0, 5, 200 }, { 0, 0, 7, 40 }, { 0, 0, 5, 160 } } },
	[MOM_WATCHING] = { SEAT, 1, 2, { { 0, 0, 7, 240 }, { 6, 0, 7, 120 } } },
};

/* What there is to do at each hour, and which of it as Lan first comes down the stairs, or in at the front door */
enum { AN_HOUR = 4 };
static const struct { uint8_t n, chore[AN_HOUR], from[2]; } hours[MOM_HOURS] = {
	[MOM_MORNING] = { 4, { MOM_SINK, MOM_WINDOW, MOM_PLANT, MOM_TV }, { 0, 1 } },
	[MOM_AFTERNOON] = { 4, { MOM_FRIDGE, MOM_SHOES, MOM_PICTURE, MOM_TV }, { 0, 1 } },
	[MOM_EVENING] = { 4, { MOM_STOVE, MOM_COUNTER, MOM_DOOR, MOM_FRIDGE }, { 0, 2 } },
	[MOM_NIGHT] = { 2, { MOM_DINNER, MOM_STOVE }, { 0, 0 } },
	[MOM_BREAKFAST] = { 2, { MOM_SINK, MOM_WINDOW }, { 0, 1 } },   /* (he is where she would walk to any other) */
};

/* ---- her ---- */

static struct {
	Body mom, dad;
	uint32_t son_at;               /* the scene's Lan: where his animation is written, 0 none of him, */
	int son;                       /* ... and his place among the map's people */
	int hour;
	bool watching, here;
	int seen;                      /* frames Lan has been in the house */
	int came[2];                   /* how often he came down the stairs, in at the front door, this time home */
	int which;                     /* her chore's place among the hour's */
	MomChore chore;
	int step, round, rest;
	uint8_t way[CORNERS + 1];      /* the corners still ahead, her chore's first and the next one last */
	int legs, corner;              /* ... how many, and the last she was at */
	int look, calm, stopped;       /* frames she still looks at him; till she does so again; he has stood in her way */
} M;

void mom_day(int hour, bool watching) {
	M.hour = hour;
	M.watching = watching;
}

void mom_indoors(NpcList *npcs, int group, int number) {
	if (group != LAN_HOUSE_GROUP || number != LAN_HOUSE) return;
	M.here = false;
	M.came[0] = M.came[1] = 0;
	M.mom.at = M.dad.at = 0;
	make_body(&M.mom, npcs, MOM, MOM_FLAG, corners[PREP].x, corners[PREP].y, 5);
	if (M.hour == MOM_NIGHT || M.hour == MOM_BREAKFAST) make_body(&M.dad, npcs, DAD, DAD_FLAG, DAD_X, DAD_Y, 1);
	M.son_at = 0;
	if (M.hour != MOM_BREAKFAST || npcs->n >= 16 || !npc_need_sprite(npcs, WALKERS, LAN)) return;
	uint32_t at = npc_live(WALKERS, LAN, OFF_STAGE, OFF_STAGE, 0, 3, &M.son_at);
	M.son = npcs->n;
	if (at) npcs->script[npcs->n++] = at;
	else M.son_at = 0;
}

void mom_scene_set(int who, int x, int y, int z, int anim) {
	if (who == MOM_SON && M.son_at) npc_set_down(M.son, M.son_at, x, y, z, anim);
	Body *b = who == MOM_HERSELF ? &M.mom : who == MOM_HUSBAND ? &M.dad : NULL;
	if (!b || !b->at) return;
	b->x = 16 * x;
	b->y = 16 * y;
	b->z = z;
	b->anim = anim;
	put_body(b);
}

bool mom_husband_home(void) { return M.dad.at != 0; }

void mom_place(int *x, int *y) {
	*x = M.mom.x >> 4;
	*y = M.mom.y >> 4;
}

int mom_towards(int x, int y) {
	int dx = (M.mom.x >> 4) - x, dy = (M.mom.y >> 4) - y;
	if (12 * abs(dy) < 5 * abs(dx)) return dx > 0 ? 1 : 5;
	if (12 * abs(dx) < 5 * abs(dy)) return dy > 0 ? 3 : 7;
	return dx > 0 ? (dy > 0 ? 2 : 0) : dy > 0 ? 4 : 6;
}

MomChore mom_chore(bool *walks) {
	*walks = M.legs > 0;
	return M.chore;
}

/* The spot from a to b nearest v */
static int between(int v, int a, int b) {
	int lo = a < b ? a : b, hi = a < b ? b : a;
	return v < lo ? lo : v > hi ? hi : v;
}

/* Lan stands within REACH of the floor between two corners */
static bool lan_on(int a, int b) {
	int px = bn6_player_x(), py = bn6_player_y();
	int dx = px - between(px, corners[a].x, corners[b].x), dy = py - between(py, corners[a].y, corners[b].y);
	return dx * dx + dy * dy < REACH * REACH;
}

/* The fewest corners from `at` to `to` over floors Lan is not on, the next one last: how many, -1 where he is on every way */
static int route(int at, int to, uint8_t *way) {
	int8_t from[CORNERS];
	uint8_t queue[CORNERS];
	int n = 0, head = 0, tail = 0;
	memset(from, -1, sizeof from);
	from[at] = (int8_t)at;
	queue[tail++] = (uint8_t)at;
	while (head < tail && from[to] < 0) {
		int k = queue[head++];
		for (unsigned i = 0; i < sizeof floors / sizeof *floors; ++i) {
			int a = floors[i][0], b = floors[i][1], next = a == k ? b : b == k ? a : -1;
			if (next < 0 || from[next] >= 0 || lan_on(a, b)) continue;
			from[next] = (int8_t)k;
			queue[tail++] = (uint8_t)next;
		}
	}
	if (from[to] < 0) return -1;
	for (int k = to; k != at; k = from[k]) way[n++] = (uint8_t)k;
	return n;
}

/* She leaves for chore `which` of the hour's, by a way Lan is not on: false where there is none */
static bool leave(int which) {
	uint8_t way[CORNERS + 1];
	MomChore to = M.watching ? MOM_WATCHING : (MomChore)hours[M.hour].chore[which];
	int n = route(M.corner, chores[to].corner, way);
	if (n < 0) return false;
	/* (first back to the corner she stands by, or was last at) */
	if (M.mom.x != 16 * corners[M.corner].x || M.mom.y != 16 * corners[M.corner].y) way[n++] = (uint8_t)M.corner;
	memcpy(M.way, way, (size_t)n);
	M.legs = n;
	M.which = which;
	M.chore = to;
	M.step = M.round = M.rest = M.stopped = 0;
	return true;
}

static void next_chore(void) {
	int n = hours[M.hour].n;
	for (int k = 1; k <= n; ++k)
		if (leave((M.which + k) % n)) return;
	M.round -= M.round > 0;   /* (he is on every way: some more of the same) */
}

/* A step of hers towards (x, y), 16ths, along one of the floor's directions at a time, facing `face` (-1: where she
 * goes); true once there. Where Lan is in her way she stands and looks at him. */
static bool walk(int x, int y, int face, int speed) {
	Body *b = &M.mom;
	int dx = x - b->x, dy = y - b->y;
	if (!dx && !dy) return true;
	if (dx) dy = 0;
	int far = abs(dx + dy), by = far < speed ? far : speed, sx = (dx > 0) - (dx < 0), sy = (dy > 0) - (dy < 0);
	int px = lan_x() - b->x, py = lan_y() - b->y;
	if (px * sx + py * sy > 0 && px * px + py * py < 16 * 16 * REACH * REACH) {
		b->anim = facing(b, lan_x(), lan_y());
		++M.stopped;
		return false;
	}
	M.stopped = 0;
	b->x += sx * by;
	b->y += sy * by;
	b->anim = (face >= 0 ? face : sx ? (sx > 0 ? 1 : 5) : sy > 0 ? 3 : 7) + WALKS;
	return false;
}

static void go(void) {
	const int to = M.way[M.legs - 1];
	if (walk(16 * corners[to].x, 16 * corners[to].y, -1, STRIDE)) {
		M.corner = to;
		--M.legs;
	} else if (M.stopped > (to == ENTRY ? STAYS : PATIENCE)) {
		M.stopped = 0;
		if (!leave(M.which)) next_chore();
	}
}

static void work(void) {
	const Step *s = &chores[M.chore].step[M.step];
	const int cx = corners[M.corner].x, cy = corners[M.corner].y;
	if (!walk(16 * (cx + s->dx), 16 * (cy + s->dy), s->face, SHUFFLE)) return;
	M.mom.anim = s->face;
	if (++M.rest < s->rest) return;
	M.rest = 0;
	if (++M.step < chores[M.chore].n) return;
	M.step = 0;
	++M.round;
	if (M.watching) {
		if (M.chore != MOM_WATCHING) leave(M.which);
	} else if (M.round >= chores[M.chore].rounds) next_chore();
}

static bool lan_by(int corner) {
	int x = bn6_player_x() - corners[corner].x, y = bn6_player_y() - corners[corner].y;
	return x * x + y * y < CLEAR * CLEAR;
}

/* Lan comes in: she has been at it for a while, or, where it is at the door he came in by, she is on her way there */
static void arrive(void) {
	const int n = hours[M.hour].n;
	bool front = lan_by(ENTRY);
	int first = hours[M.hour].from[front] + M.came[front]++;
	M.here = true;
	M.seen = M.step = M.round = M.rest = M.legs = M.look = M.calm = M.stopped = 0;
	for (int k = 0; k < n; ++k) {
		M.which = (first + k) % n;
		M.chore = M.watching ? MOM_WATCHING : (MomChore)hours[M.hour].chore[M.which];
		M.corner = chores[M.chore].corner;
		if (front || !lan_by(M.corner)) break;
	}
	Step s = chores[M.chore].step[0];
	if (front && lan_by(M.corner)) {
		M.way[M.legs++] = (uint8_t)M.corner;
		if (M.corner != ENTRY) M.way[M.legs++] = ENTRY;
		M.corner = HALL;
		s = (Step){ .face = 5 };
	}
	M.mom.x = 16 * (corners[M.corner].x + s.dx);
	M.mom.y = 16 * (corners[M.corner].y + s.dy);
	M.mom.anim = s.face;
	M.mom.wide = NARROW;
	/* (a scene may have had them elsewhere) */
	M.dad.x = 16 * DAD_X;
	M.dad.y = 16 * DAD_Y;
	M.mom.z = M.dad.z = 0;
}

void mom_away(void) { M.here = false; }

/* She hears him come in, and looks up as he passes close */
static bool looks_up(void) {
	int x = lan_x() - M.mom.x, y = lan_y() - M.mom.y;
	if (M.calm > 0) --M.calm;
	if (M.seen == HEARS) M.look = M.watching ? SOON - 1 : LOOKS;
	else if (!M.legs && !M.calm && !M.look && M.seen > HEARS && x * x + y * y < 16 * 16 * NEAR * NEAR) M.look = LOOKS;
	if (!M.look) return false;
	M.calm = CALM;
	--M.look;
	return true;
}

/* With something to tell she goes to meet him as he comes down the stairs; told, back to the TV */
static void meet(void) {
	if (M.legs || M.look) return;
	if (M.watching && M.corner == SEAT && M.seen == COMES && lan_y() < M.mom.y) M.way[0] = MEETS;
	else if (!M.watching && M.corner == MEETS) M.way[0] = SEAT;
	else return;
	M.legs = 1;
	M.step = M.rest = 0;
}

void mom_frame(bool spoken_with) {
	if (!M.mom.at) return;
	if (!M.here) arrive();
	++M.seen;
	meet();
	if (spoken_with) {
		M.look = LOOKS / 2;
		M.stopped = 0;
	}
	if (looks_up() || (M.watching && M.corner == MEETS && !M.legs)) M.mom.anim = facing(&M.mom, lan_x(), lan_y());
	else if (M.legs) go();
	else work();
	/* (as wide as a talker once he is clear of her: he would be held inside) */
	int x = lan_x() - M.mom.x, y = lan_y() - M.mom.y;
	if (M.legs) M.mom.wide = NARROW;
	else if (x * x + y * y > 16 * 16 * REACH * REACH) M.mom.wide = WIDE;
	put_body(&M.mom);
	if (!M.dad.at) return;
	bool greets = M.seen >= HEARS && M.seen < HEARS + LOOKS;
	M.dad.anim = spoken_with || greets ? facing(&M.dad, lan_x(), lan_y()) : M.seen % 460 < 380 ? 1 : 7;
	put_body(&M.dad);
}
