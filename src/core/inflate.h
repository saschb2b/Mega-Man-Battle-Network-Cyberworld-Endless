/* DEFLATE (RFC 1951) unpacked: what a .zip's deflated member holds, for a
 * ROM kept zipped (docs/engine/zipped-roms.md). Raw streams only, no zlib or
 * gzip wrapper; the input comes through a reader, so a member is unpacked
 * from its file without holding its packed bytes. */
#ifndef INFLATE_H
#define INFLATE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Up to n bytes of the packed stream into buf; 0 at its end. */
typedef size_t (*InflateRead)(void *ctx, uint8_t *buf, size_t n);

/* Unpacks into out until the stream ends or out is full (n_out bytes, the
 * way to read only a ROM's header); *got is how many came. False where the
 * stream is broken or ended short of a whole block. */
bool inflate_stream(InflateRead read, void *ctx, uint8_t *out, size_t n_out, size_t *got);
/* Streaming output. The caller supplies one history window and consumes
 * each full window and any final partial window before it is reused. */
#define INFLATE_WINDOW 32768u
typedef void (*InflateWrite)(void *ctx, const uint8_t *data, size_t n);
bool inflate_chunks(InflateRead read, void *ctx, uint8_t *window, size_t n_out, InflateWrite write, void *to);

/* The same from n_in bytes in memory. */
bool inflate_raw(const uint8_t *in, size_t n_in, uint8_t *out, size_t n_out, size_t *got);

#endif
