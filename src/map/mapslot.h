/* A game map taken over by a generated layer: its NPC list, map scripts,
 * object spawns and Mystery Data point at the engine's own data. */
#ifndef CW_MAPSLOT_H
#define CW_MAPSLOT_H

#include <stdbool.h>
#include <stdint.h>

#define MAPSLOT_SPRITES 12
#define MAPSLOT_SPRITE_BYTES 0x8800

/* NPC scripts the layer runs (bus addresses of script bytecode), up to 32. */
typedef struct {
	uint32_t script[32];
	int n;
	/* compressed sprites the NPCs and objects use (list byte offset, index),
	 * loaded with the map: the game takes 12 and 0x8800 bytes decompressed */
	uint8_t sprite_cat[MAPSLOT_SPRITES], sprite_idx[MAPSLOT_SPRITES];
	int nsprites;
	uint32_t sprite_bytes;
	/* the map's object spawns (20-byte records ending 0xFF, bus address), or 0 */
	uint32_t objects;
} NpcList;

/* One Mystery Data: flag 0x1400 + index, its color, where, and what it
 * holds (the game's 8-byte content record). */
typedef struct {
	int x, y, z;
	int type;
	uint8_t content[8];
} MysteryData;

#define MD_KIND_ZENNY  3   /* (a content's first byte, where it holds zenny) */
#define MD_KIND_PROGRAM 9  /* ... a NaviCust program: its value the program's key item (BN6_PROGRAM_ITEMS + program * 4), its colour where a chip's code is */

#define MYSTERY_BLUE   1
#define MYSTERY_PURPLE 3   /* locked: the game's text asks for an Unlocker (item 0x85) and takes it */
#define MYSTERY_GREEN  5
#define MYSTERY_RED    2   /* our own talk, using a crystal with its own palette */

enum { MD_GREEN_COUNT, MD_BLUE_COUNT, MD_PURPLE_COUNT, MD_RED_COUNT, MD_COLOURS };
static inline int mystery_index(int type) {
	return type == MYSTERY_GREEN ? MD_GREEN_COUNT : type == MYSTERY_BLUE ? MD_BLUE_COUNT :
		type == MYSTERY_RED ? MD_RED_COUNT : MD_PURPLE_COUNT;
}

/* Where Mystery Data `i` of the last net map installed keeps its content:
 * eight 8-byte copies in the ROM copy, the picks' (0 none). The director
 * changes what one holds there (an HPMemory's stand-in at BN6's cap,
 * director_hp_cap.c). */
uint32_t mapslot_md_content(int i);

/* Clears map (group, number) of the original's NPCs, scripts, objects and
 * Mystery Data, clears its bridge priorities for a generated layer,
 * and installs the layer's (or the town's, in the real world;
 * with `md` NULL a net map of the run's own, as Lan's HP, with none, the
 * layers' lists left as they are). */
bool mapslot_install(int group, int number, const NpcList *npcs, const MysteryData *md, int nmd);
/* The map's own scripts, which mapslot_install leaves it none of: `enter`
 * run each time BN6 enters the map (from a warp, back from a battle and at
 * a CONTINUE), `each` every frame on it; map script bytes with their end
 * (bn6f map_script.inc), NULL for none. False where no room is left. */
bool mapslot_scripts(int group, int number, const uint8_t *enter, int enter_len, const uint8_t *each, int each_len);
/* The object spawns map (group, number) has now (BN6's own until a layer or
 * the town takes it over), for NpcList.objects. */
uint32_t mapslot_objects(int group, int number);

/* Where the layer's exit pad (warp 1) leads: world (x, y) of map (group,
 * number), facing `facing`. */
void mapslot_exit_to(int group, int number, int x, int y, int facing);
/* Warp entry `entry` (2-15, its pads' trigger value) of the layer's map: a
 * teleport within map (group, number) to world (x, y), as BN6's gem pads
 * warp (departure 12, the camera scrolling along: issue #44). */
void mapslot_teleport(int entry, int group, int number, int x, int y, int facing);

/* The map's theme: every chapter's map music list plays `song` there. The
 * lists hold one real-world map (the town) and one internet map (the
 * layer) at a time, and home's maps beside them (mapslot_music_home: k 0
 * Lan's HP, 1 his house, 2 his room, 3 AsterLand, 4-7 the Cyber
 * Academy's, 8 the Virus Den, 9 the NetCafe, 10 its washroom). */
#define MAPSLOT_HOME_MAPS 11
bool mapslot_music(int group, int number, int song);
/* The weather of the real world's map at `group`/`number`, set after
 * mapslot_install: in a December run Central Town's (0x01, 0x00) on-enter
 * script arms BN6's own snow each time the map is entered
 * (docs/game/seasons/december.md); elsewhere none, as install left it.
 * False where the script could not be written. */
bool mapslot_weather(int group, int number);
bool mapslot_music_home(int k, int group, int number, int song);
void mapslot_music_forget_town(void);

/* Jacking in from real-world map (group, number) at trigger 0x40 takes
 * MegaMan to world (x, y) of (to_group, to_number), with the game's own
 * jack-in (one of its 20-byte destinations is taken over). */
bool mapslot_jack_in(int group, int number, int to_group, int to_number, int x, int y, int facing);

/* A map's own warp list, every entry leading back to world (x, y) of it,
 * so no trigger left in it takes Lan anywhere else (the town's, home's);
 * its bus address returned (0: none), for mapslot_warp to point an entry
 * (1-16, its triggers' value) elsewhere: world (x, y) of map (group,
 * number), BN6's net link departure (8). */
uint32_t mapslot_own_warps(int group, int number, int x, int y, int facing);
/* The warp list map (group, number) has now (BN6's own until taken over). */
uint32_t mapslot_warps(int group, int number);
/* Entry `entry` of `list` made a copy of entry `from_entry` of list `from`
 * (one of BN6's own doors, its departure and all). */
void mapslot_copy_warp(uint32_t list, int entry, uint32_t from, int from_entry);
void mapslot_warp(uint32_t list, int entry, int group, int number, int x, int y, int facing);
/* BN6's jack-in destination `index` (bn6f byte_80984C8): its map and
 * world (x, y); false for none, or the one the town rewrites. */
bool mapslot_jack_record(int index, int *group, int *number, int *x, int *y);
/* ... any of the 43 as the game has it, and the way it faces MegaMan
 * (0-7, UP first; the arrivals study, docs/world/level-design/). */
bool mapslot_jack_original(int index, int *group, int *number, int *x, int *y, int *facing);

/* What the map's checks say (section-3 triggers 0xF0 + n, answered by A):
 * script[n] of `archive` (a text archive's bytes; 0xFF none). The archive
 * becomes the map's own, which the game decompresses when it enters. */
bool mapslot_checks(int group, int number, const uint8_t script[16], const uint8_t *archive, int len);

/* Allocation from the town's own space (on) or the layers' (off): the
 * layers' halves are reused while the town still runs. Lan's HP has a space
 * of its own as well, Lan's house and room another, home's other places a
 * third, and SciLab's hall one while it stands (hall_map.h). */
void mapslot_town(bool on);
void mapslot_cafe(bool on);
void mapslot_hall(bool on);
void mapslot_hp(bool on);
void mapslot_house(bool on);
void mapslot_camp(bool on);
/* ... and home's other places, each a part of its own (`part` 1
 * AsterLand, 2 the Cyber Academy; 0 the layers' again), begun afresh as it
 * is switched on */
#define MAPSLOT_INDOOR_PARTS 2
void mapslot_indoors(int part);

/* Space in the free ROM for NPC scripts; returns the bus address. A reset
 * starts the next layer in the other half of the space. */
uint32_t mapslot_alloc(const void *bytes, int len);
void mapslot_reset(void);

/* The first Mystery Data flag (index 0). */
#define MAPSLOT_MD_FLAG 0x1400

#endif
