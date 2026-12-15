/* update.h. Two threads at most, one at a time: the start's look at
 * update.json, and a press's download. Each writes what it found before
 * it sets the state, which the game's thread reads (SDL's atomics are
 * full barriers). On Android, Java's thread does both, and the game's
 * frames poll it (update_android.h). */
#include "update.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL.h>

#include "game.h"
#include "platform.h"
#include "settings_line.h"
#include "update_install.h"
#include "update_manifest.h"
#include "update_pictures.h"
#include "update_sha256.h"
#include "update_text.h"
#include "version.h"   /* CW_VERSION, from the build (Makefile) */
#include "analytics_http.h"

/* (the systems whose own library fetches it on a thread of the game's,
 * analytics_http.c's: Linux and the PortMaster handhelds, Windows, and the
 * Switch, the New 3DS, the Vita and the PS5; Android's Java fetches it,
 * update_android.c) */
#ifdef ANALYTICS_HTTP
#define UPDATE_HERE 1
#define UPDATE_THREADS 1
#elif defined(__ANDROID__)
#define UPDATE_HERE 1
#include "update_android.h"
#endif

#ifdef __3DS__
#include <3ds/types.h>
#include <3ds/thread.h>
#endif

/* a release's page, its version after the v (the box's QR code) */
#define RELEASE_PAGE "https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/releases/tag/v"

/* the newest release's own, which GitHub sends on to that release's file */
#define MANIFEST_URL "https://github.com/saschb2b/Mega-Man-Battle-Network-Cyberworld-Endless/releases/latest/download/update.json"
#define MANIFEST_MAX (64 * 1024)   /* (its changes, a release's CHANGELOG section, 40 KB at most) */
#define CHANGES_MAX (48 * 1024)

static struct {
	bool settled, looked, here, on, offered, ended, asking;
	bool pended, again, dev_pending;   /* the handover kept; its miss's box due again; a developer's */
	UpdateWay way;
	UpdateFailure failure;     /* written before the download publishes FAILED */
	const char *key;           /* this copy's file in update.json, where it installs one */
	char url[300];             /* update.json's address (a developer's may differ) */
	char from[48];             /* this build's version (a nightly's 0.25.0+37.gabc12345.nightly) */
	char boxed[32];            /* the version the title's box last offered (settings.ini) */
	char pending[32];          /* the version the last update handed over to (settings.ini) */
	char installed[32], missed[32];   /* ... which went in, or did not */
	char agent[72];            /* the requests' User-Agent: CyberworldEndless/ and from */
	UpdateRelease found;       /* the newer release, written before the state says FOUND */
	char changes[CHANGES_MAX]; /* ... its changes (update.json's), the same */
	SDL_atomic_t state, percent, stop, busy;
#ifdef __3DS__
	Thread thread;             /* the last one started, joined before the next and at the end */
#endif
} U = { .on = true, .url = MANIFEST_URL };

/* ---- the switch ---- */

static void settings_path(char *path, size_t n) { snprintf(path, n, "%s/settings.ini", g_data_dir); }

/* settings.ini's updates line: off, or anything else (on) */
static bool on_read(void) {
	char path[600], line[256], key[32], val[32];
	settings_path(path, sizeof path);
	FILE *f = fopen(path, "r");
	if (!f) return true;
	bool on = true;
	while (fgets(line, sizeof line, f)) {
		if (line[0] == '#' || sscanf(line, " %31[a-z_] = %31s", key, val) != 2) continue;
		if (!strcmp(key, "updates")) on = strcmp(val, "off") && strcmp(val, "no");
		/* (and the version the title's box last offered: it asks once a version) */
		else if (!strcmp(key, "update_offered")) snprintf(U.boxed, sizeof U.boxed, "%s", val);
		/* (and the version the last update handed over to) */
		else if (!strcmp(key, "update_pending") && !U.dev_pending) snprintf(U.pending, sizeof U.pending, "%s", val);
	}
	fclose(f);
	return on;
}

static void settle(void);

void update_set_on(bool on) {
	settle();
	char path[600];
	U.on = on;
	settings_path(path, sizeof path);
	settings_line_write(path, "updates", on ? "on" : "off", update_setting_note());
	platform_persist();
	/* (switched off: what was found is forgotten, a download under way stops) */
	if (!on) {
		SDL_AtomicSet(&U.stop, 1);
		SDL_AtomicSet(&U.state, UPDATE_IDLE);
#ifdef __ANDROID__
		update_android_stop();
#endif
	}
}

/* ---- the look and the download ---- */

#ifdef UPDATE_HERE

/* What the start's look found: a newer version, and this copy's file in
 * it where it installs one (a release without that file: the download
 * page instead) */
static void looked(bool answered, const char *text) {
	UpdateRelease r;
	bool read = answered && update_manifest_read(text, NULL, &r);
	bool newer = read && update_version_cmp(r.version, U.from) > 0 && !SDL_AtomicGet(&U.stop);
	if (newer) {
		if (U.key && !update_manifest_read(text, U.key, &U.found)) {
			U.way = UPDATE_WAY_PAGE;
			U.found = r;
		}
		if (!U.key) U.found = r;
		update_manifest_changes(text, U.changes, sizeof U.changes);
		/* (the notes' pictures, fetched at once where the title's box is due
		 * this start, else when it is opened: update_pictures.h) */
		pictures_found(text, U.agent);
		if (strcmp(U.boxed, U.found.version)) update_pictures_want();
		SDL_AtomicSet(&U.state, UPDATE_FOUND);
	}
	printf("update: %s %s %s\n", U.from, newer ? "has a newer version:" : read ? "is the newest" : answered ? "read no update.json" : "had no answer",
		newer ? U.found.version : "");
}

#endif

#ifdef UPDATE_THREADS

/* update.json's text as it comes */
typedef struct {
	char text[MANIFEST_MAX];
	size_t n;
} Manifest;

static bool keep_text(void *user, const void *data, size_t n) {
	Manifest *m = user;
	if (m->n + n >= sizeof m->text) return false;
	memcpy(m->text + m->n, data, n);
	m->n += n;
	m->text[m->n] = 0;
	return true;
}

/* The start's look, on its thread */
static int look(void *arg) {
	(void)arg;
	static Manifest m;
	looked(analytics_http_get(U.url, U.agent, keep_text, &m, &U.stop), m.text);
	SDL_AtomicSet(&U.busy, 0);
	return 0;
}

/* the download as it comes: written, hashed, counted */
typedef struct {
	FILE *f;
	Sha256 hash;
	long long got;
} Download;

static bool keep_file(void *user, const void *data, size_t n) {
	Download *d = user;
	if (d->got + (long long)n > U.found.size) {
		U.failure = UPDATE_CHECK;
		return false;
	}
	if (fwrite(data, 1, n, d->f) != n) {
		U.failure = UPDATE_WRITE;
		return false;
	}
	sha256_feed(&d->hash, data, n);
	d->got += (long long)n;
	SDL_AtomicSet(&U.percent, (int)(d->got * 100 / U.found.size));
	return true;
}

/* A press's download: whole, its digest the release's, then put in place */
static int fetch(void *arg) {
	(void)arg;
	Download d = { update_install_open(), { { 0 }, 0, { 0 } }, 0 };
	sha256_begin(&d.hash);
	bool ok = d.f && analytics_http_get(U.found.url, U.agent, keep_file, &d, &U.stop);
	if (!d.f || fclose(d.f) != 0) {
		U.failure = UPDATE_WRITE;
		ok = false;
	}
	char hex[65];
	sha256_end(&d.hash, hex);
	if (ok && (d.got != U.found.size || strcmp(hex, U.found.sha256))) {
		U.failure = UPDATE_CHECK;
		ok = false;
	}
	if (SDL_AtomicGet(&U.stop)) ok = false;
	if (ok && !update_install_place(U.found.version)) {
		U.failure = UPDATE_WRITE;
		ok = false;
	}
	if (!ok) update_install_drop();
	UpdateState done = U.way == UPDATE_WAY_DEB ? UPDATE_DOWNLOADED : UPDATE_READY;
	printf("update: %s %s\n", U.found.version, ok ? "downloaded and checked" : "not downloaded");
	SDL_AtomicCAS(&U.state, UPDATE_GETTING, ok ? done : UPDATE_FAILED);
	SDL_AtomicSet(&U.busy, 0);
	return 0;
}

#ifdef __3DS__
/* (the 3DS's last thread joined: one ending with the game alive takes the
 * HOME Menu down) */
static void thread_join(void) {
	if (!U.thread) return;
	threadJoin(U.thread, U64_MAX);
	threadFree(U.thread);
	U.thread = NULL;
}

static SDL_ThreadFunction thread_work;
static void thread_3ds(void *arg) { thread_work(arg); }
#endif

/* `work` on a thread of its own, where none is under way */
static bool thread_start(SDL_ThreadFunction work, const char *name) {
	if (!SDL_AtomicCAS(&U.busy, 0, 1)) return false;
#ifdef __3DS__
	/* (as the statistics' thread: below the game's own, on its core, the
	 * requests in the frames' waits for the screen; libcurl and mbedTLS
	 * want a deep stack) */
	(void)name;
	thread_join();
	thread_work = work;
	U.thread = threadCreate(thread_3ds, NULL, 0x20000, 0x3F, -2, false);
	if (!U.thread) SDL_AtomicSet(&U.busy, 0);
	return U.thread != NULL;
#else
	SDL_Thread *t = SDL_CreateThreadWithStackSize(work, name, 256 * 1024, NULL);
	if (t) SDL_DetachThread(t);
	else SDL_AtomicSet(&U.busy, 0);
	return t != NULL;
#endif
}

static bool look_begin(void) { return analytics_http_ready() && thread_start(look, "update look"); }

static bool fetch_begin(void) { return thread_start(fetch, "update download"); }

#elif defined(__ANDROID__)

/* (Java's work, update_android.h: begun here, its end polled on the
 * game's frames) */
static bool look_begin(void) { return update_android_look(U.url, U.agent); }

static bool fetch_begin(void) { return update_android_fetch(U.found.url, U.agent, U.found.size, U.found.sha256); }

/* The look's answer once it comes, then the download's share and
 * Android's installer: in its hands (READY) the game goes on until
 * Android ends it to put the new version in place, and a no to its
 * prompt fails the update, which A tries again */
static void android_tick(void) {
	if (U.asking) {
		static char text[MANIFEST_MAX];
		int got = update_android_looked(text, sizeof text);
		U.asking = got < 0;
		if (got >= 0) looked(got > 0, text);
	}
	UpdateState s = (UpdateState)SDL_AtomicGet(&U.state);
	if (s != UPDATE_GETTING && s != UPDATE_READY) return;
	int p = update_android_progress();
	SDL_AtomicSet(&U.state, p == UPDATE_ANDROID_FAILED ? UPDATE_FAILED : p >= UPDATE_ANDROID_INSTALLING ? UPDATE_READY : UPDATE_GETTING);
	if (p >= 0) SDL_AtomicSet(&U.percent, p > 100 ? 100 : p);
}

#endif

/* ---- the game's side ---- */

/* (as the game exits, after its own end: a download under way stops
 * within a second, else the game ends without it, the next start tidying
 * what it wrote; one done starts the new version) */
static void at_exit(void) {
	SDL_AtomicSet(&U.stop, 1);
#if defined(__3DS__) && defined(UPDATE_THREADS)
	thread_join();
#endif
	for (int i = 0; i < 30 && SDL_AtomicGet(&U.busy); ++i) SDL_Delay(50);
	pictures_end();
	if (SDL_AtomicGet(&U.state) != UPDATE_READY) return;
	printf("update: starting %s\n", U.found.version);
	update_install_start();
}

/* (settings.ini's update_pending set, or cleared with "") */
static void pending_write(const char *version) {
	char path[600];
	settings_path(path, sizeof path);
	settings_line_write(path, "update_pending", version, update_pending_note());
	platform_persist();
}

/* What the last update came to: this build its version or newer, it went
 * in; older, it did not. Said this start, then cleared */
static void pending_settle(void) {
	if (!U.pending[0]) return;
	bool in = update_version_cmp(U.from, U.pending) >= 0;
	snprintf(in ? U.installed : U.missed, sizeof U.installed, "%s", U.pending);
	U.again = !in;
	printf("update: %s %s\n", U.pending, in ? "went in" : "did not go in");
	if (!U.dev_pending) pending_write("");
}

/* What this copy is and may do, once (settings.ini read by the first
 * caller: the title's first frame, or Options') */
static void settle(void) {
	if (U.settled) return;
	U.settled = true;
	const char *url = getenv("CYBERWORLD_UPDATE_URL"), *from = getenv("CYBERWORLD_UPDATE_FROM");
	if (url && url[0]) snprintf(U.url, sizeof U.url, "%s", url);
	snprintf(U.from, sizeof U.from, "%s", from && from[0] ? from : CW_VERSION);
	U.way = update_install_way(&U.key);
	/* (RecompLauncher installs every release over the game itself: this
	 * copy neither looks nor offers, docs/engine/recomplauncher.md) */
	const char *rl = getenv("RECOMPLAUNCHER");
	if (rl && !strcmp(rl, "1")) {
		U.way = UPDATE_WAY_NONE;
		U.key = NULL;
		printf("update: RecompLauncher keeps this copy up to date\n");
	}
	/* (a developer's: the releases page's way, and an update handed over) */
	const char *way = getenv("CYBERWORLD_UPDATE_WAY"), *pending = getenv("CYBERWORLD_UPDATE_PENDING");
	if (way && !strcmp(way, "releases")) {
		U.way = UPDATE_WAY_RELEASES;
		U.key = NULL;
	}
	if (pending && pending[0]) {
		snprintf(U.pending, sizeof U.pending, "%s", pending);
		U.dev_pending = true;
	}
	U.on = on_read();
	pending_settle();
#ifdef UPDATE_HERE
	bool developer = strcmp(U.url, MANIFEST_URL) != 0;
	U.here = U.way != UPDATE_WAY_NONE && (developer || (!P.headless && update_version_release(U.from)));
#endif
}

/* The start's look, where this copy looks and may */
static void look_start(void) {
	if (!U.here) return;
	update_install_tidy();
	atexit(at_exit);
#ifdef UPDATE_HERE
	if (!U.on) return;
	snprintf(U.agent, sizeof U.agent, "CyberworldEndless/%s", U.from);
	U.asking = look_begin();
	if (!U.asking) printf("update: nothing to look with\n");
#endif
}

void update_tick(void) {
	if (!U.looked) {
		U.looked = true;
		settle();
		look_start();
	}
#ifdef __ANDROID__
	android_tick();
#endif
	/* (handed over: the next start sees whether it went in) */
	if (SDL_AtomicGet(&U.state) == UPDATE_READY && !U.pended) {
		U.pended = true;
		pending_write(U.found.version);
	}
#ifndef __ANDROID__
	if (SDL_AtomicGet(&U.state) == UPDATE_READY && !U.ended) {
		U.ended = true;
		P.quit = true;
	}
#if defined(__3DS__) && defined(UPDATE_THREADS)
	/* (a thread done is joined at once: its stack back to the heap) */
	if (U.thread && !SDL_AtomicGet(&U.busy)) thread_join();
#endif
#endif
}

bool update_here(void) {
	settle();
	return U.here;
}

bool update_on(void) {
	settle();
	return U.on;
}

UpdateState update_state(void) { return U.on ? (UpdateState)SDL_AtomicGet(&U.state) : UPDATE_IDLE; }

UpdateFailure update_failure(void) { return update_state() == UPDATE_FAILED ? U.failure : UPDATE_TRANSFER; }

UpdateWay update_way(void) { return U.way; }

bool update_starts_again(void) { return update_install_starts_again(); }

const char *update_version(void) { return update_state() != UPDATE_IDLE ? U.found.version : ""; }

int update_percent(void) { return SDL_AtomicGet(&U.percent); }

/* (the title under Options: never a run's PET, whose run the game's end would cut short) */
static bool at_title(void) {
	const Scene *s = scene_current();
	return s && s->name && !strcmp(s->name, "title");
}

bool update_line_shown(void) { return update_state() != UPDATE_IDLE && at_title(); }

bool update_line_first(void) {
	if (U.offered || !update_line_shown()) return false;
	U.offered = true;
	return true;
}

const char *update_changes(void) { return update_state() != UPDATE_IDLE ? U.changes : ""; }

/* (once a version, and once more the start after it did not go in) */
bool update_box_due(void) {
	settle();
	bool again = U.again && !strcmp(U.missed, U.found.version);
	return update_state() == UPDATE_FOUND && at_title() && (strcmp(U.boxed, U.found.version) != 0 || again);
}

void update_box_done(void) {
	char path[600];
	U.again = false;
	if (!U.found.version[0] || !strcmp(U.boxed, U.found.version)) return;
	snprintf(U.boxed, sizeof U.boxed, "%s", U.found.version);
	settings_path(path, sizeof path);
	settings_line_write(path, "update_offered", U.boxed, update_offered_note());
	platform_persist();
}

const char *update_installed(void) {
	settle();
	return U.installed;
}

const char *update_missed(void) {
	settle();
	return U.missed;
}

bool update_release_page(char *url, size_t n) {
	if (update_state() == UPDATE_IDLE || !U.found.version[0]) return false;
	int w = snprintf(url, n, "%s%s", RELEASE_PAGE, U.found.version);
	return w > 0 && (size_t)w < n;
}

bool update_press(void) {
	UpdateState s = update_state();
	if (!at_title()) return false;
	if (s == UPDATE_DOWNLOADED || (s == UPDATE_FOUND && U.way == UPDATE_WAY_PAGE)) {
		/* Receiving the request doesn't tell us whether the player
		 * installed anything. Only a later start can confirm it. */
		if (P.headless) return false;
		UpdateOpen result = update_install_external(U.way);
		if (result == OPEN_MISSING) {
			U.failure = UPDATE_MISSING;
			SDL_AtomicSet(&U.state, UPDATE_FAILED);
		}
		if (result != OPEN_SENT) return false;
		if (s == UPDATE_DOWNLOADED && !U.pended) {
			U.pended = true;
			pending_write(U.found.version);
		}
		return true;
	}
#ifdef UPDATE_HERE
	if (s != UPDATE_FOUND && s != UPDATE_FAILED) return false;
	if (U.way != UPDATE_WAY_INSTALL && U.way != UPDATE_WAY_DEB) return false;
	U.failure = UPDATE_TRANSFER;
	SDL_AtomicSet(&U.percent, 0);
	SDL_AtomicSet(&U.stop, 0);
	SDL_AtomicSet(&U.state, UPDATE_GETTING);
	if (fetch_begin()) return true;
	SDL_AtomicSet(&U.state, UPDATE_FAILED);
#endif
	return false;
}
