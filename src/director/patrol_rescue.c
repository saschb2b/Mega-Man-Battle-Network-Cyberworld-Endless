/* A lost Navi with a virus on either side of him, on the first floor of
 * the third and the sixth act of every trip (docs/game/last-one-back.md).
 * What the drill was for: GutsMan hammers one flank and MegaMan fights
 * the other, on the run's own HP. The chip GutsMan gives for it is this
 * dive's, better further down. The friendship keeps who came home. */
#include "patrol_crew.h"

#include <stdlib.h>
#include <string.h>
#include "audio.h"
#include "bn6_panels.h"
#include "chip_pool.h"
#include "data.h"
#include "debug.h"
#include "director_layer.h"
#include "director_state.h"
#include "flags.h"
#include "friends.h"
#include "group_pool.h"
#include "layer_objs.h"
#include "liberation_field.h"
#include "loot.h"
#include "netmap.h"
#include "reward_pick.h"
#include "script_kit.h"
#include "talk.h"
#include "xchips.h"
#include "xchips_partner.h"

#define F friendship
/* BN4's own numbers for what GutsMan is good for, by how deep we are */
static const int bn4_punch[] = { 155, 156 }, bn4_guts[] = { 224, 225 };

static struct {
	Foe side[2];           /* one flank's virus and the other's, both ways the same version */
	char name[2][24];
	PickOffer gift;
	int pick;              /* what MegaMan took, -1 not yet */
	bool ran, told;        /* he ran from the fight; the walk back up was told before a CONTINUE */
} S;

static bool deep(void) { return run.depth > 9; }

/* ---- who, against what, for which chip ---- */

static uint32_t mixed(uint32_t h) {
	h ^= h >> 15;
	h *= 0x2C1B3C6Du;
	h ^= h >> 12;
	h *= 0x297A2D39u;
	return h ^ h >> 15;
}

/* Two of BN6's own families that hold a flank at the strength of the
 * act's Servers. By the layer's seed alone: a CONTINUE meets the same
 * two, and no other roll of the run moves. */
static bool flanks(void) {
	static GroupFill fit[GROUP_POOL_MAX];
	const GroupFam *pool;
	int n = group_pool(&pool), found = 0;
	GroupLimits l = group_limits_kind(run.depth, loot_stage_allowed(run.depth), 1u, run.helpers & HELP_GENTLE ? GROUP_PLAIN : GROUP_CHALLENGE);
	/* (from the second time round no two of a kind have a battle's HP) */
	for (int least = 1; least >= 0 && found < 2; --least)
		for (int i = found = 0; i < n; ++i)
			if (!pool[i].net && partner_family(pool[i].family) && group_same(pool, i, 2, least, &l, &fit[found])) ++found;
	if (emu_debug_on()) fprintf(stderr, "rescue: %d families can hold a flank at depth %d\n", found, run.depth);
	if (found < 2) return false;
	uint32_t h = mixed(run.layer_seed ^ 0x53545547u);
	int one = (int)(h % (unsigned)found), other = (one + 1 + (int)(mixed(h) % (unsigned)(found - 1))) % found;
	const int pick[2] = { one, other };
	for (int k = 0; k < 2; ++k) {
		const GroupFam *f = &pool[fit[pick[k]].fam[0]];
		int v = fit[pick[k]].ver[0];
		S.side[k] = (Foe){ FOE_VIRUS, f->family, v, f->lean == GROUP_BACK ? 5 : 4, 1, f->ver[v].id };
		enemy_name(S.side[k].id, S.name[k], sizeof S.name[k]);
	}
	return true;
}

/* A chip of BN4's that plays in this run, in the folder's code */
static bool chip(int bn4, PickChoice *c) {
	int id = xchips_bn4_paid(bn4);
	if (id <= 0 || chip_pool_tier(id) < 0) return false;
	char letter = loot_folder_code(id, true);
	if (!letter) {
		ChipInfo ci;
		chip_info(id, &ci);
		if (ci.ncodes <= 0) return false;
		letter = ci.codes[0];
	}
	*c = (PickChoice){ .what = PICK_CHIP, .id = (uint16_t)id, .code = (uint8_t)(letter == '*' ? CHIP_CODE_STAR : letter - 'A'), .script = -1 };
	return true;
}

/* His punch, a grade up where the folder holds all it may of this one.
 * Later rescues of a friendship offer GutsMan himself beside it. */
static bool gifts(void) {
	int grade = deep();
	S.gift = (PickOffer){ .skip = PICK_B_NOTHING };
	if (!chip(bn4_punch[grade], &S.gift.c[0])) return false;
	if (!grade && loot_folder_full(S.gift.c[0].id)) chip(bn4_punch[1], &S.gift.c[0]);
	S.gift.n = 1;
	return true;
}

static bool offers_himself(void) {
	if (F.rescues < 2) return false;
	if (S.gift.n == 1 && chip(bn4_guts[deep()], &S.gift.c[1])) S.gift.n = 2;
	return S.gift.n > 1;
}

/* ---- the corner ---- */

typedef struct { int a, b; } Way;                       /* a diagonal step: the world's X runs up right, its Y down right */
typedef struct { int x, y, score; Way tip, guts; } Corner;   /* from a panel, the corner beside it and GutsMan's place */

/* One step that way there is floor, joined to the panel on both sides,
 * with nobody else near. How little it makes of a corner, or -1. */
static int corner(int x, int y, Way w) {
	int gx = x + w.b, gy = y - w.a;
	if (!patrol_vacant(gx, gy, 2) || layer.cell[y][gx] != C_PATH || layer.cell[gy][x] != C_PATH) return -1;
	if (layer.level[gy][gx] != layer.level[y][x]) return -1;
	int ways = (layer.cell[y][gx + w.b] == C_PATH) + (layer.cell[gy - w.a][x] == C_PATH);
	bool edge = layer.cell[gy][gx + w.b] != C_PATH && layer.cell[gy - w.a][gx] != C_PATH;
	/* The chat box covers the bottom of the picture. */
	int low = w.a == w.b ? 1 : w.a < 0 ? 4 : 0;
	return 8 * ways + (edge ? 0 : 6) + low + (patrol_vacant(gx, gy, 4) ? 0 : 20);
}

/* The Navi in the corner's tip and a virus on each of the two panels
 * beside it, the left one first as in the question */
static void stand(Patrol *p, const Corner *c) {
	enum { TIP = 34, NEAR = 13, FAR = 37, FRIEND = 25 };   /* from the panel's centre, world units */
	int x, y, a = c->tip.a, b = c->tip.b, swap = a > b;
	netmap_world(c->x, c->y, &x, &y);
	p->spot[LEAD] = (SDL_Point){ x + FRIEND * c->guts.a, y + FRIEND * c->guts.b };
	p->spot[GUEST] = (SDL_Point){ x + TIP * a, y + TIP * b };
	p->spot[VIRUS + swap] = (SDL_Point){ x + FAR * a, y + NEAR * b };
	p->spot[VIRUS + !swap] = (SDL_Point){ x + NEAR * a, y + FAR * b };
	p->z = layer.level[c->y][c->x] ? netmap_rise() : 0;
	p->gx = c->x + c->guts.b;
	p->gy = c->y - c->guts.a;
	p->people = PATROL_MOST;
}

/* How far from `at` on the picture somebody stands, in pixels */
static SDL_Point seen_from(SDL_Point at, SDL_Point who) {
	int dx = who.x - at.x, dy = who.y - at.y;
	return (SDL_Point){ dx + dy, (dy - dx) / 2 };
}

static bool over(SDL_Point at, SDL_Point who, int wide, int tall) {
	SDL_Point d = seen_from(at, who);
	return abs(d.x) < wide && abs(d.y) < tall;
}

static int steps(SDL_Point at, SDL_Point who) {
	SDL_Point d = seen_from(at, who);
	return abs(d.x) + 2 * abs(d.y);
}

static bool in_the_way(SDL_Point at, SDL_Point who) {
	enum { ROOM = 20 };
	int dx = who.x - at.x, dy = who.y - at.y;
	return dx * dx + dy * dy < ROOM * ROOM;
}

/* Nobody where MegaMan comes in. Best with everybody on that first
 * picture and nobody over anybody else, GutsMan beside him: how far off
 * that is, or -1. */
static int view(const Patrol *p) {
	enum { BESIDE = 24, TALL = 30, WIDE = 100, HIGH = 54, COVERED = 100, PARTNER = 44 };
	const SDL_Point *at = p->spot;
	int off = 0;
	for (int i = 0; i < p->people; ++i) {
		if (in_the_way(p->in, at[i]) || in_the_way((SDL_Point){ D.start_x, D.start_y }, at[i])) return -1;
		if (over(p->in, at[i], BESIDE, TALL)) off += COVERED;
		if (i != LEAD && over(at[LEAD], at[i], BESIDE, TALL / 2)) off += COVERED / 2;
	}
	if (!over(p->in, at[GUEST], WIDE, HIGH)) off += 2 * COVERED;
	return off + steps(p->in, at[GUEST]) / 4 + SDL_max(steps(p->in, at[LEAD]) - PARTNER, 0);
}

/* GutsMan calls from one of the platform's sides where he can. */
static void consider(Patrol *p, int x, int y, Corner *best) {
	static const Way ways[] = { { -1, -1 }, { 1, 1 }, { 1, -1 }, { -1, 1 } };
	for (int i = 0; i < 4; ++i)
		for (int k = 0; k < 4; ++k) {
			int tip = corner(x, y, ways[i]), guts = corner(x, y, ways[k]);
			if (i == k || tip < 0 || guts < 0) continue;
			Corner c = { x, y, 8 * tip + guts / 20 + 4 * (k / 2), ways[i], ways[k] };
			stand(p, &c);
			int off = view(p);
			c.score += off;
			if (off >= 0 && c.score < best->score && patrol_passable(p, layer.level[y][x])) *best = c;
		}
}

/* Around the panel MegaMan comes in on, or one near it */
static bool cornered(Patrol *p) {
	enum { NOWHERE = 9999, AROUND = 2 };
	Corner best = { .score = NOWHERE };
	int sx, sy;
	if (!netmap_panel(D.start_x, D.start_y, &sx, &sy)) return false;
	for (int y = sy - AROUND; y <= sy + AROUND; ++y)
		for (int x = sx - AROUND; x <= sx + AROUND; ++x)
			if (x >= 2 && y >= 2 && x < MAP_W - 2 && y < MAP_H - 2 && layer.cell[y][x] == C_PATH && layer.level[y][x] == layer.level[sy][sx])
				consider(p, x, y, &best);
	p->people = 0;
	if (best.score == NOWHERE) return false;
	stand(p, &best);
	return true;
}

/* ---- the scene ---- */

static uint32_t here(void) { return run.layer_seed ? run.layer_seed : 1; }

/* Who is lost: the next of them, or the same one again on a layer whose
 * checkpoint is from before he was counted. */
static int passenger(void) {
	bool counted = F.rescues && F.rescue_layer == here();
	return (F.rescues - counted) % PATROL_PASSENGERS;
}

bool patrol_rescue_begin(Patrol *p) {
	memset(&S, 0, sizeof S);
	S.pick = -1;
	if (!gifts() || !flanks() || !cornered(p)) { p->people = 0; return false; }
	p->story = passenger();
	p->rescue = true;
	for (int k = 0; k < 2; ++k) {
		den_motion_begin(&p->virus[k], S.side[k].family);
		p->form[k] = S.side[k].version;
	}
	return true;
}

/* The state holds the layer's flags and is read after the layer is made. */
void patrol_rescue_resume(Patrol *p) {
	if (flag_get(LAYER_RESCUE_PAID_FLAG)) { p->scene = GONE; return; }
	if (!flag_get(LAYER_RESCUE_WON_FLAG)) return;
	S.told = true;
	p->people = VIRUS;
	p->scene = FREED;
	p->age = 0;
}

/* Another layer begins. He'll bring it up if we went by without him. */
void patrol_rescue_left(const Patrol *p) {
	bool open = p->rescue && (p->scene == TRAPPED || p->scene == ARRIVING);
	if (!open || p->seed != run.seed || run.depth != p->depth + 1) return;
	F.rescued = WALKED_BY;
	friends_save();
}

bool patrol_rescue_ask(Patrol *p) {
	const char *const option[] = { S.name[0], S.name[1], "Not now" };
	if (!patrol_ask(p->tried ? patrol_invite(true) : patrol_alarm(p->story, deep(), S.ran), patrol_passenger_face(p->story), FACE_GUTS, option, 3, NULL)) return false;
	S.ran = false;
	return true;
}

/* MegaMan has his back to GutsMan. Two of the virus he picked stand in
 * front of him, one of the other kind behind. */
void patrol_rescue_fight(Patrol *p) {
	static const int rows[][2] = { { 0, 2 }, { 0, 1 }, { 2, 1 }, { 1, 0 } };
	const int *row = rows[mixed(run.layer_seed + (unsigned)p->side) % 4];
	Foe mine = S.side[p->side], his = S.side[!p->side];
	Encounter e = { .biome = run.biome, .nfoes = 3, .from_biome = -1, .from_pick = -1 };
	e.foes[0] = e.foes[2] = mine;
	e.foes[1] = his;
	e.foes[0].row = row[0];
	e.foes[2].row = row[1];
	e.foes[2].col = 9 - mine.col;
	lib_field_apply(&e, BN6_SIDES_SURROUNDED);
	++e.player;   /* column three is the hammer's */
	p->foe = his.id;
	p->hammer = -1;
	p->swung = p->seen = p->hit = false;
	p->swing = 0;
	p->scene = BATTLE;
	set_encounter(&e, true);
	D.challenge = true;
}

void patrol_rescue_over(Patrol *p, bool won) {
	p->age = 0;
	if (!won) {
		p->scene = TRAPPED;
		p->tried = false;
		S.ran = true;
		return;
	}
	flag_set(LAYER_RESCUE_WON_FLAG);
	p->people = VIRUS;
	p->scene = FREED;
	if (F.rescue_layer != here() && F.rescues < UINT8_MAX) ++F.rescues;
	F.rescue_layer = here();
	F.rescued = F.news = HOME_SAFE;
	friends_save();
}

static void picked(int row) { if (row >= 0 && row < S.gift.n) S.pick = row; }

static bool give(void) {
	static TextArchive t;
	const PickChoice *c = &S.gift.c[S.pick];
	ChipInfo ci;
	chip_info(c->id, &ci);
	bool first = true;
	ta_begin(&t);
	ta_script(&t);
	if (S.gift.n > 1) ta_pages(&t, patrol_present(!S.pick), FACE_GUTS, &first);
	ta_give_chip(&t, c->id, c->code, 1);
	ta_flag_set(&t, LAYER_RESCUE_PAID_FLAG);
	ta_got_chip(&t, ci.name, c->code, &first);
	ta_pages(&t, patrol_until_then(), FACE_GUTS, &first);
	ta_end(&t);
	return !t.full && talk_archive(&t, 0);
}

/* Each step waits for the last box to close. */
void patrol_rescue_frame(Patrol *p) {
	enum { BREATH = 42 };
	if (p->scene == FREED) {
		if (++p->age == 1) audio_sfx(SFX_MATERIALIZE);
		if (p->age < BREATH) return;
		bool pick = offers_himself();
		if (talk_start(S.told ? patrol_freed_again(pick) : patrol_freed(p->story, pick), patrol_passenger_face(p->story))) p->scene = THANKING;
	} else if (p->scene == THANKING) {
		p->scene = REWARD;
		reward_pick_open_cb(PICK_FRIEND, &S.gift, picked);
	} else if (p->scene == REWARD) {
		if (flag_get(LAYER_RESCUE_PAID_FLAG)) { p->scene = LEAVING; p->age = 0; }
		else if (S.pick >= 0) give();
	}
}

void patrol_rescue_describe(const Patrol *p, FILE *f) {
	if (!p->rescue) return;
	fprintf(f, "brought %u\nlasttrip %u\nflanks %s|%s\ngifts", F.rescues, F.rescued, S.name[0], S.name[1]);
	for (int i = 0; i < S.gift.n; ++i) fprintf(f, " %d%c", S.gift.c[i].id, S.gift.c[i].code == CHIP_CODE_STAR ? '*' : 'A' + S.gift.c[i].code);
	fputc('\n', f);
}
