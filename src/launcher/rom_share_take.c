/* rom_share.h's receiver: the copy on a thread of its own. A file is taken
 * whole into memory and handed to the game's part, which checks it before
 * it writes it, so a cut or changed one never reaches the ROM folder. */
#include "rom_share_wire.h"

#include <stdlib.h>
#include <string.h>

#include <SDL.h>

#if CW_SHARE
#define CONNECT_MS 5000

static struct {
	SDL_Thread *thread;
	SDL_mutex *mutex;
	SDL_atomic_t stop;
	char name[SHARE_NAME];
	uint32_t sizes[SHARE_SLOTS];
	uint64_t all, come;
	ShareKeep keep;
	ShareTake now;   /* (the mutex's) */
} T;

static bool stopped(void) { return SDL_AtomicGet(&T.stop) != 0; }

static void set_state(ShareTakeState state) {
	SDL_LockMutex(T.mutex);
	T.now.state = state;
	SDL_UnlockMutex(T.mutex);
}

/* Exactly `n` bytes; false where the host is gone, silent for `ms`, or for the stop */
static bool take(ShareSock s, uint8_t *out, size_t n, uint32_t ms, bool counted) {
	uint32_t moved = SDL_GetTicks();
	for (size_t at = 0; at < n;) {
		int k = share_recv(s, out + at, n - at < SHARE_CHUNK ? n - at : SHARE_CHUNK, SHARE_TICK_MS);
		if (k < 0 || stopped() || (!k && SDL_GetTicks() - moved > ms)) return false;
		if (!k) continue;
		moved = SDL_GetTicks();
		at += (size_t)k;
		if (!counted) continue;
		T.come += (uint64_t)k;
		SDL_LockMutex(T.mutex);
		T.now.part = (int)((uint64_t)at * 100 / n);
		T.now.percent = (int)(T.come * 100 / T.all);
		SDL_UnlockMutex(T.mutex);
	}
	return true;
}

/* The next file of the copy, checked and kept: how it went (TAKE_COMING: on to the next) */
static ShareTakeState one_file(ShareSock s) {
	uint8_t head[5];
	if (!take(s, head, sizeof head, SHARE_QUIET_MS, false)) return TAKE_LOST;
	int slot = head[0];
	/* (only what was asked for, once each, at the one size it can have) */
	if (slot >= SHARE_SLOTS || !T.sizes[slot] || share_get32(head + 1) != T.sizes[slot] || (T.now.kept & (1u << slot))) return TAKE_WRONG;
	uint8_t *data = malloc(T.sizes[slot]);
	if (!data) return TAKE_UNWRITTEN;
	SDL_LockMutex(T.mutex);
	T.now.slot = slot;
	T.now.part = 0;
	SDL_UnlockMutex(T.mutex);
	ShareTakeState state = TAKE_LOST;
	if (take(s, data, T.sizes[slot], SHARE_QUIET_MS, true)) {
		ShareKept kept = T.keep(slot, data, T.sizes[slot]);
		state = kept == SHARE_KEPT ? TAKE_COMING : kept == SHARE_WRONG ? TAKE_WRONG : TAKE_UNWRITTEN;
	}
	free(data);
	SDL_LockMutex(T.mutex);
	T.now.slot = -1;
	if (state == TAKE_COMING) T.now.kept |= 1u << slot;
	SDL_UnlockMutex(T.mutex);
	return state;
}

/* The call made and its files taken; the state it ends in */
static ShareTakeState copy(ShareSock s, unsigned want) {
	uint8_t call[SHARE_CALL_BYTES] = { 0 }, answer = 0;
	int made = 0;
	for (uint32_t since = SDL_GetTicks(); !made && !stopped() && SDL_GetTicks() - since < CONNECT_MS;) made = share_connected(s, SHARE_TICK_MS);
	if (made <= 0) return TAKE_NO_ANSWER;
	share_head_write(call, 'G');
	call[6] = (uint8_t)want;
	memcpy(call + 7, T.name, strnlen(T.name, SHARE_NAME - 1));
	if (share_send(s, call, sizeof call, CONNECT_MS) != (int)sizeof call) return TAKE_NO_ANSWER;
	/* (its player's time to answer, and the copy to another device before this one) */
	if (!take(s, &answer, 1, SHARE_ASK_MS * 2, false)) return TAKE_NO_ANSWER;
	if (answer != 'Y') return TAKE_DECLINED;
	set_state(TAKE_COMING);
	for (int left = SHARE_SLOTS; left; --left) {
		if (T.now.kept == want) break;
		ShareTakeState state = one_file(s);
		if (state != TAKE_COMING) return state;
	}
	share_send(s, "D", 1, SHARE_TICK_MS);
	return TAKE_DONE;
}

static int run(void *unused) {
	(void)unused;
	unsigned want = 0;
	for (int i = 0; i < SHARE_SLOTS; ++i) if (T.sizes[i]) want |= 1u << i;
	ShareSock s = share_connect(T.now.from.addr, T.now.from.port);
	ShareTakeState end = s == SHARE_NO_SOCK ? TAKE_NO_ANSWER : copy(s, want);
	share_close(s);
	set_state(end != TAKE_DONE && stopped() ? TAKE_CANCELLED : end);
	return 0;
}

bool share_take_start(const SharePeer *from, const char *name, const uint32_t sizes[SHARE_SLOTS], ShareKeep keep) {
	if (T.thread || !keep) return false;
	if (!T.mutex) T.mutex = SDL_CreateMutex();
	if (!T.mutex) return false;
	T.all = T.come = 0;
	for (int i = 0; i < SHARE_SLOTS; ++i) T.all += T.sizes[i] = sizes[i];
	if (!T.all) return false;
	share_name_clean(name, strlen(name), T.name);
	T.keep = keep;
	T.now = (ShareTake){ .state = TAKE_ASKING, .from = *from, .slot = -1 };
	SDL_AtomicSet(&T.stop, 0);
	T.thread = SDL_CreateThread(run, "cw-share-take", NULL);
	if (!T.thread) T.now.state = TAKE_IDLE;
	return T.thread != NULL;
}

ShareTake share_take(void) {
	ShareTake now = { .slot = -1 };
	if (!T.mutex) return now;
	SDL_LockMutex(T.mutex);
	now = T.now;
	SDL_UnlockMutex(T.mutex);
	return now;
}

void share_take_cancel(void) { SDL_AtomicSet(&T.stop, 1); }

void share_take_end(void) {
	if (!T.thread) return;
	SDL_AtomicSet(&T.stop, 1);
	SDL_WaitThread(T.thread, NULL);
	T.thread = NULL;
	if (T.now.state == TAKE_DECLINED || T.now.state == TAKE_NO_ANSWER) share_passed(T.now.from.addr);
	T.now.state = TAKE_IDLE;
}
#else
bool share_take_start(const SharePeer *from, const char *name, const uint32_t sizes[SHARE_SLOTS], ShareKeep keep) {
	(void)from;
	(void)name;
	(void)sizes;
	(void)keep;
	return false;
}
ShareTake share_take(void) { return (ShareTake){ .slot = -1 }; }
void share_take_cancel(void) {}
void share_take_end(void) {}
#endif
