/* A Soul's look in BN6's engine (soullook.h). */
#include "soullook.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bn4.h"
#include "bn4_souls.h"
#include "bn5.h"
#include "bn5_ds.h"
#include "bn6.h"
#include "bn6_families.h"
#include "bytes.h"
#include "claims.h"
#include "emu.h"
#include "rom.h"
#include "soul_room.h"
#include "soulbn4.h"
#include "soulcode.h"
#include "soulcompanion.h"
#include "soullife.h"
#include "soulpower.h"
#include "soulteam.h"
#include "xchips_bn4.h"
#include "xnavi.h"
#include "xnavi_sprites.h"

#define BUS 0x08000000u
#define SOULS 6              /* Team Colonel's, BN5's 7-12 */
#define SOUL_FIRST 7
#define FACE_SIZE 0x100      /* a face's tiles (the emotion window's 0x06017680, 0x0801CBCC) */
#define DIGIT_SIZE 0x80      /* a digit's (its 0x06017780) */
#define DIGITS 11            /* 0-10 (0xA - the count, 0x0801CBF6) */
#define BN4_DIGITS 6         /* BN4's: 5-0 (5 - the count, BN4_FACE_STEP) */
#define BN4_LIST_SOULS 0     /* BN4's list of MegaMan's sprites: a Soul's at its form (BN4_STATS_SPRITES) */
#define BN4_LIST_PICTURES 2  /* ... of the Navis' battle sprites: a Soul's unison's picture at its form (BN4_SOUL_PICTURE_LIST's offset 8) */
#define OP_MOVS_R1_LIST2 0x2108   /* (BN4_SOUL_PICTURE_LIST: movs r1,#8) */
#define OP_LDRB_R2_PARAM 0x792A   /* (BN4_SOUL_PICTURE_NUMBER: ldrb r2,[r5,#4]) */
#define NONE4 0xFF           /* SOULS4_HELD: the room holds no Soul's look */
#define ARM_ROW_MEGAMAN 0    /* BN6's list 0's first arm row, MegaMan's own */
#define PAL_SIZE 0x20
#define PALETTE_GOLD 25      /* pl00 and its armour, 20 + 5 times the Bass variant */
#define PALETTE_SILVER 30
#define PALETTE_SOUL 0       /* BN5's palette of a Soul's sprite (0x0800DD8C), */
#define PALETTE_CHAOS 2      /* ... in Chaos Unison */
#define BN5_LIST_SOULS 0     /* BN5's list of MegaMan's sprites: a Soul's at its number (0x0800DA32's table 0x0800DA50) */
#define SOUL_TOMAHAWK 10
#define TOMAHAWK_SHAKE_STRENGTH 2    /* TomahawkSoul's landing as he unites (BN5's phase 2, 0x08012128: camera_initShakeEffect(2, 0x1E)) */
#define TOMAHAWK_SHAKE_FRAMES   0x1E

static int breaks;
static bool done;
static bool done4;               /* BN4's Souls' look placed (BN4's ROM read): the room, the digits, the tables' entries */
static uint32_t flash_spawner;   /* BN5's arm flash spawner, moved (its Thumb bit set) */

/* ---- the Soul a side shows ---- */

static int megaman_side(void) { return hook_read8(BN6_BATTLE_SIDE) & 1; }
static int side_of(uint32_t obj) { return hook_read8(obj + BN6_T1_ALLIANCE) & 1; }

/* the Soul side stands in or is about to (the one the Custom screen committed, taken as he enters the proxy), 0 none */
static int soul_of(int side) {
	uint8_t next = hook_read8(soul_field(side, BN6_SOUL_NEXT));
	return next ? next : hook_read8(soul_field(side, BN6_SOUL_ID));
}

/* ... the same of the Navi `obj`, by his own Souls state (a side's partner's in his block: soul_field_of) */
static int soul_of_obj(uint32_t obj) {
	uint8_t next = hook_read8(soul_field_of(obj, BN6_SOUL_NEXT));
	return next ? next : hook_read8(soul_field_of(obj, BN6_SOUL_ID));
}

static bool chaos_of_obj(uint32_t obj) {
	return hook_read8(soul_field_of(obj, hook_read8(soul_field_of(obj, BN6_SOUL_NEXT)) ? BN6_SOUL_NEXT_CHAOS : BN6_SOUL_CHAOS)) != 0;
}

static bool a_soul(int soul) { return (soul >= SOUL_FIRST && soul < SOUL_FIRST + SOULS) || soulpower_team(soul); }
/* ... one of BN4's whose look stands in the room (soul_room.h's SOULS4_*) */
static bool a_soul4(int soul) { return done4 && soulbn4_k(soul) >= 0; }
/* a Soul drawn as its own game draws it: BN5's six, or BN4's in the room (its palette 0 too: BN4's unison writes 0, 0x080EBB9E) */
static bool looked(int soul) { return a_soul(soul) || a_soul4(soul) || soul_cross(soul); }

/* ---- the sprite and its palette ---- */

/* the side whose MegaMan the sprite selector draws: its caller's r5 where that is a side's player (a link battle's other
 * MegaMan, the Arena's), else MegaMan's own */
static int drawn_side(uint32_t obj) {
	for (uint32_t side = 0; obj && side < 2; ++side)
		if (obj == hook_read32(BN6_BATTLE_PLAYERS + side * BN6_BATTLE_PLAYER_STEP)) return (int)side;
	return megaman_side();
}

/* (the sprite selector 0x0800FC9E's read of its table by the form, r1 the form, MegaMan's) the Soul's sprite in list 0 */
static HookAct sprite_read(HookRegs *r, void *user) {
	(void)user;
	int soul = soul_partner(r->r[5]) ? soul_of_obj(r->r[5]) : soul_of(drawn_side(r->r[5]));
	if (r->r[1] != BN6_FORM_PROXY || !looked(soul)) return HOOK_CONTINUE;
	int k = soul - SOUL_FIRST + ((breaks & SOULLOOK_BREAK_SPRITE) ? 1 : 0);
	/* (BN4's: the room's sprite, the united Soul's; broken, BN5's first) */
	if (soul_cross(soul)) r->r[2] = soul == SOUL_SOL ? SOUL_LIST0_SOL : SOUL_LIST0_BASS;
	else if (a_soul4(soul)) r->r[2] = (breaks & SOULLOOK_BREAK_SPRITE) ? SOUL_LIST0_FIRST : SOUL_LIST0_BN4;
	else if (soulteam_is(soul)) r->r[2] = (uint32_t)(SOUL_LIST0_TEAM + (soul - SOUL_TEAM_FIRST + ((breaks & SOULLOOK_BREAK_SPRITE) ? 1 : 0)) % SOULS_TEAM);
	else r->r[2] = (uint32_t)(SOUL_LIST0_FIRST + k % SOULS);
	r->r[12] = BN6_FORM_SPRITE_BACK | 1;
	return HOOK_JUMP;
}

static uint32_t soul_palette(uint32_t obj) {
	int soul = soul_of_obj(obj);
	if (soul_cross(soul)) return soul == SOUL_SOL ? 0 : soul == SOUL_GOLD ? PALETTE_GOLD : PALETTE_SILVER;
	return (breaks & SOULLOOK_BREAK_PALETTE) ? 1 : chaos_of_obj(obj) ? PALETTE_CHAOS : PALETTE_SOUL;
}

/* (0x0801002C's read of the palettes by the form, r0 the form, r5 MegaMan) */
static HookAct palette_read(HookRegs *r, void *user) {
	(void)user;
	if (r->r[0] != BN6_FORM_PROXY || !looked(soul_of_obj(r->r[5]))) return HOOK_CONTINUE;
	r->r[4] = soul_palette(r->r[5]);
	r->r[12] = BN6_FORM_PALETTE_BACK | 1;
	return HOOK_JUMP;
}

/* (an object drawn in MegaMan's form, 0x080BF516: r0 the form of its side, [r5+0x16]) its Soul's palette; a side's
 * partner's by his own Soul (two MegaMen a side: his form and look his own) */
static HookAct palette_read2(HookRegs *r, void *user) {
	(void)user;
	if (r->r[0] != BN6_FORM_PROXY || !looked(soul_of_obj(r->r[5]))) return HOOK_CONTINUE;
	r->r[0] = soul_palette(r->r[5]);
	r->r[12] = BN6_FORM_PALETTE2_BACK | 1;
	return HOOK_JUMP;
}

/* ---- the unison: BN5's phase 1, the Soul's image ---- */

/* (the crossing's phases for forms 1-10, r0 the pending form, r5 MegaMan) a Soul's: BN6's with BN5's phase 1 */
static HookAct phases(HookRegs *r, void *user) {
	(void)user;
	if (r->r[0] != BN6_FORM_PROXY || !hook_read8(soul_field_of(r->r[5], BN6_SOUL_NEXT))) return HOOK_CONTINUE;
	r->r[1] = SOULS_PHASES;
	r->r[12] = BN6_CROSSING_PHASES_BACK | 1;
	return HOOK_JUMP;
}

/* (the crossing's phase 2: the sound BN5 plays in its phase 1, skipped for a Soul) and BN5's phase 2's landing for
 * TomahawkSoul (0x0801211E: the camera shaken, strength 2 for 30 frames, the battle's flag 0x20 set through the unison) */
static HookAct crossing_sound(HookRegs *r, void *user) {
	(void)user;
	if (!soul_id_of(r->r[5])) return HOOK_CONTINUE;
	if (soul_of_obj(r->r[5]) == SOUL_TOMAHAWK && !(breaks & SOULLOOK_BREAK_SHAKE)) {
		uint32_t camera = hook_read32(BN6_TOOLKIT + BN6_TOOLKIT_CAMERA);
		hook_write16(camera + BN6_CAMERA_SHAKE_STRENGTH, TOMAHAWK_SHAKE_STRENGTH);
		hook_write16(camera + BN6_CAMERA_SHAKE, TOMAHAWK_SHAKE_FRAMES);
		hook_write16(BN6_BATTLE_FLAGS, (uint16_t)(hook_read16(BN6_BATTLE_FLAGS) | BN6_BATTLE_FLAG_HOLD));
	}
	r->r[12] = BN6_CROSSING_SOUND_NEXT | 1;
	return HOOK_JUMP;
}

/* (the image's set-up, BN6's copy of BN5's object: its sprite by its Soul, [r5+4], from BN6's list 2; r1 the list's offset) a
 * BN5 Soul's his Navi's battle sprite there, a BN4 Soul's the room's picture at its list-0 number (BN4's unison draws his Soul
 * Navi's battle sprite as BN5's does: BN4_SOUL_PICTURE_NUMBER) */
static HookAct image_sprite(HookRegs *r, void *user) {
	(void)user;
	int soul = hook_read8(r->r[5] + BN6_T1_PARAM), k = a_soul4(soul) ? SOUL_LIST0_BN4_PICTURE : xnavi_sprite_number(soul);
	if (soul_cross(soul)) k = soul == SOUL_SOL ? SOUL_LIST0_SOL : BN6_SPRITE_BASS;
	if (k < 0) return HOOK_CONTINUE;
	if (a_soul4(soul) || soul_cross(soul)) r->r[1] = 4u * BN6_SPRITES_MEGAMAN;
	r->r[2] = (uint32_t)k;
	r->r[12] = BN6_SOUL_IMAGE_SPRITE_NEXT | 1;
	return HOOK_JUMP;
}

/* (its decoration by BN6's Navi of that number, and its taking away: none for a Soul's image, user the call's next) */
static HookAct image_deco(HookRegs *r, void *user) {
	if (!looked(hook_read8(r->r[5] + BN6_T1_PARAM))) return HOOK_CONTINUE;
	r->r[12] = (uint32_t)(uintptr_t)user | 1;
	return HOOK_JUMP;
}

/* ---- the face and the turns ---- */

/* a Soul's face and turns in place of the form's (r4 the form; the owner's side through [r5+0x48]), on to `out` */
static HookAct face(HookRegs *r, void *user) {
	uint32_t owner = hook_read32(r->r[5] + BN6_FACE_OWNER);
	int side = owner ? side_of(owner) : megaman_side(), soul = owner ? soul_of_obj(owner) : soul_of(side);
	if (r->r[4] != BN6_FORM_PROXY || !looked(soul)) return HOOK_CONTINUE;
	r->r[6] = soul_cross(soul) ? 0 : a_soul4(soul) ? SOUL_FACE_BN4 : (uint32_t)(SOUL_FACE_FIRST + soul - SOUL_TEAM_FIRST);
	r->r[3] = hook_read8(owner ? soul_field_of(owner, BN6_SOUL_TURNS) : soul_field(side, BN6_SOUL_TURNS));
	r->r[12] = (uint32_t)(uintptr_t)user | 1;
	return HOOK_JUMP;
}

/* (whether the emotion window counts under the face: always for a Soul, BN5's) */
static HookAct counter_shown(HookRegs *r, void *user) {
	(void)user;
	if (!soul_united(megaman_side())) return HOOK_CONTINUE;
	r->r[0] = 1;
	return HOOK_RETURN;
}

/* (the count's digit, r4 the face: a Soul's from BN5's digits, drawn in its palette) */
static HookAct digits(HookRegs *r, void *user) {
	(void)user;
	if (r->r[4] < SOUL_FACE_FIRST || r->r[4] > SOUL_FACE_BN4) return HOOK_CONTINUE;
	/* (BN6 reads the digit at 10 - the count; BN4's six are 5 to 0, so its first sits five digits in) */
	r->r[1] = r->r[4] == SOUL_FACE_BN4 ? SOULS4_DIGITS - (DIGITS - BN4_DIGITS) * DIGIT_SIZE : SOULS_DIGITS;
	r->r[12] = BN6_FACE_DIGITS_NEXT | 1;
	return HOOK_JUMP;
}

/* ---- the arm's flash ---- */

/* The flash is BN5's object, the image object (the first kind's type 5), moved: the allocations' amendment has every track
 * run BN5's, its kinds table BN5's (tools/bn5_twins.py's MOVE_TYPES), and BN6's table 0x080BA444 grown by none. The Souls'
 * code spawns it through BN5's spawner, moved (tools/xsoul.py); MegaMan's buster in a Soul through BN6's arm flash routine,
 * whose kind heat_flash (soulproxy.c) makes BN5's and whose call of BN6's spawner goes to BN5's here */

/* (BN6's arm flash routine at its mov r7,r8 before it calls BN6's spawner: r4 the flash's word, its kind the low byte, r8
 * where its object goes, r5 MegaMan) a Soul's kind spawned as BN5's object, on to the routine's end as the call returns */
static HookAct flash_spawn(HookRegs *r, void *user) {
	(void)user;
	uint32_t kind = r->r[4] & 0xFF;
	if ((kind != BN5_FLASH_SOUL && kind != BN5_FLASH_CHAOS) || !soul_id_of(r->r[5]) ||
		(breaks & SOULLOOK_BREAK_FLASH))
		return HOOK_CONTINUE;
	r->r[7] = r->r[8];
	r->lr = BN6_ARM_FLASH_SPAWN_BACK | 1;
	r->r[12] = flash_spawner;
	return HOOK_JUMP;
}

/* (BN6's own flash, a BN6 chip's muzzle flash, set up for an owner in a form, BN6_FLASH_HEIGHT: raised 8 pixels for a Cross) a
 * Soul's at its kind's own height, as BN5's object keeps it for MegaMan in a Soul (0x080B9BBE: r4 the kind's record) */
static HookAct flash_height(HookRegs *r, void *user) {
	(void)user;
	if (!soul_id_of(r->r[5])) return HOOK_CONTINUE;
	r->r[0] = hook_read8(r->r[4] + 3);
	r->r[12] = BN6_FLASH_HEIGHT_NEXT | 1;
	return HOOK_JUMP;
}

bool soullook_flash(uint32_t obj, int *kind, int *frame) {
	int soul = done ? soul_id_of(obj) : 0;
	if (soul_cross(soul)) {
		/* Plain MegaMan's flash. Gregar enters BN6_ARM_FLASH_FORM
		 * with this kind and takes its plain branch on form zero. */
		*kind = BN6_FLASH_PLAIN;
		*frame = 0;
		return true;
	}
	if (!a_soul(soul)) return false;
	*kind = hook_read8(soul_field_of(obj, BN6_SOUL_CHAOS)) ? BN5_FLASH_CHAOS : BN5_FLASH_SOUL;
	*frame = soul;
	return true;
}

/* ---- the install ---- */

static uint32_t rom5(uint32_t a) { return get32(XR[XROM_BN5_DS_US].data + (a - BUS)); }
static bool in5(uint32_t a, uint32_t n) { return a >= BUS && a - BUS + n <= ROM_SIZE; }

/* every instruction and word the look stands on, as Gregar and BN5 have them */
static bool expected(void) {
	static const struct { uint32_t at; uint16_t op; } code[] = {
		{ BN6_FORM_SPRITE_READ, 0x5C42 }, { BN6_FORM_PALETTE_READ, 0x5C0C }, { BN6_FORM_PALETTE_READ2, 0x5C08 },
		{ BN6_CROSSING_PHASES, 0x490B }, { BN6_CROSSING_SOUND, 0x208D }, { BN6_SOUL_IMAGE_SPRITE, 0x220B },
		{ BN6_FACE_OF_FORM, 0x5D16 }, { BN6_FACE_OF_FORM2, 0x5D16 }, { BN6_FACE_COUNTER, 0xB510 }, { BN6_FACE_DIGITS, 0x4971 },
		{ BN6_FLASH_HEIGHT, 0x20F8 }, { BN6_ARM_FLASH_SPAWN, 0x4647 }, { BN6_ARM_FLASH_CALL, 0xF7CD }, { BN6_ARM_FLASH_CALL2, 0xFEA3 },
		{ BN6_SPRITE_SET_ANIM, 0x78AB },
	};
	for (size_t i = 0; i < sizeof code / sizeof *code; ++i)
		if (rom_u16(code[i].at - BUS) != code[i].op) {
			fprintf(stderr, "soullook: %08x is not the instruction expected\n", (unsigned)code[i].at);
			return false;
		}
	bool words = rom_u32(BN6_FACES_REF - BUS) == BN6_FACES && rom_u32(BN6_FACE_PALS_REF - BUS) == BN6_FACE_PALS &&
		rom_u32(BN6_ARM_ROW_OF_REF - BUS) == BN6_ARM_ROW_OF && rom_u32(BN6_ARM_LISTS - BUS) == BN6_ARM_ROWS0 &&
		rom_u32(BN6_CROSSING_PHASES_TABLE - BUS) == (BN6_CROSSING_PHASE0 | 1);
	bool words5 = in5(rom5(BN5_SOUL_FACES_REF) - SOULS_TEAM * FACE_SIZE, (SOULS_TEAM + SOULS) * FACE_SIZE) && in5(rom5(BN5_FACE_PALS_REF), (BN5_FACE_SOUL + SOULS) * PAL_SIZE) &&
		in5(rom5(BN5_ARM_LISTS), BN5_ARM_ROW_SIZE * (SOUL_FIRST + SOULS)) &&
		in5(rom5(BN5_FACE_DIGITS_REF), DIGITS * DIGIT_SIZE);
	return words && words5;
}

_Static_assert(SOUL_LIST0_FIRST == BN6_SPRITES_THROUGH && SOUL_LIST0_FIRST + SOULS <= SOUL_LIST0_ART_FIRST &&
	SOULS_LIST0 + 4u * SOULS_LIST0_ENTRIES <= SOULS_LIST0_END && SOULS_LIST0_ENTRIES <= SOULS_ARM_OF_END - SOULS_ARM_OF,
	"the Souls' list-0 numbers past what BN6 reads through list 0 (soul_room.h)");

/* BN5's six Souls' sprites into SOULS_SPRITES, BN6's list 0 grown with them: its words copied as far as BN6's code reads
 * through it (BN6_SPRITES_THROUGH: lists 1 and 2's tables after list 0's 14 entries, which a Falzar Navi on the map reads
 * it for), so every number under the Souls' names what it named; then what their code draws (soulcode.c copied it) */
static bool sprites_copy(void) {
	const XRom *x = &XR[XROM_BN5_DS_US];
	/* (list 0 grown by the Souls' code's install, its own sprites listed there: soulcode.c's list0_set) */
	uint32_t list_word = BUS + R.layout->sprite_lists + 4u * BN6_SPRITES_MEGAMAN;
	if (emu_read32(list_word) != SOULS_LIST0) {
		fprintf(stderr, "soullook: BN6's sprite list 0 not grown by the Souls' code\n");
		return false;
	}
	uint8_t table[4 * SOULS];
	uint32_t at = SOULS_SPRITES;
	for (int k = 0; k < SOULS; ++k) {
		uint32_t len;
		uint8_t *d = xnavi_sprite_bytes(x->data, x->layout->sprite_lists, BN5_LIST_SOULS, SOUL_FIRST + k, &len);
		if (!d || at + len > SOULS_SPRITES_END) {
			fprintf(stderr, "soullook: BN5's Soul %d's sprite cannot be read, or does not fit\n", SOUL_FIRST + k);
			free(d);
			return false;
		}
		emu_write(at, d, len);
		free(d);
		put32(table + 4 * k, at);
		at = (at + len + 3) & ~3u;
	}
	/* (Team ProtoMan's six, BN5's 1-6, in their own room: soulteam.h; drawn only for a Soul of theirs that stands) */
	uint8_t team[4 * SOULS_TEAM];
	at = SOULS_TEAM_SPRITES;
	for (int k = 0; k < SOULS_TEAM; ++k) {
		uint32_t len;
		uint8_t *d = xnavi_sprite_bytes(x->data, x->layout->sprite_lists, BN5_LIST_SOULS, SOUL_TEAM_FIRST + k, &len);
		if (!d || at + len > SOULS_TEAM_SPRITES_END) {
			fprintf(stderr, "soullook: BN5's Soul %d's sprite cannot be read, or does not fit\n", SOUL_TEAM_FIRST + k);
			free(d);
			return false;
		}
		emu_write(at, d, len);
		free(d);
		put32(team + 4 * k, at);
		at = (at + len + 3) & ~3u;
	}
	_Static_assert(SOULS_DS_BODY + BN5_DS_PL00_SIZE <= SOULS_DS_ARMOUR && SOULS_DS_ARMOUR + BN5_DS_PSHL58_SIZE <= SOULS_DS_SOL &&
		SOULS_DS_SOL + BN5_DS_PL0D_SIZE <= SOULS_TEAM_SPRITES && SOUL_LIST0_SOL < SOULS_LIST0_ENTRIES, "DS Cross sprites");
	emu_write(SOULS_DS_BODY, x->data + BN5_DS_VIEW_PL00, BN5_DS_PL00_SIZE);
	emu_write(SOULS_DS_ARMOUR, x->data + BN5_DS_VIEW_PSHL58, BN5_DS_PSHL58_SIZE);
	emu_write(SOULS_DS_SOL, x->data + BN5_DS_VIEW_PL0D, BN5_DS_PL0D_SIZE);
	/* (the list's bytes stay the Souls' code's, whoever fills an entry: claims.h) */
	claims_begin(SOULCODE_CLAIMS);
	emu_write32(SOULS_LIST0 + 4u * SOUL_LIST0_BASS, SOULS_DS_BODY);
	emu_write32(SOULS_LIST0 + 4u * SOUL_LIST0_ARMOUR, SOULS_DS_ARMOUR);
	emu_write32(SOULS_LIST0 + 4u * SOUL_LIST0_SOL, SOULS_DS_SOL);
	emu_write(SOULS_LIST0 + 4u * SOUL_LIST0_FIRST, table, sizeof table);
	emu_write(SOULS_LIST0 + 4u * SOUL_LIST0_TEAM, team, sizeof team);
	claims_end();
	return true;
}

/* the arm's points of the Souls' sprites: BN6's list-0 row by number grown (its bytes as BN6 reads them, the Souls'
 * numbers rows of their own) and its rows grown with BN5's of the Souls (BN5's row by the Soul's number, its points
 * BN6's first; BN6's rows hold more, the rest MegaMan's own in BN6), the two words pointed at the copies */
static void arm_points(void) {
	const uint8_t *b5 = XR[XROM_BN5_DS_US].data;
	uint8_t of[SOULS_ARM_OF_END - SOULS_ARM_OF], rows[BN6_ARM_ROW_SIZE * (BN6_ARM_ROWS0_COUNT + SOULS + SOULS_TEAM)];
	memcpy(of, R.data + (BN6_ARM_ROW_OF - BUS), sizeof of);
	memcpy(rows, R.data + (BN6_ARM_ROWS0 - BUS), BN6_ARM_ROW_SIZE * BN6_ARM_ROWS0_COUNT);
	for (uint32_t k = 0; k < SOULS; ++k) {
		uint8_t *row = rows + BN6_ARM_ROW_SIZE * (BN6_ARM_ROWS0_COUNT + k);
		memcpy(row, R.data + (BN6_ARM_ROWS0 - BUS), BN6_ARM_ROW_SIZE);
		memcpy(row, b5 + (rom5(BN5_ARM_LISTS) - BUS) + BN5_ARM_ROW_SIZE * (SOUL_FIRST + k), BN5_ARM_ROW_SIZE);
		of[SOUL_LIST0_FIRST + k] = (uint8_t)(BN6_ARM_ROWS0_COUNT + k);
	}
	/* (Team ProtoMan's, BN5's rows 1-6, after Team Colonel's) */
	for (uint32_t k = 0; k < SOULS_TEAM; ++k) {
		uint8_t *row = rows + BN6_ARM_ROW_SIZE * (BN6_ARM_ROWS0_COUNT + SOULS + k);
		memcpy(row, R.data + (BN6_ARM_ROWS0 - BUS), BN6_ARM_ROW_SIZE);
		memcpy(row, b5 + (rom5(BN5_ARM_LISTS) - BUS) + BN5_ARM_ROW_SIZE * (SOUL_TEAM_FIRST + k), BN5_ARM_ROW_SIZE);
		of[SOUL_LIST0_TEAM + k] = (uint8_t)(BN6_ARM_ROWS0_COUNT + SOULS + k);
	}
	of[SOUL_LIST0_BASS] = of[SOUL_LIST0_SOL] = of[SOUL_LIST0_ARMOUR] = of[0];
	emu_write(SOULS_ARM_OF, of, sizeof of);
	emu_write(SOULS_ARM_ROWS, rows, sizeof rows);
	emu_write32(BN6_ARM_ROW_OF_REF, SOULS_ARM_OF);
	emu_write32(BN6_ARM_LISTS, SOULS_ARM_ROWS);
}

/* BN5's Souls' faces, their palettes and its digits; BN6's faces' table and palettes grown with them */
static void faces_copy(void) {
	const uint8_t *b5 = XR[XROM_BN5_DS_US].data;
	emu_write(SOULS_TEAM_FACES, b5 + (rom5(BN5_SOUL_FACES_REF) - BUS - SOULS_TEAM * FACE_SIZE), SOULS_TEAM * FACE_SIZE);
	emu_write(SOULS_FACE_TILES, b5 + (rom5(BN5_SOUL_FACES_REF) - BUS), SOULS * FACE_SIZE);
	emu_write(SOULS_DIGITS, b5 + (rom5(BN5_FACE_DIGITS_REF) - BUS), DIGITS * DIGIT_SIZE);
	uint8_t faces[4 * SOUL_FACE_BN4], pals[PAL_SIZE * SOUL_FACE_BN4];
	for (uint32_t i = 0; i < SOUL_FACE_FIRST; ++i) put32(faces + 4 * i, rom_u32(BN6_FACES - BUS + 4 * i));
	memcpy(pals, R.data + (BN6_FACE_PALS - BUS), PAL_SIZE * SOUL_FACE_FIRST);
	for (uint32_t k = 0; k < SOULS_TEAM + SOULS; ++k) {
		uint32_t tile = k < SOULS_TEAM ? SOULS_TEAM_FACES + k * FACE_SIZE : SOULS_FACE_TILES + (k - SOULS_TEAM) * FACE_SIZE;
		put32(faces + 4 * (SOUL_FACE_FIRST + k), tile);
	}
	uint32_t pal = rom5(BN5_FACE_PALS_REF) - BUS + BN5_FACE_SOUL * PAL_SIZE - SOULS_TEAM * PAL_SIZE;
	memcpy(pals + PAL_SIZE * SOUL_FACE_FIRST, b5 + pal, (SOULS_TEAM + SOULS) * PAL_SIZE);
	emu_write(SOULS_FACES, faces, sizeof faces);
	emu_write(SOULS_FACE_PALS, pals, sizeof pals);
	emu_write32(BN6_FACES_REF, SOULS_FACES);
	emu_write32(BN6_FACE_PALS_REF, SOULS_FACE_PALS);
}

/* ---- BN4's Souls' look: one room, the united Soul's (soul_room.h's SOULS4_*; docs/multirom/bn4-souls.md, The shared room) ---- */

/* BN4's sprite list/number at `at` within `room` bytes (decompressed where its game keeps it so; at 0, only measured), its
 * length at *len; false where it cannot be read or does not fit */
static bool sprite4_at(int list, int number, uint32_t at, uint32_t room, uint32_t *len) {
	const XRom *x = &XR[XROM_BN4_RED_SUN_US];
	uint8_t *d = xnavi_sprite_bytes(x->data, x->layout->sprite_lists, list, number, len);
	bool ok = d && *len <= room;
	if (ok && at) emu_write(at, d, *len);
	else if (!ok) fprintf(stderr, "soullook: BN4's sprite %d:%#x cannot be read, or does not fit its room\n", list, number);
	free(d);
	return ok;
}

/* BN4's k-th moved Soul's sprite, picture and companion's sprite (soulcompanion.c) into the room, or only measured where
 * `write` is false: the companion's word-aligned past the picture, in the picture's room, listed at SOUL_LIST0_BN4_COMPANION */
static bool room4_put(int k, bool write) {
	SoulBn4 soul;
	uint32_t len, pic;
	int list, number;
	if (!soulbn4_read(k, &soul) || !sprite4_at(BN4_LIST_SOULS, soul.form, write ? SOULS4_SPRITE : 0, SOULS4_SPRITE_END - SOULS4_SPRITE, &len) ||
		!sprite4_at(BN4_LIST_PICTURES, soul.form, write ? SOULS4_PICTURE : 0, SOULS4_PICTURE_END - SOULS4_PICTURE, &pic))
		return false;
	if (!soulcompanion_sprite(k, &list, &number)) return true;
	uint32_t at = (SOULS4_PICTURE + pic + 3) & ~3u;
	if (!sprite4_at(list, number, write ? at : 0, at < SOULS4_PICTURE_END ? SOULS4_PICTURE_END - at : 0, &len)) return false;
	if (write) {
		claims_begin(SOULCODE_CLAIMS);   /* (the list's entry, the moved code's as look4_install wrote it) */
		emu_write32(SOULS_LIST0 + 4u * SOUL_LIST0_BN4_COMPANION, at);
		claims_end();
	}
	return true;
}

/* whether BN4's k-th moved Soul's look fits the room (his sprite and picture there, and his companion's) */
static bool room4_fits(int k) { return room4_put(k, false); }

/* Each edition carries its own six portraits, in form order. Use the
 * plain mood face for the other six (docs/multirom/bn4-souls.md). */
static void face4_of(int form, uint32_t *tiles, uint32_t *pal) {
	int local = form - (xrom_blue_moon() ? BN4_SOUL_FACE_COUNT : 0);
	bool own = local > 0 && local <= BN4_SOUL_FACE_COUNT;
	*tiles = own ? BN4_SOUL_FACES + FACE_SIZE * (uint32_t)(local - 1) : BN4_FACES;
	*pal = BN4_FACE_PALS + PAL_SIZE * (uint32_t)(own ? local + BN4_FACE_SOUL - 1 : 0);
}

/* The room filled with BN4's k-th moved Soul's look: his sprite (BN4's list 0 by his form), his unison's picture (his Soul Navi's
 * battle sprite, list 2 by his form: BN4_SOUL_PICTURE_NUMBER) and his companion's sprite past it (room4_put), his face's tiles and its palette (the face his form + 4,
 * BN4_FACE_GET; MegaMan's plain one for the other edition's six: face4_of), and his form as whose they are (SOULS4_HELD). False, the
 * room's record none, where a sprite cannot be read or does not fit. */
static bool room4_fill(int k) {
	const XRom *x = &XR[XROM_BN4_RED_SUN_US];
	SoulBn4 soul;
	if (!soulbn4_read(k, &soul)) return false;
	claims_begin(SOULLOOK_CLAIMS);
	emu_write8(SOULS4_HELD, NONE4);
	bool ok = room4_put(k, true);
	if (ok) {
		uint32_t tiles, pal;
		face4_of(soul.form, &tiles, &pal);
		emu_write(SOULS4_FACE, x->data + (tiles - BUS), FACE_SIZE);
		emu_write(SOULS_FACE_PALS + PAL_SIZE * SOUL_FACE_BN4, x->data + (pal - BUS), PAL_SIZE);
		emu_write8(SOULS4_HELD, soul.form);
	}
	claims_end();
	return ok;
}

/* the BN4 Soul a side is committed to or stands in, -1 none (read between frames: the Souls' block, soul_field) */
static int soul4_of_side(int side) {
	uint8_t next = emu_read8(soul_field(side, BN6_SOUL_NEXT));
	return soulbn4_k(next ? next : emu_read8(soul_field(side, BN6_SOUL_ID)));
}

void soullook_frame(void) {
	if (!done4) return;
	/* (MegaMan's side's Soul first, then the other side's: the room serves one, docs/multirom/bn4-souls.md, The shared room) */
	int own = emu_read8(BN6_BATTLE_SIDE) & 1, k = soul4_of_side(own);
	if (k < 0) k = soul4_of_side(own ^ 1);
	SoulBn4 soul;
	if (k < 0 || !soulbn4_read(k, &soul) || emu_read8(SOULS4_HELD) == soul.form) return;
	if (!room4_fill(k)) fprintf(stderr, "soullook: BN4's Soul %d's look not put in its room\n", soul.form);
}
_Static_assert(SOULS_BN4 < NONE4, "a BN4 Soul's form is never the room's none (SOULS4_HELD)");

static bool a_t1(uint32_t obj) {
	return obj >= BN6_T1_OBJECTS && obj < BN6_T1_OBJECTS + BN6_T1_SIZE * BN6_T1_COUNT && (obj - BN6_T1_OBJECTS) % BN6_T1_SIZE == 0;
}

/* (BN6_SPRITE_SET_ANIM, r0 the animation, r5 the object) MegaMan in a BN4 Soul wears BN4's art: an animation an attack unit's
 * recipe gave BN6's art's number of (xchips_bn4_anims, by his CurAction) set as BN4's number of it, his +0x10 left BN6's for
 * the code that reads it (docs/multirom/bn4-souls.md, His animations in a BN4 Soul); and so his companion's, BN4's art too,
 * whose animation is his (+0x10 his, its offset 0: soulcompanion.c) */
static HookAct anim_set(HookRegs *r, void *user) {
	(void)user;
	uint32_t obj = r->r[5];
	obj = soulcompanion_owner(obj);   /* (a BN4 Soul's companion: its parent's family and Soul) */
	if (!a_t1(obj) || soulbn4_k(soul_id_of(obj)) < 0)
		return HOOK_CONTINUE;
	uint8_t family = hook_read8(obj + BN6_T1_ACTION);
	for (int i = 0; i < xchips_bn4_anims_count; ++i)
		if (xchips_bn4_anims[i][0] == family && xchips_bn4_anims[i][1] == r->r[0]) {
			r->r[0] = xchips_bn4_anims[i][2];
			break;
		}
	return HOOK_CONTINUE;
}

/* BN4's code the room's picture stands on: its unison's picture drawn from list 2 by the form (BN4_T4_SOUL_PICTURE's init) */
static bool expected4(const uint8_t *b4) {
	return get16(b4 + (BN4_SOUL_PICTURE_LIST - BUS)) == OP_MOVS_R1_LIST2 && get16(b4 + (BN4_SOUL_PICTURE_NUMBER - BUS)) == OP_LDRB_R2_PARAM;
}

/* BN4's Souls' look as the core starts, after BN5's (the grown tables are theirs): BN4's digits, the room's sprite and picture
 * listed at their list-0 numbers, the sprite with MegaMan's own arm row (BN4 keeps no arm points: its arm object, BN4_T3_ARM,
 * draws at his place by its kind's height in every form, 0x080CD666), its face at its number; the room left empty, each moved
 * Soul's look measured to fit it, and filled before the frame after a side is committed to one (soullook_frame). Nothing where
 * BN4's ROM is not read. */
static void look4_install(void) {
	const XRom *x = &XR[XROM_BN4_RED_SUN_US];
	if (!x->data || !x->layout || !expected4(x->data)) return;
	for (int k = 0; k < SOULS_BN4; ++k)
		if (!room4_fits(k)) return;
	emu_write(SOULS4_DIGITS, x->data + (BN4_FACE_DIGITS - BUS), BN4_DIGITS * DIGIT_SIZE);
	emu_write8(SOULS4_HELD, NONE4);
	emu_write32(SOULS_FACES + 4u * SOUL_FACE_BN4, SOULS4_FACE);
	emu_write8(SOULS_ARM_OF + SOUL_LIST0_BN4, ARM_ROW_MEGAMAN);
	claims_begin(SOULCODE_CLAIMS);
	emu_write32(SOULS_LIST0 + 4u * SOUL_LIST0_BN4, SOULS4_SPRITE);
	emu_write32(SOULS_LIST0 + 4u * SOUL_LIST0_BN4_PICTURE, SOULS4_PICTURE);
	emu_write32(SOULS_LIST0 + 4u * SOUL_LIST0_BN4_COMPANION, SOULS4_PICTURE);   /* (the room's fill points it past the picture) */
	claims_end();
	done4 = true;
}
_Static_assert(SOULS4_END <= FREE_BN4_SOUL_LOOK_END && SOUL_LIST0_BN4 < SOULS_LIST0_ENTRIES && SOUL_LIST0_BN4_PICTURE < SOULS_LIST0_ENTRIES &&
	SOUL_LIST0_BN4_COMPANION < SOULS_LIST0_ENTRIES && SOUL_FACE_BN4 == SOUL_FACE_FIRST + SOULS + SOULS_TEAM &&
	4u * (SOUL_FACE_BN4 + 1) <= SOULS_FACES_END - SOULS_FACES && PAL_SIZE * (SOUL_FACE_BN4 + 1) <= SOULS_FACE_PALS_END - SOULS_FACE_PALS,
	"BN4's Soul's look past its room or the Souls' grown tables (soul_room.h)");

/* a Soul's way into the proxy and out of it: BN5's entries by the Soul (0x0800F030, 0x0800F094), moved, 0 where BN5's
 * is its empty routine */
static void routes(void) {
	uint32_t enter[SOULS_BN5_FORMS] = { 0 }, leave[SOULS_BN5_FORMS] = { 0 };
	/* (Team Colonel's and Team ProtoMan's: BN5's 1-12, a routine of theirs not moved none, as their empty one's) */
	for (int n = SOUL_TEAM_FIRST; n < SOUL_FIRST + SOULS; ++n) {
		uint32_t e = rom5(BN5_SOUL_ENTER + 4u * (uint32_t)n), l = rom5(BN5_SOUL_LEAVE + 4u * (uint32_t)n);
		enter[n] = e == BN5_FORM_NULLSUB ? 0 : soulcode_moved(e);
		leave[n] = l == BN5_FORM_NULLSUB ? 0 : soulcode_moved(l);
	}
	soullife_routes(enter, leave);
}

/* the look's hooks, each where BN6's engine draws MegaMan by his form */
static bool hooks_set(void) {
	return emu_hook(BN6_FORM_SPRITE_READ, sprite_read, NULL) && emu_hook(BN6_FORM_PALETTE_READ, palette_read, NULL) &&
		emu_hook(BN6_FORM_PALETTE_READ2, palette_read2, NULL) && emu_hook(BN6_CROSSING_PHASES, phases, NULL) &&
		emu_hook(BN6_CROSSING_SOUND, crossing_sound, NULL) && emu_hook(BN6_SOUL_IMAGE_SPRITE, image_sprite, NULL) &&
		emu_hook(BN6_SOUL_IMAGE_DECO, image_deco, (void *)(uintptr_t)BN6_SOUL_IMAGE_DECO_NEXT) &&
		emu_hook(BN6_SOUL_IMAGE_UNDECO, image_deco, (void *)(uintptr_t)BN6_SOUL_IMAGE_UNDECO_NEXT) &&
		emu_hook(BN6_FACE_OF_FORM, face, (void *)(uintptr_t)BN6_FACE_OF_FORM_OUT) &&
		emu_hook(BN6_FACE_OF_FORM2, face, (void *)(uintptr_t)BN6_FACE_OF_FORM2_OUT) &&
		emu_hook(BN6_FACE_COUNTER, counter_shown, NULL) && emu_hook(BN6_FACE_DIGITS, digits, NULL) &&
		emu_hook(BN6_FLASH_HEIGHT, flash_height, NULL) && emu_hook(BN6_ARM_FLASH_SPAWN, flash_spawn, NULL) &&
		emu_hook(BN6_SPRITE_SET_ANIM, anim_set, NULL);
}

bool soullook_install(int brk) {
	if (done) return true;
	const XRom *x = &XR[XROM_BN5_DS_US];
	uint32_t p1 = soulcode_moved(BN5_UNITE_IMAGE_PHASE);
	flash_spawner = soulcode_moved(BN5_FLASH_SPAWN | 1);
	if (!R.data || !R.layout || !emu_ready() || !x->data || !x->layout || !p1 || !flash_spawner || !expected()) return false;
	for (int n = SOUL_FIRST; n < SOUL_FIRST + SOULS; ++n)
		if (!xnavi_sprite_install(n)) return false;
	/* (Team ProtoMan's Navis' battle sprites, their Souls' images, where each has its place: xnavi_sprites.c; ProtoMan's to come) */
	for (int n = SOUL_TEAM_FIRST; n < SOUL_TEAM_FIRST + SOULS_TEAM; ++n) (void)xnavi_sprite_install(n);
	claims_begin(SOULLOOK_CLAIMS);
	bool ok = sprites_copy();
	if (ok) {
		faces_copy();
		arm_points();
		const uint32_t phase[4] = { BN6_CROSSING_PHASE0 | 1, p1 | 1, BN6_CROSSING_PHASE2 | 1, BN6_CROSSING_PHASE3 | 1 };
		uint8_t words[sizeof phase];
		for (int i = 0; i < 4; ++i) put32(words + 4 * i, phase[i]);
		emu_write(SOULS_PHASES, words, sizeof words);
		routes();
		ok = hooks_set();
		if (ok) look4_install();
	}
	claims_end();
	done = ok;
	breaks = brk;
	printf("soullook: the Souls' look%s%s%s\n", ok ? ": their sprites, palettes, image, faces and flashes" : " NOT placed whole",
		done4 ? "; BN4's Soul's in its room" : "", brk ? " (soulbreak: parts of it broken, the differential's own test)" : "");
	return ok;
}
