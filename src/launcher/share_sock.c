/* share_sock.h. Every socket is non-blocking and waited on with select, so
 * a thread always hears its stop. Ports and addresses are put into their
 * structures a byte at a time: big-endian, as the wire has them. */
#include "share_sock.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool share_near(uint32_t a) {
	return a >> 24 == 127 || a >> 24 == 10 || a >> 20 == 0xAC1 || a >> 16 == 0xC0A8 || a >> 16 == 0xA9FE;
}

#if CW_SHARE
#ifdef _WIN32
#include <SDL.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>
#define NO_SIGNAL 0
/* (Winsock loaded as the game runs, as online_udp.c does: the .exe imports
 * only the DLLs CI allows) */
static struct {
	bool ready;
	int (WSAAPI *f_startup)(WORD, LPWSADATA);
	SOCKET (WSAAPI *f_socket)(int, int, int);
	int (WSAAPI *f_close)(SOCKET);
	int (WSAAPI *f_ioctl)(SOCKET, long, u_long *);
	int (WSAAPI *f_bind)(SOCKET, const struct sockaddr *, int);
	int (WSAAPI *f_listen)(SOCKET, int);
	SOCKET (WSAAPI *f_accept)(SOCKET, struct sockaddr *, int *);
	int (WSAAPI *f_connect)(SOCKET, const struct sockaddr *, int);
	int (WSAAPI *f_send)(SOCKET, const char *, int, int);
	int (WSAAPI *f_recv)(SOCKET, char *, int, int);
	int (WSAAPI *f_sendto)(SOCKET, const char *, int, int, const struct sockaddr *, int);
	int (WSAAPI *f_recvfrom)(SOCKET, char *, int, int, struct sockaddr *, int *);
	int (WSAAPI *f_select)(int, fd_set *, fd_set *, fd_set *, const struct timeval *);
	int (WSAAPI *f_setsockopt)(SOCKET, int, int, const char *, int);
} W;
#define socket W.f_socket
#define bind W.f_bind
#define listen W.f_listen
#define accept W.f_accept
#define connect W.f_connect
#define send W.f_send
#define recv W.f_recv
#define sendto W.f_sendto
#define recvfrom W.f_recvfrom
#define select W.f_select
#define setsockopt W.f_setsockopt

/* One of Winsock's functions into its place in W (data to code by memcpy) */
static bool load(void *lib, const char *name, void *place) {
	void *f = SDL_LoadFunction(lib, name);
	memcpy(place, &f, sizeof f);
	return f != NULL;
}

static bool sockets(void) {
	if (W.ready) return true;
	void *lib = SDL_LoadObject("ws2_32.dll");
	WSADATA wsa;
	if (!lib) return false;
	W.ready = load(lib, "WSAStartup", &W.f_startup) && load(lib, "socket", &W.f_socket) && load(lib, "closesocket", &W.f_close) &&
		load(lib, "ioctlsocket", &W.f_ioctl) && load(lib, "bind", &W.f_bind) && load(lib, "listen", &W.f_listen) &&
		load(lib, "accept", &W.f_accept) && load(lib, "connect", &W.f_connect) && load(lib, "send", &W.f_send) &&
		load(lib, "recv", &W.f_recv) && load(lib, "sendto", &W.f_sendto) && load(lib, "recvfrom", &W.f_recvfrom) &&
		load(lib, "select", &W.f_select) && load(lib, "setsockopt", &W.f_setsockopt) && !W.f_startup(MAKEWORD(2, 2), &wsa);
	return W.ready;
}

static void still(ShareSock s) {
	u_long on = 1;
	W.f_ioctl((SOCKET)s, (long)FIONBIO, &on);
}

void share_close(ShareSock s) { if (s != SHARE_NO_SOCK) W.f_close((SOCKET)s); }

/* (FD_ISSET's own function would be an import of Winsock's) */
static bool in_set(ShareSock s, const fd_set *set) {
	for (u_int i = 0; i < set->fd_count; ++i)
		if (set->fd_array[i] == (SOCKET)s) return true;
	return false;
}
#define AS_SOCK(s) ((SOCKET)(s))
#else
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>
#ifdef __ANDROID__
#include <sys/system_properties.h>
#else
#include <ifaddrs.h>
#include <net/if.h>
#endif
#ifdef MSG_NOSIGNAL
#define NO_SIGNAL MSG_NOSIGNAL
#else
#define NO_SIGNAL 0
#endif

static bool sockets(void) { return true; }
static void still(ShareSock s) { fcntl((int)s, F_SETFL, fcntl((int)s, F_GETFL, 0) | O_NONBLOCK); }
void share_close(ShareSock s) { if (s != SHARE_NO_SOCK) close((int)s); }
static bool in_set(ShareSock s, const fd_set *set) { return FD_ISSET((int)s, set); }
#define AS_SOCK(s) ((int)(s))
#endif

static void put_address(struct sockaddr_in *to, uint32_t addr, uint16_t port) {
	memset(to, 0, sizeof *to);
	to->sin_family = AF_INET;
	uint8_t *a = (uint8_t *)&to->sin_addr, *p = (uint8_t *)&to->sin_port;
	for (int i = 0; i < 4; ++i) a[i] = (uint8_t)(addr >> (24 - 8 * i));
	p[0] = (uint8_t)(port >> 8);
	p[1] = (uint8_t)port;
}

static uint32_t address_of(const struct sockaddr_in *from) {
	const uint8_t *a = (const uint8_t *)&from->sin_addr;
	return (uint32_t)a[0] << 24 | (uint32_t)a[1] << 16 | (uint32_t)a[2] << 8 | a[3];
}

static uint16_t port_of(const struct sockaddr_in *from) {
	const uint8_t *p = (const uint8_t *)&from->sin_port;
	return (uint16_t)(p[0] << 8 | p[1]);
}

static void option(ShareSock s, int name) {
	int on = 1;
	setsockopt(AS_SOCK(s), SOL_SOCKET, name, (const char *)&on, sizeof on);
}

static ShareSock open_sock(int type) {
	if (!sockets()) return SHARE_NO_SOCK;
	ShareSock s = (ShareSock)socket(AF_INET, type, 0);
	if (s == SHARE_NO_SOCK) return s;
	still(s);
#ifdef SO_NOSIGPIPE
	option(s, SO_NOSIGPIPE);
#endif
	return s;
}

static bool bound(ShareSock s, uint16_t port, bool local) {
	struct sockaddr_in at;
	put_address(&at, local ? SHARE_LOOPBACK : 0, port);
	return bind(AS_SOCK(s), (const struct sockaddr *)&at, sizeof at) == 0;
}

ShareSock share_udp(uint16_t port, bool local) {
	ShareSock s = open_sock(SOCK_DGRAM);
	if (s == SHARE_NO_SOCK) return s;
	option(s, SO_BROADCAST);
	if (bound(s, port, local)) return s;
	share_close(s);
	return SHARE_NO_SOCK;
}

ShareSock share_listen(uint16_t port, bool local) {
	ShareSock s = open_sock(SOCK_STREAM);
	if (s == SHARE_NO_SOCK) return s;
#ifndef _WIN32
	/* (the port again at once after a copy; Windows' own meaning of it
	 * would let another program take the port over) */
	option(s, SO_REUSEADDR);
#endif
	if (bound(s, port, local) && listen(AS_SOCK(s), 4) == 0) return s;
	share_close(s);
	return SHARE_NO_SOCK;
}

ShareSock share_accept(ShareSock listening, uint32_t *addr) {
	struct sockaddr_in from;
	socklen_t size = sizeof from;
	ShareSock s = (ShareSock)accept(AS_SOCK(listening), (struct sockaddr *)&from, &size);
	if (s == SHARE_NO_SOCK) return s;
	still(s);
#ifdef SO_NOSIGPIPE
	option(s, SO_NOSIGPIPE);
#endif
	*addr = address_of(&from);
	return s;
}

ShareSock share_connect(uint32_t addr, uint16_t port) {
	ShareSock s = open_sock(SOCK_STREAM);
	if (s == SHARE_NO_SOCK) return s;
	struct sockaddr_in to;
	put_address(&to, addr, port);
	/* (non-blocking: its answer is share_connected's, whatever this says) */
	int begun = connect(AS_SOCK(s), (const struct sockaddr *)&to, sizeof to);
	(void)begun;
	return s;
}

/* select on `n` sockets, for reading or writing: the ready ones, a bit
 * each, and in `failed` those with an error of theirs */
static unsigned ready(const ShareSock *s, int n, bool writing, int ms, unsigned *failed) {
	fd_set set, bad;
	FD_ZERO(&set);
	FD_ZERO(&bad);
	int top = 0;
	for (int i = 0; i < n; ++i) {
#ifdef _WIN32
		set.fd_array[set.fd_count++] = (SOCKET)s[i];
		bad.fd_array[bad.fd_count++] = (SOCKET)s[i];
#else
		if (s[i] >= FD_SETSIZE) return 0;
		FD_SET((int)s[i], &set);
		FD_SET((int)s[i], &bad);
		if ((int)s[i] > top) top = (int)s[i];
#endif
	}
	struct timeval wait = { .tv_sec = ms / 1000, .tv_usec = ms % 1000 * 1000 };
	if (select(top + 1, writing ? NULL : &set, writing ? &set : NULL, &bad, &wait) <= 0) return 0;
	unsigned bits = 0;
	for (int i = 0; i < n; ++i) {
		if (in_set(s[i], &set)) bits |= 1u << i;
		if (failed && in_set(s[i], &bad)) *failed |= 1u << i;
	}
	return bits;
}

unsigned share_wait(const ShareSock *s, int n, int ms) { return ready(s, n, false, ms, NULL); }

int share_connected(ShareSock s, int ms) {
	unsigned failed = 0;
	if (!ready(&s, 1, true, ms, &failed)) return failed ? -1 : 0;
#ifndef _WIN32
	int error = 0;
	socklen_t size = sizeof error;
	if (getsockopt((int)s, SOL_SOCKET, SO_ERROR, &error, &size) || error) return -1;
#endif
	return failed ? -1 : 1;
}

int share_recv(ShareSock s, void *data, size_t n, int ms) {
	if (!share_wait(&s, 1, ms)) return 0;
	int got = (int)recv(AS_SOCK(s), data, n, 0);
	return got > 0 ? got : -1;
}

int share_send(ShareSock s, const void *data, size_t n, int ms) {
	unsigned failed = 0;
	if (!ready(&s, 1, true, ms, &failed)) return failed ? -1 : 0;
	int sent = (int)send(AS_SOCK(s), data, n, NO_SIGNAL);
	return sent > 0 ? sent : -1;
}

void share_sendto(ShareSock s, const void *data, size_t n, uint32_t addr, uint16_t port) {
	struct sockaddr_in to;
	put_address(&to, addr, port);
	/* (a network with no way there: the next search asks again) */
	int sent = (int)sendto(AS_SOCK(s), data, n, NO_SIGNAL, (const struct sockaddr *)&to, sizeof to);
	(void)sent;
}

int share_recvfrom(ShareSock s, void *data, size_t n, uint32_t *addr, uint16_t *port) {
	struct sockaddr_in from;
	socklen_t size = sizeof from;
	int got = (int)recvfrom(AS_SOCK(s), data, n, 0, (struct sockaddr *)&from, &size);
	if (got < 0) return -1;
	*addr = address_of(&from);
	*port = port_of(&from);
	return got;
}

#ifndef __ANDROID__
/* `addr` among the targets once, where it is a home network's */
static int target(uint32_t *out, int n, int most, uint32_t addr) {
	for (int i = 0; i < n; ++i) if (out[i] == addr) return n;
	if (n < most && share_near(addr) && addr >> 24 != 127) out[n++] = addr;
	return n;
}
#endif

#ifdef _WIN32
static int networks(uint32_t *out, int n, int most) {
	ULONG size = 0, flags = GAA_FLAG_SKIP_ANYCAST | GAA_FLAG_SKIP_MULTICAST | GAA_FLAG_SKIP_DNS_SERVER | GAA_FLAG_SKIP_FRIENDLY_NAME;
	if (GetAdaptersAddresses(AF_INET, flags, NULL, NULL, &size) != ERROR_BUFFER_OVERFLOW) return n;
	IP_ADAPTER_ADDRESSES *list = malloc(size);
	if (list && !GetAdaptersAddresses(AF_INET, flags, NULL, list, &size))
		for (const IP_ADAPTER_ADDRESSES *i = list; i; i = i->Next) {
			if (i->OperStatus != IfOperStatusUp) continue;
			for (const IP_ADAPTER_UNICAST_ADDRESS *a = i->FirstUnicastAddress; a; a = a->Next) {
				struct sockaddr_in in;
				memcpy(&in, a->Address.lpSockaddr, sizeof in);
				int bits = a->OnLinkPrefixLength;
				if (bits > 0 && bits < 32) n = target(out, n, most, address_of(&in) | (0xFFFFFFFFu >> bits));
			}
		}
	free(list);
	return n;
}
#elif defined(__ANDROID__)
/* (the list of its networks came with Android 7: the address of all alone) */
static int networks(uint32_t *out, int n, int most) {
	(void)out;
	(void)most;
	return n;
}
#else
static int networks(uint32_t *out, int n, int most) {
	struct ifaddrs *list;
	if (getifaddrs(&list)) return n;
	for (const struct ifaddrs *i = list; i; i = i->ifa_next) {
		if (!i->ifa_addr || !i->ifa_netmask || i->ifa_addr->sa_family != AF_INET || !(i->ifa_flags & IFF_UP) || !(i->ifa_flags & IFF_BROADCAST)) continue;
		struct sockaddr_in in, mask;
		memcpy(&in, i->ifa_addr, sizeof in);
		memcpy(&mask, i->ifa_netmask, sizeof mask);
		n = target(out, n, most, address_of(&in) | ~address_of(&mask));
	}
	freeifaddrs(list);
	return n;
}
#endif

int share_targets(uint32_t *out, int most, bool local) {
	if (most < 1) return 0;
	out[0] = local ? SHARE_LOOPBACK : 0xFFFFFFFFu;
	return local ? 1 : networks(out, 1, most);
}

void share_host_name(char *out, size_t n) {
	out[0] = 0;
#if defined(_WIN32)
	const char *name = getenv("COMPUTERNAME");
	snprintf(out, n, "%s", name ? name : "");
#elif defined(__ANDROID__)
	char model[PROP_VALUE_MAX] = "";
	__system_property_get("ro.product.model", model);
	snprintf(out, n, "%s", model);
#else
	if (gethostname(out, n)) out[0] = 0;
	out[n - 1] = 0;
	/* (a Mac's ends in .local) */
	out[strcspn(out, ".")] = 0;
#endif
}
#endif
