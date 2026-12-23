/* The network's ArenaLink (issue #120, docs/online/arena/): the Arena's
 * keys and hashes over the presence server, which relays them to the
 * other player (arena_wire.h). My keys go as each frame's are sampled
 * (ARENA_NET_FLUSH: two frames a message cost a delay of 6 half its
 * ticks in stalls, measured; one cost none), and where the outbox was full
 * they wait and go together, ONLINE_ARENA_INPUT_MAX a message at most; the
 * peer's come in as the owner hands their messages over. Before the
 * battle each side says it is ready with its pair's hash at the Custom
 * screen, so that both start within the link's one way of each other and
 * a pair built apart is caught before the first frame; just before it,
 * the installs' record its cores were made with, so that a pair apart
 * because the two games' BN5 installs differ is told as such. The battle over
 * on the other side, or the peer gone, the link breaks once the keys
 * already come are spent, never hangs. ROM-free: the transport is a call.
 *
 * Two MegaMen a side (protocol v15, issue #181): a link of four seats,
 * mine one of them (0 and 1 the GBAs' players, 2 and 3 their partners).
 * The others' messages come as ARENA_SEAT, each seat's stream, hashes,
 * ready and record kept apart; the peer is the other GBA's player (for a
 * partner, the other side's lead), whose keys and lag notes drive the time
 * sync, the rest come through poll_player. A ready, a record and a hash
 * are said once every other seat's has come: mine where all agree with
 * mine, else the first that differs, so that a game apart from any of the
 * three stops.
 *
 * Through a dropped link (protocol v21, issue #180;
 * docs/online/arena/dropped-link.md): my keys are kept as sent
 * (ARENA_NET_PEER frames) and go out from the first not yet sent, so an
 * outbox that refuses them while the link is down only holds them back. A
 * stream that comes with a gap is not broken: its keys past the gap are
 * dropped and the first missing asked for again (ARENA_NET_HAVE, at most
 * every ARENA_NET_ASK ticks); one that comes again from frames already
 * taken is taken from its first new one. The link back (the transport's
 * resume), my keys go again from the frame after the last hash the others
 * sent, all they surely had, and theirs are asked for from the first I
 * lack.
 *
 * Keys over UDP too (protocol v32, issue #180; docs/online/arena/keys-over-udp.md):
 * where the game has a datagram way to the server (arena_link_net_udp),
 * each frame's keys go there as well, from the first any other seat has
 * not yet said it has (ARENA_NET_UDP_MOST at most), each datagram saying
 * which of every other seat's keys this game lacks; the server relays it
 * to the others' datagram addresses. Whichever copy of a frame comes
 * first is taken, the other skipped as a resent one is; a datagram's gap
 * is no ask (the WebSocket's keys fill it). */
#ifndef CW_ARENA_LINK_NET_H
#define CW_ARENA_LINK_NET_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "arena_link.h"
#include "protocol.h"

/* a message out (the transport's fast outbox): false where it is full */
typedef bool (*ArenaSend)(void *context, const uint8_t *data, size_t size);

#define ARENA_NET_PEER    512           /* the peer's frames held: a power of two, past ARENA_RING */
#define ARENA_NET_HASHES  16
#define ARENA_NET_READY   0xFFFFFFFFu   /* ARENA_HASH's frame for "ready, my pair's hash at the Custom screen" */
#define ARENA_NET_RECORD  0xFFFFFFFEu   /* ... for "my cores' installs' record" (xinstall_log.h's hash, 0 none), sent before the ready */
#define ARENA_NET_LAG     0xFFFFFFFDu   /* ... for "my lag of your keys", its low 16 bits signed ticks (protocol v11, arena_sync.h) */
#define ARENA_NET_ASKS    1u            /* ... the lag note's bits 48-63, "frames of delay I ask of your keys" in its low byte instead (arena_pace.h): a
                                         * lag for each of four seats has bit 15 set in each, so an older game reads none of it */
#define ARENA_NET_HAVE    0xFFFFFFFCu   /* ... for "send your keys again from this frame", its low 32 bits the frame, bits 32-35 whose seat's (v21) */
#define ARENA_NET_ASK     30            /* ticks between two asks for one seat's keys while a gap lasts */
#define ARENA_NET_FLUSH   1             /* my keys a message, the outbox willing */
#define ARENA_NET_GRACE   90            /* ticks after the peer's end that its keys already come may run */
#define ARENA_NET_UDP_MOST ONLINE_UDP_KEYS_MAX   /* my keys a datagram at most: the newest, where the others lack more */
#define ARENA_NET_UDP_LIVE 120          /* ticks without UDP from a seat before falling back to immediate TCP */
#define ARENA_NET_UDP_INIT 8            /* redundant keys per datagram before any peer has ACKed over UDP */
#define ARENA_NET_PARTY_TCP_WAIT 16     /* unacked frames before party battle falls back to TCP while UDP is live */
#define ARENA_NET_RESEND_COOL 15        /* ticks between duplicate ARENA_NET_HAVE resends */

typedef struct { uint32_t frame; uint64_t hash; } ArenaNetHash;

/* what has come of one other seat */
typedef struct {
	uint16_t keys[ARENA_NET_PEER];
	uint32_t next, polled;            /* its frames come below next; the engine's asked below polled */
	ArenaNetHash hashes[ARENA_NET_HASHES];
	unsigned nhashes;
	bool ready, recorded;
	uint64_t ready_hash, record;
	bool lagged;                      /* a lag note come, not yet taken */
	int16_t lag;
	bool seat_lagged[ONLINE_SEATS];   /* multi-seat lag notes reported by this seat (indexed by target seat) */
	int16_t seat_lag[ONLINE_SEATS];
	bool asks_delay;                  /* frames of delay asked of my keys, not yet taken */
	uint8_t delay;
	bool asked;                       /* its keys asked for again (v21), at asked_at */
	uint32_t asked_at;
	uint32_t lacks;                   /* the first of my frames it lacks, as its last datagram said (v32) */
	bool udp_seen;                    /* a UDP datagram has come from this seat */
	uint32_t udp_at;                  /* ticks when its last UDP datagram arrived */
} ArenaNetSeat;

typedef struct {
	ArenaLink link;
	ArenaSend out;
	void *context;
	uint32_t match;
	unsigned seats;                   /* 2, or a 2v2's ONLINE_SEATS */
	uint32_t sent;                    /* my next frame */
	uint32_t flushed;                 /* my first frame not yet put in the outbox (below sent: held back) */
	uint16_t kept[ARENA_NET_PEER];    /* my keys as sent, by frame (v21: sent again where asked) */
	bool held;                        /* the transport's link down: nothing put in the outbox meanwhile */
	uint32_t ticks;                   /* the link's ticks, for the asks' pace */
	uint32_t resent, asks;            /* my frames sent again, and the asks said (the log's) */
	bool hashes_resent, has_resent;   /* cooldowns against duplicate multi-seat ARENA_NET_HAVE bursts */
	uint32_t hashes_sent_at, resent_at, resent_from;
	ArenaNetSeat from[ONLINE_SEATS];  /* by seat (mine unused) */
	ArenaNetHash mine[ARENA_NET_HASHES];   /* my hashes, said against a 2v2's three others' */
	unsigned nmine;
	bool readied, recorded;           /* my ready and record said, and what they said */
	uint64_t ready_hash, record;
	bool party;                       /* a party's (arena_link_net_party) */
	unsigned gone;                    /* a party's seats gone (bit k seat k: arena_link_net_gone), no more waited for */
	bool ended;                       /* the server said the battle is over for us */
	ArenaSend udp;                    /* my keys' datagrams out (v32), NULL none */
	void *udp_context;
	uint32_t by_udp, by_socket;       /* the others' frames come first by a datagram, and by the WebSocket (the log's) */
	unsigned since_end;
	char broken[96];
} ArenaNetLink;

/* The link for battle `match`, my side and the delay START gave */
ArenaLink *arena_link_net(ArenaNetLink *l, uint32_t match, unsigned side, unsigned delay, ArenaSend out, void *context);
/* ... my keys' own delay and the peer's (protocol v31, START's: each at
 * most the delay; a battle of two's), before any message */
void arena_link_net_own(ArenaNetLink *l, unsigned own, unsigned peer_own);
/* ... a 2v2's (protocol v15), before any message: four seats, mine `seat`
 * (link.side its GBA's, seat & 1) */
void arena_link_net_seats(ArenaNetLink *l, unsigned seat);
/* ... a party's of the shared dive (protocol v19, issue #589): `n` seats
 * on one field, mine `seat`, each other's keys through poll_player */
void arena_link_net_party(ArenaNetLink *l, unsigned seat, unsigned n);
/* ... a seat of it gone (ARENA_STATE seat_gone): its ready and hashes no
 * more waited for */
void arena_link_net_gone(ArenaNetLink *l, unsigned seat);
/* A relayed message for this battle (ARENA_INPUT or ARENA_HASH, a 2v2's
 * in ARENA_SEAT): false where it is not this battle's or not one */
bool arena_link_net_take(ArenaNetLink *l, const uint8_t *data, size_t size);
/* ... my keys' datagrams too (v32): `udp` each frame's body for the server */
void arena_link_net_udp(ArenaNetLink *l, ArenaSend udp, void *context);
/* ... and a relayed datagram's body (online_udp.h: the sending seat, then
 * KEYS): false where it is not this battle's or not one */
bool arena_link_net_take_udp(ArenaNetLink *l, const uint8_t *data, size_t size);
/* My pair at the Custom screen: ready, its hash said */
bool arena_link_net_ready(ArenaNetLink *l, uint64_t hash);
/* The peer's ready and its hash, once it has come (a 2v2's: once every
 * other seat's has, the first apart from mine where one is) */
bool arena_link_net_peer_ready(const ArenaNetLink *l, uint64_t *hash);
/* ... seat's alone (a 2v2's way in: whose PET is still on its way) */
bool arena_link_net_seat_ready(const ArenaNetLink *l, unsigned seat);
/* My cores' installs' record (0 none), said before my ready; the peer's,
 * once it has come (an older game sends none; a 2v2's as its ready) */
bool arena_link_net_record(ArenaNetLink *l, uint64_t record);
bool arena_link_net_peer_record(const ArenaNetLink *l, uint64_t *record);
/* My keys not yet sent, sent now (before the end's word goes) */
bool arena_link_net_flush(ArenaNetLink *l);
/* The server's end of the battle (the peer left or finished) */
void arena_link_net_ended(ArenaNetLink *l);
/* The connection gone: the link broken, `why` said */
void arena_link_net_lost(ArenaNetLink *l, const char *why);
/* The transport's link down (true) or up again (v21): while down nothing
 * goes in the outbox, my keys kept for the link's return */
void arena_link_net_hold(ArenaNetLink *l, bool down);
/* The transport's link back (its resume, v21): my keys sent again from
 * the frame after the others' last hash, theirs asked for from the first
 * I lack */
void arena_link_net_resumed(ArenaNetLink *l);
/* Multi-seat time sync: broadcast my least lag for each active seat (packed in ARENA_NET_LAG's 64 bits) */
void arena_link_net_send_lags(ArenaNetLink *l, const int16_t lags[ONLINE_SEATS], unsigned valid_mask);
/* Latest lag that `seat` reported for MY keys (false if not yet received) */
bool arena_link_net_seat_lag(const ArenaNetLink *l, unsigned seat, int *lag);

#endif
