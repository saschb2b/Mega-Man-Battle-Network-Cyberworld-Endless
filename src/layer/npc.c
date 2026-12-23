/* NPC script builders. Commands (bn6f npc_script.inc): 0x00 end,
 * 0x03 free and end, 0x08 active and visible, 0x14 set coords (x, y, z
 * hwords), 0x16 set animation, 0x0A collision radius, 0x0E no interaction,
 * 0x1F disable collision, 0x1A/0x1B layer priority 2/3, 0x25 sprite with
 * category, 0x17 sprite of list 6 and what BN6 leaves out of it and its
 * palette, 0x29 init Mystery Data (flag), 0x45 wait until taken (flag),
 * 0x10 pause (frames), 0x02 jump (address), 0x04 jump if flag set (flag,
 * address), 0x44 text script (index, archive), 0x13 do not face the player
 * when spoken to, 0x0C shift centre (x, y, z
 * signed bytes: where collision and talking are measured from), 0x38 init
 * movement (direction, speed, steps, then the script it runs: the town's
 * pacing), 0x39 walk on (0) or back (4).
 *
 * Floor sprites: between sprites the GBA draws the one earlier in OAM,
 * whatever their priority bits, and the game orders sprites front to back
 * by depth. A pad at priority 3 that MegaMan stands behind comes first,
 * wins the pixels over his feet and then loses them to the floor layer, so
 * his legs show the floor. A floor sprite therefore stands NPC_FLOOR_BACK units
 * further back in depth (+X, -Y) and as much lower, which draws it at the
 * same place on screen but after anything near it; its centre is shifted
 * back to where it is. */
#include "npc.h"

#include <string.h>

#include "bn6.h"
#include "bn6_map.h"
#include "bytes.h"
#include "emu.h"
#include "map_bodies.h"
#include "mapslot.h"
#include "npc_sprite.h"
#include "rom.h"
#include "script_kit.h"

/* The commands that place a floor sprite at world (x, y, z) (12 bytes). */
static int floor_place(uint8_t *s, int x, int y, int z) {
	x += NPC_FLOOR_BACK; y -= NPC_FLOOR_BACK; z -= NPC_FLOOR_BACK;
	uint8_t c[] = {
		0x14, (uint8_t)x, (uint8_t)(x >> 8), (uint8_t)y, (uint8_t)(y >> 8), (uint8_t)z, (uint8_t)(z >> 8),
		0x0C, (uint8_t)-NPC_FLOOR_BACK, (uint8_t)NPC_FLOOR_BACK, (uint8_t)NPC_FLOOR_BACK,
		0x1A,         /* priority 2, above both floors. Depth keeps the pad under MegaMan. */
	};
	memcpy(s, c, sizeof c);
	return (int)sizeof c;
}

uint32_t npc_trigger(int flag) {
	static TextArchive t;
	ta_begin(&t);
	ta_script(&t);
	ta_flag_set(&t, flag);
	ta_end(&t);
	return ta_commit(&t);
}

uint32_t npc_mystery(int index) {
	uint16_t flag = (uint16_t)(MAPSLOT_MD_FLAG + index);
	uint8_t s[] = {
		0x08,
		0x25, BN6_MD_SPRITE, 0x1C,
		0x29, (uint8_t)flag, (uint8_t)(flag >> 8),
		0x0A, NPC_TALK_RADIUS,   /* (0x29 sets the game's 4: opened as a navi is talked to) */
		0x45, (uint8_t)flag, (uint8_t)(flag >> 8),
		0x03,
	};
	return mapslot_alloc(s, sizeof s);
}

/* Set the crystal's palette (0x0F) and use an ordinary archive (0x44)
 * so the question can inspect Untrap at the instant of interaction.
 * The centre shift and wait for collection match command 0x29's NPC. */
uint32_t npc_red_mystery(const MysteryData *m, int index, uint32_t archive) {
	int flag = MAPSLOT_MD_FLAG + index;
	uint8_t s[] = {
		0x08, 0x25, BN6_MD_SPRITE, 0x1C, 0x0F, BN6_MD_GOLD_BANK, 0x13,
		0x14, (uint8_t)m->x, (uint8_t)(m->x >> 8), (uint8_t)m->y, (uint8_t)(m->y >> 8), (uint8_t)m->z, (uint8_t)(m->z >> 8),
		0x0C, 2, (uint8_t)-2, 0, 0x0A, NPC_TALK_RADIUS,
		0x44, 0, (uint8_t)archive, (uint8_t)(archive >> 8), (uint8_t)(archive >> 16), (uint8_t)(archive >> 24),
		0x45, (uint8_t)flag, (uint8_t)(flag >> 8), 0x03,
	};
	return mapslot_alloc(s, sizeof s);
}

uint32_t npc_prop(int category, int index, int x, int y, int z, int anim) {
	uint8_t s[32] = {
		0x08,
		0x25, (uint8_t)index, (uint8_t)(category * 4),
		0x16, (uint8_t)anim,
		0x0A, 0x00,   /* no collision radius */
		0x1F,
		0x0E,         /* nothing to talk to */
	};
	int n = 10;
	n += floor_place(s + n, x, y, z);
	s[n++] = 0x00;
	return mapslot_alloc(s, n);
}

void npc_reach(bool wide) {
	/* MegaMan's facing probes: 8 units ahead with a radius of 8 in the
	 * game, which with the platforms' edges left navis standing at an
	 * edge out of reach; 24 ahead and 20 wide reach a navi he seems to
	 * touch in the isometric view (sprites overlap well before the world
	 * does, and a short Mr. Prog looks a tile away from 50 units) from
	 * right before him to about 54 units, and still none behind him (navis
	 * stand two panels apart). In the real world BN6's own: A's checks
	 * look along the same probes, and a sign or a shelf is a cell deep
	 * (24 ahead read past AsterLand's request board and every check in
	 * Lan's room). Written when they are not as wanted: the ROM copy
	 * lives as long as the core. */
	uint32_t off = BN6_TALK_PROBES & 0x1FFFFFF;
	int32_t x0 = (int32_t)rom_u32(off);
	if (!x0 || (int32_t)emu_read32(BN6_TALK_PROBES) == (wide ? x0 * 3 : x0)) return;
	for (int k = 0; k < 8; ++k) {
		uint32_t at = BN6_TALK_PROBES + (uint32_t)k * 24, o = off + (uint32_t)k * 24;
		int32_t x = (int32_t)rom_u32(o), y = (int32_t)rom_u32(o + 4);
		if (x == 0 && y == 0) return;   /* (not the table: leave it) */
		emu_write32(at, (uint32_t)(wide ? x * 3 : x));
		emu_write32(at + 4, (uint32_t)(wide ? y * 3 : y));
		emu_write8(at + 12, wide ? 20 : R.data[o + 12]);
	}
}

void npc_reach_install(void) {
	npc_reach(true);
	map_bodies_install();
}

void npc_probe(int face, int *dx, int *dy) {
	uint32_t o = (BN6_TALK_PROBES & 0x1FFFFFF) + (uint32_t)(face & 7) * 24;
	*dx = (int32_t)rom_u32(o) >> 16;
	*dy = (int32_t)rom_u32(o + 4) >> 16;
}

/* The idle loop after script `s`'s first `n` bytes: leave once `gone_flag`
 * is set (-1: never), else pause a frame and look again; the script
 * written, its jumps to its own addresses. */
/* (the last idle loop written: its jump's operand and its own start, for
 * npc_talker_looks) */
static uint32_t idle_jump_at, idle_loop;

static uint32_t idle_and_write(uint8_t *s, int n, int gone_flag) {
	int loop = n, gone_jump = -1;
	if (gone_flag >= 0) {
		s[n++] = 0x04; s[n++] = (uint8_t)gone_flag; s[n++] = (uint8_t)(gone_flag >> 8);
		gone_jump = n; n += 4;
	}
	s[n++] = 0x10; s[n++] = 0x01;
	s[n++] = 0x02; int loop_jump = n; n += 4;
	int gone = n;
	s[n++] = 0x03;   /* free and end */
	uint32_t at = mapslot_alloc(s, n);
	if (!at) return 0;
	put32(s + loop_jump, at + (uint32_t)loop);
	if (gone_jump >= 0) put32(s + gone_jump, at + (uint32_t)gone);
	emu_write(at, s, (size_t)n);
	idle_jump_at = at + (uint32_t)loop_jump;
	idle_loop = at + (uint32_t)loop;
	return at;
}

uint32_t npc_mark(int category, int index, int x, int y, int z, int anim, int gone_flag) {
	uint8_t s[48] = {
		0x08,
		0x25, (uint8_t)index, (uint8_t)(category * 4),
		0x16, (uint8_t)anim,
		0x0A, 0x00,   /* no collision radius */
		0x1F,
		0x0E,         /* nothing to talk to */
		0x14, (uint8_t)x, (uint8_t)(x >> 8), (uint8_t)y, (uint8_t)(y >> 8), (uint8_t)z, (uint8_t)(z >> 8),
	};
	return idle_and_write(s, 17, gone_flag);
}

/* Script `s`'s first `n` bytes, then a loop setting animation `anim`
 * each frame from its own byte, which the caller writes (*anim_at):
 * BN6 starts an animation again only as it changes */
static uint32_t live_and_write(uint8_t *s, int n, int anim, uint32_t *anim_at) {
	int loop = n;
	s[n++] = 0x16; s[n++] = (uint8_t)anim;
	s[n++] = 0x10; s[n++] = 0x01;
	s[n++] = 0x02; int jump = n; n += 4;
	uint32_t at = mapslot_alloc(s, n);
	if (!at) return 0;
	put32(s + jump, at + (uint32_t)loop);
	emu_write(at, s, (size_t)n);
	*anim_at = at + (uint32_t)loop + 1;
	return at;
}

uint32_t npc_floor_live(int category, int index, int x, int y, int anim, uint32_t *anim_at) {
	uint8_t s[48] = {
		0x08,
		0x25, (uint8_t)index, (uint8_t)(category * 4),
		0x0A, 0x00,   /* no collision radius */
		0x1F,
		0x0E,         /* nothing to talk to */
	};
	int n = 8 + floor_place(s + 8, x, y, 0);
	return live_and_write(s, n, anim, anim_at);
}

void npc_set_down(int slot, uint32_t anim_at, int x, int y, int z, int anim) {
	emu_write_data(anim_at, &(uint8_t){ (uint8_t)anim }, 1);
	uint32_t o = BN6_NPC_OBJECTS + (uint32_t)slot * BN6_NPC_SIZE;
	if (!(emu_read8(o) & 1)) return;
	const struct { uint32_t at; int v; } axis[] = { { BN6_NPC_X16, x }, { BN6_NPC_Y16, y }, { BN6_NPC_Z16, z } };
	for (int i = 0; i < 3; ++i) emu_write(o + axis[i].at, (uint8_t[]){ (uint8_t)axis[i].v, (uint8_t)(axis[i].v >> 8) }, 2);
}

uint32_t npc_live(int category, int index, int x, int y, int z, int anim, uint32_t *anim_at) {
	uint8_t s[48] = {
		0x08,
		0x25, (uint8_t)index, (uint8_t)(category * 4),
		0x0A, 0x00,   /* no collision radius */
		0x1F,
		0x0E,         /* nothing to talk to */
		0x14, (uint8_t)x, (uint8_t)(x >> 8), (uint8_t)y, (uint8_t)(y >> 8), (uint8_t)z, (uint8_t)(z >> 8),
	};
	return live_and_write(s, 15, anim, anim_at);
}

/* (the next talker never turns to MegaMan, whatever its sprite draws, and
 * is dressed by nobody, as its sprite will change: npc_talker_looks') */
static bool still_next;

void npc_sprite_bytes(uint8_t c[3], int category, int index, uint8_t shown) {
	bool dressed = category * 4 == BN6_OW_NPC_LIST;
	c[0] = dressed ? 0x17 : 0x25;
	c[1] = (uint8_t)index;
	c[2] = dressed ? shown : (uint8_t)(category * 4);   /* (0x17 is a byte shorter: `shown` once more) */
}

/* (behind: a navi behind a counter, drawn under the second layer that
 * draws the counter, its talk centre shifted by (sx, sy) towards the
 * counter's front: the originals' 0x1B and 0x0C, collision radius 8) */
static uint32_t talker(const NpcTalk *t, bool behind, int sx, int sy, const NpcGlance *glance) {
	int category = t->category, index = t->index, x = t->x, y = t->y, z = t->z;
	int anim = t->anim, script = t->script, gone_flag = t->gone_flag;
	uint32_t archive = t->archive;
	bool floor = t->floor;
	/* (standing as asked where its sprite draws that, else towards the
	 * camera: another game's sprite may hold fewer, docs/rom/bn4.md) */
	uint8_t s[56] = {
		0x08,
		0x25, (uint8_t)index, (uint8_t)(category * 4),
		0x16, (uint8_t)npc_sprite_stand(category, index, anim),
		0x44, (uint8_t)script, (uint8_t)archive, (uint8_t)(archive >> 8), (uint8_t)(archive >> 16), (uint8_t)(archive >> 24),
	};
	int n = 12;
	if (!still_next) npc_sprite_bytes(s + 1, category, index, s[0]);
	if (floor) n += floor_place(s + n, x, y, z);   /* a pad: under MegaMan */
	else {
		uint8_t c[] = { 0x14, (uint8_t)x, (uint8_t)(x >> 8), (uint8_t)y, (uint8_t)(y >> 8), (uint8_t)z, (uint8_t)(z >> 8) };
		memcpy(s + n, c, sizeof c);
		n += (int)sizeof c;
	}
	/* an object (sprite list 7) has no frames facing MegaMan: turning to
	 * him when spoken to would hide it for the whole conversation. Its
	 * reach is a navi's (the game's 4 answered a Server only from before
	 * its face). Nor does a battle sprite, or a Navi's sprite that draws
	 * none of the facing BN6 would turn it to (BN4's TopMan and SparkMan
	 * away from the camera, WindMan's four, which end before 7) */
	if (still_next || !npc_sprite_turns(category, index)) s[n++] = 0x13;
	if (behind) {
		s[n++] = 0x1B;
		s[n++] = 0x0C; s[n++] = (uint8_t)sx; s[n++] = (uint8_t)sy; s[n++] = 0;
		s[n++] = 0x0A; s[n++] = 8;
	} else if (!floor) { s[n++] = 0x0A; s[n++] = NPC_TALK_RADIUS; }
	if (glance) {
		/* The normal talk command still turns the speaker towards MegaMan.
		 * These are the walker's pauses, without a step or a moving probe. */
		int loop = n;
		s[n++] = 0x10; s[n++] = glance->wait;
		s[n++] = 0x16; s[n++] = (uint8_t)npc_sprite_stand(category, index, glance->face);
		s[n++] = 0x10; s[n++] = glance->hold;
		s[n++] = 0x16; s[n++] = s[5];
		s[n++] = 0x02;
		uint32_t at = mapslot_alloc(s, n + 4);
		if (!at) return 0;
		put32(s + n, at + (uint32_t)loop);
		emu_write(at, s, (size_t)n + 4);
		return at;
	}
	return idle_and_write(s, n, gone_flag);
}

uint32_t npc_social_talker(const NpcTalk *t, NpcGlance glance, int counter) {
	NpcTalk social = *t;
	social.gone_flag = -1;
	social.floor = false;
	return talker(&social, counter != 0, 0, counter, &glance);
}

uint32_t npc_talker(int category, int index, int x, int y, int z, int anim, uint32_t archive, int script, int gone_flag, bool floor) {
	NpcTalk t = { category, index, x, y, z, archive, script, gone_flag, anim, floor };
	return talker(&t, false, 0, 0, NULL);
}

uint32_t npc_talker_looks(const NpcTalk *t, NpcLooks *looks) {
	memset(looks, 0, sizeof *looks);
	still_next = true;
	int anim = t->anim >= 0 ? t->anim : 0;
	NpcTalk still = *t;
	still.anim = anim;
	uint32_t at = talker(&still, false, 0, 0, NULL);
	still_next = false;
	if (!at) return 0;
	looks->jump_at = idle_jump_at;
	looks->loop = idle_loop;
	/* (ns_set_sprite's 0x25, the animation's 0x16, ns_set_mosaic's 0x2D,
	 * then back to the loop: bn6f asm/npc.s) */
	uint8_t look[] = { 0x25, (uint8_t)t->index, (uint8_t)(t->category * 4), 0x16, (uint8_t)npc_sprite_stand(t->category, t->index, anim), 0x2D, 0, 0, 0x02, 0, 0, 0, 0 };
	uint8_t blur[] = { 0x2D, 0, 0, 0x02, 0, 0, 0, 0 };
	put32(look + 9, idle_loop);
	put32(blur + 4, idle_loop);
	looks->look = mapslot_alloc(look, (int)sizeof look);
	looks->blur = mapslot_alloc(blur, (int)sizeof blur);
	if (looks->look) emu_write(looks->look, look, sizeof look);
	if (looks->blur) emu_write(looks->blur, blur, sizeof blur);
	return at;
}

uint32_t npc_counter_talker(int category, int index, int x, int y, int z, int anim, uint32_t archive, int script, int sx, int sy) {
	NpcTalk t = { category, index, x, y, z, archive, script, -1, anim, false };
	return talker(&t, true, sx, sy, NULL);
}

uint32_t npc_desk(const NpcDesk *d) {
	uint32_t a = d->archive;
	uint8_t s[56] = {
		0x08,
		0x25, (uint8_t)d->index, (uint8_t)(d->category * 4),
		0x16, (uint8_t)d->anim,
		0x44, (uint8_t)d->script, (uint8_t)a, (uint8_t)(a >> 8), (uint8_t)(a >> 16), (uint8_t)(a >> 24),
		0x14, (uint8_t)d->x, (uint8_t)(d->x >> 8), (uint8_t)d->y, (uint8_t)(d->y >> 8), 0, 0,
		0x13,                                         /* (no turning: an object has no frames facing MegaMan) */
		0x0C, (uint8_t)d->cx, (uint8_t)d->cy, 0,      /* its middle, where it is walked into and spoken to */
		0x0A, (uint8_t)d->radius,
	};
	return idle_and_write(s, 26, -1);
}

uint32_t npc_walker(int category, int index, int x, int y, int face, int steps, uint32_t archive, int script) {
	/* walk `steps` one way, look about, walk back, look about; as the
	 * game's own walkers do (bn6f byte_809F6EC): animations 1-7 stand
	 * facing a way, 9-15 walk it */
	int back = (face + 4) & 7;
	uint8_t s[64] = {
		0x08,
		0x25, (uint8_t)index, (uint8_t)(category * 4),
		0x16, (uint8_t)face,
		0x44, (uint8_t)script, (uint8_t)archive, (uint8_t)(archive >> 8), (uint8_t)(archive >> 16), (uint8_t)(archive >> 24),
		0x14, (uint8_t)x, (uint8_t)(x >> 8), (uint8_t)y, (uint8_t)(y >> 8), 0, 0,
		0x38, (uint8_t)face, 6, (uint8_t)steps, 0, 0, 0, 0,
	};
	int n = 27, pace = n;
	npc_sprite_bytes(s + 1, category, index, s[0]);
	uint8_t loop[] = {
		0x16, (uint8_t)(face + 8), 0x39, 0x00, 0x16, (uint8_t)face, 0x10, 0x3C,
		0x16, (uint8_t)(back + 8), 0x39, 0x04, 0x16, (uint8_t)back, 0x10, 0x3C,
		0x02, 0, 0, 0, 0,
	};
	memcpy(s + n, loop, sizeof loop);
	n += (int)sizeof loop;
	uint32_t at = mapslot_alloc(s, n);
	if (!at) return 0;
	put32(s + pace - 4, at + (uint32_t)pace);
	put32(s + n - 4, at + (uint32_t)pace);
	emu_write(at, s, (size_t)n);
	return at;
}

bool npc_need_sprite(NpcList *npcs, int category, int index) {
	uint32_t list = emu_read32(0x08000000u + R.layout->sprite_lists + (uint32_t)category * 4);
	uint32_t ptr = emu_read32(list + (uint32_t)index * 4);
	if (!(ptr & 0x80000000u)) return true;
	for (int i = 0; i < npcs->nsprites; ++i)
		if (npcs->sprite_idx[i] == index && npcs->sprite_cat[i] == category * 4) return true;
	uint32_t bytes = emu_read32(ptr & 0x7FFFFFFFu) >> 8;   /* (its LZ77 header) */
	if (npcs->nsprites >= MAPSLOT_SPRITES || npcs->sprite_bytes + bytes > MAPSLOT_SPRITE_BYTES) return false;
	npcs->sprite_cat[npcs->nsprites] = (uint8_t)(category * 4);
	npcs->sprite_idx[npcs->nsprites++] = (uint8_t)index;
	npcs->sprite_bytes += bytes;
	return true;
}

#define OW_MAP_OBJECTS 0x0A4F24u   /* OverworldMapObjects, 16 bytes an id (docs/rom/net-maps.md, Props' map objects) */
#define OW_MAP_OBJECT_IDS 244

void npc_objects_sprites(NpcList *npcs) {
	if (!npcs->objects) return;
	/* (20-byte spawn records, the id at +16, a first byte 0xFF ending them) */
	for (uint32_t at = npcs->objects, n = 0; n < 64 && emu_read8(at) != 0xFF; at += 20, ++n) {
		uint32_t id = emu_read32(at + 16) & 0xFFFF;
		if (id >= OW_MAP_OBJECT_IDS) continue;
		const uint8_t *e = R.data + OW_MAP_OBJECTS + id * 16;
		npc_need_sprite(npcs, e[0] / 4, e[1]);
	}
}
