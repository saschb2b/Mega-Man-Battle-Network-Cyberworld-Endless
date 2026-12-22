/* rom_share.h: its wire, and the receiver's search. The host's thread is
 * rom_share_host.c's and the receiver's copy rom_share_take.c's.
 *
 * Every message begins with "CWRS", the protocol's version and its kind;
 * numbers are big-endian. A search: a number of the searcher's own. Its
 * answer: that number, the slots the host has (a bit each), its TCP port,
 * its name. A call: the slots wanted, the caller's name; answered, once
 * the player has, with 'Y' or 'N'. After 'Y' each file: its slot, its size
 * (32 bits), its bytes; the caller ends with 'D' once it has kept them. */
#include "rom_share.h"
#include "rom_share_wire.h"

#include <SDL.h>
#include <string.h>

void share_name_clean(const char *raw, size_t n, char out[SHARE_NAME]) {
	size_t k = 0;
	for (size_t i = 0; i < n && raw[i] && k + 1 < SHARE_NAME; ++i) {
		char c = raw[i];
		bool letter = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
		if (letter || (k && strchr(" -_.'()", c))) out[k++] = c;
	}
	while (k && out[k - 1] == ' ') --k;
	out[k] = 0;
	if (!k) memcpy(out, "another device", sizeof "another device");
}

void share_put32(uint8_t *p, uint32_t v) {
	for (int i = 0; i < 4; ++i) p[i] = (uint8_t)(v >> (24 - 8 * i));
}

uint32_t share_get32(const uint8_t *p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }

void share_head_write(uint8_t *out, char kind) {
	memcpy(out, "CWRS", 4);
	out[4] = SHARE_VERSION;
	out[5] = (uint8_t)kind;
}

bool share_head_read(const uint8_t *data, char kind) {
	return !memcmp(data, "CWRS", 4) && data[4] == SHARE_VERSION && data[5] == (uint8_t)kind;
}

bool share_query_read(const uint8_t *data, size_t n, uint32_t *nonce) {
	if (n != SHARE_QUERY_BYTES || !share_head_read(data, 'Q')) return false;
	*nonce = share_get32(data + 6);
	return true;
}

void share_answer_write(uint8_t out[SHARE_ANSWER_BYTES], uint32_t nonce, unsigned have, uint16_t port, const char *name) {
	memset(out, 0, SHARE_ANSWER_BYTES);
	share_head_write(out, 'A');
	share_put32(out + 6, nonce);
	out[10] = (uint8_t)have;
	out[11] = (uint8_t)(port >> 8);
	out[12] = (uint8_t)port;
	memcpy(out + 13, name, strnlen(name, SHARE_NAME - 1));
}

bool share_answer_read(const uint8_t *data, size_t n, uint32_t nonce, unsigned *have, SharePeer *from) {
	if (n != SHARE_ANSWER_BYTES || !share_head_read(data, 'A') || share_get32(data + 6) != nonce) return false;
	*have = data[10] & ((1u << SHARE_SLOTS) - 1);
	from->port = (uint16_t)(data[11] << 8 | data[12]);
	share_name_clean((const char *)data + 13, SHARE_NAME - 1, from->name);
	return *have && from->port;
}

#if CW_SHARE
#define PEERS 4

static struct {
	ShareSock sock;
	bool open;
	uint32_t nonce, asked;   /* the last search's number and time */
	struct { SharePeer who; uint32_t seen; } peer[PEERS];
	int peers;
	uint32_t said_no;        /* the address whose player declined */
} S;

static void query_write(uint8_t out[SHARE_QUERY_BYTES], uint32_t nonce) {
	share_head_write(out, 'Q');
	share_put32(out + 6, nonce);
}

/* A host's answer: known already, or in a free place */
static void heard(const SharePeer *who, uint32_t now) {
	int i = 0;
	while (i < S.peers && S.peer[i].who.addr != who->addr) ++i;
	if (i == PEERS) return;
	if (i == S.peers) ++S.peers;
	S.peer[i].who = *who;
	S.peer[i].seen = now;
}

static void forget(uint32_t now) {
	int k = 0;
	for (int i = 0; i < S.peers; ++i)
		if (now - S.peer[i].seen < SHARE_SEEN_MS) S.peer[k++] = S.peer[i];
	S.peers = k;
}

void share_search(uint16_t port, bool local) {
	uint32_t now = SDL_GetTicks();
	if (!S.open) {
		if (S.asked && now - S.asked < SHARE_SEARCH_MS) return;
		S.asked = now | 1;
		S.sock = share_udp(0, local);
		if (S.sock == SHARE_NO_SOCK) return;
		S.open = true;
		S.nonce = (uint32_t)SDL_GetPerformanceCounter() ^ now << 16;
		S.asked = 0;
	}
	if (!S.asked || now - S.asked >= SHARE_SEARCH_MS) {
		uint8_t query[SHARE_QUERY_BYTES];
		uint32_t to[8];
		query_write(query, S.nonce);
		int n = share_targets(to, 8, local);
		for (int i = 0; i < n; ++i) share_sendto(S.sock, query, sizeof query, to[i], port);
		S.asked = now | 1;
	}
	uint8_t data[64];
	SharePeer who;
	uint16_t from;
	unsigned have;
	int n;
	for (int k = 0; k < 16 && share_wait(&S.sock, 1, 0) && (n = share_recvfrom(S.sock, data, sizeof data, &who.addr, &from)) >= 0; ++k)
		if (share_near(who.addr) && share_answer_read(data, (size_t)n, S.nonce, &have, &who)) heard(&who, now);
	forget(now);
}

void share_search_stop(void) {
	if (S.open) share_close(S.sock);
	memset(&S, 0, sizeof S);
}

bool share_found(SharePeer *out) {
	if (!S.peers) return false;
	int i = 0;
	while (i < S.peers - 1 && S.peer[i].who.addr == S.said_no) ++i;
	*out = S.peer[i].who;
	return true;
}

void share_passed(uint32_t addr) { S.said_no = addr; }
#else
void share_search(uint16_t port, bool local) { (void)port; (void)local; }
void share_search_stop(void) {}
bool share_found(SharePeer *out) { (void)out; return false; }
#endif
