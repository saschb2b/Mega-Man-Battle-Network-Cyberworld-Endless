/* Linux's libcurl supplies TCP/TLS; this bounded stream supplies RFC 6455. */
#ifndef CW_ONLINE_SOCKET_H
#define CW_ONLINE_SOCKET_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <SDL.h>


/* The links open at once, each a connection of its own (issue #1045): the
 * Square's, held for the whole visit or dive by the transport's worker,
 * and the relay's (the cloud's saves, a transfer's code), whose worker
 * runs beside it. Every call names the one it is for; a backend keeps a
 * connection's state per link, so neither touches the other's. */
typedef enum { ONLINE_LINK_SQUARE, ONLINE_LINK_RELAY, ONLINE_LINKS } OnlineLink;

bool online_socket_open(OnlineLink link, const char *url, SDL_atomic_t *stop, char *error, size_t size);
bool online_socket_send(OnlineLink link, const uint8_t *data, size_t size);
/* 0: no complete message yet; >0: message bytes; -1: disconnected or
 * closed; -2: the server broke the WebSocket protocol (never tried again,
 * online_transport.h; Windows' WinHTTP says it of what it hands over, a
 * text message, an empty one or one too long; the browser's says -1 for
 * both). */
int online_socket_receive(OnlineLink link, uint8_t *data, size_t size);
void online_socket_close(OnlineLink link);
/* The worker's rest between two looks at the link (issue #167): until a
 * message may have come in, online_socket_wake was called, or `ms` have
 * passed, never a spin. Where the system tells the worker of a message
 * (curl's socket polled, WinHTTP's and NSURLSession's completions) it
 * wakes at once; Android's and the 3DS's streams are looked at every
 * millisecond. */
void online_socket_wait(OnlineLink link, uint32_t ms);
/* From any thread: the link's worker's rest ended, a message waiting to go */
void online_socket_wake(OnlineLink link);

#endif
