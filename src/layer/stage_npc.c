/* The boss sequence's actors, in the game's NPC bytecode (see npc.c for
 * the commands): each waits hidden for an event flag the director sets,
 * then plays its part. Commands used here beyond npc.c's: 0x04 jump if
 * flag set, 0x09 active but invisible, 0x0D/0x0E talking on/off, 0x1F/0x20
 * collision off/on, 0x26 mirror the sprite, 0x28 play sound, 0x2A wait for
 * the animation's end (0xC0), 0x31 alpha (0x10 opaque .. 0x02, 0 off). */
#include "stage_npc.h"

#include <string.h>

#include "bn6_expression.h"
#include "bytes.h"
#include "emu.h"
#include "mapslot.h"
#include "npc.h"
#include "npc_sprite.h"

/* BN6's own on the net: its beam's sound, a Navi's log-in and log-out
 * alike (bn6f's npcscript_809F86C and byte_809F880; docs/rom/battle.md,
 * Guardians); the beam, map object sprite list 7's 0, rises in 8 frames */
#define SOUND_BEAM     0x76
#define BEAM_SPRITE    0x00
#define BEAM_RISE      8
#define SOUND_APPEAR   0x94
#define SOUND_SEAL     0xFE   /* Bass's stone cracking, BN6's own (docs/game/bosses/super-bosses.md) */

/* A script under construction, with jumps to labels resolved once its
 * address is known. */
typedef struct {
	uint8_t b[192];
	int n;
	int label[8];
	struct { int at, label; } fix[12];
	int nfix;
} Script;

static void op(Script *s, const uint8_t *b, int n) { memcpy(s->b + s->n, b, (size_t)n); s->n += n; }
#define OP(s, ...) do { const uint8_t b_[] = { __VA_ARGS__ }; op((s), b_, (int)sizeof b_); } while (0)
static void mark(Script *s, int l) { s->label[l] = s->n; }
static void addr(Script *s, int l) { s->fix[s->nfix].at = s->n; s->fix[s->nfix++].label = l; s->n += 4; }
static void jump_if(Script *s, int flag, int l) { OP(s, 0x04, (uint8_t)flag, (uint8_t)(flag >> 8)); addr(s, l); }
static void jump(Script *s, int l) { OP(s, 0x02); addr(s, l); }
static void sound(Script *s, int id) { OP(s, 0x28, (uint8_t)id, (uint8_t)(id >> 8)); }
static void coords(Script *s, int x, int y, int z) {
	OP(s, 0x14, (uint8_t)x, (uint8_t)(x >> 8), (uint8_t)y, (uint8_t)(y >> 8), (uint8_t)z, (uint8_t)(z >> 8));
}
/* Waits a frame at a time until `flag` is set, then goes on at `l`. */
static void wait_flag(Script *s, int flag, int l) {
	int loop = s->n;
	jump_if(s, flag, l);
	OP(s, 0x10, 0x01);
	OP(s, 0x02);
	s->fix[s->nfix].at = s->n; s->fix[s->nfix++].label = -1 - loop; s->n += 4;
}

static uint32_t commit(Script *s) {
	uint32_t at = mapslot_alloc(s->b, s->n);
	if (!at) return 0;
	for (int i = 0; i < s->nfix; ++i) {
		int l = s->fix[i].label;
		put32(s->b + s->fix[i].at, at + (uint32_t)(l >= 0 ? s->label[l] : -1 - l));
	}
	emu_write(at, s->b, (size_t)s->n);
	return at;
}

enum { L_SHOW, L_IDLE, L_LEAVE, L_POSE, L_END, L_STAY };

/* The beam rises, then the Navi logs in and steps towards the player.
 * One leg of npc_walker's path (one step spans eight world units),
 * wholly within the same panel. */
static void enter(Script *s, const NpcTalk *t, const NpcBody *b, int walk) {
	coords(s, t->x + (b->anim == 5 ? 8 : 0), t->y - (b->anim == 3 ? 8 : 0), t->z);
	OP(s, 0x25, BEAM_SPRITE, 7 * 4, 0x16, 0, 0x08);
	sound(s, SOUND_BEAM);
	OP(s, 0x10, BEAM_RISE);
	OP(s, 0x25, (uint8_t)b->index, (uint8_t)(b->list * 4));
	if (npc_sprite_has(b->list, b->index, b->log_in)) OP(s, 0x2E, (uint8_t)b->log_in, 0x2A, 0xC0);
	OP(s, 0x38, (uint8_t)b->anim, 6, 1);
	addr(s, walk);
	mark(s, walk);
	OP(s, 0x16, (uint8_t)(b->anim + 8), 0x39, 0);
}

/* One NPC slot throughout, even on a crowded layer. A reload after the
 * entrance starts with the normal, turnable talker. */
uint32_t npc_rival(const NpcTalk *t, const NpcBody *left, const NpcBody *right, int from_left, int from_right) {
	enum { WALK_LEFT = 6, WALK_RIGHT };
	Script s = { 0 };
	uint32_t a = t->archive;
	OP(&s, 0x09, 0x0E, 0x1F);
	jump_if(&s, from_left, L_STAY);
	jump_if(&s, from_right, L_STAY);
	mark(&s, L_IDLE);
	jump_if(&s, t->gone_flag, L_END);
	jump_if(&s, from_left, L_SHOW);
	jump_if(&s, from_right, L_POSE);
	OP(&s, 0x10, 1);
	jump(&s, L_IDLE);
	mark(&s, L_SHOW);
	enter(&s, t, left, WALK_LEFT);
	jump(&s, L_STAY);
	mark(&s, L_POSE);
	enter(&s, t, right, WALK_RIGHT);
	mark(&s, L_STAY);
	coords(&s, t->x, t->y, t->z);
	OP(&s, 0x25, (uint8_t)t->index, (uint8_t)(t->category * 4), 0x16, 4, 0x08);
	OP(&s, 0x44, (uint8_t)t->script, (uint8_t)a, (uint8_t)(a >> 8), (uint8_t)(a >> 16), (uint8_t)(a >> 24));
	OP(&s, 0x0A, NPC_TALK_RADIUS, 0x0D, 0x20);
	wait_flag(&s, t->gone_flag, L_END);
	mark(&s, L_END);
	OP(&s, 0x03);
	return commit(&s);
}

uint32_t npc_guardian(const NpcBody *b, int x, int y, int z, const StageFlags *f) {
	Script s = { .n = 0 };
	/* (a log-in or log-out his sprite lacks is the beam's: BN6 reads an
	 * animation past a sprite's as stray bytes and never ends it, and the
	 * script waits on its end; BN4's GutsMan stood unseen so, issue #614) */
	int log_in = npc_sprite_has(b->list, b->index, b->log_in) ? b->log_in : -1;
	int log_out = npc_sprite_has(b->list, b->index, b->log_out) ? b->log_out : -1;
	OP(&s, 0x09, 0x25, (uint8_t)b->index, (uint8_t)(b->list * 4), 0x16, (uint8_t)b->anim, 0x0E, 0x13);
	if (b->mirror) OP(&s, BN6_NPCSCRIPT_MIRROR);
	coords(&s, x, y, z);
	/* (gone already: a CONTINUE by his data, whose map entered again
	 * starts the NPCs anew; he logged in again there and out, and BN4's
	 * GutsMan, waiting on a log-in his sprite lacks, stood unseen over his
	 * data, which no A reached, issue #614) */
	jump_if(&s, f->gone, L_END);
	wait_flag(&s, f->appear, L_SHOW);
	mark(&s, L_SHOW);
	/* A pose already up at login is the full battle body. Keep
	 * the beam but leave the little map actor out of it. */
	jump_if(&s, f->pose, L_END);
	/* logs in where it stands, by its sprite's own log-in beside the beam
	 * (which sounds), or shown as the beam rises where its sprite has
	 * none; then strikes its pose for the title card */
	if (log_in >= 0) OP(&s, 0x16, (uint8_t)log_in, 0x08, 0x2A, 0xC0);
	else OP(&s, 0x10, BEAM_RISE, 0x08);
	if (b->pose >= 0) {
		if (b->turn_pose) OP(&s, BN6_NPCSCRIPT_MIRROR);
		OP(&s, 0x16, (uint8_t)b->pose, 0x10, 72);
		if (b->turn_pose) OP(&s, BN6_NPCSCRIPT_MIRROR);
	}
	OP(&s, 0x16, (uint8_t)b->anim);
	mark(&s, L_IDLE);
	wait_flag(&s, f->gone, L_LEAVE);
	mark(&s, L_LEAVE);
	/* deleted: logs out as BN6's Navis do, by its sprite's own log-out
	 * beside the beam, or gone as the beam rises; not by its alpha, which
	 * BN6 never fades a Navi by (bn6f's note on the command: it "doesn't
	 * actually work"), and the owner saw as a "blup" */
	if (log_out >= 0) OP(&s, 0x2E, (uint8_t)log_out, 0x2A, 0xC0);
	else OP(&s, 0x10, BEAM_RISE);
	mark(&s, L_END);
	OP(&s, 0x09, 0x03);
	return commit(&s);
}

uint32_t npc_beam(int x, int y, int z, const StageFlags *f) {
	Script s = { .n = 0 };
	OP(&s, 0x09, 0x25, BEAM_SPRITE, 7 * 4, 0x16, 0x00, 0x0E, 0x1F, 0x13);
	coords(&s, x, y, z);
	/* (gone already: a CONTINUE by his data) */
	jump_if(&s, f->gone, L_END);
	wait_flag(&s, f->appear, L_SHOW);
	mark(&s, L_SHOW);
	sound(&s, SOUND_BEAM);
	OP(&s, 0x08, 0x2E, 0x00, 0x2A, 0xC0, 0x09);
	wait_flag(&s, f->gone, L_LEAVE);
	mark(&s, L_LEAVE);
	sound(&s, SOUND_BEAM);
	OP(&s, 0x08, 0x2E, 0x01, 0x2A, 0xC0);
	mark(&s, L_END);
	OP(&s, 0x03);
	return commit(&s);
}

uint32_t npc_guardian_data(int x, int y, int z, int anim, uint32_t archive, int script, const StageFlags *f) {
	Script s = { .n = 0 };
	/* the game's Mystery Data sprite, hidden and out of the way until shown */
	OP(&s, 0x09, 0x25, 0x02, 7 * 4, 0x16, (uint8_t)anim, 0x0E, 0x1F, 0x13);
	OP(&s, 0x44, (uint8_t)script, (uint8_t)archive, (uint8_t)(archive >> 8), (uint8_t)(archive >> 16), (uint8_t)(archive >> 24));
	coords(&s, x, y, z);
	wait_flag(&s, f->reward, L_SHOW);
	mark(&s, L_SHOW);
	sound(&s, SOUND_APPEAR);
	OP(&s, 0x08, 0x0D, 0x20);
	/* (there while `reward` is set and `taken` not: its chat clears
	 * `reward` as it opens, and the crystal goes under its first box) */
	mark(&s, L_IDLE);
	jump_if(&s, f->taken, L_LEAVE);
	jump_if(&s, f->reward, L_STAY);
	jump(&s, L_LEAVE);
	mark(&s, L_STAY);
	OP(&s, 0x10, 0x01);
	jump(&s, L_IDLE);
	mark(&s, L_LEAVE);
	OP(&s, 0x03);
	return commit(&s);
}

uint32_t npc_super(const SuperBody *b, int x, int y, int z, const StageFlags *f) {
	Script s = { .n = 0 };
	const NpcBody *n = &b->body;
	OP(&s, 0x09, 0x25, (uint8_t)n->index, (uint8_t)(n->list * 4), 0x16, (uint8_t)n->anim, 0x0E, 0x13);
	if (n->mirror) OP(&s, BN6_NPCSCRIPT_MIRROR);
	coords(&s, x, y, z);
	/* (gone already: a CONTINUE by his data) */
	jump_if(&s, f->gone, L_END);
	wait_flag(&s, f->appear, L_SHOW);
	mark(&s, L_SHOW);
	jump_if(&s, f->pose, L_END);   /* a pose already up at login is Gregar's full body */
	/* out of the white at once, as BN6 shows its own: no log-in */
	OP(&s, 0x08);
	wait_flag(&s, f->pose, L_POSE);
	mark(&s, L_POSE);
	if (n->turn_pose) OP(&s, BN6_NPCSCRIPT_MIRROR);
	OP(&s, 0x16, (uint8_t)n->pose, 0x10, (uint8_t)b->pose_frames, 0x16, (uint8_t)b->after);
	mark(&s, L_IDLE);
	wait_flag(&s, f->gone, L_LEAVE);
	mark(&s, L_LEAVE);
	for (int a = 0x10; a >= 0x02; a -= 2) OP(&s, 0x31, (uint8_t)a, 0x10, b->slow ? 0x0A : 0x04);
	mark(&s, L_END);
	OP(&s, 0x09, 0x31, 0x00, 0x03);
	return commit(&s);
}

uint32_t npc_seal(int x, int y, int z, const StageFlags *f) {
	Script s = { .n = 0 };
	/* (its screen flickering, its first animation's four frames; its
	 * shaking the third, its pieces the second: BN6's own scene in
	 * Undernet Zero) */
	/* (never in the way: MegaMan walks up to Bass over it, and takes his
	 * data where it stood) */
	OP(&s, 0x08, 0x25, SEAL_SPRITE, 7 * 4, 0x16, 0x00, 0x0E, 0x13, 0x1F);
	coords(&s, x, y, z);
	/* (broken already: a CONTINUE after Bass woke) */
	jump_if(&s, f->appear, L_IDLE);
	wait_flag(&s, f->seal, L_SHOW);
	mark(&s, L_SHOW);
	sound(&s, SOUND_SEAL);
	OP(&s, 0x16, 0x03);
	wait_flag(&s, f->appear, L_IDLE);
	mark(&s, L_IDLE);
	OP(&s, 0x16, 0x02);
	/* (its pieces fade as Bass goes) */
	wait_flag(&s, f->gone, L_LEAVE);
	mark(&s, L_LEAVE);
	for (int a = 0x10; a >= 0x02; a -= 2) OP(&s, 0x31, (uint8_t)a, 0x10, 0x04);
	OP(&s, 0x09, 0x31, 0x00, 0x03);
	return commit(&s);
}

uint32_t npc_sealed_pad(int category, int index, int x, int y, int z, int open_flag) {
	Script s = { .n = 0 };
	/* as npc_prop's pads: a floor sprite under MegaMan (npc.c) */
	OP(&s, 0x09, 0x25, (uint8_t)index, (uint8_t)(category * 4), 0x16, 0x00, 0x0A, 0x00, 0x1F, 0x0E);
	x += NPC_FLOOR_BACK; y -= NPC_FLOOR_BACK; z -= NPC_FLOOR_BACK;
	coords(&s, x, y, z);
	/* (over the second layer: the arena's floor has art there in BN5's
	 * looks and BN4's Town Area, whose pale floor hid the pad under it, so
	 * MegaMan walked onto bare floor and was gone, session 78) */
	OP(&s, 0x0C, (uint8_t)-NPC_FLOOR_BACK, (uint8_t)NPC_FLOOR_BACK, (uint8_t)NPC_FLOOR_BACK, 0x1A);
	if (open_flag) {
		wait_flag(&s, open_flag, L_SHOW);
		mark(&s, L_SHOW);
		sound(&s, SOUND_APPEAR);
	}
	OP(&s, 0x08, 0x00);
	return commit(&s);
}
