/* BN6's map as it is drawn on the overworld: its tile map in RAM and the
 * screen maps its BGs are copied from each frame (docs/rom/net-maps.md, BN6's
 * map drawing). Read and written for a dark layer's board in BN5's look
 * (src/director/liberation_look.c). */
#ifndef CW_BN6_MAP_H
#define CW_BN6_MAP_H

/* BN6_MAP_GROUP (bn6.h): the internet's groups from here, the real
 * world's under it (bn6f's map groups; Lan's HP 0x88, a layer 0x8C) */
#define BN6_GROUP_INTERNET    0x80

/* A warp's departure over, the map left once its fade is: a sub-mode of
 * BN6_GAMESTATE's (bn6f sub_800536E; docs/rom/game-state.md). It waits for
 * the fade, then in the dark for a count of frames, and only then reads
 * where the warp leads (src/director/director_leave.c). */
#define BN6_SUB_WARP          0x10
#define BN6_WARP_WAIT         (BN6_GAMESTATE + 0x68) /* Unk_68, u32: the count, none by a pad */

/* BN6's own word on L (docs/rom/game-state.md): newly pressed on a map, L
 * starts a cutscene that stands MegaMan under a chat box, the text the
 * map's and the story's. The engine keeps L from BN6 on its layers and
 * boards (director_keys.c, liberation.c), where L is its own. */
#define BN6_L_TALK_CHECK      0x08034D7Cu /* bn6f sub_8034D7C: no cutscene, no slide, L pressed and the flag below clear */
#define BN6_L_TALK            0x0809A72Cu /* its cutscene (bn6f CutsceneScriptLMessage_80991F4) */
#define BN6_L_TALK_TEXTS      0x0804454Cu /* its texts on the Net: a list a map group from 0x80, an archive for GameState's +8, a script for its +0x15 */
#define BN6_FLAG_L_TALK_OFF   0x1728      /* EVENT_L_MESSAGE_ACTIVE: while set L starts none */
#define BN6_FLAG_IN_CUTSCENE  0x1731      /* set by a cutscene as it holds MegaMan, the L talk's among them */

/* The SubChip screen sets this flag. Red Data honours it once.
 * List 7's crystal has four adjacent palette banks (docs/rom/net-maps.md). */
#define BN6_FLAG_UNTRAP       0x1709
#define BN6_MD_SPRITE         2
#define BN6_MD_PALETTES       0x0849D2FCu
#define BN6_MD_GOLD_BANK      3

#define BN6_HOUSE_TV_CHECK    0xF3        /* Lan's house, coordinate section 3 (docs/rom/world.md) */
#define BN6_ROOM_BED_CHECK    0xF0        /* ... and his bed's, in his room's */

/* Lan's HP (docs/rom/net-maps.md, Lan's HP garden). The native
 * tracks run through the rim tiles of both pads. */
#define BN6_HP_RIM_BANK       8
#define BN6_HP_BLUE_BANK     11  /* the arrival ring and its four blues */
#define BN6_HP_EXIT_BANK     12  /* Lan's HP, exit core and rim, docs/rom/net-maps.md */
#define BN6_HP_EXIT_FIRST    11  /* first cycling ink inside the rim */
#define BN6_HP_EXIT_COLOURS   4  /* native cycle on both pads */
#define BN6_HP_TRACK_EDGE     9
#define BN6_HP_TRACK_CENTRE   10

/* The layer portal takes the unused list-7 entry and the two-object
 * frame layout of the layer's old exit. See docs/rom/net-maps.md. */
#define BN6_PAD_SLOT          0x05
#define BN6_PAD_TEMPLATE      0x22

/* Judge Tree Comp 3, the first band of its second plane (docs/rom/net-maps.md, Judge Tree). */
#define BN6_JUDGE_TREE_W 27
#define BN6_JUDGE_TREE_H 20
#define BN6_JUDGE_TREE_TILES 385

/* The original maps' sprite priority overrides, before coordinate section
 * 2 (docs/rom/graphics.md). A signed map id, z bounds, priority, x and y
 * bounds. A negative id ends the table. */
#define BN6_MAP_PRIORITY      0x08034460u
#define BN6_MAP_PRIORITY_END  0x080345E0u
#define BN6_MAP_PRIORITY_SIZE 32u

/* The map's tile map, decompressed at map entry and read in place: a
 * 12-byte header (tw, th, 0, 0, the two layers' offsets), then tw x th
 * entries of layer 0 (BG1), then layer 1's (BG2) */
#define BN6_MAP_TILEMAP       0x02013A00u
#define BN6_MAP_TILEMAP_HEAD  12
#define BN6_MAP_TILEMAP_W     (BN6_MAP_TILEMAP + 0)   /* its header's width and height in tiles, a byte each */
#define BN6_MAP_TILEMAP_H     (BN6_MAP_TILEMAP + 1)
#define BN6_TILEMAP_COLOURS   0x02        /* a tile map's header +2 (bn6f's Unk_2, which no code of BN6's reads): 1 where its tiles are
                                           * 256-colour, the real world's (BN6's and BN5's) and every map of BN4's; 0 BN6's and BN5's net maps */
/* The BGs' screen maps in IWRAM, 32 x 32 entries each, copied to VRAM
 * every frame: what scrolls in is written here from the tile map, the map
 * tile t at t plus a constant (the scroll's: BG1 and BG2 scroll by
 * x + y + 256 and (y - x) / 2 - 256 of the world at the picture's middle,
 * measured), mod 32 */
#define BN6_BG0_SCREEN        0x030025C0u /* the chat box, the map's name */
#define BN6_NAME_TILES        0x0600D000u /* the name as BN6 writes it, 24 tiles of 16 colours: columns 18 to 29 of that screen, rows 18 and 19, two to a column */
#define BN6_NAME_TILE         0x280       /* ... the first's number there */
#define BN6_BG1_SCREEN        0x03002DC0u /* the map's layer 0 */
#define BN6_BG2_SCREEN        0x030035C0u /* the map's layer 1 */
#define BN6_BG_SCREEN_SIZE    0x800
/* The tile the screen maps were last drawn round, from the map's middle: a
 * camera that comes to another has its new column and row drawn, 0x08030580
 * (docs/rom/net-maps.md, What of a map BN6 last drew) */
#define BN6_MAP_DRAWN_X       0x0200BE74u /* s16: its column, the picture's middle: 15 tiles are drawn left of it and 15 right */
#define BN6_MAP_DRAWN_Y       0x0200BE76u /* s16: its row, 10 tiles drawn over it and 10 under */
/* The BGs' controls, copied to their registers each frame (bn6f
 * render_800172C) from RenderInfo, which eToolkit names; the map's BG1 and
 * BG2 are 16-colour on the net, as BN6 sets them entering a map, 256-colour
 * on a layer in BN4's tiles (src/map/netmap.c, docs/rom/bn4.md, Net maps
 * in 256 colours) */
#define BN6_TOOLKIT_RENDER    0x08        /* eToolkit RenderInfoPtr: RenderInfo (bn6f eRenderInfo, 0x0200AC40) */
#define BN6_RENDER_BGCNT      0x04        /* RenderInfo +4: BG0CNT to BG3CNT, a u16 each */
#define BN6_BGCNT_256         0x0080      /* a BG control's 256-colour bit (64 bytes a tile, its pixels colour indices) */
#define BN6_BGCNT_NET_BG3     0x3F0B      /* the net backdrop, 16 colours from character block 2 */
#define BN6_BGCNT_NET_BG3_256 0x3F83      /* ... Meteor Comp, 256 colours from character block 0 */
#define BN6_DISPCNT_BG3       0x0800      /* show BG3 (the map's scroll entry +12) */
#define BN6_BGCNT_NET_BG1     0x3D03      /* the net's map in RenderInfo, BG1: priority 3, tiles from 0x06000000, its map at 0x0600E800, bit 13
                                           * set (which BG1's register drops: it reads 0x1D03); BG2 the same tiles, priority 2, its map at
                                           * 0x0600F000 (seen on BN6's, BN5's and BN4's layers alike) */
#define BN6_BGCNT_NET_BG2     0x3E02
/* The map's coordinate data, decompressed at map entry and read in place
 * (docs/rom/net-maps.md, Map buffers): its walls' section first, a u32 count n,
 * then n entries of a u16 cell key ((cy + 127) * 254 + cx + 127, 8-unit
 * world cells, ascending) and a u16 offset, then n shapes of 4 bytes (z,
 * value, height, type; src/map/coords.c). A wall whose value has bit 7 set
 * is skipped while event 0x1640 + (value & 0x7F) is set */
#define BN6_LOAD_BG_ANIM_DATA 0x080304E8u /* bn6f LoadBGAnimData, r0 a BGAnimData record: a net map's backdrop on BG3, its tiles, 32x32 map and palette into bank 0 (docs/rom/graphics.md) */
/* A map object's spawn record (map-object handler 3's, docs/rom/net-maps.md,
 * Link Navi obstacles): 20 bytes, 05 03 00 00, then x, y and z in 16.16 and
 * the object's id. BN6's two Security Cubes (sprite 7:0x01) are sunk under
 * the floor they stand on, at height 0 in both maps; its obstacles stand at
 * their floor's height */
#define BN6_SCUBE_CENTRAL1    0x08072BA0u /* Central Area 1's Security Cube (id 0x09): (212, 138, -12), its walls' box 196-228 by 124-156 */
#define BN6_SCUBE_SEASIDE2    0x08076830u /* Seaside Area 2's (id 0x52): (-248, 168, -8), its walls' box -260 to -228 by 152-176 */
#define BN6_SCUBE_Z           (-12)       /* the z a layer's Security Cube is given, Central Area 1's: its sprite's foot is drawn
                                           * that far over its origin, where the obstacles' meet theirs (issue #735) */
#define BN6_MAP_COORDS        0x02027A00u
#define BN6_COORD_ENTRIES     (BN6_MAP_COORDS + 4) /* the walls' section's entries, after its count */
#define BN6_COORD_ENTRY       4           /* an entry's bytes, and a shape's */
#define BN6_COORD_KEY_SPAN    254
#define BN6_COORD_VALUE       0x01        /* in a shape */
#define BN6_COORD_OFFSET      0x02        /* in an entry: u16, its shape's place from BN6_COORD_ENTRIES */
#define BN6_COORD_Z           0x00        /* in a shape: its lowest z (u8) */
#define BN6_COORD_HEIGHT      0x02        /* ... how high it stands over that (u8) */
#define BN6_COORD_TYPE        0x03        /* ... its type: walls 1-12 in section 0 (src/map/coords.c) */
#define BN6_WALL_EVENTS       0x1640      /* a wall of value 0x80 + n is off while event 0x1640 + n is set (the wall test 0x08030BD0) */

/* BN6's encounter roll (bn6f sub_80AA4C0, bn6.h's BN6_ENCOUNTER_*) checks once each 0x40 of BN6_STEPS_WALKED:
 * odds out of 32 from a row by that walk and a column by the map's class (src/director/battle_floor.c) */
/* BN6's snow over Central Town (its chapter 4's weather, docs/rom/net-maps.md,
 * The town's snow): a BG3 overlay run by the map's one effect slot
 * (bn6f eStruct200a6a0, wiped at each map entry), armed by the on-enter map
 * script's command 0x38 (ms_init_eStruct200a6a0: its frame routine, its end
 * routine, a word) while event 0xA9B is set in BN6's own script */
#define BN6_MS_INIT_EFFECT    0x38        /* map script: frame routine (u32), end routine (u32), word (u32) */
#define BN6_SNOW_FRAME        0x0804D4C5u /* the snow's frame routine (Falzar sub_804C700, Thumb) */
#define BN6_SNOW_END          0x0804D4E1u /* ... its end, BG3 off (Falzar sub_804C71C, Thumb) */
#define BN6_SNOW_WORD         0x00000000u /* the word BN6's own re-entry passes: no fade, its gusts' sound (0x1D9) now and then */
#define BN6_TOWN_BIRD         0x16        /* list 7, the bird statue and its flower bed (object 0x16) */
#define BN6_TOWN_TREE         0x51        /* list 7, both of Central Town's trees (objects 0x7D and 0x7E) */
#define BN6_SNOW_FLAG         0x0A9B      /* the event BN6's Central Town snows under */
#define BN6_EFFECT_SLOT       0x0200A6A0u /* the map's effect slot (bn6f eStruct200a6a0): +0 1 while armed, +4 its frame routine */
#define BN6_EFFECT_ARMED      0x00
#define BN6_EFFECT_FRAME      0x04
/* BN6's jack-in: its cutscene (bn6f CutsceneScriptJackIn: Lan's line, his plug thrown, the picture gone white), then the main mode of its
 * tunnel (bn6f ho_jackIn; a jack-out's too, which draws none), white again, and the map it leads to (docs/rom/net-maps.md) */
#define BN6_CUTSCENE_JACK_IN  0x08099D5Cu /* BN6_CUTSCENE_POS0 as it plays */
#define BN6_CUTSCENE_ARG      0x02011C54u /* BN6_CUTSCENE + 4: its jack-in record (mapslot_jack_original) */
#define BN6_MODE_JACK_IN      0x08        /* BN6_TOOLKIT: the tunnel */
#define BN6_JACK_IN_STEP      0x02011A40u /* its step: BN6_JACK_IN_TUNNEL from its first frame to its last */
#define BN6_JACK_IN_TUNNEL    0x04
#define BN6_JACK_IN_FRAME     0x02011A48u /* ... and the frames of it, a word: 1 to 161 */
#define BN6_ENCOUNTER_ODDS    0x08020C5Cu /* bn6f byte_8020C5C: 17 rows of 8, a row each 0x40 walked (the last from 0x400), a column a class */
#define BN6_ENCOUNTER_CLASS   0x08020CE4u /* bn6f byte_8020CE4: each net map's class, at (MapGroup - 0x80) * 16 + MapNumber: 0 the most battles, 7 none */

#endif
