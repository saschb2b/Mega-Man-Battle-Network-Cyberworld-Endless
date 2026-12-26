/* The chip runs as a family of BN6's attacks. The sprite preload and
 * the uncounted mid-fight spawn are the same ones battle_swap.c uses.
 * All transient state belongs to the calling core, including rollback.
 *
 * Once out, the virus is BN6's own and runs its family's code. What is ours
 * is when: it strikes at once where its attack reaches (partner_moves.c),
 * stands until a foe is there where it does not, tries again when it missed,
 * and goes home once a hit has landed. Its arrival and its wind-up, made to
 * be read and dodged by MegaMan, run two of their frames in one. A foe
 * deleted earns it one more strike, once a call. Its deletion is BN6's, its
 * way home the same steps without the explosion
 * (docs/game/virus-partner-call.md). */
#include "partner_call.h"

#include <stdio.h>
#include <string.h>

#include "bn6.h"
#include "bn6_called.h"
#include "claims.h"
#include "debug.h"
#include "emu.h"
#include "hook.h"
#include "panel_strikes.h"
#include "partner_moves.h"
#include "xattack_grow.h"
#include "xchips_partner.h"

enum { SEATS = 4, SLOTS = BN6_T1_COUNT + BN6_T3_COUNT };
enum {
	WINDOW = 300,     /* frames of the fight from the call in which a strike may begin */
	AGAIN = 120,      /* ... at least so many more after the first foe's deletion */
	SWING = 60,       /* ... the last of them in which it strikes at an empty row */
	OVERTIME = 200,   /* ... and what a strike begun in the last one may take */
	AFTER = 16,       /* frames from its last hit to its way home, its strike over */
	LINGER = 32,      /* ... its strike not over */
	FADE = 16,        /* frames of its way home */
	TURNS = 24,       /* frames from its last hit in which a HeadyA's face is on its way back */
};
typedef enum { GONE, OUT, HOME } Where;   /* its call: none, on the field, on its way home */

typedef struct {
	uint32_t owner, body;
	PartnerResult result;
	uint16_t power;               /* the chip's damage as he used it, Atk+ and all */
	uint16_t age, until, quiet;   /* frames of the fight since the call, the last a strike may begin in, since its last hit */
	uint16_t doing;               /* its action and the phase of it as this frame began */
	uint8_t where;
	uint8_t hits;                 /* its strike's so far */
	bool more, twice;             /* a deletion's strike owed; and given, one a call */
	bool spent;                   /* its strike's power dealt, what is left of it harmless */
	bool marked;                  /* a DarkMech's first touch landed: its cut deals the rest */
	bool stands, breaks, hurries; /* this frame: nothing of its own run; its attack ended; two of its own in one */
} Caller;
typedef struct {
	Caller seat[SEATS];
	uint8_t of[SLOTS];   /* seat + 1 of each virus called and each thing it made, a wave's next panel too: the first kind's slots, then the third's */
	HookRegs saved;
	uint32_t clock;
	unsigned which, enemy, px, py, side;
	uint16_t crew_hp[SEATS];
	bool loading, crew, active;
} Field;
static Field field[HOOK_CORES];

void partner_call_begin(int chip, int hp) {
	emu_sync();
	Field *f = &field[hook_slot()];
	memset(f, 0, sizeof *f);
	f->seat[0].result.chip = (uint16_t)chip;
	f->seat[0].result.hp = (uint16_t)hp;
}

PartnerResult partner_call_result(void) {
	emu_sync();
	const Caller *c = &field[hook_slot()].seat[0];
	PartnerResult r = c->result;
	r.out = c->where != GONE;
	return r;
}

void partner_call_share(int slot, unsigned seat, uint16_t hp) {
	if ((unsigned)slot >= HOOK_CORES || seat >= SEATS) return;
	Field *f = &field[slot];
	if (!seat) memset(f, 0, sizeof *f);
	f->crew = true;
	f->crew_hp[seat] = hp;
}

bool partner_call_take(int slot, unsigned seat) {
	if ((unsigned)slot >= HOOK_CORES || seat >= SEATS) return false;
	PartnerResult r = field[slot].seat[seat].result;
	if (!r.calls) return false;
	partner_call_begin(r.chip, r.hp);
	field[hook_slot()].seat[0].result = r;
	return true;
}

int partner_call_out(void) {
	Field *f = &field[hook_slot()];
	if (hook_slot() || f->active) memset(f, 0, sizeof *f);
	const PartnerResult *c = &f->seat[0].result;
	return c->hp ? 0 : c->chip;
}

/* ---- whose an object is ---- */

/* an object's slot among the actors and the attacks, -1 another kind's */
static int slot_of(uint32_t o) {
	if (o >= BN6_T1_OBJECTS && o < BN6_T1_OBJECTS + BN6_T1_COUNT * BN6_T1_SIZE) return (int)((o - BN6_T1_OBJECTS) / BN6_T1_SIZE);
	if (o >= BN6_T3_OBJECTS && o < BN6_T3_OBJECTS + BN6_T3_COUNT * BN6_T1_SIZE) return (int)(BN6_T1_COUNT + (o - BN6_T3_OBJECTS) / BN6_T1_SIZE);
	return -1;
}

static uint32_t in_slot(int i) {
	return i < BN6_T1_COUNT ? BN6_T1_OBJECTS + (uint32_t)i * BN6_T1_SIZE : BN6_T3_OBJECTS + (uint32_t)(i - BN6_T1_COUNT) * BN6_T1_SIZE;
}

static Caller *whose(Field *f, uint32_t o) {
	int i = slot_of(o);
	return i >= 0 && f->of[i] ? &f->seat[f->of[i] - 1] : NULL;
}

/* the call whose virus `o` is, while it is on the field */
static Caller *called(uint32_t o) {
	Field *f = &field[hook_slot()];
	Caller *c = f->active ? whose(f, o) : NULL;
	return c && c->where != GONE && c->body == o ? c : NULL;
}

static bool present(uint32_t o) { return slot_of(o) >= 0 && (hook_read8(o + BN6_T1_IN_PLAY) & 1); }

/* whether slot `i` holds something of this call's: its virus, a part of it, or a thing of its strike */
static bool its(const Field *f, const Caller *c, int i) { return f->of[i] && &f->seat[f->of[i] - 1] == c && present(in_slot(i)); }

/* a body, a shot or a wave made harmless */
static void disarm(uint32_t hit) {
	hook_write16(hit + BN6_COLL_DAMAGE, 0);
	hook_write8(hit + BN6_COLL_SETUP_ARG, 0);
}

/* what each hit of its strike deals: a share of its chip's */
static unsigned share(const Caller *c) {
	PartnerBlow b = partner_blow(partner_ai(c->result.chip), partner_form(c->result.chip));
	unsigned power = c->power & BN6_DAMAGE_POINTS;
	if (!power || !b.hits) return 0;
	if (c->marked && power > BN6_DARKMECH_MARK) power -= BN6_DARKMECH_MARK;
	power = (power + b.hits / 2u) / b.hits;
	return power ? power : 1;
}

/* ---- the chip used ---- */

static bool panel(Field *f, uint32_t owner) {
	unsigned y = hook_read8(owner + BN6_T1_PANEL_Y);
	if (y < 1 || y > 3) return false;
	for (unsigned i = 1; i <= 6; ++i) {
		unsigned x = f->side ? i : 7 - i;
		uint32_t p = BN6_FIELD_PANELS + (y * BN6_FIELD_COLUMNS + x) * BN6_PANEL_SIZE;
		if (hook_read8(p + BN6_PANEL_ALLIANCE) != f->side || hook_read8(p + BN6_PANEL_TYPE) <= BN6_PANEL_HOLE ||
		    hook_read32(p + BN6_PANEL_RESERVER) || x == hook_read8(owner + BN6_T1_PANEL_X)) continue;
		f->px = x;
		f->py = y;
		return true;
	}
	return false;
}

static HookAct finish(HookRegs *r) {
	r->r[12] = BN6_EXIT_ATTACK | 1;
	return HOOK_JUMP;
}

static unsigned caller(const Field *f, uint32_t owner) {
	for (unsigned i = 0; i < SEATS; ++i) {
		if (f->crew) {
			if (hook_read32(BN6_BATTLE_PLAYERS + i * BN6_SIDE_PARTNER) == owner) return i;
		} else if (!f->seat[i].owner || f->seat[i].owner == owner) return i;
	}
	return SEATS;
}

static HookAct begin(HookRegs *r, void *user) {
	(void)user;
	Field *f = &field[hook_slot()];
	uint32_t owner = r->r[5], vars = hook_read32(owner + BN6_T1_AI_DATA) + BN6_AI_ATTACK_VARS;
	unsigned chip = hook_read16(vars + BN6_ATTACK_CHIP);
	int family = partner_ai((int)chip);
	if (!family || !present(owner)) return finish(r);
	f->side = hook_read8(owner + BN6_T1_ALLIANCE);
	if (f->side > 1 || !panel(f, owner)) return finish(r);
	unsigned seat = caller(f, owner);
	if (seat == SEATS || f->crew_hp[seat] == 1) return finish(r);
	Caller *c = &f->seat[seat];
	if (c->where != GONE || (c->result.chip == chip && !c->result.hp)) return finish(r);
	c->owner = owner;
	c->power = hook_read16(vars + BN6_ATTACK_DAMAGE);
	f->active = true;
	f->which = seat;
	f->enemy = chip - PARTNER_FIRST + 1;
	f->saved = *r;
	f->loading = true;
	r->r[0] = 4 * BN6_SPRITES_VIRUSES;
	r->r[1] = (uint32_t)family;
	r->lr = (FREE_PARTNER + 4) | 1;
	r->r[12] = BN6_SPRITE_DECOMPRESS | 1;
	return HOOK_JUMP;
}

/* The virus on its panel: its call's clock at 0 */
static void arrived(Field *f, Caller *c, uint32_t o) {
	uint16_t chip = (uint16_t)(PARTNER_FIRST + f->enemy - 1), carried = f->crew_hp[f->which];
	if (c->result.chip != chip) {
		c->result.hp = hook_read16(o + BN6_T1_HP);
		if (carried && carried - 1 < c->result.hp) c->result.hp = (uint16_t)(carried - 1);
	}
	c->result.chip = chip;
	hook_write16(o + BN6_T1_HP, c->result.hp);
	++c->result.calls;
	c->body = o;
	c->where = OUT;
	c->age = c->quiet = 0;
	c->until = partner_ai(chip) == PET_WINDBOX ? (uint16_t)(partner_wind(partner_form(chip)) * 60) : WINDOW;
	c->hits = 0;
	c->more = c->twice = c->spent = c->marked = c->stands = c->breaks = c->hurries = false;
	f->of[slot_of(o)] = (uint8_t)(f->which + 1);
	if (emu_debug_on()) fprintf(stderr, "call: virus %u on %u,%u at %08x hp %u power %u\n", f->enemy, f->px, f->py, o, c->result.hp, c->power);
}

static HookAct returned(HookRegs *r, void *user) {
	(void)user;
	Field *f = &field[hook_slot()];
	if (f->loading) {
		f->loading = false;
		r->r[0] = f->enemy;
		r->r[1] = f->px;
		r->r[2] = f->py;
		r->r[3] = f->side;
		r->r[5] = f->saved.r[5];
		r->lr = (FREE_PARTNER + 4) | 1;
		r->r[12] = BN6_SPAWN_ENEMY_1 | 1;
		return HOOK_JUMP;
	}
	uint32_t o = r->r[0];
	if (present(o) && hook_read16(o + BN6_T1_NAME_ID) == f->enemy) arrived(f, &f->seat[f->which], o);
	*r = f->saved;
	return finish(r);
}

/* ---- what it does while it is out ---- */

/* What struck one of its things, where that was a foe's body and nothing
 * else, taken back as BN6 takes a hit back (0x0801A686). */
static void brushed(uint32_t o) {
	uint32_t hit = hook_read32(o + BN6_T1_COLLISION), by = hit && hook_read32(hit + BN6_COLL_OBJECT) == o ? hook_read32(hit + BN6_COLL_STRUCK_BY) : 0;
	if (!by) return;
	for (int i = 0; i < BN6_T1_COUNT; ++i) {
		uint32_t p = hook_read32(in_slot(i) + BN6_T1_COLLISION);
		if (present(in_slot(i)) && p) by &= ~hook_read32(p + BN6_COLL_INDEX_BIT);
	}
	if (by) return;
	hook_write32(hit + BN6_COLL_STRUCK_BY, 0);
	hook_write8(hit + BN6_COLL_HIT, 0);
	hook_write8(hit + BN6_COLL_STATUS_TAKEN, 0);
	hook_write16(hit + BN6_COLL_PUSH_TAKEN, 0);
	for (uint32_t k = 0; k < 5; ++k) {
		hook_write16(hit + BN6_COLL_HIT_DAMAGES + 2 * k, 0);
		hook_write16(hit + BN6_COLL_ELEM_DAMAGES + 2 * k, 0);
	}
}

/* Its frame, before BN6 takes the hits on it up: mid-attack, the bodies it
 * runs into do not harm it (a flight down the row or a claw in a Navi's face
 * cost it HP each frame). A HeadyA's face is a thing of its own. */
static HookAct shrugs(HookRegs *r, void *user) {
	(void)user;
	const Field *f = &field[hook_slot()];
	const Caller *c = called(r->r[5]);
	int ai = c ? partner_ai(c->result.chip) : 0;
	if (!(partner_rams(ai) || ai == PET_HEADYA) || hook_read8(c->body + BN6_T1_ACTION) <= BN6_ACTION_WAITS) return HOOK_CONTINUE;
	for (int i = 0; i < SLOTS; ++i)
		if (its(f, c, i)) brushed(in_slot(i));
	return HOOK_CONTINUE;
}

/* a shot, a wave or a bomb of its strike still on its way; `armed` one that harms already */
static bool under_way(const Field *f, const Caller *c, bool armed) {
	for (int i = BN6_T1_COUNT; i < SLOTS; ++i) {
		if (!its(f, c, i)) continue;
		uint32_t hit = hook_read32(in_slot(i) + BN6_T1_COLLISION);
		if (!armed || (hit && hook_read32(hit + BN6_COLL_OBJECT) == in_slot(i) && (hook_read16(hit + BN6_COLL_DAMAGE) & BN6_DAMAGE_POINTS))) return true;
	}
	return false;
}

/* its strike's power dealt: its body and all it sent out harmless */
static void spends(const Field *f, Caller *c) {
	c->spent = true;
	for (int i = 0; i < SLOTS; ++i) {
		uint32_t hit = its(f, c, i) ? hook_read32(in_slot(i) + BN6_T1_COLLISION) : 0;
		if (hit && hook_read32(hit + BN6_COLL_OBJECT) == in_slot(i)) disarm(hit);
	}
}

/* its way home: BN6's own deletion from its next frame, its HP kept (dies_first) */
static void leaves(Caller *c) {
	uint32_t hit = hook_read32(c->body + BN6_T1_COLLISION);
	hook_write32(hit + BN6_COLL_STRUCK, hook_read32(hit + BN6_COLL_STRUCK) | BN6_STRUCK_DELETED);
	c->where = HOME;
	if (emu_debug_on()) fprintf(stderr, "call: ends t%u hp %u\n", c->age, c->result.hp);
}

/* Between two strikes: whether to begin one, stand or go */
static void decides(const Field *f, Caller *c, unsigned action) {
	uint32_t o = c->body;
	int ai = partner_ai(c->result.chip), form = partner_form(c->result.chip);
	PartnerBlow blow = partner_blow(ai, form);
	bool done = c->hits && !c->more, volley = c->hits < blow.hits && under_way(f, c, false);
	c->stands = true;
	if (!partner_foe(o, PET_ANY)) return;   /* (the battle over, or a form's change: it stays by him) */
	if (done ? c->quiet < (volley ? LINGER : AFTER) : !c->hits && volley) return;
	if (done || c->age >= c->until) { leaves(c); return; }
	if (!partner_foe(o, blow.reach) && !(partner_swings(ai) && c->age + SWING >= c->until)) return;
	c->stands = false;
	if (action == BN6_ACTION_WAITS) {
		hook_write16(hook_read32(o + BN6_T1_AI_DATA) + BN6_AI_ATTACK_VARS + BN6_ATTACK_FRAMES, 0);
		return;
	}
	if (c->hits) c->marked = false;   /* (its mark is one attack, its cut the next) */
	c->hits = 0;
	c->more = c->spent = false;
	partner_attacks(o, ai, form);
}

/* Where its body is its blow, it harms from its attack's first frame to its
 * hit; any other's never does. */
static void rams(const Caller *c, uint32_t hit, unsigned action) {
	if (action <= BN6_ACTION_WAITS || c->spent || !partner_rams(partner_ai(c->result.chip))) return;
	hook_write16(hit + BN6_COLL_DAMAGE, (uint16_t)(share(c) << (c->power & BN6_DAMAGE_TWICE ? 1 : 0)));
	hook_write8(hit + BN6_COLL_SETUP_ARG, BN6_HIT_FLINCHES);
}

static uint16_t doing(uint32_t o) {
	return (uint16_t)(hook_read8(o + BN6_T1_ACTION) << 8 | hook_read8(hook_read32(o + BN6_T1_AI_DATA) + BN6_AI_ATTACK_VARS));
}

/* A frame of the fight with it on the field, before the frame's objects run */
static void out(const Field *f, Caller *c) {
	uint32_t o = c->body, hit = hook_read32(o + BN6_T1_COLLISION);
	unsigned action = hook_read8(o + BN6_T1_ACTION);
	rams(c, hit, action);
	hook_write8(hit + BN6_COLL_COUNTER, 0);   /* (no foe's counter is made on it) */
	++c->age;
	++c->quiet;
	c->doing = doing(o);
	c->hurries = action == BN6_ACTION_ARRIVES;
	if (action < BN6_ACTION_DECIDES) return;   /* (struck, held, frozen) */
	if (partner_ai(c->result.chip) == PET_WINDBOX) {
		c->stands = !partner_foe(o, PET_ANY);
		if (!c->stands && c->age >= c->until) leaves(c);
	} else if (action <= BN6_ACTION_WAITS) {
		decides(f, c, action);
	} else {
		bool aimed = partner_aims(o, partner_ai(c->result.chip));
		if (partner_ai(c->result.chip) == PET_HEADYA && c->hits && !c->spent && c->quiet >= TURNS) spends(f, c);
		c->hurries = !c->hits || c->more;
		c->breaks = !c->hits && !aimed;
		if ((c->hits && !c->more && c->quiet >= LINGER) || c->age >= c->until + OVERTIME) leaves(c);
	}
}

static HookAct tick(HookRegs *r, void *user) {
	(void)r;
	(void)user;
	Field *f = &field[hook_slot()];
	if (!f->active) return HOOK_CONTINUE;
	uint32_t now = hook_read32(BN6_BATTLE_TIMER);
	bool held = now == f->clock || (hook_read16(BN6_BATTLE_FLAGS) & BN6_TIME_STOP);
	f->clock = now;
	for (int i = 0; i < SEATS; ++i) {
		Caller *c = &f->seat[i];
		c->stands = c->breaks = c->hurries = false;
		if (c->where == GONE) continue;
		if (!present(c->body) || hook_read16(c->body + BN6_T1_NAME_ID) != c->result.chip - PARTNER_FIRST + 1) {
			c->where = GONE;
			continue;
		}
		if (c->where != OUT) continue;   /* (what brushes it on its way home costs it nothing) */
		c->result.hp = hook_read16(c->body + BN6_T1_HP);
		if (c->result.hp && !held) out(f, c);
	}
	return HOOK_CONTINUE;
}

/* Its own state's frame: passed by where it stands as it is (and can be
 * struck), BN6's end of an attack in its place where it breaks one off */
static HookAct acts(HookRegs *r, void *user) {
	(void)user;
	const Caller *c = called(r->r[5]);
	unsigned action = c ? hook_read8(r->r[5] + BN6_T1_ACTION) : 0;
	bool idle = action == BN6_ACTION_DECIDES || action == BN6_ACTION_WAITS;
	if (!c || !(idle ? c->stands : c->breaks && action > BN6_ACTION_WAITS)) return HOOK_CONTINUE;
	r->lr = BN6_ACTION_RAN | 1;
	r->r[12] = (idle ? BN6_ACTION_RAN : BN6_EXIT_ATTACK) | 1;
	return HOOK_JUMP;
}

/* The end of its frame: it runs another at once, while it harms nobody yet
 * and is at what it was at (a Gunner's first shot is its crosshair's word,
 * which comes later in the frame its search ends in) */
static HookAct hurries(HookRegs *r, void *user) {
	(void)user;
	Caller *c = called(r->r[5]);
	if (!c || !c->hurries || doing(r->r[5]) != c->doing || under_way(&field[hook_slot()], c, true)) return HOOK_CONTINUE;
	c->hurries = false;
	r->r[12] = BN6_VIRUS_RUN | 1;
	return HOOK_JUMP;
}

/* its HP under it, as BN6 shows a foe's and not a virus's of his own side */
static HookAct plate(HookRegs *r, void *user) {
	(void)user;
	if (called(r->r[5])) r->r[0] = r->r[1] ^ 1;
	return HOOK_CONTINUE;
}

/* ---- its hits ---- */

/* Follow the running battle object's children. A Gunner's shots have
 * no parent pointer. Each new use of a slot overwrites the old credit. */
static HookAct spawned(HookRegs *r, void *user) {
	(void)user;
	Field *f = &field[hook_slot()];
	int i = f->active ? slot_of(r->r[5]) : -1;
	if (i < 0) return HOOK_CONTINUE;
	int by = slot_of(hook_read32(BN6_OBJECT_RUNNING) + BN6_OBJECT_NODE);
	f->of[i] = by < 0 ? 0 : f->of[by];
	return HOOK_CONTINUE;
}

/* The first touch of a DarkMech's strike: BN6 marks its foe with it, then
 * cuts him (at once where he is paralysed already) */
static bool marks(const Caller *c, unsigned points) { return partner_ai(c->result.chip) == PET_DARKMECH && points <= BN6_DARKMECH_MARK; }

/* The damage of a hit of its, as BN6 sets the thing that deals it up: a
 * share of its chip's, for BN6's own number for the attack. None leaves its
 * foe flashing, so that MegaMan's next chip and its own next hit land. Its
 * body is harmless, unless it rams (rams, each frame). */
static HookAct deals(HookRegs *r, void *user) {
	(void)user;
	Field *f = &field[hook_slot()];
	uint32_t hit = r->r[7], o = hook_read32(hit + BN6_COLL_OBJECT);
	const Caller *c = f->active ? whose(f, o) : NULL;
	if (!c) return HOOK_CONTINUE;
	unsigned was = hook_read16(hit + BN6_COLL_DAMAGE), points = was & BN6_DAMAGE_POINTS;
	if (c->spent || o == c->body) {
		disarm(hit);
		return HOOK_CONTINUE;
	}
	hook_write8(hit + BN6_COLL_SETUP_ARG, hook_read8(hit + BN6_COLL_SETUP_ARG) & (uint8_t)~BN6_HIT_FLASHES);
	if (!points || !share(c) || marks(c, points)) return HOOK_CONTINUE;
	hook_write16(hit + BN6_COLL_DAMAGE, (uint16_t)(((was | c->power) & ~(unsigned)BN6_DAMAGE_POINTS) | share(c)));
	return HOOK_CONTINUE;
}

/* BN6's collision pass leaves the attack's own bit on the struck actor:
 * the thing of a call's among those that struck it, 0 none. */
static uint32_t striker(const Field *f, uint32_t bits) {
	for (int i = 0; bits && i < SLOTS; ++i) {
		if (!f->of[i]) continue;
		uint32_t o = in_slot(i), p = hook_read32(o + BN6_T1_COLLISION);
		if (p && hook_read32(p + BN6_COLL_OBJECT) == o && (hook_read32(p + BN6_COLL_INDEX_BIT) & bits)) return o;
	}
	return 0;
}

/* the WindBox called against actor `o`: whatever is deleted in its wind is its doing */
static Caller *blowing(Field *f, uint32_t o) {
	for (int i = 0; i < SEATS; ++i) {
		Caller *c = &f->seat[i];
		if (c->where == OUT && partner_ai(c->result.chip) == PET_WINDBOX && hook_read8(c->body + BN6_T1_ALLIANCE) != hook_read8(o + BN6_T1_ALLIANCE)) return c;
	}
	return NULL;
}

/* An actor's HP about to be stored after a frame's hits. Only a hit of the
 * call's own earns it the deletion. */
static HookAct struck(HookRegs *r, void *user) {
	(void)user;
	Field *f = &field[hook_slot()];
	uint32_t o = r->r[5];
	if (!r->r[0] || !f->active || !present(o) || hook_read8(o + BN6_T1_TYPE) || !hook_read16(o + BN6_T1_HP)) return HOOK_CONTINUE;
	uint32_t p = hook_read32(o + BN6_T1_COLLISION), by = p ? striker(f, hook_read32(p + BN6_COLL_STRUCK_BY)) : 0;
	Caller *c = by ? whose(f, by) : r->r[1] ? NULL : blowing(f, o);
	if (!c || hook_read8(o + BN6_T1_ALLIANCE) == hook_read8(c->owner + BN6_T1_ALLIANCE)) return HOOK_CONTINUE;
	uint32_t hit = by ? hook_read32(by + BN6_T1_COLLISION) : 0;
	if (by && marks(c, hook_read16(hit + BN6_COLL_DAMAGE) & BN6_DAMAGE_POINTS)) c->marked = true;
	else if (by) {
		c->hits += c->hits < UINT8_MAX;
		c->quiet = 0;
		/* (a SnakeArm's jaws close on its foe every frame, and more bees come than sting) */
		if (by == c->body || (partner_ai(c->result.chip) == PET_HONYBMBR && c->hits >= partner_blow(PET_HONYBMBR, partner_form(c->result.chip)).hits)) spends(f, c);
	}
	if (!r->r[1] && !hook_read8(o + BN6_T1_PARAM2)) {
		++c->result.finishes;
		c->result.navi |= hook_read16(o + BN6_T1_NAME_ID) >= 0x100;
		if (c->hits && !c->twice) {
			c->more = c->twice = true;
			if (c->until < c->age + AGAIN) c->until = (uint16_t)(c->age + AGAIN);
		}
	}
	if (emu_debug_on())
		fprintf(stderr, "call: hit %u with %u for %u, %u left t%u at %u,%u\n", hook_read16(o + BN6_T1_NAME_ID), c->result.chip, r->r[0], r->r[1], c->age,
			hook_read8(o + BN6_T1_PANEL_X), hook_read8(o + BN6_T1_PANEL_Y));
	return HOOK_CONTINUE;
}

/* ---- its way out ---- */

/* BN6 counts a virus deleted by its family (the rare ones' battles, the
 * BtlrCard's data) and by the attack (Double Delete): not his own. */
static HookAct dies_uncounted(HookRegs *r, void *user) {
	(void)user;
	if (!called(r->r[5])) return HOOK_CONTINUE;
	r->r[12] = BN6_DYING_COUNTED | 1;
	return HOOK_JUMP;
}

/* The deletion's first frame: its explosion where its HP is gone, else the
 * sound it came with, its HP's plate gone, and FADE frames of BN6's count */
static HookAct dies_first(HookRegs *r, void *user) {
	(void)user;
	uint32_t o = r->r[5];
	const Caller *c = called(o);
	if (!c) return HOOK_CONTINUE;
	if (c->where != HOME) {
		r->r[12] = BN6_DYING_SPARKS | 1;
		return HOOK_JUMP;
	}
	for (uint32_t k = 0; k < BN6_HP_PLATE_COUNT; ++k) {
		uint32_t p = BN6_HP_PLATES + k * BN6_HP_PLATE_SIZE;
		if (hook_read32(p + BN6_HP_PLATE_OBJECT) == o) hook_write8(p, 0);
	}
	hook_write16(o + BN6_T1_TIMER, FADE);
	hook_write8(o + BN6_T1_PHASE_INIT, 4);
	r->r[0] = BN6_SOUND_ARRIVES;
	r->lr = BN6_DYING_FRAMES | 1;
	r->r[12] = BN6_PLAY_SOUND | 1;
	return HOOK_JUMP;
}

/* whether `o` is a part of it: an actor its virus made (a HeadyA's shell, an
 * ErthDrgn's pot, a DarkMech's arm, a SnakeArm's burrow) */
static bool part(const Field *f, const Caller *c, uint32_t o) {
	int i = slot_of(o);
	return i >= 0 && i < BN6_T1_COUNT && o != c->body && its(f, c, i);
}

/* ... and each of them: no blink but its colours to white, as it came, and
 * its parts' with it, which BN6 takes away only as its HP runs out, and what
 * hangs on them (the blow of a HeadyA's face, still striking at the far end
 * of the row where its foe stands in the front column) */
static HookAct dies_white(HookRegs *r, void *user) {
	(void)user;
	uint32_t o = r->r[5];
	const Field *f = &field[hook_slot()];
	const Caller *c = called(o);
	if (!c || c->where != HOME) return HOOK_CONTINUE;
	unsigned left = hook_read16(o + BN6_T1_TIMER), level = left >= FADE ? 0 : 31 * (FADE - left) / FADE;
	for (int i = 0; i < SLOTS; ++i) {
		uint32_t thing = in_slot(i);
		if (!its(f, c, i) || (thing != o && !part(f, c, i < BN6_T1_COUNT ? thing : hook_read32(thing + BN6_T1_PARENT)))) continue;
		if (i < BN6_T1_COUNT) hook_write16(thing + ((uint32_t)(hook_read8(thing + BN6_OBJ_SPRITE_AT) >> 4) << 4) + BN6_SPRITE_SHADER, (uint16_t)(level * 0x421));
		if (!left && thing != o) panel_strikes_end(thing);
	}
	r->r[12] = BN6_DYING_OUT | 1;
	return HOOK_JUMP;
}

bool partner_call_install(void) {
	static const struct { uint32_t at; EmuHook run; } hooks[] = {
		{ FREE_PARTNER, begin }, { FREE_PARTNER + 4, returned }, { BN6_PARTNER_TICK, tick }, { BN6_PARTNER_CHILD, spawned },
		{ BN6_VIRUS_STRUCK, shrugs }, { BN6_HP_STORED, struck }, { BN6_COLL_DAMAGE_READ, deals }, { BN6_ACTION_RUN, acts }, { BN6_VIRUS_RAN, hurries }, { BN6_ARRIVAL_PLATE, plate },
		{ BN6_DYING_COUNTS, dies_uncounted }, { BN6_DYING_TALLY, dies_first }, { BN6_DYING_BLINK, dies_white },
	};
	if (!xattack_grow() || !xattack_set(PARTNER_ATTACK, FREE_PARTNER | 1u)) return false;
	claims_begin("the call chip (partner_call.c)");
	bool ok = hook_keep_slots(field, sizeof field[0]);
	for (unsigned i = 0; i < sizeof hooks / sizeof *hooks; ++i) ok = ok && emu_hook(hooks[i].at, hooks[i].run, NULL);
	claims_end();
	return ok;
}
