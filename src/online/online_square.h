/* The Net Square built into the running game (online_square.c,
 * docs/online/): its plan from the server's seed (square_plan.h), BN6's
 * own map engine drawing it and walking the other players' MegaMen. */
#ifndef CW_ONLINE_SQUARE_H
#define CW_ONLINE_SQUARE_H

#include <stdbool.h>
#include <stdint.h>

#include "online_types.h"
#include "square_looks.h"
#include "square_plan.h"

/* The peers a channel shows: every player of it but MegaMan himself. */
#define SQUARE_PEERS (ONLINE_MAX_PLAYERS - 1)

/* The Square for seed `seed` installed in place of the run's maps and
 * MegaMan warped to its arrival, as player `player_id`. */
bool online_square_build(uint32_t seed, uint32_t player_id);
bool online_square_arrived(void);
/* The plan's and the drawn tiles' hash (two clients' Squares compared). */
uint32_t online_square_hash(void);
/* The plan the Square was built from (its stage and ring stand raised
 * where the area's maps have stairs). */
const SquarePlan *online_square_plan(void);
/* The centre of a place in world units, at its actual height. */
void online_square_place(int at, int *x, int *y, int *z);
/* The world middle of warp `k`'s gem in the plaza (`end` 0) or in its
 * part (1). */
bool online_square_gem(int k, int end, int *x, int *y);
/* The Square's Mr.Progs: the channel keeper by the plaza's way in, the
 * greeter in the welcome plaza, the referee by the Arena's ring; each
 * one's words a text archive (his talk its script 0). */
enum { SQUARE_PROG_KEEPER, SQUARE_PROG_GREETER, SQUARE_PROG_REFEREE, SQUARE_PROG_FOLDER, SQUARE_PROGS };
/* The folder attendant goes straight to setup on A. */
#define SQUARE_FOLDER_FLAG 0x1481
bool online_square_prog_say(int who, const uint8_t *archive, int n);
bool online_square_keeper_say(const uint8_t *archive, int n);
/* Trade Central's clerks' words (trade_central.c), as the keeper's. */
bool online_square_trade_say(const uint8_t *archive, int n);
/* Room for the Square's chats: a text archive of TALK_ROOM bytes. */
uint32_t online_square_talk_room(void);
#define SQUARE_TALK_ROOM 3072
/* Whether world (x, y) stands on the pad home as drawn (pad_art.h, as
 * every pad). */
bool online_square_on_exit(int x, int y);
/* Whether MegaMan at (x, y) facing `face` (0-7) checks the pad home with
 * A: on it, or from its edge (lanhp_portal_ahead's way). */
bool online_square_exit_ahead(int x, int y, int face);
/* The peers to show, slot by slot, moved by BN6 between frames. */
void online_square_peers(const OnlineSnapshot *shown);
/* The slot of the peer MegaMan at (x, y) facing `face` (0-7) talks to
 * with A; -1 none, -2 one of the Square's own (a Mr.Prog, the desk: BN6
 * talks to them). */
int online_square_peer_ahead(int x, int y, int face);
/* After online_square_peers: the peer in `slot` shown in BN6's animation
 * `anim` of his MegaMan over his walk this frame (an emote performed,
 * square_emote.c; he stands where he stands), and BN6's sound `sound`
 * played from him once (0 none). */
void online_square_peer_pose(unsigned slot, int anim, int sound);
/* The ambient actors (square_life.c moves them): the two walkers, BN6's
 * log-in beam and the "!" over a head, each shown or hidden in animation
 * `anim` at world (x, y, z) from the next frame; a sound (BN6's id)
 * played from one once. */
enum { SQUARE_ACTOR_WALKER0, SQUARE_ACTOR_WALKER1, SQUARE_ACTOR_BEAM, SQUARE_ACTOR_MARK, SQUARE_ACTORS };
void online_square_actor(int k, bool visible, int anim, int x, int y, int z);
void online_square_actor_sound(int k, int sound);
/* The walker MegaMan at (x, y) facing `face` talks to with A; -1 none. */
int online_square_actor_ahead(int x, int y, int face);
/* Where BN6 actually placed this peer's NPC last frame, for the trace. */
bool online_square_peer_position(unsigned slot, int *x, int *y, int *z);

#endif
