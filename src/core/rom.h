/* The player's own ROM: discovery, verification and data access.
 * Nothing from the ROM is shipped; everything is read from it at runtime. */
#ifndef ROM_H
#define ROM_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define ROM_SIZE 0x800000

typedef enum { ROM_BN6_GREGAR_US } RomVersion;

#define NET_AREAS 19   /* one per BIOME_* */
#define NET_MORE_MAPS 3
#define SIDES_BEHIND_FRONT 0x80   /* NetAreaDef.sides: second-layer pieces behind a floor (sides_learn_behind, src/map/sides.h) */

/* RomLayout.net_area.apart: what of a layer's floor is drawn apart from the
 * rest, each piece whole, as the originals never set it flush with other
 * floor: the pads, or the platforms (all but the walkways; src/map/tilemap.c). */
enum { NET_APART_NONE, NET_APART_PADS, NET_APART_PLATFORMS };

/* NetAreaDef.xlooks: what of another game's map objects its area's layers
 * stand in BN6's place (src/layer/xnavi.c, docs/multirom/): its Security
 * Cube for the security cubes, its wall of dark flames for the pillar of
 * flames, a dark hole past the rim of the layer's best room (the
 * landmark's place). */
enum { XLOOK_CUBE = 1, XLOOK_DARK_WALL = 2, XLOOK_DARK_HOLE = 4 };

/* NetAreaDef.sides bit 8: its pieces behind a floor stand in rows along a
 * whole walkway run, a run in five, and a third of those runs are lined in
 * front too, its side pieces set there alone (BN4's Undernet's horns;
 * docs/world/level-design/side-pieces.md, Rows along a catwalk). */
#define SIDES_RUNS 0x100

/* NetAreaDef.sides bit 9: what its maps set on their second layer round a
 * raised floor, standing in the void in front of its side faces and beside
 * its corners, set round its layers' platforms at any height (CopyBot
 * Comp's tall dark crystal spikes; ring_learn, src/map/sides.h;
 * docs/world/level-design/side-pieces.md, What stands round a plateau). */
#define SIDES_STANDS 0x200

/* The original area a net biome borrows (docs/rom/): BN6's, or
 * another Battle Network game's (docs/multirom/). */
typedef struct {
	uint8_t group, number;   /* map whose floor panels are learned */
	uint32_t styles;         /* hue buckets (bit 0-11, 12 grey) of the panels to learn, or TILES_BY_SHAPE (0x8000); TILES_NO_PAD_LOOK (0x4000): not its pads' look; TILES_MORE_COLOURS (0x2000): its other maps' tiles in colours its own map's floors never show too; TILES_RIMMED (0x10000): its platforms' edges are rims; TILES_INNER_WALLS (0x20000): walls inside its floors ring no holes; TILES_MORE_PADS (0x40000): its pads in its other maps' pads' look alone; TILES_ARENA_FLOOR (0x100000): its guardian's arena in its platforms' floor; TILES_NO_SCENERY (0x200000): no free-standing pieces beside its floor; TILES_WALK_NARROW (0x400000): its walkways' hue in 2 x 2 blocks is platform floor; TILES_GAPS_APART (0x4000000): a gap its picks paint as floor drawn as its two floors apart; TILES_ARENA_DRAWN (0x800000): its arena drawn in platform floor, laid out as walkway; TILES_ONE_WIDE (0x1000000): no floor two panels wide but its pads, every room drawn as one, the way kept one wide; TILES_UNDER (0x10000000): platform floor under what crosses over it is floor; TILES_WHOLE (0x20000000): its maps' panels laid whole; TILES_OUTER_FLOOR (0x40000000): only what one ring of its walls rings is its floor; TILES_PADS_ALONE (0x80000000): its own map lends its pads alone (src/map/tiles.h) */
	uint16_t walk_styles;    /* hue buckets of its walkways, drawn on 1-wide paths (0: none) */
	bool bg_in_map;          /* the background is drawn in the map's own tiles: other styles count as empty */
	uint8_t song;            /* the area's theme (MP2K song) */
	uint8_t battles, first, nmaps;   /* the maps whose random battles the area fights */
	uint8_t more[NET_MORE_MAPS][2];  /* more maps (group, number) in the same tiles and colours to learn from */
	uint8_t pad_rooms;       /* platforms of up to this many panels drawn as pads, the guardian's arena too (the Aquarium's glass pads; 0: none) */
	uint8_t apart;           /* NET_APART_*: floor its originals never set flush with the rest, drawn whole where a walkway meets it */
	uint16_t skip_styles;    /* hue buckets of floor in `styles` whose tiles are not learned: another surface in the same colours; SKIP_ANY_PIXEL, SKIP_PALE (src/map/tiles.h) */
	uint16_t joint_hues;     /* hue buckets of its walkways' joints, a walkway panel whose top shows them: their tiles in a look of their own, drawn at a generated walkway's ends, turns and crossings (the Undernet's yellow gems; src/map/tiles.c, netmap.c) */
	int16_t counter[4];      /* the Net Dealer's counter: its map (group, number; 0: none) and a world point inside its wall ring, the counter facing world +Y there (docs/world/level-design/props.md) */
	uint16_t looks;          /* the map objects its layers are furnished with, bit per LOOK_* (net.h), as its own maps have them */
	uint16_t emblem;         /* the colour (BGR555) of the emblem its maps draw in their floors, shown nowhere else (0: none; docs/world/level-design/props.md) */
	uint16_t pad_hues;       /* its pads are cut whole from its maps' own, the first whose middle has one of these hue buckets (props_learn_pad): Central's and Seaside's framed pads; 0 none */
	uint8_t rebank[2];       /* first-layer tiles in palette bank rebank[0] drawn in bank rebank[1] where its maps use the same tile in that bank too: one shade of floor (the Graveyard's pale platforms, bank 2, among its dark slabs, bank 1); { 0, 0 } none */
	uint8_t host;            /* its layers take over map (group, host - 1) of the same tiles, where the learned one draws sprites behind the second tile layer (0: the learned map; docs/rom/) */
	uint8_t arrow_maps[2][2];   /* more maps (group, number) in the same tiles whose arrow panels it learns, beside its own and `more` (issue #43; 0: none) */
	uint32_t recolour;       /* its maps' tiles in one palette bank read as another's, before anything is learned: pairs of nibbles (from, then to), the lowest first (area_src_load_as; 0: none) */
	/* (another game's area) */
	int8_t xrom;             /* the game its maps are in: 0 BN6, 1 + XRomId another's */
	uint8_t over[2];         /* the BN6 map its layers take over (group, number) */
	uint8_t like;            /* the BN6 area (BIOME_*) whose layouts and furnishings its layers take */
	const char *name, *short_name, *motto;   /* what a run calls it: in full, in nine letters, on its act's card */
	uint8_t xsong;           /* its theme in its own game's song table (0: `song`, BN6's) */
	uint8_t xnavi;           /* its bystanders' Navi, a list-6 sprite and mugshot of its own game (0: BN6's) */
	uint8_t xnavi2;          /* ... and another they take turns with (0: none) */
	uint8_t xlooks;          /* its own map objects in BN6's place, XLOOK_* */
	uint8_t xbg;             /* its battles' background in its own game's tables (0: the BN6 area's) */
	bool held;               /* (another game's) kept out of runs, its look still rough; --net-biome xN draws it (docs/multirom/) */
	uint8_t xbattles[3][2];  /* (another game's) per layer of an act, the map (group, number) whose battle records its random battles take,
	                          * fought in BN6's engine (xbattles.h); group 0: its layers fight BN6's battles */
	uint8_t xguard[2];       /* (another game's) the Navis of its game who may guard its acts, as its own net maps set them: BN5's by
	                          * their ids table's AI index (docs/game/bosses/bn5-navis.md), BN4's by their V1 enemy id
	                          * (docs/game/bosses/bn4-navis.md; xguardian_named); 0 none: BN6's guardians */
	uint8_t leads;           /* its other maps (`more`, bit k its k-th) that may lead a layer's look in its own map's place, by the layer's seed: those that as the lead drew its layers no worse (docs/world/level-design/lead-map.md) */
	uint8_t lay;             /* how its maps' panels are laid, where its layers measured better so (LAY_*, src/map/tiles.h): 16 whole (as TILES_WHOLE), 1 an end's panels lend no other panel art, 2 a straight run from one plain panel, 4 beside a whole panel its map's own tiles, 8 a panel taken up laid again, 64 its pads' panels alone whole (docs/devtools/tile-test.md, Each area's laying); 32 a room's rim takes no piece of a walkway's panel (LAY_RIM_OWN); 128 its rooms in front of the walkways beside them (LAY_ROOMS_OVER) */
	uint16_t sides;           /* bit 0: its maps' side pieces are set on its layers (src/map/sides.h): CopyBot Comp's claws, the Undernets' flames; bit 1: what stands under its raised floors under its layers' pads (the Aquarium's pillars); bit 2: what stands behind its floors' upper edges (BN4's Undernet's rows of horns, CopyBot Comp's crystal spikes); bit 3, with bit 0: its side pieces under a floor's lower edge too, and each only over the first layer's tiles it stood over (the Nest's crystals); bit 4: what stands in a walled hole in its floors, its layers' landmark (BN5's End Area's pagoda); bit 5: what stands behind its raised floors on both tile layers (the Aquarium's tanks); bit 6: what grows on its floors' edges in their own tiles (the Judge Tree's tufts on its rims, planters at its walls' feet); bit 7 (SIDES_BEHIND_FRONT): what its maps set on their second layer behind a floor's upper edge, touching none of its top, at every floor height (the Undernet's fire bowls along a walkway and by its exits); bit 8 (SIDES_RUNS): what stands behind its floors stands in rows along whole walkway runs, some lined in front too, its side pieces on those runs alone (BN4's Undernet's horns); bit 9 (SIDES_STANDS): what stands round its raised floors on the second layer, set round its layers' platforms (CopyBot Comp's tall spikes); bits 10-15 free */
	uint8_t side_maps[2][2]; /* more maps (group, number) in the same tiles whose side pieces it takes too, beside its own and `more` (0: none): the Undernet's four maps share one tile set, byte for byte */
	uint8_t narrows;         /* (another game's) the one-wide walkways its layers' way may cross, where its own maps' way across crosses fewer than the BN6 area it is laid out as lets it (`--atlas nav`; net_way.c's narrow_cap; 0: that area's) */
	uint8_t scenery_reach;   /* the pixels under its floor's lower edges that are the floor's own (its faces), where its scenery stands closer than most (decor.c; 0: 44): Robot Control's figures and wires a face's depth below its walkways */
	bool split_floors;       /* its own map's ground and raised floor occupy separate tile planes */
	bool glass_edges;        /* its raised catwalks may supply a front tile without the floor behind it */
	bool robot_scenery;     /* Robot Control Comp's rows of figures and springs below its white platforms */
	bool pad_arcs;          /* a white arc on each side where the pad meets a path */
	bool plate_layout;       /* use the lead map's square platforms and lengths of their links in the layout */
} NetAreaDef;

/* Addresses of the data the engine reads (ROM offsets, not bus addresses). */
typedef struct {
	const char *name;
	const char *sha1;
	const char *code;   /* the cartridge header's game code at 0xAC: checked before a whole file is read */
	uint32_t sprite_lists;    /* SpritePointersList: 10 category tables */
	uint32_t chip_data;       /* 0x2C-byte chip records */
	uint32_t chip_names[2];   /* text archives: ids 0-255, 256+ */
	uint32_t chip_descs[2];   /* ... and their descriptions, three short lines each */
	uint32_t enemy_ids;       /* (version, actor type, ai) triples */
	uint32_t enemy_stats;     /* per actor type, per ai: 6-byte records per version (HP, damage) */
	uint32_t enemy_traits;    /* per actor type, per ai: an 8-byte record (sprites, second-wheel element and weakness) */
	uint32_t encounters;      /* random battles: 4 story stages x (real world, internet) -> group -> map -> BattleSettings */
	uint32_t navicust_programs; /* NaviCust program records: 16 bytes per colour variant (docs/rom/) */
	uint32_t navicust_codes;  /* NaviCust compression codes: ten buttons a program (docs/rom/) */
	uint32_t program_advances; /* the Program Advances: their results and the chips that make them (docs/rom/) */
	uint32_t battle_gem_rewards; /* the in-battle Mystery Data's rewards: 8 tiers of 8 u16 (docs/rom/) */
	uint32_t chip_icon_pal;   /* the chips' icons' palette (their tiles: each record's BN6_CHIP_ICON_PTR) */
	uint32_t element_icons;   /* 16x16 element icons, 2x2 tiles each, by a record's BN6_CHIP_ELEMENT */
	uint32_t element_icon_pal; /* ... their palette */
	uint32_t enemy_names[2];  /* text archives: the viruses' names by BN6_T1_NAME_ID, the Navis' past 0xFF */
	uint32_t navicust_names;  /* text archive: the NaviCust programs' names, entry n program n (the text command FA 00 n 05's) */
	uint32_t item_names;      /* text archive: the key items' names by their id (the text command FA's first) */
	struct {                  /* the title screen (docs/rom/) */
		uint32_t bg_tiles;       /* LZ77: 8bpp tiles as loaded to 0x06000000 */
		uint32_t bg_map;         /* 32x20 map entries */
		uint32_t bg_pal;         /* banks 0-13: the logo in 0-4 */
		uint32_t text_tiles;     /* LZ77: PRESS START, NEW GAME, CONTINUE (OBJ tile 1 first) */
		uint32_t text_pal, menu_pal;
		uint32_t copy_tiles;     /* LZ77: the copyright line, 8 OBJs of 32x32 */
		uint32_t copy_pal;
		uint32_t arrow, arrow_pal; /* menu cursor: 3 frames of 16x16 */
	} title;
	NetAreaDef net_area[NET_AREAS];   /* the original area each net biome borrows */
	uint32_t song_table;       /* MP2K songs: (header, player, player) */
	uint32_t battle_bgs;       /* BGAnimData per battle background 0x00-0x15 (docs/rom/) */
	uint32_t battle_bg_anims;  /* their tile and palette animation scripts */
	uint32_t battle_bg_scroll; /* their scroll callbacks, 16 bytes each */
	uint32_t battle_bg_refs[3];   /* the loader's literals naming those three tables: BGAnimData, animations, scroll */
	uint32_t map_enters;       /* the internet map groups' EnterMapGroup routines, one a group from 0x80 (docs/rom/) */
	uint32_t map_anims;        /* ... and their LoadGFXAnims routines: through both, a net map's backdrop and animation tables */
} RomLayout;

typedef struct {
	uint8_t *data;
	RomVersion version;
	const RomLayout *layout;
	char path[1024];
} Rom;

extern Rom R;

/* Other Battle Network games whose data a layer can take beside BN6's
 * (docs/multirom/): found by their contents where the BN6 ROM is, read
 * and never run. Each is optional: BN6 alone is the whole game
 * (docs/multirom/; BN4 Red Sun's, docs/multirom/bn4.md). */
/* One slot per game, shared by both US BN4 editions. The Red Sun name
 * remains the address space of the generated recipes. */
typedef enum { XROM_BN5_COLONEL_US, XROM_BN4_RED_SUN_US, XROM_COUNT } XRomId;
typedef struct {
	const char *name, *sha1, *code;
	uint32_t map_table_rw, map_table;       /* MapBGDescriptor lists per map group, as BN6's (docs/rom/) */
	uint32_t coord_table_rw, coord_table;   /* coordinate data lists per map group */
	int rw_groups, net_groups;              /* the tables' entries: real-world groups from 0x00, internet ones from 0x80 */
	const NetAreaDef *areas;                /* the net areas it lends a run */
	int nareas;
	uint32_t song_table;                    /* MP2K songs: (header, player, player), as BN6's */
	uint32_t sprite_lists;                  /* the ten sprite lists, as BN6's */
	uint8_t battle_songs[2];                /* the songs its random battles and its bosses' name in their BattleSettings */
	uint32_t battle_bgs, battle_bg_anims, battle_bg_scroll;   /* its battle backgrounds' tables, as BN6's */
	uint32_t map_enters, map_anims;         /* its internet map groups' EnterMapGroup and LoadGFXAnims routines, as BN6's */
	const char *tag;                        /* its short name for the player ("BN5"): the title and the jack-in setup say it was found */
	uint8_t face;                           /* the mugshot (sprite list 8) on its cartridge in the launcher (docs/rom/) */
	uint8_t prelude_song;                   /* the song its scenes play before a boss's fight: a guardian's prelude on its areas (docs/multirom/) */
	bool research;                          /* read only when a dev tool asks (xrom_research): it lends a run nothing yet, its areas
	                                         * shown only as a dev tool reviews them (xarea_review); none is so today */
	uint8_t bg_words;                       /* its backgrounds' records (BGAnimData), in words: 0 BN6's 7; BN4's 9, a buffer after its tiles
	                                         * and after its map (src/gfx/xbackdrop.c) */
	bool kit_keys_played;                   /* a song's drum kits copied for the keys its tracks play alone (src/audio/xsong.c):
	                                           BN4's one kit holds other data under keys 0-35; BN5's are copied whole as they
	                                           always were, a saved state's music player pointing into the copies */
	const char *file;                       /* its copy's name where a phone or the browser keeps one ("bn5c.gba") */
	uint8_t win_songs[2];                   /* its battles' win songs, the numbers BN6's win picks between (its Victory, its Fanfare: the
	                                           same numbers and the same pick, docs/multirom/music.md); a battle won on its areas plays its
	                                           own (src/director/win_song.c); 0 none */
} XRomLayout;
typedef struct {
	uint8_t *data;
	const XRomLayout *layout;
	char path[1024];   /* the file it was read from */
} XRom;
extern XRom XR[XROM_COUNT];
/* The extra ROMs a system reads beside BN6's at most: each of them, on
 * every system. Until 0.24.0 a New 3DS read one, for its heap's sake;
 * since the learned maps shrank it holds both with room to spare
 * (docs/engine/emulation/3ds-memory.md, A third ROM). What a game can do
 * online goes by it: a NetPass is full with every game its system can
 * read (docs/online/netpass.md, A system with room for one game), a rule
 * the wire keeps for those older games. */
#define XROMS_MOST XROM_COUNT
/* ... as this game goes by it: XROMS_MOST, or what --dev xroms=N and the
 * tests set (a host build acting as a system of one extra ROM, as a New
 * 3DS on 0.24.0 or older is) */
extern int xroms_most;
/* --dev's options (main.c, beside devtools_parse, as analytics_dev takes
 * its own): xroms=N among them sets it */
void xroms_dev(const char *spec);
/* ... fewer than there are: a system that cannot read every game at once */
static inline bool xroms_short(void) { return xroms_most < XROM_COUNT; }
/* Reads the extra ROMs in dir (any *.gba of theirs); how many are read now. */
int xrom_find(const char *dir);
/* True until every extra game offered has been read. */
bool xrom_missing(void);
/* ... the one in `path`, where it is one of them, unchanged, and not read
 * yet: true once it is read */
bool xrom_load(const char *path);
/* The extra ROM a cartridge header's game code (4 characters) names, -1 for none */
int xrom_of_code(const char *code);
/* The exact edition (and digest) of a four-byte game code, NULL if unknown. */
const XRomLayout *xrom_edition(const char *code);
bool xrom_blue_moon(void);
bool xrom_double_team(void);
/* Which of the two text banks holds this edition's upper chip names. */
uint32_t xrom_bn5_archive(uint32_t archive);
/* Double Team DS uses Gregar for effects. Link cores also use its rows for music. */
bool xrom_ds_effect(int song);
int xrom_ds_song(int song);
/* ... in the folder BN6's ROM was found in. */
int xrom_find_beside(void);
/* Set by a dev tool (the atlas, the differential's guest, --dev
 * showbn4): the extra ROMs read for research alone (XRomLayout.research)
 * are read too, where they lie. */
extern bool xrom_research;
/* Whether extra ROM `xrom` is offered to the player: looked for, read,
 * asked for and named everywhere a player brings ROMs (the ROMs screen,
 * the phones' pickers, the browser, the 3DS, the title, the second
 * screen). Each is, but one read for research alone (XRomLayout.research)
 * only where a dev tool asks; clearing its layout's `research` offers it
 * to players (docs/multirom/how-it-is-built.md, Platforms). */
bool xrom_offered(int xrom);
/* Extra ROM `xrom`'s layout, read or not (its name, SHA-1, game code,
 * tag, face and copy's name); NULL past the last */
const XRomLayout *xrom_layout(int xrom);
/* The net areas: BN6's (0 to NET_AREAS - 1), then the other games' (from
 * NET_AREAS, in XRomId order, XAREAS_MAX at most); NULL for one whose
 * game's ROM is not read, or whose game is read for research and which no
 * dev tool reviews (xarea_review); an area of a game read is there, and
 * one NetAreaDef.held kept out of runs by run_dress alone. */
#define XAREAS_MAX 24
const NetAreaDef *net_area_def(int area);
/* A dev tool's look at another game's area (--net-biome xN) or at all of
 * them (XAREA_ALL: the atlas): the extra ROMs read for research alone are
 * read then too (xrom_research), and their areas are shown to it
 * (net_area_def). Everything else meets none of a research game's areas:
 * a run, and a dev tool that reads such a ROM for something else, go on
 * as if its areas were not there, no song, backdrop or bystander of
 * theirs copied in. */
#define XAREA_ALL (-2)
void xarea_review(int area);

/* Looks for a supported ROM in dir (any *.gba). On failure, msg explains why. */
bool rom_find(const char *dir, char *msg, size_t msglen);
/* A handheld's folders in order. BN6 and each extra may be in different ones. */
bool rom_find_in(const char *const *places, size_t count, char *msg, size_t n);
/* Directory where verified ROM SHA-1 hashes are cached beside the saves so
 * unchanged files skip re-hashing 8 MB per ROM on later starts. */
void rom_set_cache_dir(const char *dir);
/* After a rom_find that found none: a .gba of the right size was there but
 * not the right game or version (its message says which). */
extern bool rom_find_close;
bool rom_load_file(const char *path, char *msg, size_t msglen);

static inline uint32_t rom_u32(uint32_t off) {
	return (uint32_t)R.data[off] | (uint32_t)R.data[off + 1] << 8 | (uint32_t)R.data[off + 2] << 16 | (uint32_t)R.data[off + 3] << 24;
}
static inline uint16_t rom_u16(uint32_t off) { return (uint16_t)(R.data[off] | R.data[off + 1] << 8); }
static inline bool rom_is_ptr(uint32_t v) { return v >= 0x08000000 && v < 0x08000000 + ROM_SIZE; }
static inline uint32_t rom_off(uint32_t ptr) { return ptr - 0x08000000; }

/* GBA BIOS LZ77 (type 0x10). Returns malloc'd data or NULL. */
uint8_t *lz77_decompress(const uint8_t *src, size_t avail, size_t *out_len);

/* Decode a text-archive entry into ASCII using the game's character table. */
void rom_text(uint32_t archive, int index, char *out, size_t outlen);
/* ... `n` bytes of the game's text, to the first command (0xE5 on): a
 * script read from the core's memory (an archive the run rebuilt) */
void rom_text_bytes(const uint8_t *s, size_t n, char *out, size_t outlen);
/* ... the same in extra ROM `xrom` (rom.h, XR), "" where it is not there:
 * its text in BN6's codes first (xrom_text_bn6) */
void xrom_text(int xrom, uint32_t archive, int index, char *out, size_t outlen);
/* Text of extra ROM `xrom` in BN6's codes (docs/rom/bn5-world.md, BN5's text):
 * BN5 spells letters and digits as BN6 does but numbers the rest
 * otherwise, BN6 having put its five version marks at 0x40-0x44. `n`
 * bytes of `src`, to its first command (0xE5 on), into `dst` (`max` at
 * most), each as BN6's code of the same glyph: BN5's DS mark, which BN6
 * has none of, as the letters D and S; a glyph BN6's font lacks left out;
 * BN4's dash, plus and dot as BN6's. How many were written. Every BN5
 * string read as text or copied into BN6's archives goes through it. */
size_t xrom_text_bn6(int xrom, const uint8_t *src, size_t n, uint8_t *dst, size_t max);
/* ... a script of extra ROM `xrom`'s (a chip's description) in BN6's
 * codes: its text as xrom_text_bn6's, its commands kept with their
 * arguments (E8 three, F1 two, E7 one; E9, the next line; others left
 * out), up to its end (E6), which is written; how many bytes were. */
size_t xrom_script_bn6(int xrom, const uint8_t *src, size_t n, uint8_t *dst, size_t max);
/* A description's text (a chip's): the script at `s` (`n` bytes at most)
 * past its box commands, its lines joined by spaces. */
void rom_desc_bytes(const uint8_t *s, size_t n, char *out, size_t outlen);
/* ... its lines kept as the game breaks them, `line` between them (a chip's card in the Library) */
void rom_desc_lines(const uint8_t *s, size_t n, char *out, size_t outlen, char line);

void sha1_hex(const uint8_t *data, size_t len, char out[41]);

#endif
