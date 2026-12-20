/* A virus family's recipe (xvirus.h): its types, where its parts go in the
 * core's ROM copy, and what a recipe can say of itself before any ROM is
 * read (each block's ranges whole, its states and calls aimed at code). */
#ifndef CW_XVIRUS_RECIPE_H
#define CW_XVIRUS_RECIPE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "bn6.h"
#include "emu.h"
#include "thumb_reloc.h"

#define XV_TABLES   11   /* BN6's per-family tables (BN6_FAMILY_TABLES) */
#define XV_HOOKS    (XV_TABLES - 3)   /* ... past the state table, struct1 and struct2: per frame, spawn start and end, paralysis, freeze, bubble, flinch, drag */
#define XV_VERSIONS 6    /* a family's versions, its enemy ids one after another */
#define XV_GAME_BN6 (-1) /* XVirusFamily.game: BN6's own ROM (the control); else an XRomId */

/* What a range of a copied block holds that is not code */
enum {
	XV_POOL,    /* literal words: one that points into a copied block is moved with it; one in RAM, I/O or ROM
	               elsewhere must be one of the recipe's words; any other is a number, kept */
	XV_TABLE,   /* a jump table: Thumb pointers into a copied block, each moved, or to a routine of its game's whose twin of BN6's the
	               recipe's words name */
	XV_RAW,     /* bytes as they are (tables of numbers, alignment): no word of them may point into a block */
	XV_ZERO,    /* bytes dead in the copy, zeroed (the family's state table in its game's layout) */
};

typedef struct { uint32_t start, end, at, crc; } XvBlock;   /* [start, end) in its game, copied to `at`; the CRC32 of its bytes there */
typedef struct { uint32_t start, end; int kind; } XvData;   /* [start, end) in its game, within a block */
typedef struct { uint32_t from, to; } XvPair;               /* an address of its game's, and BN6's in its place */
/* a BN6 routine (its Thumb address), or the family's own (its address in its game: in its blocks, or in clone k - 1 where
 * `clone` is k); a hook of its own `entered` past its routine's push {lr} (BN4's init or update, whose own step is a tail
 * of it after the engine's work): run through a shim of its home that pushes lr and calls in, the tail's pop {pc}
 * returning from the shim (xvirus_shim.h) */
typedef struct { uint32_t addr; bool own; uint8_t clone; bool entered, collision; } XvRef;   /* collision passes its +0x54 in r0 */
/* Two instructions of its code (`was`, their halfwords, the first low) made one call to `to`, a stub of its installer's
 * region (XvRegion stubs or stubs2), through a veneer: where BN6 lays the fields they read out otherwise than one
 * instruction can follow (BN4's word of a collision data's +8 to +0xB, BN6's +0xA to +0xD: XC4_COLL_PANEL_WORD) */
typedef struct { uint32_t at, was, to; } XvCallIn;
#define XV_REUSE_COLLISION 1u /* substitute the object's existing +0x54 for the call to allocate a second time */
#define XV_GAIA_ROCK 2u  /* restore the original r4 at the first rock's spawn */
#define XV_DAMAGE_COMPARE 0u  /* a local shim for the guard's load and compare (xvirus_shim_damage) */
typedef struct {                                            /* an immediate changed in its instruction, checked first */
	uint32_t at;
	ThumbForm form;
	uint8_t rd, rn;
	uint16_t was, now;
} XvImm;

/* A sprite of its game's (list, number; LZ77 or not) copied whole,
 * decompressed, to `at` (`room` bytes at most) and listed at BN6's
 * (to_list, to_index) in the grown copy of that list (lists 1, 2, 4 and 5,
 * XV_LISTS): a number that points at BN6's placeholder there
 * (BN6_SPRITE_PLACEHOLDER), one of BN6's own unused or one past its end */
typedef struct { uint8_t list, index, to_list, to_index; uint32_t at, room; } XvSprite;
typedef struct { uint8_t from, to; } XvId;                  /* an id of its game's (an effect) and BN6's in its place */
/* An object type its code spawns through one of its game's spawners (the
 * first, third or fourth kind's), its number in its game left in the code:
 * the second-level dispatch (xvirus_dispatch.h) spawns it as BN6's twin
 * `to`, or, where `to` is XV_TYPE_MOVED, as the kind's dispatch type, which
 * runs its game's routine for `from` copied with the family's code; `of`, where not 0, its number in its game where its
 * code spawns it by `from`, a number of the dispatch's no other game's type takes (BN4's: its spawn's immediate changed,
 * BN5's own numbers in the tables) */
typedef struct { uint8_t kind, from, to, of; } XvType;
#define XV_TYPE_MOVED 0xFF
#define XV_TYPE_SHARED 0xFE   /* moved by a family installed before it: its MOVED entry that family's copy, run for this one too */
#define XV_TYPE_MOVED4 0xFD   /* a third-kind type of a BN4 chip unit's, moved: run by BN4's chips' page of the dispatch (xvirus_dispatch.h)
                                 at BN4's own number `from`, which no other game's number shares */
#define XV_TYPE_SHARED4 0xFC  /* ... moved by a unit installed before it: the page's entry that unit's copy, run for this one too */
/* A word of a block's literal pool that is a number, not an address (a mask, a spawn's words, an enemy id's bound): its
 * game's `was`, BN6's `now` (the same where it is kept), each checked first */
typedef struct { uint32_t at, was, now; } XvNumber;
/* A byte of a block's raw data (a table of ids its code reads: effects, sprites) given BN6's number, checked first */
typedef struct { uint32_t at; uint8_t was, now; } XvByte;
/* A call of its code to look an enemy up by a range of NameIDs (its game's BN5_BY_NAME_RANGE) whose bounds an instruction
 * makes, where BN6's ids are past an immediate's 255: the call aimed at a shim of its home (XV_HOME_SHIMS) that loads
 * BN6's bounds into r1 and r2 and goes on to BN6's routine (xvirus_shim.h) */
typedef struct { uint32_t at; uint16_t lo, hi; } XvRange;
/* A BN4 Navi's call to play a sound whose pool slot is past what its `movs r0` names (the owner's call of 5 November 2026,
 * docs/multirom/bn4.md call 11): the call (its game's BN4_PLAY_SOUND) aimed at a shim of its home that makes r0 the slot
 * and goes on to BN6's (xvirus_shim.h); or a BN4 family's call to its appear queue (BN4_QUEUE_*), `slot` the number of
 * BN6's queue its twin takes in r0 (bn4_twins.QUEUED). `add`: a call several of BN4's sounds reach, by branches that each
 * make r0 one: its shim adds `slot` to r0 instead, each sound's slot BN4's number plus it (xvirus_shim_sound_add). `when`: a
 * call several sounds reach by a byte of a table, one of them past a byte: its shim makes r0 `slot` only where it holds `when`,
 * the others BN6's numbers as the table's copy gives them (xvirus_shim_sound_when); 0 none */
typedef struct { uint32_t at; uint16_t slot; bool add; uint8_t when; } XvSoundCall;
/* A call of its code to spawn an effect (its game's BN4_SPAWN_EFFECT, r4 the id) whose id no immediate names (a byte of
 * the object's own, set as it was spawned): the call aimed at a shim of its home that gives r4 BN6's id (`to`, one of its
 * effects rows': the effect's copy) where it holds one of its game's (`from`) and goes on to BN6's spawn; an id with no pair
 * passes as it is. The generator reads which ids reach the call (the object's spawns' immediates): never a hand list */
#define XV_EFFECT_PAIRS 4
typedef struct { uint32_t at; uint8_t n; uint8_t pairs[XV_EFFECT_PAIRS][2]; } XvEffectCall;   /* (a pair: from, to) */
/* A compare of a held chip's id with a number (cmp rN,#was, then beq or bne) where the chip registry gives that chip an id
 * past an immediate's 255: the two instructions made a call to a shim of its home that compares rN with `now` and goes
 * on where the branch would (lr is on its routine's stack there: the generator checks the routine pushes it) */
typedef struct { uint32_t at; uint8_t reg; uint16_t was, now; } XvCmp;
/* A sound of its game's that BN6 has no song of (by how it sounds): its song copied to `at` (`room` bytes at most: its
 * sequence, voice group and samples, xsong.h's xsong_pack) and listed at BN6's empty song slot `slot` (XV_SONG_SLOT_FIRST
 * on, a BN4 family's XV_BN4_SONG_SLOT_FIRST to XV_BN4_SONG_SLOT_LAST, a late one's a slot of the grown song table), on the
 * music player its own game's entry names */
typedef struct { uint16_t from, slot; uint32_t at, room; uint8_t player; } XvSong;   /* (slot past a byte: a BN4 Navi's pool,
                                                                     * xnavi_bn4_sounds.c, or the grown song table's; player,
                                                                     * where not 0, BN6's music player for it in place of its
                                                                     * game's) */
/* A routine of its code (code alone, no literal load) copied once more to `at` (the same distance from a word boundary),
 * its call to `call` (its game's) aimed at BN6's `to` instead of the recipe's twin, and an immediate otherwise
 * (imm.at 0: none): a status wrapper of its own given for BN6's states BN5 has no twin of (frozen, bubbled) */
typedef struct {
	uint32_t start, end, at;
	uint32_t call, to;
	XvImm imm;
} XvClone;
/* Its struct1 laid out BN6's way where its game lays it out otherwise
 * (BN5 keeps the shadow at +5, where BN6 keeps an element): BN6's record
 * made of its game's palette step and these, its battle sprite the
 * recipe's first, where its game's record names that sprite and these
 * (BN6_TRAITS_*) */
typedef struct {
	bool laid;                 /* false: its game's record as it is (BN6's own) */
	uint8_t mode;              /* its game's own +4 (BN6_TRAITS_MODE): BN6's record takes it where BN6's table has it (under
	                              BN6_TRAITS_MODE_COUNT), else XV_MODE_PAST */
	uint8_t element, weakness; /* BN6's second wheel: BN5's viruses have none */
	bool shadow;
	uint8_t palette;           /* its palette step where its game has no struct1 (BN4: its init's); 0 where its game's record gives it */
	uint8_t flags;             /* BN6's struct2 flags (+3: its collision's float and the ObjectFlags1 BN6's virus init sets by them)
	                              where its game has no struct2 (BN4: its init's own); 0 where its game's record gives them */
} XvTraits;

typedef struct {
	const char *name;          /* for the log */
	int game;                  /* XV_GAME_BN6, or the XRomId of the ROM it comes from */
	int src_ai;                /* its AI index in its game's per-family tables (its records are checked against them) */
	int ai;                    /* its AI index in BN6's grown tables (BN6_FAMILIES to XV_AIS) */
	int first_id;              /* its first enemy id (XV_FIRST_ID on, a fixed place each family: the static model, issue #82);
	                              its versions' follow it */
	uint32_t home;             /* its records in BN6 (XV_HOME_*): the state table, struct1, struct2, held chips, veneers */
	const XvBlock *blocks;
	int nblocks;
	const XvData *data;        /* each block's ranges that are not code; the rest of a block is code */
	int ndata;
	const XvPair *calls;       /* the routines its BLs call outside the blocks: its game's, BN6's in their place */
	int ncalls;
	const XvPair *words;       /* the literal words that name RAM, I/O or ROM outside the blocks, and a jump table's entries out of
	                              them: its game's, BN6's */
	int nwords;
	const XvImm *imms;
	int nimms;
	const XvCallIn *calls_in;   /* (two instructions made a call to a stub, XvCallIn) */
	int ncalls_in;
	const XvRef *states;       /* its state table, BN6's layout: generic states 0-7, its own from 8 */
	int nstates;
	XvRef hooks[XV_HOOKS];     /* its entries of tables 3-10 */
	uint32_t struct1, struct2; /* its records in its game (8 bytes: sprites, element; 36: HP and damage per version) */
	uint16_t names[XV_VERSIONS];   /* its versions' enemy ids in its game: its names' indexes there, and its reward rows' */
	uint32_t held;             /* its viruses' held chips, lists in BN6's ROM (the control's: its own); 0 none */
	int ice;                   /* the size of the ice block it is frozen in (BN6_ICE_SIZES: 0 to XV_ICE_MAX), or XV_ICE_OWN, its
	                              game's own for its AI index there (BN6's for the control); 0 where a recipe says none */
	XvTraits traits;
	const XvSprite *sprites;   /* what it draws, its battle sprite first where `traits` are laid */
	int nsprites;
	const XvId *effects;       /* its game's effects it draws, each given BN6's id past BN6_EFFECT_COUNT (the table grown), its sprite
	                              one of `sprites` */
	int neffects;
	const XvType *types;       /* the object types its code spawns by its game's spawners: moved (its game's routine for the type is
	                              its own code) or BN6's twin, through the second-level dispatch; each spawner its code calls is
	                              aimed at the dispatch's (calls: XV_SPAWN_*) */
	int ntypes;
	const XvNumber *numbers;   /* its pools' words that are numbers (kept, or BN6's) */
	int nnumbers;
	const XvByte *bytes;       /* its raw data's bytes that are ids BN6 numbers otherwise */
	int nbytes;
	const XvClone *clones;     /* its routines copied once more, a call aimed otherwise (its states and hooks may name them) */
	int nclones;
	const XvRange *ranges;     /* its look-ups by a range of NameIDs given BN6's bounds through a shim */
	int nranges;
	const XvCmp *cmps;         /* its compares of a held chip's id with BN6's id past an immediate, through a shim */
	int ncmps;
	const XvSoundCall *sound_calls;   /* its sounds whose slots are past a byte, each played through a shim */
	int nsound_calls;
	const XvEffectCall *effect_calls;   /* its effects whose ids no immediate names, each spawned through a shim */
	int neffect_calls;
	const uint32_t *sides;     /* its calls to its game's direction rule (BN4_DIRECTION, copied with it), each through a shim that
	                              numbers left and right by the object's side, as BN6's rule does (xvirus_shim.h) */
	int nsides;
	const XvSong *songs;       /* its sounds BN6 has none of, copied into BN6's empty song slots */
	int nsongs;
	uint32_t prestep;          /* its game's virus dispatcher's case for its ids, which a port runs before its state each frame
	                              (xvirus_shim.h, its pre-step: the case's address in its game, 0 none) */
	const uint16_t *held_chips; /* its viruses' held chips as BN6's ids, six lists of 16 (0xFFFF ending one), written into its home
	                              (`held` 0); a chip of its game's BN6 has none of left out (the generator's hold-outs) */
	uint32_t present;          /* its game's after-state, one of its blocks (BN4's BN4_VIRUS_PRESENT, which has no pause test), run after
	                              its state 0 and its hook 5 where BN6's own (BN6_VIRUS_PRESENT) skips it for the pause alone (xvirus_shim.h,
	                              a paused present): it animates from its spawn through its appear as in its game; 0 none */
	bool summoned;             /* moved for a Navi's summon alone (BN4's Mettaur, Roll's; the owner's call of 8 November 2026): a
	                              family BN6 has by name, never its net's kin nor a visitor (docs/multirom/bn4.md, Only what is new
	                              visits; src/core/visitor_families.c) */
} XVirusFamily;

#define XV_ICE_OWN (-1)
#define XV_ICE_MAX 2
/* The second-level dispatch's types (xvirus_dispatch.h): a type per kind,
 * dead in BN6 (no spawn names it), whose routine runs the moved routine its
 * object was spawned as, from a side table by the object's slot */
#define XV_T1_DISPATCH 0x5C
#define XV_T3_DISPATCH 0xD2
#define XV_T4_DISPATCH 0x91
#define XV_T3_DISPATCH4 0xD1  /* ... and BN4's chips' page's, the third kind's other dead type (BN6_T3_FREE) */
#define XV_MODE_PAST 0   /* BN6_TRAITS_MODE given a family whose game's mode is past BN6's table: its byte 0, as most of BN6's families' */

/* Where it all goes, at fixed addresses (pointers into them stay good in
 * the states a session saves): the plan's FREE_VIRUS_ROOM and FREE_FAMILIES,
 * to FREE_CHIPS (free_space.h; docs/engine/emulation/). First BN6's own tables,
 * grown once a core (xvirus_grow.h): each holds BN6's entries as the
 * player's ROM has them, the rest its fill, and the one word that names it
 * points here */
#define XV_AT       FREE_VIRUS_ROOM
#define XV_GROWN    XV_AT                  /* BN6's 11 per-family tables grown to XV_AIS words, XV_STEP apart */
#define XV_STEP     0x400u
#define XV_ICE      (XV_AT + 0x2C00u)      /* the ice blocks' sizes (BN6_ICE_SIZES) grown to XV_AIS bytes */
#define XV_PER_AI   (XV_AT + 0x2D00u)      /* the three 35-word tables by AI index grown to XV_AIS words, XV_STEP apart: BN6_AI_HOOKS,
                                              BN6_AI_HOOKS2, BN6_HELD_CHIPS */
#define XV_LIST3    (XV_AT + 0x3900u)      /* sprite list 3 grown to XV_LIST_MAX numbers (the chips' track's, once for every track) */
#define XV_LISTS    (XV_AT + 0x4000u)      /* sprite lists 1, 2, 4 and 5 grown to XV_LIST_MAX numbers, XV_STEP apart */
#define XV_EFFECTS  (XV_AT + 0x5000u)      /* the effects (BN6_EFFECTS) grown to XV_EFFECTS_MAX ids */
#define XV_TYPES    (XV_AT + 0x5400u)      /* the first, third and fourth kinds' types grown to XV_TYPES_MAX, XV_STEP apart */
#define XV_IDS_AT   (XV_AT + 0x6000u)      /* the enemy ids' triples grown to XV_IDS */
#define XV_ROWS     (XV_AT + 0x7000u)      /* the reward rows (BN6_DROP_ROWS) grown to XV_IDS */
#define XV_NAMES    (XV_AT + 0x11000u)     /* the names of ids from XV_FIRST_ID: a text archive of XV_IDS - XV_FIRST_ID entries (BN6_NAME_OF's
                                              third, by a hook) */
#define XV_NAMES_ROOM 0x4000u
/* the second-level dispatch (xvirus_dispatch.h), made with the tables */
#define XV_DISPATCH (XV_AT + 0x15000u)
#define XV_MOVED_TABLES XV_DISPATCH          /* MOVED: a routine (Thumb) by its game's type, 256 words a kind (1, 3, 4), XV_STEP apart */
#define XV_TWIN_TABLES (XV_DISPATCH + 0xC00u) /* TWIN: BN6's twin by its game's type, or XV_TYPE_MOVED: 256 bytes a kind, 0x100 apart */
#define XV_STUBS (XV_DISPATCH + 0xF00u)      /* the dispatch's code, the project's own Thumb: */
#define XV_STUB_NONE (XV_STUBS + 0x000u)     /* ... a MOVED entry no family set: the object freed as it first runs */
#define XV_STUB_DISPATCH (XV_STUBS + 0x010u) /* ... the dispatch types' routines, the first kind's, the third's, the fourth's, */
#define XV_STUB_DISPATCH_STEP 0x20u          /* ... this far apart */
#define XV_SPAWN_1 (XV_STUBS + 0x080u)       /* ... the spawners a moved family's code calls, each its game's type through TWIN to BN6's: the
                                                first kind's, the object run after the one running (BN6's 0x08003320), */
#define XV_SPAWN_1_LAST (XV_STUBS + 0x0C0u)  /* ... the first kind's at the list's end (0x0800333C), */
#define XV_SPAWN_3 (XV_STUBS + 0x100u)       /* ... the third kind's after the one running (0x08003358), */
#define XV_SPAWN_3_LAST (XV_STUBS + 0x140u)  /* ... at the end (0x08003374), */
#define XV_SPAWN_3_FIRST (XV_STUBS + 0x180u) /* ... at the start (0x08003390), */
#define XV_SPAWN_4 (XV_STUBS + 0x1C0u)       /* ... the fourth kind's after the one running (0x080033AC) */
#define XV_SPAWN_STEP 0x40u
#define XV_SPAWNERS 6
#define XV_SUPPORT (XV_STUBS + 0x200u)       /* ... a virus's support chip run with BN5's support family's timing (BN6's family run twice,
                                                its attack ending in its routine's frame: xvirus_dispatch.c), the attack family XV_SUPPORT_FAMILY, */
#define XV_CHIP_WRITER (XV_STUBS + 0x220u)   /* ... the chip writer a moved family's code calls (BN5's 0x0800FE6A): BN6's, its support family
                                                XV_SUPPORT_FAMILY */
#define XV_SUPPORT_FAMILY 0x65               /* BN5's support family 0x15 moved by the shared numbering (0x50 + F: xattack_grow.h's chips' range) */
#define XV_FIGHT_FLAGS (XV_STUBS + 0x240u)   /* ... the battle's flags (BN4's 0x08007A8C) with bit 0 from the fight's second frame on: a moved
                                                Navi's object no state runs gated a frame later, with his first own state (BN6's
                                                engine runs none in the paused opening; docs/multirom/bn4-navis.md, ThunderMan built) */
#define XV_FIGHT_STOP (XV_STUBS + 0x260u)    /* ... the battle's time-stop test (BN4's 0x08007948: the flags' bit 4) also held through the
                                                fight's first frame: a moved Navi's object whose update waits on it begins with his
                                                first own state (docs/multirom/bn4-navis.md, BurnerMan built) */
#define XV_STUBS_END (XV_STUBS + 0x280u)
#define XV_PRESTEP  (XV_DISPATCH + 0x1200u) /* the families' pre-steps by AI index, XV_AIS words (0 none): the hook on BN6's dispatcher
                                              (BN6_VIRUS_NAMEID_CASES) runs one before the family's state each frame (xvirus_shim.h);
                                              past the dispatch's code, sprite list 3 at its old place */
/* then the families' own */
#define XV_HOMES    FREE_FAMILIES          /* the families' homes, XV_HOME_SIZE each, XV_FAMILIES of them */
#define XV_CODE     (XV_AT + 0x38000u)     /* their code, block by block */
#define XV_ART      (XV_AT + 0x50000u)     /* what they draw: their sprites and sounds, to: */
#define XV_ART_END  XV_ARMS
#define XV_LATE_ART     FREE_LATE_FAMILIES /* ... and the late families' (BN4's past its first eight, tools/xrecipe_bn4.py LATE_FROM): their
                                              sprites, the families' art full (its sounds' copies to its end), to: */
#define XV_LATE_ART_END FREE_LATE_FAMILIES_END
#define XV_LATE_CODE     FREE_LATE_CODE    /* ... and their code past the families' (XV_CODE to XV_ART) once that is full, block by
                                              block (tools/xrecipe_bn4.py LATE_CODE), to: */
#define XV_LATE_CODE_END FREE_LATE_CODE_END
#define XV_ARMS     (XV_END - XV_LIST_MAX * BN6_ARM_VIRUS_SIZE)   /* the viruses' arm points' records grown to every number of sprite
                                              list 1 (BN6_ARM_VIRUSES_REF pointed here: BN6's bytes for each number, a family's record
                                              at its battle sprite's), to: */
#define XV_END      FREE_CHIPS
#define XV_AIS      256                    /* AI indexes in the grown tables (AIData +1, a byte) */
#define XV_LIST_MAX 256                    /* a grown sprite list's numbers (struct1's and sprite_load's, a byte) */
#define XV_EFFECTS_MAX 256                 /* effect ids (an effect object's +4, a byte) */
#define XV_TYPES_MAX 256                   /* a kind's types (an object's +1, a byte) */
#define XV_FIRST_ID 0x200                  /* the families' enemy ids: from here, six one after another a family, */
#define XV_IDS      0x400                  /* ... to here (the battle's own read of an id takes 12 bits, its preload's patched to as many) */
#define XV_FAMILIES 64                     /* the families' homes */
#define XV_SONG_SLOTS 3                    /* BN6's empty song slots the families' sounds take, the last three (issue #82's shared
                                              allocations: one slot a BN5 sound whatever track copies it; the other tracks'
                                              below them, xsong.c's per-run themes in 0x26-0x33, BN4's families' in 0x34-0x3F): */
#define XV_SONG_SLOT_FIRST (BN6_SONGS_EMPTY_LAST - XV_SONG_SLOTS + 1)
#define XV_BN4_SONG_SLOT_FIRST 0x34       /* BN4's families' sounds' slots (xsong.c's XSOUNDS, one a sound): the per-run themes' top */
#define XV_BN4_SONG_SLOT_LAST  0x3F       /* ... to (src/audio/xsong.c's SLOT_LAST below them) */
/* BN4's late families' sounds' slots (the families past the first eight, tools/xrecipe_bn4.py LATE_SOUND_SLOTS): a range of
 * BN6's grown song table (song_table.h; docs/rom/sound.md, The song table grown), one slot a sound, so any two late families
 * share a battle (the encounter groups' call 3, 11 November 2026, over the per-battle pool of docs/multirom/bn4.md's call
 * 13); a sound a BN4 chip's unit has a slot for plays there, below this range */
#define XV_BN4_GROWN_SLOT_FIRST 0x380
#define XV_BN4_GROWN_SLOT_LAST  0x3FF
/* The pool of BN6's empty song slots BN4's Navis' sounds share by battle (the owner's call 11, docs/multirom/bn4.md): a
 * BN4 Navi's k-th sound at the k-th slot, the five a movs or a byte names first; pointed at the battle's BN4 Navi's songs
 * before each frame (xnavi_bn4_sounds.h) */
#define XV_BN4_POOL_SLOTS 16
extern const uint16_t xv_bn4_pool[XV_BN4_POOL_SLOTS];
/* Whether `slot` is one of the pool's */
bool xv_bn4_pool_slot(int slot);

/* A family's records in BN6, from its home */
#define XV_HOME_STATES  0x000   /* its state table, 16 entries at most */
#define XV_HOME_STRUCT1 0x040
#define XV_HOME_STRUCT2 0x048
#define XV_HOME_HELD    0x070   /* six empty held-chip lists (0x20 bytes each, 0xFFFF), where it holds none */
#define XV_HOME_SHIMS   0x130   /* its shims, the project's own Thumb (xvirus_shim.h): its pre-step, its NameID ranges, its chip compares */
#define XV_HOME_VENEERS 0x200   /* its veneers, to the end of its home */
#define XV_HOME_SIZE    0x800
#define XV_STATES_MAX   16

#define XV_LISTS_GROWN 5   /* the sprite lists grown: 1, 2, 4 and 5 (XV_LISTS), 3 (XV_LIST3) */
/* A sprite list's place among the grown (0 to XV_LISTS_GROWN - 1), -1 for
 * one that is not grown. */
int xvirus_list_slot(int list);
/* Where a grown sprite list's entry `index` is in the core's copy (XV_LISTS
 * by its slot, list 3's XV_LIST3), 0 for a list that is not grown. */
uint32_t xvirus_list_entry(int list, uint32_t index);
/* The CRC32 (zlib's) of bytes: a recipe's check on the ranges it copies. */
uint32_t xvirus_crc32(const uint8_t *p, uint32_t n);
/* Whether the recipe holds together (AI index, ids, home, its blocks, their
 * data, states, hooks, calls and immediates); where not, why, into `why`. */
bool xvirus_recipe_ok(const XVirusFamily *f, char *why, size_t n);
/* the most bytes its code's shims take in its home from XV_HOME_SHIMS (xvirus.c's, each a multiple of 4) */
uint32_t xvirus_shims_room(const XVirusFamily *f);
/* Where a recipe's code and art may go: the families' (XV_CODE to XV_ART,
 * XV_ART to XV_END), or another installer's region (a chip's code,
 * xchips_code.h), and the stubs of its own its calls may go to besides
 * BN6's routines (stubs to stubs_end; the families' none) */
typedef struct {
	uint32_t code, code_end, art, art_end, stubs, stubs_end;
	bool screen;   /* code of a screen's, no battle object's: its r5 a state of its own, whose +1 no object type */
	uint32_t art2, art2_end;   /* a second room its sprites may go to besides art to art_end (the families': the late ones'; 0 none) */
	uint32_t code2, code2_end; /* ... and its code besides code to code_end (the families': the late ones'; 0 none) */
	uint32_t rows, rows_end;   /* places that name a row of a room filled on demand (BN4's chips' art's, xchips_bn4_art.h; 0 none): a
	                              sprite's `at` there is its row's own, and the rows' rooms lie over each other */
	uint32_t stubs2, stubs2_end; /* ... and a second span of stubs its calls may go to (BN4's chips' own routines, xchips_bn4.h
	                              XC4_FIRST_ACTOR; 0 none) */
} XvRegion;
extern const XvRegion xvirus_family_region;
bool xvirus_region_stub(const XvRegion *r, uint32_t to);
bool xvirus_chip_call(const XVirusFamily *f, const XvPair *c);
/* Whether a recipe of code alone holds together (no states, records or held
 * chips: a chip's moved code, xchips_code.h), its blocks, clones and sprites
 * within `r`; where not, why. */
bool xvirus_code_ok(const XVirusFamily *f, const XvRegion *r, char *why, size_t n);
/* The block an address of the family's game lies in (NULL: none), the data
 * range (NULL: code, or outside the blocks), and whether it is code. */
const XvBlock *xvirus_block_of(const XVirusFamily *f, uint32_t a);
const XvData *xvirus_data_at(const XVirusFamily *f, uint32_t a);
bool xvirus_is_code(const XVirusFamily *f, uint32_t a);
/* xvirus_is_code for an address of [from, to), from marks made once for
 * the range (the last range asked kept): the code walk asks it of every
 * halfword of a block, and each ask scanned every block and data range
 * (0.13 billion instructions of a start with BN5 and BN4;
 * docs/devtools/profiling.md). */
bool xvirus_is_code_in(const XVirusFamily *f, uint32_t from, uint32_t to, uint32_t a);
/* Whether `a` (Thumb) is a routine of BN6's types copied for BN4's
 * families, at its copy (xvirus_bn4_copy.h, installed before them): a
 * family's call may go there */
bool xvirus_bn4_copy_routine(uint32_t a);

#endif
