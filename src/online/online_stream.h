/* The worker's byte stream. TLS verifies both the certificate and hostname. */
#ifndef CW_ONLINE_STREAM_H
#define CW_ONLINE_STREAM_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <SDL.h>

#include "online_socket.h"

/* Each link's connection its own (OnlineLink, online_socket.h) */
bool online_stream_open(OnlineLink link, const char *url, SDL_atomic_t *stop, char *error, size_t size);
bool online_stream_send(OnlineLink link, const uint8_t *data, size_t size);
int online_stream_receive(OnlineLink link, uint8_t *data, size_t size);
bool online_stream_random(OnlineLink link, uint8_t *out, size_t size);
void online_stream_close(OnlineLink link);
/* online_socket_wait and online_socket_wake (online_socket.h) for this stream */
void online_stream_wait(OnlineLink link, uint32_t ms);
void online_stream_wake(OnlineLink link);

#endif
