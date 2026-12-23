/* save_work.h */
#include "save_work.h"

#include <stdio.h>

#include <SDL.h>

#include "save_queue.h"

/* (a phone's folder is written by Java or Files on this thread, which want
 * the system's own size; the pack goes some 35 KB deep, past what a PSP's
 * thread has by default) */
#if defined(__ANDROID__) || defined(CW_IOS)
#define STACK 0
#else
#define STACK (128 * 1024)
#endif

static struct {
	SDL_Thread *thread;
	SDL_atomic_t ended;
	SaveWork work, done;
	void *user;
} W;

static int run(void *unused) {
	(void)unused;
	/* (below the game's frame, as the save queue's thread is) */
	SDL_SetThreadPriority(SDL_THREAD_PRIORITY_LOW);
	W.work(W.user);
	save_queue_go();
	SDL_AtomicSet(&W.ended, 1);
	return 0;
}

bool save_work_free(void) { return !W.thread && save_queue_idle(); }

void save_work_wait(void) {
	if (!W.thread) return;
	SDL_WaitThread(W.thread, NULL);
	W.thread = NULL;
	W.done(W.user);
}

void save_work_tick(void) {
	if (W.thread && SDL_AtomicGet(&W.ended)) save_work_wait();
}

void save_work_start(SaveWork work, SaveWork done, void *user) {
	save_work_wait();
	if (save_queue_still()) {
		W.work = work;
		W.done = done;
		W.user = user;
		SDL_AtomicSet(&W.ended, 0);
		W.thread = SDL_CreateThreadWithStackSize(run, "saves copy", STACK, NULL);
		if (W.thread) return;
		fprintf(stderr, "saves: no thread to copy them (%s): copied at once\n", SDL_GetError());
		save_queue_go();
	}
	work(user);
	done(user);
}
