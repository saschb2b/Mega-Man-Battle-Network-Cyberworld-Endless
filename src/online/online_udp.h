/* The Arena's keys over UDP (issue #180, protocol v32;
 * docs/online/arena/keys-over-udp.md): a datagram socket to the server
 * beside the WebSocket, for a battle's keys alone. The server's UDP_OFFER
 * (after each WELCOME) names its port and this session's key; a HELLO
 * binds this game's address there, answered, and again every few seconds
 * so a router's mapping holds. Every datagram either way ends with
 * BLAKE2b's keyed hash under that key and carries a sequence that only
 * grows: one from anyone else, or sent again, is dropped. A thread of its
 * own waits on the socket (no system's worker is held up by it); what
 * comes is kept for the game's frame (online_mail.c). Where a system has
 * no socket for it (the browser, the 3DS, the PSP) every call does
 * nothing, and the WebSocket carries the keys alone, as it always does
 * besides. */
#ifndef CW_ONLINE_UDP_H
#define CW_ONLINE_UDP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "protocol.h"

#if defined(__EMSCRIPTEN__) || defined(__3DS__) || defined(__PSP__)
#define CW_UDP 0
#else
#define CW_UDP 1
#endif

#define ONLINE_UDP_KEY 16
#define ONLINE_UDP_MAC 16
#define ONLINE_UDP_HELLO 1
#define ONLINE_UDP_KEYS 2
/* the most a datagram's body is: a relayed KEYS, a seat, a battle, four seats' firsts lacked, a first frame, a count, its keys */
#define ONLINE_UDP_BODY (1 + 4 + 16 + 4 + 1 + 2 * ONLINE_UDP_KEYS_MAX)

/* UDP_OFFER's port and key, for session `session` of the server at `url`
 * (its host): the socket opened where it is not already for the same, its
 * HELLO sent from its thread; false where the offer is not one */
bool online_udp_offer(const uint8_t *data, size_t size, const char *url, uint32_t session);
/* the socket closed, its thread ended (the Square left) */
void online_udp_stop(void);
/* a KEYS body (ONLINE_UDP_KEYS) to the server: false where no socket is bound */
bool online_udp_send(const uint8_t *body, size_t size);
/* a relayed KEYS come: its body (the sending seat first) into `out`, its size; 0 none */
size_t online_udp_take(uint8_t *out, size_t cap);
/* the server answered a HELLO within the last few seconds */
bool online_udp_up(void);

#endif
