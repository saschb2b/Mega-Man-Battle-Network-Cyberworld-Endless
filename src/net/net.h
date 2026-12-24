/* The procedurally generated Cyberworld: layers of net area. */
#ifndef NET_H
#define NET_H

#include <stdbool.h>
#include <stdint.h>

#include "net_games.h"

#define MAP_W 64
#define MAP_H 64
#define MAX_OBJS 64
#define MAX_ROOMS 24
#define MAX_STAIRS 8

/* A cell: void, floor, or floor a prop stands on (drawn as floor, never
 * walked in the layout's terms): C_SOLID is walled off in the game too (a
 * counter's aisle, where its navi stands), C_PROPPED keeps the floor and
 * takes the prop's own walls (the counter's panels, whose front half
 * MegaMan can step on up to the counter). */
enum { C_VOID = 0, C_PATH = 1, C_SOLID = 2, C_PROPPED = 3 };

typedef enum {
	OBJ_WARP_IN,
	OBJ_EXIT,
	OBJ_MYSTERY,     /* param: content quality 0 (green), 1-2 (blue), MD_PURPLE */
	OBJ_SHOP,
	OBJ_HEAL,
	OBJ_TRADER,
	OBJ_BUGTRADER,
	OBJ_BOSS,        /* the layer's guardian, in its arena; param: navi */
	OBJ_SECRET_GATE, /* needs three secret fragments */
	OBJ_NPC,
	OBJ_CHALLENGE,   /* optional hard battle */
	OBJ_PROGRAMS,    /* NaviCust program vendor */
	OBJ_RETURN,      /* leave a side layer */
	OBJ_GIFT,        /* the run's first layer: a gift to choose */
	OBJ_NAVI_GATE,   /* a gate sealed with a Navi's code, his SP inside (docs/game/meta/phase-two.md, gates); param: navi */
	OBJ_VAULT,       /* a collector's vault: a Library's count opens it, three chips inside (docs/game/meta/phase-two.md, gates) */
	OBJ_DUEL,        /* ProtoMan, the rival: a busting duel against his time (docs/game/rival.md) */
	OBJ_OFFICIAL,    /* an official gate: Chaud's clearance opens it (docs/game/rival.md); param: its level, 1-2 */
	OBJ_UNIT,        /* a dark layer's unit, a DarkHole's guardian or the Darkloid, or a Navi of its team (docs/game/liberation/);
	                    param: its sprite | animation << 8 | its sprite list << 16 | its number << 20 (the team's after the units') */
	OBJ_BATTLER,     /* a Virus Battler Mr.Prog, BN6's minigame (docs/world/level-design/virus-battler.md); param: his Battler, 1-5 */
	OBJ_COPY,        /* the copy at a Glitch layer's heart, fought in its forms (docs/game/glitch-layer.md) */
	OBJ_TOURNEY,     /* a tournament's Mr.Prog, off the way: three Navis in a row for its champion's prize (docs/game/tournament.md) */
	OBJ_RELAY,       /* Dad's SciLab Link Relay Mr.Prog, off the way: Operation Battle trial (docs/game/real-op.md) */
	OBJ_TRAIN,       /* ChargeMan by the board of his train (net_station.c); param: the way he faces, FACES_*, | TRAIN_BOARD_ALONE */
	OBJ_KINDS, TRAIN_BOARD_ALONE = 2
} ObjType;

typedef struct {
	int type;
	float x, y;
	int param;
	bool solid;
	int npc_line;
	int prop;         /* the prop it stands behind (a counter), -1 none */
	bool prize;       /* a Mystery Data a set piece keeps: behind a lock, or out on an island (the layer's RegUp goes there first) */
	int deep;         /* a Glitch layer's Mystery Data: its content as this many layers deeper's, by how far off the way it lies */
} NetObj;

/* Props: what the originals set on their floors (docs/world/level-design/props.md,
 * Props). A counter faces the camera: along grid y with its front towards
 * grid +x (screen down-right), or along grid x with its front towards
 * grid +y (down-left); its navi stands in the aisle behind it. A sprite
 * prop is one of the originals' map objects on a cell: in the void past
 * the floor's edge, or on a walled-off cell (C_SOLID) in the floor, a hole
 * as the originals set their statues and stones in. An emblem is art in
 * the floor itself, walked over (the Graveyard's crosses). */
enum { PROP_COUNTER, PROP_SPRITE, PROP_EMBLEM, PROP_HOLE };
enum { FACES_X, FACES_Y };
/* the sprite props' looks (the map side knows their objects) */
enum { LOOK_TREE, LOOK_GIANT_TREE, LOOK_STATUE, LOOK_BRAZIER, LOOK_MONUMENT, LOOK_GRAVE, LOOK_SIGN, LOOK_BBS, LOOK_COUNT };
#define MAX_PROPS 96

typedef struct {
	int kind, faces;
	int x, y, len;    /* a counter's first cell (lowest along its run); a sprite's cell */
	int look;         /* a sprite's LOOK_* */
} NetProp;
/* (a hole's piece, PROP_HOLE: its walled hole's box from (x, y), len cells
 * along grid x and `faces` along y; its tiles the map side's) */

/* Room kinds: where points of interest go (docs/world/level-design/). */
enum { ROOM_PLATFORM, ROOM_PAD, ROOM_FIELD, ROOM_LEG };   /* ROOM_LEG: a stretch of a winding path, never raised */

/* A platform or pad: its box, a floor cell in it (ax, ay) and its kind. */
typedef struct {
	int x, y, w, h;
	int ax, ay;
	int kind;
} Room;

/* A layer's kind: the run's own, a side layer (an Undernet detour, the
 * Secret Area), or a trip back from home to an area the run has won
 * (docs/world/home/going-back.md: as its act's second layer was, its services,
 * battles and data, no guardian, duel, gate or dark warp; its exit leads
 * home), or the run's Glitch layer, a side layer of the area and depth of
 * the layer whose warp led there (docs/game/glitch-layer.md: its secrets a
 * normal layer's, its services a side layer's, the copy at its heart; its
 * exit leads on to the act's next layer). */
enum { LAYER_NORMAL, LAYER_UNDERNET, LAYER_SECRET, LAYER_BACK, LAYER_GLITCH, LAYER_CROSSTALK };

/* Which way a stair climbs: towards grid -x or -y (see src/map/stairs.h),
 * and how wide it is: two panels (Sky's and the Undernet's) or one, a
 * ladder (Green's, CopyBot Comp's, the Graveyard's;
 * docs/world/level-design/heights.md). */
enum { STAIR_UP_NX, STAIR_UP_NY };
enum { STAIR_WIDE, STAIR_NARROW, STAIR_WIDTHS };

/* A stair from cell (x, y): `len` panels along its climb and `wide` across
 * it (0: 2, the two-by-two stair every layer had first). */
typedef struct { int x, y, dir, wide, len; } Stair;

static inline int stair_len(const Stair *s) { return s->len ? s->len : 2; }
static inline int stair_wide(const Stair *s) { return s->wide ? s->wide : 2; }
static inline int stair_width(const Stair *s) { return stair_wide(s) == 1 ? STAIR_NARROW : STAIR_WIDE; }
/* its cells' box: along grid x where it climbs towards -x */
static inline int stair_w(const Stair *s) { return s->dir == STAIR_UP_NX ? stair_len(s) : stair_wide(s); }
static inline int stair_h(const Stair *s) { return s->dir == STAIR_UP_NX ? stair_wide(s) : stair_len(s); }
static inline bool stair_covers(const Stair *s, int x, int y) { return x >= s->x && x < s->x + stair_w(s) && y >= s->y && y < s->y + stair_h(s); }

/* A gap Rush bridges (issue #14): from floor panel (x, y), MegaMan's
 * stand, `len` void panels towards DIR_* `dir` to floor of the same
 * height; the far floor is an island holding one thing, or a shortcut. The
 * gap's panels stay C_VOID in `cell`: the map side makes them walkable
 * once Rush lies there (docs/world/level-design/set-pieces.md). */
typedef struct { int x, y, dir, len; bool island; } NetGap;
#define MAX_GAPS 2

/* A Link Navi obstacle in a walkway's mouth (issue #42): BN6's own, which
 * the run's Crosses clear as BN6's Link Navis do, closing a pocket off
 * the way that holds one thing. (x, y) the walkway's first panel, dir the
 * DIR_* from the room into it, (rx, ry) its reward's panel. */
enum { BLOCK_WATER, BLOCK_TREE, BLOCK_FLAMES, BLOCK_CYCLONE, BLOCK_CLOUD, BLOCK_KINDS,
	BLOCK_PCODE = BLOCK_KINDS, BLOCK_TOLL,      /* (and BN6's security cubes, issue #45: a P-Code's, a toll's, */
	BLOCK_SKULL, BLOCK_NUMBER, BLOCK_ARENA };   /* the Undernet's doors and the guardian's cyberbarrier) */
typedef struct { int x, y, dir, kind, rx, ry; } NetBlock;
#define MAX_BLOCKS 2
#define ARENA_SLOT MAX_BLOCKS    /* the next map-object slot, separate from the pockets */

/* A lane of arrow panels (issue #43): BN6's own, which carry MegaMan one
 * way, input held, until he is past them. From the floor at (x, y) its
 * `len` panels run towards dir (DIR_*) to the floor past them. */
typedef struct { int x, y, dir, len; } NetLane;
#define MAX_LANES 1

/* An invisible path (issue #46): BN6's floor drawn as void, from a
 * walkway's tip `len` panels on to a lonely pad holding one thing; a gap's
 * shape (NetGap), its panels void in cell[] (drawn so) and floor to the
 * map's walls. */
#define MAX_PATHS 1

/* The Glitch layer's copy at the end of its own detour. The panel
 * it leaves from, DIR_* into it, and its half width (0 if absent). */
typedef struct { int x, y, dir, radius; } NetHeart;
void layer_keep_heart(uint8_t keep[MAP_H][MAP_W]);
void layer_keep_game(uint8_t keep[MAP_H][MAP_W]);   /* (... and the floor its game's pieces need) */

typedef struct {
	uint8_t cell[MAP_H][MAP_W];
	uint8_t level[MAP_H][MAP_W];   /* 1: a raised room's floor */
	Stair stair[MAX_STAIRS];
	int nstairs;
	int rise;                      /* world z of the raised floor */
	Room rooms[MAX_ROOMS];
	int nrooms;
	NetObj obj[MAX_OBJS];
	int nobj;
	int biome, kind;
	bool boss_layer;
	bool stations;       /* paths out of a square leave the middle of its side */
	bool waterfront;      /* Seaside's flat field and boardwalks */
	bool streets;         /* signature has parallel walkways with alternating links */
	int street_y, street_step, street_rows;   /* first street beside the squares, direction and depth of the grid */
	int boss_navi;
	int exit_room;
	int arena;                     /* the guardian's arena room, -1 for none */
	int ante;                      /* the room before it, with the last services */
	int ring, ring_dir;            /* a tournament's ring, a platform of its own by one bridge (docs/game/tournament.md), -1 none;
	                                  DIR_* from the room its bridge leaves into it */
	NetHeart heart;
	int arena_dir;                 /* DIR_* from the antechamber into the arena */
	int layout;                    /* LAYOUT_* (net_layouts.h) */
	NetProp props[MAX_PROPS];
	int nprops;
	NetGap gap[MAX_GAPS];
	int ngaps;
	NetBlock arena_gate;          /* BLOCK_ARENA across the way out, (rx, ry) its pad */
	NetBlock block[MAX_BLOCKS];
	int nblocks;
	int teller;        /* the navi who tells a P-Code cube's code: its object + 1, 0 none */
	int teleport_x[2], teleport_y[2];   /* a teleport pair's two panels, when nteleports is 1 (issue #44): */
	int nteleports;                     /* the first a pad of its own past the void when teleport_island */
	bool teleport_island;
	NetLane lane[MAX_LANES];
	int nlanes;
	NetGap path[MAX_PATHS];
	int npaths;
	int hinter;        /* the navi who hints at an invisible path: its object + 1, 0 none */
	int braziers;      /* the braziers its props hold: a number door's answer (issue #47) */
	int sig;           /* its signature (SIG_*, net_signature.h: the room it is remembered by, issue #98) */
	int sig_room;      /* ... that room, -1 where the layout found it no place */
	int arrive_side;   /* the side of the screen MegaMan arrives at (SIDE_*, issue #106) */
	int arrive_face;   /* ... and the way he faces there, BN6's (0-7, UP first): along the way on */
	bool dark;         /* a dark layer (docs/game/liberation/): its floor flat and bare, a liberation's board */
	LayerGame game;    /* the game its floor plays (net_games.h), its pieces where they stand */
} Layer;

/* The sides of the screen a layer's arrival lies at (docs/world/level-design/arrivals.md,
 * Arrivals): top and bottom by x + y, left and right by x - y. */
enum { SIDE_TOP, SIDE_BOTTOM, SIDE_LEFT, SIDE_RIGHT, SIDE_COUNT };
/* The side every layer arrives at (tools and tests; -1: the plan's). */
extern int arrive_forced;

extern Layer layer;

/* Each slot owns its wall even where the layer has no other locks. */
static inline const NetBlock *layer_block(int slot) {
	if (slot == ARENA_SLOT && layer.arena_gate.kind == BLOCK_ARENA) return &layer.arena_gate;
	return slot >= 0 && slot < layer.nblocks ? &layer.block[slot] : 0;
}

/* The lead map's platform shapes. A centre has floor on all eight sides.
 * A plate is a centre whose 3 by 3 joins paths only in the middle of
 * a side. Count the clear runs leaving those sides, by length. */
#define LAYER_LEADS 4
#define PLATE_RUNS 3
typedef struct {
	uint16_t centres, plates, runs[PLATE_RUNS];
	uint16_t linked, straight;   /* squares with a neighbour, and with two opposite neighbours */
	uint16_t street;   /* longest pair of streets with alternating links */
	uint8_t rings;   /* consecutive paths around a hub, one opening apiece */
	uint16_t spokes;   /* one bit per direction per ring, innermost first */
	uint16_t docks, bare;   /* one-panel dead ends and sides with no floor */
	bool stations;   /* ToyRobo Comp: separate squares with a single lane into the middle of a side */
} PlateProfile;

/* A square grid of span by span panels, zero void, every other
 * material floor. Only centres with a full two-panel margin count. */
void layer_measure_plates(PlateProfile *out, const uint8_t *grid, int span);
/* Two parallel streets running along the layer's x axis (source B).
 * Their one-panel gap alternates links and openings. */
int layer_street_span(const uint8_t *grid, int span);
/* Keep the complete plates of the generated floor through tile fitting. */
void layer_keep_plates(uint8_t keep[MAP_H][MAP_W], uint8_t pads[MAP_H][MAP_W]);

/* What an area's original maps give its layers to draw (learned from the
 * ROM, src/map): the stairs it has (two panels wide, bit per STAIR_UP_*;
 * one wide in stair_narrow) and their height,
 * and a counter's length in panels for each way it can face (FACES_*, 0
 * none). */
typedef struct {
	unsigned stair_dirs;
	int rise;
	int counter_len[2];
	unsigned looks;   /* the sprite props its maps have (bit per LOOK_*) */
	bool emblem;      /* its maps set an emblem in their floors */
	bool gem;         /* its maps mark their teleport pads with BN6's gem (issue #44) */
	unsigned arrows;  /* the ways its maps draw an arrow panel (bit per DIR_*, issue #43) */
	bool hub_rooms;   /* its art draws every room as its small hubs: no signature, one more of them (issue #98) */
	bool one_wide;    /* its art draws no floor two wide but its pads: the way's walkways never widened (TILES_ONE_WIDE, issue #164) */
	int narrows;      /* the one-wide walkways the way may cross, its own maps' count where fewer than the biome's (NetAreaDef.narrows; 0: the biome's) */
	unsigned stair_narrow;   /* the ways its maps climb by a stair one panel wide, a ladder (bit per STAIR_UP_*; stair_dirs: two wide) */
	uint8_t stair_len[2][STAIR_WIDTHS];   /* the panels each of its stairs runs, by way and width (0: 2) */
	bool terraced;    /* its originals raise every platform over the walkways, reached by ladders (Green's, CopyBot Comp's): all its rooms that can be are */
	/* the piece its maps set in a walled hole in their floor, its landmark
	 * (BN5's End Area's pagoda; src/map/sides.h, hole_learn): the hole's
	 * cells along grid x and y (0: none), and the cells round it the piece
	 * draws over, (dx, dy) from the hole's lowest x and highest y, and
	 * whether floor (1) or void (0) there */
	uint8_t hole_w, hole_h;
	int8_t hole_under[16][3];
	int nhole_under;
	PlateProfile plates[LAYER_LEADS];  /* in the order the seed can choose them */
	int nleads;
} LayerKit;

/* Generation is deterministic for a given seed and kit. */
void layer_generate(uint32_t seed, int depth, int biome, int kind, const LayerKit *kit);
/* Set before layer_generate: the run's layer is a dark one (docs/game/liberation/building/board-on-the-floor.md,
 * a liberation's board): its floor alone, flat, its arrival and exit, none of
 * a normal layer's services, data, bystanders or set pieces (a guardian's
 * layer is never dark). */
extern bool layer_make_dark;
/* What a layer's seed puts on it, known before it is built (a fork's read,
 * docs/world/level-design/fork-read.md): its services and gates, a HOLDS_*
 * bit each, rolled apart from its floor (a dark layer holds none of them:
 * the caller knows whether it is one) */
enum {
	HOLDS_DEALER = 1u << 0, HOLDS_HEAL = 1u << 1, HOLDS_TRADER = 1u << 2, HOLDS_PROGRAMS = 1u << 3,
	HOLDS_BUGTRADER = 1u << 4, HOLDS_SERVER = 1u << 5, HOLDS_DUEL = 1u << 6, HOLDS_KITCHEN = 1u << 7,
	HOLDS_GATE = 1u << 8, HOLDS_GUARDIAN = 1u << 9, HOLDS_TOURNEY = 1u << 10, HOLDS_RELAY = 1u << 11, HOLDS_FIRE = 1u << 12, HOLDS_LOOKOUTS = 1u << 13, HOLDS_PATROLS = 1u << 14, HOLDS_BLACKOUT = 1u << 15, HOLDS_SPIRITS = 1u << 16
};
unsigned layer_holds(uint32_t seed, int depth, int biome, int kind);
/* The game runs at most 16 NPCs on a map (BN6_NPC_COUNT) and leaves the
 * rest of a map's list out without a word; every object but the warp-in
 * takes one, the guardian two (himself and his data). The layer's count. */
#define LAYER_NPC_MAX 16
int layer_npcs(void);
/* Lifts rooms onto stairs (net_height.c): those the floor around them
 * reaches only from where the kit's stairs climb. */
void layer_raise_rooms(uint32_t seed, const LayerKit *kit);
/* The one-wide walkways the way from (sx, sy) to (gx, gy) crosses
 * (net_way.c, docs/world/level-design/generator.md, Navigation). */
int layer_way_runs(int sx, int sy, int gx, int gy);
/* ... and every one-wide walkway the way crosses, between platforms of any
 * size (each a mouth MegaMan lines up at) */
int layer_way_narrows(int sx, int sy, int gx, int gy);
/* The way across any floor (`cells`, w x h, nonzero floor): the walk
 * between its two farthest panels; the one-wide walkways it crosses, those
 * between big platforms into *big_links, its panels into *way_len. For
 * BN6's own maps as for a layer (src/dev/navstudy.c, the unit tests). */
int grid_way_narrows(const uint8_t *cells, int w, int h, int *big_links, int *way_len);
int layer_way_cap(int biome);
/* ... and of every one-wide walkway on it, whatever its platforms (0: none) */
int layer_narrow_cap(int biome);
/* Whether panel (x, y) lies on the layer's way from its arrival to its exit
 * or guardian, or beside it (net_gen.c: what stands keeps off it). */
bool layer_by_way(int x, int y);
/* ... on the way itself. */
bool layer_on_way(int x, int y);
/* The way's floor marked in keep: the panels it runs on and the floor
 * beside them (a widened walkway's other half), for the legalizer to keep
 * as generated (netmap.c, another game's area). */
void layer_way_floor(uint8_t keep[MAP_H][MAP_W]);
/* How many panels a walk from the way to (x, y) takes, -1 off the floor
 * (once the layer's data are placed: net_gen.c, Detours). */
int layer_detour(int x, int y);
/* Whether (x, y) lies on the open floor of the layer's signature, out of
 * every other room: seen from the way that crosses it, no detour's end. */
bool layer_detour_open(int x, int y);
/* The way's cell a walk to (x, y) leaves the way from (its branch: the
 * cells of a spur, a room off the way and what lies past them share it),
 * as y * MAP_W + x; -1 off the floor. */
int layer_branch(int x, int y);
/* The DIR_* an arrow lane's panel (x, y) carries MegaMan towards, -1 none
 * (issue #43); and whether a walk may step from panel (x, y) to the panel
 * beside it (nx, ny): onto a lane and along it only the way its arrows run
 * (against them, its first panel carries him back). */
int layer_lane_dir(int x, int y);
bool layer_step_ok(int x, int y, int nx, int ny);
/* A purple Mystery Data's param: locked until an Unlocker opens it, the
 * best a layer holds (issue #41). */
#define MD_PURPLE 3
/* A layer's set pieces (net_pieces.c, epic #49): BN6's own interactables,
 * from the run's seed and the depth alone. How many of the act's layers
 * from `depth` on hold `piece` (a Net Dealer stocks its key); a Rush gap's
 * length in panels. */
enum { PIECE_PURPLE = 1, PIECE_RUSH = 2, PIECE_TELEPORT = 4, PIECE_OBSTACLE = 8, PIECE_CUBE = 16, PIECE_ARROW = 32, PIECE_HIDDEN = 64 };
unsigned layer_pieces(int depth, int biome, int kind);
/* (dev: --dev pieces=MASK) set pieces every layer of an area that has them holds */
extern unsigned layer_pieces_forced;
/* The Virus Battler a layer holds (docs/world/level-design/virus-battler.md, The Virus
 * Battler): BN6's Battler 1-5 on an act's first layer, from the second act
 * to the last before the Nest, in about half those acts and at least one
 * of each cycle's, the Battler by how far the act is through its net
 * (the fifth at the last); 0 none. From the run's seed and the depth. */
int layer_battler(int depth, int kind);
/* Whether a tournament's Mr.Prog stands on the layer (run.h's
 * run_tourney_at, on a normal layer that is no guardian's;
 * docs/game/tournament.md) */
bool layer_tourney(int depth, int kind);
/* Whether this layer holds Dad's SciLab Link Relay (docs/game/real-op.md). */
bool layer_relay(int depth, int kind);
/* (dev: --dev battler=K) Battler K on every normal layer but a guardian's, the first too */
extern int layer_battler_forced;
/* The Crosses planned for layer `depth` (a bit per navi 1-10),
 * which of them clear obstacle `kind` (BLOCK_*), and the obstacle a
 * layer's pocket takes (BLOCK_*, -1 none): the area's own kinds, mostly
 * one the run can clear. */
#define BLOCK_HELPERS 4
extern const uint8_t block_helpers[BLOCK_KINDS][BLOCK_HELPERS];
unsigned layer_crosses(int depth);
unsigned block_openers(int kind);
int layer_block_kind(int depth, int biome);
/* The security cube an area's layers set (BLOCK_PCODE or BLOCK_TOLL). */
int layer_cube_kind(int depth, int biome, int kind);
bool layer_purple(int depth, int biome, int kind);
/* Whether `biome`'s layers may hide an invisible path (from the second act). */
bool layer_area_hides(int biome);
/* The layers from `depth` a Net Dealer stocks keys for (the act's rest,
 * or a trip back's own layer alone): the last one, and their kind. */
int layer_keys_last(int depth, int *kind);
int layer_pieces_ahead(int depth, unsigned piece);
int layer_rush_len(int depth, int biome);
/* The layer's RegUp (issue #51, docs/game/meta/): the MB of Reg memory its
 * Mystery Data adds (BN6's RegUP2 or RegUP3), 0 for none. */
#define REG_START 4    /* BN6's Reg memory as a game begins (bn6f initNaviStats) */
#define REG_MAX   50   /* none past it: the big Mega chips and the Gigas stay out of REG's reach */
int layer_regup(int depth, int kind);
int biome_for_depth(int depth);
bool is_boss_depth(int depth);
/* A guardian whose exit takes MegaMan home to recover after the act. */
bool guardian_leads_home(void);
/* The layer's place in its act, 0-2 (the Nest counts as a first). */
int layer_in_act(int depth);

#endif
