#include "online_stream.h"

/* The stream over BSD sockets and mbedTLS, both linked in: the PS4's,
 * whose SDK has no libcurl (docker/mbedtls.sh). The transport above writes
 * the WebSocket's upgrade itself, as over the consoles' libcurl. */
#ifdef CW_PS4
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include <mbedtls/ctr_drbg.h>
#include <mbedtls/entropy.h>
#include <mbedtls/net_sockets.h>
#include <mbedtls/ssl.h>

#include "analytics_roots.h"

typedef struct {
	mbedtls_net_context net;
	mbedtls_ssl_context ssl;
	mbedtls_ssl_config conf;
	mbedtls_x509_crt roots;
	mbedtls_entropy_context entropy;
	mbedtls_ctr_drbg_context drbg;
	bool secure, tls;   /* (tls: its contexts made, to free) */
	SDL_atomic_t *stop;
} Conn;
static Conn conn[ONLINE_LINKS];   /* each link's (OnlineLink, online_socket.h) */

/* The kernel's random bytes, getentropy's 256 at a time */
static bool kernel_random(uint8_t *out, size_t size) {
	for (size_t n; size; out += n, size -= n) {
		n = size < 256 ? size : 256;
		if (getentropy(out, n) != 0) return false;
	}
	return true;
}

/* (mbedTLS's entropy, as it is built without a platform source: docker/mbedtls.sh) */
static int kernel_entropy(void *data, unsigned char *out, size_t size, size_t *got) {
	(void)data;
	*got = kernel_random(out, size) ? size : 0;
	return *got ? 0 : MBEDTLS_ERR_ENTROPY_SOURCE_FAILED;
}

/* ws://host[:port]/path or wss://...: whether it is TLS, its host and port */
static bool url_parts(Conn *c, const char *url, char *host, size_t host_size, char *port, size_t port_size) {
	c->secure = !strncmp(url, "wss://", 6);
	if (!c->secure && strncmp(url, "ws://", 5)) return false;
	const char *h = url + (c->secure ? 6 : 5);
	size_t len = strcspn(h, ":/");
	if (!len || len >= host_size) return false;
	memcpy(host, h, len);
	host[len] = 0;
	if (h[len] != ':') {
		snprintf(port, port_size, "%s", c->secure ? "443" : "80");
		return true;
	}
	size_t digits = strcspn(h + len + 1, "/");
	if (!digits || digits >= port_size) return false;
	memcpy(port, h + len + 1, digits);
	port[digits] = 0;
	return true;
}

/* TLS over the connection: Let's Encrypt's roots the game carries, the
 * host's name checked, HTTP/1.1 offered for the upgrade */
static bool tls_start(Conn *c, const char *host, char *error, size_t size) {
	static const char *alpn[] = { "http/1.1", NULL };
	mbedtls_ssl_init(&c->ssl);
	mbedtls_ssl_config_init(&c->conf);
	mbedtls_x509_crt_init(&c->roots);
	mbedtls_entropy_init(&c->entropy);
	mbedtls_ctr_drbg_init(&c->drbg);
	c->tls = true;
	int r = mbedtls_entropy_add_source(&c->entropy, kernel_entropy, NULL, 32, MBEDTLS_ENTROPY_SOURCE_STRONG);
	if (!r) r = mbedtls_ctr_drbg_seed(&c->drbg, mbedtls_entropy_func, &c->entropy, (const unsigned char *)"cyberworld", 10);
	if (!r) r = mbedtls_x509_crt_parse(&c->roots, (const unsigned char *)analytics_roots, strlen(analytics_roots) + 1);
	if (!r) r = mbedtls_ssl_config_defaults(&c->conf, MBEDTLS_SSL_IS_CLIENT, MBEDTLS_SSL_TRANSPORT_STREAM, MBEDTLS_SSL_PRESET_DEFAULT);
	if (!r) {
		mbedtls_ssl_conf_authmode(&c->conf, MBEDTLS_SSL_VERIFY_REQUIRED);
		mbedtls_ssl_conf_ca_chain(&c->conf, &c->roots, NULL);
		mbedtls_ssl_conf_rng(&c->conf, mbedtls_ctr_drbg_random, &c->drbg);
		r = mbedtls_ssl_conf_alpn_protocols(&c->conf, alpn);
	}
	if (!r) r = mbedtls_ssl_setup(&c->ssl, &c->conf);
	if (!r) r = mbedtls_ssl_set_hostname(&c->ssl, host);
	if (!r) {
		mbedtls_ssl_set_bio(&c->ssl, &c->net, mbedtls_net_send, mbedtls_net_recv, NULL);
		while ((r = mbedtls_ssl_handshake(&c->ssl)) == MBEDTLS_ERR_SSL_WANT_READ || r == MBEDTLS_ERR_SSL_WANT_WRITE)
			if (SDL_AtomicGet(c->stop)) break;
	}
	if (r) snprintf(error, size, "TLS failed: -0x%04x", (unsigned)-r);
	return !r;
}

bool online_stream_open(OnlineLink link, const char *url, SDL_atomic_t *stop, char *error, size_t size) {
	Conn *c = &conn[link];
	char host[256], port[8];
	c->stop = stop;
	if (!url_parts(c, url, host, sizeof host, port, sizeof port)) {
		snprintf(error, size, "Not a server's address: %s", url);
		return false;
	}
	mbedtls_net_init(&c->net);
	int r = mbedtls_net_connect(&c->net, host, port, MBEDTLS_NET_PROTO_TCP);
	if (r) {
		snprintf(error, size, "Connect failed: -0x%04x", (unsigned)-r);
		return false;
	}
	if (c->secure && !tls_start(c, host, error, size)) {
		online_stream_close(link);
		return false;
	}
	mbedtls_net_set_nonblock(&c->net);
	return true;
}

bool online_stream_send(OnlineLink link, const uint8_t *data, size_t size) {
	Conn *c = &conn[link];
	uint32_t started = SDL_GetTicks();
	while (size && !SDL_AtomicGet(c->stop)) {
		int r = c->secure ? mbedtls_ssl_write(&c->ssl, data, size) : mbedtls_net_send(&c->net, data, size);
		if (r == MBEDTLS_ERR_SSL_WANT_READ || r == MBEDTLS_ERR_SSL_WANT_WRITE) r = 0;
		if (r < 0) return false;
		data += r;
		size -= (size_t)r;
		if (SDL_GetTicks() - started >= 2000) return false;
		if (!r) SDL_Delay(2);
	}
	return size == 0;
}

int online_stream_receive(OnlineLink link, uint8_t *data, size_t size) {
	Conn *c = &conn[link];
	int r = c->secure ? mbedtls_ssl_read(&c->ssl, data, size) : mbedtls_net_recv(&c->net, data, size);
	if (r == MBEDTLS_ERR_SSL_WANT_READ || r == MBEDTLS_ERR_SSL_WANT_WRITE) return 0;
	return r > 0 ? r : -1;
}

bool online_stream_random(OnlineLink link, uint8_t *out, size_t size) { (void)link; return kernel_random(out, size); }

void online_stream_close(OnlineLink link) {
	Conn *c = &conn[link];
	if (c->tls) {
		mbedtls_ssl_free(&c->ssl);
		mbedtls_ssl_config_free(&c->conf);
		mbedtls_x509_crt_free(&c->roots);
		mbedtls_ctr_drbg_free(&c->drbg);
		mbedtls_entropy_free(&c->entropy);
	}
	mbedtls_net_free(&c->net);
	c->tls = c->secure = false;
}
/* (the stream is not one the worker can wait on here: looked at every
 * millisecond, a key sent at the next look; online_socket.h) */
void online_stream_wait(OnlineLink link, uint32_t ms) { (void)link; SDL_Delay(ms ? 1 : 0); }
void online_stream_wake(OnlineLink link) { (void)link; }
#endif
