/* save_queue.h. One thread writes the queued files, first come first
 * written; it sleeps while there are none. */
#include "save_queue.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL.h>

#include "compat.h"

static SDL_atomic_t failures;

unsigned save_write_failures(void) { return (unsigned)SDL_AtomicGet(&failures); }
void save_write_failed(void) { SDL_AtomicAdd(&failures, 1); }

bool save_file_write(const char *path, const void *data, size_t n) {
	char tmp[620];
	snprintf(tmp, sizeof tmp, "%s.tmp", path);
	FILE *f = fopen(tmp, "wb");
	if (!f) { save_write_failed(); return false; }
	bool ok = fwrite(data, 1, n, f) == n;
	/* (on the disk before the rename: a system that stops without flushing
	 * its cache, a PS5's crash in rest mode or a cut power, kept the rename
	 * and lost the data, an empty or torn save that SAVES called Damaged,
	 * discussion #1060; where a system's fsync fails, the save still stands) */
	ok = fflush(f) == 0 && ok;
	if (ok) cw_fsync_file(f);
	ok = fclose(f) == 0 && ok;
	ok = ok && cw_rename(tmp, path);
	if (!ok) { remove(tmp); save_write_failed(); return false; }
	char dir[620];
	snprintf(dir, sizeof dir, "%s", path);
	char *slash = strrchr(dir, '/');
	if (slash) {
		*slash = 0;
		cw_fsync_dir(dir);   /* (the rename itself kept) */
	}
	return true;
}

#ifdef __EMSCRIPTEN__
/* (the browser's build: no threads, each file written at once) */
static bool queue_file(const char *path, void *data, size_t n) {
	(void)path;
	(void)data;
	(void)n;
	return false;
}

void save_queue_wait(void) {}

bool save_queue_idle(void) { return true; }

bool save_queue_still(void) { return false; }

void save_queue_go(void) {}

void save_queue_quit(void) {}
#else
typedef struct Job {
	struct Job *next;
	char path[600];
	void *data;
	size_t n;
} Job;

static SDL_Thread *thread;
static SDL_mutex *lock;
static SDL_cond *wake, *idle;
static Job *head, *tail;
static bool busy, still, stopping, no_thread;

static int writer(void *unused) {
	(void)unused;
	/* (below the game's frame: its file system's waits are this thread's) */
	SDL_SetThreadPriority(SDL_THREAD_PRIORITY_LOW);
	SDL_LockMutex(lock);
	for (;;) {
		while (still || (!head && !stopping)) SDL_CondWait(wake, lock);
		if (!head) break;
		Job *j = head;
		head = j->next;
		if (!head) tail = NULL;
		busy = true;
		SDL_UnlockMutex(lock);
		if (!save_file_write(j->path, j->data, j->n)) fprintf(stderr, "saves: %s could not be written\n", j->path);
		free(j->data);
		free(j);
		SDL_LockMutex(lock);
		busy = false;
		if (!head) SDL_CondBroadcast(idle);
	}
	SDL_UnlockMutex(lock);
	return 0;
}

static void let_go(void) {
	if (idle) SDL_DestroyCond(idle);
	if (wake) SDL_DestroyCond(wake);
	if (lock) SDL_DestroyMutex(lock);
	idle = wake = NULL;
	lock = NULL;
}

/* the thread, started at the first file queued */
static bool started(void) {
	if (thread) return true;
	if (no_thread) return false;
	lock = SDL_CreateMutex();
	wake = SDL_CreateCond();
	idle = SDL_CreateCond();
	thread = lock && wake && idle ? SDL_CreateThread(writer, "saves", NULL) : NULL;
	if (!thread) {
		fprintf(stderr, "saves: no thread to write them (%s): each written at once\n", SDL_GetError());
		let_go();
		no_thread = true;
	}
	return thread != NULL;
}

static bool queue_file(const char *path, void *data, size_t n) {
	if (!started()) return false;
	Job *j = malloc(sizeof *j);
	if (!j) return false;
	snprintf(j->path, sizeof j->path, "%s", path);
	j->data = data;
	j->n = n;
	j->next = NULL;
	SDL_LockMutex(lock);
	if (tail) tail->next = j;
	else head = j;
	tail = j;
	SDL_CondSignal(wake);
	SDL_UnlockMutex(lock);
	return true;
}

void save_queue_wait(void) {
	if (!thread) return;
	SDL_LockMutex(lock);
	while (head || busy || still) SDL_CondWait(idle, lock);
	SDL_UnlockMutex(lock);
}

bool save_queue_idle(void) {
	if (!thread) return true;
	SDL_LockMutex(lock);
	bool none = !head && !busy;
	SDL_UnlockMutex(lock);
	return none;
}

bool save_queue_still(void) {
	if (!started()) return false;
	save_queue_wait();
	SDL_LockMutex(lock);
	still = true;   /* (nothing was queued since the wait: the game's thread alone does) */
	SDL_UnlockMutex(lock);
	return true;
}

void save_queue_go(void) {
	if (!thread) return;
	SDL_LockMutex(lock);
	still = false;
	SDL_CondSignal(wake);
	if (!head) SDL_CondBroadcast(idle);
	SDL_UnlockMutex(lock);
}

void save_queue_quit(void) {
	if (!thread) return;
	SDL_LockMutex(lock);
	stopping = true;
	SDL_CondSignal(wake);
	SDL_UnlockMutex(lock);
	SDL_WaitThread(thread, NULL);
	thread = NULL;
	stopping = false;
	let_go();
}
#endif

/* ---- the held set ---- */

typedef struct Held {
	struct Held *next;
	char path[600];
	void *data;
	size_t n;
} Held;

static Held *held, **held_end = &held;
static bool holding, spoilt;

void save_queue_drop(void) {
	while (held) {
		Held *h = held;
		held = h->next;
		free(h->data);
		free(h);
	}
	held_end = &held;
}

void save_queue_hold(bool on) {
	if (on) {
		save_queue_drop();
		spoilt = false;
	} else if (holding && spoilt) {
		save_queue_drop();
	}
	holding = on;
}

bool save_queue_holding(void) { return holding; }
void save_queue_spoil(void) { spoilt = true; }
bool save_queue_held(void) { return held != NULL && !holding; }

void save_queue_release(void) {
	if (holding) return;
	while (held) {
		Held *h = held;
		held = h->next;
		if (!queue_file(h->path, h->data, h->n)) {
			save_queue_wait();   /* (after those queued before it) */
			save_file_write(h->path, h->data, h->n);
			free(h->data);
		}
		free(h);
	}
	held_end = &held;
}

bool save_queue_file(const char *path, void *data, size_t n) {
	if (!holding) return queue_file(path, data, n);
	Held *h = malloc(sizeof *h);
	if (!h) {
		/* (taken all the same, the set spoilt: the caller writes nothing now) */
		free(data);
		spoilt = true;
		return true;
	}
	snprintf(h->path, sizeof h->path, "%s", path);
	h->data = data;
	h->n = n;
	h->next = NULL;
	*held_end = h;
	held_end = &h->next;
	return true;
}
