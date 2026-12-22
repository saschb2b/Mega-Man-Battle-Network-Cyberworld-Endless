/* What the ROMs' copy's parts share (rom_share.c, rom_share_host.c,
 * rom_share_take.c): a message's head and numbers, and the search's word
 * that a host's player said no. */
#ifndef CW_ROM_SHARE_WIRE_H
#define CW_ROM_SHARE_WIRE_H

#include "rom_share.h"

#define SHARE_VERSION 1
#define SHARE_CHUNK 65536   /* bytes a send or a read takes at most */
#define SHARE_TICK_MS 100   /* a thread's longest wait before it looks at its stop */
#define SHARE_QUIET_MS 60000 /* nothing moved for this long in a copy: the other side is gone (a slow card's write is not) */

void share_put32(uint8_t *p, uint32_t v);
uint32_t share_get32(const uint8_t *p);
void share_head_write(uint8_t *out, char kind);
bool share_head_read(const uint8_t *data, char kind);
/* The player at `addr` declined: another host is offered first */
void share_passed(uint32_t addr);

#endif
