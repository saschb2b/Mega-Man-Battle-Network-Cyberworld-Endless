#include "online_stream.h"

#include <stdio.h>
#include <string.h>

#if (defined(__linux__) && !defined(__ANDROID__) && !defined(__EMSCRIPTEN__)) || (defined(__APPLE__) && !defined(CW_IOS))

#include <fcntl.h>
#include <poll.h>
#include <unistd.h>

typedef void CURL;
enum {
	OPT_URL = 10002, OPT_PROXY = 10004, OPT_CONNECTTIMEOUT = 78, OPT_TIMEOUT = 13,
	OPT_NOSIGNAL = 99, OPT_CONNECT_ONLY = 141, OPT_NOPROGRESS = 43,
	OPT_XFERINFODATA = 10057, OPT_XFERINFOFUNCTION = 20219,
	OPT_SSL_VERIFYPEER = 64, OPT_SSL_VERIFYHOST = 81, OPT_HTTP_VERSION = 84, OPT_TCP_NODELAY = 121,
	INFO_ACTIVESOCKET = 0x500000 + 44,
	CURL_AGAIN = 81
};
/* libcurl, loaded once for the process (the analytics and the updater load
 * it too; SDL counts each load) */
static struct {
	void *lib;
	int (*global_init)(long);
	CURL *(*easy_init)(void);
	int (*easy_setopt)(CURL *, int, ...);
	int (*easy_perform)(CURL *);
	void (*easy_cleanup)(CURL *);
	int (*easy_send)(CURL *, const void *, size_t, size_t *);
	int (*easy_recv)(CURL *, void *, size_t, size_t *);
	int (*easy_getinfo)(CURL *, int, ...);
	const char *(*easy_strerror)(int);
} curl;
static SDL_SpinLock curl_lock;   /* (its load and global init, which two links' workers may ask for at once) */

/* a link's connection (OnlineLink, online_socket.h) */
typedef struct {
	CURL *handle;
	FILE *random;
	SDL_atomic_t *stop;
	int fd;   /* the connection's socket, -1 where curl does not say it */
} Conn;
static Conn stream[ONLINE_LINKS];

/* each link's worker's wake (online_stream_wake): a pipe polled beside the
 * socket, made once and kept for the process, as the game's thread writes
 * to it whenever it likes */
static SDL_atomic_t wake_made[ONLINE_LINKS];
static int wake_pipe[ONLINE_LINKS][2];

static bool load_curl(void) {
#ifdef __APPLE__
	static const char *const names[] = { "/usr/lib/libcurl.dylib", "libcurl.dylib" };
#else
	static const char *const names[] = { "libcurl.so.4", "libcurl-gnutls.so.4", "libcurl.so" };
#endif
	if (curl.lib) return curl.easy_init != NULL;
	for (size_t i = 0; !curl.lib && i < sizeof names / sizeof *names; ++i) curl.lib = SDL_LoadObject(names[i]);
	if (!curl.lib) return false;
	curl.global_init = (int (*)(long))SDL_LoadFunction(curl.lib, "curl_global_init");
	curl.easy_init = (CURL * (*)(void))SDL_LoadFunction(curl.lib, "curl_easy_init");
	curl.easy_setopt = (int (*)(CURL *, int, ...))SDL_LoadFunction(curl.lib, "curl_easy_setopt");
	curl.easy_perform = (int (*)(CURL *))SDL_LoadFunction(curl.lib, "curl_easy_perform");
	curl.easy_cleanup = (void (*)(CURL *))SDL_LoadFunction(curl.lib, "curl_easy_cleanup");
	curl.easy_send = (int (*)(CURL *, const void *, size_t, size_t *))SDL_LoadFunction(curl.lib, "curl_easy_send");
	curl.easy_recv = (int (*)(CURL *, void *, size_t, size_t *))SDL_LoadFunction(curl.lib, "curl_easy_recv");
	curl.easy_strerror = (const char *(*)(int))SDL_LoadFunction(curl.lib, "curl_easy_strerror");
	curl.easy_getinfo = (int (*)(CURL *, int, ...))SDL_LoadFunction(curl.lib, "curl_easy_getinfo");
	bool whole = curl.global_init && curl.easy_init && curl.easy_setopt && curl.easy_perform &&
	             curl.easy_cleanup && curl.easy_send && curl.easy_recv && curl.easy_strerror;
	/* (global_init once, here, under the lock: not thread-safe in older curls) */
	if (!whole || curl.global_init(3L)) curl.easy_init = NULL;
	return curl.easy_init != NULL;
}

static int cancelled(void *user, long long a, long long b, long long c, long long d) {
	(void)a; (void)b; (void)c; (void)d;
	return SDL_AtomicGet((SDL_atomic_t *)user);
}

bool online_stream_open(OnlineLink link, const char *url, SDL_atomic_t *stop, char *error, size_t size) {
	Conn *c = &stream[link];
	c->stop = stop;
	c->fd = -1;
	SDL_AtomicLock(&curl_lock);
	bool loaded = load_curl();
	SDL_AtomicUnlock(&curl_lock);
	if (!loaded) {
		SDL_strlcpy(error, "Online needs the system's libcurl", size);
		return false;
	}
	c->random = fopen("/dev/urandom", "rb");
	if (!c->random || !(c->handle = curl.easy_init())) {
		SDL_strlcpy(error, "Could not initialize online transport", size);
		return false;
	}
	char address[512];
	bool secure = !strncmp(url, "wss://", 6);
	snprintf(address, sizeof address, "%s%s", secure ? "https://" : "http://", url + (secure ? 6 : 5));
	curl.easy_setopt(c->handle, OPT_URL, address);
	curl.easy_setopt(c->handle, OPT_PROXY, "");
	curl.easy_setopt(c->handle, OPT_CONNECT_ONLY, 1L);
	/* Our raw WebSocket Upgrade uses HTTP/1.1, including TLS ALPN. */
	curl.easy_setopt(c->handle, OPT_HTTP_VERSION, 2L);
	curl.easy_setopt(c->handle, OPT_CONNECTTIMEOUT, 5L);
	curl.easy_setopt(c->handle, OPT_TIMEOUT, 7L);
	curl.easy_setopt(c->handle, OPT_NOSIGNAL, 1L);
	curl.easy_setopt(c->handle, OPT_SSL_VERIFYPEER, 1L);
	curl.easy_setopt(c->handle, OPT_SSL_VERIFYHOST, 2L);
	curl.easy_setopt(c->handle, OPT_NOPROGRESS, 0L);
	curl.easy_setopt(c->handle, OPT_XFERINFOFUNCTION, cancelled);
	curl.easy_setopt(c->handle, OPT_XFERINFODATA, (void *)stop);
	/* (no small send held back for the last one's acknowledgement: libcurl's
	 * default since 7.50.2, said for older ones; issue #167) */
	curl.easy_setopt(c->handle, OPT_TCP_NODELAY, 1L);
	int result = curl.easy_perform(c->handle);
	if (result) snprintf(error, size, "Connect failed: %s", curl.easy_strerror(result));
	/* (the socket, for the worker's rest: curl 7.45 and later say it) */
	int fd = -1;   /* (curl_socket_t, an int here) */
	if (!result && curl.easy_getinfo && !curl.easy_getinfo(c->handle, INFO_ACTIVESOCKET, &fd) && fd >= 0) c->fd = fd;
	int ends[2];
	if (!SDL_AtomicGet(&wake_made[link]) && !pipe(ends)) {
		fcntl(ends[0], F_SETFL, O_NONBLOCK);
		fcntl(ends[1], F_SETFL, O_NONBLOCK);
		wake_pipe[link][0] = ends[0];
		wake_pipe[link][1] = ends[1];
		SDL_AtomicSet(&wake_made[link], 1);
	}
	return result == 0;
}

bool online_stream_send(OnlineLink link, const uint8_t *data, size_t size) {
	uint32_t started = SDL_GetTicks();
	while (size && !SDL_AtomicGet(stream[link].stop)) {
		size_t sent = 0;
		int result = curl.easy_send(stream[link].handle, data, size, &sent);
		if (result != 0 && result != CURL_AGAIN) return false;
		data += sent;
		size -= sent;
		if (SDL_GetTicks() - started >= 2000) return false;
		if (!sent) SDL_Delay(2);
	}
	return size == 0;
}

int online_stream_receive(OnlineLink link, uint8_t *data, size_t size) {
	size_t got = 0;
	int result = curl.easy_recv(stream[link].handle, data, size, &got);
	if (result == CURL_AGAIN) return 0;
	if (result || !got) return -1;
	return (int)got;
}

bool online_stream_random(OnlineLink link, uint8_t *out, size_t size) {
	return stream[link].random && fread(out, 1, size, stream[link].random) == size;
}

/* (libcurl stays loaded for the process: the other link may be using it) */
void online_stream_close(OnlineLink link) {
	Conn *c = &stream[link];
	if (c->handle) curl.easy_cleanup(c->handle);
	if (c->random) fclose(c->random);
	c->handle = NULL;
	c->random = NULL;
	c->stop = NULL;
	c->fd = -1;
}

void online_stream_wait(OnlineLink link, uint32_t ms) {
	Conn *c = &stream[link];
	struct pollfd look[2] = { { .fd = c->fd, .events = POLLIN }, { .fd = -1, .events = POLLIN } };
	if (SDL_AtomicGet(&wake_made[link])) look[1].fd = wake_pipe[link][0];
	/* (curl without its socket said: looked at every millisecond) */
	if (c->fd < 0 && ms > 1) ms = 1;
	if (poll(look, 2, (int)ms) > 0 && look[1].revents) {
		char drained[64];
		while (read(wake_pipe[link][0], drained, sizeof drained) > 0) {}
	}
}

void online_stream_wake(OnlineLink link) {
	if (!SDL_AtomicGet(&wake_made[link])) return;
	char one = 1;
	/* (a full pipe already wakes the worker) */
	if (write(wake_pipe[link][1], &one, 1) < 0) return;
}

#elif !defined(__ANDROID__) && !defined(__SWITCH__) && !defined(__vita__) && !defined(CW_PS4) && !defined(CW_PS5) && \
	(!defined(__3DS__) || !defined(CW_3DS_CURL))

bool online_stream_open(OnlineLink link, const char *url, SDL_atomic_t *stop, char *error, size_t size) {
	(void)link; (void)url; (void)stop;
	SDL_strlcpy(error, "Online Phase 0 is unavailable on this platform", size);
	return false;
}
bool online_stream_send(OnlineLink link, const uint8_t *data, size_t size) { (void)link; (void)data; (void)size; return false; }
int online_stream_receive(OnlineLink link, uint8_t *data, size_t size) { (void)link; (void)data; (void)size; return -1; }
bool online_stream_random(OnlineLink link, uint8_t *out, size_t size) { (void)link; (void)out; (void)size; return false; }
void online_stream_close(OnlineLink link) { (void)link; }
void online_stream_wait(OnlineLink link, uint32_t ms) { (void)link; SDL_Delay(ms ? 1 : 0); }
void online_stream_wake(OnlineLink link) { (void)link; }

#endif
