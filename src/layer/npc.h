/* NPC scripts in the game's bytecode (bn6f npc_script.inc), written into
 * the free ROM space for a layer's NPC list. */
#ifndef CW_NPC_H
#define CW_NPC_H

#include <stdbool.h>
#include <stdint.h>

#include "mapslot.h"   /* NpcList */

/* How far back in depth a floor sprite stands (npc.c). */
#define NPC_FLOOR_BACK 64
/* A navi's radius (the game's is 4 units; a panel is 32), for talking and
 * collision both: with MegaMan's facing probes widened (npc_reach_install)
 * 10 answered 17 of 24 approaches in a measured test, 4 only 14. A wall's
 * push-out on a walkway can wedge MegaMan inside it; the director frees
 * him (unwedge). */
#define NPC_TALK_RADIUS 10

/* A Mystery Data crystal for flag MAPSLOT_MD_FLAG + index; the game places
 * it at its placement and gives its content when taken. */
uint32_t npc_mystery(int index);
/* Same crystal, its own talk and palette, gone on the same taken flag. */
uint32_t npc_red_mystery(const MysteryData *m, int index, uint32_t archive);
/* A talk archive that simply requests a director action. */
uint32_t npc_trigger(int flag);
/* A floor sprite (a pad) at world (x, y, z) playing `anim`: no collision,
 * drawn under MegaMan and the NPCs; category is the sprite list (7
 * overworld objects), index its sprite. */
uint32_t npc_prop(int category, int index, int x, int y, int z, int anim);

/* A sprite standing at world (x, y, z) playing `anim`, nothing to walk
 * into or talk to (a mark over someone's head: z his height), gone once
 * event flag `gone_flag` is set (-1: never). */
uint32_t npc_mark(int category, int index, int x, int y, int z, int anim, int gone_flag);
/* ... a floor sprite whose animation follows the byte at *anim_at (the
 * caller writes it between frames: a gate's still and swirling looks). */
uint32_t npc_floor_live(int category, int index, int x, int y, int anim, uint32_t *anim_at);
/* ... and standing at world (x, y, z), as npc_mark's: a dark layer's
 * units, their animations the board's (docs/game/liberation/) */
uint32_t npc_live(int category, int index, int x, int y, int z, int anim, uint32_t *anim_at);
/* ... set down at world (x, y, z) in `anim` between the game's frames, the
 * `slot`th of the map's list: the game makes its people in that order. */
void npc_set_down(int slot, uint32_t anim_at, int x, int y, int z, int anim);

/* A standing NPC that talks with `script` of the text archive at `archive`,
 * and leaves once event flag `gone_flag` is set (-1: never); a `floor` one
 * (a pad) is drawn under MegaMan. */
uint32_t npc_talker(int category, int index, int x, int y, int z, int anim, uint32_t archive, int script, int gone_flag, bool floor);
/* ... standing behind a counter: drawn under the second layer (the
 * counter's art covers its legs), spoken to across it at its talk centre
 * (sx, sy) world units from where it stands, as the originals' counter
 * navis are. */
uint32_t npc_counter_talker(int category, int index, int x, int y, int z, int anim, uint32_t archive, int script, int sx, int sy);
/* ... a talker (sprite `index` of list `category`, standing as `anim`, on
 * the floor where `floor`) whose look the director may change between
 * frames (a Glitch warp's, a Glitch layer's copy: docs/game/glitch-layer.md):
 * its idle loop's jump pointed at `look`, after writing a sprite's number,
 * its list times 4 and its standing animation at its +1, +2 and +4 and a
 * mosaic's size at its +6 and +7 (ns_set_sprite, ns_set_animation and
 * ns_set_mosaic), or at `blur`, the mosaic's size at its +1 and +2, runs
 * that snippet once a frame and back to `loop`; the jump pointed at `loop`
 * again, as it was. It never turns to MegaMan: another look may draw none
 * of the facing BN6 would turn it to. */
typedef struct { int category, index, x, y, z; uint32_t archive; int script, gone_flag, anim; bool floor; } NpcTalk;
/* A stationary talker who looks aside, then returns to the table.
 * Both waits are in frames. A positive offset places a counter in front. */
typedef struct { uint8_t face, wait, hold; } NpcGlance;
uint32_t npc_social_talker(const NpcTalk *t, NpcGlance glance, int counter);

typedef struct { uint32_t jump_at, loop, look, blur; } NpcLooks;
uint32_t npc_talker_looks(const NpcTalk *t, NpcLooks *looks);
/* The three bytes that set a script's sprite, after its first (`shown`:
 * 0x08 shown, 0x09 hidden). One sprite of list 6 can be several people, a
 * head a piece of it, and BN6's own command for that list leaves out all
 * but the one's and takes his palette (BN6_NPC_DRESS: a Net Dealer, a
 * Virus Battler's Mr.Prog). Every talker, walker and puppet of that list is
 * set by it, but for one whose sprite changes later: drawn whole, a Net
 * Dealer had three heads one over another. */
void npc_sprite_bytes(uint8_t c[3], int category, int index, uint8_t shown);

/* ... a wide object (a desk) spoken to anywhere along it: sprite `index`
 * of list `category` at world (x, y) playing `anim`, talking with `script`
 * of `archive`; its middle (cx, cy) world units from where it stands,
 * walked into within `radius` of that. */
typedef struct {
	int category, index, x, y, anim;
	uint32_t archive;
	int script, cx, cy, radius;
} NpcDesk;
uint32_t npc_desk(const NpcDesk *desk);

/* A talker who paces `steps` along facing `face` (1, 3, 5, 7: +x, +y, -x,
 * -y) and back, looking about at each end. */
uint32_t npc_walker(int category, int index, int x, int y, int face, int steps, uint32_t archive, int script);

/* A compressed sprite the people or objects of `npcs` use, which the map
 * must then load: false where its list has no room left (12 of them,
 * 0x8800 bytes decompressed, the game's loader), and it must not be
 * shown. */
bool npc_need_sprite(NpcList *npcs, int category, int index);
/* ... and those of the map objects in `npcs->objects` (BN6's own,
 * OverworldMapObjects: a map taken over keeps its furniture). */
void npc_objects_sprites(NpcList *npcs);

/* MegaMan's reach for talking widened (`wide`, in the Net) or BN6's own
 * (the real world, where A's checks look along it too), in the core's ROM
 * copy; npc_reach_install widens it as the core starts, and hooks what is
 * too far to meet him out of BN6's list (map_bodies.h). */
void npc_reach(bool wide);
void npc_reach_install(void);
/* Where BN6's own probe for A looks from the player facing `face` (0-7):
 * whole world units ahead. */
void npc_probe(int face, int *dx, int *dy);

#endif
