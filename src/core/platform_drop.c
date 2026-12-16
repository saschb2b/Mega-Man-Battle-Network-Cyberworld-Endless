/* One drag can send several SDL_DROPFILE events before the next update.
 * Keep their paths in order for this poll only. Unclaimed files (for
 * instance a drop during play) cannot carry over to another screen. */
#include "platform.h"

#include <stdio.h>

typedef struct Drop {
	char *path;
	struct Drop *next;
} Drop;

static Drop *first, *last;

void platform_drop_add(char *path) {
	if (!path) return;
	Drop *d = SDL_malloc(sizeof *d);
	if (!d) { SDL_free(path); return; }
	*d = (Drop){ path, NULL };
	if (last) last->next = d;
	else first = d;
	last = d;
}

const char *platform_drop_peek(void) { return first ? first->path : NULL; }

bool platform_dropped(char *path, size_t n) {
	Drop *d = first;
	if (!d) return false;
	if (path) snprintf(path, n, "%s", d->path);
	first = d->next;
	if (!first) last = NULL;
	SDL_free(d->path);
	SDL_free(d);
	return true;
}

void platform_drop_clear(void) { while (platform_dropped(NULL, 0)) {} }
