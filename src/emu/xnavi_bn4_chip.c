/* xnavi_bn4_chip.h: a BN4 Navi chip's Navi's sprite, art and songs in the chips' rooms, filled as his chip runs. */
#include "xnavi_bn4_chip.h"

#include <stdio.h>
#include <stdlib.h>

#include "bn6.h"
#include "bn6_chips.h"
#include "claims.h"
#include "debug.h"
#include "emu.h"
#include "bytes.h"
#include "rom.h"
#include "xchips_bn4.h"
#include "xchips_bn5.h"
#include "xnavi.h"
#include "xnavi_bn4_art.h"
#include "xnavi_bn4_room.h"
#include "xnavi_bn4_sounds.h"
#include "xnavi_recipe.h"
#include "xnavi_room.h"
#include "xnavi_sprites.h"
#include "xsong.h"
#include "xvirus_recipe.h"

#define NONE 0xFF
#define SHIFT (XN_BN4_CHIP_ART - XN_BN4_ART)   /* (a place of the battle's art room as the chips' room has it) */

/* One Navi chip at a time. A second side's object waits in step zero. */
static const XChipUnit *running(bool linked) {
	/* Arena cores stay in BN6_SUB_PET even in combat. Their object
	 * runner is the clock. Only the run needs a separate battle check. */
	if (!linked) {
		uint8_t mode = hook_read8(BN6_GAMESTATE);
		if (mode != BN6_SUB_BATTLE && mode != BN6_SUB_BATTLE_INIT) return NULL;
	}
	for (uint32_t k = 0; k < BN6_T4_COUNT; ++k) {
		uint32_t o = BN6_T4_OBJECTS + k * BN6_T4_SIZE;
		if (!(hook_read8(o) & 1) || hook_read8(o + BN6_T1_TYPE) != BN6_T4_CHIP_NAVI || hook_read8(o + BN6_T1_ACTION) < BN6_CHIP_NAVI_OWN) continue;
		/* (its subfamily from +0x3C, the spawn's word, which +0x19 is copied from: ColdMan's Navi sets his word at +0x18 as a u32,
		 * clearing +0x19, docs/multirom/bn4-chips.md, The Navi chips) */
		int number = hook_read8(o + BN6_CHIP_NAVI_SUB_WORD);
		for (int i = 0; i < xchips_bn4_count; ++i)
			if (xchips_bn4[i].kind == XCHIP_NAVI && xchips_bn4[i].number == number) return &xchips_bn4[i];
	}
	return NULL;
}

/* whether the battle's Navi `foe` (NULL none) lists the sprite number `s` does: the battle's room holds it then, at his place */
static bool listed(const XNavi *foe, const XvSprite *s) {
	for (int i = 0; foe && i < foe->code.nsprites; ++i)
		if (foe->code.sprites[i].to_list == s->to_list && foe->code.sprites[i].to_index == s->to_index) return true;
	return false;
}

/* The run writes its own ROM between frames. The Arena's two cores run
 * their object lists in turn, and can share one ROM on a 3DS. Inside
 * the hook only the core that reached it may be read or written. */
static void room_write(uint32_t at, const uint8_t *bytes, uint32_t len, bool linked) {
	if (!linked) {
		emu_write(at, bytes, len);
		return;
	}
	uint32_t i = 0;
	for (; i + 4 <= len; i += 4) hook_write32(at + i, get32(bytes + i));
	for (; i < len; ++i) hook_write8(at + i, bytes[i]);
}

/* a sprite of BN4's at `at`, `room` bytes: a raw one straight from the ROM's bytes, an LZ77'd one unpacked and let go */
static bool sprite_at(int list, int number, uint32_t at, uint32_t room, bool linked) {
	const XRom *x = &XR[XROM_BN4_RED_SUN_US];
	uint32_t len = 0;
	const uint8_t *raw = xnavi_bn4_raw(list, number, &len);
	uint8_t *d = raw ? NULL : xnavi_sprite_bytes(x->data, x->layout->sprite_lists, list, number, &len);
	bool ok = (raw || d) && len <= room;
	if (ok) room_write(at, raw ? raw : d, len, linked);
	free(d);
	return ok;
}

static void entry_set(int list, int number, uint32_t to, bool linked) {
	uint32_t entry = xvirus_list_entry(list, (uint32_t)number);
	if (!entry || hook_read32(entry) == to) return;
	if (linked) {
		hook_write32(entry, to);
		return;
	}
	claims_begin(xn_writer(entry));
	emu_write32(entry, to);
	claims_end();
}

/* whether sprite `s` of his art is one the chips' art room holds: a row of the battle's art room the battle's Navi `other`
 * (NULL none) does not list too */
static bool art_row(const XvSprite *s, const XNavi *other) {
	return s->at >= XN_BN4_ART && s->at < XN_BN4_END && !listed(other, s);
}

/* his art's sprites copied into the chips' art room, at their places there */
static bool art_in(const XVirusFamily *f, const XNavi *other, bool linked) {
	bool ok = true;
	for (int i = 1; i < f->nsprites && ok; ++i) {
		const XvSprite *s = &f->sprites[i];
		if (art_row(s, other)) ok = s->room <= XN_BN4_CHIP_ART_END - (s->at + SHIFT) && sprite_at(s->list, s->index, s->at + SHIFT, s->room, linked);
	}
	return ok;
}

/* his pool's songs packed at their places in the chips' art room (written where `write`), their headers into `headers` */
static bool songs_in(const XVirusFamily *f, bool write, uint32_t headers[XNAVI_BN4_POOL_SLOTS], bool linked) {
	bool ok = true;
	for (int i = 0; i < f->nsongs && i < XNAVI_BN4_POOL_SLOTS && ok; ++i) {
		const XvSong *s = &f->songs[i];
		bool fits = s->at >= XN_BN4_ART && s->at < XN_BN4_END && s->room <= XN_BN4_CHIP_ART_END - (s->at + SHIFT);
		uint8_t *p = fits ? malloc(s->room) : NULL;
		headers[i] = p ? xsong_pack(f->game, s->from, s->at + SHIFT, p, s->room) : 0;
		if (headers[i] && write) room_write(s->at + SHIFT, p, s->room, linked);
		ok = headers[i] != 0;
		free(p);
	}
	return ok;
}

/* the chips' rooms made Navi `f`'s (seat `seat`), the battle's rooms holding seat `foe`'s (NONE: nobody's): his battle
 * sprite, each sprite of his art the battle's Navi does not list, his pool's songs; `headers` their headers there; his
 * entries pointed at them */
static bool fill(const XVirusFamily *f, int seat, int foe, uint32_t headers[XNAVI_BN4_POOL_SLOTS], bool linked) {
	const XNavi *other = foe == NONE ? NULL : xnavi_bn4_seat(foe);
	bool held = hook_read8(XN_BN4_HELD + XN_BN4_HELD_CHIP) == seat && hook_read8(XN_BN4_HELD + XN_BN4_HELD_WITH) == foe;
	if (!linked) claims_begin(XN_BN4_CHIP_CLAIMS);
	bool ok = held || (sprite_at(f->sprites[0].list, f->sprites[0].index, XN_BN4_CHIP_SPRITE, XN_BN4_CHIP_SPRITE_SIZE, linked) && art_in(f, other, linked));
	ok = ok && songs_in(f, !held, headers, linked);
	if (ok && !held) {
		uint8_t now[2] = { (uint8_t)seat, (uint8_t)foe };
		room_write(XN_BN4_HELD + XN_BN4_HELD_CHIP, now, 2, linked);
	}
	if (!linked) claims_end();
	/* (his entries pointed at the chips' rooms, whoever pointed them last: a battle's fill points its Navi's at its own) */
	if (ok) {
		entry_set(f->sprites[0].to_list, f->sprites[0].to_index, XN_BN4_CHIP_SPRITE, linked);
		for (int i = 1; i < f->nsprites; ++i)
			if (art_row(&f->sprites[i], other)) entry_set(f->sprites[i].to_list, f->sprites[i].to_index, f->sprites[i].at + SHIFT, linked);
	}
	if (!ok) fprintf(stderr, "xnavi: %s's sprite, art and songs not all put in the chips' rooms\n", f->name);
	else if (emu_debug_on() && !held) fprintf(stderr, "xnavi: the chips' rooms hold %s's\n", f->name);
	return ok;
}

/* The run's override is cleared after his chip. A linked core points
 * its own pool directly, returning it to a battle Navi if one is present. */
static void sounds(bool linked, const XNavi *n, const uint32_t *headers) {
	int id = n ? n->code.first_id : -1;
	if (linked) xnavi_bn4_sounds_link(id, headers);
	else xnavi_bn4_sounds_chip(id, headers);
}

void xnavi_bn4_chip_frame(bool linked) {
	/* Caches only. Check the room's own tags and list even on a hit so a
	 * rollback or another core sharing the cartridge cannot leave stale art. */
	static uint16_t active[HOOK_CORES];
	if (!linked && !emu_ready()) return;
	int slot = hook_slot();
	const XChipUnit *unit = running(linked);
	if (!unit && !active[slot]) return;
	int foe = hook_read8(XN_BN4_HELD + XN_BN4_HELD_BATTLE);
	if (!unit) {
		sounds(linked, linked && foe != NONE ? xnavi_bn4_seat(foe) : NULL, NULL);
		active[slot] = 0;
		return;
	}
	int seat = unit->navis - 1;
	const XNavi *n = xnavi_bn4_seat(seat);
	/* HawkCut's ProtoMan and NumbrBl's NumberMan only need their battle sprite.
	 * Their units carry all the other art and sounds. */
	const XvSprite sprite = { BN6_SPRITES_NAVIS, unit->sprite, BN6_SPRITES_NAVIS, XNAVI_SPRITE_BN4 + seat };
	const XVirusFamily lone = { .name = unit->code.name, .sprites = &sprite, .nsprites = 1 };
	const XVirusFamily *f = n ? &n->code : &lone;
	if (!f->nsprites || (!n && !unit->sprite)) return;
	uint32_t entry = xvirus_list_entry(f->sprites[0].to_list, f->sprites[0].to_index);
	bool rooms = foe == seat ? hook_read32(entry) == XN_BN4_SPRITE :
		hook_read32(entry) == XN_BN4_CHIP_SPRITE && hook_read8(XN_BN4_HELD + XN_BN4_HELD_CHIP) == seat &&
		hook_read8(XN_BN4_HELD + XN_BN4_HELD_WITH) == foe;
	uint16_t key = (uint16_t)((foe << 8) | (seat + 1));
	if (active[slot] == key && rooms) return;
	uint32_t headers[XNAVI_BN4_POOL_SLOTS] = { 0 };
	if ((!n || foe != seat) && !fill(f, seat, foe, headers, linked)) return;
	sounds(linked, n, foe == seat ? NULL : headers);
	active[slot] = key;
}
