/* The few sockets the ROMs' copy between two devices needs (rom_share.c):
 * IPv4 on the local network alone, every call bounded in time, the same on
 * POSIX and Windows. Where a system has none (the consoles, the browser)
 * or keeps a broadcast from an app (iOS, whose apps need Apple's leave for
 * one), CW_SHARE is 0 and the feature is not there. */
#ifndef CW_SHARE_SOCK_H
#define CW_SHARE_SOCK_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#if (defined(__linux__) || defined(_WIN32) || (defined(__APPLE__) && !defined(CW_IOS))) && !defined(__EMSCRIPTEN__)
#define CW_SHARE 1
#else
#define CW_SHARE 0
#endif

/* An address as its number, 192.168.1.23 being 0xC0A80117 */
#define SHARE_LOOPBACK 0x7F000001u

typedef intptr_t ShareSock;
#define SHARE_NO_SOCK ((ShareSock)-1)

/* A datagram socket on `port` (0: any) of this machine, or of its loopback
 * alone (`local`); SHARE_NO_SOCK where there is none to have */
ShareSock share_udp(uint16_t port, bool local);
/* A listening TCP socket there */
ShareSock share_listen(uint16_t port, bool local);
/* The next caller of a listening socket, and its address; none waiting:
 * SHARE_NO_SOCK */
ShareSock share_accept(ShareSock listening, uint32_t *addr);
/* A TCP connection to `addr`:`port` begun: share_connected says when */
ShareSock share_connect(uint32_t addr, uint16_t port);
/* ... 1 made, 0 not yet after `ms`, -1 refused */
int share_connected(ShareSock s, int ms);
void share_close(ShareSock s);

/* The sockets of `s` (two at most) with something to read within `ms`: a
 * bit each */
unsigned share_wait(const ShareSock *s, int n, int ms);
/* Bytes taken or sent within `ms`: how many, 0 none yet, -1 the other side gone */
int share_recv(ShareSock s, void *data, size_t n, int ms);
int share_send(ShareSock s, const void *data, size_t n, int ms);
/* A datagram to `addr`:`port`; one come (its size, -1 none) with its sender */
void share_sendto(ShareSock s, const void *data, size_t n, uint32_t addr, uint16_t port);
int share_recvfrom(ShareSock s, void *data, size_t n, uint32_t *addr, uint16_t *port);

/* Where a search goes: each local network's broadcast address (`most` at
 * most), or the loopback alone; how many */
int share_targets(uint32_t *out, int most, bool local);
/* An address of a home network's own (loopback, link-local or private):
 * nothing is asked of or sent to any other */
bool share_near(uint32_t addr);
/* This device's name, "" where it has none of its own */
void share_host_name(char *out, size_t n);

#endif
