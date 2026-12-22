/* rom_share.h's host: one thread, one device at a time. While its player
 * thinks a request over, others still find it; while it sends, they wait. */
#include "rom_share_wire.h"

#include <stdlib.h>
#include <string.h>

#include <SDL.h>

#if CW_SHARE
#define CALL_MS 3000   /* a caller says what it wants within this */

static struct {
	SDL_Thread *thread;
	SDL_mutex *mutex;
	SDL_atomic_t stop;
	ShareSock udp, tcp;
	uint16_t port;
	unsigned have;
	char name[SHARE_NAME];
	ShareLoad load;
	/* (the mutex's:) */
	ShareHost now;
	int answer;                      /* 1 yes, -1 no, 0 not yet */
} H;

static void set_state(ShareHostState state) {
	SDL_LockMutex(H.mutex);
	H.now.state = state;
	SDL_UnlockMutex(H.mutex);
}

static bool stopped(void) { return SDL_AtomicGet(&H.stop) != 0; }

static void answer_search(void) {
	uint8_t data[64], out[SHARE_ANSWER_BYTES];
	uint32_t addr, nonce;
	uint16_t port;
	int n = share_recvfrom(H.udp, data, sizeof data, &addr, &port);
	if (n < 0 || !share_near(addr) || !share_query_read(data, (size_t)n, &nonce)) return;
	share_answer_write(out, nonce, H.have, H.port, H.name);
	share_sendto(H.udp, out, sizeof out, addr, port);
}

/* Every byte of `data` sent; false where the caller is gone, or for the stop */
static bool send_all(ShareSock s, const uint8_t *data, size_t n, size_t *sent, size_t all) {
	uint32_t moved = SDL_GetTicks();
	for (size_t at = 0; at < n;) {
		int k = share_send(s, data + at, n - at < SHARE_CHUNK ? n - at : SHARE_CHUNK, SHARE_TICK_MS);
		if (k < 0 || stopped() || (!k && SDL_GetTicks() - moved > SHARE_QUIET_MS)) return false;
		if (!k) continue;
		moved = SDL_GetTicks();
		at += (size_t)k;
		*sent += (size_t)k;
		SDL_LockMutex(H.mutex);
		H.now.percent = (int)((uint64_t)*sent * 100 / all);
		SDL_UnlockMutex(H.mutex);
	}
	return true;
}

/* The files wanted read, before a word of them is sent */
static bool load_files(unsigned want, ShareFile files[SHARE_SLOTS]) {
	bool ok = true;
	for (int i = 0; i < SHARE_SLOTS && ok; ++i) if (want & (1u << i)) ok = H.load(i, &files[i]);
	return ok;
}

/* The files the player's yes brought, one after another, then the
 * caller's word that it kept them */
static bool send_files(ShareSock s, const ShareFile files[SHARE_SLOTS]) {
	size_t all = 1, sent = 0;
	for (int i = 0; i < SHARE_SLOTS; ++i) if (files[i].data) all += 5 + files[i].size;
	if (!send_all(s, (const uint8_t *)"Y", 1, &sent, all)) return false;
	for (int i = 0; i < SHARE_SLOTS; ++i) {
		if (!files[i].data) continue;
		uint8_t head[5] = { (uint8_t)i };
		share_put32(head + 1, files[i].size);
		if (!send_all(s, head, sizeof head, &sent, all) || !send_all(s, files[i].data, files[i].size, &sent, all)) return false;
	}
	uint32_t since = SDL_GetTicks();
	char done = 0;
	int got = 0;
	while (!got && !stopped() && SDL_GetTicks() - since < SHARE_QUIET_MS) got = share_recv(s, &done, 1, SHARE_TICK_MS);
	return got == 1 && done == 'D';
}

/* What a caller wants: its slots and name; false for anything else */
static bool call_read(ShareSock s, SharePeer *who, unsigned *want) {
	uint8_t call[SHARE_CALL_BYTES];
	size_t at = 0;
	for (uint32_t since = SDL_GetTicks(); at < sizeof call;) {
		int k = share_recv(s, call + at, sizeof call - at, SHARE_TICK_MS);
		if (k < 0 || stopped() || SDL_GetTicks() - since > CALL_MS) return false;
		at += (size_t)k;
	}
	if (!share_head_read(call, 'G')) return false;
	*want = call[6] & H.have;
	share_name_clean((const char *)call + 7, SHARE_NAME - 1, who->name);
	return *want != 0;
}

/* The player asked, searches answered meanwhile: 1 yes, -1 no (or no
 * answer in time), 0 the caller gone */
static int ask(ShareSock s, const SharePeer *who, unsigned want) {
	SDL_LockMutex(H.mutex);
	H.answer = 0;
	H.now.who = *who;
	++H.now.call;
	H.now.want = want;
	H.now.percent = 0;
	H.now.last = SENT_NONE;
	H.now.state = HOST_ASKED;
	SDL_UnlockMutex(H.mutex);
	int answer = 0;
	for (uint32_t since = SDL_GetTicks(); !answer;) {
		if (stopped() || SDL_GetTicks() - since > SHARE_ASK_MS) answer = -1;
		ShareSock both[2] = { H.udp, s };
		unsigned in = share_wait(both, 2, SHARE_TICK_MS);
		char more;
		if (in & 1) answer_search();
		if ((in & 2) && share_recv(s, &more, 1, 0) < 0) return 0;
		SDL_LockMutex(H.mutex);
		if (H.answer) answer = H.answer;
		SDL_UnlockMutex(H.mutex);
	}
	return answer;
}

/* One device served, from its call to its last file */
static void serve(void) {
	SharePeer who = { 0 };
	ShareSock s = share_accept(H.tcp, &who.addr);
	if (s == SHARE_NO_SOCK) return;
	unsigned want = 0;
	if (share_near(who.addr) && call_read(s, &who, &want)) {
		int answer = ask(s, &who, want);
		ShareFile files[SHARE_SLOTS] = { { 0 } };
		ShareSent last = SENT_NONE;
		/* (an answer given as the caller left counts for nothing) */
		set_state(answer > 0 ? HOST_SENDING : HOST_ON);
		if (answer > 0) last = !load_files(want, files) ? SENT_UNREAD : send_files(s, files) ? SENT_ALL : SENT_CUT;
		if (answer < 0 || last == SENT_UNREAD) share_send(s, "N", 1, SHARE_TICK_MS);
		for (int i = 0; i < SHARE_SLOTS; ++i) free(files[i].data);
		SDL_LockMutex(H.mutex);
		H.now.last = last;
		H.now.state = HOST_ON;
		SDL_UnlockMutex(H.mutex);
	}
	share_close(s);
}

static int run(void *unused) {
	(void)unused;
	ShareSock both[2] = { H.udp, H.tcp };
	while (!stopped()) {
		unsigned in = share_wait(both, 2, SHARE_TICK_MS);
		if (in & 1) answer_search();
		if (in & 2) serve();
	}
	share_close(H.udp);
	share_close(H.tcp);
	set_state(HOST_OFF);
	return 0;
}

bool share_host_start(const char *name, unsigned have, uint16_t port, bool local, ShareLoad load) {
	if (H.thread) return true;
	if (!H.mutex) H.mutex = SDL_CreateMutex();
	H.udp = share_udp(port, local);
	H.tcp = H.udp == SHARE_NO_SOCK ? SHARE_NO_SOCK : share_listen(port, local);
	if (H.mutex && H.tcp != SHARE_NO_SOCK) {
		share_name_clean(name, strlen(name), H.name);
		H.have = have;
		H.port = port;
		H.load = load;
		SDL_AtomicSet(&H.stop, 0);
		H.now = (ShareHost){ .state = HOST_ON };
		H.thread = SDL_CreateThread(run, "cw-share", NULL);
	}
	if (H.thread) return true;
	H.now.state = HOST_OFF;
	share_close(H.udp);
	share_close(H.tcp);
	return false;
}

void share_host_stop(void) {
	if (!H.thread) return;
	SDL_AtomicSet(&H.stop, 1);
	SDL_WaitThread(H.thread, NULL);
	H.thread = NULL;
}

ShareHost share_host(void) {
	ShareHost now = { 0 };
	if (!H.mutex) return now;
	SDL_LockMutex(H.mutex);
	now = H.now;
	SDL_UnlockMutex(H.mutex);
	return now;
}

void share_host_answer(unsigned call, bool yes) {
	if (!H.mutex) return;
	SDL_LockMutex(H.mutex);
	if (H.now.state == HOST_ASKED && H.now.call == call && !H.answer) {
		H.answer = yes ? 1 : -1;
		/* (answered: the question is gone at once, not once the thread has heard) */
		H.now.state = yes ? HOST_SENDING : HOST_ON;
	}
	SDL_UnlockMutex(H.mutex);
}
#else
bool share_host_start(const char *name, unsigned have, uint16_t port, bool local, ShareLoad load) {
	(void)name;
	(void)have;
	(void)port;
	(void)local;
	(void)load;
	return false;
}
void share_host_stop(void) {}
ShareHost share_host(void) { return (ShareHost){ 0 }; }
void share_host_answer(unsigned call, bool yes) { (void)call; (void)yes; }
#endif
