/* A temporary, single-purpose button for a second screen on the same
 * Wi-Fi. Only R opens it. One non-blocking client, bounded input, no
 * player data in either direction. A fresh URL each time. */
#include "platform_radio.h"

#if defined(_WIN32) || (defined(__linux__) && !defined(__EMSCRIPTEN__))
#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <winsock2.h>
#include <bcrypt.h>
typedef SOCKET Handle;
typedef int AddrSize;
#define INVALID INVALID_SOCKET
#define drop closesocket
#define SEND_FLAGS 0
static bool started;
static bool nonblock(Handle fd) {
	u_long one = 1;
	return !ioctlsocket(fd, FIONBIO, &one);
}
static bool again(void) { return WSAGetLastError() == WSAEWOULDBLOCK; }
static bool random_bytes(unsigned char *p, int n) {
	return !BCryptGenRandom(NULL, p, (ULONG)n, BCRYPT_USE_SYSTEM_PREFERRED_RNG);
}
#else
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <unistd.h>
typedef int Handle;
typedef socklen_t AddrSize;
#define INVALID (-1)
#define drop close
#define SEND_FLAGS MSG_NOSIGNAL
static bool nonblock(Handle fd) { return fcntl(fd, F_SETFL, O_NONBLOCK) == 0; }
static bool again(void) { return errno == EAGAIN; }
static bool random_bytes(unsigned char *p, int n) {
	FILE *f = fopen("/dev/urandom", "rb");
	if (!f) return false;
	bool done = fread(p, 1, (size_t)n, f) == (size_t)n;
	fclose(f);
	return done;
}
#endif
#include <SDL.h>

static Handle listener = INVALID, client = INVALID;
static uint32_t opened, accepted;
static int used;
static char path[34], buf[2048];
static const char page[] =
	"HTTP/1.0 200 OK\r\nContent-Type: text/html; charset=utf-8\r\nCache-Control: no-store\r\n"
	"Referrer-Policy: no-referrer\r\nContent-Security-Policy: default-src 'none'; script-src 'unsafe-inline'; "
	"style-src 'unsafe-inline'; connect-src 'self'; frame-ancestors 'none'\r\nConnection: close\r\n\r\n"
	"<!doctype html><meta name=viewport content='width=device-width,initial-scale=1'><title>Crosstalk</title>"
	"<style>body{background:#082441;color:#affeef;display:grid;place-content:center;height:90vh;text-align:center;"
	"font:bold 1rem monospace;letter-spacing:2px}button{border:6px double #04203b;background:#57f8ed;border-radius:50%;"
	"width:14rem;height:14rem;color:#04203b;font:bold 1.8rem monospace;touch-action:manipulation;box-shadow:0 6px #169cba}"
	"button:active{background:#ffd542;transform:translateY(5px)}</style>"
	"<h2>CROSSTALK</h2><button>SEND PULSE</button><p>Tap twice on the bridge</p>"
	"<script>document.querySelector('button').onclick=async()=>{let p=document.querySelector('p');try{"
	"if(!(await fetch(location.pathname,{method:'POST'})).ok)throw 0;p.textContent='Pulse sent!'}"
	"catch{p.textContent='Signal lost'}}</script>";
static const char sent[] = "HTTP/1.0 204 No Content\r\nConnection: close\r\n\r\n";

static void finish(void) {
	if (client != INVALID) drop(client);
	client = INVALID;
	used = 0;
}

void radio_close(void) {
	finish();
	if (listener != INVALID) drop(listener);
	listener = INVALID;
	memset(path, 0, sizeof path);
#ifdef _WIN32
	if (started) WSACleanup();
	started = false;
#endif
}

static bool bind_button(Handle fd, uint32_t address, char *url, size_t size) {
	unsigned char bytes[16];
	if (!random_bytes(bytes, sizeof bytes)) return false;
	if (!nonblock(fd)) return false;
	struct sockaddr_in a = { 0 };
	a.sin_family = AF_INET;
	a.sin_addr.s_addr = htonl(address);
	AddrSize len = sizeof a;
	if (bind(fd, (const struct sockaddr *)&a, len) || listen(fd, 3) ||
	    getsockname(fd, (struct sockaddr *)&a, &len)) return false;
	path[0] = '/';
	for (int k = 0; k < 16; ++k) snprintf(path + 1 + 2 * k, 3, "%02x", bytes[k]);
	int n = snprintf(url, size, "http://%u.%u.%u.%u:%u%s", address >> 24, address >> 16 & 255u,
		address >> 8 & 255u, address & 255u, (unsigned)ntohs(a.sin_port), path);
	opened = SDL_GetTicks();
	return n > 0 && (size_t)n < size;
}

bool radio_listen(char *url, size_t size) {
	radio_close();
	uint32_t addr;
	if (!platform_radio(&addr) || (addr >> 24 != 10 && addr >> 20 != 0xac1 && addr >> 16 != 0xc0a8)) return false;
#ifdef _WIN32
	WSADATA d;
	if (WSAStartup(MAKEWORD(2, 2), &d)) return false;
	started = true;
#endif
	Handle fd = socket(AF_INET, SOCK_STREAM, 0);
	if (fd != INVALID) {
		if (bind_button(fd, addr, url, size)) {
			listener = fd;
			return true;
		}
		drop(fd);
	}
	radio_close();
	return false;
}

/* Nothing in a request can select a chip, choose a line or move the player. */
static int respond(void) {
	bool hit = !strncmp(buf, "POST ", 5);
	if (!hit && strncmp(buf, "GET ", 4)) return RADIO_IDLE;
	const char *p = buf + (hit ? 5 : 4);
	if (strncmp(p, path, 33) || strncmp(p + 33, " HTTP/1.", 8)) return RADIO_IDLE;
	const char *reply = hit ? sent : page;
	int n = (int)strlen(reply);
	if (send(client, reply, n, SEND_FLAGS) != n) return RADIO_IDLE;
	return hit ? RADIO_PULSE : RADIO_JOIN;
}

int radio_poll(void) {
	if (listener == INVALID) return RADIO_CLOSED;
	uint32_t now = SDL_GetTicks();
	if (now - opened > 120000) { radio_close(); return RADIO_CLOSED; }
	if (client == INVALID) {
		client = accept(listener, NULL, NULL);
		if (client == INVALID) return RADIO_IDLE;
		if (!nonblock(client)) { finish(); return RADIO_IDLE; }
		accepted = now;
	}
	int n = (int)recv(client, buf + used, (int)sizeof buf - 1 - used, 0);
	if (n > 0) used += n;
	buf[used] = 0;
	int result = RADIO_IDLE;
	if (strstr(buf, "\r\n\r\n")) result = respond();
	else if ((n > 0 || (n < 0 && again())) && used < (int)sizeof buf - 1 && now - accepted < 1000) return RADIO_IDLE;
	finish();
	return result;
}
#else
bool radio_listen(char *url, size_t size) { (void)url; (void)size; return false; }
int radio_poll(void) { return RADIO_CLOSED; }
void radio_close(void) {}
#endif
