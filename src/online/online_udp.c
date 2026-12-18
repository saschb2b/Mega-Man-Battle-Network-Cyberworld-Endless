/* The Arena's keys over UDP (online_udp.h). */
#include "online_udp.h"

#include <stdio.h>
#include <string.h>

#include <SDL.h>

#if CW_UDP
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
typedef SOCKET Sock;
#define NO_SOCK INVALID_SOCKET
/* (Winsock loaded as the game runs, as WinHTTP is: the .exe imports only
 * the DLLs CI allows, .github/workflows/ci.yml; none, the WebSocket alone) */
static struct {
	void *lib;
	int (WSAAPI *f_startup)(WORD, LPWSADATA);
	SOCKET (WSAAPI *f_socket)(int, int, int);
	int (WSAAPI *f_close)(SOCKET);
	int (WSAAPI *f_sendto)(SOCKET, const char *, int, int, const struct sockaddr *, int);
	int (WSAAPI *f_recvfrom)(SOCKET, char *, int, int, struct sockaddr *, int *);
	int (WSAAPI *f_setsockopt)(SOCKET, int, int, const char *, int);
	INT (WSAAPI *f_getaddrinfo)(PCSTR, PCSTR, const ADDRINFOA *, PADDRINFOA *);
	VOID (WSAAPI *f_freeaddrinfo)(PADDRINFOA);
} W;
#define socket W.f_socket
#define close_sock W.f_close
#define sendto W.f_sendto
#define recvfrom W.f_recvfrom
#define setsockopt W.f_setsockopt
#define getaddrinfo W.f_getaddrinfo
#define freeaddrinfo W.f_freeaddrinfo
static bool winsock(void) {
	if (W.lib) return true;
	void *lib = SDL_LoadObject("ws2_32.dll");
	if (!lib) return false;
	W.f_startup = (int (WSAAPI *)(WORD, LPWSADATA))SDL_LoadFunction(lib, "WSAStartup");
	W.f_socket = (SOCKET (WSAAPI *)(int, int, int))SDL_LoadFunction(lib, "socket");
	W.f_close = (int (WSAAPI *)(SOCKET))SDL_LoadFunction(lib, "closesocket");
	W.f_sendto = (int (WSAAPI *)(SOCKET, const char *, int, int, const struct sockaddr *, int))SDL_LoadFunction(lib, "sendto");
	W.f_recvfrom = (int (WSAAPI *)(SOCKET, char *, int, int, struct sockaddr *, int *))SDL_LoadFunction(lib, "recvfrom");
	W.f_setsockopt = (int (WSAAPI *)(SOCKET, int, int, const char *, int))SDL_LoadFunction(lib, "setsockopt");
	W.f_getaddrinfo = (INT (WSAAPI *)(PCSTR, PCSTR, const ADDRINFOA *, PADDRINFOA *))SDL_LoadFunction(lib, "getaddrinfo");
	W.f_freeaddrinfo = (VOID (WSAAPI *)(PADDRINFOA))SDL_LoadFunction(lib, "freeaddrinfo");
	WSADATA wsa;
	if (!W.f_startup || !W.f_socket || !W.f_close || !W.f_sendto || !W.f_recvfrom || !W.f_setsockopt || !W.f_getaddrinfo || !W.f_freeaddrinfo ||
	    W.f_startup(MAKEWORD(2, 2), &wsa)) {
		SDL_UnloadObject(lib);
		return false;
	}
	W.lib = lib;
	return true;
}
#else
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>
typedef int Sock;
#define NO_SOCK (-1)
#define close_sock close
#endif

#include "monocypher.h"

#define HELLO_EVERY_MS 1000     /* a HELLO a second until one is answered ... */
#define KEEP_EVERY_MS  5000     /* ... then every five: a router's mapping held */
#define UP_MS          15000    /* an answer this recent: the way is up */
#define WAIT_MS        200      /* the thread's wait on the socket, for its stop and its HELLOs */
#define RING           256      /* relayed keys kept for the game's frame (covers 3 peers x 60 Hz across hitches) */
#define DATAGRAM       (1 + 4 + 4 + ONLINE_UDP_BODY + ONLINE_UDP_MAC)

static struct {
	SDL_Thread *thread;
	SDL_mutex *mutex;
	SDL_atomic_t stop, sequence, heard, bound;
	Sock sock;
	struct sockaddr_in to;
	char host[256];
	uint16_t port;
	uint32_t session;
	uint8_t key[ONLINE_UDP_KEY];
	uint32_t seen;                /* (the thread's: the server's highest sequence taken) */
	uint64_t window;              /* ... 64-packet sliding replay window ending at seen */
	struct { uint8_t data[ONLINE_UDP_BODY]; size_t size; } ring[RING];
	unsigned head, tail;
	bool on;
} U = { .sock = NO_SOCK };

static void mac(uint8_t out[ONLINE_UDP_MAC], const uint8_t *data, size_t size) {
	crypto_blake2b_keyed(out, ONLINE_UDP_MAC, U.key, sizeof U.key, data, size);
}

static void put32(uint8_t *p, uint32_t v) { p[0] = (uint8_t)(v >> 24); p[1] = (uint8_t)(v >> 16); p[2] = (uint8_t)(v >> 8); p[3] = (uint8_t)v; }
static uint32_t get32(const uint8_t *p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }

/* kind, session, sequence, body, hash: to the server */
static bool send_kind(uint8_t kind, const uint8_t *body, size_t size) {
	uint8_t d[DATAGRAM];
	if (U.sock == NO_SOCK || size > ONLINE_UDP_BODY) return false;
	d[0] = kind;
	put32(d + 1, U.session);
	put32(d + 5, (uint32_t)SDL_AtomicAdd(&U.sequence, 1) + 1);
	if (size) memcpy(d + 9, body, size);
	mac(d + 9 + size, d, 9 + size);
	int n = (int)(9 + size + ONLINE_UDP_MAC);
	return sendto(U.sock, (const char *)d, n, 0, (const struct sockaddr *)&U.to, sizeof U.to) == n;
}

/* 64-packet sliding replay window: accepts out-of-order UDP delivery while rejecting replays and ancient packets */
static bool seq_accept(uint32_t seq) {
	if (!seq) return false;
	if (seq > U.seen) {
		uint32_t shift = seq - U.seen;
		U.window = shift < 64 ? (U.window << shift) | UINT64_C(1) : UINT64_C(1);
		U.seen = seq;
		return true;
	}
	uint32_t diff = U.seen - seq;
	if (diff >= 64 || (U.window & (UINT64_C(1) << diff))) return false;
	U.window |= UINT64_C(1) << diff;
	return true;
}

/* a datagram come: the server's hash and a fresh sequence, then a HELLO's answer or keys for the frame */
static void came(const uint8_t *d, size_t n) {
	uint8_t h[ONLINE_UDP_MAC];
	if (n < 5 + ONLINE_UDP_MAC || n - 5 - ONLINE_UDP_MAC > ONLINE_UDP_BODY) return;
	mac(h, d, n - ONLINE_UDP_MAC);
	if (crypto_verify16(h, d + n - ONLINE_UDP_MAC) || !seq_accept(get32(d + 1))) return;
	size_t size = n - 5 - ONLINE_UDP_MAC;
	if (d[0] == ONLINE_UDP_HELLO && !size) {
		if (!SDL_AtomicGet(&U.heard)) printf("online: keys over UDP: the server's port %u answers\n", (unsigned)U.port);
		SDL_AtomicSet(&U.heard, (int)(SDL_GetTicks() | 1u));
	} else if (d[0] == ONLINE_UDP_KEYS && size) {
		SDL_LockMutex(U.mutex);
		if (U.tail - U.head < RING) {
			unsigned i = U.tail++ % RING;
			memcpy(U.ring[i].data, d + 5, size);
			U.ring[i].size = size;
		}
		SDL_UnlockMutex(U.mutex);
	}
}

/* the server's host's IPv4 address (an IPv6-only host: none, the WebSocket alone) */
static bool resolve(void) {
	struct addrinfo hints, *found = NULL;
	memset(&hints, 0, sizeof hints);
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_DGRAM;
	if (getaddrinfo(U.host, NULL, &hints, &found) || !found) return false;
	memcpy(&U.to, found->ai_addr, sizeof U.to);
	/* (big-endian, as the address's own bytes are) */
	uint8_t *port = (uint8_t *)&U.to.sin_port;
	port[0] = (uint8_t)(U.port >> 8);
	port[1] = (uint8_t)U.port;
	freeaddrinfo(found);
	return true;
}

static int run(void *unused) {
	(void)unused;
	if (!resolve()) { printf("online: keys over UDP: %s not found, the WebSocket alone\n", U.host); return 0; }
	Sock s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (s == NO_SOCK) { printf("online: keys over UDP: no socket, the WebSocket alone\n"); return 0; }
#ifdef _WIN32
	DWORD wait = WAIT_MS;
#else
	struct timeval wait = { 0, WAIT_MS * 1000 };
#endif
	setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (const char *)&wait, sizeof wait);
	U.sock = s;
	SDL_AtomicSet(&U.bound, 1);
	uint32_t hello = 0;
	while (!SDL_AtomicGet(&U.stop)) {
		uint32_t now = SDL_GetTicks();
		if (!hello || now - hello >= (SDL_AtomicGet(&U.heard) ? KEEP_EVERY_MS : HELLO_EVERY_MS)) {
			send_kind(ONLINE_UDP_HELLO, NULL, 0);
			hello = now;
		}
		uint8_t d[DATAGRAM + 1];
		struct sockaddr_in from;
		socklen_t size = sizeof from;
		int n = (int)recvfrom(s, (char *)d, sizeof d, 0, (struct sockaddr *)&from, &size);
		/* (the server's address alone: anything else is no answer of its) */
		if (n > 0 && (size_t)n <= DATAGRAM && from.sin_addr.s_addr == U.to.sin_addr.s_addr && from.sin_port == U.to.sin_port)
			came(d, (size_t)n);
	}
	return 0;
}

bool online_udp_offer(const uint8_t *data, size_t size, const char *url, uint32_t session) {
	if (size != ONLINE_UDP_OFFER_BYTES || data[0] != ONLINE_UDP_OFFER || !url || !session) return false;
	uint16_t port = (uint16_t)(data[1] << 8 | data[2]);
	/* (the host of ws://host[:port]/presence; a bracketed IPv6 one: the WebSocket alone) */
	const char *start = !strncmp(url, "wss://", 6) ? url + 6 : !strncmp(url, "ws://", 5) ? url + 5 : NULL;
	char host[sizeof U.host];
	size_t n = start ? strcspn(start, ":/") : 0;
	if (!port || !start || !n || n >= sizeof host || start[0] == '[') return true;
	memcpy(host, start, n);
	host[n] = 0;
	/* (a resume's OFFER for the same: the socket kept, its sequences going on) */
	if (U.on && U.session == session && U.port == port && !strcmp(U.host, host) && !memcmp(U.key, data + 3, sizeof U.key)) return true;
	online_udp_stop();
#ifdef _WIN32
	if (!winsock()) return true;
#endif
	memcpy(U.host, host, n + 1);
	U.port = port;
	U.session = session;
	memcpy(U.key, data + 3, sizeof U.key);
	U.seen = 0;
	U.window = 0;
	U.head = U.tail = 0;
	SDL_AtomicSet(&U.stop, 0);
	SDL_AtomicSet(&U.sequence, 0);
	SDL_AtomicSet(&U.heard, 0);
	SDL_AtomicSet(&U.bound, 0);
	if (!U.mutex) U.mutex = SDL_CreateMutex();
	U.thread = U.mutex ? SDL_CreateThread(run, "cw-udp", NULL) : NULL;
	U.on = U.thread != NULL;
	return true;
}

void online_udp_stop(void) {
	if (!U.on) return;
	SDL_AtomicSet(&U.stop, 1);
	SDL_WaitThread(U.thread, NULL);
	U.thread = NULL;
	if (U.sock != NO_SOCK) close_sock(U.sock);
	U.sock = NO_SOCK;
	U.on = false;
	crypto_wipe(U.key, sizeof U.key);
}

bool online_udp_send(const uint8_t *body, size_t size) {
	return U.on && SDL_AtomicGet(&U.bound) && SDL_AtomicGet(&U.heard) && send_kind(ONLINE_UDP_KEYS, body, size);
}

size_t online_udp_take(uint8_t *out, size_t cap) {
	size_t size = 0;
	if (!U.on) return 0;
	SDL_LockMutex(U.mutex);
	if (U.head != U.tail) {
		unsigned i = U.head++ % RING;
		if (U.ring[i].size <= cap) {
			size = U.ring[i].size;
			memcpy(out, U.ring[i].data, size);
		}
	}
	SDL_UnlockMutex(U.mutex);
	return size;
}

bool online_udp_up(void) {
	uint32_t heard = (uint32_t)SDL_AtomicGet(&U.heard);
	return U.on && heard && SDL_GetTicks() - heard < UP_MS;
}

#else

bool online_udp_offer(const uint8_t *data, size_t size, const char *url, uint32_t session) {
	(void)url;
	(void)session;
	return size == ONLINE_UDP_OFFER_BYTES && data[0] == ONLINE_UDP_OFFER;
}
void online_udp_stop(void) {}
bool online_udp_send(const uint8_t *body, size_t size) { (void)body; (void)size; return false; }
size_t online_udp_take(uint8_t *out, size_t cap) { (void)out; (void)cap; return 0; }
bool online_udp_up(void) { return false; }

#endif
